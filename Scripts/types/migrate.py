#!/usr/bin/env python3
"""Rewrite one TU onto the canonical class layouts from data/types/layouts.json
(type consolidation pass, docs/type_consolidation.md), gated by match.py.

Per TU (the .cpp plus headers only it includes, "private headers"):
  views     a local view V mapped to class C is replaced when it is safe:
              top-level struct/class, no bases/virtuals/ctors, no method bodies in the TU
              (their mangled names would change), V not in any function signature or
              global's type (mangling), confidence >= --min-conf, and every member the TU
              actually uses exists in C's definition at the same offset with the same type
              (pointee/embedded record types compared after the rename, fixpoint over the
              TU's views). Declared-only methods the TU calls must exist in C with the same
              address suffix and signature. If sizeof differs, V must only be used through
              pointers (no by-value, arrays, sizeof, pointer arithmetic, new).
            C's definition is the existing authoritative header when there is one (it must
            already have the fields), else the generated header, installed as
            Source/types/<module>/<C>.h. Edits: V's definition -> #include, token V -> C,
            member names -> canonical names, `(C*)x` casts dropped where x already is a C*.
  casts     *(T*)((char*)p + N) -> p->field when p's class (after the renames) has a
            field of exactly type T at N (not in macro bodies).
Anything ambiguous is left alone and listed in the report.

Gate (built in, unless --no-gate): match.py on the TU (every MATCH still OK, no WIP
distance worse), the native clang compile, check_calls.py (no new MATCH mismatches).
On failure the edits inside failing functions are dropped and the gate re-run (up to
--rounds); if it still fails the TU is restored.

  migrate.py Source/ui/C_pnl_txt.cpp --root build/types_work      # rewrite + gate a copy
  migrate.py Source/ui/C_pnl_txt.cpp --root build/types_work --dry   # print the diff only
  migrate.py --all --root DIR [--limit N] [--commit] [--no-build-matched]
             # driver: smallest/least-coupled TUs first; full match.py [N/N] before and after,
             # build_matched.sh at the end; --commit (DIR must be a git worktree root): one
             # commit per passing TU with only its paths (TU, private headers, new headers)
Always point --root at a copy while other agents edit Source/ (see the doc).
"""
import argparse
import collections
import difflib
import json
import os
import re
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangast as C
import collect as K

REPO = C.ROOT
PY = os.path.join(REPO, "venv", "bin", "python")


# ------------------------------------------------------------------ source text helpers

class Src:
    """A file as latin-1 text (1 char = 1 byte, so clang byte columns index it directly)."""

    def __init__(self, root, rel):
        self.rel = rel
        self.path = os.path.join(root, rel)
        self.orig = open(self.path, "rb").read().decode("latin-1")
        self.starts = [0]
        for i, ch in enumerate(self.orig):
            if ch == "\n":
                self.starts.append(i + 1)
        self._macro = None

    def off(self, line, col):
        return self.starts[line - 1] + col - 1

    def line_of(self, off):
        lo, hi = 0, len(self.starts) - 1
        while lo < hi:
            mid = (lo + hi + 1) // 2
            if self.starts[mid] <= off:
                lo = mid
            else:
                hi = mid - 1
        return lo + 1

    def macro_lines(self):
        """Lines that belong to a #define (with continuations)."""
        if self._macro is None:
            s = set()
            lines = self.orig.split("\n")
            i = 0
            while i < len(lines):
                if re.match(r"^\s*#\s*define\b", lines[i]):
                    s.add(i + 1)
                    while lines[i].rstrip().endswith("\\") and i + 1 < len(lines):
                        i += 1
                        s.add(i + 1)
                i += 1
            self._macro = s
        return self._macro

    def tokens(self):
        """Identifier tokens outside comments, strings and char literals: [(start, end, text)]."""
        t = self.orig
        out = []
        i, n = 0, len(t)
        ident = re.compile(r"[A-Za-z_]\w*")
        while i < n:
            ch = t[i]
            if ch == "/" and t.startswith("//", i):
                j = t.find("\n", i)
                i = n if j < 0 else j
            elif ch == "/" and t.startswith("/*", i):
                j = t.find("*/", i + 2)
                i = n if j < 0 else j + 2
            elif ch in "\"'":
                j = i + 1
                while j < n and t[j] != ch:
                    if t[j] == "\\":
                        j += 1
                    elif t[j] == "\n":
                        break
                    j += 1
                i = j + 1
            elif ch.isalpha() or ch == "_":
                m = ident.match(t, i)
                out.append((i, m.end(), m.group(0)))
                i = m.end()
            elif ch.isdigit():
                m = re.compile(r"[\w.]+").match(t, i)
                i = m.end()
            else:
                i += 1
        return out

    def token_end(self, off):
        """End of the token starting at off (identifier, number, or one punctuator)."""
        m = re.compile(r"[A-Za-z_0-9]+").match(self.orig, off)
        return m.end() if m else off + 1


class Edit:
    __slots__ = ("file", "start", "end", "text", "group", "kind")

    def __init__(self, file, start, end, text, group, kind):
        self.file, self.start, self.end, self.text, self.group, self.kind = file, start, end, text, group, kind


def apply_edits(src, edits):
    """Apply enabled edits to one file; an edit inside an earlier accepted replacement is
    subsumed. Returns new text."""
    es = sorted(edits, key=lambda e: (e.start, -(e.end - e.start)))
    out, pos = [], 0
    last_end = -1
    for e in es:
        if e.start < last_end:
            continue                              # inside an accepted edit
        out.append(src.orig[pos:e.start])
        out.append(e.text)
        pos = e.end
        last_end = max(last_end, e.end if e.end > e.start else e.start + 0)
    out.append(src.orig[pos:])
    return "".join(out)


# ------------------------------------------------------------------ gate

FUNC_LINE = re.compile(r"^(MATCH|WIP)_FUNC 0x([0-9A-F]+) (?:(\S+): (OK|FAIL!|differs)"
                       r"(?:\s+\(ours \d+ bytes, original \d+, (\d+) instructions differ(?:, blk (\d+))?\))?|(.*))")


def run_match(root, tu):
    r = subprocess.run([PY, os.path.join(root, "Scripts", "match.py"), os.path.join(root, tu)],
                       cwd=root, capture_output=True, text=True)
    st = {}
    errs = []
    for l in r.stdout.splitlines():
        m = FUNC_LINE.match(l)
        if m:
            kind, va = m.group(1), int(m.group(2), 16)
            if m.group(4):
                st[va] = (kind, m.group(4) == "OK", int(m.group(5) or 0), int(m.group(6) or 0))
            else:
                st[va] = (kind, False, 10 ** 6, 10 ** 6)
        elif re.search(r"\berror\b", l):
            errs.append(l.strip())
    tail = [l for l in r.stdout.splitlines() if l.startswith("[")]
    return {"funcs": st, "errors": errs, "summary": tail[-1] if tail else r.stdout[-300:]}


def run_native(root, tu):
    """Native compile check; returns (ok, errors, defined symbols, undefined symbols)."""
    obj = os.path.join(root, "build", "types", "native_" + tu.replace("/", "_") + ".o")
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    cmd = C.native_cmd(root, os.path.join(root, tu))
    cmd[-1] = obj
    r = subprocess.run(cmd, cwd=root, capture_output=True, text=True)
    if r.returncode:
        return False, [l for l in r.stderr.splitlines() if "error" in l][:5], set(), set()
    d = subprocess.run(["nm", "-g", "-U", "-j", obj], capture_output=True, text=True).stdout.split()
    u = subprocess.run(["nm", "-u", "-j", obj], capture_output=True, text=True).stdout.split()
    os.remove(obj)
    return True, [], set(d), set(u)


def run_calls(root, tu):
    r = subprocess.run([PY, os.path.join(root, "Scripts", "check_calls.py"), os.path.join(root, tu)],
                       cwd=root, capture_output=True, text=True)
    m = re.search(r"(\d+) MATCH mismatches", r.stdout)
    return int(m.group(1)) if m else 10 ** 6


def compare(base, after):
    """Functions (VAs) that got worse; None key = compile failure."""
    bad = {}
    if after["errors"] and not base["errors"]:
        bad[None] = after["errors"][:5]
    for va, (kind, ok, nd, blk) in base["funcs"].items():
        a = after["funcs"].get(va)
        if a is None:
            bad[va] = "missing"
            continue
        _, ok2, nd2, blk2 = a
        if ok and not ok2:
            bad[va] = f"{kind} broke"
        elif not ok and (nd2 > nd or blk2 > blk):
            bad[va] = f"WIP worse ({nd}->{nd2}, blk {blk}->{blk2})"
    return bad


# ------------------------------------------------------------------ analysis

def norm(t):
    return K.norm_type(K.CC_ATTR.sub("", t or "")) if "(*" not in (t or "") else K.norm_type(t)


class TU:
    def __init__(self, root, db, tu, min_conf):
        self.root, self.db, self.tu, self.min_conf = root, db, tu, min_conf
        self.report = {"tu": tu, "views": {}, "casts": {"rewritten": 0, "skipped": collections.Counter()},
                       "dropped_casts": 0}
        out, err, deps = C.run(root, os.path.join(root, tu), "layout")
        self.deps = [d for d in (deps or []) if d.startswith("Source/")]
        ast, err, _ = C.run(root, os.path.join(root, tu), "ast")
        self.clang_errors = C.errors(err)
        self.ast = C.parse_ast(ast)
        hu = db["header_users"]
        self.scope = [tu] + [d for d in self.deps if d != tu and not d.endswith(".cpp")
                             and hu.get(d) == [tu] and not d.startswith("Source/types/")]
        self.srcs = {f: Src(root, f) for f in self.scope}

    def loc_file(self, loc):
        f = C.src_file(loc, self.root)
        return f if f in self.srcs else None


def analyze(t):
    db = t.db
    views, classes = db["views"], db["classes"]
    by_fn = {}
    for k, v in views.items():
        by_fn.setdefault((v["file"], v["name"]), k)
    # ---- records, member refs, uses
    recs = {}            # AST record addr -> info
    rec_by_name = {}     # name -> addr (top-level definitions visible in the TU)
    field_owner = {}     # FieldDecl addr -> (rec addr, field name)
    meth_owner = {}      # CXXMethodDecl addr -> (rec addr, method name)
    bodies = collections.defaultdict(list)   # rec name -> out-of-line method definitions
    sig = set()
    funcs = []           # (file, start line, end line, name)
    for n in t.ast.walk():
        k = n.kind
        if k in ("FunctionDecl", "CXXMethodDecl", "CXXConstructorDecl", "CXXDestructorDecl"):
            mi = C.meth_info(n)
            if mi and not K.under_c_linkage(n):
                sig |= K.type_idents(mi["type"])
            if mi and any(c.kind == "CompoundStmt" for c in n.children):
                f = C.src_file(n.b, t.root)
                if f in t.srcs and n.b and n.e:
                    funcs.append((f, n.b[1], n.e[1], mi["name"]))
                if "parent" in n.extra:
                    pm = re.search(r"parent (0x[0-9a-f]+)", n.extra)
                    if pm:
                        bodies[pm.group(1)].append(mi["name"])
        elif k == "VarDecl" and n.parent is not None and n.parent.kind in ("Root", "TranslationUnitDecl",
                                                                           "NamespaceDecl") \
                and not K.under_c_linkage(n):
            fi = C.field_info(n)
            if fi:
                sig |= K.type_idents(fi["type"])
        if k != "CXXRecordDecl":
            continue
        ri = C.rec_info(n)
        if not ri or "implicit" in ri["flags"] or not ri["name"]:
            continue
        if not ri["definition"]:
            continue
        f = C.src_file(n.loc, t.root)
        qn, scope = K.qualname(n)
        info = {"addr": n.addr, "name": qn, "bare": ri["name"], "tag": ri["tag"], "file": f, "node": n,
                "scope": scope, "key": by_fn.get((f, qn)), "fields": {}, "methods": {}}
        recs[n.addr] = info
        if scope == "top":
            rec_by_name[qn] = n.addr
        for c in n.children:
            if c.kind in ("FieldDecl", "IndirectFieldDecl"):
                fi = C.field_info(c)
                if fi and fi["name"]:
                    field_owner[c.addr] = (n.addr, fi["name"])
                    info["fields"][fi["name"]] = c.addr
            elif c.kind in ("CXXMethodDecl", "CXXConstructorDecl", "CXXDestructorDecl"):
                mi = C.meth_info(c)
                if mi and "implicit" not in mi["flags"]:
                    meth_owner[c.addr] = (n.addr, mi["name"])
                    info["methods"][mi["name"]] = (c.addr, mi["type"], any(x.kind == "CompoundStmt"
                                                                          for x in c.children), c.kind)
    # forward declarations (struct V;) in scope files
    fwd = collections.defaultdict(list)
    for n in t.ast.walk():
        if n.kind == "CXXRecordDecl":
            ri = C.rec_info(n)
            if ri and not ri["definition"] and "implicit" not in ri["flags"] and ri["name"]:
                f = t.loc_file(n.loc)
                if f and n.parent is not None and n.parent.kind in ("Root", "TranslationUnitDecl"):
                    fwd[ri["name"]].append(n)
    member_refs = collections.defaultdict(list)   # rec addr -> [(member name, loc, kind)]
    uses_value = collections.defaultdict(list)    # rec name -> reasons size matters
    casts = []           # CStyleCastExpr nodes to record pointers
    derefs = []          # byte-offset deref nodes
    for n in t.ast.walk():
        k = n.kind
        if k == "MemberExpr":
            m = re.search(r"(?:->|\.)(~?\w+) (0x[0-9a-f]+)\s*$", n.rest)
            if m:
                d = m.group(2)
                if d in field_owner:
                    member_refs[field_owner[d][0]].append((m.group(1), n.e, "field", d))
                elif d in meth_owner:
                    member_refs[meth_owner[d][0]].append((m.group(1), n.e, "method", d))
        elif k == "UnaryExprOrTypeTraitExpr":
            m = re.search(r"(sizeof|__alignof|alignof)\s+'([^']*)'", n.rest)
            ty = m.group(2) if m else (n.children[0].strip().type()[1] if n.children else None)
            for idn in K.type_idents(ty or ""):
                uses_value[idn].append(f"sizeof at {t.loc_file(n.b)}:{n.b[1] if n.b else '?'}")
        elif k in ("VarDecl", "FieldDecl", "ParmVarDecl"):
            fi = C.field_info(n)
            if fi:
                for idn in K.type_idents(fi["ctype"]):
                    if re.search(r"\b%s\b(?!\s*\*)" % re.escape(idn), C.strip_tag(fi["ctype"])) \
                            and not re.search(r"\b%s\b\s*&" % re.escape(idn), fi["ctype"]):
                        uses_value[idn].append(f"by value ({n.kind} {fi['name']})")
        elif k == "CXXNewExpr":
            ty = n.type()[1]
            for idn in K.type_idents(ty or ""):
                uses_value[idn].append("new")
        elif k in ("ArraySubscriptExpr",) and n.children:
            ty = n.children[0].strip().type()[1]
            if ty and K.ptr_record(ty):
                uses_value[K.ptr_record(ty)].append("p[i]")
        elif k == "BinaryOperator" and ("'+'" in n.rest or "'-'" in n.rest or "'+='" in n.rest or "'-='" in n.rest):
            ty = n.type()[1]
            if ty and K.ptr_record(ty):
                uses_value[K.ptr_record(ty)].append("pointer arithmetic")
        elif k == "UnaryOperator" and ("'++'" in n.rest or "'--'" in n.rest):
            ty = n.type()[1]
            if ty and K.ptr_record(ty):
                uses_value[K.ptr_record(ty)].append("pointer ++/--")
        elif k == "InitListExpr":
            ty = n.type()[1]
            for idn in K.type_idents(ty or ""):
                uses_value[idn].append("aggregate init")
        if k == "CStyleCastExpr" and "<BitCast>" in n.rest:
            casts.append(n)
        if k == "UnaryOperator" and "prefix '*'" in n.rest and n.children:
            derefs.append(n)
    t.recs, t.rec_by_name, t.member_refs, t.uses_value = recs, rec_by_name, member_refs, uses_value
    t.funcs, t.sig, t.fwd, t.casts, t.derefs, t.bodies = funcs, sig, fwd, casts, derefs, bodies


def target_def(t, cls):
    """(kind, fields {off: {name, ctype, rec}}, methods {addr: (name, type)}, include) for class cls."""
    db = t.db
    c = db["classes"][cls]
    if c["authoritative"]:
        v = db["views"][c["authoritative"]["key"]]
        fields = {}

        def add(vv, base_off, depth=0):
            for b in vv["bases"]:
                if b.get("key") in db["views"] and depth < 6:
                    add(db["views"][b["key"]], base_off + b.get("off", 0), depth + 1)
            for f in vv["fields"]:
                if f.get("bits"):
                    continue
                fields[base_off + f["off"]] = {"name": f["name"], "ctype": norm(f["ctype"]), "rec": f.get("rec"),
                                               "size": f["size"]}
        add(v, 0)
        meths = {}
        for m in v["methods"]:
            if m["addr"]:
                meths[m["addr"]] = (m["name"], m["type"], m["virtual"])
        return "auth", fields, meths, c["authoritative"]["include"]
    text, emitted, _, meths = K.render_header(cls, c, db["classes"])
    fields = {off: {"name": e["name"], "ctype": e["ctype"], "rec": None, "size": None} for off, e in emitted.items()}
    return "gen", fields, meths, c["header"]


def plan(t):
    """Decide which views to replace; build edit groups. Returns list of groups."""
    db = t.db
    views, classes = db["views"], db["classes"]
    rep = t.report["views"]
    cand = {}
    targets = {}
    for addr, r in t.recs.items():
        if r["file"] not in t.srcs or r["scope"] != "top":
            continue
        k = r["key"]
        name = r["name"]
        if not k:
            rep[name] = "not in layouts.json (stale: re-run collect.py)"
            continue
        v = views[k]
        cls = v["class"]
        if not cls:
            rep[name] = "unmapped"
            continue
        if v["confidence"] < t.min_conf:
            rep[name] = f"confidence {v['confidence']} < {t.min_conf} ({'; '.join(v['evidence'][:1])})"
            continue
        same = name == cls
        if same and classes[cls]["authoritative"] and classes[cls]["authoritative"]["key"] == k:
            continue                              # the authoritative definition itself
        node = r["node"]
        why = None
        bases = [c for c in node.children if c.kind in ("public", "private", "protected")]
        if bases:
            why = "has a base class"
        elif v["polymorphic"]:
            why = "polymorphic"
        elif any(m[2] for m in r["methods"].values()) or t.bodies.get(addr):
            why = "defines method bodies (mangled names of MATCH/WIP functions)"
        elif any(m[3] != "CXXMethodDecl" for m in r["methods"].values()):
            why = "declares a constructor/destructor"
        elif [c for c in node.children if c.kind in ("CXXRecordDecl",) and (C.rec_info(c) or {}).get("definition")
              and "implicit" not in (C.rec_info(c) or {}).get("flags", [])]:
            why = "nested record"
        elif [c for c in node.children if c.kind in ("VarDecl", "EnumDecl", "TypedefDecl", "FriendDecl")]:
            why = "static members / nested types"
        elif not same and r["bare"] in t.sig:
            why = "appears in a function signature or global's type (mangling)"
        if not why and not classes[cls]["authoritative"]:
            # the class has a shared-header definition under another name (C_TribeWorld is the
            # 0x62C9CC class): a generated <cls>.h would be a second definition of it
            other = [k for k in classes[cls]["views"] if k in views and views[k]["name"] != cls
                     and views[k].get("confidence", 0) >= 0.9 and views[k].get("scope") == "top"
                     and not views[k]["file"].endswith(".cpp")]
            if other:
                why = "class defined under another name in " + views[other[0]]["file"]
        if why:
            rep[name] = why + f" -> {cls}"
            continue
        if cls not in targets:
            targets[cls] = target_def(t, cls)
        cand[addr] = cls
    # outside the TU's files (shared headers) V's name must not occur: a shared header may
    # forward-declare V and rely on this TU to complete it
    outside = [d for d in t.deps if d not in t.srcs and C.in_scope(d)]
    otext = {}
    for addr in list(cand):
        nm = t.recs[addr]["bare"]
        for d in outside:
            if d not in otext:
                try:
                    otext[d] = open(os.path.join(t.root, d), errors="replace").read()
                except OSError:
                    otext[d] = ""
            if re.search(r"\b%s\b" % re.escape(nm), otext[d]):
                rep[t.recs[addr]["name"]] = f"also named in {d} (outside the TU's files)"
                del cand[addr]
                break

    def clash_pass():
        n0 = len(cand)
        # name clash: a class of the target's generated-header closure is already defined in the TU
        # by a record we don't replace
        for addr, cls in list(cand.items()):
            for c2 in gen_closure(t, cls) - {cls}:
                other = t.rec_by_name.get(c2)
                if other and other not in cand:
                    rep[t.recs[addr]["name"]] = f"{cls}'s header needs {c2}, which the TU defines locally " \
                                                f"({t.recs[other]['file']}:{t.recs[other]['node'].loc[1]})"
                    del cand[addr]
                    break
        for addr, cls in list(cand.items()):
            kind, fields, meths, inc = targets[cls]
            other = t.rec_by_name.get(cls)
            if kind == "gen" and other and other not in cand and other != addr:
                rep[t.recs[addr]["name"]] = f"{cls} is already defined in the TU ({t.recs[other]['file']})"
                del cand[addr]
            if kind == "auth":
                ak = classes[cls]["authoritative"]["key"]
                if other and t.recs[other]["key"] != ak and other not in cand:
                    rep[t.recs[addr]["name"]] = f"another {cls} definition is visible ({t.recs[other]['file']})"
                    del cand[addr]
        return len(cand) != n0

    # fixpoint: used members must exist in the target with the same final type
    cur = [None]
    vdeps = collections.defaultdict(set)

    def final_name(rec_key):
        """Name a record (by db key) has after the migration in this TU."""
        if rec_key is None:
            return None
        for a, c in cand.items():
            if t.recs[a]["key"] == rec_key:
                if cur[0] is not None and a != cur[0] and c != t.recs[a]["name"]:
                    vdeps[cur[0]].add(a)
                return c
        v = views.get(rec_key)
        return v["name"] if v else None

    def final_type(ct, rec_key, src_name):
        ct = norm(ct)
        fn = final_name(rec_key)
        if fn and src_name and fn != src_name:
            ct = re.sub(r"\b%s\b" % re.escape(src_name), fn, ct)
        return ct

    changed = True
    while changed:
        changed = clash_pass()
        for addr, cls in sorted(cand.items()):
            r = t.recs[addr]
            v = views[r["key"]]
            kind, fields, meths, inc = targets[cls]
            cur[0] = addr
            vdeps[addr] = set()
            vf = {f["name"]: f for f in v["fields"]}
            why = None
            used = {nm for nm, loc, kd, d in t.member_refs.get(addr, []) if kd == "field"}
            for nm in sorted(used):
                f = vf.get(nm)
                if f is None:
                    why = f"member {nm} not in layouts.json view"
                    break
                if f.get("bits"):
                    why = f"bitfield {nm}"
                    break
                tf = fields.get(f["off"])
                if tf is None:
                    why = f"{cls} has no field at +0x{f['off']:X} ({nm})" + (
                        " (authoritative " + classes[cls]["authoritative"]["file"] + ")" if kind == "auth" else "")
                    break
                src_rec = views.get(f.get("rec")) if f.get("rec") else None
                mine = final_type(f["ctype"], f.get("rec"), src_rec["name"].split("::")[-1] if src_rec else None)
                theirs = tf["ctype"]
                if kind == "auth" and tf.get("rec"):
                    tr = views.get(tf["rec"])
                    if tr:
                        theirs = final_type(tf["ctype"], tf["rec"], tr["name"].split("::")[-1])
                if mine != theirs:
                    why = f"+0x{f['off']:X} {nm}: {mine} vs {cls}.{tf['name']}: {theirs}"
                    break
            if not why:
                for nm, loc, kd, d in t.member_refs.get(addr, []):
                    if kd != "method":
                        continue
                    am = C.ADDR_SUFFIX.search(nm)
                    m2 = meths.get("0x" + am.group(1).upper()) if am else None
                    mine_t = r["methods"].get(nm, (None, ""))[1]
                    if not m2 or norm(m2[1]) != norm(mine_t) or (len(m2) > 2 and m2[2]):
                        why = f"calls {nm}, which {cls} does not declare with the same signature"
                        break
            if not why:
                vs = v["size"]
                cs = classes[cls]["size"] if kind == "gen" else views[classes[cls]["authoritative"]["key"]]["size"]
                if vs != cs and t.uses_value.get(r["bare"]):
                    why = f"size {vs} != {cls} {cs} and used by value: {t.uses_value[r['bare']][0]}"
            if why:
                t.report["views"][r["name"]] = why
                del cand[addr]
                changed = True
    t.cand, t.targets, t.vdeps = cand, targets, vdeps
    return build_groups(t)


def build_groups(t):
    db = t.db
    views, classes = db["views"], db["classes"]
    groups = {}
    edits = []
    included = set()
    for addr, cls in sorted(t.cand.items(), key=lambda x: (t.recs[x[0]]["file"], t.recs[x[0]]["node"].b[1])):
        r = t.recs[addr]
        g = f"view:{r['name']}->{cls}"
        kind, fields, meths, inc = t.targets[cls]
        src = t.srcs[r["file"]]
        n = r["node"]
        s = src.off(n.b[1], n.b[2])
        e = src.off(n.e[1], n.e[2]) + 1
        m = re.compile(r"\s*;").match(src.orig, e)
        if not m:
            t.report["views"][r["name"]] = "cannot find the end of the definition"
            continue
        e = m.end()
        # whole lines when the definition stands alone (keep a trailing comment's line break)
        ls = src.orig.rfind("\n", 0, s) + 1
        le = src.orig.find("\n", e)
        le = len(src.orig) if le < 0 else le
        text = f'#include "{inc}"'
        if not src.orig[ls:s].strip():
            s = ls
            tail = src.orig[e:le]
            if not tail.strip() or tail.strip().startswith("//"):
                e = le
                if e < len(src.orig):
                    e += 1                        # the line break too
                    text += "\n"
        ed = [Edit(r["file"], s, e, text, g, "def")]
        # forward declarations -> drop (the include comes first... unless the forward decl is earlier)
        for fn in t.fwd.get(r["bare"], []):
            f2 = t.loc_file(fn.loc)
            s2 = t.srcs[f2]
            a = s2.off(fn.b[1], fn.b[2])
            m2 = re.compile(r"(struct|class)\s+%s\s*;" % re.escape(r["bare"])).match(s2.orig, a)
            if not m2:
                continue
            repl = ""
            if f2 == r["file"] and a < s and text:
                repl = text.rstrip("\n")  # earlier forward decl: include goes there
                ed[0].text = ""
            ed.append(Edit(f2, a, m2.end(), repl, g, "fwd"))
        # token renames
        if r["bare"] != cls:
            for f2, s2 in t.srcs.items():
                toks = s2.tokens()
                for i, (a, b, txt) in enumerate(toks):
                    if txt != r["bare"]:
                        continue
                    prev = s2.orig[max(0, a - 2):a]
                    if prev.endswith(".") or prev.endswith("->"):
                        continue
                    ed.append(Edit(f2, a, b, cls, g, "rename"))
        # member renames
        vv = views[r["key"]]
        offs = {f["name"]: f["off"] for f in vv["fields"]}
        bad = None
        for nm, loc, kd, d in t.member_refs.get(addr, []):
            if kd == "field":
                new = fields[offs[nm]]["name"]
            else:
                am = C.ADDR_SUFFIX.search(nm)
                new = meths["0x" + am.group(1).upper()][0]
            if new == nm:
                continue
            f2 = t.loc_file(loc)
            if not f2:
                bad = f"member {nm} used outside the TU's files"
                break
            s2 = t.srcs[f2]
            if loc[1] in s2.macro_lines():
                bad = f"member {nm} used inside a macro body ({f2}:{loc[1]})"
                break
            a = s2.off(loc[1], loc[2])
            if s2.orig[a:a + len(nm)] != nm:
                bad = f"member {nm} at {f2}:{loc[1]} not found in the text"
                break
            ed.append(Edit(f2, a, a + len(nm), new, g, "member"))
        if bad:
            t.report["views"][r["name"]] = bad
            continue
        # casts to V* of something that already is a C* (or a view migrating to C)
        for n2 in t.casts:
            to = K.ptr_record(n2.type()[0])
            if to != r["bare"] or not n2.children:
                continue
            sub = n2.children[0].strip()
            fr = K.ptr_record(sub.type()[1] or sub.type()[0])
            if not fr:
                continue
            fr_addr = t.rec_by_name.get(fr)
            fr_final = t.cand.get(fr_addr, fr) if fr_addr else fr
            if fr_final != cls:
                continue
            f2 = t.loc_file(n2.b)
            if not f2 or not sub.b or n2.b[1] in t.srcs[f2].macro_lines():
                continue
            s2 = t.srcs[f2]
            a = s2.off(n2.b[1], n2.b[2])
            b = s2.off(sub.b[1], sub.b[2])
            if b <= a or not re.fullmatch(r"\(\s*(?:struct\s+|class\s+)?%s\s*\*\s*\)\s*" % re.escape(r["bare"]),
                                          s2.orig[a:b]):
                continue
            ed.append(Edit(f2, a, b, "", g, "dropcast"))
        groups[g] = {"kind": "view", "view": r["name"], "class": cls, "edits": ed, "addr": addr,
                     "lines": {(x.file, t.srcs[x.file].line_of(x.start)) for x in ed},
                     "closure": sorted(gen_closure(t, cls))}
        t.report["views"][r["name"]] = f"-> {cls} ({len([x for x in ed if x.kind == 'member'])} member renames, " \
                                       f"{len([x for x in ed if x.kind == 'dropcast'])} casts dropped)"
        if kind == "gen":
            groups[g]["header"] = cls
    # view -> view dependencies (a member's type relied on another view's rename)
    gby = {v["addr"]: g for g, v in groups.items() if v["kind"] == "view"}
    for g, v in groups.items():
        if v["kind"] == "view":
            v["deps"] = sorted(gby[a] for a in t.vdeps.get(v["addr"], ()) if a in gby)
            if any(a not in gby for a in t.vdeps.get(v["addr"], ())):
                v["deps"].append("<missing>")
    # byte-offset derefs
    for n in t.derefs:
        c = n.children[0].strip()
        h = deref_parts(c)
        if not h:
            continue
        x, off, ty = h
        xt = K.ptr_record(x.type()[1] or "")
        if not xt:
            continue
        xa = t.rec_by_name.get(xt)
        cls = None
        grp_dep = None
        if xa in t.cand:
            cls = t.cand[xa]
            grp_dep = next(gg for gg, v in groups.items() if v["view"] == t.recs[xa]["name"]) \
                if any(v["view"] == t.recs[xa]["name"] for v in groups.values()) else None
            if grp_dep is None:
                continue
        elif xt in db["classes"] and db["classes"][xt]["authoritative"] and xa and \
                t.recs[xa]["key"] == db["classes"][xt]["authoritative"]["key"]:
            cls = xt
        else:
            t.report["casts"]["skipped"]["base type not a canonical class"] += 1
            continue
        if cls not in t.targets:
            t.targets[cls] = target_def(t, cls)
        kind, fields, meths, inc = t.targets[cls]
        tf = fields.get(off)
        if not tf:
            t.report["casts"]["skipped"]["no field at offset"] += 1
            continue
        want = norm(ty)
        pr = K.ptr_record(ty)
        pa = t.rec_by_name.get(pr) if pr else None
        deps = [grp_dep] if grp_dep else []
        if pa in t.cand and t.cand[pa] != pr:
            pg = [gg for gg, v in groups.items() if v["kind"] == "view" and v["view"] == t.recs[pa]["name"]]
            if pg:
                want = re.sub(r"\b%s\b" % re.escape(pr), t.cand[pa], want)
                deps += pg
        if tf["ctype"] != want or "[" in tf["ctype"]:
            t.report["casts"]["skipped"]["field type differs"] += 1
            continue
        f2 = t.loc_file(n.b)
        if not f2 or not x.b or not x.e:
            t.report["casts"]["skipped"]["outside TU files"] += 1
            continue
        s2 = t.srcs[f2]
        if n.b[1] in s2.macro_lines() or x.b[1] in s2.macro_lines():
            t.report["casts"]["skipped"]["in a macro"] += 1
            continue
        a = s2.off(n.b[1], n.b[2])
        z = s2.token_end(s2.off(n.e[1], n.e[2]))
        xa_ = s2.off(x.b[1], x.b[2])
        xz = s2.token_end(s2.off(x.e[1], x.e[2]))
        txt = s2.orig[a:z]
        if not (a < xa_ < xz < z) or not re.fullmatch(
                r"\*\s*\(\s*[^()]*\*\s*\)\s*\(\s*\(\s*(?:unsigned\s+)?char\s*\*\s*\)\s*"
                + re.escape(s2.orig[xa_:xz]) + r"\s*\+\s*(?:0x[0-9a-fA-F]+|\d+)\s*\)", txt):
            t.report["casts"]["skipped"]["text does not match the pattern"] += 1
            continue
        xtxt = s2.orig[xa_:xz]
        simple = re.fullmatch(r"[A-Za-z_]\w*(\s*(->|\.)\s*[A-Za-z_]\w*|\s*\[[^\[\]]*\])*", xtxt)
        g = f"cast:{f2}:{n.b[1]}:{n.b[2]}"
        ed = [Edit(f2, a, xa_, "" if simple else "(", g, "castpre"),
              Edit(f2, xz, z, ("" if simple else ")") + "->" + tf["name"], g, "castpost")]
        groups[g] = {"kind": "cast", "edits": ed, "deps": deps, "class": cls,
                     "lines": {(f2, s2.line_of(a))}}
        t.report["casts"]["rewritten"] += 1
    return groups


def deref_parts(c):
    """c = CStyleCastExpr 'T *' over ((char*)X + N) -> (X node, N, T)."""
    if c is None or c.kind != "CStyleCastExpr" or not c.children:
        return None
    ty = c.type()[1]
    if not ty or not ty.strip().endswith("*"):
        return None
    b = c.children[0].strip()
    if b.kind != "BinaryOperator" or "'+'" not in b.rest or len(b.children) != 2:
        return None
    if C.strip_tag(b.type()[1] or "") not in ("char *", "unsigned char *"):
        return None
    lhs, rhs = b.children[0].strip(), b.children[1].strip()
    if rhs.kind != "IntegerLiteral" or lhs.kind != "CStyleCastExpr" or not lhs.children:
        return None
    m = re.search(r"'[^']*' (\d+)$", rhs.rest)
    if not m:
        return None
    x = lhs.children[0].strip(("ParenExpr", "ImplicitCastExpr"))
    return x, int(m.group(1)), ty.strip()[:-1].strip()


# ------------------------------------------------------------------ run

def render(t, groups, enabled):
    out = {}
    for f, s in t.srcs.items():
        es = [e for g in enabled for e in groups[g]["edits"] if e.file == f]
        if es:
            out[f] = apply_edits(s, es)
    return out


def write_files(t, texts):
    for f, s in t.srcs.items():
        data = texts.get(f, s.orig)
        open(s.path, "wb").write(data.encode("latin-1"))


def gen_closure(t, cls):
    """Generated classes whose headers including cls's generated header pulls in (cls included);
    empty for a class with an authoritative header."""
    db = t.db
    out, todo = set(), [cls]
    while todo:
        c = todo.pop()
        cc = db["classes"].get(c)
        if c in out or not cc or cc["authoritative"]:
            continue
        out.add(c)
        _, _, incs, _ = K.render_header(c, cc, db["classes"])
        for inc in incs:
            for c2, x in db["classes"].items():
                if x["header"] == inc:
                    todo.append(c2)
    return out


def install_headers(t, groups, enabled):
    """Write generated headers the enabled groups need (and their generated dependencies)."""
    db = t.db
    need = {groups[g]["header"] for g in enabled if groups[g].get("header")}
    done, written = set(), []
    while need:
        cls = need.pop()
        if cls in done:
            continue
        done.add(cls)
        c = db["classes"][cls]
        text, emitted, incs, _ = K.render_header(cls, c, db["classes"])
        p = os.path.join(t.root, "Source", c["header"])
        os.makedirs(os.path.dirname(p), exist_ok=True)
        if not os.path.exists(p) or open(p).read() != text:
            open(p, "w").write(text)
            written.append(p)
        for inc in incs:
            for c2, cc in db["classes"].items():
                if cc["header"] == inc and not cc["authoritative"]:
                    need.add(c2)
    return written


def func_ranges_of(t, vas):
    """{va: (file, l0, l1)} for marked functions (name suffix _ADDR)."""
    out = {}
    for f, l0, l1, name in t.funcs:
        m = C.ADDR_SUFFIX.search(name)
        if m and int(m.group(1), 16) in vas:
            out[int(m.group(1), 16)] = (f, l0, l1)
    return out


def migrate(root, db, tu, args):
    t0 = time.time()
    t = TU(root, db, tu, args.min_conf)
    if t.clang_errors and args.strict_clang:
        t.report["result"] = "skipped: clang errors"
        return t.report
    analyze(t)
    groups = plan(t)
    enabled = set(groups)
    while True:
        keep = {g for g in enabled if all(d in enabled for d in groups[g].get("deps", []))}
        if keep == enabled:
            break
        enabled = keep
    rep = t.report
    rep["groups"] = len(enabled)
    if not enabled:
        rep["result"] = "nothing to do"
        rep["seconds"] = round(time.time() - t0, 1)
        return rep
    texts = render(t, groups, enabled)
    if args.dry:
        for f, new in texts.items():
            sys.stdout.writelines(difflib.unified_diff(t.srcs[f].orig.splitlines(True), new.splitlines(True),
                                                       "a/" + f, "b/" + f))
        rep["result"] = "dry run"
        return rep
    base = run_match(root, tu) if not args.no_gate else None
    base_native, _, base_def, base_undef = run_native(root, tu) if not args.no_gate else (True, [], set(), set())
    base_calls = run_calls(root, tu) if not args.no_gate else 0
    written = []
    for rnd in range(args.rounds + 1):
        texts = render(t, groups, enabled)
        write_files(t, texts)
        written = install_headers(t, groups, enabled)
        if args.no_gate:
            rep["result"] = "rewritten (no gate)"
            break
        after = run_match(root, tu)
        bad = compare(base, after)
        nat_ok, nat_err, now_def, now_undef = run_native(root, tu)
        if base_native and not nat_ok:
            bad["native"] = nat_err
        elif base_native and now_def != base_def:
            # a defined (mangled) name changed: callers in other TUs / matched_*.cpp would miss it
            bad["symbols"] = sorted(base_def ^ now_def)[:8]
        if not bad:
            calls = run_calls(root, tu)
            if calls > base_calls:
                bad["check_calls"] = f"{base_calls} -> {calls} MATCH mismatches"
        if not bad:
            rep["result"] = "OK"
            rep["match"] = after["summary"]
            if base_native:
                rep["undefined_symbols"] = {"added": len(now_undef - base_undef),
                                            "removed": len(base_undef - now_undef)}
            break
        rep.setdefault("rounds", []).append({str(k if not isinstance(k, int) else f"0x{k:X}"): v
                                             for k, v in bad.items()})
        if rnd == args.rounds:
            break
        # drop groups touching failing functions / error lines (on a compile failure every
        # function is "missing": use the error lines only)
        drop = set()
        failed = {k for k in bad if isinstance(k, int)}
        if None in bad or "native" in bad:
            failed = {k for k in failed if bad[k] != "missing"}
        ranges = func_ranges_of(t, failed)
        for va, (f, l0, l1) in ranges.items():
            for g in enabled:
                if any(ff == f and l0 <= ln <= l1 for ff, ln in groups[g]["lines"]):
                    drop.add(g)
        for key in ("native", None):
            for line in bad.get(key, []) or []:
                m = re.search(r"([\w./\\-]+\.(?:cpp|hpp|h))[(:](\d+)", line)
                if m:
                    fn = m.group(1).replace("\\", "/")
                    fn = fn[fn.find("Source/"):] if "Source/" in fn else fn
                    ln = int(m.group(2))
                    for g in enabled:
                        if any(ff == fn and abs(ln - l) <= 0 for ff, l in groups[g]["lines"]):
                            drop.add(g)
                    hit = [g for g in enabled if any(fn.endswith(db["classes"][c2]["header"])
                                                     for c2 in groups[g].get("closure", []))]
                    drop.update(hit)
        for sym in bad.get("symbols", []):
            for g in enabled:
                v = groups[g]
                if v["kind"] == "view" and (v["view"] in sym or v["class"] in sym):
                    drop.add(g)
        if not drop:
            # unknown culprit: drop the cast rewrites first, then everything
            casts = {g for g in enabled if groups[g]["kind"] == "cast"}
            drop = casts if casts and len(casts) < len(enabled) else set(enabled)
        enabled -= drop
        while True:
            keep = {g for g in enabled if all(d in enabled for d in groups[g].get("deps", []))}
            if keep == enabled:
                break
            enabled = keep
        rep.setdefault("dropped", []).extend(sorted(drop))
        if not enabled:
            break
    if rep.get("result") != "OK" or not enabled:
        write_files(t, {})
        for p in written:
            if os.path.exists(p) and not inc_user(t.root, p, tu):
                os.remove(p)
        rep["result"] = rep.get("result") if rep.get("result") == "OK" else "restored"
        enabled = set()
    rep["views_replaced"] = sorted(groups[g]["view"] + " -> " + groups[g]["class"] for g in enabled
                                   if groups[g]["kind"] == "view")
    rep["casts_rewritten"] = sum(1 for g in enabled if groups[g]["kind"] == "cast")
    rep["casts_dropped"] = sum(1 for g in enabled for e in groups[g]["edits"] if e.kind == "dropcast")
    rep["member_renames"] = sum(1 for g in enabled for e in groups[g]["edits"] if e.kind == "member")
    rep["headers"] = sorted({db["classes"][groups[g]["class"]]["header"] for g in enabled
                             if groups[g].get("header")})
    rep["files"] = sorted({e.file for g in enabled for e in groups[g]["edits"]})
    rep["seconds"] = round(time.time() - t0, 1)
    rep["casts"]["skipped"] = dict(rep["casts"]["skipped"])
    return rep


def inc_user(root, header, tu):
    """True if some other TU (not tu) includes the generated header already."""
    rel = os.path.relpath(header, os.path.join(root, "Source"))
    r = subprocess.run(["grep", "-rlF", f'#include "{rel}"', os.path.join(root, "Source")],
                       capture_output=True, text=True)
    return any(os.path.relpath(p, root) != tu for p in r.stdout.split())


# ------------------------------------------------------------------ driver

def order_tus(root, db):
    """Smallest / least-coupled first: few views seen elsewhere, few lines."""
    tus = collections.Counter()
    for v in db["views"].values():
        for t in v["tus"]:
            tus[t] += 0
    score = []
    for t in tus:
        p = os.path.join(root, t)
        if not os.path.exists(p):
            continue
        lines = sum(1 for _ in open(p, "rb"))
        shared = len([h for h, u in db["header_users"].items() if t in u and len(u) > 1])
        score.append((lines + 50 * shared, t))
    return [t for _, t in sorted(score)]


def git(root, *a):
    return subprocess.run(["git", *a], cwd=root, capture_output=True, text=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tus", nargs="*")
    ap.add_argument("--root", default=REPO, help="tree to rewrite (a copy: see docs/type_consolidation.md)")
    ap.add_argument("--layouts", default=os.path.join(REPO, "data", "types", "layouts.json"))
    ap.add_argument("--dry", action="store_true", help="print the diff, change nothing")
    ap.add_argument("--no-gate", action="store_true")
    ap.add_argument("--min-conf", type=float, default=0.6,
                    help="minimum mapping confidence (0.5 admits cast-edge and synthetic pointee mappings)")
    ap.add_argument("--rounds", type=int, default=4)
    ap.add_argument("--strict-clang", action="store_true", help="skip TUs clang reports errors in")
    ap.add_argument("--all", action="store_true", help="every TU, ordered smallest/least-coupled first")
    ap.add_argument("--limit", type=int)
    ap.add_argument("--commit", action="store_true", help="--all: commit each passing TU (+ its headers)")
    ap.add_argument("--no-build-matched", action="store_true",
                    help="--all: skip build_matched.sh at the end (it regenerates Scripts/matched_*.cpp)")
    ap.add_argument("--json", help="write the per-TU reports here")
    a = ap.parse_args()
    root = os.path.abspath(a.root)
    db = json.load(open(a.layouts))
    tus = [os.path.relpath(os.path.abspath(x), root) if os.path.exists(x) else x for x in a.tus]
    if a.all:
        tus = order_tus(root, db)
    if a.limit:
        tus = tus[:a.limit]
    if root == REPO and not a.dry and not os.environ.get("TYPES_ALLOW_REPO"):
        sys.exit("refusing to rewrite the shared tree: pass --root <copy> (or set TYPES_ALLOW_REPO=1 once "
                 "the other agents are paused)")
    if a.commit:
        top = git(root, "rev-parse", "--show-toplevel").stdout.strip()
        if os.path.realpath(top) != os.path.realpath(root):
            sys.exit(f"--commit needs --root to be a git worktree root ({root} is inside {top})")
    def full_match():
        r = subprocess.run([PY, os.path.join(root, "Scripts", "match.py")], cwd=root, capture_output=True, text=True)
        m = [l for l in r.stdout.splitlines() if l.startswith("[")]
        return m[-1] if m else r.stdout[-300:]
    before = full_match() if a.all and not a.dry else None
    if before:
        print("full match.py before:", before, flush=True)
    reports = []
    for tu in tus:
        rep = migrate(root, db, tu, a)
        reports.append(rep)
        line = (f"{tu}: {rep['result']}  views {len(rep.get('views_replaced', []))}, casts "
                f"{rep.get('casts_rewritten', 0)} rewritten / {rep.get('casts_dropped', 0)} dropped, "
                f"{rep.get('member_renames', 0)} member renames, {rep.get('seconds', 0)}s")
        print(line, flush=True)
        if a.commit and rep["result"] == "OK" and rep.get("files"):
            # only this TU's paths: `git commit -- <paths>` leaves anything else staged alone
            paths = rep["files"] + [os.path.join("Source", h) for h in rep["headers"]]
            git(root, "add", "--", *paths)
            msg = (f"types: {tu} onto canonical layouts ({len(rep['views_replaced'])} views, "
                   f"{rep['casts_rewritten']} byte-offset casts)\n\n{rep.get('match', '')}\n\n"
                   "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>")
            r = git(root, "commit", "-q", "-m", msg, "--", *paths)
            if r.returncode:
                print("  commit failed:", r.stderr.strip()[:200])
    if a.all and not a.dry:
        after = full_match()
        print("full match.py after:", after)
        nb = re.match(r"\[(\d+)/(\d+)\]", before or "")
        na = re.match(r"\[(\d+)/(\d+)\]", after or "")
        if not (na and na.group(1) == na.group(2) and (not nb or int(na.group(1)) >= int(nb.group(1)))):
            print("FULL MATCH REGRESSED: inspect before committing anything else")
        ok_n = sum(1 for r in reports if r["result"] == "OK")
        print(f"{ok_n}/{len(reports)} TUs rewritten; views {sum(len(r.get('views_replaced', [])) for r in reports)}, "
              f"byte-offset casts {sum(r.get('casts_rewritten', 0) for r in reports)}, view casts dropped "
              f"{sum(r.get('casts_dropped', 0) for r in reports)}")
        if not a.no_build_matched:
            r = subprocess.run(["sh", os.path.join(root, "Scripts", "build_matched.sh")], cwd=root,
                               capture_output=True, text=True)
            print("build_matched.sh:", "\n".join(l for l in r.stdout.splitlines() if any(k in l for k in ("matched TUs", "FAIL", "stubs", "linked"))))
    if a.json:
        json.dump(reports, open(a.json, "w"), indent=1, default=str)
    if len(tus) == 1 and not a.json:
        print(json.dumps(reports[0], indent=1, default=str))


if __name__ == "__main__":
    main()

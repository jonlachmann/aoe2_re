#!/usr/bin/env python3
"""Coordinated renames across the reconstructed tree (docs/type_consolidation.md, "Renames").

Every operation is atomic: all files or none. References are found with the clang AST
(Scripts/types/clangast.py; guest ABI pass plus a -DMATCHED_NATIVE pass, so code under either
side of `#ifdef MATCHED_NATIVE` is seen; Source/host/matched_pe_aliases.cpp too), never by regex,
except `class`, which renames the identifier token everywhere (code and macro bodies, not
comments/strings: type names have no locations in the AST dump).

  rename.py class OLD NEW [--files]
        rename a class/struct in Source/ (all TUs, headers, host files). --files also renames
        <OLD>.hpp/.cpp/_views.hpp next to its definition (git mv) and the #include lines.
  rename.py member CLASS OLD NEW
        rename a field or method of CLASS: its declaration(s), out-of-line definition, overrides
        in subclasses and every MemberExpr/DeclRefExpr that binds to it (through CLASS or any
        subclass).
  rename.py move-method CLASS::Name_ADDR NEWCLASS [--name NEW] [--tu FILE]
        move a non-virtual method to the class it belongs to: drop its declaration from CLASS,
        declare it in NEWCLASS (or reuse NEWCLASS's declaration with the same _ADDR suffix),
        requalify the definition, rewrite the body's `this` member accesses to NEWCLASS's
        members at the same offset/type (array members as `arr[i]`), and every caller's object
        expression (`(CLASS*)x` casts -> `(NEWCLASS*)x`, other objects wrapped in a cast).
        --tu also moves the body (with its marker and comment block) into FILE in address order;
        if the gate fails there it is retried with the body left in place (VC6 per-TU state).
  rename.py param 0xADDR INDEX TYPE [--force]
        change parameter INDEX (1-based) of every declaration of the function with suffix _ADDR
        (or the body under MATCH_FUNC/WIP_FUNC(0xADDR), for ctors) to TYPE. In the body
        `*(OLD*)&field = param` becomes `field = param` when field has TYPE; at call sites
        `*(OLD*)&x` becomes `x` when x has TYPE, a literal 0 stays, another OLD lvalue becomes
        `*(TYPE*)&x`; anything else (a TYPE value that was converted, other uses of the param in
        the body) changes semantics and stops the operation unless --force.
  rename.py fold CLASS VIEW [VIEW...] [--down D1,D2]
        replace views (polymorphic too) by CLASS: members by offset / vftable index / _ADDR suffix,
        derived-class members through downcasts, other-view pointees through casts
        (docs/type_consolidation.md, "Cleanup batch 2").
  rename.py uncast CLASS [CLASS...]
        drop `((CLASS*)x)` casts whose operand already is a CLASS* (no-op casts folds leave behind).
  rename.py base CLASS NEWBASE
        change CLASS's base class. CLASS's own fields below sizeof(NEWBASE) must exist in NEWBASE
        at the same offset and type (their uses are renamed to NEWBASE's names); fields of the
        old base that CLASS code uses and NEWBASE lacks must lie at/after sizeof(NEWBASE) and
        become CLASS fields; pads are rebuilt so every remaining field keeps its offset.

Common options: --root DIR (default: the tree this script lives in; the main checkout is
refused unless TYPES_ALLOW_REPO=1), --dry (print the diff), --no-gate, --commit MSG (root must
be a linked git worktree: commits exactly the touched paths), -j N.

Gate (unless --no-gate): full match.py before and after (every MATCH still OK, no WIP's
instruction/block distance worse, no function lost: functions are keyed by the `_ADDR` suffix,
so renamed symbols are fine), check_calls.py (MATCH mismatches not above the baseline), the
native clang compile of every TU whose include closure has a changed file, and build_matched.sh
(every matched TU compiles, the PE alias TU compiles, the all-objects link succeeds; it
regenerates Scripts/matched_*.cpp, which are not committed). On a failure every file is
restored.
"""
import argparse
import collections
import difflib
import glob
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangast as C
import migrate as G
import classnames as CN

HERE_ROOT = C.ROOT
PY = os.path.join(HERE_ROOT, "venv", "bin", "python")
SUFFIX = re.compile(r"_([0-9A-Fa-f]{6})$")
MARKER = re.compile(r"\b(MATCH|WIP)_FUNC\(\s*0x([0-9A-Fa-f]+)\s*\)")
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)


class Fail(Exception):
    pass


# ------------------------------------------------------------------ workspace

class Ws:
    def __init__(self, root, jobs):
        self.root = os.path.abspath(root)
        self.jobs = jobs
        self._src = {}
        self._incs = None

    def src(self, rel):
        s = self._src.get(rel)
        if s is None:
            s = self._src[rel] = G.Src(self.root, rel)
        return s

    def reset(self):
        self._src = {}
        self._incs = None

    def tus(self):
        out = []
        for p in glob.glob(os.path.join(self.root, "Source", "**", "*.cpp"), recursive=True):
            rel = os.path.relpath(p, self.root)
            if rel.startswith(("Source/lifted/", "Source/host/", "Source/types/")):
                continue
            out.append(rel)
        host = "Source/host/matched_pe_aliases.cpp"
        if os.path.exists(os.path.join(self.root, host)):
            out.append(host)
        return sorted(out)

    def files(self):
        out = []
        for ext in ("cpp", "hpp", "h"):
            for p in glob.glob(os.path.join(self.root, "Source", "**", "*." + ext), recursive=True):
                rel = os.path.relpath(p, self.root)
                if not rel.startswith("Source/lifted/"):
                    out.append(rel)
        return sorted(set(out))

    def resolve_inc(self, frm, name):
        cands = [os.path.join(os.path.dirname(frm), name)] + [os.path.join(d, name) for d in C.INC_DIRS]
        for c in cands:
            c = os.path.normpath(c)
            if os.path.exists(os.path.join(self.root, c)):
                return c
        return None

    def includes(self):
        """file -> set of files it includes directly (Source only)."""
        if self._incs is None:
            inc = {}
            for f in self.files():
                txt = open(os.path.join(self.root, f), "rb").read().decode("latin-1")
                s = set()
                for n in INCLUDE.findall(txt):
                    r = self.resolve_inc(f, n)
                    if r and not r.startswith("Source/lifted/"):
                        s.add(r)
                inc[f] = s
            self._incs = inc
        return self._incs

    def closure(self, tu):
        inc = self.includes()
        seen, st = set(), [tu]
        while st:
            f = st.pop()
            if f in seen:
                continue
            seen.add(f)
            st.extend(inc.get(f, ()))
        return seen

    def users(self, files):
        """TUs whose include closure contains any of files."""
        files = set(files)
        return [t for t in self.tus() if self.closure(t) & files]

    def mentioning(self, ident):
        """TUs whose closure has a file containing the identifier."""
        pat = re.compile(r"\b%s\b" % re.escape(ident))
        hit = [f for f in self.files() if pat.search(open(os.path.join(self.root, f), "rb").read().decode("latin-1"))]
        return self.users(hit), hit


# ------------------------------------------------------------------ AST (worker side)

def ast_cmd(root, tu, mode):
    if mode == "guest":
        return [C.CLANG] + C.guest_flags(root) + ["-Xclang", "-ast-dump", tu]
    cmd = [C.CLANG, "-x", "c++", "-std=c++98", "-w", "-fms-extensions", "-fsyntax-only",
           "-Wno-cast-pointer-to-smaller-type", "-fno-color-diagnostics", "-ferror-limit=0"]
    if mode == "native":
        cmd.append("-DMATCHED_NATIVE")
    for d in C.INC_DIRS:
        cmd += ["-I", os.path.join(root, d)]
    return cmd + ["-Xclang", "-ast-dump", tu]


def load_ast(root, tu, mode):
    r = subprocess.run(ast_cmd(root, tu, mode), cwd=root, capture_output=True)
    return C.parse_ast(r.stdout.decode("utf-8", "replace")), C.errors(r.stderr.decode("utf-8", "replace"))


ADDR_TAIL = re.compile(r"(?:->|\.)(~?\w+) (0x[0-9a-f]+)\s*$")
DREF = re.compile(r"\b(?:Function|CXXMethod|Var|Field|CXXConstructor|ParmVar|EnumConstant) (0x[0-9a-f]+) '([^']*)'")


def name_of(n):
    """Declared name of a decl node."""
    if n.kind in ("CXXRecordDecl", "RecordDecl"):
        i = C.rec_info(n)
        return i["name"] if i else None
    if n.kind in ("FieldDecl", "VarDecl", "ParmVarDecl"):
        i = C.field_info(n)
        return i["name"] if i else None
    if n.kind in ("CXXMethodDecl", "FunctionDecl", "CXXConstructorDecl", "CXXDestructorDecl"):
        i = C.meth_info(n)
        return i["name"] if i else None
    return None


def decl_type(n):
    m = re.search(r"'([^']*)'(?::'([^']*)')?", n.rest)
    return (m.group(1), m.group(2) or m.group(1)) if m else (None, None)


def parent_ref(n, key):
    m = re.search(r"\b%s (0x[0-9a-f]+)" % key, n.extra or "")
    return m.group(1) if m else None


class Tree:
    """One parsed TU with indexes."""

    def __init__(self, root, tu, mode):
        self.root, self.tu, self.mode = root, tu, mode
        self.top, self.errors = load_ast(root, tu, mode)
        self.by_addr = {}
        self.records = {}        # name -> [definition nodes]
        for n in self.top.walk():
            if n.addr:
                self.by_addr[n.addr] = n
            if n.kind in ("CXXRecordDecl", "RecordDecl"):
                i = C.rec_info(n)
                if i and i["definition"] and i["name"] and n.parent and n.parent.kind in ("TranslationUnitDecl",
                                                                                           "NamespaceDecl",
                                                                                           "LinkageSpecDecl"):
                    self.records.setdefault(i["name"], []).append(n)

    def loc(self, loc, name=None):
        """(rel, off) of a location, verified against name when given; None if outside the tree."""
        f = C.src_file(loc, self.root)
        if not f or not f.startswith("Source/") or f.startswith("Source/lifted/"):
            return None
        try:
            s = G.Src(self.root, f) if f not in _SRC else _SRC[f]
        except OSError:
            return None
        _SRC[f] = s
        off = s.off(loc[1], loc[2])
        if name is not None and s.orig[off:off + len(name)] != name:
            return ("?", f, off)
        return (f, off)

    def text(self, f, a, b):
        return _SRC[f].orig[a:b]


_SRC = {}


def tok_end(f, off):
    return _SRC[f].token_end(off)


def node_span(t, n):
    """(file, start, end) of an expression node's source text, None if not in the tree."""
    if not n.b or not n.e:
        return None
    a = t.loc(n.b)
    b = t.loc(n.e)
    if not a or not b or a[0] == "?" or b[0] == "?" or a[0] != b[0] or a[1] > b[1]:
        return None
    s = _SRC[a[0]]
    ml = s.macro_lines()
    if (s.line_of(a[1]) in ml) != (s.line_of(b[1]) in ml):
        return None                       # one end is a macro's spelling (e.g. `G->f` with #define G ...)
    return a[0], a[1], tok_end(b[0], b[1])


def strip(n):
    while n.kind in ("ImplicitCastExpr", "ParenExpr") and n.children:
        n = n.children[0]
    return n


def is_this(n):
    n = strip(n)
    return n.kind == "CXXThisExpr"


def ast_job(args):
    """Worker: run one op's scan on one TU/mode. Returns {"edits": [...], "notes": [...], "fail": [...]}"""
    root, tu, mode, op = args
    _SRC.clear()
    t = Tree(root, tu, mode)
    out = {"edits": [], "notes": [], "fail": [], "tu": tu, "mode": mode, "errors": t.errors[:3], "info": {}}
    try:
        SCAN[op["op"]](t, op, out)
    except Fail as e:
        out["fail"].append(str(e))
    return out


def E(out, f, a, b, text, why):
    out["edits"].append((f, a, b, text, why))


# ---- member

def member_decls(t, cls, name, extra_names=()):
    """addrs of CLASS::name (in-class decls, out-of-line defs, redecls, overrides in subclasses)."""
    recs = {r.addr for r in t.records.get(cls, [])}
    found = set()
    for r in t.records.get(cls, []):
        for c in r.children:
            if name_of(c) == name and c.kind in ("FieldDecl", "VarDecl", "CXXMethodDecl", "FunctionDecl",
                                                 "CXXConstructorDecl"):
                found.add(c.addr)
    for n in t.top.walk():
        if n.kind in ("CXXMethodDecl", "VarDecl", "CXXConstructorDecl") and parent_ref(n, "parent") in recs \
                and name_of(n) == name:
            found.add(n.addr)
    changed = True
    while changed:
        changed = False
        for n in t.top.walk():
            if n.addr in found:
                continue
            if n.kind in ("CXXMethodDecl", "VarDecl", "FunctionDecl") and parent_ref(n, "prev") in found:
                found.add(n.addr)
                changed = True
            elif n.kind == "CXXMethodDecl":
                for c in n.children:
                    if c.kind == "Overrides" and any(a in found for a in re.findall(r"0x[0-9a-f]+", c.rest)):
                        found.add(n.addr)
                        changed = True
                        break
    return found


def refs_to(t, addrs):
    """MemberExpr / DeclRefExpr nodes binding to one of addrs: [(node, member name)]."""
    out = []
    for n in t.top.walk():
        if n.kind == "MemberExpr":
            m = ADDR_TAIL.search(n.rest)
            if m and m.group(2) in addrs:
                out.append((n, m.group(1)))
        elif n.kind == "DeclRefExpr":
            m = DREF.search(n.rest)
            if m and m.group(1) in addrs:
                out.append((n, m.group(2)))
    return out


def scan_member(t, op, out):
    cls, old, new = op["cls"], op["old"], op["new"]
    if not t.records.get(cls):
        return
    addrs = member_decls(t, cls, old)
    if not addrs:
        return
    out["info"]["found"] = True
    for a in addrs:
        n = t.by_addr[a]
        nm = name_of(n)
        L = t.loc(n.loc, nm)
        if L and L[0] == "?":
            out["fail"].append("%s: declaration of %s at %s:%d not at its spelling" % (t.tu, nm, L[1], L[2]))
        elif L:
            E(out, L[0], L[1], L[1] + len(nm), new if nm == old else nm, "decl")
    for c in t.top.walk():
        if c.kind == "CXXCtorInitializer" and any(x in c.rest for x in addrs):
            out["fail"].append("%s: mem-initializer of %s (no location in the dump; rename by hand)" % (t.tu, old))
    for n, nm in refs_to(t, addrs):
        L = t.loc(n.e or n.b, nm)
        if not L:
            continue
        if L[0] == "?":
            out["fail"].append("%s: reference to %s at %s:%d not at its spelling (macro?)" % (t.tu, nm, L[1], L[2]))
            continue
        E(out, L[0], L[1], L[1] + len(nm), new if nm == old else nm, "ref")


# ---- move-method

def flat_layout(lay, name, base=0, via=None, depth=0):
    """[(abs off, field name, type, declaring record)] through bases."""
    r = lay.get(name)
    if r is None or depth > 12:
        return []
    out = []
    for m in r["members"]:
        if m["kind"] == "base":
            out += flat_layout(lay, C.strip_tag(m["type"]), base + m["off"], name, depth + 1)
        elif m["kind"] == "field" and m.get("name"):
            out.append((base + m["off"], m["name"], m["type"], name))
    return out


def chain(lay, name, depth=0):
    r = lay.get(name)
    if r is None or depth > 12:
        return [name]
    out = [name]
    for m in r["members"]:
        if m["kind"] == "base":
            out += chain(lay, C.strip_tag(m["type"]), depth + 1)
    return out


def layouts_of(root, tu):
    txt, _, _ = C.run(root, tu, "layout")
    lay = {}
    for r in C.parse_layouts(txt):
        lay.setdefault(C.strip_tag(r["name"]), r)
    return lay


def ntype(t):
    return re.sub(r"\s+", " ", C.strip_tag(t or "")).replace(" *", "*").strip()


def owner_rec(t, decl):
    p = decl.parent
    if p is not None and p.kind in ("CXXRecordDecl", "RecordDecl"):
        return name_of(p)
    pa = parent_ref(decl, "parent")
    if pa and pa in t.by_addr:
        return name_of(t.by_addr[pa])
    return None


def find_method(t, cls, name):
    """(in-class decl node, definition node with body) for cls::name."""
    decl = None
    for r in t.records.get(cls, []):
        for c in r.children:
            if c.kind in ("CXXMethodDecl",) and name_of(c) == name:
                decl = c
    recs = {r.addr for r in t.records.get(cls, [])}
    dfn = None
    for n in t.top.walk():
        if n.kind == "CXXMethodDecl" and name_of(n) == name and any(c.kind == "CompoundStmt" for c in n.children):
            if parent_ref(n, "parent") in recs or (n.parent and n.parent.addr in recs):
                dfn = n
    return decl, dfn


def suffix_method(t, cls_chain, addr_hex):
    for cls in cls_chain:
        for r in t.records.get(cls, []):
            for c in r.children:
                if c.kind == "CXXMethodDecl":
                    nm = name_of(c) or ""
                    m = SUFFIX.search(nm)
                    if m and m.group(1).upper() == addr_hex:
                        return cls, c
    return None, None


def scan_move_def(t, op, out):
    """Definition TU: body member rewrites, qualifier, decls (run once, guest mode)."""
    cls, name, newcls, newname = op["cls"], op["name"], op["newcls"], op["newname"]
    lay = op["lay"]
    decl, dfn = find_method(t, cls, name)
    if dfn is None:
        return
    out["info"]["def"] = True
    if decl is not None and "virtual" in (decl.rest + decl.extra):
        raise Fail("%s::%s is virtual (vtable slot): not moved" % (cls, name))
    if dfn.loc is None:
        raise Fail("definition has no location")
    L = t.loc(dfn.loc, name)
    if not L or L[0] == "?":
        raise Fail("definition name not at its spelling")
    f, off = L
    s = _SRC[f]
    # qualifier `CLASS::` right before the name
    q = s.orig.rfind(cls, 0, off)
    if q < 0 or not re.fullmatch(r"\s*::\s*", s.orig[q + len(cls):off]):
        raise Fail("no `%s::` qualifier before the definition" % cls)
    E(out, f, q, q + len(cls), newcls, "qualifier")
    if newname != name:
        E(out, f, off, off + len(name), newname, "name")
    # body: member accesses through this
    old_flat = {(r, n): (o, ty) for o, n, ty, r in flat_layout(lay, cls)}
    new_flat = flat_layout(lay, newcls)
    new_chain = set(chain(lay, newcls))
    unresolved = []
    adds = {}
    for n in dfn.walk():
        if n.kind != "MemberExpr" or not n.children or not is_this(n.children[0]):
            continue
        m = ADDR_TAIL.search(n.rest)
        if not m:
            continue
        mname, maddr = m.group(1), m.group(2)
        md = t.by_addr.get(maddr)
        if md is None:
            unresolved.append(mname)
            continue
        orec = owner_rec(t, md)
        if orec in new_chain:
            continue                          # common base member
        ML = t.loc(n.e or n.b, mname)
        if not ML or ML[0] == "?":
            unresolved.append(mname + " (location)")
            continue
        if md.kind == "FieldDecl":
            key = (orec, mname)
            if key not in old_flat:
                unresolved.append(mname + " (no layout)")
                continue
            o, ty = old_flat[key]
            rep = None
            for o2, n2, t2, r2 in new_flat:
                if o2 == o and ntype(t2) == ntype(ty):
                    rep = n2
                    break
            if rep is None:
                for o2, n2, t2, r2 in new_flat:
                    am = re.match(r"^(.*?)\[(\d+)\]$", ntype(t2))
                    if not am or not (o2 <= o):
                        continue
                    et = am.group(1)
                    es = C.type_size(et, {k: v["size"] for k, v in lay.items()})
                    if not es or ntype(et) != ntype(ty):
                        continue
                    k, rem = divmod(o - o2, es)
                    if rem == 0 and k < int(am.group(2)):
                        rep = "%s[%d]" % (n2, k)
                        break
            if rep is None and op.get("add_fields"):
                rep = pad_field(t, lay, newcls, o, ty, mname, adds)
            if rep is None:
                unresolved.append("%s +0x%X %s" % (mname, o, ty))
                continue
            E(out, ML[0], ML[1], ML[1] + len(mname), rep, "body field")
        elif md.kind == "CXXMethodDecl":
            sm = SUFFIX.search(mname)
            hit = None
            if sm:
                _, hit = suffix_method(t, chain(lay, newcls), sm.group(1).upper())
            if hit is None:
                unresolved.append(mname + "()")
                continue
            E(out, ML[0], ML[1], ML[1] + len(mname), name_of(hit), "body method")
        else:
            unresolved.append(mname)
    if unresolved:
        raise Fail("%s has no counterpart in %s for: %s" % (cls, newcls, ", ".join(sorted(set(unresolved)))))
    split_pads(t, lay, newcls, adds, out)
    # declarations: drop CLASS's, declare in NEWCLASS unless it has one with the suffix
    if decl is not None and decl.b:
        D = t.loc(decl.b)
        De = t.loc(decl.e)
        if D and De and D[0] != "?":
            ds = _SRC[D[0]]
            semi = ds.orig.find(";", tok_end(De[0], De[1]) - 1)
            ls = ds.orig.rfind("\n", 0, D[1]) + 1
            le = ds.orig.find("\n", semi)
            le = len(ds.orig) if le < 0 else le + 1
            line_rest = ds.orig[semi + 1:le].strip()
            pre = ds.orig[ls:D[1]].strip()
            dtext = ds.orig[D[1]:semi + 1]
            kc = op.get("keep_count")
            rep = ""
            if kc is not None:
                nnames = 1 + sum(1 for c in decl.children if c.kind == "ParmVarDecl" and name_of(c))
                # an anonymous enum costs one number itself (measured on 0x51A2E0, 2026-12-18)
                k = nnames - 1 + int(kc) if str(kc).startswith(("+", "-")) else int(kc) if kc != "auto" else nnames - 1
                if k > 0:
                    ind = re.match(r"^\s*", ds.orig[ls:D[1]]).group(0)
                    rep = "enum { %s };   // keeps the C1 name count (rename.py: %s moved to %s)" % (
                        ", ".join("kMoved_%s_%d" % (name, i) for i in range(k)), name, newcls)
                    if not pre and (not line_rest or line_rest.startswith("//")):
                        rep = ind + rep + "\n"
            if not pre and (not line_rest or line_rest.startswith("//")):
                E(out, D[0], ls, le, rep, "drop decl")
            else:
                E(out, D[0], D[1], semi + 1, rep.strip(), "drop decl")
            out["info"]["decl_text"] = dtext
    sm = SUFFIX.search(newname)
    _, have = suffix_method(t, [newcls], sm.group(1).upper()) if sm else (None, None)
    nrec = t.records.get(newcls)
    if not nrec:
        out["info"]["need_include"] = True
        return
    out["info"]["newcls_file"] = C.src_file(nrec[0].loc or nrec[0].b, t.root)
    if have is not None:
        hn = name_of(have)
        if hn != newname:
            raise Fail("%s already declares %s for this address: use --name %s" % (newcls, hn, hn))
        out["info"]["reused_decl"] = hn
    else:
        dtext = out["info"].get("decl_text")
        if not dtext:
            raise Fail("no in-class declaration of %s::%s to copy" % (cls, name))
        dtext = re.sub(r"\b%s\b" % re.escape(name), newname, dtext, count=1)
        RE = t.loc(nrec[0].e)
        if not RE or RE[0] == "?":
            raise Fail("end of %s not found" % newcls)
        rs = _SRC[RE[0]]
        ls = rs.orig.rfind("\n", 0, RE[1]) + 1
        E(out, RE[0], ls, ls, "    %s   // moved from %s (rename.py)\n" % (dtext.strip(), cls), "add decl")


PAD_NAME = re.compile(r"^(pad|_pad|gap|unk|f)_?[0-9a-fA-F]*$|^pad")


def pad_field(t, lay, cls, off, ty, name, adds):
    """A field of type ty at off carved out of an unused pad of cls (direct member): returns its name."""
    rs = {k: v["size"] for k, v in lay.items()}
    sz = C.type_size(ty, rs)
    if not sz:
        return None
    for m in lay[cls]["members"]:
        if m["kind"] != "field" or not m.get("name"):
            continue
        am = re.match(r"^(?:unsigned )?char\[(\d+)\]$", ntype(m["type"]))
        if not am or not PAD_NAME.match(m["name"]):
            continue
        if m["off"] <= off and off + sz <= m["off"] + int(am.group(1)):
            if off % min(sz, 4):
                return None
            for o2, s2, _, n2 in adds.get(m["name"], []):
                if o2 == off:
                    return n2
                if o2 < off + sz and off < o2 + s2:
                    return None
            adds.setdefault(m["name"], []).append((off, sz, ty, name))
            return name
    return None


def split_pads(t, lay, cls, adds, out):
    if not adds:
        return
    recs = t.records.get(cls) or []
    for padname, fields in adds.items():
        pm = [m for m in lay[cls]["members"] if m["kind"] == "field" and m.get("name") == padname][0]
        p0 = pm["off"]
        p1 = p0 + int(re.search(r"\[(\d+)\]", pm["type"]).group(1))
        node = None
        for r in recs:
            for c in r.children:
                if c.kind == "FieldDecl" and name_of(c) == padname:
                    node = c
        if node is None:
            raise Fail("pad %s of %s not found" % (padname, cls))
        L = t.loc(node.b)
        if not L or L[0] == "?":
            raise Fail("pad %s not in source" % padname)
        s = _SRC[L[0]]
        ls = s.orig.rfind("\n", 0, L[1]) + 1
        le = s.orig.find("\n", L[1]) + 1
        ind = re.match(r"^\s*", s.orig[ls:le]).group(0)
        lines = []
        pos = p0
        for off, sz, ty, name in sorted(fields):
            if off > pos:
                lines.append("%schar pad_%x[0x%x - 0x%x];" % (ind, pos, off, pos))
            lines.append("%s%s %s;   // +0x%X (rename.py move-method)" % (ind, ty, name, off))
            pos = off + sz
        if pos < p1:
            lines.append("%schar pad_%x[0x%x - 0x%x];" % (ind, pos, p1, pos))
        E(out, L[0], ls, le, "\n".join(lines) + "\n", "split pad")
        out["info"].setdefault("added_fields", []).extend("%s +0x%X" % (n, o) for o, _, _, n in fields)


def scan_move_callers(t, op, out):
    cls, name, newcls, newname = op["cls"], op["name"], op["newcls"], op["newname"]
    if not t.records.get(cls):
        return
    addrs = member_decls(t, cls, name)
    if not addrs:
        return
    if t.records.get(newcls):
        out["info"]["sees_new"] = True
    for n, nm in refs_to(t, addrs):
        if n.kind != "MemberExpr":
            out["fail"].append("%s: non-call reference to %s (address taken?)" % (t.tu, nm))
            continue
        ML = t.loc(n.e or n.b, nm)
        if not ML or ML[0] == "?":
            out["fail"].append("%s: call of %s not at its spelling" % (t.tu, nm))
            continue
        f = ML[0]
        # skip references inside the definition itself (handled by the def scan)
        base = n.children[0] if n.children else None
        if base is None:
            continue
        sb = strip(base)
        if sb.kind == "CXXThisExpr" and "implicit" in sb.rest:
            E(out, f, ML[1], ML[1] + len(nm), "((%s*)this)->%s" % (newcls, newname), "caller this")
            out["info"]["calls"] = out["info"].get("calls", 0) + 1
            continue
        out["info"]["calls"] = out["info"].get("calls", 0) + 1
        E(out, f, ML[1], ML[1] + len(nm), newname, "caller name") if newname != nm else None
        cast = sb
        if cast.kind == "CStyleCastExpr":
            sp = node_span(t, cast)
            if sp and sp[0] == f:
                txt = _SRC[f].orig[sp[1]:sp[2]]
                m = re.match(r"\(\s*(?:class\s+|struct\s+)?%s\s*\*\s*\)" % re.escape(cls), txt)
                if m:
                    k = txt.index(cls)
                    E(out, f, sp[1] + k, sp[1] + k + len(cls), newcls, "caller cast")
                    continue
        sp = node_span(t, base)
        if not sp or sp[0] != f:
            out["fail"].append("%s: object expression of the %s call not in source" % (t.tu, nm))
            continue
        arrow = _SRC[f].orig[sp[2]:ML[1]]
        if "->" in arrow:
            E(out, f, sp[1], sp[1], "((%s*)(" % newcls, "caller wrap")
            E(out, f, sp[2], sp[2], "))", "caller wrap")
        elif "." in arrow:
            E(out, f, sp[1], sp[1], "((%s*)&(" % newcls, "caller wrap")
            E(out, f, sp[2], ML[1], "))->", "caller wrap")
        else:
            out["fail"].append("%s: cannot rewrite the object expression of a %s call" % (t.tu, nm))


# ---- param

def target_funcs(t, op):
    """Decl nodes for the function at op['addr']: name suffix or the body under its marker."""
    if op.get("cls"):
        return member_decls(t, op["cls"], op["name"]) if t.records.get(op["cls"]) else set()
    hx = op["hex"]
    found = set()
    kinds = ("FunctionDecl", "CXXMethodDecl", "CXXConstructorDecl", "CXXDestructorDecl")
    marks = op.get("marks", {})
    for n in t.top.walk():
        if n.kind not in kinds:
            continue
        nm = name_of(n) or ""
        m = SUFFIX.search(nm)
        if m and m.group(1).upper() == hx:
            found.add(n.addr)
            continue
        if n.loc and any(c.kind == "CompoundStmt" for c in n.children):
            f = C.src_file(n.b, t.root)
            if f in marks and n.b:
                for ln in marks[f]:
                    if 0 < n.b[1] - ln <= 3:
                        found.add(n.addr)
    changed = True
    while changed:
        changed = False
        for n in t.top.walk():
            if n.kind in kinds and n.addr not in found:
                p = parent_ref(n, "prev")
                if p in found or any(parent_ref(t.by_addr[a], "prev") == n.addr for a in found if a in t.by_addr):
                    found.add(n.addr)
                    changed = True
    return found


def deref_cast_of(n):
    """`*(T*)&E` -> (T, E node) or None."""
    n = strip(n)
    if n.kind != "UnaryOperator" or "prefix '*'" not in n.rest:
        return None
    c = strip(n.children[0]) if n.children else None
    if c is None or c.kind != "CStyleCastExpr":
        return None
    ct = decl_type(c)[0] or ""
    a = strip(c.children[0]) if c.children else None
    if a is None or a.kind != "UnaryOperator" or "prefix '&'" not in a.rest:
        return None
    return ntype(ct).rstrip("*").strip(), a.children[0]


def float_lit(txt):
    """An int literal holding float bits -> the shortest float literal with the same bits."""
    import struct
    try:
        v = int(txt.rstrip("uUlL"), 0) & 0xFFFFFFFF
    except ValueError:
        return None
    f = struct.unpack("<f", struct.pack("<I", v))[0]
    if f != f or f in (float("inf"), float("-inf")):
        return None
    for p in range(1, 12):
        r = "%.*g" % (p, f)
        if struct.unpack("<I", struct.pack("<f", float(r)))[0] == v:
            if "e" not in r and "." not in r:
                r += ".0"
            return r + "f"
    return None


def ptr_cast_of(n):
    """`(T*)&E` -> (normalized 'T*', E node) or None."""
    n = strip(n)
    if n.kind != "CStyleCastExpr":
        return None
    ct = ntype(decl_type(n)[0] or "")
    a = strip(n.children[0]) if n.children else None
    if a is None or a.kind != "UnaryOperator" or "prefix '&'" not in a.rest:
        return None
    return ct, a.children[0]


def scan_param(t, op, out):
    tgt = target_funcs(t, op)
    if not tgt:
        return
    out["info"]["found"] = True
    for idx in op["indices"]:
        scan_param_one(t, op, out, idx, tgt)


def reinterp_of(n, newn):
    """DeclRefExpr n inside `*(NEW*)&n`: the outer '*' node, else None."""
    u = n.parent
    while u is not None and u.kind == "ParenExpr":
        u = u.parent
    if u is None or u.kind != "UnaryOperator" or "prefix '&'" not in u.rest:
        return None
    c = u.parent
    while c is not None and c.kind == "ParenExpr":
        c = c.parent
    if c is None or c.kind != "CStyleCastExpr" or ntype(decl_type(c)[0]).rstrip("*").strip() != newn:
        return None
    d = c.parent
    while d is not None and d.kind == "ParenExpr":
        d = d.parent
    if d is None or d.kind != "UnaryOperator" or "prefix '*'" not in d.rest:
        return None
    return d


def scan_param_one(t, op, out, idx, tgt):
    newt = op["type"]
    newn = ntype(newt)
    parms = {}
    for a in tgt:
        n = t.by_addr[a]
        if re.match(r"^(\w+ )*implicit\b", n.rest):
            continue                              # implicit copy ctor / assignment
        ps = [c for c in n.children if c.kind == "ParmVarDecl"]
        if len(ps) < idx:
            out["fail"].append("%s: %s has %d params" % (t.tu, name_of(n), len(ps)))
            continue
        p = ps[idx - 1]
        oldt = decl_type(p)[0]
        parms[p.addr] = (n, oldt)
        if ntype(oldt) == newn:
            continue
        B = t.loc(p.b)
        if not B or B[0] == "?":
            continue
        f = B[0]
        pn = name_of(p)
        if p.loc and pn:
            NL = t.loc(p.loc, pn)
            if NL and NL[0] == f:
                E(out, f, B[1], NL[1], newt + " ", "param type")
                continue
        sp = node_span(t, p)
        if sp:
            E(out, f, sp[1], sp[2], newt, "param type")
    # body uses of the param
    for paddr, (fn, oldt) in parms.items():
        if ntype(oldt) == newn:
            continue
        for n in fn.walk():
            if n.kind != "DeclRefExpr" or paddr not in n.rest:
                continue
            # climb: ImplicitCast -> BinaryOperator '=' rhs
            u = n.parent
            while u is not None and u.kind in ("ImplicitCastExpr", "ParenExpr"):
                u = u.parent
            ok = False
            ro = reinterp_of(n, newn)
            if ro is not None:
                sp = node_span(t, ro)
                if sp:
                    E(out, sp[0], sp[1], sp[2], name_of(t.by_addr[paddr]), "body reinterpret")
                    continue
            if u is not None and u.kind == "BinaryOperator" and "'='" in u.rest and len(u.children) == 2:
                dc = deref_cast_of(u.children[0])
                if dc and ntype(dc[0]) == ntype(oldt) and ntype(decl_type(strip(dc[1]))[0]) == newn:
                    sp, ep = node_span(t, u.children[0]), node_span(t, dc[1])
                    if sp and ep and sp[0] == ep[0]:
                        E(out, sp[0], sp[1], sp[2], _SRC[ep[0]].orig[ep[1]:ep[2]], "body store")
                        ok = True
                elif ntype(decl_type(strip(u.children[0]))[0]) == newn:
                    ok = True                     # plain store into a TYPE lvalue (was a conversion)
                    out["notes"].append("%s: %s stored into a %s directly (it was converted)" % (t.tu, name_of(fn), newt))
                    if not op.get("force"):
                        out["fail"].append("%s: body converts the param on a store; --force to accept" % t.tu)
            if not ok and not op.get("force"):
                sp = node_span(t, n)
                out["fail"].append("%s: other use of param %d in %s at %s" % (
                    t.tu, idx, name_of(fn), "%s:%d" % (sp[0], _SRC[sp[0]].line_of(sp[1])) if sp else "?"))
    # call sites
    oldtypes = {ntype(o) for _, o in parms.values()}
    ctor_sigs = set()
    for a in tgt:
        n = t.by_addr[a]
        if n.kind == "CXXConstructorDecl":
            ctor_sigs.add((owner_rec(t, n), decl_type(n)[0]))
    for n in t.top.walk():
        args = None
        if n.kind in ("CallExpr", "CXXMemberCallExpr") and n.children:
            callee = strip(n.children[0])
            m = ADDR_TAIL.search(callee.rest) if callee.kind == "MemberExpr" else DREF.search(callee.rest)
            a = m.group(2) if (m and callee.kind == "MemberExpr") else (m.group(1) if m else None)
            if a in tgt:
                args = n.children[1:]
        elif n.kind == "CXXConstructExpr" and ctor_sigs:
            ts = re.findall(r"'([^']*)'", n.rest)
            if len(ts) >= 2 and (C.strip_tag(ts[0]), ts[1]) in {(C.strip_tag(x or ""), y) for x, y in ctor_sigs}:
                args = n.children
        if args is None:
            continue
        args = [x for x in args if x.kind != "CXXDefaultArgExpr"]
        if len(args) < idx:
            continue
        arg = args[idx - 1]
        sp = node_span(t, arg)
        if not sp:
            out["fail"].append("%s: call argument not in source" % t.tu)
            continue
        f = sp[0]
        txt = _SRC[f].orig[sp[1]:sp[2]]
        dc = deref_cast_of(arg)
        inner = arg
        while inner.kind in ("ImplicitCastExpr",) and inner.children:
            inner = inner.children[0]
        it = ntype(decl_type(inner)[0])
        pc = ptr_cast_of(arg)
        if dc and ntype(dc[0]) in oldtypes and ntype(decl_type(strip(dc[1]))[0]) == newn:
            ep = node_span(t, dc[1])
            E(out, f, sp[1], sp[2], _SRC[ep[0]].orig[ep[1]:ep[2]], "call unwrap")
        elif pc and pc[0] in oldtypes and newn.endswith("*") and \
                ntype(decl_type(strip(pc[1]))[0]) == newn[:-1].strip():
            ep = node_span(t, pc[1])
            E(out, f, sp[1], sp[2], "&" + _SRC[ep[0]].orig[ep[1]:ep[2]], "call unwrap ptr")
        elif strip(arg).kind in ("IntegerLiteral",) and txt.strip() in ("0", "0x0"):
            pass
        elif strip(arg).kind == "IntegerLiteral" and newn == "float" and float_lit(txt.strip()):
            E(out, f, sp[1], sp[2], float_lit(txt.strip()), "call float bits")
        elif it == newn:
            out["notes"].append("%s:%d passes a %s that was converted" % (f, _SRC[f].line_of(sp[1]), newt))
            if not op.get("force"):
                out["fail"].append("%s:%d: a %s argument was converted to the old type (semantics change)" % (
                    f, _SRC[f].line_of(sp[1]), newt))
        elif it in oldtypes and "lvalue" in inner.rest:
            E(out, f, sp[1], sp[2], "*(%s*)&%s" % (newt, txt), "call reinterpret")
        else:
            out["fail"].append("%s:%d: argument `%s` (%s) can't be passed as %s unchanged" % (
                f, _SRC[f].line_of(sp[1]), txt.strip()[:40], it, newt))


# ---- base

def scan_base(t, op, out):
    cls, newbase = op["cls"], op["newbase"]
    recs = t.records.get(cls)
    if not recs:
        return
    lay = op["lay"]
    if newbase not in lay:
        raise Fail("%s not visible where %s is defined" % (newbase, cls))
    r = recs[0]
    out["info"]["found"] = True
    rf = C.src_file(r.loc, t.root)
    out["info"]["file"] = rf
    old_bases = [C.strip_tag(m["type"]) for m in lay[cls]["members"] if m["kind"] == "base"]
    if len(old_bases) != 1:
        raise Fail("%s has %d bases (only single inheritance)" % (cls, len(old_bases)))
    oldbase = old_bases[0]
    nb_size = lay[newbase]["size"]
    nb_flat = flat_layout(lay, newbase)
    ob_flat = flat_layout(lay, oldbase)
    nb_by = {(o, ntype(ty)): n for o, n, ty, _ in nb_flat}
    nb_chain = set(chain(lay, newbase))
    own = [m for m in lay[cls]["members"] if m["kind"] == "field"]
    # which old-base members does code use through CLASS or subclasses? (all TUs: op["used"])
    used = op.get("used", {})
    mapping = {}                                  # (declaring rec, name) -> new name or None (keep own)
    add_fields = []
    for o, n, ty, rec in ob_flat:
        if rec in nb_chain:
            continue
        if (rec, n) not in used:
            continue
        k = (o, ntype(ty))
        if k in nb_by:
            mapping[(rec, n)] = nb_by[k]
        elif o >= nb_size:
            add_fields.append((o, n, ty))
        else:
            raise Fail("%s::%s (+0x%X %s, used via %s) has no counterpart in %s below its sizeof 0x%X" % (
                rec, n, o, ty, cls, newbase, nb_size))
    # methods of the old base chain used through CLASS: same name or same _ADDR suffix in the new chain
    fields_used = {(rec, n) for o, n, ty, rec in ob_flat}
    ob_chain = set(chain(lay, oldbase))
    missing = []
    for rec, n in sorted(used):
        if rec in nb_chain or rec not in ob_chain or (rec, n) in fields_used:
            continue
        hit = None
        for X in chain(lay, newbase):
            for rr in t.records.get(X, []):
                for c in rr.children:
                    if c.kind != "CXXMethodDecl":
                        continue
                    cn = name_of(c) or ""
                    sa, sb = SUFFIX.search(cn), SUFFIX.search(n)
                    if cn == n or (sa and sb and sa.group(1).upper() == sb.group(1).upper()):
                        hit = hit or cn
        if hit is not None:
            ot = [decl_type(c)[0] for rr in t.records.get(rec, []) for c in rr.children
                  if c.kind == "CXXMethodDecl" and name_of(c) == n]
            nt = [decl_type(c)[0] for X in chain(lay, newbase) for rr in t.records.get(X, []) for c in rr.children
                  if c.kind == "CXXMethodDecl" and name_of(c) == hit]
            if ot and nt and ot[0] != nt[0]:
                missing.append("%s::%s() as %s (%s vs %s)" % (rec, n, hit, ot[0], nt[0]))
                continue
        if hit is None:
            missing.append("%s::%s()" % (rec, n))
        elif hit != n:
            mapping[(rec, n)] = hit
    if missing:
        raise Fail("methods used through %s have no counterpart in %s (or another signature: fix the "
                   "declaration first): %s" % (cls, newbase, ", ".join(missing)))
    drop_own = []
    for m in own:
        if m["off"] < nb_size:
            k = (m["off"], ntype(m["type"]))
            if k not in nb_by:
                if (m["name"] or "").startswith(("pad", "_pad", "f_pad")) or re.match(r"^(pad|gap|unk)_", m["name"] or ""):
                    drop_own.append(m)
                    continue
                raise Fail("%s::%s (+0x%X %s) lies inside %s (sizeof 0x%X) with no field there" % (
                    cls, m["name"], m["off"], m["type"], newbase, nb_size))
            mapping[(cls, m["name"])] = nb_by[k]
            drop_own.append(m)
    out["info"]["mapping"] = {"%s::%s" % k: v for k, v in mapping.items()}
    out["info"]["add_fields"] = add_fields
    out["info"]["drop_own"] = [m["name"] for m in drop_own]
    out["info"]["oldbase"] = oldbase
    out["info"]["nb_size"] = nb_size
    out["info"]["own"] = [(m["off"], m["name"], m["type"]) for m in own]


def scan_base_uses(t, op, out):
    """Which inherited members are used through CLASS (or below); returns them in info['used']."""
    cls = op["cls"]
    if not t.records.get(cls):
        return
    sub = op["subclasses"]
    used = set()
    for n in t.top.walk():
        if n.kind != "MemberExpr" or not n.children:
            continue
        m = ADDR_TAIL.search(n.rest)
        if not m:
            continue
        bt = ntype(decl_type(strip(n.children[0]))[0] or "").rstrip("*").strip()
        if bt not in sub:
            continue
        md = t.by_addr.get(m.group(2))
        if md is None:
            continue
        used.add((owner_rec(t, md), m.group(1), m.group(2)))
    out["info"]["used"] = sorted(used)


def scan_base_rename(t, op, out):
    """Rename uses of members whose declaring record changes (old base / own fields) to NEWBASE names."""
    cls = op["cls"]
    if not t.records.get(cls):
        return
    mp = op["mapping"]
    sub = op["subclasses"]
    for n in t.top.walk():
        if n.kind != "MemberExpr" or not n.children:
            continue
        m = ADDR_TAIL.search(n.rest)
        if not m:
            continue
        bt = ntype(decl_type(strip(n.children[0]))[0] or "").rstrip("*").strip()
        if bt not in sub:
            continue
        md = t.by_addr.get(m.group(2))
        if md is None:
            continue
        key = "%s::%s" % (owner_rec(t, md), m.group(1))
        if key in mp and mp[key] != m.group(1):
            L = t.loc(n.e or n.b, m.group(1))
            if L and L[0] != "?":
                E(out, L[0], L[1], L[1] + len(m.group(1)), mp[key], "base member")
            else:
                out["fail"].append("%s: use of %s not at its spelling" % (t.tu, key))


SCAN = {"member": scan_member, "move_def": scan_move_def, "move_callers": scan_move_callers,
        "param": scan_param, "base": scan_base, "base_uses": scan_base_uses, "base_rename": scan_base_rename}


# ---- fold: replace polymorphic views by their canonical class (unit hierarchy)

INT4 = {"int", "unsigned int", "long", "unsigned long", "unsigned"}


def norm_t(t, subst):
    t = C.strip_tag(t or "")
    t = re.sub(r"\b(?:class|struct|enum|union)\s+", "", t)
    for a, b in subst.items():
        t = re.sub(r"\b%s\b" % re.escape(a), b, t)
    t = re.sub(r"\s+", " ", t).replace(" *", "*").replace("* ", "*").strip()
    t = re.sub(r"\bconst\b\s*", "", t).strip()
    return {"long": "int", "unsigned long": "unsigned int", "unsigned": "unsigned int"}.get(t, t)


def split_params(p):
    out, depth, cur = [], 0, ""
    for ch in p:
        if ch in "(<[":
            depth += 1
        elif ch in ")>]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return [x for x in out if x != "void"]


def parse_sig(sig):
    """'RET (P1, P2) __attribute__((thiscall))' -> (ret, [params])"""
    sig = re.sub(r"\s*__attribute__\(\(\w+\)\)", "", sig or "").strip()
    m = re.match(r"^(.*?)\s*\((.*)\)\s*$", sig)
    if not m:
        return None, None
    return m.group(1).strip(), split_params(m.group(2))


def ptr_pointee(t):
    m = re.match(r"^(\w+)\*$", t)
    return m.group(1) if m else None


INT_SIZE = {"char": 1, "signed char": 1, "unsigned char": 1, "bool": 1, "short": 2, "unsigned short": 2,
            "int": 4, "unsigned int": 4}


def type_compat(vt, ct, bases, role):
    """Is a view's type vt usable where the canonical class has ct (both normalized)?
    role: 'field' (exact, a derived-class pointer read as the base -> 'up', other pointers -> 'cast'),
    'param' (call argument: same-size integers pass the same bytes), 'ret' (call result)."""
    if vt == ct:
        return "same"
    if role in ("param", "ret") and vt in INT_SIZE and INT_SIZE.get(ct) == INT_SIZE[vt]:
        return "same"
    if role == "param" and vt in INT_SIZE and ct in INT_SIZE and INT_SIZE[ct] < INT_SIZE[vt]:
        return "same"                           # narrowing: the caller pushes the same register
    if role == "param":
        if ct == "void*" and vt.endswith("*"):
            return "same"
        pv, pc = ptr_pointee(vt), ptr_pointee(ct)
        if pv and pc and pc in bases.get(pv, ()):
            return "same"                       # derived -> base pointer, implicit
        return None
    if role == "ret":
        if vt == "void":
            return "same"
        if vt == "void*" and ct.endswith("*"):
            return "same"
        pv, pc = ptr_pointee(vt), ptr_pointee(ct)
        if pv and pc and pv in bases.get(pc, ()):
            return "same"                       # canonical returns a derived pointer
        return None
    if vt.endswith("*") and ct.endswith("*"):
        pv, pc = ptr_pointee(vt), ptr_pointee(ct)
        if pv and pc and pv in bases.get(pc, ()):
            return "up"                         # canonical points to a class derived from the view's pointee
        return "cast"
    if role == "field" and vt in ("int", "unsigned int", "long") and ct.endswith("*"):
        return "cast"                           # a pointer the view reads as an int: `((int)x->f)` (reads only)
    return None


def fold_probe(ws, cls, downs, hdrs):
    probe = os.path.join("build", "types", "fold_probe_%d.cpp" % os.getpid())
    os.makedirs(os.path.join(ws.root, "build", "types"), exist_ok=True)
    txt = "".join('#include "%s"\n' % os.path.relpath(h, "Source") for h in hdrs)
    for i, x in enumerate([cls] + downs):
        txt += "struct FoldProbe_%d : %s { virtual void fold_probe_(); };\n" \
               "void fold_probe_%d(FoldProbe_%d* p) { p->fold_probe_(); }\n" % (i, x, i, i)
    open(os.path.join(ws.root, probe), "w").write(txt)
    lay = layouts_of(ws.root, probe)
    vts = C.vtables(ws.root, os.path.join(ws.root, probe))
    vt = {}
    for i, x in enumerate([cls] + downs):
        v = vts.get("FoldProbe_%d" % i)
        if not v:
            raise Fail("no vftable for %s in the probe" % x)
        vt[x] = v[:-1]
    t = Tree(ws.root, probe, "guest")
    if t.errors:
        raise Fail("probe errors: %s" % t.errors[:2])
    meths = {}                                   # addr suffix -> [(class, name, type, virtual)]
    for x in [cls] + downs + [c for c in chain(lay, cls)[1:]]:
        for r in t.records.get(x, []):
            for c in r.children:
                if c.kind != "CXXMethodDecl":
                    continue
                mi = C.meth_info(c)
                if not mi:
                    continue
                sm = SUFFIX.search(mi["name"])
                if sm:
                    meths.setdefault(sm.group(1).upper(), []).append(
                        (x, mi["name"], mi["type"], " virtual" in " " + mi["tail"]))
    return lay, vt, meths


def view_defs(ws, name):
    """[(file, start, end)] of the top-level definitions of class/struct NAME (with the comment block above)."""
    out = []
    pat = re.compile(r"^[ \t]*(?:class|struct)\s+%s\b([^;{(]*)\{" % re.escape(name), re.M)
    for f in ws.files():
        s = ws.src(f)
        if name not in s.orig:
            continue
        for m in pat.finditer(s.orig):
            if ":" in m.group(1):
                raise Fail("%s has a base class (%s:%d)" % (name, f, s.line_of(m.start())))
            from_ = m.start()
            j = match_brace(s.orig, m.end() - 1)
            k = re.compile(r"\s*;[ \t]*\n?").match(s.orig, j + 1)
            if not k:
                raise Fail("cannot find the end of %s in %s" % (name, f))
            # comment lines directly above
            st = from_
            while True:
                p = s.orig.rfind("\n", 0, max(st - 1, 0))
                line = s.orig[p + 1:st]
                if st > 0 and re.match(r"^[ \t]*//", line) and name in line:
                    st = p + 1
                else:
                    break
            out.append((f, st, k.end(), s.line_of(m.start())))
    return out


COND = re.compile(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b", re.M)


def cond_stack(text, pos):
    """The preprocessor conditional frames (start offsets) enclosing offset pos; #else/#elif open a new frame."""
    st = []
    for m in COND.finditer(text, 0, pos):
        k = m.group(1)
        if k in ("if", "ifdef", "ifndef"):
            st.append(m.start())
        elif k in ("else", "elif"):
            if st:
                st[-1] = m.start()
        elif st:
            st.pop()
    return st


def gptr_field(ws, db, cls, name):
    """Is CLASS's field NAME declared through GPTR(...) in its authoritative header (or a base's)?"""
    seen = 0
    while cls and seen < 12:
        seen += 1
        ak = ((db["classes"].get(cls) or {}).get("authoritative") or {}).get("key")
        v = db["views"].get(ak) if ak else None
        if not v:
            return False
        txt = ws.src(v["file"]).orig
        if re.search(r"\bGPTR\s*\((?:[^()]|\([^()]*\))*\)\s+%s\s*;" % re.escape(name), txt):
            return True
        if re.search(r"\b%s\s*;" % re.escape(name), txt):
            return False
        bs = v.get("bases") or []
        cls = bs[0]["type"] if bs else None
    return False


def fold_plan(ws, a, db, lay, vt, meths, downs):
    """Mapping of every view member to the canonical member: {key: {member: entry}}."""
    cls = a.cls
    views = db["views"]
    subst = {v: cls for v in a.views}
    bases = {}
    for x in lay:
        bases[x] = set(chain(lay, x)[1:])
    # classes the probe did not see (e.g. the unit chain when folding an action view): the bases of
    # the authoritative definitions in layouts.json
    adef = {}
    for x, c in db["classes"].items():
        ak = (c.get("authoritative") or {}).get("key")
        if ak in views:
            adef[x] = [b_["type"] for b_ in views[ak].get("bases") or []]

    def abases(x, depth=0):
        out_ = set()
        for y in adef.get(x, ()):
            if depth < 12:
                out_ |= {y} | abases(y, depth + 1)
        return out_
    for x in adef:
        if x not in bases:
            bases[x] = abases(x)
    flat = {x: flat_layout(lay, x) for x in [cls] + downs}
    size = {x: lay[x]["size"] for x in [cls] + downs}
    plan = {}
    for k, v in views.items():
        if v["name"] not in a.views or v["scope"] != "top":
            continue
        ent = {}
        for f in v["fields"]:
            if PAD_NAME.match(f["name"]):
                continue
            if f.get("bits"):
                ent[f["name"]] = {"bad": "bitfield"}
                continue
            off = f["off"]
            tv = norm_t(f["ctype"], subst)
            owner = cls if off < size[cls] else next((d for d in downs if off < size[d]), None)
            if owner is None:
                ent[f["name"]] = {"bad": "+0x%X past %s" % (off, ([cls] + downs)[-1])}
                continue
            cands = [(n, ty) for o, n, ty, rec in flat[owner] if o == off]
            best = None
            for n, ty in cands:
                c = type_compat(tv, norm_t(ty, {}), bases, "field")
                if c == "same":
                    best = (n, None)
                    break
                if c == "up" and (best is None or best[1]):
                    best = (n, "")
                if c == "cast" and best is None:
                    vc = re.sub(r"\s+\*", "*", C.strip_tag(f["ctype"]))
                    if (vc in ("int", "unsigned int", "long") or vc.endswith("*")) and gptr_field(ws, db, owner, n):
                        # natively a GPTR field is a GuestPtr32<T>: only its T* conversion is implicit
                        # (`((int)(T*)x->f)`, `((V*)(T*)x->f)`)
                        vc = "%s)(%s" % (vc, re.sub(r"\s+\*", "*", C.strip_tag(norm_t(ty, {}))))
                    best = (n, vc)
            if best is None:
                ent[f["name"]] = {"bad": "+0x%X %s: %s has %s" % (off, tv, owner, ", ".join(
                    "%s %s" % (ty, n) for n, ty in cands) or "no field there")}
                continue
            ent[f["name"]] = {"kind": "field", "new": best[0], "down": owner if owner != cls else None,
                              "cast": best[1]}
            if best[1]:
                cty = next((norm_t(ty, {}) for n_, ty in cands if n_ == best[0]), "")
                cp = ptr_pointee(cty)
                if cp:
                    ent[f["name"]]["cptr"] = sorted({cp} | set(bases.get(cp, ())))
                ent[f["name"]]["ctype"] = re.sub(r"\s+\*", "*", C.strip_tag(cty))
        for i, (nm, sig) in enumerate(v.get("vslots") or []):
            if nm.startswith("~"):
                continue
            owner = cls if i < len(vt[cls]) else next((d for d in downs if i < len(vt[d])), None)
            if owner is None:
                ent[nm] = {"bad": "slot %d (+0x%X) past %s's vtable" % (i, 4 * i, ([cls] + downs)[-1])}
                continue
            cs = vt[owner][i]
            rv, pv = parse_sig(sig)
            rc, pc = cs["ret"], split_params(cs["params"])
            why = None
            if rv is None or len(pv) != len(pc):
                why = "slot %d (+0x%X): %s vs %s::%s %s" % (i, 4 * i, sig, cs["owner"], cs["name"], cs["sig"])
            else:
                rcast = None
                if not type_compat(norm_t(rv, subst), norm_t(rc, {}), bases, "ret"):
                    if norm_t(rv, subst).endswith("*") and norm_t(rc, {}).endswith("*"):
                        rcast = re.sub(r"\s+\*", "*", C.strip_tag(rv))
                    else:
                        why = "slot %d (+0x%X) returns %s, %s::%s returns %s" % (i, 4 * i, rv, cs["owner"],
                                                                                 cs["name"], rc)
                argcasts = {}
                for j, (x, y) in enumerate(zip(pv, pc)):
                    if not why and not type_compat(norm_t(x, subst), norm_t(y, {}), bases, "param"):
                        xv, yc = norm_t(x, subst), norm_t(y, {})
                        if yc.endswith("*") and (xv.endswith("*") or xv in ("int", "unsigned int", "long")):
                            # a pointer the view types as another view's pointer (or as an int): the call
                            # pushes the same dword; cast the argument to the canonical parameter type
                            argcasts[j] = re.sub(r"\s+\*", "*", C.strip_tag(y))
                            continue
                        why = "slot %d (+0x%X) param %d: %s vs %s::%s %s" % (i, 4 * i, j + 1, x, cs["owner"],
                                                                             cs["name"], y)
            ent[nm] = {"bad": why} if why else {"kind": "slot", "new": cs["name"],
                                               "down": owner if owner != cls else None, "cast": None,
                                               "rcast": rcast, "argcasts": argcasts}
        for m in v["methods"]:
            if m["virtual"] or m["name"] in ent:
                continue
            sm = SUFFIX.search(m["name"])
            if not sm:
                ent[m["name"]] = {"bad": "method without an _ADDR suffix"}
                continue
            hits = [h for h in meths.get(sm.group(1).upper(), []) if not h[3]]
            why, pick = "no %s method with suffix _%s" % (cls, sm.group(1).upper()), None
            for x, n, ty, _ in hits:
                rv, pv = parse_sig(m["type"])
                rc, pc = parse_sig(ty)
                if rv is None or rc is None or len(pv) != len(pc):
                    why = "%s: %s vs %s::%s %s" % (m["name"], m["type"], x, n, ty)
                    continue
                rcast = None
                if not type_compat(norm_t(rv, subst), norm_t(rc, {}), bases, "ret"):
                    if norm_t(rv, subst).endswith("*") and norm_t(rc, {}).endswith("*"):
                        rcast = re.sub(r"\s+\*", "*", C.strip_tag(rv))
                    else:
                        why = "%s: %s vs %s::%s %s" % (m["name"], m["type"], x, n, ty)
                        continue
                bad = any(not type_compat(norm_t(p, subst), norm_t(q, {}), bases, "param") for p, q in zip(pv, pc))
                if bad:
                    why = "%s: %s vs %s::%s %s" % (m["name"], m["type"], x, n, ty)
                    continue
                pick = (x, n)
                break
            if pick:
                ent[m["name"]] = {"kind": "method", "new": pick[1],
                                  "down": pick[0] if pick[0] in downs else None, "cast": None, "rcast": rcast}
            else:
                ent[m["name"]] = {"bad": why}
        k2 = "%s:%s" % (v["file"], v["name"])
        if k2 in plan:
            raise Fail("%s is defined twice in %s" % (v["name"], v["file"]))
        plan[k2] = ent
    return plan


PAD_NAME = re.compile(r"^_*(?:pad|gap|unk|unused|reserved|filler|skip|spare|rsv|_)(?:_|\d|[A-Z]|$)", re.I)


def scan_fold(t, op, out):
    views = op["views"]
    recs = {}
    for v in views:
        for r in t.records.get(v, []):
            f = C.src_file(r.loc, t.root)
            recs[r.addr] = ("%s:%s" % (f, v), v)    # by file, not line: earlier folds move lines
    if not recs:
        return
    mem = {}
    for ra, (key, v) in recs.items():
        r = t.by_addr[ra]
        for c in r.children:
            if c.kind == "CXXMethodDecl" and re.match(r"^(\w+ )*implicit\b", c.rest):
                continue                          # implicit copy assignment: CLASS has its own
            if c.kind in ("FieldDecl", "CXXMethodDecl", "IndirectFieldDecl"):
                nm = name_of(c) if c.kind != "IndirectFieldDecl" else (C.field_info(c) or {}).get("name")
                if nm:
                    mem[c.addr] = (key, v, nm)
                if c.kind == "CXXMethodDecl" and any(x.kind == "CompoundStmt" for x in c.children):
                    out["fail"].append("%s: %s::%s has an inline body" % (t.tu, v, nm))
            elif c.kind in ("CXXConstructorDecl", "CXXDestructorDecl") and "implicit" not in c.rest:
                out["fail"].append("%s: %s declares a ctor/dtor" % (t.tu, v))
            elif c.kind in ("VarDecl",):
                out["fail"].append("%s: %s has static members" % (t.tu, v))
    plan = op["plan"]
    ins = {}                                     # (file, offset) -> [(text, why)] outer first
    skip = set()                                 # nodes inside the views' implicit members (no spelling)
    for ra in recs:
        for c in t.by_addr[ra].children:
            if c.kind in ("CXXMethodDecl", "CXXConstructorDecl") and re.match(r"^(\w+ )*implicit\b", c.rest):
                skip.update(id(x) for x in c.walk())
    for n in t.top.walk():
        if id(n) in skip:
            continue
        if n.kind == "CXXMethodDecl" and parent_ref(n, "parent") in recs and any(
                x.kind == "CompoundStmt" for x in n.children):
            out["fail"].append("%s: out-of-line body of a %s method" % (t.tu, recs[parent_ref(n, "parent")][1]))
        if n.kind in ("CXXRecordDecl",) and n.children:
            for c in n.children:
                if c.kind in ("public", "private", "protected") and any(
                        re.search(r"'(?:class |struct )?%s'" % re.escape(v), c.rest) for v in views):
                    # A derived class keeps its layout when the view and CLASS have the same sizeof
                    # (op_fold checks it: op["derive_ok"]); it must not override a view slot by name
                    # (the renamed base slot would leave its declaration a new virtual).
                    if not op.get("derive_ok"):
                        out["fail"].append("%s: a class derives from a folded view" % t.tu)
                        continue
                    vnames = {x[2] for x in mem.values()}
                    for d in n.children:
                        if d.kind == "CXXMethodDecl" and "virtual" in d.rest and name_of(d) in vnames:
                            out["fail"].append("%s: %s overrides the folded view's %s" % (
                                t.tu, name_of(n), name_of(d)))
                    out["info"].setdefault("derived", []).append("%s:%s" % (t.tu, name_of(n)))
        if n.kind == "UnaryExprOrTypeTraitExpr" or n.kind == "CXXNewExpr":
            if any(re.search(r"\b%s\b(?!\s*\*)" % re.escape(v), n.rest) for v in views):
                out["info"].setdefault("value", []).append("%s: sizeof/new" % t.tu)
        if n.kind in ("VarDecl", "FieldDecl", "ParmVarDecl"):
            fi = C.field_info(n)
            if fi and any(re.search(r"\b%s\b(?!\s*\*)(?!\s*&)" % re.escape(v), C.strip_tag(fi["ctype"]))
                          for v in views):
                out["info"].setdefault("value", []).append("%s: by value (%s)" % (t.tu, fi["name"]))
        if n.kind in ("ArraySubscriptExpr", "BinaryOperator", "UnaryOperator") and n.children:
            if n.kind == "BinaryOperator" and not re.search(r"'(?:\+|-|\+=|-=)'", n.rest):
                continue
            if n.kind == "UnaryOperator" and not re.search(r"'(?:\+\+|--)'", n.rest):
                continue
            ty = strip(n.children[0]).type()[1] or ""
            if any(re.search(r"\b%s\s*\*$" % re.escape(v), ty.strip()) for v in views):
                out["info"].setdefault("value", []).append("%s: pointer arithmetic" % t.tu)
        if n.kind not in ("MemberExpr", "DeclRefExpr"):
            continue
        if n.kind == "DeclRefExpr":
            m = DREF.search(n.rest)
            if m and m.group(1) in mem:
                out["fail"].append("%s: non-member reference to %s::%s" % (t.tu, mem[m.group(1)][1], m.group(2)))
            continue
        m = ADDR_TAIL.search(n.rest)
        if not m or m.group(2) not in mem:
            continue
        key, v, nm = mem[m.group(2)]
        ent = (plan.get(key) or {}).get(nm)
        if ent is None:
            out["fail"].append("%s: %s::%s is not in layouts.json's view %s (re-run collect.py)" % (t.tu, v, nm, key))
            continue
        if "bad" in ent:
            out["fail"].append("%s::%s used (%s): %s" % (v, nm, t.tu, ent["bad"]))
            continue
        L = t.loc(n.e or n.b, nm)
        if not L:
            continue
        if L[0] == "?":
            out["fail"].append("%s: use of %s::%s not at its spelling (macro?)" % (t.tu, v, nm))
            continue
        f = L[0]
        out["info"].setdefault("uses", []).append("%s::%s" % (v, nm))
        if ent["new"] != nm:
            E(out, f, L[1], L[1] + len(nm), ent["new"], "fold member")
        base = n.children[0] if n.children else None
        sb = strip(base) if base is not None else None
        if ent.get("down"):
            if sb is None or (sb.kind == "CXXThisExpr"):
                out["fail"].append("%s: %s::%s needs a downcast of an implicit object" % (t.tu, v, nm))
                continue
            if sb.kind == "CStyleCastExpr":
                sp = node_span(t, sb)
                if sp and sp[0] == f:
                    txt = _SRC[f].orig[sp[1]:sp[2]]
                    mm = re.match(r"\(\s*(?:class\s+|struct\s+)?(\w+)\s*\*\s*\)", txt)
                    if mm and mm.group(1) in views:
                        E(out, f, sp[1] + mm.start(1), sp[1] + mm.end(1), ent["down"], "fold downcast")
                        out["info"].setdefault("down_files", []).append((f, ent["down"]))
                        continue
            sp = node_span(t, base)
            if not sp or sp[0] != f:
                out["fail"].append("%s: object of %s::%s not in source" % (t.tu, v, nm))
                continue
            arrow = _SRC[f].orig[sp[2]:L[1]]
            if "->" not in arrow:
                out["fail"].append("%s: %s::%s through '.' needs a downcast" % (t.tu, v, nm))
                continue
            if ent.get("cast"):
                out["fail"].append("%s: %s::%s needs both a downcast and a pointee cast" % (t.tu, v, nm))
                continue
            ins.setdefault((f, sp[1]), []).append(("((%s*)" % ent["down"], "fold downcast"))
            ins.setdefault((f, sp[2]), []).insert(0, (")", "fold downcast"))
            out["info"].setdefault("down_files", []).append((f, ent["down"]))
        if ent.get("argcasts"):
            call = n.parent
            if call is None or call.kind != "CXXMemberCallExpr":
                out["fail"].append("%s: %s::%s (argument casts) is not called" % (t.tu, v, nm))
                continue
            for j, cty in ent["argcasts"].items():
                j = int(j)
                if j + 1 >= len(call.children):
                    continue
                arg = call.children[j + 1]
                sa = strip(arg)
                if "<NullToPointer>" in arg.rest or (sa.kind == "IntegerLiteral" and sa.rest.rstrip().endswith(" 0")):
                    continue
                sp = node_span(t, sa)
                if not sp or sp[0] != f:
                    out["fail"].append("%s: argument %d of %s::%s not in source" % (t.tu, j + 1, v, nm))
                    continue
                ins.setdefault((f, sp[1]), []).append(("(%s)(" % cty, "fold argument cast"))
                ins.setdefault((f, sp[2]), []).insert(0, (")", "fold argument cast"))
        if ent.get("rcast"):
            call = n.parent
            if call is None or call.kind != "CXXMemberCallExpr":
                out["fail"].append("%s: %s::%s (returns %s) is not called" % (t.tu, v, nm, ent["rcast"]))
                continue
            p2 = call.parent
            while p2 is not None and (p2.kind == "ParenExpr" or (p2.kind == "ImplicitCastExpr" and
                                                                  "<LValueToRValue>" in p2.rest)):
                p2 = p2.parent
            if not (p2 is not None and (p2.kind == "CStyleCastExpr" or (p2.kind == "ImplicitCastExpr" and (
                    "<PointerToBoolean>" in p2.rest or ("<BitCast>" in p2.rest and "'void *'" in p2.rest))))):
                sp = node_span(t, call)
                if not sp or sp[0] != f:
                    out["fail"].append("%s: call of %s::%s not in source" % (t.tu, v, nm))
                    continue
                ins.setdefault((f, sp[1]), []).append(("((%s)" % ent["rcast"], "fold pointee cast"))
                ins.setdefault((f, sp[2]), []).insert(0, (")", "fold pointee cast"))
        if ent.get("cast") is not None:
            par, ch = n.parent, n
            while par is not None and par.kind in ("ParenExpr",) or (par is not None and par.kind ==
                                                                     "ImplicitCastExpr" and "<NoOp>" in par.rest):
                par, ch = par.parent, par
            if par is not None and ((par.kind in ("BinaryOperator", "CompoundAssignOperator") and
                                     re.search(r"'(?:=|\+=|-=|\|=|&=)'", par.rest) and par.children
                                     and par.children[0] is ch) or
                                    (par.kind == "UnaryOperator" and re.search(r"'(?:&|\+\+|--)'", par.rest))):
                ok = False
                if par.kind == "BinaryOperator" and len(par.children) > 1 and "'='" in par.rest:
                    rhs = par.children[1]
                    ok = "<NullToPointer>" in rhs.rest or strip(rhs).kind == "GNUNullExpr" or (
                        strip(rhs).kind == "IntegerLiteral" and strip(rhs).rest.rstrip().endswith(" 0"))
                    if not ok and ent.get("ctype") and ent["ctype"].endswith("*"):
                        sp = node_span(t, strip(rhs))
                        if sp and sp[0] == f:
                            ins.setdefault((f, sp[1]), []).append(("(%s)(" % ent["ctype"], "fold pointee cast"))
                            ins.setdefault((f, sp[2]), []).insert(0, (")", "fold pointee cast"))
                            ok = True
                elif par.kind == "UnaryOperator" and "'&'" in par.rest:
                    q3 = par.parent
                    while q3 is not None and q3.kind == "ParenExpr":
                        q3 = q3.parent
                    ok = q3 is not None and q3.kind == "CStyleCastExpr"   # &field reinterpreted anyway
                if ok:
                    continue
                out["fail"].append("%s: %s::%s (pointee %s) is written/addressed; a cast would not be an lvalue"
                                   % (t.tu, v, nm, ent["cast"]))
                continue
            if ent["cast"] == "":
                continue                        # a derived-class pointer read as the view's pointee type
            if ent.get("cptr"):
                # `field->m` where m is declared by the canonical pointee class or its bases: the
                # canonical pointer type reaches it without the cast
                q2 = n.parent
                while q2 is not None and (q2.kind == "ParenExpr" or (q2.kind == "ImplicitCastExpr" and
                                                                     "<LValueToRValue>" in q2.rest)):
                    q2 = q2.parent
                if q2 is not None and q2.kind == "MemberExpr" and "->" in q2.rest:
                    mt = ADDR_TAIL.search(q2.rest)
                    d = t.by_addr.get(mt.group(2)) if mt else None
                    rec = None
                    if d is not None:
                        rec = t.by_addr.get(parent_ref(d, "parent")) or d.parent
                    if rec is not None and name_of(rec) in ent["cptr"]:
                        continue
            # the value goes straight into an explicit cast, a truth test or a void* conversion: the
            # canonical pointer type serves as well
            q = par
            if ch is not None and ch.kind == "ImplicitCastExpr" and "<LValueToRValue>" in ch.rest:
                q = par
            p2 = n.parent
            while p2 is not None and (p2.kind == "ParenExpr" or (p2.kind == "ImplicitCastExpr" and
                                                                  "<LValueToRValue>" in p2.rest)):
                p2 = p2.parent
            if p2 is not None and (p2.kind == "CStyleCastExpr" or (p2.kind == "ImplicitCastExpr" and (
                    "<PointerToBoolean>" in p2.rest or ("<BitCast>" in p2.rest and "'void *'" in p2.rest)))):
                continue
            sp = node_span(t, n)
            if not sp or sp[0] != f:
                out["fail"].append("%s: %s::%s use not in source" % (t.tu, v, nm))
                continue
            ins.setdefault((f, sp[1]), []).append(("((%s)" % ent["cast"], "fold pointee cast"))
            ins.setdefault((f, sp[2]), []).insert(0, (")", "fold pointee cast"))
    for (f, o), lst in ins.items():
        E(out, f, o, o, "".join(x for x, _ in lst), lst[0][1])


SCAN["fold"] = scan_fold


def op_fold(ws, a):
    cls = a.cls
    db = json.load(open(os.path.join(ws.root, "data", "types", "layouts.json")))
    classes = db["classes"]
    c = classes.get(cls) or {}
    auth = c.get("authoritative")
    if not auth and not getattr(a, "header", None):
        raise Fail("%s has no authoritative header (pass --header FILE)" % cls)
    chainc = [CN.R(x) for x in ("C_vt627094", "C_vt61CE24", "C_vt627844", "C_vt627428")]
    downs = chainc[chainc.index(cls) + 1:] if cls in chainc else []
    if a.down is not None:
        downs = [x for x in a.down.split(",") if x]
    hdrs = []
    for x in [cls] + downs:
        ax = (classes.get(x) or {}).get("authoritative")
        if x == cls and getattr(a, "header", None):
            hdrs.append(a.header)
            continue
        if not ax:
            raise Fail("%s has no authoritative header" % x)
        hdrs.append(db["views"][ax["key"]]["file"])
    lay, vt, meths = fold_probe(ws, cls, downs, hdrs)
    plan = fold_plan(ws, a, db, lay, vt, meths, downs)
    missing = [v for v in a.views if not any(k.endswith(":" + v) for k in plan)]
    if missing:
        raise Fail("not in layouts.json (re-run collect.py): %s" % ", ".join(missing))
    defs = {v: view_defs(ws, v) for v in a.views}
    for v, ds in defs.items():
        if not ds:
            raise Fail("no definition of %s" % v)
    hdr = hdrs[0]
    inc = os.path.relpath(hdr, "Source")
    clo = ws.closure(hdr)
    for v, ds in defs.items():
        for f, s, e, ln in ds:
            if f in clo:
                raise Fail("%s is defined in %s, which %s includes" % (v, f, hdr))
    tus = set()
    for v in a.views:
        tus |= set(ws.mentioning(v)[0])
    vsize = {x["size"] for x in db["views"].values() if x["name"] in a.views and x["scope"] == "top"}
    derive_ok = vsize == {lay[cls]["size"]}
    res = run_scans(ws, sorted(tus), {"op": "fold", "views": a.views, "plan": plan, "derive_ok": derive_ok})
    edits, fails, notes = merge_edits(res)
    vals = sorted({x for r in res for x in r["info"].get("value", [])})
    vsz = {v: [x["size"] for x in db["views"].values() if x["name"] == v and x["scope"] == "top"] for v in a.views}
    if vals and any(s != lay[cls]["size"] for v in a.views for s in vsz[v]):
        fails.append("used by value / sizeof / arithmetic and sizeof differs from %s: %s" % (cls, "; ".join(vals[:4])))
    if fails:
        raise Fail("\n".join(fails))
    uses = collections.Counter(x for r in res for x in r["info"].get("uses", []))
    # definitions -> include of the canonical header; tokens -> the class
    texts = apply_to_texts(ws, edits)
    tag = "class"
    files = sorted(set(ws.files() + [f for f in ws.tus() if f.startswith("Source/host/")]))
    for f in files:
        s = ws.src(f)
        if not any(v in s.orig for v in a.views):
            continue
        cur = texts.get(f, s.orig)
        tmp = G.Src.__new__(G.Src)
        tmp.orig = cur
        ev = [(x, y, "tok") for x, y, tk in tmp.tokens() if tk in a.views]
        for v in a.views:
            if not any(ff == f for (ff, st, en, ln) in defs[v]):
                continue
            for m in re.compile(r"^[ \t]*(?:class|struct)\s+%s\b[^;{(]*\{" % re.escape(v), re.M).finditer(cur):
                j = match_brace(cur, m.end() - 1)
                k = re.compile(r"\s*;[ \t]*\n?").match(cur, j + 1)
                if not k:
                    raise Fail("cannot find the end of %s in %s" % (v, f))
                st2 = m.start()
                while True:
                    p = cur.rfind("\n", 0, max(st2 - 1, 0))
                    line = cur[p + 1:st2]
                    if st2 > 0 and re.match(r"^[ \t]*//", line) and v in line:
                        st2 = p + 1
                    else:
                        break
                ev.append((st2, k.end(), "drop"))
        ev.sort(key=lambda e: (e[0], e[2] != "drop"))
        inc_at = [m_.start() for m_ in re.finditer(r'#\s*include\s*"%s"' % re.escape(inc), cur)]
        has_inc = f == hdr
        out, pos = [], 0
        for x, y, kind in ev:
            if x < pos:
                continue                       # inside a dropped definition
            pre = cur[pos:x]
            if kind == "tok":
                km = re.search(r"\b(?:class|struct)\s+$", pre)
                if km:
                    pre = pre[:km.start()] + tag + " "
                out += [pre, cls]
            else:
                out.append(pre)
                # an include reaches this point only from an enclosing (or no) #if region: a view in
                # the native part after one in a guest-only `#ifndef MATCHED_NATIVE` part needs its own
                here = cond_stack(cur, x)
                if not has_inc and not any(here[:len(cond_stack(cur, i_))] == cond_stack(cur, i_)
                                           for i_ in inc_at if i_ < x):
                    out.append('#include "%s"   // folded: %s\n' % (inc, ", ".join(a.views)))
                    inc_at.append(x)
            pos = y
        out.append(cur[pos:])
        new = "".join(out)
        if new != s.orig:
            texts[f] = new
    hdr_of = dict(zip([cls] + downs, hdrs))
    for f, d in sorted({tuple(x) for r in res for x in r["info"].get("down_files", [])}):
        h = hdr_of[d]
        if h in ws.closure(f) or f == h:
            continue
        if f in ws.closure(h):
            raise Fail("downcast to %s in %s, which %s includes" % (d, f, h))
        cur = texts.get(f, ws.src(f).orig)
        m1 = INCLUDE.search(cur)
        line = '#include "%s"   // downcasts of folded views\n' % os.path.relpath(h, "Source")
        if m1:
            e1 = cur.find("\n", m1.end())
            e1 = len(cur) if e1 < 0 else e1 + 1
            texts[f] = cur[:e1] + line + cur[e1:]
        else:
            texts[f] = line + cur
    ncast = sum(txt.count("((") for (f, a_, b_), (txt, why) in edits.items() if why == "fold pointee cast")
    ndown = sum(txt.count("((") for (f, a_, b_), (txt, why) in edits.items() if why == "fold downcast")
    notes.append("pointee casts added: %d, downcasts added: %d" % (ncast, ndown))
    der = sorted({x for r in res for x in r["info"].get("derived", [])})
    if der:
        notes.append("derived classes rebased onto %s: %s" % (cls, ", ".join(sorted({d.split(":")[-1] for d in der}))))
    notes.append("fold %s -> %s: %d member uses (%s)" % (", ".join(a.views), cls, sum(uses.values()), ", ".join(
        "%s x%d" % (k, n) for k, n in uses.most_common(12))))
    return texts, [], notes


# ---- uncast: drop no-op casts left by folds ((C*)p where p already is a C*)

def scan_uncast(t, op, out):
    classes = set(op["classes"])

    def veto(n):
        # this parse keeps the cast (natively a GPTR(T) field is GuestPtr32<T>, converted by an operator;
        # the guest parse sees a plain T*): veto the edit another parse would make at this cast
        vs = node_span(t, n)
        if vs:
            out["notes"].append("UNCAST-VETO %s %d" % (vs[0], vs[1]))

    for n in t.top.walk():
        if n.kind != "CStyleCastExpr" or not n.children:
            continue
        to = ntype(decl_type(n)[0] or "")
        if not to.endswith("*") or to.rstrip("* ") not in classes:   # C* and C** (pointer arrays)
            continue
        if "<NoOp>" not in n.rest or any("UserDefinedConversion" in x.rest or "ConstructorConversion" in x.rest
                                         for x in n.children[0].walk()):
            veto(n)
            continue
        sub = strip(n.children[0])
        if ntype(decl_type(sub)[0] or "") != to:
            veto(n)
            continue
        if sub.kind not in ("DeclRefExpr", "CXXThisExpr", "MemberExpr", "CXXMemberCallExpr", "CallExpr",
                            "ArraySubscriptExpr", "ParenExpr"):
            veto(n)
            continue
        par = n.parent
        wrapped = par is not None and par.kind == "ParenExpr"
        # ((C*)x) -> x; a bare (C*)x -> x too (x is a postfix expression, so dropping the
        # cast cannot change how the surrounding expression parses)
        sp = node_span(t, par if wrapped else n)
        si = node_span(t, n.children[0])
        if not sp or not si or sp[0] != si[0]:
            continue
        f = sp[0]
        txt = _SRC[f].orig[sp[1]:sp[2]]
        pat = r"^\(\s*\(\s*(?:class\s+|struct\s+)?(\w+)\s*\*+\s*\)\s*" if wrapped else \
            r"^\(\s*(?:class\s+|struct\s+)?(\w+)\s*\*+\s*\)\s*"
        m = re.match(pat, txt)
        if not m or m.group(1) not in classes or _SRC[f].line_of(sp[1]) in _SRC[f].macro_lines():
            continue
        inner = _SRC[f].orig[si[1]:si[2]]
        if sp[1] + m.end() != si[1] or _SRC[f].orig[si[2]:sp[2]].strip() != (")" if wrapped else ""):
            continue
        E(out, f, sp[1], sp[2], inner, "uncast")


SCAN["uncast"] = scan_uncast


# ---- uncast --all: every pointer cast the expression does not need (any target type)

IMPL_KIND = re.compile(r"<(\w+)")
POSTFIX_KINDS = ("DeclRefExpr", "CXXThisExpr", "MemberExpr", "CXXMemberCallExpr", "CallExpr", "ArraySubscriptExpr",
                 "ParenExpr")


def rec_bases(t, name):
    out = []
    for r in t.records.get(name, []):
        for c in r.children:
            if c.kind in ("public", "private", "protected"):
                m = re.search(r"'([^']*)'", c.rest)
                if m:
                    out.append(ntype(m.group(1)))
        if out:
            break
    return out


def rec_chain(t, name, depth=0):
    out = [name]
    if depth > 16:
        return out
    for b in rec_bases(t, name):
        out += rec_chain(t, b, depth + 1)
    return out


def rec_declares(t, name, member):
    for r in t.records.get(name, []):
        for c in r.children:
            if c.kind in ("FieldDecl", "CXXMethodDecl", "VarDecl", "CXXConversionDecl") and name_of(c) == member:
                return True
    return False


def pointee(ty):
    ty = ntype(ty)
    return ty[:-1].strip() if ty.endswith("*") and not ty.endswith("**") else None


def member_reachable(t, src_ptr, owner, member):
    """`x->member` (x: src_ptr) binds to owner::member: owner is in src's chain and no class between them
    declares the same name."""
    s = pointee(src_ptr)
    if not s or owner is None or s not in t.records:
        return False
    ch = rec_chain(t, s)
    if owner not in ch:
        return False
    for c in ch[:ch.index(owner)]:
        if rec_declares(t, c, member):
            return False
    return True


def overloaded(t, callee):
    """A call whose callee name has more than one declared signature in the TU (an argument's type may pick
    another overload when its cast goes)."""
    if callee is None:
        return True
    nm = name_of(callee)
    if not nm:
        return True
    idx = getattr(t, "_ovl", None)
    if idx is None:
        idx = {}
        for n in t.top.walk():
            if n.kind in ("FunctionDecl", "CXXMethodDecl", "CXXConstructorDecl"):
                k = name_of(n)
                if k:
                    idx.setdefault(k, set()).add(decl_type(n)[0])
        t._ovl = idx
    return len(idx.get(nm, ())) > 1


def callee_decl(t, call):
    c0 = call.children[0] if call.children else None
    if c0 is None:
        return None
    n = strip(c0)
    if n.kind == "MemberExpr":
        m = ADDR_TAIL.search(n.rest)
        return t.by_addr.get(m.group(2)) if m else None
    if n.kind == "DeclRefExpr":
        m = DREF.search(n.rest)
        return t.by_addr.get(m.group(1)) if m else None
    return None


def qtype(t):
    """ntype that keeps const/volatile."""
    t = re.sub(r"\b(struct|class|union|enum)\s+", "", (t or "").strip())
    return re.sub(r"\s+", " ", t).replace(" *", "*").strip()


REMAP = [False]
PADNAME = re.compile(r"^(pad|_pad|f_pad|gap|unk|_unk)")


def tu_layout(t):
    lay = getattr(t, "_lay", None)
    if lay is None:
        try:
            lay = layouts_of(t.root, t.tu)
        except Exception:
            lay = {}
        t._lay = lay
    return lay


def top_index(t, n):
    """Index of n's top-level declaration in the TU (declaration order)."""
    idx = getattr(t, "_topidx", None)
    if idx is None:
        tu = t.top
        while len(tu.children) == 1 and tu.kind != "TranslationUnitDecl":
            tu = tu.children[0]
        idx = {id(c): i for i, c in enumerate(tu.children)}
        t._topidx = idx
    while n is not None and id(n) not in idx:
        n = n.parent
    return idx.get(id(n)) if n is not None else None


def complete_at(t, name, use):
    """name's definition comes before the top-level declaration holding use (VC6: no use of an incomplete
    class)."""
    u = top_index(t, use)
    for r in t.records.get(name, [])[:1]:
        d = top_index(t, r)
        return d is not None and u is not None and d < u
    return False


def split_fn_type(ty):
    """'R (A, B) __attribute__((thiscall))' -> (R, [A, B]) or None."""
    ty = re.sub(r"\s*__attribute__\(\(\w+\)\)\s*$", "", ty or "").strip()
    m = re.match(r"^(.*?)\s*\((.*)\)$", ty)
    if not m or "(" in m.group(1):
        return None
    ps = [ntype(x) for x in split_params(m.group(2))] if m.group(2).strip() not in ("", "void") else []
    return ntype(m.group(1)), ps


def arg_fits(t, a, P):
    """The argument expression a converts to parameter type P without changing its bits."""
    a0 = strip(a)
    A = ntype(decl_type(a0)[0] or "")
    if A == P:
        return True
    if P.endswith("*") and A.endswith("*"):
        if P in ("void*",):
            return not A.startswith("const ")
        pa, pp = pointee(A), pointee(P)
        return bool(pa and pp and pa in t.records and pp in rec_chain(t, pa))
    if P.endswith("*") and a0.kind == "IntegerLiteral" and a0.rest.rstrip().endswith(" 0"):
        return True
    if P in INTLIKE and A in INTLIKE:
        return True
    return False


INT_RANGE = {"char": (-128, 127), "signed char": (-128, 127), "unsigned char": (0, 255), "bool": (0, 1),
             "short": (-32768, 32767), "unsigned short": (0, 65535), "int": (-2 ** 31, 2 ** 31 - 1),
             "long": (-2 ** 31, 2 ** 31 - 1), "unsigned int": (0, 2 ** 32 - 1), "unsigned": (0, 2 ** 32 - 1),
             "unsigned long": (0, 2 ** 32 - 1)}


def lit_fits(x, P, Pv):
    """x is an integer constant both integral parameter types P and Pv hold."""
    if P not in INT_RANGE or Pv not in INT_RANGE:
        return False
    a = strip(x)
    neg = False
    if a.kind == "UnaryOperator" and "prefix '-'" in a.rest and a.children:
        neg, a = True, strip(a.children[0])
    if a.kind not in ("IntegerLiteral", "CharacterLiteral"):
        return False
    m = re.search(r" (\d+)\s*$", a.rest)
    if not m:
        return False
    v = -int(m.group(1)) if neg else int(m.group(1))
    return all(INT_RANGE[T][0] <= v <= INT_RANGE[T][1] for T in (P, Pv))


def call_compatible(t, cast, vty, cty):
    """A call through the view (method type vty) can call the method of type cty instead: the same number of
    parameters, every argument fits cty's parameter, and the return type is the same (or the result is
    unused and neither returns float)."""
    a, b = split_fn_type(vty), split_fn_type(cty)
    if not a or not b or len(a[1]) != len(b[1]) or "..." in a[1] or "..." in b[1]:
        return False
    me = cast.parent
    while me is not None and me.kind in ("ParenExpr", "ImplicitCastExpr"):
        me = me.parent
    call = me.parent if me is not None and me.kind == "MemberExpr" else None
    if call is None or call.kind != "CXXMemberCallExpr" or call.children[0] is not me:
        return False
    args = call.children[1:]
    if len(args) != len(b[1]):
        return False
    for x, P, Pv in zip(args, b[1], a[1]):
        if P != Pv and lit_fits(x, P, Pv):
            continue                         # an integer constant: `push imm` whatever the integral type
        if P != Pv and not (P.endswith("*") and Pv.endswith("*")) and not (P in INTLIKE and Pv in INTLIKE):
            return False                     # an arithmetic parameter of another type: other code at the call
        if not arg_fits(t, x, P):
            return False
    if a[0] != b[0]:
        q = call.parent
        while q is not None and q.kind in ("ParenExpr", "ExprWithCleanups"):
            q = q.parent
        if q is None or q.kind != "CompoundStmt" or "float" in a[0] or "float" in b[0] or "double" in a[0] + b[0]:
            return False
    return True


def remap_member(t, cast, st, md, own, name, view=None):
    """`((V*)x)->m`: the member of x's own class at the same offset with the same type (a field), or the
    non-virtual method with the same _ADDR suffix and the same type; None if there is none (or two)."""
    s = pointee(st)
    if not s or s not in t.records or own is None or not complete_at(t, s, cast):
        return None
    if md.kind == "FieldDecl":
        lay = tu_layout(t)
        to = view or pointee(ntype(decl_type(cast)[0] or ""))
        if not to or to not in lay or s not in lay:
            return None
        mine = [(o, ty) for o, n, ty, rec in flat_layout(lay, to) if n == name and rec == own]
        if len(mine) != 1:
            return None
        off, ty = mine[0]
        if "(" in ty:
            return None
        for mm in lay[own]["members"]:
            if mm.get("name") == name and mm.get("bits"):
                return None
        hits = [(n, rec) for o, n, ty2, rec in flat_layout(lay, s)
                if o == off and ntype(ty2) == ntype(ty) and not PADNAME.match(n)]
        hits = [h for h in hits if member_reachable(t, st, h[1], h[0])]
        if len(hits) != 1:
            return None
        for mm in lay[hits[0][1]]["members"]:
            if mm.get("name") == hits[0][0] and mm.get("bits"):
                return None
        return hits[0][0]
    if md.kind == "CXXMethodDecl" and "virtual" in ((C.meth_info(md) or {}).get("tail") or ""):
        # a slot call: the slot with the same vftable index and signature in x's own class
        vt = getattr(t, "_vt", None)
        if vt is None:
            try:
                vt = C.vtables(t.root, t.tu)
            except Exception:
                vt = {}
            t._vt = vt
        V = view or pointee(ntype(decl_type(cast)[0] or ""))
        if V not in vt or s not in vt:
            return None
        idx = [e["slot"] for e in vt[V] if e["name"] == name]
        if len(idx) != 1 or idx[0] >= len(vt[s]):
            return None
        a, b = vt[V][idx[0]], vt[s][idx[0]]
        if a["name"].startswith("~") or b["name"].startswith("~"):
            return None
        if (a["ret"], a["params"]) != (b["ret"], b["params"]) and not call_compatible(
                t, cast, "%s (%s)" % (a["ret"], a["params"]), "%s (%s)" % (b["ret"], b["params"])):
            return None
        nn = b["name"]
        if len([e for e in vt[s] if e["name"] == nn]) != 1:
            return None
        tys = set()
        own2 = None
        for X in rec_chain(t, s):
            for r in t.records.get(X, [])[:1]:
                for c in r.children:
                    if c.kind == "CXXMethodDecl" and name_of(c) == nn:
                        tys.add(decl_type(c)[0])
                        own2 = own2 or X
        if len(tys) != 1 or not member_reachable(t, st, own2, nn):
            return None
        return nn
    if md.kind == "CXXMethodDecl":
        mi = C.meth_info(md) or {}
        if "virtual" in (mi.get("tail") or "") or "static" in (mi.get("tail") or ""):
            return None
        sm = SUFFIX.search(name)
        if not sm:
            return None
        ty = decl_type(md)[0]
        hits = []
        for X in rec_chain(t, s):
            for r in t.records.get(X, [])[:1]:
                for c in r.children:
                    if c.kind != "CXXMethodDecl":
                        continue
                    cn = name_of(c) or ""
                    cm = SUFFIX.search(cn)
                    if not cm or cm.group(1).upper() != sm.group(1).upper():
                        continue
                    ci = C.meth_info(c) or {}
                    if "virtual" in (ci.get("tail") or "") or "static" in (ci.get("tail") or ""):
                        continue
                    if (decl_type(c)[0] == ty or call_compatible(t, cast, ty, decl_type(c)[0])) and \
                            (cn, X) not in hits:
                        hits.append((cn, X))
        hits = [h for h in hits if member_reachable(t, st, h[1], h[0])]
        names = set(h[0] for h in hits)
        if len(names) != 1:
            return None
        tys = set()
        for X in rec_chain(t, s):
            for r in t.records.get(X, [])[:1]:
                for c in r.children:
                    if c.kind == "CXXMethodDecl" and name_of(c) == hits[0][0]:
                        tys.add(decl_type(c)[0])
        if len(tys) != 1:
            return None                      # overloaded: the call may pick another one
        return hits[0][0]
    return None


view_cast_node = [None]


def remap_field_ptr(t, view, st, md, own, name):
    """A field of the view whose counterpart in x's class sits at the same offset as a pointer to another
    record: (counterpart name, its pointee) or None."""
    s = pointee(st)
    if not s or s not in t.records or md.kind != "FieldDecl":
        return None
    lay = tu_layout(t)
    if view not in lay or s not in lay or not complete_at(t, s, view_cast_node[0]):
        return None
    mine = [(o, ty) for o, n, ty, rec in flat_layout(lay, view) if n == name and rec == own]
    if len(mine) != 1:
        return None
    off, ty = mine[0]
    if not pointee(ntype(ty)):
        return None
    hits = [(n, rec, ty2) for o, n, ty2, rec in flat_layout(lay, s)
            if o == off and pointee(ntype(ty2)) and pointee(ntype(ty2)) in t.records and not PADNAME.match(n)]
    hits = [h for h in hits if member_reachable(t, st, h[1], h[0])]
    if len(hits) != 1:
        return None
    return hits[0][0], ntype(hits[0][2])


def remap_chain(t, cast, st, me, depth=0):
    """`((V*)x)->a->b`: a's counterpart in x's class is a pointer to another record R; b resolves from R
    (reachable, or remapped, or a further link of the chain): the names along the chain, or None."""
    if depth > 3 or me is None or me.kind != "MemberExpr" or "->" not in me.rest:
        return None
    m = ADDR_TAIL.search(me.rest)
    md = t.by_addr.get(m.group(2)) if m else None
    if md is None:
        return None
    view = pointee(ntype(decl_type(cast)[0] or "")) if depth == 0 else None
    if depth == 0:
        view_cast_node[0] = cast
        r = remap_field_ptr(t, view, st, md, owner_rec(t, md), m.group(1))
    else:
        return None
    if not r:
        return None
    nn, nty = r
    # the next member access on the value
    p = me.parent
    while p is not None and p.kind in ("ParenExpr", "ImplicitCastExpr"):
        if p.kind == "ImplicitCastExpr" and "<LValueToRValue>" not in p.rest and "<NoOp>" not in p.rest and \
                "DerivedToBase" not in p.rest:
            return None
        p = p.parent
    if p is None or p.kind != "MemberExpr" or "->" not in p.rest:
        return None
    m2 = ADDR_TAIL.search(p.rest)
    md2 = t.by_addr.get(m2.group(2)) if m2 else None
    if md2 is None or not complete_at(t, pointee(nty), cast):
        return None
    own2 = owner_rec(t, md2)
    if member_reachable(t, nty, own2, m2.group(1)):
        return [nn, m2.group(1)]
    vty = ntype(decl_type(me)[0] or "")
    if not vty.endswith("*"):
        vty += "*"
    n2 = remap_member_from(t, cast, vty, nty, md2, own2, m2.group(1))
    if n2:
        return [nn, n2]
    return None


def remap_member_from(t, cast, vptr, st, md, own, name):
    """remap_member for a member of the record vptr points to, read from st."""
    return remap_member(t, cast, st, md, own, name, view=pointee(vptr))


def uncast_reason(t, n):
    """Why the cast node n can go (None: it stays)."""
    to = ntype(decl_type(n)[0] or "")
    if not to.endswith("*") or "(" in to:
        return None
    kinds = [IMPL_KIND.search(n.rest).group(1) if IMPL_KIND.search(n.rest) else "?"]
    c = n.children[0]
    while c.kind == "ImplicitCastExpr" and c.children:
        km = IMPL_KIND.search(c.rest)
        kinds.append(km.group(1) if km else "?")
        c = c.children[0]
    if any(k in ("UserDefinedConversion", "ConstructorConversion") for k in kinds) or \
            any("UserDefinedConversion" in x.rest or "ConstructorConversion" in x.rest for x in n.children[0].walk()):
        return None
    sub = strip(n.children[0])
    st = ntype(decl_type(sub)[0] or "")
    if not st.endswith("*") or "(" in st:
        return None
    kinds = [k for k in kinds if k not in ("LValueToRValue", "NoOp", "ArrayToPointerDecay")]
    if qtype(decl_type(sub)[0]) != st and ("const" in qtype(decl_type(sub)[0]) or "volatile" in qtype(decl_type(sub)[0])):
        return None                          # a cast that drops a qualifier
    if "volatile" in qtype(decl_type(n)[0]):
        return None
    if st == to:
        return "same"
    # the context the cast's value goes into
    p = n.parent
    while p is not None and p.kind == "ParenExpr":
        p = p.parent
    if p is None:
        return None
    impl = None
    if p.kind == "ImplicitCastExpr":
        km = IMPL_KIND.search(p.rest)
        impl = km.group(1) if km else "?"
        q = p.parent
        while q is not None and q.kind == "ParenExpr":
            q = q.parent
        ctx = q
    else:
        ctx = p
    if ctx is None:
        return None
    upcast = kinds and all(k in ("DerivedToBase", "UncheckedDerivedToBase") for k in kinds)
    if ctx.kind == "MemberExpr" and "->" in ctx.rest and impl in (None, "UncheckedDerivedToBase", "DerivedToBase"):
        m = ADDR_TAIL.search(ctx.rest)
        if not m:
            return None
        md = t.by_addr.get(m.group(2))
        if md is None:
            return None
        own = owner_rec(t, md)
        if member_reachable(t, st, own, m.group(1)):
            return "member"
        if REMAP[0]:
            nn = remap_member(t, n, st, md, own, m.group(1))
            if nn:
                return "remap=" + nn
            ch = remap_chain(t, n, st, ctx)
            if ch:
                return "remap=" + ",".join(ch)
        return None
    if impl == "PointerToBoolean":
        return "bool"
    if impl is not None and not (impl in ("BitCast", "NoOp") and ntype(decl_type(p)[0] or "") in ("void*", "const void*")):
        return None
    tgt = to if impl is None else ntype(decl_type(p)[0] or "")
    voidtgt = tgt in ("void*", "const void*")
    if not (upcast or voidtgt):
        return None
    if voidtgt and (st.startswith("const ") and tgt == "void*"):
        return None
    if ctx.kind in ("CallExpr", "CXXMemberCallExpr", "CXXConstructExpr"):
        if ctx.kind != "CXXConstructExpr" and ctx.children and (p if impl is None else p) is ctx.children[0]:
            return None
        if ctx.kind == "CXXConstructExpr":
            return None
        if overloaded(t, callee_decl(t, ctx)):
            return None
        if "..." in (decl_type(callee_decl(t, ctx))[0] or "..."):
            return None                      # variadic: the argument is not converted
        return "arg"
    if ctx.kind == "VarDecl":
        if ntype((C.field_info(ctx) or {}).get("type") or decl_type(ctx)[0] or "") == tgt:
            return "init"
        return None
    if ctx.kind == "BinaryOperator":
        op_m = re.search(r"'([^']*)'\s*$", ctx.rest)
        op_ = op_m.group(1) if op_m else ""
        if len(ctx.children) != 2:
            return None
        me = n if impl is None else p
        other = ctx.children[0] if ctx.children[1] is me or strip(ctx.children[1]) is strip(me) else ctx.children[1]
        if op_ == "=" and other is ctx.children[0] and ntype(decl_type(other)[0] or "") == tgt:
            return "assign"
        o2 = other
        while o2.kind in ("ParenExpr", "ImplicitCastExpr") and o2.children:
            o2 = o2.children[0]
        if o2.kind == "CStyleCastExpr":
            return None                      # `(T*)a == (T*)b`: one of them stays
        if op_ in ("==", "!=") and impl is None and (ntype(decl_type(strip(other))[0] or "") == tgt or (
                strip(other).kind == "IntegerLiteral" and strip(other).rest.rstrip().endswith(" 0"))):
            return "compare"
        return None
    return None


def scan_uncast_all(t, op, out):
    REMAP[0] = bool(op.get("remap"))
    for n in t.top.walk():
        if n.kind != "CStyleCastExpr" or not n.children:
            continue
        to = ntype(decl_type(n)[0] or "")
        if not to.endswith("*"):
            continue
        vs = node_span(t, n)
        why = uncast_reason(t, n)
        if why is None:
            if vs:
                out["notes"].append("UNCAST-VETO %s %d" % (vs[0], vs[1]))
            continue
        par = n.parent
        wrapped = par is not None and par.kind == "ParenExpr"
        sp = node_span(t, par if wrapped else n)
        si = node_span(t, n.children[0])
        if not sp or not si or sp[0] != si[0]:
            if vs:
                out["notes"].append("UNCAST-VETO %s %d" % (vs[0], vs[1]))
            continue
        f = sp[0]
        txt = _SRC[f].orig[sp[1]:sp[2]]
        pre = r"^\(\s*\(\s*(?:const\s+)?(?:class\s+|struct\s+|unsigned\s+)?[\w:]+(?:\s+\w+)?\s*\*+\s*\)\s*" if wrapped \
            else r"^\(\s*(?:const\s+)?(?:class\s+|struct\s+|unsigned\s+)?[\w:]+(?:\s+\w+)?\s*\*+\s*\)\s*"
        m = re.match(pre, txt)
        if not m or _SRC[f].line_of(sp[1]) in _SRC[f].macro_lines():
            continue
        if sp[1] + m.end() != si[1] or _SRC[f].orig[si[2]:sp[2]].strip() != (")" if wrapped else ""):
            continue
        inner = _SRC[f].orig[si[1]:si[2]]
        subn = strip(n.children[0])
        sk = subn.kind
        # `*(T*)&x` with x a T: the whole dereference becomes x
        dp = par.parent if wrapped else par
        while dp is not None and dp.kind == "ParenExpr":
            dp = dp.parent
        if why == "same" and sk == "UnaryOperator" and "prefix '&'" in subn.rest and dp is not None and \
                dp.kind == "UnaryOperator" and "prefix '*'" in dp.rest and subn.children:
            ds = node_span(t, dp)
            xs = node_span(t, subn.children[0])
            if ds and xs and ds[0] == f and xs[0] == f and ds[1] < sp[1] and \
                    _SRC[f].orig[ds[1]:sp[1]].strip() in ("*", "*(") and _SRC[f].line_of(ds[1]) not in _SRC[f].macro_lines():
                x = _SRC[f].orig[xs[1]:xs[2]]
                if strip(subn.children[0]).kind not in POSTFIX_KINDS:
                    x = "(" + x + ")"
                tail = _SRC[f].orig[sp[2]:ds[2]]
                if tail.strip() == "" and _SRC[f].orig[ds[1]:sp[1]].strip() == "*":
                    E(out, f, ds[1], ds[2], x, "uncast:deref:%d" % (vs[1] if vs else -1))
                    continue
        if why.startswith("remap="):
            names = why.split("=", 1)[1].split(",")
            me = dp
            txt2 = None
            pos = sp[2]
            parts = []
            for i, nn in enumerate(names):
                while me is not None and me.kind in ("ParenExpr", "ImplicitCastExpr"):
                    me = me.parent
                ma = ADDR_TAIL.search(me.rest) if me is not None and me.kind == "MemberExpr" else None
                if not ma:
                    break
                L = t.loc(me.e or me.b, ma.group(1))
                if not L or L[0] != f or L[1] < pos:
                    break
                gap = _SRC[f].orig[pos:L[1]]
                if gap.strip() != "->":
                    break
                parts.append(gap + nn)
                pos = L[1] + len(ma.group(1))
                me = me.parent
            else:
                txt2 = "".join(parts)
            if txt2 is None or not wrapped:
                continue
            if sk not in POSTFIX_KINDS:
                inner = "(" + inner + ")"
            E(out, f, sp[1], pos, inner + txt2, "uncast:remap:%d" % (vs[1] if vs else -1))
            continue
        if wrapped and sk not in POSTFIX_KINDS:
            inner = "(" + inner + ")"
        else:
            d0 = n.children[0]
            while d0.kind == "ImplicitCastExpr" and d0.children:
                d0 = d0.children[0]
            if not wrapped and d0.kind == "ParenExpr" and d0.children and inner.startswith("(") and \
                    inner.endswith(")") and d0.children[0].kind in POSTFIX_KINDS + ("CStyleCastExpr", "UnaryOperator"):
                inner = inner[1:-1].strip()
        E(out, f, sp[1], sp[2], inner, "uncast:%s:%d" % (why, vs[1] if vs else -1))


SCAN["uncast_all"] = scan_uncast_all


def scan_castrep(t, op, out):
    """report: pointer casts whose operand is a field / variable: (decl key, operand type, target type, file:line)."""
    for n in t.top.walk():
        if n.kind != "CStyleCastExpr" or not n.children:
            continue
        to = ntype(decl_type(n)[0] or "")
        if not to.endswith("*"):
            continue
        x = strip(n.children[0])
        key = None
        if x.kind == "MemberExpr":
            m = ADDR_TAIL.search(x.rest)
            if m and m.group(2) in t.by_addr:
                d = t.by_addr[m.group(2)]
                if d.kind == "FieldDecl":
                    key = "%s::%s" % (owner_rec(t, d), m.group(1))
                    L = t.loc(d.b) if d.b else None
                    if L and L[0] != "?":
                        key += "@%s:%d" % (L[0], _SRC[L[0]].line_of(L[1]))
        elif x.kind == "DeclRefExpr":
            m = DREF.search(x.rest)
            if m and op.get("locals") and " Var " in " " + x.rest and m.group(1) in t.by_addr:
                d = t.by_addr[m.group(1)]
                if d.kind == "VarDecl" and d.parent is not None and d.parent.kind == "DeclStmt":
                    L = t.loc(d.b) if d.b else None
                    if L and L[0] != "?":
                        key = "local:%s@%s:%d" % (name_of(d), L[0], _SRC[L[0]].line_of(L[1]))
            elif m and x.rest.find("Var ") >= 0 and m.group(1) in t.by_addr:
                d = t.by_addr[m.group(1)]
                if d.parent is not None and d.parent.kind in ("TranslationUnitDecl", "LinkageSpecDecl"):
                    key = "::" + name_of(d)
                    L = t.loc(d.b) if d.b else None
                    if L and L[0] != "?":
                        key += "@%s:%d" % (L[0], _SRC[L[0]].line_of(L[1]))
        if not key:
            continue
        xt = ntype(decl_type(x)[0] or "")
        vs = node_span(t, n)
        where = "%s:%d" % (vs[0], _SRC[vs[0]].line_of(vs[1])) if vs else "?"
        out["notes"].append("CASTREP\t%s\t%s\t%s\t%s\t%s" % (t.mode, key, xt, to, where))


SCAN["castrep"] = scan_castrep


def _is_poly(t, name, depth=0):
    for r in t.records.get(name, [])[:1]:
        for c in r.children:
            if c.kind == "CXXMethodDecl" and " virtual" in " " + (c.rest or ""):
                return True
            if c.kind == "CXXBaseSpecifier" or (c.kind == "public" and depth < 6):
                pass
        for b in rec_bases(t, name):
            if depth < 6 and _is_poly(t, b, depth + 1):
                return True
    return False


def _has_fields(t, name):
    for r in t.records.get(name, [])[:1]:
        for c in r.children:
            if c.kind == "FieldDecl":
                return True
    return False


def scan_vtrep(t, op, out):
    """report: ((V*)x)->slot() where V is a fields-free slot view: (x's class, its polymorphism, V)."""
    for n in t.top.walk():
        if n.kind != "CStyleCastExpr" or not n.children:
            continue
        V = pointee(ntype(decl_type(n)[0] or ""))
        if not V or V not in t.records or _has_fields(t, V) or not _is_poly(t, V):
            continue
        p = n.parent
        while p is not None and p.kind in ("ParenExpr", "ImplicitCastExpr"):
            p = p.parent
        if p is None or p.kind != "MemberExpr":
            continue
        x = strip(n.children[0])
        X = pointee(ntype(decl_type(x)[0] or ""))
        if not X:
            continue
        vs = node_span(t, n)
        where = "%s:%d" % (vs[0], _SRC[vs[0]].line_of(vs[1])) if vs else "?"
        out["notes"].append("VTREP\t%s\t%s\t%s\t%s" % (X, "poly" if _is_poly(t, X) else "plain", V, where))


SCAN["vtrep"] = scan_vtrep


# ---- bofix: byte offsets onto declared fields

INTLIKE = {"int", "unsigned int", "long", "unsigned long", "unsigned"}


def field_slots(lay, name, base=0, path="", depth=0):
    """[(abs off, size, access path, type)] through bases and embedded records; arrays as one slot."""
    r = lay.get(name)
    if r is None or depth > 8:
        return []
    sizes = {k: v["size"] for k, v in lay.items()}
    out = []
    for m in r["members"]:
        if m["kind"] == "base":
            out += field_slots(lay, C.strip_tag(m["type"]), base + m["off"], path, depth + 1)
        elif m["kind"] == "field" and m.get("name") and not m.get("bits"):
            ty = m["type"]
            nm = path + m["name"]
            if PADNAME.match(m["name"]) and ("[" in ty or ntype(ty) in ("char", "unsigned char")):
                continue
            sz = C.type_size(ty, sizes) or 0
            out.append((base + m["off"], sz, nm, ty))
            bt = ntype(ty)
            if "[" not in bt and not bt.endswith("*") and "(" not in bt and bt in lay:
                out += field_slots(lay, bt, base + m["off"], nm + ".", depth + 1)
    return out


def bo_resolve(lay, rec, off, T):
    """(access path, field type, exact) for +off read as T: an exact field / array element first, then a field
    starting at off of the same size."""
    sizes = {k: v["size"] for k, v in lay.items()}
    tsz = C.type_size(T, sizes)
    cands = []
    for o, sz, nm, ty in field_slots(lay, rec):
        mm = re.match(r"^(.*?)\s*\[(\d+)\]$", ntype(ty))
        if mm and "[" not in mm.group(1) and int(mm.group(2)) > 0:
            es = sz // int(mm.group(2)) if sz else 0
            if es and o <= off < o + sz and (off - o) % es == 0:
                cands.append((nm + "[%d]" % ((off - o) // es), mm.group(1), es))
        elif o == off:
            cands.append((nm, ty, sz))
    for nm, ty, sz in cands:
        if ntype(ty) == ntype(T):
            return nm, ty, True
    for nm, ty, sz in cands:
        if tsz and sz == tsz and "(" not in ntype(ty) and ntype(ty) not in lay:
            return nm, ty, False
    return None


def native_gptr(t, rec, path):
    """The field at the end of path (from rec) is declared GPTR(T) (GuestPtr32 in the native parse)."""
    name = re.sub(r"\[\d+\]$", "", path.split(".")[-1])
    for X in rec_chain(t, rec):
        for r in t.records.get(X, [])[:1]:
            for c in r.children:
                if c.kind == "FieldDecl" and name_of(c) == name:
                    return "GuestPtr32" in (c.rest or "")
    return "." in path                           # an embedded record's field: unknown, be safe


def scan_bofix(t, op, out):
    lay = None
    for c in t.top.walk():
        if c.kind != "CStyleCastExpr" or not c.children:
            continue
        T = ntype(decl_type(c)[0] or "")
        if not T.endswith("*"):
            continue
        b = c.children[0]
        while b.kind in ("ParenExpr", "ImplicitCastExpr") and b.children:
            b = b.children[0]
        if b.kind != "BinaryOperator" or "'+'" not in b.rest or len(b.children) != 2:
            continue
        if ntype(decl_type(b)[0] or "") not in ("char*", "unsigned char*"):
            continue
        lhs, rhs = strip(b.children[0]), strip(b.children[1])
        if rhs.kind != "IntegerLiteral" or lhs.kind != "CStyleCastExpr" or not lhs.children:
            continue
        mo = re.search(r"'[^']*' (\d+)\s*$", rhs.rest)
        if not mo:
            continue
        off = int(mo.group(1))
        x = strip(lhs.children[0])
        xt = ntype(decl_type(x)[0] or "")
        rec = pointee(xt)
        vs = node_span(t, c)
        def veto():
            if vs:
                out["notes"].append("UNCAST-VETO %s %d" % (vs[0], vs[1]))
        if not rec or rec not in t.records or not complete_at(t, rec, c):
            veto()
            continue
        if lay is None:
            lay = tu_layout(t)
        T0 = T[:-1].strip()
        res = bo_resolve(lay, rec, off, T0)
        # deref context
        p = c.parent
        while p is not None and p.kind == "ParenExpr":
            p = p.parent
        deref = p is not None and p.kind == "UnaryOperator" and "prefix '*'" in p.rest
        q = p.parent if deref else None
        while q is not None and q.kind == "ParenExpr":
            q = q.parent
        rvalue = deref and q is not None and q.kind == "ImplicitCastExpr" and "<LValueToRValue>" in q.rest
        if not res:
            if op.get("report") and vs:
                out["notes"].append("BOREP\t%s\t%d\t%s\t%s:%d\t%s" % (rec, off, T0, vs[0], _SRC[vs[0]].line_of(vs[1]),
                                                                       "deref" if deref else "addr"))
            veto()
            continue
        path, fty, exact = res
        xs = node_span(t, lhs.children[0])
        if not vs or not xs or xs[0] != vs[0]:
            veto()
            continue
        f = vs[0]
        if _SRC[f].line_of(vs[1]) in _SRC[f].macro_lines():
            veto()
            continue
        X = _SRC[f].orig[xs[1]:xs[2]]
        if x.kind not in POSTFIX_KINDS and not (X.startswith("(") and X.endswith(")")):
            X = "(" + X + ")"
        acc = ("this->" if x.kind == "CXXThisExpr" and X == "this" else X + "->") + path
        if deref:
            ds = node_span(t, p)
            if not ds or ds[0] != f:
                veto()
                continue
            txt = _SRC[f].orig[ds[1]:ds[2]]
            if not re.match(r"^\*\s*\(*\s*\(", txt):
                veto()
                continue
            ft = ntype(fty)
            asg = q is not None and q.kind == "BinaryOperator" and re.search(r"'='\s*$", q.rest) and \
                len(q.children) == 2 and strip(q.children[0]) is p
            rz = asg and strip(q.children[1]).kind == "IntegerLiteral" and \
                strip(q.children[1]).rest.rstrip().endswith(" 0")
            if exact:
                rep = acc
            elif asg and (rz and (ft in INTLIKE or ft.endswith("*")) or (T0 in INTLIKE and ft in INTLIKE)):
                rep = acc                    # `*(T*)&f = 0` / an int store into an int field
            elif rvalue and T0 in INTLIKE and ft in INTLIKE:
                rep = acc if T0.replace("unsigned int", "unsigned") == ft.replace("unsigned int", "unsigned") \
                    else "((%s)%s)" % (T0, acc)
            elif rvalue and (T0 in INTLIKE or T0.endswith("*")) and (ft in INTLIKE or ft.endswith("*")):
                rep = "((%s)%s)" % (T0 if not T0.endswith("*") else T0, acc)
            else:
                rep = "*(%s*)&%s" % (T0, acc)
            if rep != acc and t.mode != "guest" and native_gptr(t, rec, path):
                veto()                       # natively a GPTR field: no value cast / reinterpretation of it
                continue
            E(out, f, ds[1], ds[2], rep, "bofix:%s:%d" % ("exact" if exact else "cast", vs[1]))
        else:
            # an address: &X->f where the value goes on as void* (an argument / assignment)
            pp = c.parent
            while pp is not None and pp.kind == "ParenExpr":
                pp = pp.parent
            if exact and ntype(fty) == ntype(T0) and not ntype(fty).endswith("*") and \
                    (t.mode == "guest" or not native_gptr(t, rec, path)):
                # `(T*)((char*)X + N)` with X declaring a T at +N: the member's address (same value and type)
                E(out, f, vs[1], vs[2], "(&" + acc + ")", "bofix:addr:%d" % vs[1])
                continue
            if not exact or pp is None or pp.kind != "ImplicitCastExpr" or \
                    ntype(decl_type(pp)[0] or "") not in ("void*", "const void*"):
                veto()
                continue
            E(out, f, vs[1], vs[2], "&" + acc, "bofix:addr:%d" % vs[1])


    scan_bofix_arrays(t, op, out)


def scan_bofix_arrays(t, op, out):
    """`(char*)X + N` used as a pointer (no deref) where X's class has a char array starting at +N -> `X->arr`
    (the array decays to the same address; an outer `(char*)` of it goes too)."""
    lay = None
    for b in t.top.walk():
        if b.kind != "BinaryOperator" or "'+'" not in b.rest or len(b.children) != 2:
            continue
        if ntype(decl_type(b)[0] or "") != "char*":
            continue
        lhs, rhs = strip(b.children[0]), strip(b.children[1])
        if rhs.kind != "IntegerLiteral" or lhs.kind != "CStyleCastExpr" or not lhs.children:
            continue
        if ntype(decl_type(lhs)[0] or "") != "char*":
            continue
        mo = re.search(r"'[^']*' (\d+)\s*$", rhs.rest)
        if not mo:
            continue
        off = int(mo.group(1))
        x = strip(lhs.children[0])
        rec = pointee(ntype(decl_type(x)[0] or ""))
        if not rec or rec not in t.records or not complete_at(t, rec, b):
            continue
        # the expression the edit replaces: the sum, or an outer (char*) cast of it
        node = b
        p = b.parent
        while p is not None and p.kind == "ParenExpr":
            p = p.parent
        if p is not None and p.kind == "CStyleCastExpr" and ntype(decl_type(p)[0] or "") == "char*":
            node = p
            p = p.parent
            while p is not None and p.kind == "ParenExpr":
                p = p.parent
        if p is not None and (p.kind == "UnaryOperator" and "prefix '*'" in p.rest or
                              p.kind == "CStyleCastExpr" or p.kind == "ArraySubscriptExpr"):
            continue                              # a deref / another cast: the main bofix pass decides
        if lay is None:
            lay = tu_layout(t)
        hit = None
        for o, sz, nm, ty in field_slots(lay, rec):
            mm = re.match(r"^char\s*\[(\d+)\]$", ntype(ty))
            if o == off and mm:
                hit = nm
                break
        if not hit:
            continue
        vs, xs = node_span(t, node), node_span(t, lhs.children[0])
        if not vs or not xs or xs[0] != vs[0]:
            continue
        f = vs[0]
        if _SRC[f].line_of(vs[1]) in _SRC[f].macro_lines():
            continue
        X = _SRC[f].orig[xs[1]:xs[2]]
        if x.kind not in POSTFIX_KINDS and not (X.startswith("(") and X.endswith(")")):
            X = "(" + X + ")"
        acc = ("this->" if x.kind == "CXXThisExpr" and X == "this" else X + "->") + hit
        E(out, f, vs[1], vs[2], acc, "bofix:array:%d" % vs[1])


SCAN["bofix"] = scan_bofix


def op_bofix(ws, a):
    tus = ws.tus()
    if a.tus:
        tus = [x for x in tus if any(s in x for s in a.tus.split(","))]
    res = run_scans(ws, tus, {"op": "bofix"})
    edits, fails, notes = merge_edits(res)
    veto = {}
    for nt in notes:
        if nt.startswith("UNCAST-VETO "):
            f, off = nt.split(" ")[1:3]
            veto.setdefault(f, set()).add(int(off))
    bad = set()
    for x in fails:
        m = re.match(r"conflicting edits at (\S+)\+(\d+):", x)
        if m:
            bad.add((m.group(1), int(m.group(2))))
    ex = a.exclude or ""
    if ex.startswith("@"):
        ex = ",".join(open(ex[1:]).read().split())
    skip = [x for x in ex.split(",") if x]
    spans = skip_spans(ws, skip)
    skip = [x for x in skip if not re.match(r"^0x[0-9A-Fa-f]+$", x)]
    keep = {}
    for k, v in sorted(edits.items(), key=lambda kv: kv[0][2] - kv[0][1]):
        f, s, e = k
        if int(v[1].split(":")[2]) in veto.get(f, ()) or (f, s) in bad or any(x in f for x in skip if ":" not in x) \
                or "%s:%d" % (f, ws.src(f).line_of(s)) in skip or any(a0 <= s < b0 for a0, b0 in spans.get(f, ())):
            continue
        if any(kf == f and not (e <= ks or s >= ke) for (kf, ks, ke) in keep):
            continue
        keep[k] = v
    why = {}
    for k, v in keep.items():
        r = v[1].split(":")[1]
        why[r] = why.get(r, 0) + 1
    return apply_to_texts(ws, keep), [], ["bofix: %d byte offsets onto fields %s" % (len(keep), why)]


def scan_slotcalls(t, op, out):
    """split-base --slot-bodies: unqualified member references (calls) bound to CLASS::Name -> placeholder."""
    cls, ren = op["cls"], op["ren"]
    decls = set()
    for r in t.records.get(cls, []):
        for c in r.children:
            if c.kind == "CXXMethodDecl" and name_of(c) in ren:
                decls.add(c.addr)
    if not decls:
        return
    for n in t.top.walk():
        if n.kind != "MemberExpr":
            continue
        m = ADDR_TAIL.search(n.rest)
        if not m or m.group(2) not in decls:
            continue
        nm = m.group(1)
        L = t.loc(n.e or n.b, nm)
        if not L:
            continue
        if L[0] == "?":
            out["fail"].append("%s: call of %s::%s not at its spelling" % (t.tu, cls, nm))
            continue
        f, o = L
        if _SRC[f].orig[max(0, o - 2):o] == "::":
            continue                              # qualified: a direct call of the body
        E(out, f, o, o + len(nm), ren[nm], "slot call")


SCAN["slotcalls"] = scan_slotcalls


def skip_spans(ws, skip):
    """--exclude items `0xADDR` (a function marker): {file: [(start, end)]} of that function's text."""
    out = {}
    for x in skip:
        if not re.match(r"^0x[0-9A-Fa-f]+$", x):
            continue
        hx = x[2:].upper()
        for f in ws.files():
            s = ws.src(f)
            for m in MARKER.finditer(s.orig):
                if m.group(2).upper().lstrip("0") == hx.lstrip("0"):
                    out.setdefault(f, []).append((m.start(), func_end(s.orig, m.start())))
    return out


def op_uncast(ws, a):
    if a.all:
        tus = ws.tus()
        if a.tus:
            tus = [x for x in tus if any(s in x for s in a.tus.split(","))]
        ex = a.exclude or ""
        if ex.startswith("@"):
            ex = ",".join(open(ex[1:]).read().split())
        skip = [x for x in ex.split(",") if x]
        spans = skip_spans(ws, skip)
        skip = [x for x in skip if not re.match(r"^0x[0-9A-Fa-f]+$", x)]
        res = run_scans(ws, tus, {"op": "uncast_all", "remap": a.remap})
        edits, fails, notes = merge_edits(res)
        veto = {}
        for nt in notes:
            if nt.startswith("UNCAST-VETO "):
                f, off = nt.split(" ")[1:3]
                veto.setdefault(f, set()).add(int(off))
        notes = [nt for nt in notes if not nt.startswith("UNCAST-VETO ")]
        # a parse that saw the cast and kept it vetoes it; conflicting texts (the parses disagree) too
        bad = set()
        for x in fails:
            m = re.match(r"conflicting edits at (\S+)\+(\d+):", x)
            if m:
                bad.add((m.group(1), int(m.group(2))))
        keep = {}
        for k, v in sorted(edits.items(), key=lambda kv: kv[0][2] - kv[0][1]):
            f, s, e = k
            if int(v[1].split(":")[2]) in veto.get(f, ()) or (f, s) in bad or \
                    any(x in f for x in skip if ":" not in x) or \
                    "%s:%d" % (f, ws.src(f).line_of(s)) in skip or \
                    any(a0 <= s < b0 for a0, b0 in spans.get(f, ())):
                continue
            if any(kf == f and not (e <= ks or s >= ke) for (kf, ks, ke) in keep):
                continue                          # nested: the inner one this round, the outer next round
            keep[k] = v
        why = {}
        for k, v in keep.items():
            r = v[1].split(":")[1]
            why[r] = why.get(r, 0) + 1
        notes.append("uncast --all: %d casts dropped %s" % (len(keep), why))
        return apply_to_texts(ws, keep), [], notes
    tus = set()
    for c in a.classes:
        tus |= set(ws.mentioning(c)[0])
    res = run_scans(ws, sorted(tus), {"op": "uncast", "classes": a.classes})
    edits, fails, notes = merge_edits(res)
    if fails:
        raise Fail("\n".join(fails))
    veto = {}
    for nt in notes:
        if nt.startswith("UNCAST-VETO "):
            f, off = nt.split(" ")[1:3]
            veto.setdefault(f, []).append(int(off))
    notes = [nt for nt in notes if not nt.startswith("UNCAST-VETO ")]
    edits = {k: v for k, v in edits.items() if not any(k[1] <= o < k[2] for o in veto.get(k[0], []))}
    notes.append("uncast: %d no-op casts to %s dropped" % (len(edits), ", ".join(a.classes[:20])))
    return apply_to_texts(ws, edits), [], notes


# ------------------------------------------------------------------ driver side

def run_scans(ws, tus, op, modes=("guest", "native")):
    jobs = []
    for tu in tus:
        for mode in modes:
            m = "host" if tu.startswith("Source/host/") and mode != "guest" else mode
            if tu.startswith("Source/host/") and mode == "guest":
                continue
            jobs.append((ws.root, tu, m, op))
    res = []
    with ProcessPoolExecutor(max_workers=ws.jobs) as ex:
        for r in ex.map(ast_job, jobs):
            res.append(r)
    return res


def merge_edits(results):
    edits = {}
    fails, notes = [], []
    for r in results:
        fails += r["fail"]
        notes += r["notes"]
        for f, a, b, text, why in r["edits"]:
            k = (f, a, b)
            if k in edits and edits[k][0] != text:
                fails.append("conflicting edits at %s+%d: %r vs %r" % (f, a, edits[k][0], text))
            edits[k] = (text, why)
    return edits, sorted(set(fails)), sorted(set(notes))


def apply_to_texts(ws, edits, texts=None):
    """edits {(f,a,b): (text, why)} -> {file: new text} (on top of texts when given)."""
    by = {}
    for (f, a, b), (text, why) in edits.items():
        by.setdefault(f, []).append((a, b, text))
    texts = dict(texts or {})
    for f, es in by.items():
        orig = texts.get(f)
        if orig is None:
            orig = open(os.path.join(ws.root, f), "rb").read().decode("latin-1")
        es.sort(key=lambda e: (e[0], e[1]))
        out, pos = [], 0
        for a, b, text in es:
            if a < pos:
                raise Fail("overlapping edits in %s at %d" % (f, a))
            out.append(orig[pos:a])
            out.append(text)
            pos = b
        out.append(orig[pos:])
        texts[f] = "".join(out)
    return texts


def diff_texts(ws, texts, moves=()):
    out = []
    for f in sorted(texts):
        p = os.path.join(ws.root, f)
        old = open(p, "rb").read().decode("latin-1") if os.path.exists(p) else ""
        if old == texts[f]:
            continue
        out += difflib.unified_diff(old.splitlines(True), texts[f].splitlines(True), "a/" + f, "b/" + f, n=2)
    for a, b in moves:
        out.append("rename %s -> %s\n" % (a, b))
    return "".join(out)


# ------------------------------------------------------------------ gate

def full_match(root):
    r = subprocess.run([PY, os.path.join(root, "Scripts", "match.py")], cwd=root, capture_output=True, text=True)
    st = {}
    for l in r.stdout.splitlines():
        m = G.FUNC_LINE.match(l)
        if m:
            kind, va = m.group(1), int(m.group(2), 16)
            if m.group(4):
                st[va] = (kind, m.group(4) == "OK", int(m.group(5) or 0), int(m.group(6) or 0))
            else:
                st[va] = (kind, False, 10 ** 6, 10 ** 6)
    tail = [l for l in r.stdout.splitlines() if l.startswith("[")]
    return {"funcs": st, "errors": [], "summary": tail[-1] if tail else r.stdout[-300:]}


def calls_all(root):
    r = subprocess.run([PY, os.path.join(root, "Scripts", "check_calls.py")], cwd=root, capture_output=True, text=True)
    m = re.search(r"(\d+) MATCH mismatches", r.stdout)
    return int(m.group(1)) if m else 10 ** 6


def build_matched(root):
    r = subprocess.run(["sh", os.path.join(root, "Scripts", "build_matched.sh")], cwd=root, capture_output=True,
                       text=True)
    o = r.stdout + r.stderr
    m = re.search(r"matched TUs compiled: (\d+) ok, (\d+) failed", o)
    res = {"ok": int(m.group(1)) if m else 0, "failed": int(m.group(2)) if m else 10 ** 6,
           "alias": "PE alias TU compiled" in o, "link": "probe_all: OK" in o,
           "fails": re.findall(r"^FAIL (\S+)", o, re.M)}
    m = re.search(r"(\d+) function stubs", o)
    res["stubs"] = int(m.group(1)) if m else None
    return res


def tree_stamp(root):
    """Identity of the tree the gate sees: paths + contents of Source/ (not lifted) and function_map (~0.2 s)."""
    import hashlib
    h = hashlib.sha1()
    ps = [p for p in glob.glob(os.path.join(root, "Source", "**", "*"), recursive=True)
          if "/Source/lifted/" not in p and os.path.isfile(p)]
    for p in sorted(ps) + [os.path.join(root, "data", "function_map.json")]:
        h.update(os.path.relpath(p, root).encode() + b"\0")
        h.update(open(p, "rb").read())
    return h.hexdigest()


def base_file(root):
    return os.path.join(root, "build", "types", "rename_baseline.json")


def save_state(root, st):
    os.makedirs(os.path.dirname(base_file(root)), exist_ok=True)
    js = dict(st)
    js["match"] = dict(st["match"], funcs={"%X" % k: v for k, v in st["match"]["funcs"].items()})
    js["stamp"] = tree_stamp(root)
    json.dump(js, open(base_file(root), "w"))


def load_state(root, need_stamp=True):
    try:
        js = json.load(open(base_file(root)))
    except (OSError, ValueError):
        return None
    if need_stamp and js.get("stamp") != tree_stamp(root):
        return None
    js["match"]["funcs"] = {int(k, 16): tuple(v) for k, v in js["match"]["funcs"].items()}
    return js


def baseline(ws, want_bm=True):
    b = load_state(ws.root)
    if b is not None and (not want_bm or "bm" in b):
        print("  (baseline reused: %s)" % base_file(ws.root))
        return b
    b = {"match": full_match(ws.root), "calls": calls_all(ws.root)}
    if want_bm:
        b["bm"] = build_matched(ws.root)
    save_state(ws.root, b)
    return b


def gate(ws, base, changed, quiet=False):
    """Returns (ok, report lines)."""
    rep = []
    after = full_match(ws.root)
    bad = G.compare(base["match"], after)
    rep.append("match.py: %s -> %s" % (base["match"]["summary"], after["summary"]))
    if bad:
        for va, why in sorted(bad.items(), key=lambda x: (x[0] is None, x[0] or 0)):
            rep.append("  %s: %s" % ("compile" if va is None else "0x%X" % va, why))
        return False, rep
    c = calls_all(ws.root)
    rep.append("check_calls: %d MATCH mismatches (baseline %d)" % (c, base["calls"]))
    if c > base["calls"]:
        return False, rep
    ws.reset()
    tus = ws.users(changed)
    nat_bad = []
    for tu in tus:
        ok, errs, _, _ = G.run_native(ws.root, tu)
        if not ok:
            nat_bad.append((tu, errs[:2]))
    rep.append("native compile: %d TUs, %d failed" % (len(tus), len(nat_bad)))
    for tu, e in nat_bad:
        rep.append("  %s: %s" % (tu, " | ".join(e)))
    if nat_bad:
        return False, rep
    st = {"match": after, "calls": c}
    if "bm" in base:
        bm = build_matched(ws.root)
        st["bm"] = bm
        b0 = base["bm"]
        rep.append("build_matched: %d ok / %d failed (baseline %d/%d), alias %s, link %s, stubs %s -> %s" % (
            bm["ok"], bm["failed"], b0["ok"], b0["failed"], bm["alias"], bm["link"], b0["stubs"], bm["stubs"]))
        if bm["failed"] > b0["failed"] or (b0["alias"] and not bm["alias"]) or (b0["link"] and not bm["link"]):
            rep += ["  FAIL " + f for f in bm["fails"]]
            return False, rep
    save_state(ws.root, st)
    return True, rep


# ------------------------------------------------------------------ transactions

class Txn:
    def __init__(self, ws):
        self.ws = ws
        self.saved = {}          # rel -> bytes or None (did not exist)
        self.moves = []          # (src, dst) git mv done

    def write(self, rel, text):
        p = os.path.join(self.ws.root, rel)
        if rel not in self.saved:
            self.saved[rel] = open(p, "rb").read() if os.path.exists(p) else None
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, "wb").write(text.encode("latin-1"))

    def mv(self, a, b):
        for rel in (a, b):
            p = os.path.join(self.ws.root, rel)
            if rel not in self.saved:
                self.saved[rel] = open(p, "rb").read() if os.path.exists(p) else None
        r = subprocess.run(["git", "mv", a, b], cwd=self.ws.root, capture_output=True, text=True)
        if r.returncode:
            os.rename(os.path.join(self.ws.root, a), os.path.join(self.ws.root, b))
        self.moves.append((a, b))

    def rollback(self):
        for a, b in reversed(self.moves):
            subprocess.run(["git", "mv", "-f", b, a], cwd=self.ws.root, capture_output=True)
        for rel, data in self.saved.items():
            p = os.path.join(self.ws.root, rel)
            if data is None:
                if os.path.exists(p):
                    os.remove(p)
            else:
                open(p, "wb").write(data)
        self.ws.reset()

    def paths(self):
        s = set(self.saved)
        for a, b in self.moves:
            s |= {a, b}
        return sorted(s)


# ------------------------------------------------------------------ ops

def op_member(ws, a):
    tus, _ = ws.mentioning(a.old)
    tus = [t for t in tus if t in set(ws.mentioning(a.cls)[0])]
    res = run_scans(ws, tus, {"op": "member", "cls": a.cls, "old": a.old, "new": a.new})
    if not any(r["info"].get("found") for r in res):
        raise Fail("%s::%s not found" % (a.cls, a.old))
    edits, fails, notes = merge_edits(res)
    if fails:
        raise Fail("\n".join(fails))
    _, hit = ws.mentioning(a.new)
    return apply_to_texts(ws, edits), [], notes + (["note: %s already occurs in %s" % (a.new, ", ".join(hit[:5]))]
                                                    if hit else [])


def op_class(ws, a):
    pat_new = re.compile(r"\b%s\b" % re.escape(a.new))
    texts, moves, notes = {}, [], []
    files = ws.files() + [f for f in ws.tus() if f.startswith("Source/host/")]
    files = sorted(set(files))
    for f in files:
        s = ws.src(f)
        if pat_new.search(s.orig) and any(tk == a.new for _, _, tk in s.tokens()):
            raise Fail("%s already names something in %s" % (a.new, f))
    defs = []
    for f in files:
        s = ws.src(f)
        toks = [(x, y) for x, y, tk in s.tokens() if tk == a.old]
        if not toks:
            continue
        if re.search(r"\b(class|struct)\s+%s\b[^;]*\{" % re.escape(a.old), s.orig):
            defs.append(f)
        out, pos = [], 0
        for x, y in toks:
            out += [s.orig[pos:x], a.new]
            pos = y
        out.append(s.orig[pos:])
        texts[f] = "".join(out)
    if not defs:
        raise Fail("no definition of %s found" % a.old)
    if len(defs) > 1:
        notes.append("note: %s is defined in %d files (%s): all renamed" % (a.old, len(defs), ", ".join(defs)))
    if a.files:
        d = os.path.dirname(defs[0])
        for ext in (".hpp", ".cpp", "_views.hpp", ".h"):
            src = os.path.join(d, a.old + ext)
            if os.path.exists(os.path.join(ws.root, src)):
                moves.append((src, os.path.join(d, a.new + ext)))
        mv = {os.path.relpath(x, "Source"): os.path.relpath(y, "Source") for x, y in moves}
        mvb = {os.path.basename(x): os.path.basename(y) for x, y in moves}
        for f in files:
            t = texts.get(f) or ws.src(f).orig

            def sub(m):
                n = m.group(1)
                r = ws.resolve_inc(f, n)
                if r and os.path.relpath(r, "Source") in mv:
                    nn = n[:-len(os.path.basename(n))] + mvb[os.path.basename(n)]
                    return m.group(0).replace('"%s"' % n, '"%s"' % nn)
                return m.group(0)
            t2 = INCLUDE.sub(sub, t)
            if t2 != (ws.src(f).orig if f not in texts else texts[f]):
                texts[f] = t2
    cpp_moves = {x: y for x, y in moves if x.endswith(".cpp")}
    if cpp_moves:
        fm_p = os.path.join(ws.root, "data", "function_map.json")
        raw = open(fm_p).read()
        fm = json.loads(raw)
        n = 0
        for r in fm:
            if r.get("file") in cpp_moves:
                r["file"] = cpp_moves[r["file"]]
                n += 1
        texts["data/function_map.json"] = (json.dumps(fm, indent=1) if raw.startswith("[\n {") else json.dumps(fm)) \
            + ("\n" if raw.endswith("\n") else "")
        notes.append("function_map: %d entries now in %s" % (n, ", ".join(cpp_moves.values())))
    return texts, moves, notes


def marker_lines(ws, hx):
    out = {}
    for f in ws.files():
        s = ws.src(f)
        for m in MARKER.finditer(s.orig):
            if m.group(2).upper().lstrip("0") == hx.lstrip("0"):
                out.setdefault(f, []).append(s.line_of(m.start()))
    return out


def body_block(s, def_line, def_end_off):
    """(start, end) offsets of a definition with its marker and the comment block above it."""
    lines = s.orig.split("\n")
    i = def_line - 1                     # 0-based line of the definition head
    j = i - 1
    while j >= 0 and (MARKER.search(lines[j]) or lines[j].lstrip().startswith("//")):
        j -= 1
    start = s.starts[j + 1]
    end = s.orig.find("\n", def_end_off)
    end = len(s.orig) if end < 0 else end + 1
    if s.orig[end:end + 1] == "\n":
        end += 1
    return start, end


def match_brace(text, i):
    """text[i] == '{': offset of the matching '}' (comments, strings and char literals skipped)."""
    depth, n = 0, len(text)
    while i < n:
        ch = text[i]
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            continue
        if ch in "\"'":
            j = i + 1
            while j < n and text[j] != ch:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return n - 1


def func_end(text, marker_off):
    """Offset after the line (and one blank line) that closes the function below a marker."""
    head_end = text.find("\n", marker_off) + 1
    bo = text.find("{", head_end)
    p = match_brace(text, bo)
    end = text.find("\n", p)
    end = len(text) if end < 0 else end + 1
    if text[end:end + 1] == "\n":
        end += 1
    return end


def insert_point(text, addr):
    """Where a body for addr goes: after the marked function with the highest address below addr,
    else before the comment block of the lowest marked function above it, else at the end."""
    marks = [(int(m.group(2), 16), m.start()) for m in MARKER.finditer(text)]
    below = [x for x in marks if x[0] < addr]
    if below:
        return func_end(text, max(below)[1])
    above = [x for x in marks if x[0] > addr]
    if above:
        off = min(above)[1]
        ls = text.rfind("\n", 0, off) + 1
        while ls > 0:
            pl = text.rfind("\n", 0, ls - 1) + 1
            if text[pl:ls].lstrip().startswith("//"):
                ls = pl
            else:
                break
        return ls
    return len(text)


def add_include(text, inc):
    if re.search(r'#\s*include\s*"%s"' % re.escape(inc), text):
        return text
    ms = list(INCLUDE.finditer(text))
    if ms:
        e = text.find("\n", ms[-1].end())
        e = len(text) if e < 0 else e + 1
        return text[:e] + '#include "%s"\n' % inc + text[e:]
    return '#include "%s"\n' % inc + text


def op_move(ws, a, use_tu=True):
    cls, name = a.what.split("::")
    sm = SUFFIX.search(name)
    if not sm:
        raise Fail("method name must end in _ADDR")
    addr = int(sm.group(1), 16)
    newname = a.name or name
    marks = marker_lines(ws, "%X" % addr)
    if not marks:
        raise Fail("no MATCH_FUNC/WIP_FUNC(0x%X) marker" % addr)
    def_tu = [f for f in marks if f.endswith(".cpp")][0]
    lay = layouts_of(ws.root, def_tu)
    if cls not in lay:
        raise Fail("%s has no layout in %s" % (cls, def_tu))
    newcls_lay = lay
    probe = None
    if a.newcls not in lay:
        # the defining TU does not see NEWCLASS yet: find its header and lay it out with a probe
        hdr = None
        for f in ws.files():
            if f.endswith((".hpp", ".h")) and re.search(r"\b(class|struct)\s+%s\b[^;]*\{" % re.escape(a.newcls),
                                                        ws.src(f).orig):
                hdr = f
                break
        if hdr is None:
            raise Fail("no header defines %s" % a.newcls)
        probe = os.path.join("build", "types", "rename_probe.cpp")
        os.makedirs(os.path.join(ws.root, "build", "types"), exist_ok=True)
        open(os.path.join(ws.root, probe), "w").write('#include "%s"\n#include "%s"\n' % (
            os.path.relpath(hdr, "Source"), os.path.relpath(os.path.join(ws.root, def_tu),
                                                            os.path.join(ws.root, "build", "types"))))
        newcls_lay = layouts_of(ws.root, probe)
        lay = dict(newcls_lay)
    op = {"op": "move_def", "cls": cls, "name": name, "newcls": a.newcls, "newname": newname, "lay": lay,
          "add_fields": a.add_fields, "keep_count": a.keep_count}
    tus_c, _ = ws.mentioning(name)
    scan_tu = probe or def_tu
    defres = run_scans(ws, [scan_tu], op, modes=("guest",))
    defres[0]["tu"] = def_tu
    if not any(r["info"].get("def") for r in defres):
        raise Fail("definition of %s::%s not found in %s" % (cls, name, def_tu))
    info = defres[0]["info"]
    op2 = dict(op, op="move_callers")
    callres = run_scans(ws, [t for t in tus_c], op2)
    # the definition TU's own scan covers its references only through member_decls (calls inside it too)
    edits, fails, notes = merge_edits(defres + callres)
    if fails:
        raise Fail("\n".join(fails))
    texts = apply_to_texts(ws, edits)
    nhdr = info.get("newcls_file")
    if nhdr is None:
        for f in ws.files():
            if f.endswith((".hpp", ".h")) and re.search(r"\b(class|struct)\s+%s\b[^;]*\{" % re.escape(a.newcls),
                                                        ws.src(f).orig):
                nhdr = f
                break
    inc = os.path.relpath(nhdr, "Source") if nhdr else None
    # every TU that now names NEWCLASS must see it
    for r in callres + defres:
        if r["edits"] and not r["info"].get("sees_new") and r["tu"] != def_tu and inc:
            texts[r["tu"]] = add_include(texts.get(r["tu"]) or ws.src(r["tu"]).orig, inc)
    if (probe or info.get("need_include")) and inc and not (use_tu and a.tu):
        texts[def_tu] = add_include(texts.get(def_tu) or ws.src(def_tu).orig, inc)
    moved_to = None
    if use_tu and a.tu and os.path.normpath(a.tu) != def_tu:
        dst = os.path.normpath(a.tu)
        s_txt = texts.get(def_tu) or ws.src(def_tu).orig
        # find the block again on the edited text: the marker line of addr
        lines = s_txt.split("\n")
        mk = [k for k, l in enumerate(lines) if MARKER.search(l) and int(MARKER.search(l).group(2), 16) == addr]
        if not mk:
            raise Fail("marker lost")
        k = mk[0]
        starts = [0]
        for l in lines:
            starts.append(starts[-1] + len(l) + 1)
        j = k - 1
        while j >= 0 and lines[j].lstrip().startswith("//"):
            j -= 1
        start = starts[j + 1]
        end = func_end(s_txt, starts[k])
        block = s_txt[start:end]
        texts[def_tu] = s_txt[:start] + s_txt[end:]
        d_txt = texts.get(dst) or ws.src(dst).orig
        ip = insert_point(d_txt, addr)
        if not block.endswith("\n\n"):
            block += "\n"
        d_txt = d_txt[:ip] + block + d_txt[ip:]
        if inc and dst != nhdr:
            d_txt = add_include(d_txt, inc) if not re.search(r"\b%s\b" % re.escape(a.newcls), ws.src(dst).orig) \
                else d_txt
        texts[dst] = d_txt
        moved_to = dst
    if moved_to:
        fm_p = os.path.join(ws.root, "data", "function_map.json")
        fm = json.load(open(fm_p))
        for r in fm:
            if int(r["address"], 16) == addr:
                r["file"] = moved_to
        raw = open(fm_p).read()
        texts["data/function_map.json"] = (json.dumps(fm, indent=1) if raw.startswith("[\n {") else json.dumps(fm)) \
            + ("\n" if raw.endswith("\n") else "")
        notes.append("body moved to %s" % moved_to)
    if info.get("reused_decl"):
        notes.append("reused %s::%s" % (a.newcls, info["reused_decl"]))
    calls = sum(r["info"].get("calls", 0) for r in callres if r["mode"] == "guest")
    notes.append("%d call sites rewritten" % calls)
    return texts, [], notes


def op_param(ws, a, addr=None, index=None):
    e, n = param_edits(ws, addr or a.addr, a, index or a.index)
    return apply_to_texts(ws, e), [], n


def param_edits(ws, addr, a, index):
    if "::" in addr:
        cls, name = addr.split("::")
        op = {"op": "param", "cls": cls, "name": name, "indices": [int(x) for x in index.split(",")],
              "type": a.type, "force": a.force}
        tus = sorted(set(ws.mentioning(name)[0]) & set(ws.mentioning(cls)[0]))
        res = run_scans(ws, tus, op)
        if not any(r["info"].get("found") for r in res):
            raise Fail("%s::%s not found" % (cls, name))
        edits, fails, notes = merge_edits(res)
        if fails:
            raise Fail("\n".join(fails))
        return edits, notes
    hx = "%06X" % int(addr, 16)
    marks = marker_lines(ws, hx)
    op = {"op": "param", "hex": hx, "indices": [int(x) for x in index.split(",")], "type": a.type,
          "force": a.force, "marks": marks}
    ids = set()
    for f in ws.files():
        for x, y, tk in ws.src(f).tokens():
            m = SUFFIX.search(tk)
            if m and m.group(1).upper() == hx:
                ids.add(tk)
    files = set(marks)
    tus = set()
    for i in ids:
        tt, _ = ws.mentioning(i)
        tus |= set(tt)
    tus |= set(ws.users(files))
    if not tus:
        raise Fail("nothing named *_%s" % hx)
    res = run_scans(ws, sorted(tus), op)
    if not any(r["info"].get("found") for r in res):
        raise Fail("no declaration of 0x%s found" % hx)
    edits, fails, notes = merge_edits(res)
    if fails:
        raise Fail("\n".join(fails))
    return edits, notes


def op_base(ws, a):
    # the class's header and a TU that includes it
    hdr = None
    for f in ws.files():
        if f.endswith((".hpp", ".h")) and re.search(r"\b(class|struct)\s+%s\b\s*:[^;{]*\{" % re.escape(a.cls),
                                                    ws.src(f).orig):
            hdr = f
            break
    if hdr is None:
        raise Fail("no header defines %s with a base" % a.cls)
    nb_hdr = None
    for f in ws.files():
        if f.endswith((".hpp", ".h")) and re.search(r"\b(class|struct)\s+%s\b[^;]*\{" % re.escape(a.newbase),
                                                    ws.src(f).orig):
            nb_hdr = f
            break
    if nb_hdr is None:
        raise Fail("no header defines %s" % a.newbase)
    probe = os.path.join("build", "types", "rename_probe.cpp")
    os.makedirs(os.path.join(ws.root, "build", "types"), exist_ok=True)
    open(os.path.join(ws.root, probe), "w").write('#include "%s"\n#include "%s"\n' % (
        os.path.relpath(nb_hdr, "Source"), os.path.relpath(hdr, "Source")))
    lay = layouts_of(ws.root, probe)
    if a.cls not in lay or a.newbase not in lay:
        raise Fail("layout of %s / %s not found" % (a.cls, a.newbase))
    # subclasses of CLASS (by layout chains in the users' TUs: approximate with every record whose chain has it)
    users = ws.users([hdr])
    subs = {a.cls}
    for tu in users:
        try:
            l2 = layouts_of(ws.root, tu)
        except Exception:
            continue
        for k in l2:
            if a.cls in chain(l2, k):
                subs.add(k)
    op = {"op": "base_uses", "cls": a.cls, "lay": lay, "subclasses": sorted(subs)}
    res = run_scans(ws, users, op)
    used = set()
    for r in res:
        for rec, n, _ in r["info"].get("used", []):
            used.add((rec, n))
    op = {"op": "base", "cls": a.cls, "newbase": a.newbase, "lay": lay, "used": used}
    _SRC.clear()
    out = {"edits": [], "notes": [], "fail": [], "info": {}}
    t = Tree(ws.root, probe, "guest")
    scan_base(t, op, out)
    if out["fail"]:
        raise Fail("\n".join(out["fail"]))
    info = out["info"]
    # rewrite the class definition: base specifier and the field list
    s = ws.src(hdr)
    m = re.search(r"\b(class|struct)\s+%s\b\s*:([^{]*)\{" % re.escape(a.cls), s.orig)
    spec = m.group(2)
    nspec = re.sub(r"\b%s\b" % re.escape(info["oldbase"]), a.newbase, spec)
    body_start = m.end()
    # fields: drop own fields below sizeof(newbase); insert added fields; pads keep offsets
    texts = {}
    txt = s.orig[:m.start(2)] + nspec + s.orig[m.end(2):]
    shift = len(nspec) - len(spec)
    body_start += shift
    drop = set(info["drop_own"])
    own = info["own"]
    nb = info["nb_size"]
    lines = txt[body_start:].split("\n")
    out_lines = []
    for l in lines:
        mm = re.match(r"^\s*[\w\s\*:<>]+?\b(\w+)\s*(\[[^\]]*\])?\s*;", l)
        if mm and mm.group(1) in drop and "(" not in l:
            continue
        out_lines.append(l)
    txt = txt[:body_start] + "\n".join(out_lines)
    # pad from sizeof(newbase) to the first kept own field / added field
    kept = sorted([(o, n, ty) for o, n, ty in own if n not in drop] + list(info["add_fields"]))
    if info["add_fields"] or (kept and kept[0][0] > nb):
        decl = []
        pos = nb
        for o, n, ty in kept:
            if (o, n, ty) in [(x[0], x[1], x[2]) for x in info["add_fields"]]:
                if o > pos:
                    decl.append("    char pad_%x[0x%x - 0x%x];" % (pos, o, pos))
                decl.append("    %s;   // +0x%X (was %s's; rename.py base)" % (
                    re.sub(r"^(.*?)(\[\d+\])?$", lambda q: "%s %s%s" % (q.group(1), n, q.group(2) or ""), ty), o,
                    info["oldbase"]))
                pos = o + (C.type_size(ty, {k: v["size"] for k, v in lay.items()}) or 4)
            else:
                break
        if kept and pos < kept[0][0] and not decl:
            decl.append("    char pad_%x[0x%x - 0x%x];   // rename.py base: %s ends at 0x%X" % (
                pos, kept[0][0], pos, a.newbase, nb))
        elif decl:
            nxt = [o for o, n, ty in kept if (o, n, ty) not in info["add_fields"]]
            if nxt and pos < nxt[0]:
                decl.append("    char pad_%x[0x%x - 0x%x];" % (pos, nxt[0], pos))
        # insert after `public:` following the brace, else right after the brace
        pm = re.compile(r"\bpublic\s*:\s*\n").search(txt, body_start)
        ins = pm.end() if pm and pm.start() - body_start < 200 else body_start + 1
        txt = txt[:ins] + "\n".join(decl) + "\n" + txt[ins:]
    if not re.search(r'#\s*include\s*"%s"' % re.escape(os.path.relpath(nb_hdr, "Source")), txt):
        txt = add_include(txt, os.path.relpath(nb_hdr, "Source"))
    texts[hdr] = txt
    # rename uses of members that now come from the new base
    if info["mapping"]:
        op = {"op": "base_rename", "cls": a.cls, "mapping": info["mapping"], "subclasses": sorted(subs)}
        res = run_scans(ws, users, op)
        edits, fails, notes = merge_edits(res)
        if fails:
            raise Fail("\n".join(fails))
        texts = apply_to_texts(ws, {k: v for k, v in edits.items() if k[0] != hdr}, texts)
        hd = {k: v for k, v in edits.items() if k[0] == hdr}
        if hd:
            raise Fail("member uses inside %s itself need renaming: do them first with `member`" % hdr)
    notes = ["base %s -> %s; mapped %s; added %s; dropped %s" % (
        info["oldbase"], a.newbase, info["mapping"], [x[1] for x in info["add_fields"]], info["drop_own"])]
    return texts, [], notes


# ---- split-base: give a standalone class a base made of its own leading fields and slots

def op_split_base(ws, a):
    """CLASS (no base) -> `class CLASS_NAME {<CLASS's virtual slots < SLOTS, fields < BYTES>};` and
    `class CLASS : public CLASS_NAME`. Moves whole lines of the definition (a line mixing both parts
    fails); the layout of CLASS is verified unchanged (every field offset, sizeof, the vftable).
    Meant for `fold NEWBASE NAME` right after (e.g. the action base C_vt61D2C0, 0x40 bytes, 24 slots)."""
    cls, nbytes, nslots = a.cls, int(a.bytes, 0), int(a.slots)
    name = a.name or cls + "_Base"
    hdr = None
    for f in ws.files():
        if f.endswith((".hpp", ".h")) and re.search(r"^[ \t]*class\s+%s\s*\{" % re.escape(cls), ws.src(f).orig, re.M):
            hdr = f
            break
    if hdr is None:
        raise Fail("no header defines `class %s {` without a base" % cls)
    probe = os.path.join("build", "types", "split_probe_%d.cpp" % os.getpid())
    os.makedirs(os.path.join(ws.root, "build", "types"), exist_ok=True)
    open(os.path.join(ws.root, probe), "w").write(
        '#include "%s"\nstruct SplitProbe_ : %s { virtual void split_probe_(); };\n'
        'void split_probe_(SplitProbe_* p) { p->split_probe_(); }\n' % (os.path.relpath(hdr, "Source"), cls))
    lay0 = layouts_of(ws.root, probe)
    vt0 = C.vtables(ws.root, os.path.join(ws.root, probe)).get("SplitProbe_")
    if cls not in lay0:
        raise Fail("no layout of %s" % cls)
    _SRC.clear()
    t = Tree(ws.root, probe, "guest")
    recs = [r for r in t.records.get(cls, []) if C.src_file(r.b, t.root) == hdr]
    if not recs:
        raise Fail("no definition of %s in %s" % (cls, hdr))
    rec = recs[0]
    offs = {m["name"]: m["off"] for m in lay0[cls]["members"] if m["kind"] == "field" and not m.get("anon")}
    sizes = {k: v["size"] for k, v in lay0.items()}
    s = ws.src(hdr)
    lines = s.orig.split("\n")
    part = {}                 # line index -> "base" / "derived"
    nvirt = 0
    body0 = rec.b[1] - 1
    body1 = (rec.e[1] - 1) if rec.e else len(lines) - 1
    pending, groups, prev_line = [], [], body0
    special = {}
    cpp = [ws.src(f).orig for f in ws.tus() if f.endswith(".cpp")]

    def has_body(nm):
        rx = re.compile(r"\b%s\s*::\s*%s\s*\(" % (re.escape(cls), re.escape(nm)))
        return any(rx.search(x) for x in cpp)
    for c in rec.children:
        if c.kind not in ("FieldDecl", "CXXMethodDecl", "IndirectFieldDecl", "CXXRecordDecl", "VarDecl",
                          "CXXConstructorDecl", "CXXDestructorDecl"):
            continue
        if c.kind == "CXXRecordDecl" and not (C.rec_info(c) or {}).get("definition"):
            continue
        if not c.b or C.src_file(c.b, t.root) != hdr:
            raise Fail("%s: a member of %s is not spelled in %s (macro from another file?)" % (cls, cls, hdr))
        ln = c.b[1] - 1
        macro = not (body0 <= ln <= body1)       # declared through a macro defined elsewhere in the file
        if not macro and pending:
            groups.append((prev_line, ln, pending))
            pending = []
        if c.kind == "FieldDecl":
            fi = C.field_info(c) or {}
            nm = fi.get("name")
            if not nm:
                # an anonymous union/struct member: the offsets of its own fields decide
                sib = rec.children[:rec.children.index(c)]
                ar = [x for x in sib if x.kind == "CXXRecordDecl"]
                names = []
                def walkf(r):
                    for x in r.children:
                        if x.kind == "FieldDecl":
                            n2 = (C.field_info(x) or {}).get("name")
                            if n2:
                                names.append(n2)
                        elif x.kind == "CXXRecordDecl":
                            walkf(x)
                if ar:
                    walkf(ar[-1])
                aoff = {m["name"]: m["off"] for m in lay0[cls]["members"] if m["kind"] == "field" and m.get("name")}
                os_ = [aoff[n2] for n2 in names if n2 in aoff]
                if not os_:
                    raise Fail("%s: anonymous member without layout offsets" % cls)
                if min(os_) < nbytes <= max(os_):
                    raise Fail("%s: an anonymous member straddles 0x%X" % (cls, nbytes))
                k = "base" if max(os_) < nbytes else "derived"
                e = (c.e[1] - 1) if c.e and C.src_file(c.e, t.root) == hdr else ln
                for i in range(ln, e + 1):
                    part[i] = k
                if ar and ar[-1].b:
                    for i in range(ar[-1].b[1] - 1, e + 1):
                        part[i] = k
                prev_line = e
                continue
            if nm not in offs:
                raise Fail("%s::%s has no layout offset" % (cls, nm))
            o = offs[nm]
            end = o + (C.type_size(fi.get("ctype") or "", sizes) or 1)
            if o < nbytes < end:
                raise Fail("%s::%s (+0x%X..+0x%X) straddles 0x%X" % (cls, nm, o, end, nbytes))
            k = "base" if o < nbytes else "derived"
        elif c.kind == "CXXMethodDecl" and "virtual" in c.rest:
            k = "base" if nvirt < nslots else "derived"
            nm = name_of(c)
            if k == "base" and nm and has_body(nm):
                # the class's own body for the slot (CLASS::Name defined in a .cpp). --slot-bodies: the
                # base gets a placeholder slot and CLASS keeps Name as a plain method; that turns the
                # class's virtual calls of Name into direct calls (measured: 0x402F50, 0x408F90, 0x53CD90
                # ... break), so it needs the calls renamed to the base slot first; refused by default.
                if not getattr(a, "slot_bodies", False):
                    raise Fail("%s::%s is defined (slot +0x%X): rebasing needs the override split" % (
                        cls, nm, 4 * nvirt))
                if c.b[1] != (c.e[1] if c.e else c.b[1]):
                    raise Fail("%s::%s spans lines" % (cls, nm))
                special[c.b[1] - 1] = (nm, "Slot_%03X" % (4 * nvirt))
            nvirt += 1
        elif c.kind == "IndirectFieldDecl":
            continue
        else:
            k = "derived"
        if macro:
            pending.append(k)
            continue
        e = (c.e[1] - 1) if c.e and C.src_file(c.e, t.root) == hdr else ln
        for i in range(ln, e + 1):
            if part.get(i, k) != k:
                raise Fail("%s line %d mixes the base part and the rest" % (hdr, i + 1))
            part[i] = k
        prev_line = e
    if pending:
        groups.append((prev_line, body1, pending))
    # macro-declared members: the expansion lines between the neighbouring spelled members
    for lo, hi, ks in groups:
        cand = [i for i in range(lo, hi + 1) if re.search(r"\b[A-Z][A-Z0-9_]*\s*\(", lines[i])
                and not lines[i].lstrip().startswith("#")]
        if not cand or len(set(ks)) != 1:
            raise Fail("%s: cannot place the macro-declared members between lines %d and %d" % (hdr, lo + 1, hi + 1))
        for i in cand:
            if part.get(i, ks[0]) != ks[0]:
                raise Fail("%s line %d mixes the base part and the rest" % (hdr, i + 1))
            part[i] = ks[0]
    if nvirt < nslots:
        raise Fail("%s declares %d virtual slots, fewer than %d" % (cls, nvirt, nslots))
    m = re.search(r"^[ \t]*class\s+%s\s*\{" % re.escape(cls), s.orig, re.M)
    head_line = s.orig[:m.start()].count("\n")
    for i, (nm, ph) in special.items():
        if len(re.findall(r"\bvirtual\b", lines[i])) != 1:
            raise Fail("%s line %d: %s shares its line with other slots" % (hdr, i + 1, nm))
    base_lines = [re.sub(r"\b%s\s*\(" % re.escape(special[i][0]), special[i][1] + "(", lines[i], count=1)
                  if i in special else lines[i] for i in sorted(part) if part[i] == "base"]
    pad = ""
    last = max([offs[n] + (C.type_size(ty, sizes) or 1) for n, ty in
                [((C.field_info(c) or {}).get("name"), (C.field_info(c) or {}).get("ctype") or "")
                 for c in rec.children if c.kind == "FieldDecl"] if n in offs and offs[n] < nbytes] or [4])
    if last < nbytes:
        pad = "    char pad_split_%x[0x%x - 0x%x];   // up to the base's sizeof\n" % (last, nbytes, last)
    new_lines = []
    for i, l in enumerate(lines):
        if i == head_line:
            new_lines.append("// %s: %s's base part (vftable slots 0..%d, fields below +0x%X), rename.py split-base"
                             % (name, cls, nslots - 1, nbytes))
            new_lines.append("class %s {" % name)
            new_lines.append("public:")
            new_lines += base_lines
            if pad:
                new_lines.append(pad.rstrip("\n"))
            new_lines.append("};")
            new_lines.append(re.sub(r"class\s+%s\s*\{" % re.escape(cls), "class %s : public %s {" % (cls, name), l, count=1))
            continue
        if part.get(i) == "base":
            if i in special:
                new_lines.append(re.sub(r"\bvirtual\s+", "", l, count=1).rstrip() +
                                 "   // slot body (the slot is the base's)")
            continue
        new_lines.append(l)
    texts = {hdr: "\n".join(new_lines)}
    # --slot-bodies: the class's unqualified calls of a moved slot body stay virtual calls: they name the
    # placeholder slot (fold renames it to the canonical slot); `CLASS::Name(` (the definition, direct calls)
    # keeps the body's name
    if special:
        ren = {nm: ph for nm, ph in special.values()}
        res = run_scans(ws, ws.users([hdr]), {"op": "slotcalls", "cls": cls, "ren": ren})
        edits, fails, notes2 = merge_edits(res)
        if fails:
            raise Fail("\n".join(fails))
        texts = apply_to_texts(ws, {k: v for k, v in edits.items() if k[0] != hdr}, texts)
    # verify the layout
    old = s.orig
    open(os.path.join(ws.root, hdr), "w", encoding="latin-1").write(texts[hdr])
    try:
        lay1 = layouts_of(ws.root, probe)
        vt1 = C.vtables(ws.root, os.path.join(ws.root, probe)).get("SplitProbe_")
    finally:
        open(os.path.join(ws.root, hdr), "w", encoding="latin-1").write(old)
    fo = {n: o for o, n, ty, r in flat_layout(lay0, cls)}
    f1 = {n: o for o, n, ty, r in flat_layout(lay1, cls)}
    if fo != f1 or lay0[cls]["size"] != lay1.get(cls, {}).get("size"):
        raise Fail("layout of %s changed: %s" % (cls, sorted(set(fo.items()) ^ set(f1.items()))[:6]))
    ren = {nm: ph for nm, ph in special.values()}
    if not vt0 or [(ren.get(x["name"], x["name"]), x["sig"]) for x in vt0] != \
            [(x["name"], x["sig"]) for x in (vt1 or [])]:
        raise Fail("vftable of %s changed (or not dumped)" % cls)
    return texts, [], ["split %s: base %s with %d lines (fields < 0x%X, slots < %d)" % (
        cls, name, len(base_lines), nbytes, nslots)]


# ------------------------------------------------------------------ main

def is_main_checkout(root):
    r = subprocess.run(["git", "rev-parse", "--git-dir", "--git-common-dir"], cwd=root, capture_output=True,
                       text=True)
    if r.returncode:
        return False
    gd, cd = [os.path.realpath(os.path.join(root, x)) for x in r.stdout.split()]
    return gd == cd


def main():
    try:
        sys.stdout.reconfigure(line_buffering=True)
    except AttributeError:
        pass
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", default=HERE_ROOT)
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--no-gate", action="store_true")
    ap.add_argument("--no-build-matched", action="store_true", help="gate without build_matched.sh")
    ap.add_argument("--commit", metavar="MSG")
    ap.add_argument("-j", type=int, default=max(2, (os.cpu_count() or 4) - 2))
    sp = ap.add_subparsers(dest="op", required=True)
    p = sp.add_parser("class")
    p.add_argument("old")
    p.add_argument("new")
    p.add_argument("--files", action="store_true")
    p = sp.add_parser("member")
    p.add_argument("cls")
    p.add_argument("old")
    p.add_argument("new")
    p = sp.add_parser("move-method")
    p.add_argument("what", help="CLASS::Name_ADDR")
    p.add_argument("newcls")
    p.add_argument("--name")
    p.add_argument("--tu")
    p.add_argument("--keep-count", metavar="auto|N|+N|-N",
                   help="replace the dropped declaration with an anonymous enum of N enumerators (auto = the declaration's "
                        "names - 1: method + named params, the enum costs one; +N/-N adjust auto), for TUs tuned to the C1 "
                        "symbol counter")
    p.add_argument("--add-fields", action="store_true",
                   help="carve fields the body needs out of unused pads of NEWCLASS")
    p = sp.add_parser("param")
    p.add_argument("addr", help="0xADDR, or CLASS::Method (a virtual slot: overrides follow)")
    p.add_argument("index", help="1-based parameter index, or a comma list")
    p.add_argument("type")
    p.add_argument("--force", action="store_true")
    p.add_argument("--then", action="append", default=[], metavar="TARGET:IDX[,IDX]",
                   help="further targets (same TYPE), applied in order on top of the previous step "
                        "(a caller that forwards the param: its `*(TYPE*)&p` becomes p); one gate at the end")
    p = sp.add_parser("check", help="gate the working tree's uncommitted Source/ edits (a hand edit) against "
                                     "the last saved baseline (build/types/rename_baseline.json)")
    p.add_argument("--save", action="store_true", help="just compute and save the baseline of the current tree")
    p = sp.add_parser("base")
    p.add_argument("cls")
    p.add_argument("newbase")
    p = sp.add_parser("fold", help="replace polymorphic views by their canonical class (slots by vftable index)")
    p.add_argument("cls")
    p.add_argument("views", nargs="+")
    p.add_argument("--down", default=None, help="derived classes for downcasts (default: the unit chain below CLASS)")
    p.add_argument("--header", default=None,
                   help="CLASS's definition file when layouts.json names the class differently (a cluster label)")
    p = sp.add_parser("split-base", help="move a standalone class's leading slots/fields into a new base class "
                                         "(then `fold` that base onto the canonical one)")
    p.add_argument("cls")
    p.add_argument("--bytes", default="0x40")
    p.add_argument("--slots", default="24")
    p.add_argument("--name")
    p.add_argument("--slot-bodies", action="store_true",
                   help="also move slots CLASS defines (placeholder in the base, plain method in CLASS)")
    p = sp.add_parser("bofix", help="*(T*)((char*)X + N) -> X->f where X's class declares f at +N (exact type: no "
                                    "cast; same size: one reinterpreting cast; an address passed as void*: &X->f)")
    p.add_argument("--tus")
    p.add_argument("--exclude")
    p = sp.add_parser("uncast", help="drop no-op casts ((C*)p where p already is a C*), e.g. left by fold")
    p.add_argument("classes", nargs="*")
    p.add_argument("--all", action="store_true",
                   help="any pointer type: same-type casts, upcasts into an implicit conversion (argument, "
                        "initializer, assignment, ==/!=), casts in front of `->m` where m is reachable from the "
                        "operand's own type, object pointers passed or assigned to void*")
    p.add_argument("--tus", help="--all: only TUs whose path contains one of these (comma list)")
    p.add_argument("--exclude", help="--all: leave files whose path contains one of these, or FILE:LINE (comma "
                                     "list; @FILE reads the list from a file)")
    p.add_argument("--remap", action="store_true",
                   help="--all: `((V*)x)->m` -> `x->n` where x's own class has n at m's offset with m's type (a "
                        "field), or a non-virtual method with m's _ADDR suffix and type")
    a = ap.parse_args()
    root = os.path.abspath(a.root)
    if not a.dry and is_main_checkout(root) and os.environ.get("TYPES_ALLOW_REPO") != "1":
        print("refusing to rewrite the main checkout (use a worktree, or TYPES_ALLOW_REPO=1)", file=sys.stderr)
        return 2
    ws = Ws(root, a.j)
    if a.op == "check":
        if a.save:
            b = {"match": full_match(root), "calls": calls_all(root)}
            if not a.no_build_matched:
                b["bm"] = build_matched(root)
            save_state(root, b)
            print("saved: %s, check_calls %d" % (b["match"]["summary"], b["calls"]))
            return 0
        base = load_state(root, need_stamp=False)
        if base is None:
            print("no saved baseline: run `check --save` on the clean tree first", file=sys.stderr)
            return 2
        if a.no_build_matched:
            base.pop("bm", None)
        r = subprocess.run(["git", "status", "--porcelain", "--", "Source", "data"], cwd=root, capture_output=True,
                           text=True)
        changed = [x.strip() for l in r.stdout.splitlines() for x in l[3:].split(" -> ")[-1:]
                   if x.strip().startswith("Source/")]
        print("changed: %s" % ", ".join(changed))
        ok, rep = gate(ws, base, changed)
        for l in rep:
            print(l)
        if ok and a.commit:
            paths = [x.strip() for l in r.stdout.splitlines() for x in l[3:].split(" -> ")]   # renames: both
            subprocess.run(["git", "add", "--"] + [p for p in paths if os.path.exists(os.path.join(root, p))],
                           cwd=root)
            rr = subprocess.run(["git", "commit", "-q", "-m", a.commit, "--"] + paths, cwd=root, capture_output=True,
                                text=True)
            print(rr.stdout + rr.stderr if rr.returncode else "committed")
        print("OK" if ok else "gate FAILED (tree left as is)")
        return 0 if ok else 1
    fn = {"class": op_class, "member": op_member, "move-method": op_move, "param": op_param, "base": op_base,
          "fold": op_fold, "uncast": op_uncast, "bofix": op_bofix, "split-base": op_split_base}[a.op]
    attempts = [True] if a.op != "move-method" or not a.tu else [True, False]
    base = None
    for use_tu in attempts:
        ws.reset()
        try:
            if a.op == "move-method":
                texts, moves, notes = op_move(ws, a, use_tu)
            else:
                texts, moves, notes = fn(ws, a)
        except Fail as e:
            print("FAILED: %s" % e, file=sys.stderr)
            return 1
        texts = {f: t for f, t in texts.items()
                 if not os.path.exists(os.path.join(root, f)) or open(os.path.join(root, f), "rb").read().decode(
                     "latin-1") != t}
        for n in notes:
            print(n)
        then = getattr(a, "then", [])
        if then:
            # sequential steps: write each step, rescan on top of it (rolled back on --dry or failure)
            pre = Txn(ws)
            for f, t in texts.items():
                pre.write(f, t)
            try:
                for st in then:
                    tg, ix = st.rsplit(":", 1)
                    ws.reset()
                    t2, _, n2 = op_param(ws, a, tg, ix)
                    for n in n2:
                        print(n)
                    for f, t in t2.items():
                        pre.write(f, t)
            except Fail as e:
                pre.rollback()
                print("FAILED (%s): %s" % (st, e), file=sys.stderr)
                return 1
            texts = {f: open(os.path.join(root, f), "rb").read().decode("latin-1") for f in pre.saved}
            pre.rollback()
            texts = {f: t for f, t in texts.items()
                     if open(os.path.join(root, f), "rb").read().decode("latin-1") != t}
        if a.dry:
            sys.stdout.flush()
            sys.stdout.buffer.write(diff_texts(ws, texts, moves).encode("latin-1"))
            return 0
        if not texts and not moves:
            print("nothing to change")
            return 0
        if base is None and not a.no_gate:
            print("baseline ...", flush=True)
            base = baseline(ws, not a.no_build_matched)
            print("  %s, check_calls %d%s" % (base["match"]["summary"], base["calls"],
                                              ", build_matched %d/%d" % (base["bm"]["ok"], base["bm"]["failed"])
                                              if "bm" in base else ""))
        tx = Txn(ws)
        for x, y in moves:
            tx.mv(x, y)
        for f, t in texts.items():
            f2 = f
            for x, y in moves:
                if f == x:
                    f2 = y
            tx.write(f2, t)
        changed = [f for f in tx.paths() if f.startswith("Source/")]
        print("changed: %s" % ", ".join(tx.paths()))
        if a.no_gate:
            ok, rep = True, ["gate skipped"]
        else:
            ok, rep = gate(ws, base, changed)
        for l in rep:
            print(l)
        if ok:
            if a.commit:
                r = subprocess.run(["git", "rev-parse", "--git-dir", "--git-common-dir"], cwd=root,
                                   capture_output=True, text=True)
                if is_main_checkout(root) and os.environ.get("TYPES_ALLOW_REPO") != "1":
                    print("not committing in the main checkout", file=sys.stderr)
                    return 0
                paths = [p for p in tx.paths() if os.path.exists(os.path.join(root, p))
                         or subprocess.run(["git", "ls-files", "--error-unmatch", p], cwd=root,
                                           capture_output=True).returncode == 0]
                subprocess.run(["git", "add", "--"] + [p for p in paths if os.path.exists(os.path.join(root, p))],
                               cwd=root)
                r = subprocess.run(["git", "commit", "-q", "-m", a.commit, "--"] + paths, cwd=root,
                                   capture_output=True, text=True)
                print(r.stdout + r.stderr if r.returncode else "committed")
            print("OK")
            return 0
        tx.rollback()
        print("gate FAILED: restored" + (" (retrying with the body left in place)" if use_tu and len(attempts) > 1
                                          else ""))
    return 1


if __name__ == "__main__":
    sys.exit(main())

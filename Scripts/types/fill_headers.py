#!/usr/bin/env python3
"""Fill the authoritative class headers with the merged fields of data/types/layouts.json
(type consolidation pass 2, docs/type_consolidation.md).

A class with a hand-written definition in a shared header (`Source/<module>/<Class>.hpp`,
"authoritative") only gets a proposal from collect.py; migrate.py rejects views and casts
onto it when the header lacks a field. This script adds those fields where the header has
room for them, so that the layout (every existing offset, sizeof) stays identical:

  room     unnamed padding between members (alignment gaps, tail padding) and explicit pad
           arrays / `char f_xxx[N]` placeholders whose name nothing references (they are
           split around the new fields). Existing named fields are never renamed, resized,
           retyped or moved; no virtuals, bases or method declarations change.
  fields   the proposal's canonical fields of the class's own region, plus fields that the
           views of derived classes put into the base region (pushed down to the base class
           when its header is authoritative too). Skipped and listed: offsets with a
           conflict in layouts.json (size, float/int, ptr/int, pointee, high overlap) whose
           views are mapped with min_conf >= 0.6; types that are not visible in the header
           (a canonical class pointer gets a forward declaration when every TU that includes
           the header agrees on the tag and has no typedef of that name; other record types
           must already be declared in the header or its includes); names that clash with a
           member of the class chain or with a global / macro / function name (the canonical
           name then falls back to f_<off>).
  verify   per header: the guest-ABI clang record layout of every class defined in it, from
           a TU that includes it, before vs after: old members at the same offsets, same
           sizeof, new fields at their offsets. A field that lands elsewhere is dropped and
           the header re-tried.
  gate     (--gate) native clang compile of every TU that includes an edited header (the
           set of defined symbols unchanged), full match.py (every MATCH still OK, no WIP
           worse, no new compile error), check_calls.py (no MATCH mismatches). A failing TU
           backs off every edited header it includes; the gate re-runs (--rounds).

  fill_headers.py --root . --plan                 # what would be added / skipped (no edits)
  fill_headers.py --root . --gate --commit --json build/types/fill.json
           # edit, verify, gate, one commit per header (--root must be a git worktree root)
"""
import argparse
import collections
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangast as C
import collect as K
import migrate as M

CONFLICT_KINDS = {"size", "float/int", "ptr/int", "pointee"}
DECL_PAD = re.compile(r"^(\s*)(?:unsigned\s+|signed\s+)?char\s+(\w+)\s*(?:\[([^\]\[]+)\])?\s*;\s*(//.*)?$")
BUILTIN = K.BUILTIN_WORDS | {"__stdcall", "__cdecl", "__fastcall", "__thiscall"}


def git(root, *a):
    return subprocess.run(["git", *a], cwd=root, capture_output=True, text=True)


# ------------------------------------------------------------------ source index

class Index:
    """Identifier facts over Source/ (lifted .c bodies excluded): references of names
    outside declarations, global-ish names, file texts and include closures."""

    def __init__(self, root):
        self.root = root
        self.texts = {}
        files = []
        for dp, dn, fn in os.walk(os.path.join(root, "Source")):
            rel = os.path.relpath(dp, root)
            for f in fn:
                if f.endswith((".h", ".hpp", ".cpp", ".inc")) or (f.endswith(".c") and "lifted" not in rel):
                    files.append(os.path.join(rel, f))
        self.files = sorted(files)
        self.word_uses = collections.Counter()      # occurrences of a word
        self.pad_decls = collections.Counter()      # occurrences as `char NAME[...]` / `char NAME;`
        self.globalish = set()
        decl_re = re.compile(r"\b(?:unsigned\s+|signed\s+)?char\s+([A-Za-z_]\w*)\s*[\[;]")
        call_re = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
        define_re = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)", re.M)
        top_re = re.compile(r"^(?:static\s+|extern\s+|const\s+|volatile\s+)*(?:\"C\"\s+)?[A-Za-z_][\w \t\*&:<>,]*?"
                            r"\b([A-Za-z_]\w*)[ \t]*(?:\[[^\]\n]*\][ \t]*)*(?:=|;)", re.M)
        enum_re = re.compile(r"\benum\b[^{;]*\{([^}]*)\}", re.S)
        for f in self.files:
            try:
                t = open(os.path.join(root, f), encoding="latin-1").read()
            except OSError:
                continue
            self.texts[f] = t
            t2 = re.sub(r"//[^\n]*|/\*.*?\*/", " ", t, flags=re.S)
            self.word_uses.update(re.findall(r"\b[A-Za-z_]\w*\b", t2))
            self.pad_decls.update(decl_re.findall(t2))
            self.globalish.update(call_re.findall(t2))
            self.globalish.update(define_re.findall(t2))
            self.globalish.update(top_re.findall(t2))
            for body in enum_re.findall(t2):
                self.globalish.update(re.findall(r"^\s*([A-Za-z_]\w*)", body, re.M))
                self.globalish.update(re.findall(r",\s*([A-Za-z_]\w*)", body))
        self._closure = {}

    def text(self, f):
        if f not in self.texts:
            try:
                self.texts[f] = open(os.path.join(self.root, f), encoding="latin-1").read()
            except OSError:
                self.texts[f] = ""
        return self.texts[f]

    def pad_referenced(self, name):
        """Is a pad/placeholder name used anywhere except as a char declaration?"""
        return self.word_uses[name] > self.pad_decls[name]

    def includes(self, f):
        """Direct quoted includes of f, resolved like the compilers do."""
        out = []
        for m in re.finditer(r'^\s*#\s*include\s*"([^"]+)"', self.text(f), re.M):
            inc = m.group(1)
            for d in [os.path.dirname(f)] + C.INC_DIRS:
                p = os.path.normpath(os.path.join(d, inc))
                if os.path.exists(os.path.join(self.root, p)):
                    out.append(p)
                    break
        return out

    def closure(self, f):
        if f in self._closure:
            return self._closure[f]
        seen, st = [], [f]
        while st:
            x = st.pop()
            if x in seen:
                continue
            seen.append(x)
            st.extend(self.includes(x))
        self._closure[f] = seen
        return seen


def deps_of(root, tu):
    d = os.path.join(root, "build", "types", "deps", tu.replace("/", "_") + ".d")
    try:
        txt = open(d).read().replace("\\\n", " ")
        return [os.path.relpath(p, root) if os.path.isabs(p) else os.path.normpath(p)
                for p in txt.split(":", 1)[1].split()]
    except (OSError, IndexError):
        return [tu]


# ------------------------------------------------------------------ layouts

def class_layouts(root, tu):
    out, err, _ = C.run(root, os.path.join(root, tu), "layout")
    lays = C.parse_layouts(out)
    rec_sizes, by = {}, collections.defaultdict(list)
    for L in lays:
        rec_sizes.setdefault(L["name"], L["size"])
        rec_sizes.setdefault(L["name"].split("::")[-1], L["size"])
        by[L["name"]].append(L)
    return by, rec_sizes, C.errors(err)


def layout_sig(L):
    return {"size": L["size"], "members": [(m["kind"], m["off"], m.get("name"), m.get("type")) for m in L["members"]]}


def member_size(m, rec_sizes):
    if m["kind"] in ("vfptr", "vbptr"):
        return 4
    if m["kind"] == "base":
        return rec_sizes.get(C.strip_tag(m["type"]))
    return C.type_size(m["type"], rec_sizes)


# ------------------------------------------------------------------ planning

class Planner:
    def __init__(self, root, db, idx, min_conf=0.6):
        self.root, self.db, self.idx, self.min_conf = root, db, idx, min_conf
        self.classes, self.views = db["classes"], db["views"]
        self.users = db["header_users"]
        self.lay_cache = {}
        self.tag_cache = {}

    def verify_tu(self, header):
        us = [u for u in self.users.get(header, []) if not u.startswith("Source/host/")]
        us = us or self.users.get(header, [])
        # the smallest including TU parses fastest
        return min(us, key=lambda u: (len(deps_of(self.root, u)), u)) if us else None

    def layouts(self, tu):
        if tu not in self.lay_cache:
            self.lay_cache[tu] = class_layouts(self.root, tu)
        return self.lay_cache[tu]

    def find_layout(self, tu, cls, size):
        by, rec_sizes, _ = self.layouts(tu)
        ls = [L for L in by.get(cls, []) if L["size"] == size] or by.get(cls, [])
        return (ls[0] if ls else None), rec_sizes

    def chain_names(self, cls, depth=0):
        """Member names (fields, methods) of a class and its bases, from layouts.json views."""
        c = self.classes.get(cls)
        names = set()
        if not c or depth > 8:
            return names
        ks = [c["authoritative"]["key"]] if c["authoritative"] else []
        for k in ks:
            v = self.views[k]
            names |= {f["name"] for f in v["fields"]}
            names |= {m["name"] for m in v["methods"]}
            for b in v["bases"]:
                bv = self.views.get(b.get("key"))
                if bv:
                    names |= self.chain_names(bv["name"], depth + 1) if bv["name"] in self.classes else \
                        {f["name"] for f in bv["fields"]} | {m["name"] for m in bv["methods"]}
        return names

    def tag_for(self, x, header):
        """Tag to forward-declare class x with in `header`, or (None, reason)."""
        key = (x, header)
        if key in self.tag_cache:
            return self.tag_cache[key]
        tags = set()
        typedef = None
        files = set()
        for tu in self.users.get(header, []):
            files.update(deps_of(self.root, tu))
            files.add(tu)
        pat = re.compile(r"\b(struct|class|union)\s+%s\b(?!\s*::)" % re.escape(x))
        tpat = re.compile(r"\btypedef\b[^;{]*\b%s\s*;|\}\s*%s\s*;" % (re.escape(x), re.escape(x)))
        for f in sorted(files):
            if not f.startswith("Source/"):
                continue
            t = self.idx.text(f)
            if x not in t:
                continue
            t2 = re.sub(r"//[^\n]*|/\*.*?\*/", " ", t, flags=re.S)
            tags.update(pat.findall(t2))
            if tpat.search(t2):
                typedef = f
        c = self.classes.get(x)
        if c and c["authoritative"]:
            tags.add(self.views[c["authoritative"]["key"]]["tag"])
        if typedef:
            res = (None, f"{x} is a typedef in {typedef}")
        elif len(tags) > 1:
            res = (None, f"{x} declared as {'/'.join(sorted(tags))} in TUs including {header}")
        else:
            res = (tags.pop() if tags else "class", None)
        self.tag_cache[key] = res
        return res

    def visible(self, x, header, before_line):
        """Is record/typedef x declared in header (before before_line) or its include closure?"""
        pat = re.compile(r"\b(?:struct|class|union|enum)\s+%s\b|\btypedef\b[^;]*\b%s\s*;|\}\s*%s\s*;"
                         % ((re.escape(x),) * 3), re.S)
        own = "\n".join(self.idx.text(header).splitlines()[:before_line - 1])
        if pat.search(own):
            return True
        for f in self.idx.closure(header)[1:]:
            if pat.search(self.idx.text(f)):
                return True
        return False

    def type_ok(self, ct, header, cls_line, cls):
        """(declarator-ready type, forward decls {name: tag}) or (None, reason)."""
        ct0 = K.CC_ATTR.sub("", ct)
        fwd = {}
        ptr = "*" in ct0
        for x in K.type_idents(ct0):
            if x in BUILTIN:
                continue
            if x == cls:
                if not ptr:
                    return None, "embeds itself"
                continue
            if self.visible(x, header, cls_line):
                continue
            if ptr and re.match(r"^\s*%s\s*\*+\s*$" % re.escape(x), ct0) and x in self.classes:
                tag, why = self.tag_for(x, header)
                if not tag:
                    return None, why
                fwd[x] = tag
                continue
            return None, f"type {x} not visible in the header"
        return ct, fwd

    def strong(self, f, off):
        """The field as the views mapped with confidence >= min_conf see it (casts only when no
        view has a field there): (field dict, None) or (None, reason)."""
        cands = f["candidates"]
        conf = lambda k: self.views[k]["confidence"] if k in self.views else 0
        pool = [x for x in cands if x["name"] != "<cast>" and any(conf(k) >= self.min_conf for k in x["views"])]
        if not pool:
            if any(x["name"] != "<cast>" for x in cands):
                return None, "only weakly mapped views (< %.1f)" % self.min_conf
            pool = cands
        sizes = {x["size"] for x in pool}
        kinds = {K.kind_of(x["ctype"]) for x in pool}
        ptees = {C.strip_tag(x["ctype"][:-1]) for x in pool if K.kind_of(x["ctype"]) == "ptr"
                 and x["ctype"].endswith("*")} - {"void"}
        why = None
        if len(sizes) > 1:
            why = "sizes " + ", ".join(sorted(f"{x['name']}:{x['ctype']}" for x in pool)[:4])
        elif len(kinds) > 1:
            why = "kinds " + ", ".join(sorted(f"{x['name']}:{x['ctype']}" for x in pool)[:4])
        elif len(ptees) > 1:
            why = "pointees " + ", ".join(sorted(ptees)[:4])
        if why:
            return None, "conflict among strong views: " + why
        w = collections.Counter()
        names = collections.Counter()
        for x in pool:
            n = len(set(x["views"]))
            t = x["ctype"]
            w[t] += n + (1000 if K.kind_of(t) == "ptr" and t.replace(" ", "") != "void*" else 0)
            if x["name"] != "<cast>" and not K.PLACEHOLDER.match(x["name"]) and not PAD_NAME.match(x["name"]):
                names[x["name"]] += n
        ct = sorted(w.items(), key=lambda kv: (-kv[1], kv[0]))[0][0]
        name = sorted(names.items(), key=lambda kv: (-kv[1], kv[0]))[0][0] if names else f"f_{off:x}"
        if names and (name == f["name"] or not f["name"].startswith("f_")) and f["name"] in names:
            name = f["name"]                       # collect's choice, when the strong views use it
        al = sorted({x["name"] for x in cands if x["name"] not in ("<cast>", name)})
        return dict(f, ctype=ct, name=name, size=sizes.pop(), aliases=al), None

    def name_ok(self, name, taken):
        return name not in taken and name not in self.idx.globalish and not PAD_NAME.match(name)

    def pad_candidates(self, header, cls_list):
        """[(line index, class, name)]: pad / placeholder char declarations of the classes."""
        tu = self.verify_tu(header)
        if not tu:
            return []
        lines = self.idx.text(header).split("\n")
        out = []
        for cls in cls_list:
            av = self.views[self.classes[cls]["authoritative"]["key"]]
            if av["file"] != header:
                continue
            for f in av["fields"]:
                if f.get("bits") or f.get("anon") or not f.get("line"):
                    continue
                if not (K.is_pad(f) or (K.PLACEHOLDER.match(f["name"]) and
                                        re.match(r"^(?:unsigned |signed )?char(\[\d+\])?$", f["ctype"]))):
                    continue
                li = f["line"] - 1
                mm = DECL_PAD.match(lines[li]) if li < len(lines) else None
                if mm and mm.group(2) == f["name"]:
                    out.append((li, cls, f["name"]))
        return out

    def probe_pads(self, by_header, j):
        """Rename every candidate pad to a probe name, compile every TU (guest syntax-only and
        native syntax-only) and collect the members code really uses: {(class seen, name)}."""
        cands = {h: self.pad_candidates(h, cl) for h, cl in by_header.items()}
        cands = {h: c for h, c in cands.items() if c}
        orig = {}
        for h, cs in cands.items():
            orig[h] = self.idx.text(h)
            lines = orig[h].split("\n")
            for li, cls, name in cs:
                lines[li] = re.sub(r"\b%s\b" % re.escape(name), name + "__fhprobe", lines[li], count=1)
            open(os.path.join(self.root, h), "w", encoding="latin-1").write("\n".join(lines))
        tus = sorted({u for h in cands for u in self.users.get(h, []) if u.endswith(".cpp")})
        def one(tu):
            g = [C.CLANG] + C.guest_flags(self.root) + [tu]
            n = C.native_cmd(self.root, tu)
            n = n[:n.index("-c")] + ["-fsyntax-only", "-ferror-limit=0", tu]
            errs = []
            for cmd in (g, n):
                r = subprocess.run(cmd, cwd=self.root, capture_output=True, text=True, errors="replace")
                errs += [l for l in r.stderr.splitlines() if "error:" in l]
            return errs
        try:
            with ThreadPoolExecutor(j) as ex:
                res = list(ex.map(one, tus))
        finally:
            for h, t in orig.items():
                open(os.path.join(self.root, h), "w", encoding="latin-1").write(t)
        used = set()
        for errs in res:
            for l in errs:
                m = re.search(r"no member named '(\w+)' in '(?:(?:struct|class|union) )?([\w:]+)'", l)
                if m:
                    used.add((m.group(2), m.group(1)))
                    continue
                m = re.search(r"(?:undeclared identifier|unknown type name|no member named) '(\w+)'", l)
                if m:
                    used.add(("*", m.group(1)))
        self.probed = {(cls, name) for cs in cands.values() for _, cls, name in cs}
        self.pad_uses = used
        return used, len(tus)

    def pad_used(self, cls, name):
        if not hasattr(self, "pad_uses"):
            return self.idx.pad_referenced(name)
        for y, x in self.pad_uses:
            if x != name:
                continue
            if y in ("*", cls) or (y, name) not in self.probed:
                return True
        return False

    def plan_header(self, header, cls_list, pushed):
        """Edits for one header. cls_list: authoritative classes defined in it.
        pushed: {cls: [(off, field, from_cls)]} base-region fields from derived classes."""
        tu = self.verify_tu(header)
        rep = {"header": header, "verify_tu": tu, "classes": {}}
        if not tu:
            rep["skip"] = "no TU includes it"
            return rep, []
        lines = self.idx.text(header).split("\n")
        edits = []                                   # (line_idx_start, line_idx_end, new_lines)
        fwd_all = {}
        for cls in sorted(cls_list):
            c = self.classes[cls]
            av = self.views[c["authoritative"]["key"]]
            crep = {"added": [], "skipped": [], "present": 0}
            rep["classes"][cls] = crep
            L, rec_sizes = self.find_layout(tu, cls, av["size"])
            if L is None or av["file"] != header:
                crep["error"] = "no layout dump"
                continue
            size = L["size"]
            occ = bytearray(size)                    # 1 = taken by a member we keep
            field_line = {(f["name"], f["off"]): f for f in av["fields"]}
            pieces = []                              # replaceable pad decls: (off, size, line_idx, name)
            mem_fields = []
            for m in L["members"]:
                sz = member_size(m, rec_sizes)
                if m["kind"] == "field":
                    mem_fields.append(m)
                    af = field_line.get((m["name"], m["off"]))
                    if (sz and not m.get("bits") and not m.get("anon") and af and af.get("line")
                            and (K.is_pad({"name": m["name"], "ctype": C.strip_tag(m["type"])})
                                 or (K.PLACEHOLDER.match(m["name"])
                                     and re.match(r"^(?:unsigned |signed )?char(\[\d+\])?$", C.strip_tag(m["type"]))))
                            and not self.pad_used(cls, m["name"])):
                        li = af["line"] - 1
                        mm = DECL_PAD.match(lines[li]) if li < len(lines) else None
                        if mm and mm.group(2) == m["name"]:
                            pieces.append((m["off"], sz, li, m["name"]))
                            continue
                if sz is None:
                    nxt = [x["off"] for x in L["members"] if x["off"] > m["off"]]
                    sz = (min(nxt) if nxt else size) - m["off"]
                for b in range(m["off"], min(size, m["off"] + sz)):
                    occ[b] = 1
            # candidate fields: own region + pushed down from derived classes
            base_end = c["base"]["size"] if c["base"] and c["base"]["size"] else 0
            cands = [(f["off"], f, cls) for f in c["fields"] if not f["in_base"] and f["off"] >= base_end]
            cands += pushed.get(cls, [])
            confl = collections.defaultdict(list)
            for x in c["conflicts"]:
                if x["off"] is None or x.get("min_conf", 0) < self.min_conf:
                    continue
                if x["kind"] in CONFLICT_KINDS or (x["kind"] == "overlap" and x["severity"] == "high"):
                    confl[x["off"]].append(x)
            existing = {(m["off"]) for m in mem_fields}
            taken = self.chain_names(cls) | {m["name"] for m in mem_fields}
            placed = []
            seen_off = set()
            for off, f, src in sorted(cands, key=lambda x: (x[0], x[2] != cls)):
                if off in seen_off:
                    continue
                seen_off.add(off)
                f0 = f
                f, weak = self.strong(f, off)
                if f is None:
                    sz0 = f0["size"] or 1
                    if (off in existing and occ[off]) or any(p[0] == off and p[1] == sz0 for p in pieces):
                        crep["present"] += 1
                    elif off < size and any(occ[b] for b in range(off, min(size, off + sz0))):
                        crep["skipped"].append((f"+0x{off:X} {f0['name']}", "bytes taken by an existing field"))
                    elif off >= size:
                        crep["skipped"].append((f"+0x{off:X} {f0['name']}", f"beyond sizeof {size:#x}"))
                    else:
                        crep["skipped"].append((f"+0x{off:X} {f0['name']}: {f0['ctype']}", weak))
                    continue
                sz = f["size"]
                tag = f"+0x{off:X} {f['name']}: {f['ctype']}" + (f" (from {src})" if src != cls else "")
                if sz is None or sz <= 0:
                    crep["skipped"].append((tag, "unknown size"))
                    continue
                if (off in existing and occ[off] and not any(p[0] == off for p in pieces)) or \
                        any(p[0] == off and p[1] == sz for p in pieces):
                    crep["present"] += 1
                    continue
                if off + sz > size:
                    crep["skipped"].append((tag, f"beyond sizeof {size:#x}"))
                    continue
                if any(occ[b] for b in range(off, off + sz)):
                    crep["skipped"].append((tag, "bytes taken by an existing field"))
                    continue
                if any(p[0] < off + p[1] and off < p[0] + p[1] for p in placed):
                    crep["skipped"].append((tag, "overlaps another new field"))
                    continue
                cx = confl.get(off, [])
                if src != cls:
                    cx = cx + [x for x in self.classes[src]["conflicts"] if x["off"] == off and
                               x.get("min_conf", 0) >= self.min_conf and
                               (x["kind"] in CONFLICT_KINDS or (x["kind"] == "overlap" and x["severity"] == "high"))]
                if cx:
                    crep["skipped"].append((tag, "conflict: " + "; ".join(
                        f"{x['kind']} {' | '.join(x['detail'][:3])}" for x in cx[:2])))
                    continue
                al = 8 if C.strip_tag(f["ctype"]) in ("double", "__int64", "long long") else \
                    min(4, C.type_size(re.sub(r"\[\d+\]", "", f["ctype"]), rec_sizes) or 4)
                if K.kind_of(f["ctype"]) in ("int", "float", "double", "ptr") and off % max(1, al):
                    crep["skipped"].append((tag, "misaligned"))
                    continue
                if L.get("align") and al > L["align"] and K.kind_of(f["ctype"]) != "rec":
                    crep["skipped"].append((tag, f"would raise the class alignment {L['align']} -> {al}"))
                    continue
                ct, fwd = self.type_ok(f["ctype"], header, av["line"], cls)
                if ct is None:
                    crep["skipped"].append((tag, fwd))
                    continue
                name = f["name"]
                if not self.name_ok(name, taken):
                    alt = f"f_{off:x}"
                    if not self.name_ok(alt, taken):
                        crep["skipped"].append((tag, f"name {name} / {alt} clash"))
                        continue
                    name = alt
                taken.add(name)
                placed.append((off, sz, name, ct, f, src))
                for k2, v2 in fwd.items():
                    fwd_all[k2] = v2
            if not placed:
                continue
            # runs of free bytes that hold new fields
            free = [i for i in range(size) if not occ[i]]
            runs = []
            for i in free:
                if runs and runs[-1][1] == i:
                    runs[-1][1] = i + 1
                else:
                    runs.append([i, i + 1])
            for a, b in runs:
                mine = sorted(p for p in placed if a <= p[0] < b)
                if not mine:
                    continue
                ps = sorted(p for p in pieces if a <= p[0] < b)
                pad_names = taken
                body = []
                cur = a
                for off, sz, name, ct, f, src in mine:
                    if off > cur:
                        pn = uniq(f"pad_{cur:X}", pad_names)
                        body.append(f"char {pn}[0x{off - cur:X}];")
                    al = f" aka {', '.join(f['aliases'][:4])}" if f.get("aliases") else ""
                    via = f" (from {src} views)" if src != cls else ""
                    body.append(f"{K.c_type_decl(ct, name)};  // +0x{off:X}{via}{al}")
                    crep["added"].append(f"+0x{off:X} {name}: {ct}{via}")
                    cur = off + sz
                if cur < b:
                    pn = uniq(f"pad_{cur:X}", pad_names)
                    body.append(f"char {pn}[0x{b - cur:X}];")
                if ps:
                    li = ps[0][2]
                    ind = DECL_PAD.match(lines[li]).group(1)
                    edits.append((li, li + 1, [ind + x for x in body]))
                    for p in ps[1:]:
                        edits.append((p[2], p[2] + 1, []))
                else:
                    # pure alignment gap: insert after the previous member line or before the next
                    prev = [m for m in mem_fields if m["off"] < a and not m.get("anon")]
                    nxt = [m for m in mem_fields if m["off"] >= b and not m.get("anon")]
                    at = None
                    if prev:
                        pf = field_line.get((prev[-1]["name"], prev[-1]["off"]))
                        if pf and pf.get("line") and simple_decl(lines, pf["line"] - 1, prev[-1]["name"]) and \
                                not any(m.get("anon") and m["off"] > prev[-1]["off"] and m["off"] < a for m in L["members"]):
                            at = pf["line"]
                    if at is None and nxt:
                        nf = field_line.get((nxt[0]["name"], nxt[0]["off"]))
                        if nf and nf.get("line") and simple_decl(lines, nf["line"] - 1, nxt[0]["name"]):
                            at = nf["line"] - 1
                    if at is None:
                        for p in mine:
                            crep["added"].remove(next(x for x in crep["added"] if x.startswith(f"+0x{p[0]:X} ")))
                            crep["skipped"].append((f"+0x{p[0]:X} {p[2]}", "no simple declaration next to the gap"))
                        continue
                    ind = re.match(r"^(\s*)", lines[at - 1 if at > 0 else 0]).group(1) or "    "
                    edits.append((at, at, [ind + x for x in body]))
            crep["placed"] = [(p[0], p[1], p[2]) for p in placed]
        if fwd_all:
            # forward declarations right before the first class definition we touched
            first = min(self.views[self.classes[c]["authoritative"]["key"]]["line"] for c in cls_list
                        if rep["classes"].get(c, {}).get("added"))
            li = first - 1
            while li > 0 and lines[li - 1].lstrip().startswith("//"):
                li -= 1
            decl = [f"{t} {x};" for x, t in sorted(fwd_all.items())
                    if not re.search(r"\b(?:class|struct|union)\s+%s\s*;" % re.escape(x), "\n".join(lines[:li]))]
            if decl:
                edits.append((li, li, decl))
            rep["forward"] = decl
        return rep, edits


PAD_NAME = re.compile(r"^pad_[0-9A-Fa-f]+$")


def uniq(n, taken):
    x, i = n, 2
    while x in taken:
        x = f"{n}_{i}"
        i += 1
    taken.add(x)
    return x


def simple_decl(lines, li, name):
    if li < 0 or li >= len(lines):
        return False
    s = re.sub(r"//.*$", "", lines[li]).strip()
    if not s.endswith(";") or s.count(";") != 1 or "{" in s or "}" in s or "(" in s and "(*" not in s:
        return False
    if not re.search(r"\b%s\b" % re.escape(name), s) or "," in s and "(" not in s:
        return False
    if not re.match(r"^[A-Za-z_]", s):
        return False
    j = li - 1
    while j >= 0 and not re.sub(r"//.*$", "", lines[j]).strip():
        j -= 1
    p = re.sub(r"//.*$", "", lines[j]).strip() if j >= 0 else ";"
    return p.endswith((";", "{", "}", ":")) or p.startswith("#")


def apply_line_edits(text, edits):
    lines = text.split("\n")
    for s, e, new in sorted(edits, key=lambda x: (-x[0], -x[1])):
        lines[s:e] = new
    return "\n".join(lines)


# ------------------------------------------------------------------ verification

def verify_header(P, header, cls_list, rep):
    """Compare the clang layouts of the header's classes before (cached) and after."""
    tu = rep["verify_tu"]
    before = {}
    for cls in cls_list:
        L, _ = P.find_layout(tu, cls, P.views[P.classes[cls]["authoritative"]["key"]]["size"])
        if L:
            before[cls] = L
    by, rec_sizes, errs = class_layouts(P.root, tu)
    _, _, errs0 = P.layouts(tu)
    bad = []
    new_errs = [e for e in errs if e not in errs0]
    if new_errs:
        return ["clang: " + new_errs[0]], []
    wrong_fields = []
    for cls, L0 in before.items():
        ls = by.get(cls, [])
        L1 = next((L for L in ls if L["size"] == L0["size"]), None)
        if L1 is None:
            bad.append(f"{cls}: sizeof changed ({L0['size']} -> {[L['size'] for L in ls]})")
            continue
        new_at = {m["name"]: m["off"] for m in L1["members"] if m["kind"] == "field"}
        for m in L0["members"]:
            if m["kind"] == "field" and m["name"] in new_at and new_at[m["name"]] != m["off"]:
                bad.append(f"{cls}.{m['name']} moved {m['off']:#x} -> {new_at[m['name']]:#x}")
            elif m["kind"] in ("base", "vfptr") and not any(x["kind"] == m["kind"] and x["off"] == m["off"]
                                                            for x in L1["members"]):
                bad.append(f"{cls}: {m['kind']} moved")
        for off, sz, name in rep["classes"].get(cls, {}).get("placed", []):
            if name in new_at and new_at[name] != off:
                wrong_fields.append((cls, name))
                bad.append(f"{cls}.{name} at {new_at[name]:#x}, wanted {off:#x}")
    return bad, wrong_fields


# ------------------------------------------------------------------ gate

def native_all(root, tus, j):
    with ThreadPoolExecutor(j) as ex:
        return dict(zip(tus, ex.map(lambda t: M.run_native(root, t)[:3], tus)))


def full_match(root):
    r = subprocess.run([M.PY, os.path.join(root, "Scripts", "match.py")], cwd=root, capture_output=True, text=True)
    st = {}
    tu_of = {}
    cur_tu = None
    for l in r.stdout.splitlines():
        mt = re.match(r"^== (Source/\S+)", l) or re.match(r"^(Source/\S+\.cpp)", l)
        if mt:
            cur_tu = mt.group(1)
        m = M.FUNC_LINE.match(l)
        if m:
            va = int(m.group(2), 16)
            if m.group(4):
                st[va] = (m.group(1), m.group(4) == "OK", int(m.group(5) or 0), int(m.group(6) or 0))
            else:
                st[va] = (m.group(1), False, 10 ** 6, 10 ** 6)
            tu_of[va] = cur_tu
    errs = [l.strip() for l in r.stdout.splitlines() if re.search(r"\berror\b", l)]
    tail = [l for l in r.stdout.splitlines() if l.startswith("[")]
    return {"funcs": st, "errors": errs, "summary": tail[-1] if tail else r.stdout[-300:]}


def func_files(root):
    """VA -> file of every MATCH/WIP marker."""
    out = {}
    pat = re.compile(r"\b(?:MATCH|WIP)_FUNC\(\s*0x([0-9A-Fa-f]+)")
    for dp, dn, fn in os.walk(os.path.join(root, "Source")):
        if "lifted" in dp:
            continue
        for f in fn:
            if f.endswith(".cpp"):
                p = os.path.join(dp, f)
                for m in pat.finditer(open(p, encoding="latin-1").read()):
                    out[int(m.group(1), 16)] = os.path.relpath(p, root)
    return out


def calls_count(root):
    r = subprocess.run([M.PY, os.path.join(root, "Scripts", "check_calls.py")], cwd=root, capture_output=True,
                       text=True)
    m = re.search(r"(\d+) MATCH mismatches", r.stdout)
    bad = re.findall(r"^\s*MISMATCH.*?0x([0-9A-F]+)", r.stdout, re.M)
    return (int(m.group(1)) if m else 10 ** 6), r.stdout


# ------------------------------------------------------------------ driver

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", default=C.ROOT)
    ap.add_argument("--layouts", default=None)
    ap.add_argument("--plan", action="store_true", help="report only, change nothing")
    ap.add_argument("--only", action="append", help="only these headers (Source/...)")
    ap.add_argument("--gate", action="store_true")
    ap.add_argument("--commit", action="store_true")
    ap.add_argument("--rounds", type=int, default=4)
    ap.add_argument("--min-conf", type=float, default=0.6)
    ap.add_argument("--no-push", action="store_true", help="don't push derived classes' base-region fields down")
    ap.add_argument("-j", type=int, default=max(2, (os.cpu_count() or 4) - 2))
    ap.add_argument("--json")
    a = ap.parse_args()
    root = os.path.abspath(a.root)
    if root == M.REPO and not a.plan and not os.environ.get("TYPES_ALLOW_REPO"):
        sys.exit("refusing to edit the shared tree: use a worktree (or TYPES_ALLOW_REPO=1)")
    if a.commit:
        top = git(root, "rev-parse", "--show-toplevel").stdout.strip()
        if os.path.realpath(top) != os.path.realpath(root):
            sys.exit("--commit needs --root to be a git worktree root")
    db = json.load(open(a.layouts or os.path.join(root, "data", "types", "layouts.json")))
    idx = Index(root)
    P = Planner(root, db, idx, a.min_conf)
    classes = db["classes"]
    by_header = collections.defaultdict(list)
    for cls, c in classes.items():
        if c["authoritative"]:
            by_header[c["authoritative"]["file"]].append(cls)
    # base-region fields of derived classes, pushed down the authoritative base chain
    pushed = collections.defaultdict(list)
    if not a.no_push:
        for cls, c in classes.items():
            for f in c["fields"]:
                if not f["in_base"]:
                    continue
                off, b = f["off"], c["base"]
                while b and b["class"] in classes:
                    bc = classes[b["class"]]
                    bend = bc["base"]["size"] if bc["base"] and bc["base"]["size"] else 0
                    if off >= bend:
                        if bc["authoritative"]:
                            pushed[b["class"]].append((off, f, cls))
                        break
                    b = bc["base"]
    headers = sorted(by_header)
    if a.only:
        headers = [h for h in headers if h in a.only]
    used, n = P.probe_pads({h: by_header[h] for h in headers}, a.j)
    print(f"pad probe: {n} TUs compiled, {len(used)} pad/placeholder members in use", flush=True)
    reports, plans = {}, {}
    for h in headers:
        rep, edits = P.plan_header(h, by_header[h], pushed)
        reports[h] = rep
        if edits:
            plans[h] = edits
    n_add = sum(len(c["added"]) for r in reports.values() for c in r["classes"].values())
    print(f"{len(plans)} headers with additions, {n_add} fields planned")
    if a.plan:
        if a.json:
            json.dump(reports, open(a.json, "w"), indent=1, default=str)
        return
    # baselines
    orig = {h: idx.text(h) for h in plans}
    affected = sorted({u for h in plans for u in db["header_users"].get(h, []) if u.endswith(".cpp")})
    if a.gate:
        print(f"baseline: native compile of {len(affected)} TUs, full match.py, check_calls", flush=True)
        nat0 = native_all(root, affected, a.j)
        m0 = full_match(root)
        c0, _ = calls_count(root)
        print("  ", m0["summary"], f"check_calls {c0}", flush=True)
    # edit + layout verify, per header
    applied = {}
    for h, edits in sorted(plans.items()):
        rep = reports[h]
        for rnd in range(4):
            new = apply_line_edits(orig[h], edits)
            open(os.path.join(root, h), "w", encoding="latin-1").write(new)
            bad, wrong = verify_header(P, h, by_header[h], rep)
            if not bad:
                applied[h] = new
                break
            rep.setdefault("verify_failures", []).append(bad[:5])
            open(os.path.join(root, h), "w", encoding="latin-1").write(orig[h])
            if not wrong:
                break
            # drop the misplaced fields and re-plan this header without them
            for cls, name in wrong:
                cr = rep["classes"][cls]
                cr["skipped"].append((name, "layout verify: landed at another offset"))
            drop = {(cls, name) for cls, name in wrong}
            rep2, edits = replan_without(P, h, by_header[h], pushed, drop)
            rep2["verify_failures"] = rep["verify_failures"]
            reports[h] = rep = rep2
            if not edits:
                break
        else:
            open(os.path.join(root, h), "w", encoding="latin-1").write(orig[h])
        if h not in applied:
            rep["result"] = "backed off (layout)"
    print(f"{len(applied)} headers edited after layout verification", flush=True)
    # gate
    if a.gate and applied:
        for rnd in range(a.rounds):
            aff = sorted({u for h in applied for u in db["header_users"].get(h, []) if u.endswith(".cpp")})
            nat = native_all(root, aff, a.j)
            bad_tus = {}
            for t in aff:
                ok0, _, d0 = nat0.get(t, (False, [], set()))
                ok1, e1, d1 = nat[t]
                if ok0 and not ok1:
                    bad_tus[t] = "native: " + "; ".join(e1[:2])
                elif ok0 and d0 != d1:
                    bad_tus[t] = "native symbols changed: " + ", ".join(sorted(d0 ^ d1)[:3])
            m1 = full_match(root)
            worse = M.compare(m0, m1)
            ff = func_files(root)
            for va, why in worse.items():
                if va is None:
                    for e in why:
                        mt = re.search(r"(Source/[\w/.-]+\.(?:cpp|hpp|h))", e)
                        bad_tus.setdefault(mt.group(1) if mt else "?", f"VC6: {e[:160]}")
                else:
                    bad_tus.setdefault(ff.get(va, "?"), f"{va:#x} {why}")
            c1, ctext = calls_count(root)
            if c1 > c0:
                bad_tus.setdefault("?calls", f"check_calls {c0} -> {c1}")
            print(f"gate round {rnd + 1}: {m1['summary']}, check_calls {c1}, {len(bad_tus)} failing TUs", flush=True)
            if not bad_tus:
                break
            def tu_ok(t):
                r = M.run_match(root, t)
                base = {"funcs": {va: m0["funcs"][va] for va in r["funcs"] if va in m0["funcs"]}, "errors": []}
                if M.compare(base, r):
                    return False
                n0 = nat0.get(t)
                if n0 and n0[0]:
                    ok, _, d = M.run_native(root, t)[:3]
                    return ok and d == n0[2]
                return True
            back = set()
            for t, why in bad_tus.items():
                if t in applied:
                    hs = {t}
                elif t.startswith("Source/") and os.path.exists(os.path.join(root, t)):
                    deps = set(deps_of(root, t)) | {t}
                    hs = {h for h in applied if h in deps} - back
                    # one header is usually enough (C1 symbol-number sensitive bodies react to
                    # the count of names declared above them): try each alone, fewest names first
                    nadd = lambda h: sum(len(c["added"]) for c in reports[h]["classes"].values())
                    for h in sorted(hs, key=lambda h: (nadd(h), h)):
                        open(os.path.join(root, h), "w", encoding="latin-1").write(orig[h])
                        good = tu_ok(t)
                        open(os.path.join(root, h), "w", encoding="latin-1").write(applied[h])
                        if good:
                            hs = {h}
                            break
                else:
                    hs = set(applied)                # unknown: back off everything
                for h in hs:
                    reports[h].setdefault("gate_failures", []).append(f"{t}: {why}")
                back |= hs
            print("  backing off:", ", ".join(sorted(back)), flush=True)
            for h in back:
                open(os.path.join(root, h), "w", encoding="latin-1").write(orig[h])
                reports[h]["result"] = "backed off (gate)"
                del applied[h]
            if not applied:
                break
        else:
            print("gate still failing after the last round: backing off everything")
            for h in list(applied):
                open(os.path.join(root, h), "w", encoding="latin-1").write(orig[h])
                reports[h]["result"] = "backed off (gate rounds)"
                del applied[h]
    for h in applied:
        reports[h]["result"] = "OK"
    n_ok = sum(len(c["added"]) for h in applied for c in reports[h]["classes"].values())
    print(f"{len(applied)} headers filled, {n_ok} fields added")
    if a.commit:
        for h in sorted(applied):
            n = sum(len(c["added"]) for c in reports[h]["classes"].values())
            cl = ", ".join(sorted(c for c, x in reports[h]["classes"].items() if x["added"]))
            git(root, "add", "--", h)
            msg = (f"types: {os.path.basename(h)}: +{n} fields from the merged layout\n\n"
                   f"Classes: {cl}. Layout unchanged (clang record layout before/after; full match.py "
                   f"gate).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>")
            r = git(root, "commit", "-q", "-m", msg, "--", h)
            if r.returncode:
                print("  commit failed:", h, r.stderr.strip()[:200])
    if a.json:
        json.dump(reports, open(a.json, "w"), indent=1, default=str)


def replan_without(P, h, cls_list, pushed, drop):
    """Re-plan a header with some (class, name) fields excluded."""
    saved = {}
    for cls, name in drop:
        c = P.classes[cls]
        saved[cls] = c["fields"]
        c["fields"] = [f for f in c["fields"] if f["name"] != name and f"f_{f['off']:x}" != name]
    pushed2 = {k: [p for p in v if (k, p[1]["name"]) not in drop and (k, f"f_{p[0]:x}") not in drop]
               for k, v in pushed.items()}
    try:
        return P.plan_header(h, cls_list, pushed2)
    finally:
        for cls, fs in saved.items():
            P.classes[cls]["fields"] = fs


if __name__ == "__main__":
    main()

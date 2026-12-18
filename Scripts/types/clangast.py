#!/usr/bin/env python3
"""Shared clang front end for Scripts/types/{collect,migrate}.py.

Runs Apple/LLVM clang on one reconstructed TU with the guest ABI (i386-pc-windows-msvc,
MSVC record layout, VC98 headers, no MATCHED_NATIVE) and parses two text dumps:

  layouts(tu)  -Xclang -fdump-record-layouts-complete: every complete record's offsets
  ast(tu)      -Xclang -ast-dump: a light tree (kind, range, loc, rest of the line)

Text AST locations are elided relative to the previously printed location (file, then
line), so the parser replays every location token in print order. Macro-expanded nodes
print their spelling location (inside the #define): callers must re-check the source text
at a location before rewriting it.
"""
import os
import re
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CLANG = os.environ.get("TYPES_CLANG", "clang++")
INC_DIRS = ["Source", "Source/lifted", "Source/host", "Source/ui", "Source/game", "Source/gfx",
            "Source/sim", "Source/app", "Source/crt", "Source/engine-late"]


def guest_flags(root):
    vc98 = os.path.join(root, "refs", "gta2_re_compile_tools", "VC98", "Include")
    f = ["-target", "i386-pc-windows-msvc", "-x", "c++", "-std=c++98", "-w", "-fms-extensions",
         "-fms-compatibility", "-fms-compatibility-version=12", "-fsyntax-only",
         "-fno-color-diagnostics", "-ferror-limit=0", "-Wno-address-of-temporary", "-isystem", vc98]
    for d in INC_DIRS:
        f += ["-I", os.path.join(root, d)]
    return f


def native_cmd(root, tu):
    """The native compile check from docs/agent_brief.md."""
    cmd = [CLANG, "-x", "c++", "-std=c++98", "-w", "-O2", "-DMATCHED_NATIVE", "-fms-extensions",
           "-Wno-cast-pointer-to-smaller-type", "-fno-stack-protector"]
    for d in INC_DIRS:
        cmd += ["-I" + os.path.join(root, d)]
    return cmd + ["-c", tu, "-o", "/dev/null"]


def run(root, tu, what):
    """what: 'layout' (layout dump + deps) or 'ast'. Returns (stdout text, stderr text, deps)."""
    rel = os.path.relpath(tu, root)
    cmd = [CLANG] + guest_flags(root)
    deps = None
    if what == "layout":
        dfile = os.path.join(root, "build", "types", "deps", rel.replace("/", "_") + ".d")
        os.makedirs(os.path.dirname(dfile), exist_ok=True)
        cmd += ["-Xclang", "-fdump-record-layouts-complete", "-MD", "-MF", dfile]
    else:
        cmd += ["-Xclang", "-ast-dump"]
    r = subprocess.run(cmd + [rel], cwd=root, capture_output=True)
    out = r.stdout.decode("utf-8", "replace")
    err = r.stderr.decode("utf-8", "replace")
    if what == "layout":
        try:
            txt = open(dfile).read().replace("\\\n", " ")
            deps = [os.path.relpath(p, root) if os.path.isabs(p) else os.path.normpath(p)
                    for p in txt.split(":", 1)[1].split()]
        except (OSError, IndexError):
            deps = []
    return out, err, deps


VFT_HEAD = re.compile(r"^VFTable for ((?:'[^']*'(?: in )?)+) \((\d+) entr(?:y|ies)\)\.$")
VFT_ENTRY = re.compile(r"^\s+(\d+) \| (.*)$")
VFT_SIG = re.compile(r"^(.*?)\s*((?:[\w~<>]+::)+)(~?\w+)\((.*)\)((?:\s*\[[^\]]*\])*)\s*$")


def vtables(root, tu):
    """Complete MS-ABI vftables of every polymorphic class the TU needs (clang
    -fdump-vtable-layouts, emitted during codegen): {class: [{"slot", "owner", "name", "ret",
    "params", "sig"}]} indexed from 0 (the RTTI entry dropped). Single-inheritance tables only
    (the primary vftable of the most derived class); a class seen twice keeps the longer table.
    The slot index is authoritative even for slots declared through macros."""
    rel = os.path.relpath(tu, root)
    cmd = [CLANG] + [x for x in guest_flags(root) if x != "-fsyntax-only"] + \
        ["-Xclang", "-fdump-vtable-layouts", "-S", "-emit-llvm", "-o", os.devnull, rel]
    r = subprocess.run(cmd, cwd=root, capture_output=True)
    txt = r.stdout.decode("utf-8", "replace") + "\n" + r.stderr.decode("utf-8", "replace")
    out = {}
    cur = None
    for line in txt.splitlines():
        m = VFT_HEAD.match(line)
        if m:
            path = re.findall(r"'([^']*)'", m.group(1))
            cur = []
            cls = path[-1]
            if len(out.get(cls, ())) < int(m.group(2)) - 1 or cls not in out:
                out[cls] = cur
            continue
        if cur is None:
            continue
        e = VFT_ENTRY.match(line)
        if not e:
            if not line.strip() or not line.startswith(" "):
                cur = None
            continue
        body = e.group(2)
        if body.endswith(" RTTI"):
            continue
        s = VFT_SIG.match(body)
        if not s:
            continue
        idx = int(e.group(1))
        params = s.group(4).strip()
        cur.append({"slot": len(cur), "owner": s.group(2)[:-2], "name": s.group(3),
                    "ret": s.group(1).strip(), "params": "" if params == "void" else params,
                    "flags": s.group(5).strip(), "sig": "%s (%s)" % (s.group(1).strip(), params)})
    return out


def errors(stderr):
    return [l for l in stderr.splitlines() if ": error:" in l or ": fatal error:" in l]


# ---------------------------------------------------------------- record layouts

LAY_HEAD = re.compile(r"^\s*(\d+)\s*\|\s(\s*)(.*)$")
LAY_BITS = re.compile(r"^\s*(\d+):(\d+)-(\d+)\s*\|\s(\s*)(.*)$")
SIZEOF = re.compile(r"\[sizeof=(\d+), align=(\d+)")


def parse_layouts(text):
    """[{name, tag, size, align, members:[...]}] in dump order. Direct members only;
    anonymous unions/structs are flattened into the parent with absolute offsets.
    member: {kind: field|base|vfptr|vbptr, off, name, type, bits}"""
    out = []
    blocks = text.split("*** Dumping AST Record Layout")
    for b in blocks[1:]:
        lines = [l for l in b.splitlines() if l.strip()]
        if not lines:
            continue
        rows = []
        size = align = None
        for l in lines:
            m = SIZEOF.search(l)
            if m:
                size, align = int(m.group(1)), int(m.group(2))
                continue
            if l.strip().startswith("|"):
                continue                          # nvsize line
            m = LAY_BITS.match(l)
            if m:
                rows.append((int(m.group(1)), len(m.group(4)), m.group(5).rstrip(),
                             (int(m.group(2)), int(m.group(3)))))
                continue
            m = LAY_HEAD.match(l)
            if m:
                rows.append((int(m.group(1)), len(m.group(2)), m.group(3).rstrip(), None))
        if not rows:
            continue
        head = rows[0][2]
        tag, _, name = head.partition(" ")
        rec = {"name": name.strip(), "tag": tag, "size": size, "align": align, "members": []}
        base_ind = rows[0][1]
        # direct members sit at base_ind+2; an anonymous record member's own members at +4
        stack_anon = None
        for off, ind, txt, bits in rows[1:]:
            lvl = (ind - base_ind) // 2
            if lvl == 1:
                stack_anon = None
                if txt.endswith("vftable pointer)"):
                    rec["members"].append({"kind": "vfptr", "off": off})
                elif txt.endswith("vbtable pointer)"):
                    rec["members"].append({"kind": "vbptr", "off": off})
                elif re.search(r"\((primary |virtual )?base\)( \(empty\))?$", txt):
                    t = re.sub(r"\s*\((primary |virtual )?base\)( \(empty\))?$", "", txt)
                    rec["members"].append({"kind": "base", "off": off, "type": t,
                                           "virtual": "(virtual base)" in txt})
                elif "(anonymous at " in txt or "(unnamed at " in txt:
                    stack_anon = True             # its fields follow at lvl 2
                else:
                    t, n = split_type_name(txt)
                    rec["members"].append({"kind": "field", "off": off, "name": n, "type": t,
                                           "bits": bits})
            elif lvl == 2 and stack_anon:
                if "(anonymous at " in txt or "(unnamed at " in txt:
                    continue
                t, n = split_type_name(txt)
                rec["members"].append({"kind": "field", "off": off, "name": n, "type": t,
                                       "bits": bits, "anon": True})
        out.append(rec)
    return out


def split_type_name(txt):
    """'char[8] pad_0c' -> ('char[8]', 'pad_0c'); 'void (*)(int) fp' -> ('void (*)(int)', 'fp')."""
    m = re.match(r"^(.*?)\s*\b([A-Za-z_]\w*)$", txt)
    if not m:
        return txt, ""
    return m.group(1).strip(), m.group(2)


PRIM = {"char": 1, "signed char": 1, "unsigned char": 1, "bool": 1, "_Bool": 1,
        "short": 2, "unsigned short": 2, "wchar_t": 2, "short int": 2,
        "int": 4, "unsigned int": 4, "long": 4, "unsigned long": 4, "float": 4,
        "double": 8, "long double": 8, "long long": 8, "unsigned long long": 8,
        "__int64": 8, "unsigned __int64": 8}


def strip_tag(t):
    t = t.strip()
    t = re.sub(r"\b(const|volatile)\b", "", t)
    t = re.sub(r"^(struct|class|union|enum)\s+", "", t.strip())
    return re.sub(r"\s+", " ", t).strip()


def type_size(t, rec_sizes):
    """Size of a canonical/sugared type string; rec_sizes: {record name: size}. None if unknown."""
    t = strip_tag(t)
    if "(*" in t or "(__stdcall *" in t or "(__cdecl *" in t or "(__thiscall *" in t:
        m = re.search(r"\(\s*(?:__\w+\s*)?\*\s*((?:\[\d+\])*)\)", t)
        n = 1
        if m:
            for d in re.findall(r"\[(\d+)\]", m.group(1)):
                n *= int(d)
        return 4 * n
    dims = re.findall(r"\[(\d+)\]", t)
    base = re.sub(r"\[\d+\]", "", t).strip()
    n = 1
    for d in dims:
        n *= int(d)
    if base.endswith("*") or base.endswith("&"):
        return 4 * n
    base = strip_tag(base)
    if base in PRIM:
        return PRIM[base] * n
    if base.startswith("enum ") or base in rec_sizes.get("__enums__", ()):
        return 4 * n
    if base in rec_sizes:
        return rec_sizes[base] * n if rec_sizes[base] is not None else None
    return None


# ---------------------------------------------------------------- AST text

class Node:
    __slots__ = ("kind", "addr", "parent", "children", "b", "e", "loc", "rest", "extra", "lineno")

    def __init__(self, kind, addr, parent):
        self.kind, self.addr, self.parent = kind, addr, parent
        self.children = []
        self.b = self.e = self.loc = None
        self.rest = ""
        self.extra = ""
        self.lineno = 0

    def type(self):
        """First quoted type on the line: (sugared, canonical)."""
        m = re.search(r"'([^']*)'(?::'([^']*)')?", self.rest)
        if not m:
            return None, None
        return m.group(1), m.group(2) or m.group(1)

    def strip(self, kinds=("ParenExpr", "ImplicitCastExpr")):
        n = self
        while n.kind in kinds and n.children:
            n = n.children[0]
        return n

    def walk(self):
        st = [self]
        while st:
            n = st.pop()
            yield n
            st.extend(reversed(n.children))


TOK = re.compile(r"<invalid sloc>|<built-in>:\d+:\d+|<scratch space>:\d+:\d+|<command line>:\d+:\d+"
                 r"|line:(\d+):(\d+)|col:(\d+)|([^\s<>,']+):(\d+):(\d+)")
LOC1 = re.compile(r"^(<invalid sloc>|line:\d+:\d+|col:\d+|[^\s<>,']+:\d+:\d+)(?:\s|$)")
HEAD = re.compile(r"^([| `-]*)([A-Za-z]\w*)(?: (0x[0-9a-f]+))?(.*)$")


class LocState:
    def __init__(self):
        self.file = None
        self.line = 0

    def tok(self, m):
        s = m.group(0)
        if s.startswith("<"):
            if s == "<invalid sloc>":
                return None
            f, l, c = s.rsplit(":", 2)
            self.file, self.line = f, int(l)
            return (f, int(l), int(c))
        if m.group(4):
            self.file, self.line = m.group(4), int(m.group(5))
            return (self.file, self.line, int(m.group(6)))
        if m.group(1):
            self.line = int(m.group(1))
            return (self.file, self.line, int(m.group(2)))
        return (self.file, self.line, int(m.group(3)))

    def run(self, text):
        return [self.tok(m) for m in TOK.finditer(text)]


def _balanced(s, i):
    """s[i] == '<': index after the matching '>'."""
    d = 0
    for j in range(i, len(s)):
        if s[j] == "<":
            d += 1
        elif s[j] == ">":
            d -= 1
            if d == 0:
                return j + 1
    return len(s)


def parse_ast(text):
    """Returns the root Node. Locations are (file, line, col) or None (file relative to cwd
    of the clang run, i.e. repo-relative for Source files)."""
    st = LocState()
    root = Node("Root", None, None)
    stack = [(-1, root)]
    for no, line in enumerate(text.splitlines()):
        m = HEAD.match(line)
        if not m:
            continue
        depth = len(m.group(1)) // 2
        kind, addr, tail = m.group(2), m.group(3), m.group(4)
        while stack and stack[-1][0] >= depth:
            stack.pop()
        parent = stack[-1][1]
        n = Node(kind, addr, parent)
        n.lineno = no
        parent.children.append(n)
        stack.append((depth, n))
        # prefix like " parent 0x.. prev 0x.." before the range
        i = tail.find("<")
        if i < 0 or kind in ("DefinitionData", "DefaultConstructor", "CopyConstructor",
                             "MoveConstructor", "CopyAssignment", "MoveAssignment", "Destructor"):
            n.rest = tail.strip()
            continue
        n.extra = tail[:i]
        j = _balanced(tail, i)
        rng = st.run(tail[i:j])
        n.b = rng[0] if rng else None
        n.e = rng[-1] if rng else None
        rest = tail[j:].lstrip()
        lm = LOC1.match(rest)
        if lm:
            locs = st.run(lm.group(1))
            n.loc = locs[0] if locs else None
            rest = rest[lm.end():]
        elif rest.startswith("<"):            # macro: loc then <Spelling=...>
            k = _balanced(rest, 0)
            st.run(rest[:k])
            rest = rest[k:]
        n.rest = rest.strip()
    return root


REC_REST = re.compile(r"^((?:(?:implicit|referenced|used|invalid|imported|hidden)\s+)*)"
                      r"(struct|class|union|enum|__interface)\s*(\w*)\s*(definition)?")
FIELD_REST = re.compile(r"^((?:(?:implicit|referenced|used|invalid|mutable)\s+)*)(\w+)?\s*"
                        r"'([^']*)'(?::'([^']*)')?")
METH_REST = re.compile(r"^((?:(?:implicit|referenced|used|invalid|constexpr)\s+)*)(~?[\w]+|operator\S*)\s+"
                       r"'([^']*)'(?::'([^']*)')?(.*)$")


def rec_info(n):
    m = REC_REST.match(n.rest)
    if not m:
        return None
    return {"flags": m.group(1).split(), "tag": m.group(2), "name": m.group(3),
            "definition": bool(m.group(4))}


def field_info(n):
    m = FIELD_REST.match(n.rest)
    if not m:
        return None
    return {"flags": m.group(1).split(), "name": m.group(2) or "", "type": m.group(3),
            "ctype": m.group(4) or m.group(3)}


def meth_info(n):
    m = METH_REST.match(n.rest)
    if not m:
        return None
    return {"flags": m.group(1).split(), "name": m.group(2), "type": m.group(3),
            "tail": m.group(5)}


def src_file(loc, root):
    """Repo-relative path of a location's file, or None."""
    if not loc or not loc[0]:
        return None
    f = os.path.normpath(loc[0])
    if os.path.isabs(f):
        f = os.path.relpath(f, root)
    return f


def in_scope(path):
    """Reconstructed source (not lifted/host, not system headers)."""
    return bool(path) and path.startswith("Source/") and not path.startswith(("Source/lifted/",
                                                                              "Source/host/"))


ADDR_SUFFIX = re.compile(r"_([0-9A-Fa-f]{6})$")

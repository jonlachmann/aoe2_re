#!/usr/bin/env python3
"""widen.py [--apply] [--why NAME]: find every int that carries a pointer and declare it PTRINT.

PTRINT is plain int for VC6 (Source/ptrint.h), so matched code does not change; natively it holds a pointer.
A value is followed from where it starts (a pointer cast to int, or an int field at the place where another view
of the object has a pointer) through assignments, arguments, returns, functions with one address, overrides and
fields two views of an object share. An int that is cast to a pointer is one too. Both the VC6 and the native
side of the source are read. Without --apply only the counts are printed; --why prints how NAME was reached."""
import collections, glob, hashlib, json, os, pickle, re, shutil, sys
from multiprocessing import Pool

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LLVM = os.environ.get("LLVM", "/opt/homebrew/opt/llvm")
sys.path.insert(0, sorted(glob.glob(LLVM + "/lib/python3*/site-packages"))[-1])
from clang import cindex as C
C.Config.set_library_file(sorted(glob.glob(LLVM + "/lib/libclang.*"))[0])
K, T = C.CursorKind, C.TypeKind
INC = ["-I%s/Source" % R] + ["-I%s/Source/%s" % (R, d) for d in "ui game gfx sim app crt engine-late host".split()]
VC6 = os.environ.get("VC6_INCLUDE", R + "/refs/gta2_re_compile_tools/VC98/Include")
if not os.path.isdir(VC6):
    sys.exit("widen.py: no VC6 headers at %s (set VC6_INCLUDE)" % VC6)
MODES = [["--target=i686-pc-windows-msvc", "-fms-compatibility", "-fms-compatibility-version=12", "-fasm-blocks", "-nostdinc", "-isystem", VC6],
         ["-DMATCHED_NATIVE"]]
FUNCS = (K.CXX_METHOD, K.FUNCTION_DECL, K.CONSTRUCTOR, K.DESTRUCTOR)
INTS = (T.INT, T.UINT, T.LONG, T.ULONG)
ADDR = re.compile(r"_([0-9A-F]{6})$")
try:
    TARGETS = json.load(open(R + "/data/call_targets.json"))
except OSError:
    TARGETS = {}


def stamp():
    """of every header, every source and this script's parsing half"""
    h = hashlib.md5(open(os.path.abspath(__file__)).read().split("\ndef main")[0].encode())
    for p in sorted(glob.glob(R + "/Source/**/*.[hc]pp", recursive=True) + glob.glob(R + "/Source/*.h")):
        if "/lifted/" not in p:
            h.update(open(p, "rb").read())
    return h.hexdigest()


STAMP = os.environ.get("WIDEN_STAMP") or stamp()
os.environ["WIDEN_STAMP"] = STAMP
# getters the linker folded: one body, shared by unrelated classes
# fields that never hold a pointer, whatever a doubtful pairing of views says
PLAIN = re.compile(r"^(dw|bi)?([xywh][01]?|width|height|left|right|top|bottom|\w+_[xywh]|num_rows|row_count|count|\w*(width|height|_w|_h|[xy][01]?))(_?[0-9a-fA-F]{1,4})?$", re.I)
# places that hold coordinates or file offsets as well as pointers: left to hand-written native code
STOP = re.compile(r" blk_19c$|@E5E2Pick x$| 4A1C10/|^P0 4BEBD0/|^P3 5A1D30/|^P0 4BE950/|^P0 4BE980/|^G g_7740| hInstance_410$")
# native support code, written with its widths on purpose (matched_mem.h cuts guest addresses to 32 bits)
OURS = re.compile(r"Source/(matched_mem\.h|guest_ptr\.hpp|ptrint\.h|vtable\.h|host/|platform/|crt/this_cod_native\.hpp)")
# reasons that make a parameter a pointer for certain, so that what callers hand on to it is one too
SURE = re.compile(r"another declaration takes|it is cast to|a pointer is cast to|back from")
FOLDED = {a for a in ("47D9F0", "47DA00", "5C07A0", "48F970")}


def base(t):
    """the innermost type under pointers, references and arrays, and how many of them there are"""
    n = 0
    while True:
        c = t.get_canonical()
        if c.kind in (T.POINTER, T.LVALUEREFERENCE):
            t, n = c.get_pointee(), n + 1
        elif c.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY):
            t, n = c.element_type, n + 1
        else:
            return c, n


def lvl(t):
    """marks a parameter or result that is an int* and not an int: folded functions return either"""
    return "*" * base(t)[1]


def overridden(f):
    import ctypes
    lib = C.conf.lib
    p, n = ctypes.POINTER(C.Cursor)(), ctypes.c_uint()
    lib.clang_getOverriddenCursors.argtypes = [C.Cursor, ctypes.POINTER(ctypes.POINTER(C.Cursor)), ctypes.POINTER(ctypes.c_uint)]
    lib.clang_getOverriddenCursors(f, ctypes.byref(p), ctypes.byref(n))
    out = []
    for i in range(n.value):
        c = C.Cursor.from_buffer_copy(p[i])
        c._tu = f._tu
        out.append(c)
    if p:
        lib.clang_disposeOverriddenCursors(p)
    return out


def is_int(t):
    return t.get_canonical().kind in INTS


def is_ptr(t):
    return t.get_canonical().kind in (T.POINTER, T.CONSTANTARRAY, T.INCOMPLETEARRAY)


class Unit:
    def __init__(self):
        self.edges, self.seeds, self.sites, self.casts, self.views = set(), {}, {}, [], set()
        self.fields = {}

    def where(self, c):
        l = c.location
        return (os.path.relpath(l.file.name, R), l.offset, l.line) if l.file else ("?", 0, 0)

    def key(self, d):
        if d.kind == K.FIELD_DECL:
            return "F " + d.semantic_parent.get_usr() + " " + d.spelling
        if d.kind == K.PARM_DECL:
            p = d.semantic_parent
            if p.kind in FUNCS:
                for i, a in enumerate(p.get_arguments()):
                    if a == d:
                        return "P%d%s " % (i, lvl(a.type)) + self.func(p)
            return "V %s:%d" % self.where(d)[:2]
        if d.kind == K.VAR_DECL:
            if d.semantic_parent.kind in FUNCS or d.linkage == C.LinkageKind.NO_LINKAGE:
                return "V %s:%d" % self.where(d)[:2]
            return "G " + d.spelling
        return None

    def func(self, f):
        """functions with one address are one function"""
        n = len(list(f.get_arguments()))
        m = ADDR.search(f.spelling)
        if m and m[1] in FOLDED:      # one body the linker shares between unrelated classes
            return f.get_usr()
        if m:
            return "%s/%d" % (m[1], n)
        q = f.semantic_parent.spelling + "::" + f.spelling if f.semantic_parent and f.semantic_parent.kind != K.TRANSLATION_UNIT else f.spelling
        a = TARGETS.get("%s/%d" % (q, n))
        return "%s/%d" % (a[2:].upper().zfill(6), n) if a else f.get_usr()

    def site(self, key, d, ret=False):
        """remember where the declaration's type is written"""
        if not key:
            return
        t = d.result_type if ret else d.type
        b, _ = base(t)
        if b.kind in INTS:
            self.sites.setdefault(key, set()).add(self.where(d) + (ret,))

    def roots(self, e, out):
        """declarations whose value the integer expression e is; None stands for a pointer cast here"""
        k = e.kind
        ch = list(e.get_children())
        if k in (K.UNEXPOSED_EXPR, K.PAREN_EXPR):
            if ch:
                self.roots(ch[-1], out)
        elif k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
            d = e.referenced
            if d is not None and d.kind in (K.FIELD_DECL, K.VAR_DECL, K.PARM_DECL):
                out.append(self.key(d))
        elif k == K.CALL_EXPR:
            d = e.referenced
            if d is not None and d.kind in FUNCS:
                out.append("R%s " % lvl(d.result_type) + self.func(d))
        elif k in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_STATIC_CAST_EXPR):
            if ch and e.type.get_canonical().kind in INTS:
                s = self.strip(ch[-1])
                if is_ptr(s.type) or s.kind == K.CXX_THIS_EXPR:
                    out.append(None)
                else:
                    self.roots(ch[-1], out)
            elif ch and base(e.type)[1]:
                self.roots(ch[-1], out) if base(ch[-1].type)[0].kind in INTS and base(ch[-1].type)[1] else None
        elif k == K.BINARY_OPERATOR and len(ch) == 2:
            op = e.binary_operator.name if hasattr(e, "binary_operator") else ""
            if op == "Assign":
                self.roots(ch[0], out)
            elif op == "Comma":
                self.roots(ch[1], out)
            elif op in ("Add", "Sub", "And", "Or"):
                self.roots(ch[0], out)
                if op == "Add":
                    self.roots(ch[1], out)
        elif k == K.CONDITIONAL_OPERATOR and len(ch) == 3:
            self.roots(ch[1], out)
            self.roots(ch[2], out)
        elif k == K.ARRAY_SUBSCRIPT_EXPR and ch:
            self.roots(ch[0], out)
        elif k == K.UNARY_OPERATOR and ch:
            self.roots(ch[0], out)

    def strip(self, e):
        while e.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR):
            ch = list(e.get_children())
            if len(ch) != 1:
                break
            if not is_ptr(e.type) and is_ptr(ch[0].type):
                return ch[0]
            e = ch[0]
        return e

    def flow(self, dst, e, where):
        """the value of e goes to the declaration dst"""
        if not dst:
            return
        r = []
        self.roots(e, r)
        if is_ptr(e.type) and base(e.type)[0].kind in INTS:      # int*: both sides see the same ints
            x = self.strip(e)
            if x.kind == K.CSTYLE_CAST_EXPR and x.extent.start.file:
                self.casts.append((os.path.relpath(x.extent.start.file.name, R), x.extent.start.offset, (dst,)))
            else:
                for s in r:
                    if s:
                        self.edges.add((dst, s))
        for s in r:
            if s is None:
                self.seeds.setdefault(dst, "a pointer is cast to int at %s:%d" % (where[0], where[2]))
            elif s:
                self.edges.add((s, dst))
        # a parameter handed on as it is: what the callee takes for a pointer was one before the call
        x = self.strip(e)
        d = x.referenced if x.kind == K.DECL_REF_EXPR else None
        if d is not None and d.kind == K.PARM_DECL and dst[0] == "P" and d.type.get_canonical().kind in (T.INT, T.LONG):
            if not PLAIN.search(d.spelling) and not re.match(r"_?(fd|file|handle|hwnd|id)\w*$", d.spelling):
                self.edges.add(("<" + dst, self.key(d)))

    def record(self, t):
        t = t.get_canonical()
        if t.kind == T.POINTER:
            t = t.get_pointee().get_canonical()
            if t.kind == T.RECORD:
                return t.get_declaration()
        return None

    def layout(self, d):
        u = d.get_usr()
        if u in self.fields:
            return
        out = self.fields[u] = {}

        def add(rec, at):
            for f in rec.get_children():
                if f.kind == K.CXX_BASE_SPECIFIER:
                    b = f.type.get_canonical().get_declaration()
                    add(b, at)     # single inheritance: the base is first
                elif f.kind == K.FIELD_DECL:
                    o = f.get_field_offsetof()
                    if o < 0:
                        continue
                    n = f.type.get_canonical()
                    out.setdefault(at + o // 8, ("p" if n.kind == T.POINTER else "i" if n.kind in INTS else "c" if n.kind == T.CONSTANTARRAY and n.element_type.get_canonical().kind in (T.CHAR_S, T.UCHAR, T.CHAR_U) else "o",
                                                 self.key(f), f.type.get_size(), d.spelling))
        add(d.get_definition() or d, 0)

    def walk(self, c, fn):
        for x in c.get_children():
            k = x.kind
            if k in FUNCS:
                self.function(x)
                self.walk(x, x)
                continue
            if k in (K.FIELD_DECL, K.VAR_DECL):
                key = self.key(x)
                self.site(key, x)
                if k == K.VAR_DECL:
                    ch = [y for y in x.get_children() if y.kind.is_expression()]
                    if ch and base(x.type)[0].kind in INTS and x.type.get_canonical().kind not in (T.CONSTANTARRAY,):
                        self.flow(key, ch[-1], self.where(x))
            elif k == K.BINARY_OPERATOR or k == K.COMPOUND_ASSIGNMENT_OPERATOR:
                ch = list(x.get_children())
                if len(ch) == 2 and (k == K.COMPOUND_ASSIGNMENT_OPERATOR or x.binary_operator.name == "Assign") and base(ch[0].type)[0].kind in INTS:
                    l = []
                    self.roots(ch[0], l)
                    for d in l[:1]:
                        self.flow(d, ch[1], self.where(x))
            elif k == K.RETURN_STMT and fn is not None:
                ch = list(x.get_children())
                if ch and base(fn.result_type)[0].kind in INTS:
                    self.flow("R%s " % lvl(fn.result_type) + self.func(fn), ch[0], self.where(x))
            elif k == K.CALL_EXPR:
                d = x.referenced
                if d is not None and d.kind in FUNCS:
                    f = self.func(d)
                    ps = list(d.get_arguments())
                    for i, a in enumerate(x.get_arguments()):
                        if i < len(ps) and a is not None and base(ps[i].type)[0].kind in INTS:
                            self.flow("P%d%s " % (i, lvl(ps[i].type)) + f, a, self.where(x))
            elif k in (K.CSTYLE_CAST_EXPR, K.CXX_REINTERPRET_CAST_EXPR, K.CXX_FUNCTIONAL_CAST_EXPR):
                ch = [y for y in x.get_children() if y.kind.is_expression()]
                if ch:
                    s = self.strip(ch[-1])
                    st, dt = s.type, x.type
                    if dt.get_canonical().kind in INTS:
                        r = []
                        if is_ptr(st) or s.kind == K.CXX_THIS_EXPR:
                            r = [None]
                        else:
                            self.roots(ch[-1], r)
                        e = x.extent.start
                        if e.file:
                            self.casts.append((os.path.relpath(e.file.name, R), e.offset, tuple(r)))
                    elif is_ptr(dt) and is_int(st):
                        r = []
                        self.roots(s, r)
                        for d in r[:1]:
                            if d:
                                w = self.where(x)
                                self.seeds.setdefault(d, "it is cast to %s at %s:%d" % (dt.spelling, w[0], w[2]))
                    a, b = self.record(st), self.record(dt)
                    if a is not None and b is not None and a != b:
                        self.layout(a)
                        self.layout(b)
                        self.views.add((a.get_usr(), b.get_usr()))
            self.walk(x, fn)

    def function(self, f):
        k = self.func(f)
        self.site("R%s " % lvl(f.result_type) + k, f, True)
        shared = re.match(r"[0-9A-Fa-f]{6}/", k)      # another view of this address may spell a pointer as int
        if shared and f.result_type.get_canonical().kind == T.POINTER:
            self.seeds.setdefault("R " + k, "another declaration returns a pointer at %s:%d" % self.where(f)[::2])
        for i, a in enumerate(f.get_arguments()):
            self.site("P%d%s " % (i, lvl(a.type)) + k, a)
            if shared and a.type.get_canonical().kind == T.POINTER:
                self.seeds.setdefault("P%d " % i + k, "another declaration takes a pointer at %s:%d" % self.where(a)[::2])
        if f.kind == K.CXX_METHOD and f.is_virtual_method():
            n = len(list(f.get_arguments()))
            for o in overridden(f):
                q = self.func(o)
                for p in ["R%s " % lvl(f.result_type)] + ["P%d%s " % (i, lvl(a.type)) for i, a in enumerate(f.get_arguments())]:
                    self.edges |= {(p + k, p + q), (p + q, p + k)}


def unit(a):
    """parse one file, or take the result kept from the last run when nothing it could depend on has changed"""
    f, mode = a
    name = R + "/build/matched/widen_cache/" + hashlib.md5((f + repr(mode) + STAMP).encode()).hexdigest()
    try:
        return pickle.load(open(name, "rb"))
    except (OSError, EOFError):
        pass
    r = parse(f, mode)
    pickle.dump(r, open(name, "wb"))
    return r


def parse(f, mode):
    try:
        tu = C.Index.create().parse(R + "/" + f, args=["-x", "c++", "-std=c++98", "-w", "-fms-extensions", "-ferror-limit=0"] + mode + INC)
    except C.TranslationUnitLoadError:
        return f, mode, 1, None
    u = Unit()
    for c in tu.cursor.get_children():
        if c.location.file and os.path.abspath(c.location.file.name).startswith(R + "/Source/"):
            class One:
                def get_children(self, c=c):
                    return [c]
            u.walk(One(), None)
    return f, mode, sum(d.severity >= 3 for d in tu.diagnostics), (u.edges, u.seeds, u.sites, u.casts, u.views, u.fields)


def main():
    files = sorted(os.path.relpath(p, R) for d in "ui game gfx sim app crt engine-late".split() for p in glob.glob(R + "/Source/%s/**/*.cpp" % d, recursive=True))
    edges, seeds, sites, casts, views = collections.defaultdict(set), {}, {}, collections.defaultdict(set), collections.Counter()
    fields, errs = {}, collections.Counter()
    cache = R + "/build/matched/widen_cache"
    if not os.path.exists(cache + "/" + STAMP):
        shutil.rmtree(cache, True)
        os.makedirs(cache)
        open(cache + "/" + STAMP, "w").close()
    with Pool(8) as p:
        for f, mode, e, r in p.imap_unordered(unit, [(f, m) for m in MODES for f in files], chunksize=2):
            tag = "native" if "-DMATCHED_NATIVE" in mode else "vc6"
            errs[tag] += e > 0
            if not r:
                continue
            for a, b in r[0]:
                edges[a].add(b)
            for k, v in r[1].items():
                seeds.setdefault(k, v)
            for k, v in r[2].items():
                sites.setdefault(k, set()).update(v)
            for a, b, c in r[3]:
                casts[a, b].update(c)
            if tag == "vc6":
                views.update(r[4])
                fields.update(r[5])
    # two views of one object: the same place holds the same thing
    # (only when the two mostly agree; a pointer opposite an int makes that int wide but goes no further)
    local = {}
    odd = []
    for a, b in views:
        x, y = fields.get(a, {}), fields.get(b, {})
        both = [o for o in set(x) & set(y) if x[o][0] in "pi" and y[o][0] in "pi"]
        differ = sum(x[o][0] != y[o][0] for o in both)
        if differ > 2 and differ * 5 > len(both) or differ and len(both) < 3:
            odd.append((a, b, differ, len(both)))
            continue
        for o in both:
            (ka, na, _, ca), (kb, nb, _, cb) = x[o], y[o]
            if PLAIN.search(na.split()[-1]) or PLAIN.search(nb.split()[-1]):
                continue
            if ka == "i" and kb == "i":
                edges[na].add(nb)
                edges[nb].add(na)
            elif ka == "p" and kb == "i":
                local.setdefault(nb, "%s has a pointer at +%x" % (ca, o))
            elif kb == "p" and ka == "i":
                local.setdefault(na, "%s has a pointer at +%x" % (cb, o))
    for d in (seeds, local):
        for k in [k for k in d if STOP.search(k)]:
            del d[k]
    wide, todo, back = dict(seeds), list(seeds), set()
    while todo:
        k = todo.pop()
        for n in edges.get(k, ()) if not SURE.match(wide[k]) else edges.get(k, set()) | edges.get("<" + k, set()):
            if (k in back or n in edges.get("<" + k, ()) and n not in edges.get(k, ())) and (n[0] in "FG" or "*" in n.split()[0]):
                continue      # what is only inferred backwards stays with parameters and locals
            if n not in wide and not STOP.search(n) and not (n[0] == "F" and PLAIN.search(n.split()[-1])):
                if k in back or n in edges.get("<" + k, ()) and n not in edges.get(k, ()):
                    back.add(n)
                wide[n] = ("back from " if n in edges.get("<" + k, ()) and n not in edges.get(k, ()) else "from ") + k
                todo.append(n)
    for k, v in local.items():
        wide.setdefault(k, v)
    edit, skipped = {}, collections.Counter()
    texts = {}

    def text(f):
        if f not in texts:
            texts[f] = open(R + "/" + f, "rb").read()
        return texts[f]

    def token(k, f, off, ret):
        """where the declaration at off writes its type: (offset, length, new name), or None with what is there"""
        t = text(f)
        # the type is written before the name: back to the start of this declarator's declaration
        param = not ret and (k[0] == "P" or t[t.rfind(b"\n", 0, off):off].count(b"(") > t[t.rfind(b"\n", 0, off):off].count(b")"))
        i = max(t.rfind(c, 0, off) for c in ((b";", b"{", b"}", b"(", b",", b")", b"\n") if param else (b";", b"{", b"}", b"(", b")", b"\n")))
        m = re.search(rb"\b(unsigned int|unsigned|int)\b(?! long| char| short)", t[i + 1:off])
        return (i + 1 + m.start(), m.end() - m.start(), b"PTRINT" if m[1] == b"int" else b"UPTRINT") if m else (None, t[i + 1:off])
    # names declared in one statement share their type
    at, share = {}, collections.defaultdict(set)
    for k, v in sites.items():
        if k.startswith("V ") and k not in wide:
            pass
        for f, off, line, ret in v:
            if f.startswith("Source/"):
                m = at[k, f, off, ret] = token(k, f, off, ret)
                if m[0] is not None:
                    share[f, m[0]].add(k)
    for v in share.values():
        for a in v:
            edges[a] |= v - {a}
    todo = list(wide)
    while todo:
        k = todo.pop()
        for n in edges.get(k, ()) if not SURE.match(wide[k]) else edges.get(k, set()) | edges.get("<" + k, set()):
            if (k in back or n in edges.get("<" + k, ()) and n not in edges.get(k, ())) and (n[0] in "FG" or "*" in n.split()[0]):
                continue      # what is only inferred backwards stays with parameters and locals
            if n not in wide and not STOP.search(n) and not (n[0] == "F" and PLAIN.search(n.split()[-1])):
                if k in back or n in edges.get("<" + k, ()) and n not in edges.get(k, ()):
                    back.add(n)
                wide[n] = ("back from " if n in edges.get("<" + k, ()) and n not in edges.get(k, ()) else "from ") + k
                todo.append(n)
    for k in [k for k in wide if re.match(r"(R|P\d+)\** c:@F@(abs|labs|atoi|rand|srand|str\w+|mem\w+|\w*printf)$", k)]:
        del wide[k]                      # the C library keeps its types
    if "--why" in sys.argv:
        for k in wide:
            if sys.argv[-1] in k:
                n = k
                while n:
                    print("  " + n, "<-", wide[n])
                    n = wide[n].partition("from ")[2] if re.match("(back )?from ", wide[n]) else None
                print()
        return
    for k in wide:
        for f, off, line, ret in sites.get(k, ()):
            if not f.startswith("Source/") or OURS.match(f):
                continue
            m = at[k, f, off, ret]
            if m[0] is not None:
                edit[f, m[0]] = m[1:]
            elif b"PTRINT" not in m[1]:
                skipped[m[1].decode("latin1").strip()[:40]] += 1
    ncast = 0
    for (f, off), r in casts.items():
        if f.startswith("Source/") and not OURS.match(f) and any(x is None or x in wide for x in r):
            m = re.match(rb"\((int|unsigned int|unsigned)(?= *\**\))", text(f)[off:off + 16])
            if m:
                edit[f, off + 1] = (len(m[1]), b"PTRINT" if m[1] == b"int" else b"UPTRINT")
                ncast += 1
    kinds = collections.Counter(k[0] for k in wide)
    print("files with parse errors: %s of %d" % (dict(errs), len(files)))
    print("ints that carry pointers: %d fields, %d parameters, %d results, %d globals, %d locals" % tuple(kinds[x] for x in "FPRGV"))
    print("edits: %d in %d files, %d of them casts; declarations not understood: %d %s"
          % (len(edit), len({f for f, _ in edit}), ncast, sum(skipped.values()), skipped.most_common(6)))
    json.dump({"wide": wide, "edits": sorted((f, o, n, v.decode()) for (f, o), (n, v) in edit.items())}, open(R + "/build/matched/widen.json", "w"), indent=0)
    if "--apply" in sys.argv:
        by = collections.defaultdict(list)
        for (f, o), (n, v) in edit.items():
            by[f].append((o, n, v))
        for f, l in by.items():
            t = text(f)
            for o, n, v in sorted(l, reverse=True):
                t = t[:o] + v + t[o + n:]
            if b'"ptrint.h"' not in t:
                i = t.find(b"#include")
                p = t.find(b"#pragma once")
                i = t.find(b"\n", p) + 1 if p >= 0 else i if i >= 0 else 0
                t = t[:i] + b'#include "ptrint.h"\n' + t[i:]
            open(R + "/" + f, "wb").write(t)
        print("applied")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Bind undefined view names to real bodies for the native build. Run by build_matched.sh.

Matched files name a function through whatever class they saw it with, so many calls link to
nothing although the body at that address (the _ADDR suffix) is compiled elsewhere. For each
one this writes a forwarding function in LLVM IR, converting arguments and result between the
two signatures the way VC6's stack would: a char passed as int is narrowed, float bits passed
as int become a float. What cannot be bound becomes a stub that says its name when first
called and returns 0.

Inputs: B/*.o and the IR signatures B/*.ll (build_matched.sh writes both).
Outputs: B/matched_bind.ll, B/bind.json (every decision), B/abi.txt (see abi_report),
B/stubs.txt (what is left and why).
"""
import argparse, collections, ctypes, glob, json, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = os.path.join(ROOT, "build", "matched")
sys.path.insert(0, os.path.join(ROOT, "Scripts"))
from stub_map import demangle, split_name  # noqa: E402
import match  # noqa: E402
import native_data  # noqa: E402

WINSOCK = ("gethostbyname",)   # the game means the Windows one
GENERATED = ("matched_globals", "matched_stubs", "matched_bind", "matched_guest_sync", "va_", "probe")
ATTR = re.compile(r"\b(noundef|nonnull|noalias|nocapture|returned|readonly|nest|inreg|align \d+|"
                  r"dereferenceable(_or_null)?\(\d+\))")
RANK = {"ptr": 5, "double": 4, "float": 4, "i64": 3, "i32": 2, "i16": 1, "i8": 1, "i1": 1, "void": 0}


def split_args(s):
    out, depth, cur = [], 0, ""
    for c in s:
        depth += c in "([{<"
        depth -= c in ")]}>"
        if c == "," and not depth:
            out.append(cur)
            cur = ""
        else:
            cur += c
    return [a.strip() for a in out + [cur] if a.strip()]


def parse_type(s):
    """'i8 noundef signext %0' -> ('i8', 'signext')"""
    s = ATTR.sub("", s)
    ext = next((e for e in ("signext", "zeroext") if e in s), "")
    s = re.sub(r"%\d+$|signext|zeroext", "", s.strip())
    return " ".join(s.split()), ext


def read_ll(path):
    """(symbol -> (defined, return, params, variadic, {called symbols}), global -> type) for one file"""
    sigs, cur, types, data = {}, None, {}, {}

    def spelled(s, depth=0):
        """named struct types written out, so that two views of one layout compare equal"""
        return s if depth > 8 else re.sub(r'%("[^"]+"|[A-Za-z_][\w.$:]*)',
                                          lambda m: spelled(types.get(m.group(1), m.group(0)), depth + 1), s)

    for line in open(path):
        m = re.match(r'%("[^"]+"|[\w.$:]+) = type (.*)$', line)
        if m:
            types[m.group(1)] = m.group(2)
            continue
        m = re.match(r'@("[^"]+"|[\w.$]+) = external (?:dso_local |local_unnamed_addr |unnamed_addr )*(?:global|constant) (.*), align', line)
        if m:
            data[m.group(1).strip('"')] = spelled(m.group(2))
            continue
        if cur and "@" in line:
            sigs[cur][4].update(m.strip('"') for m in re.findall(r'@("[^"]+"|[\w.$]+)', line))
        if line.startswith("}"):
            cur = None
        m = re.match(r'(define|declare) (.*?)@("[^"]+"|[\w.$]+)\((.*)$', line)
        if not m:
            continue
        kind, ret, name, rest = m.groups()
        depth, end = 1, 0
        for end, c in enumerate(rest):
            depth += (c == "(") - (c == ")")
            if not depth:
                break
        args = split_args(rest[:end])
        ret = re.sub(r"\b(linkonce_odr|weak_odr|internal|dso_local|hidden|local_unnamed_addr|unnamed_addr|"
                     r"available_externally|private|weak|linkonce|extern_weak|dllimport|x86_\w+cc)\b", "", ret)
        name = name.strip('"')
        name = name[3:] if name.startswith("\\01") else name
        internal = " internal " in line
        sigs[name] = (kind == "define" and not internal, parse_type(spelled(ret)), [parse_type(spelled(a)) for a in args if a != "..."],
                      "..." in args, set())
        if kind == "define":
            cur = name
    return sigs, data


def words(t):
    """a parameter as VC6 stack words, or None when that is not known"""
    m = re.fullmatch(r"\[(\d+) x float\]", t)
    if m:
        return int(m.group(1))
    return 1 if t in ("ptr", "float", "i64", "i32", "i16", "i8", "i1") else None


class Fn:
    """text of one forwarding function"""
    def __init__(self):
        self.lines, self.n = [], 0

    def emit(self, text):
        self.n += 1
        self.lines.append("  %%t%d = %s" % (self.n, text))
        return "%%t%d" % self.n

    def convert(self, v, src, sext, dst, dext, ret=False):
        """one word from src to dst; None when the types cannot carry it"""
        if src == dst:
            if src in ("i8", "i16") and sext != dext:
                return v   # same register bits: the callee's own extension is applied by the backend
            return v
        ints = {"i1": 1, "i8": 8, "i16": 16, "i32": 32, "i64": 64}
        if src in ints and dst in ints:
            if ints[src] > ints[dst]:
                return self.emit("trunc %s %s to %s" % (src, v, dst))
            return self.emit("%s %s %s to %s" % ("zext" if sext == "zeroext" or src == "i1" else "sext", src, v, dst))
        if src == "ptr" and dst in ints:
            return self.emit("ptrtoint ptr %s to %s" % (v, dst))
        if src in ints and dst == "ptr":
            return self.emit("inttoptr i64 %s to ptr" % self.convert(v, src, sext, "i64", ""))
        if ret and {src, dst} == {"float", "double"}:   # both come back in st(0)
            return self.emit("%s %s %s to %s" % ("fpext" if src == "float" else "fptrunc", src, v, dst))
        if not ret and src == "float" and dst in ints:
            return self.convert(self.emit("bitcast float %s to i32" % v), "i32", "", dst, dext)
        if not ret and src in ints and dst == "float":
            return self.emit("bitcast i32 %s to float" % self.convert(v, src, sext, "i32", ""))
        return None


def q(name):
    return '@"%s"' % name


def plain(t):
    return (t[0] + " " + t[1]).strip()


def forward(name, view, body_name, body, xtor=False, method=False, member=False):
    """(IR text, None) or (None, reason). xtor: name is a constructor or destructor; arm64 macOS
    has those return `this`, which the body may not"""
    (_, vret, vargs, vvar, _), (_, bret, bargs, bvar, _) = view, body
    if vvar and not bvar:
        return None, "variadic"
    f, vals = Fn(), []
    if bvar:
        # the body reads its variable arguments from where a variadic call puts them
        k = len(bargs)
        if [x[0] for x in vargs[:k]] != [x[0] for x in bargs] or (vvar and len(vargs) != k):
            return None, "variadic"
        ret = (bret[1] + " " + bret[0]).strip()
        passed = ["%s %%a%d" % (plain(x), i) for i, x in enumerate(vargs[:k])]
        for i, x in enumerate(vargs[k:], k):
            if x[0] in ("i1", "i8", "i16"):
                passed.append("i32 " + f.convert("%%a%d" % i, x[0], x[1], "i32", ""))
            elif x[0] == "float":
                passed.append("double " + f.emit("fpext float %%a%d to double" % i))
            else:
                passed.append("%s %%a%d" % (x[0], i))
        if (vret[0], bret[0]) != ("void", "void") and vret[0] != bret[0]:
            return None, "result %s for %s" % (bret[0], vret[0])
        call = "%scall %s (%s, ...) %s(%s%s)" % ("musttail " if vvar else "", ret, ", ".join(x[0] for x in bargs), q(body_name),
                                                 ", ".join(passed), ", ..." if vvar else "")
        f.lines += ["  " + call, "  ret void"] if bret[0] == "void" else ["  %%r = %s" % call, "  ret %s %%r" % bret[0]]
        return "\n".join(["define %s %s(%s%s) {" % (ret, q(name), ", ".join("%s %%a%d" % (plain(x), i) for i, x in enumerate(vargs)),
                                                   ", ..." if vvar else "")] + f.lines + ["}"]), None
    if method and [a[0] for a in vargs[1:]] == [a[0] for a in bargs]:   # the body is a free function: it never reads `this`
        vals = ["%%a%d" % (i + 1) for i in range(len(bargs))]
    elif [a[0] for a in vargs] == [a[0] for a in bargs]:
        vals = ["%%a%d" % i for i in range(len(vargs))]
    else:
        vw, bw = [words(a[0]) for a in vargs], [words(a[0]) for a in bargs]
        if None in vw or None in bw:
            return None, "struct or 8-byte argument"
        # a method whose body is static or free: the body never reads `this`
        skip = member and sum(vw) == sum(bw) + 1 and vargs[0][0] == "ptr"
        if sum(vw) - skip != sum(bw):
            return None, "argument count %d for %d" % (sum(vw), sum(bw))
        flat = []
        for i, (t, w) in enumerate(zip(vargs, vw)):
            if skip and i == 0:
                continue
            if t[0].startswith("["):
                flat += [(f.emit("extractvalue %s %%a%d, %d" % (t[0], i, k)), "float", "") for k in range(w)]
            else:
                flat.append(("%%a%d" % i, t[0], t[1]))
        for t, w in zip(bargs, bw):
            if t[0].startswith("["):
                agg = "undef"
                for k in range(w):
                    v = f.convert(*flat.pop(0), "float", "")
                    if v is None:
                        return None, "argument types"
                    agg = f.emit("insertvalue %s %s, float %s, %d" % (t[0], agg, v, k))
                vals.append(agg)
            else:
                v = f.convert(*flat.pop(0), *t)
                if v is None:
                    return None, "argument types"
                vals.append(v)
    call = "call %s %s(%s)" % (bret[1] + " " + bret[0] if bret[1] else bret[0], q(body_name),
                               ", ".join("%s %s" % (plain(a), v) for a, v in zip(bargs, vals)))
    if xtor and vret[0] == "ptr":
        f.lines += ["  " + (call if bret[0] == "void" else "%%unused = %s" % call), "  ret ptr %a0"]
    elif bret[0] == "void" or vret[0] == "void":
        f.lines.append("  " + call)
        f.lines.append("  ret void" if vret[0] == "void" else "  ret %s zeroinitializer" % vret[0])
    else:
        r = f.convert(f.emit(call), bret[0], bret[1], vret[0], vret[1], ret=True)
        if r is None:
            return None, "result %s for %s" % (bret[0], vret[0])
        f.lines.append("  ret %s %s" % (vret[0], r))
    head = "define %s %s(%s) {" % ((vret[1] + " " + vret[0]).strip(), q(name),
                                   ", ".join("%s %%a%d" % (plain(a), i) for i, a in enumerate(vargs)))
    return "\n".join([head] + f.lines + ["}"]), None


def class_vtables(exe, named):
    """class -> address of its vtable in the exe: the table its constructor or destructor stores, the
    `// vtable 0x...` comment above the class, or the address in its name"""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    word = lambda va: int.from_bytes(exe.get_data(va - 0x400000, 4), "little")

    def table(va):
        return 0x61C000 <= va < 0x64D000 and 0x401000 <= word(va) < 0x61C000

    def stored(fn, first):
        """the table fn stores at `this`: its first (destructor) or last (constructor) such store"""
        this, slot, found = {"ecx"}, set(), []
        for i in md.disasm(exe.get_data(fn - 0x400000, 0x1000), fn):
            ops = [o.strip() for o in i.op_str.split(",")]
            if i.mnemonic == "ret":
                break
            if i.mnemonic == "call":
                this -= {"eax", "ecx", "edx"}
            if i.mnemonic != "mov" or len(ops) != 2:
                continue
            dst, src = ops
            m = re.fullmatch(r"dword ptr \[(\w+)\]", dst)
            if m and m.group(1) in this and src.startswith("0x") and table(int(src, 16)):
                found.append(int(src, 16))
            elif src in this or src in slot:
                (slot if "[" in dst else this).add(dst)
            else:
                this.discard(dst)
        return (found[0] if first else found[-1]) if found else None

    out = {}
    for va, (cls, kind, _, _) in match.xtor_markers().items():
        t = stored(va, kind == "1")
        if t:
            out.setdefault(cls, t)
    for s, va in named.items():
        cls = s.rpartition("/")[0].rpartition("::")
        t = cls[0] not in out and stored(va, cls[2].startswith("~"))
        if t:
            out[cls[0]] = t
    for p in glob.glob(ROOT + "/Source/**/*.?pp", recursive=True):
        if "/lifted/" not in p:
            for m in re.finditer(r"^// vtable 0x([0-9A-F]{6})\b[^\n]*\n(?:(?://|#)[^\n]*\n|\n)*(?:class|struct) (\w+)[^;{]*\{",
                                 open(p, encoding="latin1").read(), re.M):
                if table(int(m.group(1), 16)):
                    out.setdefault(m.group(2), int(m.group(1), 16))   # what the constructor stores is surer: a comment may name the base
    return out, table


def abi_report(sigs, dem):
    """calls that already link, but where caller and body disagree about pointers or floats"""
    kind = lambda t: t if t in ("ptr", "i64", "float", "double") else "int"
    out = []
    for s, per in sigs.items():
        defs = [(f, g) for f, g in per.items() if g[0]]
        if not defs:
            continue
        ret = defs[0][1][1][0]
        for f, g in per.items():
            r = g[1][0]
            if not g[0] and "void" not in (r, ret) and kind(r) != kind(ret):
                out.append("%-6s for %-6s %s  (%s, body in %s)" % (r, ret, dem[s], f, defs[0][0]))
    return sorted(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--quiet-stubs", action="store_true", help="stubs do not report themselves")
    ap.add_argument("--exe", default=os.environ.get("AOE_BIN") or ROOT + "/reference/AOE2.EXE")
    args = ap.parse_args()

    objs = [o for o in sorted(glob.glob(B + "/*.o"))
            if not os.path.basename(o).startswith(GENERATED)]
    users, defined = collections.defaultdict(set), collections.defaultdict(set)
    native = set()
    out = subprocess.run(["nm", "-gA"] + objs, capture_output=True, text=True).stdout
    for line in out.splitlines():
        path, _, rest = line.partition(": ")
        p = rest.split()
        f = os.path.basename(path)[:-2]
        s = p[-1][1:]
        if p[-2] == "U":
            users[s].add(f)
            if f.startswith(("matched_crt", "matched_files", "matched_win32", "platform_")) and not s.startswith("g_"):
                native.add(s)
        else:
            defined[s].add(f)
    allow = {w[1:] for l in open(ROOT + "/Scripts/host_symbols.txt") if not l.startswith("#") for w in l.split()}
    allow |= native
    need = sorted(s for s in users if s not in defined and s not in allow and not s.startswith("g_matched_"))

    sigs = collections.defaultdict(dict)   # symbol -> file -> signature
    data = collections.defaultdict(collections.Counter)   # global -> its declared types
    for p in glob.glob(B + "/*.ll"):
        f = os.path.basename(p)[:-3]
        if not f.startswith(GENERATED):
            fs, fd = read_ll(p)
            for s, g in fs.items():
                sigs[s][f] = g
            for s, t in fd.items():
                data[s][t] += 1
    # the most telling declaration: a type of known size, then the most common
    wanted = {s: max(data[s], key=lambda t: (not t.startswith("[0 x"), "ptr" in t, data[s][t], t))
              for s in need if s in data and not s.startswith(("_ZTV", "_ZTI"))}
    cxx = [s for s in need if s.startswith(("_ZTV", "_ZTI")) and "__cxxabiv1" not in s]
    need = [s for s in need if s not in wanted and s not in cxx]
    imports = {s[6:-7] for s in wanted if s.startswith("g_iat_")}
    need = sorted(set(need) | {i for i in imports if i not in defined and i not in allow})
    dem = demangle(["_" + s for s in set(need) | set(defined)])
    dem = {k[1:]: v for k, v in dem.items()}
    for s in sigs:
        dem.setdefault(s, s)

    fmap = json.load(open(ROOT + "/data/function_map.json"))
    owner = {int(r["address"], 16): r["file"].replace("/", "_")[:-4] for r in fmap if r.get("file")}
    by_addr = collections.defaultdict(list)
    # names without an address: where the original's calls to them go (check_calls.py --targets)
    path = ROOT + "/data/call_targets.json"
    targets = {k: int(v, 16) for k, v in json.load(open(path)).items()} if os.path.exists(path) else {}
    marked = {(c, k): va for va, (c, k, _, n) in match.xtor_markers().items() if n == 1}
    # constructors only WIP functions call have no known target: `Name(...);  // 0xADDR` on the declaration gives it
    said = {}
    for p in glob.glob(ROOT + "/Source/**/*.?pp", recursive=True):
        if "/lifted/" not in p:
            for m in re.finditer(r"^(?:.*\b(?:class|struct) \w+ ?\{)?(?: *public:)? +(~?(\w+))\(([^(){};]*)\);[^\n]*?// 0x([0-9A-F]{6})\b",
                                 open(p, encoding="latin1").read(), re.M):
                n = len(split_args(m[3])) if m[3] not in ("", "void") else 0
                said["%s::%s/%d" % (m[2], m[1], n)] = int(m[4], 16)

    def is_xtor(s):
        cls, _, meth = dem[s].partition("(")[0].rpartition("::")
        return bool(cls) and meth.lstrip("~") == cls.rpartition("::")[2]

    def method_addr(s, xtor=False):
        """the address a name stands for; xtor: also for the constructor or destructor with a marked body"""
        qual, _, args = dem[s].partition("(")
        a = split_name(qual.rpartition("::")[2])[2]
        if not targets or (a and not is_xtor(s)):
            return a
        cls, _, meth = qual.rpartition("::")
        if xtor and is_xtor(s):
            return marked.get((cls, "1" if meth[0] == "~" else "0")) or a
        args = args.rpartition(")")[0]
        n = len(split_args(args)) if args != "void" else 0
        # a constructor or destructor goes where the original's calls go; the address in its class's
        # name is only one of the two
        kind = "".join("p" if x.endswith(("*", "&")) else "f" if x in ("float", "double") else "i"
                       for x in split_args(args)) if n else ""
        return targets.get("%s/%d" % (qual, n)) or targets.get("%s/%d:%s" % (qual, n, kind)) or a or (is_xtor(s) and said.get("%s/%d" % (qual, n))) or (not dem[s].startswith("operator") and "(" not in dem[s] and targets.get(s + "/c")) or None
    for s, files in defined.items():
        a = method_addr(s, True)
        if a:
            by_addr[a].append((s, files))

    import pefile
    exe = pefile.PE(args.exe, fast_load=True)
    text, result = [], {}
    needset = set(need)
    # one address serving classes whose fields differ natively: view -> body class (host/matched_folded.cpp)
    folded = {(v, int(a, 16)): "Fold_%s_%s" % (c, a) for a, d in
              json.load(open(ROOT + "/data/folded.json")).items() for c, vs in d.items() for v in vs}
    for s in need:
        views = sigs.get(s, {})
        view = max(views.values(), key=lambda g: RANK.get(g[1][0], 3)) if views else None
        a, why, body = method_addr(s), "no address in the name", None
        if not a:
            m = re.search(r"_([0-9A-F]{6})_(?:\w{1,4}|alias)$|_([0-9A-F]{6})v$", dem[s].partition("(")[0])   # Hook_4378C0_V: one more view of 0x4378C0
            a = int(m.group(1) or m.group(2), 16) if m else None
        if a and exe.get_data(a - 0x400000, 1) in (b"\xc3", b"\xc2"):   # the original only returns: whatever it is given
            _, ret, vargs, var, _ = view or (0, ("void", ""), [], False, 0)
            text.append("define %s %s(%s) {\n  ret %s\n}" % (
                (ret[1] + " " + ret[0]).strip(), q(s), ", ".join([plain(t) for t in vargs] + (["..."] if var else [])),
                "void" if ret[0] == "void" else ret[0] + " zeroinitializer"))
            result[s] = {"name": dem[s], "users": sorted(users[s]), "body": "(empty in the original)", "why": None, "symbol": None, "pointer_as_int": False}
            continue
        if view is None:
            why = "no signature"
        elif a:
            cand = [(d, f) for d, fs in by_addr[a] for f in fs if sigs.get(d, {}).get(f, (0,))[0]]
            own = [c for c in cand if c[1] == owner.get(a) and not dem[c[0]].startswith("Fold_")]
            fold = folded.get((dem[s].partition("::")[0], a))
            if fold:
                own = [c for c in cand if dem[c[0]].startswith(fold + "::")]
            why = "no compiled body"
            # clang's D0 also frees the object; the exe has that function at an address of its own
            for d, f in sorted(own or cand, key=lambda c: c[0].endswith("D0Ev") and not s.endswith("D0Ev")):
                g = sigs[d][f]
                # a body that itself calls an unbound name for this address is a forwarder
                if any(c in needset and method_addr(c) == a for c in g[4]):
                    why = "body forwards to an unbound name"
                    continue
                ir, why = forward(s, view, d, g, is_xtor(s), "::" in dem[s].partition("(")[0] and "::" not in dem[d].partition("(")[0],
                                  "::" in dem[s].partition("(")[0])
                if ir:
                    body = d
                    text.append(ir)
                    break
        result[s] = {"name": dem[s], "users": sorted(users[s]), "body": dem[body] if body else None,
                     "why": None if body else why}
        if body:
            va, ba = [t[0] for t in view[2]], [t[0] for t in sigs[body][f][2]]
            result[s]["pointer_as_int"] = (len(va) == len(ba) and any({x, y} in ({"ptr", "i32"},) for x, y in zip(va, ba))) \
                or {view[1][0], sigs[body][f][1][0]} == {"ptr", "i32"}
            result[s]["symbol"] = body

    unbound = set()   # functions only a table points at, with no native body: a stub that reports itself

    def func_at(va):
        c = [(f != owner.get(va), d.endswith("D0Ev"), d) for d, fs in by_addr.get(va, ()) for f in fs if sigs.get(d, {}).get(f, (0,))[0]]
        if c:
            return min(c)[2]
        unbound.add(va)
        return "native_unbound_%06X" % va

    globs = native_data.Data(args.exe, wanted, func_at)
    vts, table = class_vtables(exe, {k: v for k, v in targets.items() if (lambda c: c[2].lstrip("~") == c[0])(k.rpartition("/")[0].rpartition("::"))})
    unknown = []
    for s in cxx:
        cls = re.sub(r"^_ZT[VI]\d+", "", s)
        m = re.search(r"(?:^|_)vt([0-9A-F]{6})", cls)
        va = vts.get(cls) or (m and table(int(m.group(1), 16)) and int(m.group(1), 16))
        if s.startswith("_ZTV") and va:
            globs.cxx_vtable(s, va)
        else:
            globs.out.append('@"%s" = constant [64 x ptr] zeroinitializer, align 16' % s)
            unknown += [cls] if s.startswith("_ZTV") else []
    data_ir = globs.finish()
    bodies = {result[s]["symbol"] for s in need if result[s]["body"] and result[s]["symbol"]} | {f for f in globs.funcs if not f.startswith("native_unbound_")}
    stubs = [s for s in need if not result[s]["body"]]
    # a stub named like a function of the system hides it, and answers 0 (acos did)
    system = [s for s in stubs if re.fullmatch(r"[a-z_][a-z0-9_]*", s) and s not in WINSOCK and hasattr(ctypes.CDLL(None), s)]
    if system:
        sys.exit("native_bind.py: system functions that would become stubs: %s (Scripts/host_symbols.txt)" % " ".join(system))
    decl = ['declare i32 @"%s"()' % i for i in sorted(imports) if i not in need]
    for d in sorted(bodies):
        g = next(g for g in sigs[d].values() if g[0])
        decl.append("declare %s %s(%s)" % ((g[1][1] + " " + g[1][0]).strip(), q(d), ", ".join([plain(x) for x in g[2]] + ["..."] * g[3])))
    for i, s in enumerate(stubs):
        g = sigs.get(s) and max(sigs[s].values(), key=lambda g: RANK.get(g[1][0], 3))
        ret = g[1][0] if g else "i32"
        n = dem[s].encode() + b"\0"
        text.append("@stub_name_%d = private constant [%d x i8] c\"%s\"\n@stub_hit_%d = private global i32 0\n"
                    "define weak %s %s(%s) {" % (
                        i, len(n), "".join("\\%02x" % c if c in (34, 92, 0) else chr(c) for c in n), i, ret, q(s),
                        ", ".join([plain(x) for x in g[2]] + ["..."] * g[3]) if g else ""))
        if not args.quiet_stubs:
            text.append("  call void @NativeStub(ptr @stub_name_%d, ptr @stub_hit_%d)" % (i, i))
        text.append("  ret void\n}" if ret == "void" else "  ret %s zeroinitializer\n}" % ret)
    for va in sorted(unbound):
        n = "0x%06X (through a table)" % va
        text.append('@unbound_name_%X = private constant [%d x i8] c"%s\\00"\n@unbound_hit_%X = private global i32 0\n'
                    'define weak i64 @native_unbound_%06X() {\n  call void @NativeStub(ptr @unbound_name_%X, ptr @unbound_hit_%X)\n  ret i64 0\n}'
                    % (va, len(n) + 1, n, va, va, va, va))
    with open(B + "/matched_bind.ll", "w") as f:
        f.write("; Generated by Scripts/native_bind.py\n" + "\n".join(decl)
                + "\ndeclare void @NativeStub(ptr, ptr)\n"
                "; the globals below need no copying from the image\ndefine weak void @SyncGuestGlobals() {\n  ret void\n}\n\n" + data_ir + "\n\n" + "\n\n".join(text) + "\n")
    json.dump(result, open(B + "/bind.json", "w"), indent=1, sort_keys=True)
    rep = abi_report(sigs, dem)
    open(B + "/abi.txt", "w").write("\n".join(rep) + "\n")

    with open(B + "/stubs.txt", "w") as f:
        for s in sorted(stubs, key=lambda s: (result[s]["why"], dem[s])):
            f.write("%-34s %s  (%s)\n" % (result[s]["why"], dem[s], ", ".join(result[s]["users"])))
    bound = [r for r in result.values() if r["body"]]
    print("%d function stubs, %d names bound to bodies (%d of them pass a pointer as int)"
          % (len(stubs), len(bound), sum(bool(r["pointer_as_int"]) for r in bound)))
    print("%d globals in host layout; %d functions only their tables point at have no native body" % (len(wanted), len(unbound)))
    open(B + "/globals_overlap.txt", "w").write("\n".join(globs.notes) + "\n")
    print("globals that contain other named globals: %d (globals_overlap.txt)" % len(globs.notes))
    print("linked calls whose result type disagrees with the body: %d (abi.txt)" % len(rep))
    print("%d class vtables from the exe; %d classes without a known one (no slots): %s"
          % (sum(s.startswith("_ZTV") for s in cxx) - len(unknown), len(unknown), " ".join(sorted(unknown))))
    print("stubs left, by reason (stubs.txt):")
    for w, n in collections.Counter(re.sub(r" \d+ for \d+| \w+ for \w+$", "", result[s]["why"]) for s in stubs).most_common():
        print("  stub: %-40s %d" % (w, n))


if __name__ == "__main__":
    main()

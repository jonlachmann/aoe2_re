#!/usr/bin/env python3
"""Run gta2_re's patched-C2.DLL logging tools on our TUs (docs/c2_tools.md).

    c2.py setup [-f]                    # build the patched compiler trees in build/c2/ (-f: rebuild)
    c2.py raw <variant> <file.cpp>      # compile with build/c2/<variant> (priolog, slotlog, ildump, ...),
                                        #   print the raw log's path
    c2.py ralog <file.cpp> <0xADDR> [-l]  # register allocator: each colour decision with the variable, its
                                          #   defining lines and who scored each register (build/c2/ranames,
                                          #   our Scripts/c2/rapatch.py); -l: local picks
    c2.py jumps <file.cpp> <0xADDR> [-v]  # FlowOpts cross-jumping log + jump targets vs the original
    c2.py inl   <file.cpp> <0xADDR> [-a]  # inliner budget tree
    c2.py prio  <file.cpp> <0xADDR> [N]   # priority terms per block for each named live range (gta2_re's
                                          #   priolog tree, names from ranames); N: Nth colour pass (default 0)
    c2.py sched <file.cpp> <0xADDR> [-r]  # scheduler windows and per-window schedule
                                          #   LIM=69 / LIM=<#ord>:71,71: what-if window limit (stock 80)

The TU is compiled exactly as Scripts/match.py does (same cl.exe flags, include dir and wine
environment; the patched C2.DLL is the only difference) plus /FAs for a listing. Output goes to
build/c2/out/<tool>/<TU>/ (last.log: raw log, last.asm, last.obj).

gta2_re's scripts (refs/gta2_re, no licence: used in place, never copied) hardcode
<their root>/3rdParty/gta2_re_compile_tools and <their root>/build_vc6/. setup builds a stand-in
root, build/c2/_root, whose Scripts/<tool>/ dirs hold per-file symlinks to refs/gta2_re (so their
`__file__/../..` lands on the stand-in) and whose build_vc6/x87_c2 points at build/c2. The patched
trees therefore end up as build/c2/<variant>/VC98/Bin (inline: build/c2/inline/). build/c2/ranames is
ours (rapatch.py on the stock C2.DLL); build/c2/ralog is gta2_re's, kept because priolog builds on it. Each tree also
gets VC98/Include and Common symlinks to the stock toolchain, so VC6_ROOT=build/c2/<variant>
drives match.py with it.
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
import match  # noqa: E402  (Scripts/match.py: CFLAGS, winpath, read_coff, find_symbol, original)

ROOT = match.ROOT
STOCK = os.path.join(ROOT, "refs", "gta2_re_compile_tools")   # never modified
G2 = os.path.join(ROOT, "refs", "gta2_re")
C2 = os.path.join(ROOT, "build", "c2")
SR = os.path.join(C2, "_root")                                 # stand-in gta2_re root
PY = os.path.join(ROOT, "venv", "bin", "python")
TOOLDIRS = ("x87_sched", "regalloc", "flowopt", "inline_budget")
# tool -> (tree under build/c2, the gta2_re builder that makes it)
TREES = {
    "sched": ("log", ["x87_sched/setup.py"]),
    "fast": ("fast", ["x87_sched/setup.py"]),
    "stock": ("stock", ["x87_sched/setup.py", "--variant", "stock"]),
    "ralog": ("ranames", None),                       # ours: Scripts/c2/rapatch.py on the stock C2.DLL
    "g2ralog": ("ralog", ["regalloc/patch_c2.py"]),   # gta2_re's (priolog builds on it)
    "jumps": ("cjlog", ["flowopt/patch_c2.py"]),
    "prio": ("priolog", None),                        # gta2_re's regalloc/priolog.py (on top of ralog)
    "inl": ("inline", ["inline_budget/setup.py"]),
}
ENV = dict(os.environ, PYTHONDONTWRITEBYTECODE="1")


def link(src, dst):
    if os.path.islink(dst) and os.readlink(dst) == src:
        return
    if os.path.lexists(dst):
        os.remove(dst)
    os.symlink(src, dst)


def setup(force=False):
    if not os.path.isdir(G2):
        sys.exit("refs/gta2_re missing (git clone https://github.com/CriminalRETeam/gta2_re refs/gta2_re)")
    os.makedirs(os.path.join(SR, "3rdParty"), exist_ok=True)
    os.makedirs(os.path.join(SR, "build_vc6"), exist_ok=True)
    link(STOCK, os.path.join(SR, "3rdParty", "gta2_re_compile_tools"))
    link(C2, os.path.join(SR, "build_vc6", "x87_c2"))
    link(os.path.join(C2, "inline"), os.path.join(SR, "build_vc6", "inline_c2"))
    link(os.path.join(ROOT, "venv"), os.path.join(SR, "venv"))
    for d in TOOLDIRS:
        os.makedirs(os.path.join(SR, "Scripts", d), exist_ok=True)
        for f in os.listdir(os.path.join(G2, "Scripts", d)):
            if f != "__pycache__":
                link(os.path.join(G2, "Scripts", d, f), os.path.join(SR, "Scripts", d, f))
    # stock first: regalloc/flowopt copy it
    for key in ("stock", "sched", "fast", "g2ralog", "ralog", "jumps", "inl"):
        tree, cmd = TREES[key]
        dll = os.path.join(C2, tree, "VC98", "Bin", "C2.DLL")
        if cmd is None:
            if force or not os.path.exists(dll):
                import shutil
                import rapatch
                shutil.rmtree(os.path.join(C2, tree), ignore_errors=True)
                shutil.copytree(os.path.join(C2, "stock"), os.path.join(C2, tree), symlinks=True)
                os.remove(dll)
                rapatch.build(os.path.join(STOCK, "VC98", "Bin", "C2.DLL"), dll)
            elif not ranames_current(dll):     # rapatch.py gained hooks: swap the DLL in place
                import rapatch
                rapatch.build(os.path.join(STOCK, "VC98", "Bin", "C2.DLL"), dll + ".new")
                os.replace(dll + ".new", dll)
        elif force or not os.path.exists(dll):
            r = subprocess.run([PY, os.path.join(SR, "Scripts", cmd[0]), *cmd[1:]], cwd=SR, env=ENV,
                               stdout=subprocess.DEVNULL)
            if r.returncode or not os.path.exists(dll):
                sys.exit(f"building {tree} failed ({' '.join(cmd)})")
        t = os.path.join(C2, tree)
        link(os.path.join(STOCK, "VC98", "Include"), os.path.join(t, "VC98", "Include"))
        link(os.path.join(STOCK, "Common"), os.path.join(t, "Common"))


def ranames_current(dll):
    """Does the ranames C2.DLL have every log line of the current rapatch.py (the @G/@S Riscify lines came
    later)?"""
    import rapatch
    data = open(dll, "rb").read()
    return all(t.split("=")[0].encode() in data for k, t in rapatch.STRS if t.startswith("@"))


def compile_tu(tool, cpp, fa="/FAs", outname=None):
    """Compile cpp like match.py, with the tool's patched C2. Returns (log, asm, obj) paths.
    fa: the listing flag (/FAsc adds offsets and code bytes); outname: the out/<name>/ dir (default: tool)."""
    tree = os.path.join(C2, TREES[tool][0] if tool in TREES else tool)
    dll = os.path.join(tree, "VC98", "Bin", "C2.DLL")
    if not os.path.exists(dll) or (tool == "ralog" and not ranames_current(dll)):
        if tool not in TREES:
            sys.exit(f"no build/c2/{tool}: build it with its gta2_re script in build/c2/_root (docs/c2_tools.md)")
        setup()
    if tool == "sched" and os.environ.get("LIM"):     # what-if window limit (x87_sched README)
        tree = os.path.join(C2, "lim")
        r = subprocess.run([PY, os.path.join(SR, "Scripts", "x87_sched", "setup.py"), "--variant", "log",
                            "--out", tree, "--lim", os.environ["LIM"]], env=ENV, stdout=subprocess.DEVNULL)
        if r.returncode:
            sys.exit("LIM tree failed")
    # one directory per tool and TU: parallel agents (who own different TUs) don't clobber
    # each other's logs; C2_OUT overrides it
    out = os.environ.get("C2_OUT") or os.path.join(
        C2, "out", outname or tool, os.path.splitext(os.path.basename(cpp))[0])
    os.makedirs(out, exist_ok=True)
    log, asm, obj = (os.path.join(out, "last." + e) for e in ("log", "asm", "obj"))
    for f in (asm, obj):
        if os.path.exists(f):
            os.remove(f)
    w = match.winpath
    env = dict(os.environ, WINEDEBUG="-all", INCLUDE=w(os.path.join(STOCK, "VC98", "Include")),
               WINEPATH=w(os.path.join(tree, "VC98", "Bin")) + ";" + w(os.path.join(STOCK, "Common", "MSDev98", "Bin")))
    with open(log, "wb") as fh:
        subprocess.run(["wine", os.path.join(tree, "VC98", "Bin", "CL.EXE"), *match.cflags(cpp),
                        fa, "/Fa" + w(asm), "/Fo" + w(obj), w(cpp)],
                       cwd=ROOT, env=env, stdout=fh, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL)
    data = open(log, "rb").read().replace(b"\r", b"")
    open(log, "wb").write(data)
    for line in data.decode("latin-1").splitlines():
        if re.search(r" error C\d+", line):
            print(line)
    if not os.path.exists(obj):
        sys.exit("compile failed, see " + log)
    return log, asm, obj


def resolve(obj, va):
    """0xADDR -> (decorated symbol, the text that finds it in the logs' `@F` lines)."""
    sym = match.find_symbol(match.read_coff(obj), va)
    if not isinstance(sym, str):
        sys.exit(f"0x{va:X}: no unique symbol in the obj ({sym})")
    return sym, logkey(sym)


def logkey(sym):
    """The logs print undecorated names (`X::X(int)`): a ctor/dtor `??0X@NS@@..`/`??1X@@..` is `NS::X::X(` /
    `X::~X(`; anything else is found by its bare name (`Foo_ADDR`)."""
    m = re.match(r"\?\?([01])([^@]+)@((?:[^@]+@)*)@", sym)
    if m:
        scope = [s for s in m.group(3).split("@") if s][::-1] + [m.group(2)]
        return "::".join(scope) + "::" + ("~" if m.group(1) == "1" else "") + m.group(2) + "("
    return sym.lstrip("?_").split("@", 1)[0]


def sections(log, prefix, bare):
    """Lines of the log from each `<prefix> ...bare...` header to the next header."""
    out, on = [], False
    for l in open(log, errors="replace"):
        if l.startswith(prefix):
            on = bare in l
        if on:
            out.append(l.rstrip("\n"))
    return out


REG = "none eax ecx edx ebx esp ebp esi edi".split()
KIND = {3: "temp", 4: "local", 5: "param", 7: "global", 0xD: "const"}


def listed_lines(asm, sym):
    """Source lines the /FAs listing shows for the function (`; N : text`)."""
    on, out = False, set()
    for l in open(asm, errors="replace"):
        if l.startswith(sym + "\tPROC") or l.startswith(sym + " PROC"):
            on = True
        elif on and " ENDP" in l:
            break
        elif on:
            m = re.match(r"; (\d+)\s+:", l)
            if m:
                out.add(int(m.group(1)))
    return out


def ra_functions(log):
    """Parse a ranames log (Scripts/c2/rapatch.py) into [{name, defs, rows}]. @D lines come from the binding
    pass, which runs before the function's @F; @O/@N/@X are the score terms of the next @R; @E lines are the
    defining instructions of the @R before them."""
    F, pend, terms = [], [], []
    for l in open(log, errors="replace"):
        l = l.rstrip("\n")
        tag = l[:2]
        if tag == "@D":
            head, _, name = l.partition(" | ")
            d = dict(x.split("=") for x in head.split()[1:])
            d["name"] = name
            pend.append(d)
        elif tag == "@F":
            F.append({"name": l[3:], "defs": pend, "rows": [], "picks": []})
            pend, terms = [], []
        elif not F:
            continue
        elif tag in ("@O", "@N", "@X"):
            head, _, name = l.partition(" | ")
            d = dict(x.split("=") for x in head.split()[1:])
            d["name"] = name
            terms.append((tag[1], d))
        elif tag == "@R":
            head, _, name = l.partition(" | ")
            tk = head.split()
            kv = dict(x.split("=", 1) for x in tk if "=" in x)
            i = tk.index("s=" + kv["s"])
            kv["s"] = [int(kv["s"])] + [int(x) for x in tk[i + 1:i + 8]]
            kv["name"], kv["terms"], kv["lines"] = name, terms, []
            F[-1]["rows"].append(kv)
            terms = []
        elif tag == "@E" and F[-1]["rows"]:
            F[-1]["rows"][-1]["lines"].append(int(l.split("line=")[1]))
        elif tag == "@L":
            F[-1]["picks"].append(l)
    return F


def ralog(cpp, va, local=False):
    log, asm, obj = compile_tu("ralog", cpp)
    sym, key = resolve(obj, va)
    base = first_line(asm, sym, cpp)
    listed = listed_lines(asm, sym)
    src = open(cpp, errors="replace").read().splitlines()

    def ab(n):          # C2's line (relative to the function) -> file line
        n = int(n) + base
        return f"L{n}" if not listed or n in listed or n == base + 1 else f"L{n}?"

    def text(n):
        n = int(n) + base
        return src[n - 1].strip() if 0 < n <= len(src) else ""

    fs = [f for f in ra_functions(log) if key in f["name"]]
    if not fs:
        sys.exit(f"{key}: not in {log}")
    print(f"# {sym}   (raw: {log}; L<n> = line of {os.path.basename(cpp)})")
    print("# colour order (prio desc, then tie desc); reg = lowest score among the allowed regs, a tie goes to the")
    print("# first of eax ecx edx esi edi ebx ebp. scores: nonzero only. terms: own r-n = lr's preference for r,")
    print("# nb r+n = a neighbour's preference, only r+100*w = a neighbour that can only use r (neighbours with")
    print("# w > 0 only, i.e. not yet coloured). name@L<n>: a live range named by its first defining line.")
    print("# who: variable (kind) and its defining lines now; a split range is one row per piece. temp = compiler")
    print("# temp without a name (CSE, multiply/strength-reduction copy), $T.. = front-end temp.")
    for f in fs:
        print(f["name"])
        rows = f["rows"]
        dl = {}
        for d in f["defs"]:
            dl.setdefault(d["lr"], []).append(int(d["line"]))

        bound = {d["lr"]: d for d in f["defs"]}
        seen = {d["nb"]: d for r in rows for kind, d in r["terms"] if kind != "O"}

        def who(lr, full=False):
            r = next((x for x in rows if x["lr"] == lr), None)
            if r is None:                       # never coloured here (split, spilled or coloured later)
                d = bound.get(lr) or seen.get(lr)
                if d:
                    r = {"lr": lr, "k": d["k"], "name": d["name"], "c": d.get("c", "0"), "lines": [],
                         "sym": d.get("sym", lr)}
            if r is None:
                return f"lr {lr}"
            k = int(r["k"], 16) & 0xFF
            nm = r["name"]
            if k == 0xD:
                v = int(r["c"], 16)
                v = v - (1 << 32) if v >= 1 << 31 else v
                nm = f"#{v}" if -4096 < v < 4096 else f"#{v & 0xFFFFFFFF:#x}"
            elif nm == "?":
                nm = KIND.get(k, f"k{k:#x}")
            elif nm.startswith("?"):          # a global: ?g_664520@@3PAV..@@A
                nm = nm[1:].split("@", 1)[0]
            else:                               # _name$ / _name$1234 (block-scope local)
                nm = re.sub(r"^_|\$\d*$", "", nm)
            lines = sorted(set(r["lines"] or dl.get(lr, [])))
            if not full:
                return nm + (f"@{ab(lines[0])}" if lines and k != 0xD else "")
            tags = [KIND.get(k, f"k{k:#x}")] if nm != KIND.get(k) else []
            webs = [x for x in rows if x["sym"] == r["sym"]]
            if r in webs and len(webs) > 1:
                tags.append(f"{'web' if lr in bound else 'split piece'} {webs.index(r) + 1}/{len(webs)}")
            elif lr not in bound and k != 0xD:
                tags.append("split piece")
            tags.append(f"k={int(r['k'], 16):#x}")
            ls = ",".join(ab(x) for x in lines[:6]) + ("..." if len(lines) > 6 else "")
            first = f"  {text(lines[0])[:48]!r}" if lines and k != 0xD else ""
            return f"{nm} ({', '.join(tags)}) def {ls or '-'}{first}"

        for n, r in enumerate(rows, 1):
            reg = int(r["reg"])
            scores = " ".join(f"{REG[i + 1]}:{v}" for i, v in enumerate(r["s"]) if v)
            print(f"  {n:3d}  prio={r['prio']:<5} tie={r['tie']:<5} w={r['w']:<4} -> {REG[reg] if 0 <= reg < len(REG) else reg:<4}"
                  f" {scores:<24} {who(r['lr'], True)}")
            tl = []
            for kind, d in r["terms"]:
                rg = REG[int(d["reg"])]
                if kind == "O":
                    tl.append(f"own {rg}-{d['wt']}")
                elif kind == "N":
                    tl.append(f"nb {rg}+{d['wt']} {who(d['nb'])}")
                else:
                    tl.append(f"only {rg}+{100 * int(d['w'])} {who(d['nb'])} (prio={d['prio']} w={d['w']})")
            if tl:
                print(" " * 13 + "terms: " + "; ".join(tl))
        if local:
            print("  # local picks in IL order: @L <reg> <how: rr = round robin, pref = copy hint, any = first free>"
                  " cur=<rr cursor after> <line>")
            for l in f["picks"]:
                d = dict(x.split("=") for x in l.split()[1:])
                how = {"1072ebd5": "rr", "1072ec84": "pref"}.get(d["via"], "any")
                print(f"  @L {REG[int(d['reg'])]:<4} {how:<4} cur={d['cur']}  {ab(d['line']):<6} {text(d['line'])[:60]!r}")


def jump_targets(code, base=0):
    """[(offset, mnemonic, target offset)] of the direct branches in code."""
    r = []
    for ins in match.md.disasm(code, base):
        if ins.mnemonic.startswith("j") and ins.op_str.startswith("0x"):
            r.append((ins.address - base, ins.mnemonic, int(ins.op_str, 16) - base))
    return r


def first_line(asm, sym, cpp=None):
    """Base of the logs' line numbers: C2 numbers a function's lines from its opening `{` (= 1), so the base
    is that brace's file line minus 1. The /FAs listing gives the first line with code (`; N :`, real file
    lines even after a mid-file #include); the brace is found by scanning back from there, since the first
    listed line can be later (a `#ifndef` right after the brace)."""
    on, n = False, 0
    for l in open(asm, errors="replace"):
        if l.startswith(sym + "\tPROC") or l.startswith(sym + " PROC"):
            on = True
        elif on:
            m = re.match(r"; (\d+)\s+:", l)
            if m:
                n = int(m.group(1))
                break
    if n and cpp:
        src = open(cpp, errors="replace").read().splitlines()
        for i in range(n, max(n - 10, 0), -1):
            s = src[i - 1].split("//")[0].strip()
            if s.startswith("{") or s.endswith("{"):
                return i - 1
            if i < n and (s.endswith(";") or s.endswith("}")):
                break
    return n - 1 if n else 0


def jumps(cpp, va, verbose=False):
    log, asm, obj = compile_tu("jumps", cpp)
    sym, bare = resolve(obj, va)
    base = first_line(asm, sym, cpp)
    src = open(cpp, errors="replace").read().splitlines()

    def ab(n):          # relative log line -> absolute source line (huge values: field reused after a merge)
        n = int(n)
        return f"L{n + base}" if 0 < n < 100000 else str(n)

    def text(n):        # the statement before the jump's line and the line itself
        n = int(n) + base
        return " ".join(src[i].strip() for i in (n - 2, n - 1) if 0 <= i < len(src))
    print(f"# {sym}   (raw: {log}; lines below are absolute source lines)")
    print("# @P join=<label> preds: <jump>/<line>/<kind> ...  candidate list, head first: the head is the first")
    print("#    target P0; each later jump is compared with it, then the next one becomes the target")
    print("# @J a=<candidate> b=<target P0>: tails compared backwards (-v: kind:op per instruction, last first)")
    print("# @K jumper=<a> target=<b> n=<matched>: a's tail deleted, a jumps into b's copy")
    seen, merges = set(), []
    for l in sections(log, "@F ", bare):
        if l.startswith("@F"):
            print(l)
        elif l.startswith("@P"):
            l = re.sub(r" (\w+)/(\d+)/(\w+)", lambda m: f" {m.group(1)}/{ab(m.group(2))}/{m.group(3)}", l)
            if len(l.split()) > 4 and l not in seen:     # lists with >= 2 jumps, each distinct list once
                seen.add(l)
                print(l)
        elif l.startswith("@J"):
            print(re.sub(r"line (\d+)", lambda m: "line " + ab(m.group(1)), l))
        elif l.startswith("@K"):
            print(l)
            merges.append(l)
        elif verbose and l.startswith("   "):
            print(l)
    # who is who in each merge: the last @J naming the jumper before the @K
    lines = {}
    for l in sections(log, "@F ", bare):
        m = re.match(r"@J a=(\w+) line (\d+)\s+b=(\w+) line (\d+)", l)
        if m:
            lines[m.group(1)], lines[m.group(3)] = m.group(2), m.group(4)
    print("\n# merges (jumper -> kept copy)")
    for k in merges:
        j, t, n = re.match(r"@K jumper=(\w+) target=(\w+) n=(\d+)", k).groups()
        lj, lt = lines.get(j, "0"), lines.get(t, "0")
        print(f"  {ab(lj):>6} -> {ab(lt):<6} n={n:<3} {text(lj)[:44]!r:<48} -> {text(lt)[:44]!r}")
    ours, _ = match.read_coff(obj)[sym]
    size = load_size(va, len(ours))
    orig = match.original(va, size)
    a, b = jump_targets(orig[:size]), jump_targets(ours[:size])
    print("\n# direct branches, offset: mnemonic -> target   (original | ours); offsets shift after the first difference")
    bad = 0
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else None
        y = b[i] if i < len(b) else None
        same = x == y
        bad += not same
        if bad > 6 and not verbose:
            continue
        fx = f"{x[0]:04x}: {x[1]:<4} -> {x[2]:04x}" if x else ""
        fy = f"{y[0]:04x}: {y[1]:<4} -> {y[2]:04x}" if y else ""
        print(f"  {' ' if same else '!'} {fx:<24} | {fy}")
    print(f"# branches: {'all same' if not bad else f'{bad} differ'} ({len(a)} original, {len(b)} ours)")


def load_size(va, default):
    cat = match.load_catalog()
    return cat.get(va, {}).get("size", default)


def inl(cpp, va, rest):
    log, asm, obj = compile_tu("inl", cpp)
    sym, bare = resolve(obj, va)
    print(f"# {sym}   (raw: {log}; what-ifs: venv/bin/python refs/gta2_re/Scripts/inline_budget/inlsim.py {log} {bare} --scan -200:200)")
    sys.stdout.flush()
    subprocess.run([PY, os.path.join(SR, "Scripts", "inline_budget", "inltree.py"), log, bare, *rest], env=ENV)


def sched(cpp, va, rest):
    log, asm, obj = compile_tu("sched", cpp)
    sym, bare = resolve(obj, va)
    print(f"# {sym}   (raw: {log}, {asm})")
    sys.stdout.flush()
    d = os.path.join(SR, "Scripts", "x87_sched")
    subprocess.run([PY, os.path.join(d, "nodes.py"), log, bare], env=ENV)
    subprocess.run([PY, os.path.join(d, "sv.py"), log, asm, bare, *rest], env=ENV)


def prio(cpp, va, which=0):
    """Sum of a live range's priority comes from per-block terms: show them, named.

    Two compiles (ranames for names, priolog for the terms); the lr pointers agree because C2's
    allocations are deterministic for the same TU."""
    tree = os.path.join(C2, "priolog", "VC98", "Bin", "C2.DLL")
    if not os.path.exists(tree):
        setup()
        r = subprocess.run([PY, os.path.join(SR, "Scripts", "regalloc", "priolog.py")], cwd=SR, env=ENV,
                           stdout=subprocess.DEVNULL)
        if r.returncode or not os.path.exists(tree):
            sys.exit("building build/c2/priolog failed (docs/c2_tools.md)")
    rlog, _, obj = compile_tu("ralog", cpp)
    _, key = resolve(obj, va)
    names, infn = {}, False
    for ln in open(rlog, errors="replace").read().split("\n"):
        if ln.startswith("@F"):
            infn = key in ln
        m = infn and ln.startswith("@R") and re.search(r"lr=0*([0-9a-f]+).*prio=(-?\d+).*reg=(\d).*\| (.*)", ln)
        if m:
            reg = "- eax ecx edx ebx esp ebp esi edi".split()[int(m.group(3))]
            names.setdefault(m.group(1), (m.group(4), m.group(2), reg))
    P = open(compile_tu("prio", cpp)[0], errors="replace").read().split("\n")
    start = next((i for i, l in enumerate(P) if l.startswith("@F") and key in l), None)
    if start is None:
        sys.exit(f"{key}: not in the priolog log")
    stop = next((i for i, l in enumerate(P) if i > start and l.startswith("@F")), len(P))
    ents = [i for i in range(start, stop) if P[i].startswith("@P enter")]
    if which >= len(ents):
        sys.exit(f"only {len(ents)} colour passes")
    end = ents[which + 1] if which + 1 < len(ents) else stop
    print(f"# {key}: priority terms per block, colour pass {which} of {len(ents)} "
          "(add/sub lines; p = final priority, then its register)")
    blk = 0
    for ln in P[ents[which] + 1:end]:
        if ln.startswith("@F"):
            break
        if ln.startswith("@P blk"):
            print(f"--- blk{blk} {ln[7:]}")
            blk += 1
        m = re.match(r"@P (add2?|sub) lr=([0-9a-f]+) (.*)", ln)
        if m:
            n = names.get(m.group(2), ("?", "?", "?"))
            print(f"   {m.group(1):4s} {m.group(3):16s} {n[0][:16]:16s} p={n[1]} {n[2]}  lr={m.group(2)}")


def main():
    a = sys.argv[1:]
    if not a or a[0] not in ("setup", "raw", "ralog", "jumps", "inl", "sched", "prio"):
        sys.exit(__doc__)
    if a[0] == "setup":
        return setup(force="-f" in a)
    if a[0] == "raw":
        if len(a) != 3:
            sys.exit(__doc__)
        return print(compile_tu(a[1], os.path.abspath(a[2]))[0])
    flags = [x for x in a[1:] if x.startswith("-")]
    pos = [x for x in a[1:] if not x.startswith("-")]
    if a[0] == "prio" and len(pos) == 3:
        return prio(os.path.abspath(pos[0]), int(pos[1], 16), int(pos[2]))
    if len(pos) != 2:
        sys.exit(__doc__)
    cpp, va = os.path.abspath(pos[0]), int(pos[1], 16)
    if a[0] == "ralog":
        ralog(cpp, va, "-l" in flags)
    elif a[0] == "jumps":
        jumps(cpp, va, "-v" in flags)
    elif a[0] == "prio":
        prio(cpp, va)
    elif a[0] == "inl":
        inl(cpp, va, flags)
    else:
        sched(cpp, va, flags)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Run gta2_re's patched-C2.DLL logging tools on our TUs (docs/c2_tools.md).

    c2.py setup [-f]                    # build the patched compiler trees in build/c2/ (-f: rebuild)
    c2.py raw <variant> <file.cpp>      # compile with build/c2/<variant> (priolog, slotlog, ildump, ...),
                                        #   print the raw log's path
    c2.py ralog <file.cpp> <0xADDR>     # register allocator: colour decisions (+ -l: local picks)
    c2.py jumps <file.cpp> <0xADDR> [-v]  # FlowOpts cross-jumping log + jump targets vs the original
    c2.py inl   <file.cpp> <0xADDR> [-a]  # inliner budget tree
    c2.py sched <file.cpp> <0xADDR> [-r]  # scheduler windows and per-window schedule
                                          #   LIM=69 / LIM=<#ord>:71,71: what-if window limit (stock 80)

The TU is compiled exactly as Scripts/match.py does (same cl.exe flags, include dir and wine
environment; the patched C2.DLL is the only difference) plus /FAs for a listing. Output goes to
build/c2/out/<tool>/ (last.log: raw log, last.asm, last.obj).

gta2_re's scripts (refs/gta2_re, no licence: used in place, never copied) hardcode
<their root>/3rdParty/gta2_re_compile_tools and <their root>/build_vc6/. setup builds a stand-in
root, build/c2/_root, whose Scripts/<tool>/ dirs hold per-file symlinks to refs/gta2_re (so their
`__file__/../..` lands on the stand-in) and whose build_vc6/x87_c2 points at build/c2. The patched
trees therefore end up as build/c2/<variant>/VC98/Bin (inline: build/c2/inline/). Each tree also
gets VC98/Include and Common symlinks to the stock toolchain, so VC6_ROOT=build/c2/<variant>
drives match.py with it.
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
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
    "ralog": ("ralog", ["regalloc/patch_c2.py"]),
    "jumps": ("cjlog", ["flowopt/patch_c2.py"]),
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
    for key in ("stock", "sched", "fast", "ralog", "jumps", "inl"):
        tree, cmd = TREES[key]
        dll = os.path.join(C2, tree, "VC98", "Bin", "C2.DLL")
        if force or not os.path.exists(dll):
            r = subprocess.run([PY, os.path.join(SR, "Scripts", cmd[0]), *cmd[1:]], cwd=SR, env=ENV,
                               stdout=subprocess.DEVNULL)
            if r.returncode or not os.path.exists(dll):
                sys.exit(f"building {tree} failed ({' '.join(cmd)})")
        t = os.path.join(C2, tree)
        link(os.path.join(STOCK, "VC98", "Include"), os.path.join(t, "VC98", "Include"))
        link(os.path.join(STOCK, "Common"), os.path.join(t, "Common"))


def compile_tu(tool, cpp):
    """Compile cpp like match.py, with the tool's patched C2. Returns (log, asm, obj) paths."""
    tree = os.path.join(C2, TREES[tool][0] if tool in TREES else tool)
    if not os.path.exists(os.path.join(tree, "VC98", "Bin", "C2.DLL")):
        if tool not in TREES:
            sys.exit(f"no build/c2/{tool}: build it with its gta2_re script in build/c2/_root (docs/c2_tools.md)")
        setup()
    if tool == "sched" and os.environ.get("LIM"):     # what-if window limit (x87_sched README)
        tree = os.path.join(C2, "lim")
        r = subprocess.run([PY, os.path.join(SR, "Scripts", "x87_sched", "setup.py"), "--variant", "log",
                            "--out", tree, "--lim", os.environ["LIM"]], env=ENV, stdout=subprocess.DEVNULL)
        if r.returncode:
            sys.exit("LIM tree failed")
    out = os.path.join(C2, "out", tool)
    os.makedirs(out, exist_ok=True)
    log, asm, obj = (os.path.join(out, "last." + e) for e in ("log", "asm", "obj"))
    for f in (asm, obj):
        if os.path.exists(f):
            os.remove(f)
    w = match.winpath
    env = dict(os.environ, WINEDEBUG="-all", INCLUDE=w(os.path.join(STOCK, "VC98", "Include")),
               WINEPATH=w(os.path.join(tree, "VC98", "Bin")) + ";" + w(os.path.join(STOCK, "Common", "MSDev98", "Bin")))
    with open(log, "wb") as fh:
        subprocess.run(["wine", os.path.join(tree, "VC98", "Bin", "CL.EXE"), *match.CFLAGS,
                        "/FAs", "/Fa" + w(asm), "/Fo" + w(obj), w(cpp)],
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
    """0xADDR -> (decorated symbol, bare name `Foo_ADDR` to find it in the logs)."""
    sym = match.find_symbol(match.read_coff(obj), va)
    if not isinstance(sym, str):
        sys.exit(f"0x{va:X}: no unique symbol in the obj ({sym})")
    bare = sym.lstrip("?_").split("@", 1)[0]
    return sym, bare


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


def ralog(cpp, va, local=False):
    log, asm, obj = compile_tu("ralog", cpp)
    sym, bare = resolve(obj, va)
    print(f"# {sym}   (raw: {log})")
    print("# colour order (prio desc, then tie desc). k: 0xa0804/0x20a04.. named variable, 0x3/0x103 compiler temp,")
    print("# 0x100d constant. reg = lowest score among allowed regs; tie -> first of eax ecx edx esi edi ebx ebp.")
    print("# scores: nonzero only (-own preference, +others' preferences, +100*prio of a neighbour that needs it)")
    n = 0
    for l in sections(log, "@F ", bare):
        if l.startswith("@F "):
            print(l[3:])
        elif l.startswith("@R "):
            # @R lr= l0= k= <3 words> prio= tie= w= cls= reg= s=<8 scores, C2 register numbers 1..8>
            t = l.split()
            kv = dict(x.split("=", 1) for x in t if "=" in x)
            sc = [int(kv["s"])] + [int(x) for x in t[t.index("s=" + kv["s"]) + 1:]]
            reg = int(kv["reg"])
            n += 1
            scores = " ".join(f"{REG[i + 1]}:{v}" for i, v in enumerate(sc) if v)
            print(f"  {n:3d}  prio={kv['prio']:<5} tie={kv['tie']:<5} w={kv['w']:<4} k={int(kv['k'], 16):<#8x}"
                  f" -> {REG[reg] if 0 <= reg < len(REG) else reg:<4} {scores}".rstrip())
        elif local and l.startswith("@L"):
            print("  " + l)


def jump_targets(code, base=0):
    """[(offset, mnemonic, target offset)] of the direct branches in code."""
    r = []
    for ins in match.md.disasm(code, base):
        if ins.mnemonic.startswith("j") and ins.op_str.startswith("0x"):
            r.append((ins.address - base, ins.mnemonic, int(ins.op_str, 16) - base))
    return r


def first_line(asm, sym):
    """Source line of the function's first listed line minus 1: the base of the logs' relative lines."""
    on = False
    for l in open(asm, errors="replace"):
        if l.startswith(sym + "\tPROC") or l.startswith(sym + " PROC"):
            on = True
        elif on:
            m = re.match(r"; (\d+)\s+:", l)
            if m:
                return int(m.group(1)) - 1
    return 0


def jumps(cpp, va, verbose=False):
    log, asm, obj = compile_tu("jumps", cpp)
    sym, bare = resolve(obj, va)
    base = first_line(asm, sym)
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


def main():
    a = sys.argv[1:]
    if not a or a[0] not in ("setup", "raw", "ralog", "jumps", "inl", "sched"):
        sys.exit(__doc__)
    if a[0] == "setup":
        return setup(force="-f" in a)
    if a[0] == "raw":
        if len(a) != 3:
            sys.exit(__doc__)
        return print(compile_tu(a[1], os.path.abspath(a[2]))[0])
    flags = [x for x in a[1:] if x.startswith("-")]
    pos = [x for x in a[1:] if not x.startswith("-")]
    if len(pos) != 2:
        sys.exit(__doc__)
    cpp, va = os.path.abspath(pos[0]), int(pos[1], 16)
    if a[0] == "ralog":
        ralog(cpp, va, "-l" in flags)
    elif a[0] == "jumps":
        jumps(cpp, va, "-v" in flags)
    elif a[0] == "inl":
        inl(cpp, va, flags)
    else:
        sched(cpp, va, flags)


if __name__ == "__main__":
    main()

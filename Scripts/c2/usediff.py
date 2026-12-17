#!/usr/bin/env python3
"""usediff.py <file.cpp> <0xADDR> <range> [<range> ...] [--oreg R] [-a]: use-site diff of a live range.

For a priority hit of docs/prio_scan.md: where does the target range (and its competitor) get referenced
in ours vs the original, block by block? Compiles the TU with the ranames C2 (like ralog.sh, /FAsc listing),
takes the range's register from the colour log (`pl`, `pl@L2956` for one web, `temp@L135`), and the
original's register for it from the aligned instructions (the register ours' one stands in for most often in
equal-shaped lines; `--oreg` overrides). Then, per aligned block pair of match.py's blk alignment (original's
order), the number of instructions that read or write that register (sub-registers included) on each side,
and the memory operands (registers renamed to the original's) whose count differs. Prints only the blocks
where something differs (-a: all), with our block's source line from the listing.

Reading it: a block where the original references the register once more/less is a use the source must add
or drop (a re-read of a field instead of the local, a last use one block earlier); a memory operand counted
in the original but not ours is a field re-read the original does (and vice versa: ours caches it).
Caveat: a register can carry several ranges; counts are per register, so read the instructions.
"""
import argparse
import collections
import difflib
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
import match  # noqa: E402
import c2     # noqa: E402

REGS = ["eax", "ecx", "edx", "ebx", "esi", "edi", "ebp"]
SUB = {"eax": ("eax", "ax", "al", "ah"), "ecx": ("ecx", "cx", "cl", "ch"), "edx": ("edx", "dx", "dl", "dh"),
       "ebx": ("ebx", "bx", "bl", "bh"), "esi": ("esi", "si"), "edi": ("edi", "di"), "ebp": ("ebp", "bp")}
FULL = {s: r for r, ss in SUB.items() for s in ss}
TOK = re.compile(r"\b(" + "|".join(sorted(FULL, key=len, reverse=True)) + r")\b")
ROW = re.compile(r"^\s*(\d+)\s+prio=(-?\d+)\s+tie=(\d+)\s+w=\d+\s+->\s+(\w+)\s.*?\s(\S+) \((.*?)\) def (\S+)")
MEM = re.compile(r"(?:byte|word|dword|qword) ptr \[[^\]]*\]|\[[^\]]*\]")


def rows_of(cpp, va):
    out = subprocess.run([os.path.join(HERE, "ralog.sh"), cpp, hex(va)], capture_output=True, text=True).stdout
    rows = []
    for l in out.splitlines():
        m = ROW.match(l)
        if m:
            rows.append(dict(n=int(m[1]), prio=int(m[2]), tie=int(m[3]), reg=m[4], who=m[5], kind=m[6],
                             defs=m[7].split(",")))
    return rows


def find_row(rows, spec):
    name, _, line = spec.partition("@")
    c = [r for r in rows if r["who"] == name and (not line or line in [d.rstrip("?") for d in r["defs"]])]
    if not c:
        sys.exit(f"{spec}: no colour row (names: {sorted({r['who'] for r in rows})})")
    return c


def regs_in(text):
    return [FULL[t] for t in TOK.findall(text)]


def reg_map(Bo, Bb, pairs):
    """Counter[(ours reg, orig reg)] over equal-shaped lines of aligned blocks."""
    cnt = collections.Counter()
    for i, j in pairs:
        a, b = Bo[i][1], Bb[j][1]
        na = [TOK.sub("R", x) for x in a]
        nb = [TOK.sub("R", x) for x in b]
        sm = difflib.SequenceMatcher(a=na, b=nb, autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag != "equal":
                continue
            for k in range(i2 - i1):
                for ro, rb in zip(regs_in(a[i1 + k]), regs_in(b[j1 + k])):
                    cnt[(rb, ro)] += 1
    return cnt


def listing_lines(asm, sym):
    """our offset -> source line from a /FAsc listing (the function's part)."""
    m, cur, on = {}, None, False
    for l in open(asm, errors="replace"):
        if l.startswith(sym + "\tPROC") or l.startswith(sym + " PROC"):
            on = True
            continue
        if on and (l.startswith(sym + "\tENDP") or l.startswith(sym + " ENDP")):
            break
        if not on:
            continue
        s = re.match(r";\s*(\d+)\s*:", l)
        if s:
            cur = int(s.group(1))
            continue
        o = re.match(r"\s*([0-9a-f]{5})\s", l)
        if o and cur is not None:
            m.setdefault(int(o.group(1), 16), cur)
    return m


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cpp")
    ap.add_argument("addr")
    ap.add_argument("ranges", nargs="+")
    ap.add_argument("--oreg", action="append", default=[], help="original register for each range, in order")
    ap.add_argument("-a", action="store_true", help="print every block")
    a = ap.parse_args()
    va = int(a.addr, 16)
    cpp = a.cpp
    rows = rows_of(cpp, va)
    log, asm, obj = c2.compile_tu("ralog", cpp, fa="/FAsc", outname="usediff")
    funcs = match.read_coff_full(obj)
    sym = match.find_symbol({k: v for k, v in funcs.items()}, va)
    ours, masked, rels = funcs[sym][0], funcs[sym][1], funcs[sym][2]
    cat = match.load_catalog()
    size = cat[va]["size"] if va in cat else len(ours)
    bk = match.blk_of(va, size, ours, masked, rels)
    if bk is None:
        sys.exit("no blk alignment")
    Bo, Bb, pairs = bk["blocks"]
    rmap = reg_map(Bo, Bb, pairs)
    srcline = listing_lines(asm, sym)
    src = open(cpp, errors="replace").read().splitlines()
    print(f"# {sym}  blk {bk['blk']}  blocks {len(Bo)}/{len(Bb)}")
    targets = []
    for k, spec in enumerate(a.ranges):
        rs = find_row(rows, spec)
        rb = rs[0]["reg"]
        if k < len(a.oreg):
            ro = a.oreg[k]
        else:
            c = {o: n for (b, o), n in rmap.items() if b == rb}
            ro = max(c, key=c.get) if c else rb
        alts = ", ".join(f"{o}:{n}" for (b, o), n in rmap.most_common() if b == rb)
        for r in rs:
            print(f"# {spec}: row {r['n']} prio {r['prio']} tie {r['tie']} -> ours {rb}; def {','.join(r['defs'][:6])}")
        print(f"#   original register {ro} (ours {rb} aligned to: {alts or '-'})")
        targets.append((spec, rb, ro))
    inv = collections.defaultdict(collections.Counter)
    for (b, o), n in rmap.items():
        inv[b][o] += n
    ren = {b: c.most_common(1)[0][0] for b, c in inv.items()}

    def ren_b(t):
        return TOK.sub(lambda m: ren.get(FULL[m.group(1)], FULL[m.group(1)]), t)

    def mems(texts, f=lambda t: t):
        c = collections.Counter()
        for t in texts:
            for m in MEM.findall(f(t)):
                c[m.replace("dword ptr ", "").replace("byte ptr ", "").replace("word ptr ", "")] += 1
        return c

    po = {i: j for i, j in pairs}
    pb = {j for _, j in pairs}
    order = [(Bo[i][0], i, po.get(i)) for i in range(len(Bo))] + \
            [(None, None, j) for j in range(len(Bb)) if j not in pb]
    tot = collections.Counter()
    for off, i, j in sorted(order, key=lambda x: (x[0] is None, x[0] or 0, x[2] or 0)):
        A = Bo[i][1] if i is not None else []
        B = Bb[j][1] if j is not None else []
        boff = Bb[j][0] if j is not None else None
        line = srcline.get(boff) if boff is not None else None
        if line is None and j is not None:
            for o in Bb[j][2]:
                if o in srcline:
                    line = srcline[o]
                    break
        diffs = []
        for spec, rb, ro in targets:
            ua = [t for t in A if ro in regs_in(t)]
            ub = [t for t in B if rb in regs_in(t)]
            tot[(spec, "o")] += len(ua)
            tot[(spec, "b")] += len(ub)
            if len(ua) != len(ub) or a.a:
                diffs.append((spec, ro, rb, ua, ub))
        mo, mb = mems(A), mems(B, ren_b)
        md = {k: (mo[k], mb[k]) for k in set(mo) | set(mb) if mo[k] != mb[k]}
        if not diffs and not md and not a.a:
            continue
        lt = f"L{line} {src[line - 1].strip()[:70]!r}" if line and 0 < line <= len(src) else ""
        print(f"-- block {'%04x' % off if off is not None else '----'} / {'%04x' % boff if boff is not None else '----'}"
              f"  {lt}")
        for spec, ro, rb, ua, ub in diffs:
            print(f"   {spec}: orig {ro} x{len(ua)}  ours {rb} x{len(ub)}")
            sm = difflib.SequenceMatcher(a=ua, b=ub, autojunk=False)
            for tag, i1, i2, j1, j2 in sm.get_opcodes():
                for k in range(max(i2 - i1, j2 - j1)):
                    l = ua[i1 + k] if i1 + k < i2 else ""
                    r = ub[j1 + k] if j1 + k < j2 else ""
                    print(f"     {' ' if tag == 'equal' else '!'} {l:<40} {r}")
        if md:
            print("   mem (orig/ours): " + "  ".join(f"{k} {x}/{y}" for k, (x, y) in sorted(md.items())))
    for spec, rb, ro in targets:
        print(f"# total {spec}: orig {ro} x{tot[(spec, 'o')]}, ours {rb} x{tot[(spec, 'b')]}")


if __name__ == "__main__":
    main()

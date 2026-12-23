#!/usr/bin/env python3
"""Compare the native layouts of the two classes in every pointer cast.

`(View*)object`: both describe the same memory, so a field at the same 32-bit offset must be at the
same native offset. clang's AST gives the casts, view_pads.py the layouts.
A second list: casts between the address of a pointer and the address of an int, which read or write half of it.
  check_casts.py [FILTER]     # FILTER: part of a class or file name
Each line is a pair, the first differing field, the number of differing fields and one place.
A cast to a base class part or to an unrelated type sharing the first bytes can be harmless: judge.
"""
import collections
import glob
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import view_pads as V

T = r"'(?:const )?(?:class |struct )?(\w+) \*(?:const)?'"
CAST = re.compile(r"^([ |`-]*)(?:CStyleCastExpr|CXXReinterpretCastExpr|CXXStaticCastExpr) \S+ <([^>]*)>.*? " + T + r"(?::'[^']*')? .*<(?:BitCast|BaseToDerived|DerivedToBase)")
TY = re.compile(r"^[ |`-]*\w+ \S+ <[^>]*>.*? " + T)


HALF = []
PP = re.compile(r"^([ |`-]*)CStyleCastExpr \S+ <([^>]*)>.*? '([^']*)'(?::'[^']*')? .*<BitCast")
QT = re.compile(r"^[ |`-]*\w+ \S+ <[^>]*>.*? '([^']*)'(?::'([^']*)')?")
INTS = ("int *", "unsigned int *", "const int *", "long *", "unsigned long *")


def halves(p, lines):
    out, line = [], 0
    for i, l in enumerate(lines):
        k = re.search(r"(?:line|\.cpp|\.hpp):(\d+):\d+", l)
        if k:
            line = int(k[1])
        m = PP.match(l)
        if not m or i + 1 >= len(lines):
            continue
        t = QT.match(lines[i + 1])
        if not t:
            continue
        a, b = t[2] or t[1], m[3]
        dbl = lambda x: x.endswith("**") or x == "PTRINT *"
        if dbl(a) and b in INTS[:3] or a in INTS[:3] and dbl(b):
            out.append("%s:%d  %s as %s" % (os.path.relpath(p, V.R), line, a, b))
    return out


def one(p):
    r = subprocess.run(["clang++", "-x", "c++", "-std=c++98", "-w", "-fms-extensions", "-fsyntax-only", "-ferror-limit=0", "-fno-color-diagnostics"]
                       + V.INC + ["-I" + os.path.dirname(p)] + V.G64 + ["-Xclang", "-ast-dump", p], capture_output=True, cwd=V.R)
    lines = r.stdout.decode("latin1").split("\n")
    HALF.extend(halves(p, lines))
    pairs, line = {}, 0
    for i, l in enumerate(lines):
        k = re.search(r"(?:line|\.cpp|\.hpp):(\d+):\d+", l)
        if k:
            line = int(k[1])
        m = CAST.match(l)
        if not m or i + 1 >= len(lines):
            continue
        for j in range(i + 1, min(i + 4, len(lines))):       # through parentheses and implicit casts
            t = TY.match(lines[j])
            if not t:
                break
            if t[1] not in ("void", "char", m[3]):
                pairs.setdefault((t[1], m[3]), line)
                break
    if not pairs:
        return []
    rec, out = V.tu(p)[1], []
    for (a, b), n in pairs.items():
        if a not in rec or b not in rec:
            continue
        at = {}
        for f in rec[a][0]:
            if not V.PADN.match(str(f[3])):
                at.setdefault(f[0], f)
        bad = [(at[f[0]], f) for f in rec[b][0] if not V.PADN.match(str(f[3])) and f[0] in at and at[f[0]][1] != f[1]]
        if bad:
            x, y = bad[0]
            out.append((a, b, len(bad), "+0x%X: %d %s, %d %s" % (x[0], x[1], x[3], y[1], y[3]), "%s:%d" % (os.path.relpath(p, V.R), n)))
    return out


def main():
    flt = sys.argv[1] if len(sys.argv) > 1 else ""
    files = [p for p in glob.glob(V.R + "/Source/**/*.cpp", recursive=True) if not re.search("/(lifted|host|platform|crt|lib)/", p)]
    seen = {}
    with ThreadPoolExecutor(8) as ex:
        for r in ex.map(one, sorted(files)):
            for a, b, n, s, w in r:
                seen.setdefault((a, b), (n, s, w))
    out = ["%s -> %s: %d, %s  (%s)" % (a, b, n, s, w) for (a, b), (n, s, w) in sorted(seen.items()) if flt in a + b + w]
    print("\n".join(out))
    print(len(out), "pairs of classes with differing layouts")
    half = sorted(h for h in set(HALF) if flt in h)
    print("\n".join(half))
    print(len(half), "casts between pointer and int storage")


if __name__ == "__main__":
    main()

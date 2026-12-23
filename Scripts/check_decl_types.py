#!/usr/bin/env python3
"""Compare the native layouts of the classes that different files use in the declaration of one function.

A function is known by the address at the end of its name. Its `this`, parameters and result are the same
object in every file, so a field at one 32-bit offset must have one native offset in all the declared types.
  check_decl_types.py [FILTER]    # FILTER: part of a class, function or file name
Each line: address, position, the two classes, the first field that differs, number of differing fields, files.
Each class is compared with the largest one. Functions folded by the linker have unrelated users: those in
data/folded.json and those with more than 6 unrelated classes are left out (-a shows them).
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

REC = re.compile(r"^([ |`-]*)CXXRecordDecl \S+ .*? (?:class|struct) (\w+) definition")
FUN = re.compile(r"^([ |`-]*)(?:FunctionDecl|CXXMethodDecl) \S+ .*? (\w+_([0-9A-F]{6})) '([^']*)'")
PTR = re.compile(r"^(?:const )?(?:class |struct )?(\w+) (?:const )?[*&]$")


def split(sig):
    """'R (A, B)' -> [R, A, B]"""
    k = sig.find("(")
    out, depth, cur = [sig[:k].strip()], 0, ""
    for c in sig[k + 1:sig.rfind(")")]:
        depth += c in "(<"
        depth -= c in ")>"
        if c == "," and not depth:
            out.append(cur.strip())
            cur = ""
        else:
            cur += c
    return out + [cur.strip()]


def one(p):
    r = subprocess.run(["clang++", "-x", "c++", "-std=c++98", "-w", "-fms-extensions", "-fsyntax-only", "-ferror-limit=0", "-fno-color-diagnostics"]
                       + V.INC + ["-I" + os.path.dirname(p)] + V.G64 + ["-Xclang", "-ast-dump", p], capture_output=True, cwd=V.R)
    stack, uses = [], set()
    for l in r.stdout.decode("latin1").split("\n"):
        m = REC.match(l)
        if m:
            while stack and stack[-1][0] >= len(m[1]):
                stack.pop()
            stack.append((len(m[1]), m[2]))
            continue
        m = FUN.match(l)
        if not m:
            continue
        while stack and stack[-1][0] >= len(m[1]):
            stack.pop()
        if stack:
            uses.add((m[3], "this", stack[-1][1]))
        for i, t in enumerate(split(m[4])):
            t = PTR.match(t)
            if t and t[1] not in ("void", "char", "int", "short", "float", "long", "double", "unsigned"):
                uses.add((m[3], "arg %d" % i if i else "result", t[1]))
    rec = V.tu(p)[1]
    out = []
    for a, pos, c in uses:
        if c in rec:
            f = tuple(sorted((x[0], x[1], str(x[3])) for x in rec[c][0] if not V.PADN.match(str(x[3]))))
            if f:
                out.append((a, pos, c, f, os.path.relpath(p, V.R)))
    return out


def main():
    args = [a for a in sys.argv[1:] if a != "-a"]
    want, every = args[0] if args else "", "-a" in sys.argv
    folded = set(re.findall(r"\b([0-9A-Fa-f]{6})\b", open(os.path.join(V.R, "data/folded.json")).read().upper()))
    files = [p for p in glob.glob(os.path.join(V.R, "Source/*/*.cpp")) if "/host/" not in p and "/lib/" not in p]
    by = collections.defaultdict(dict)
    with ThreadPoolExecutor(6) as ex:
        for rows in ex.map(one, files):
            for a, pos, c, f, p in rows:
                by[a, pos].setdefault((c, f), p)
    seen, n = set(), 0
    for (a, pos), d in sorted(by.items()):
        if a in folded and pos == "this" and not every:
            continue
        items = sorted(d.items(), key=lambda x: -len(x[0][1]))
        if len({c for c, _ in d}) > 6 and pos == "this" and not every:
            continue
        for i, ((c1, f1), p1) in enumerate(items[:1]):
            at = {x[0]: x for x in reversed(f1)}
            for (c2, f2), p2 in items[i + 1:]:
                bad = [(at[x[0]], x) for x in f2 if x[0] in at and at[x[0]][1] != x[1]]
                if not bad or (c1, c2, p2) in seen:
                    continue
                seen.add((c1, c2, p2))
                x, y = bad[0]
                s = "%s %-6s %s / %s  +0x%X: %d %s, %d %s  (%d)  %s %s" % (a, pos, c1, c2, x[0], x[1], x[2], y[1], y[2], len(bad), p1, p2)
                if want in s:
                    print(s)
                    n += 1
    print("%d pairs differ" % n)
    return 1 if n else 0


if __name__ == "__main__":
    sys.exit(main())

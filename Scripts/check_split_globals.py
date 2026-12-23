#!/usr/bin/env python3
"""List globals that are read as one object in one place and by another name for its inner part elsewhere.

In the exe the parts lie next to each other; a native build makes one variable per name, so the object and its
parts are different memory. Looks for `(Type*)&g_name_ADDR` and `extern Type g_name_ADDR` where another named
global lies inside the 32-bit size of Type.
  check_split_globals.py [FILTER]
"""
import bisect
import collections
import glob
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import view_pads as V

NAME = re.compile(r"\b(g_\w+?_([0-9A-Fa-f]{6}))\b")
CAST = re.compile(r"\(\s*(?:const |volatile |struct |class )*(\w+)\s*\*\s*\)\s*\(?&\s*(g_\w+?_([0-9A-Fa-f]{6}))\b(?!\s*[\[\.])")
DECL = re.compile(r"^\s*extern\s+(?:const |volatile |struct |class )*(\w+\s*\**)\s*\b(g_\w+?_([0-9A-Fa-f]{6}))\s*((?:\[[^\]]*\])*)\s*;", re.M)
BASIC = {"char": 1, "short": 2, "int": 4, "float": 4, "double": 8, "PTRINT": 4, "unsigned": 4, "long": 4}
files = [p for p in glob.glob(V.R + "/Source/*/*.cpp") if not re.search("/(host|platform|lib)/", p)]
text = {p: open(p, encoding="latin1").read() for p in files + glob.glob(V.R + "/Source/**/*.hpp", recursive=True) if "/host/" not in p}
names = collections.defaultdict(set)
for s in text.values():
    for n, a in NAME.findall(re.sub(r"//[^\n]*", "", s)):
        names[int(a, 16)].add(n)
addrs = sorted(a for a in names if 0x61C000 <= a < 0x7A0000)


def one(p):
    s = re.sub(r"//[^\n]*", "", text[p])
    use = [(t, n, a, 1) for t, n, a in CAST.findall(s)]
    for t, n, a, dims in DECL.findall(s):
        t = t.replace(" ", "")
        k = 1
        for d in re.findall(r"\[([^\]]*)\]", dims):
            try:
                k *= int(eval(d)) if d.strip() else 1
            except Exception:
                pass
        use.append((t, n, a, k))
    if not use:
        return []
    out = []
    for t, n, a, k in use:
        z = (4 if t.endswith("*") else BASIC.get(t) or SIZE(p, t)) * k
        a = int(a, 16)
        i = bisect.bisect_right(addrs, a)
        inner = []
        while i < len(addrs) and addrs[i] < a + z:
            inner += sorted(names[addrs[i]])
            i += 1
        if inner:
            out.append((n, t + ("[%d]" % k if k > 1 else ""), z, inner, os.path.relpath(p, V.R)))
    return out


_rec = {}


def SIZE(p, t):
    if p not in _rec:
        _rec[p] = V.tu(p)[1]
    r = _rec[p].get(t)
    return r[1] if r else 0


flt = sys.argv[1] if len(sys.argv) > 1 else ""
seen = {}
with ThreadPoolExecutor(6) as ex:
    for r in ex.map(one, files):
        for n, t, z, inner, p in r:
            seen.setdefault((n, t, z), (inner, p))
k = 0
for (n, t, z), (inner, p) in sorted(seen.items()):
    s = "%s as %s (%d bytes) holds %s%s  %s" % (n, t, z, " ".join(inner[:6]), " ... %d" % len(inner) if len(inner) > 6 else "", p)
    if flt in s:
        print(s)
        k += 1
print("%d globals overlap others" % k)

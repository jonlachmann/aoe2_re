#!/usr/bin/env python3
"""rand.py ORIG.bin PORT.bin [BINARY]: compare two AOE_TEST_RAND files of world_test.cpp and name the functions around the
first random number that the original exe and the native build took in different places."""
import bisect, re, struct, subprocess, sys, os
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
orig, port = [[*struct.iter_unpack("<Ii", open(p, "rb").read())] for p in sys.argv[1:3]]
binary = sys.argv[3] if len(sys.argv) > 3 else os.path.join(R, "build/matched/aoe_native")
out = subprocess.run(["grep", "-rhoE", r"(MATCH|WIP|LIBRARY)_FUNC\(0x[0-9A-Fa-f]+\)", R + "/Source", "--include=*.cpp"], capture_output=True, text=True).stdout
funcs = sorted({int(x, 16) for x in re.findall(r"0x([0-9A-Fa-f]+)", out)})
va = lambda a: funcs[bisect.bisect_right(funcs, a) - 1]
cache = {}


def names(offsets):   # inline chain of each native caller, as the addresses in the names
    todo = sorted(set(offsets) - set(cache))
    if todo:
        t = subprocess.run(["atos", "-i", "-o", binary, "-l", "0x100000000"] + ["0x%x" % (0x100000000 + o - 1) for o in todo], capture_output=True, text=True).stdout
        for o, chunk in zip(todo, t.strip().split("\n\n") if "\n\n" in t else t.strip().split("\n")):
            cache[o] = chunk.replace("\n", " < ")
    return [cache[o] for o in offsets]


callers = sorted({c for c, _ in port})
for i in range(0, len(callers), 400):
    names(callers[i:i + 400])
same = lambda o, p: ("%06X" % va(o)).lower() in cache[p].lower()
n = min(len(orig), len(port))
bad = next((i for i in range(n) if orig[i][1] != port[i][1] or orig[i][1] >= 0 and not same(orig[i][0], port[i][0])), None)   # setting a seed is often a tail call: no caller to compare
print("%d numbers in the original, %d in the port" % (len(orig), len(port)))
if bad is None:
    print("the first %d are the same" % n)
for i in range(max(0, (bad or 0) - 6), min(n, bad + 5)) if bad is not None else []:
    print("%s%7d  orig %6d %06X in %06X   port %6d %s" % ("*" if i == bad else " ", i, orig[i][1], orig[i][0], va(orig[i][0]), port[i][1], cache[port[i][0]][:150]))

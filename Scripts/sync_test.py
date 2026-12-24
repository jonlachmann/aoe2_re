#!/usr/bin/env python3
"""Compare the state files of the machines of one network game (AOE_TEST_SYNC): every world time both have must have the
same random number and the same hash. Usage: sync_test.py FILE FILE..."""
import sys
def load(path):
    d = {}
    for line in open(path):
        f = line.split()
        if len(f) == 9 and f[1] == "time":   # 0 time T random R objects N hash H
            d[int(f[2])] = (f[4] if f[2] != "0" else "", f[6], f[8])   # the first turn sets the common seed
    return d
files = [load(p) for p in sys.argv[1:]]
bad = 0
for path, other in zip(sys.argv[2:], files[1:]):
    both = sorted(set(files[0]) & set(other))
    diff = [t for t in both if files[0][t] != other[t]]
    print("%s: %d and %d updates, %d at the same world time, up to %d ms; %s" % (path, len(files[0]), len(other), len(both), both[-1] if both else 0,
          "first difference at %d: %s and %s" % (diff[0], files[0][diff[0]], other[diff[0]]) if diff else "all the same"))
    bad |= bool(diff) or len(both) < 10
sys.exit(bad)

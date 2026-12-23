#!/usr/bin/env python3
"""Check that classes sharing a `*_fields.inc` list have its fields at the same offsets.

Several views of one object (the class, the class of its constructor, of its destructor) include one
field list, each after its own idea of the base class. In the 32-bit build matching proves the offsets;
in a 64-bit build one base with a pad of the wrong size shifts the whole list, and the views then
overwrite each other's fields. Reads the record layouts of every TU from clang.

  check_fields.py [FILTER]    # FILTER: a regular expression on the name of the .inc; exit 1 on a mismatch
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

R = V.R


def users(inc):
    """{class: file} of the classes whose body includes this list"""
    out, tail = {}, re.compile(r'#\s*include\s+"[^"]*\b%s"' % re.escape(os.path.basename(inc)))
    for p in FILES:
        s = TEXT[p]
        for m in tail.finditer(s):
            head = None
            for c in re.finditer(r"^\s*(?:class|struct)\s+(\w+)[^;{}()]*\{", s[:m.start()], re.M):
                head = c
            if head:
                out[head[1]] = p
    return out


def fields(inc):
    s = re.sub(r"//.*|/\*.*?\*/", "", open(inc, encoding="latin1").read())
    return [m[1] for m in re.finditer(r"(\w+)\s*(?:\[[^;]*\])?\s*(?::\s*\d+\s*)?;", s)]


def layout(tu):
    r = subprocess.run(V.BASE + V.G64 + [tu], capture_output=True)
    return V.parse(r.stdout.decode("latin1"))


def main():
    global FILES, TEXT
    FILES = [p for e in ("cpp", "hpp") for p in glob.glob(R + "/Source/**/*." + e, recursive=True) if "/lifted/" not in p]
    TEXT = {p: open(p, encoding="latin1").read() for p in FILES}
    flt = re.compile(sys.argv[1]) if len(sys.argv) > 1 else None
    incs = {i: (users(i), fields(i)) for i in sorted(glob.glob(R + "/Source/**/*_fields.inc", recursive=True)) if not flt or flt.search(i)}
    want = {c for u, _ in incs.values() for c in u}
    tus = [p for p in FILES if p.endswith(".cpp") and "/host/" not in p and "/platform/" not in p]
    seen = collections.defaultdict(dict)                 # class: {field: offset}
    with ThreadPoolExecutor(8) as ex:
        for recs in ex.map(layout, tus):
            for c in want & recs.keys():
                for f in recs[c][0]:
                    seen[c].setdefault(f[-1], f[0])
    bad = 0
    for inc, (cls, names) in incs.items():
        first = next((n for n in names if sum(n in seen[c] for c in cls) == sum(bool(seen[c]) for c in cls)), None)
        at = collections.defaultdict(list)
        for c in cls:
            if first in seen[c]:
                at[seen[c][first]].append(c)
        if len(at) > 1:
            bad += 1
            print("%s: %s is at %s" % (os.path.relpath(inc, R + "/Source"), first, "; ".join(
                "%d in %s" % (o, ", ".join(sorted(c))) for o, c in sorted(at.items()))))
    print("%d field lists, %d at differing offsets" % (len(incs), bad))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()

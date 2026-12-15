#!/usr/bin/env python3
"""Structure health metrics for the readable track (the S-pass numbers).

  ./venv/bin/python Scripts/structure_report.py            # summary
  ./venv/bin/python Scripts/structure_report.py --views    # + view classes per TU
  ./venv/bin/python Scripts/structure_report.py --dups     # + duplicated class names

- views: MATCH bodies defined on a class that is only defined in a .cpp
  (a TU-local view) instead of a class with a header definition.
- dups: class/struct names defined in more than one file.
- stubs: weak native stubs in Scripts/matched_stubs.cpp (calls with no native body).
"""
import collections, os, re, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CLS = re.compile(r'^\s*(?:class|struct)\s+(?:__declspec\([^)]*\)\s+)?([A-Za-z_]\w*)\s*(?::[^{;]*)?\{', re.M)
MARK = re.compile(r'(MATCH|WIP)_FUNC\(0x([0-9A-Fa-f]+)\)')
QUAL = re.compile(r'([A-Za-z_]\w*)::~?[A-Za-z_]\w*\s*\(')


def scan(root):
    hdr, defs, bodies = set(), collections.defaultdict(set), []
    for d, _, fs in os.walk(os.path.join(root, "Source")):
        if "/lifted" in d or "/verified" in d:
            continue
        for f in fs:
            if not f.endswith((".cpp", ".hpp", ".h")):
                continue
            p = os.path.join(d, f)
            rel = os.path.relpath(p, os.path.join(root, "Source"))
            t = open(p, errors="replace").read()
            for n in CLS.findall(t):
                defs[n].add(rel)
                if not f.endswith(".cpp"):
                    hdr.add(n)
            if f.endswith(".cpp"):
                L = t.splitlines()
                for i, l in enumerate(L):
                    m = MARK.match(l)
                    if m:
                        q = QUAL.search(" ".join(L[i + 1:i + 3]))
                        bodies.append((m.group(1), q.group(1) if q else None, rel))
    return hdr, defs, bodies


def main():
    hdr, defs, bodies = scan(R)
    kinds, views = collections.Counter(), collections.Counter()
    for k, q, rel in bodies:
        if k != "MATCH":
            continue
        if q is None:
            kinds["free"] += 1
        elif q in hdr:
            kinds["header"] += 1
        else:
            kinds["view"] += 1
            views[(q, rel)] += 1
    dups = {n: v for n, v in defs.items() if len(v) > 1}
    stubs = 0
    sp = os.path.join(R, "Scripts", "matched_stubs.cpp")
    if os.path.exists(sp):
        stubs = open(sp, errors="replace").read().count("weak")
    print(f"MATCH bodies: header-class {kinds['header']}, view {kinds['view']}, free {kinds['free']}")
    print(f"view classes carrying MATCH bodies: {len(views)}")
    print(f"class names defined in >1 file: {len(dups)}")
    print(f"native weak stubs: {stubs}")
    if "--views" in sys.argv:
        per = collections.Counter()
        for (q, rel), n in views.items():
            per[rel] += n
        for rel, n in per.most_common():
            print(f"  {n:4d}  {rel}")
    if "--dups" in sys.argv:
        for n in sorted(dups):
            print(f"  {n}: {', '.join(sorted(dups[n]))}")


if __name__ == "__main__":
    main()

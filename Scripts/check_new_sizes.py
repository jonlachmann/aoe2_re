#!/usr/bin/env python3
"""List `new View()` calls that allocate less than the real class needs in a 64-bit build.

A caller often allocates through its own small class with the right 32-bit size. Natively the size is
sizeof(View), which must be at least the size of every class that uses the object: the class whose
constructor runs and the other classes that set the same vtable. The same goes for local objects: a view
on the stack must have room for the class whose methods it is passed to. Needs build/matched/*.ll and bind.json.
  check_new_sizes.py            # exit 1 if any are left
"""
import collections
import glob
import json
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import view_pads as V

B = V.R + "/build/matched/"


def main():
    bind = json.load(open(B + "bind.json"))
    news = collections.defaultdict(set)                      # ctor symbol -> (size, file)
    local = collections.defaultdict(set)                     # method symbol -> (view on the stack, file)
    for p in glob.glob(B + "Source_*.ll"):
        at = {}
        for l in open(p, encoding="latin1"):
            if l.startswith("define"):
                at, on = {}, {}
            m = re.search(r'(%\S+) = alloca %"?(?:class|struct)\.([\w:]+)"?,', l)
            if m:
                on[m[1]] = m[2]
            m = re.search(r"@(_ZN\w+)\(ptr[^%,]*(%[\w.]+)", l)
            if m and m[2] in on:
                local[m[1]].add((on[m[2]], os.path.basename(p)[7:-3]))
            m = re.search(r"(%\S+) = .*@_Znwm\(i64 noundef (\d+)\)", l)
            if m:
                at[m[1]] = int(m[2])
            m = re.search(r"@(_ZN\w+?C[12]E\w*)\(ptr[^%]*(%[\w.]+)", l)
            if m and m[2] in at:
                news[m[1]].add((at[m[2]], os.path.basename(p)[7:-3]))
    # the class of each constructor body, and the classes per vtable
    files = [p for p in glob.glob(V.R + "/Source/**/*.cpp", recursive=True) if not re.search("/(lifted|host|platform|crt)/", p)]
    vt, of = collections.defaultdict(set), {}
    for p in files + [q for q in glob.glob(V.R + "/Source/**/*.hpp", recursive=True) if "/lifted/" not in q]:
        s = open(p, encoding="latin1").read()
        for m in re.finditer(r"^(?:MATCH|WIP)_FUNC\(0x([0-9A-F]+)\)\n[^\n;]*?(\w+)::(~?\w+)\(", s, re.M):
            v = re.search(r"SET_VTABLE\(this, ([0-9A-F]{6})\)", s[m.end():(s.find("\n}", m.end()) + 1) or None])
            if v:
                vt[v[1]].add(m[2])
                of[m[2]] = v[1]
        for m in re.finditer(r"// vtable 0x([0-9A-F]{6})[^\n]*\n(?:\s*//[^\n]*\n)*(?:class|struct) (\w+)", s):
            vt[m[1]].add(m[2])
    rec = {}
    with ThreadPoolExecutor(8) as ex:
        for r in ex.map(lambda p: V.tu(p)[1], files):
            for c, x in r.items():
                if c not in rec or x[2] > rec[c][2]:
                    rec[c] = x
    out, unknown = [], 0
    for sym, uses in sorted(news.items()):
        d = bind.get(sym) or bind.get(sym.replace("C1E", "C2E")) or {}
        cls = (d.get("body") or "").split("::")[0].split(" ")[-1]
        if not cls:
            m = re.match(r"_ZN(\d+)(\w+)", sym)
            cls = m[2][:int(m[1])]
        unknown += cls not in of
        same = [c for c in {cls} | vt.get(of.get(cls), set()) if c in rec]
        if not same:
            continue
        guest = rec[cls][1] if cls in rec else 0
        for size, f in sorted(uses):
            for c in same:
                if rec[c][2] > size and rec[c][1] >= guest:
                    out.append("%s: %s allocates %d, %s needs %d (32-bit size 0x%X)" % (f, sym, size, c, rec[c][2], rec[c][1]))
    for sym, uses in sorted(local.items()):
        cls = ((bind.get(sym) or {}).get("body") or "").split("(")[0].rpartition("::")[0].split(" ")[-1]
        same = {c for c in {cls} | vt.get(of.get(cls), set()) if c in rec}
        for view, f in sorted(uses):
            for c in same:
                if view in rec and view != c and rec[c][2] > rec[view][2] and rec[c][1] <= rec[view][1]:
                    out.append("%s: local %s has %d bytes, %s in %s needs %d (32-bit 0x%X, 0x%X)" % (
                        f, view, rec[view][2], c, bind[sym]["body"].split("(")[0], rec[c][2], rec[view][1], rec[c][1]))
    print("\n".join(dict.fromkeys(out)))
    print("%d too small, %d constructors looked at, %d without a known class" % (len(out), len(news), unknown))
    sys.exit(1 if out else 0)


if __name__ == "__main__":
    main()

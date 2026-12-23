#!/usr/bin/env python3
"""List struct types that describe the same rows but have different native sizes.

Two views of one class may point to the same array through their own row structs. Both have the right 32-bit
size; if one of them hides a pointer in a pad, its native size is too small and rows[i] lands in the wrong
place. Types are taken as the same when pointers to them stand at the same offset of the same class (or of
types already taken as the same). Reads data/types/layouts.json (Scripts/types/collect.py).
  check_rows.py [-a] [FILTER]     -a: also pairs where no row struct is ever indexed (32-bit size > 0x400)
"""
import collections, json, re, sys
import os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import view_pads as V
from concurrent.futures import ThreadPoolExecutor

PTR = re.compile(r"^(?:class |struct )?([\w:]+) \*+$")


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("-")]
    db = json.load(open(V.R + "/data/types/layouts.json"))
    tus = sorted({t for v in db["views"].values() for t in v["tus"]})
    with ThreadPoolExecutor(8) as ex:
        lay = dict(ex.map(V.tu, tus))
    # type name -> {(size32, size64)} and its pointer fields; one name can be several types in several files
    typ = {}
    for t, d in lay.items():
        for n, (fs, a, b) in d.items():
            typ.setdefault((n, a, b), ([], set()))
            typ[n, a, b][1].add(t)
            typ[n, a, b][0].extend((o, m[1], ty.count("*"), t) for o, _, ty, _, _ in fs if (m := PTR.match(ty)))
    cls = {v["name"]: v["class"] for v in db["views"].values() if v.get("class") and v.get("confidence", 1) >= 0.5}
    cls.update({k: v for k, v in V.OVER.items() if v != "-"})
    top = {x: c for c in ("RGE_Static_Object", "RGE_Master_Static_Object", "RGE_Player", "RGE_Game_World", "RGE_Map",
                          "RGE_Base_Game", "RGE_Scenario") for x in V.DOWN[c]}
    up = {}

    def find(x):
        while up.get(x, x) != x:
            x = up[x]
        return x
    for k in typ:
        c = cls.get(k[0], k[0])
        c = top.get(c, c)
        if ("cls", c) != k:
            up[k] = find(("cls", c)) if k[1] > 0 else k
    first = collections.defaultdict(set)                    # (class, offset, stars) -> types pointed to
    for k, (fs, _) in typ.items():
        c = cls.get(k[0], k[0])
        for o, to, stars, t in fs:
            if to in lay[t]:
                first[("cls", top.get(c, c)), o, stars].add((to, lay[t][to][1], lay[t][to][2], t))
    for _ in range(6):
        at, n = collections.defaultdict(list), 0
        for k, (fs, _) in typ.items():
            for o, to, stars, t in fs:
                d = lay[t].get(to)
                if d:
                    at[find(k), o, stars].append((to, d[1], d[2]))
        for ks in at.values():
            for k in ks[1:]:
                a, b = find(ks[0]), find(k)
                if a != b:
                    up[a] = b
                    n += 1
        if not n:
            break
    group = collections.defaultdict(set)
    for (o32), ks in at.items():
        for k in ks:
            group[o32, k[1]].add(k)
    seen, out = set(), []
    for (o, a), ks in group.items():
        if len({k[2] for k in ks}) < 2 or a < 8 or (a > 0x400 and "-a" not in sys.argv):
            continue
        big = max(k[2] for k in ks)
        good = sorted(k[0] for k in ks if k[2] == big)[:3]
        for k in sorted(ks):
            if k[2] != big and k not in seen:
                seen.add(k)
                f = sorted(typ[k][1])[0].replace("Source/", "")
                if not args or any(x in f + k[0] for x in args):
                    out.append("%s: %s (0x%X) has %d bytes, %s %d" % (f, k[0], a, k[2], "/".join(good), big))
    print("\n".join(sorted(out)))
    print(len(out), "row types with a different native size")
    # the same types field by field: a field that two of them name must have one native place
    say = {}
    for (g, o, stars), ks in first.items():
        votes = collections.defaultdict(lambda: collections.defaultdict(set))
        for to, _, _, t in ks:
            for o32, o64, ty, n, _ in lay[t][to][0]:
                if not V.PADN.match(n) and n != "(vptr)":
                    votes[o32][o64].add((to, n, t, ty))
        for o32, v in votes.items():
            if len(v) > 1:
                good = max(v, key=lambda x: (len(v[x]), x))
                for o64, who in v.items():
                    for to, n, t, ty in who if o64 != good else ():
                        w = sorted(v[good])[0]
                        say[to, n] = "%s: %s.%s (+0x%X) is at %d, %s.%s at %d (both at %s +0x%X)" % (
                            t.replace("Source/", ""), to, n, o32, o64, w[0], w[1], good, g[1], o)
    say = [x for x in say.values() if not args or any(a in x for a in args)]
    print("\n".join(sorted(say)))
    print(len(say), "fields with two native places")


if __name__ == "__main__":
    main()

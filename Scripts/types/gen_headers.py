#!/usr/bin/env python3
"""Canonical class headers from the binary's layout inference (cleanup batches,
docs/type_consolidation.md "Cleanup batches").

Builds on infer.py (data/types/inferred.json) and collect.py (data/types/layouts.json):

  rank      classes by how many WIP functions use them (their own methods plus WIP bodies
            naming the class or a view mapped to it; measure.py), then by member count.
  augment   every inferred field with confidence >= --min-conf (default 0.8) and a C type
            (float/double, char/short/int signed by movsx / unsigned by movzx, pointers: the
            target class when infer.py names one that has an authoritative header, else
            void*; vptr/code-address/untyped fields are left out) becomes a candidate of the
            class's merged field at that offset in a copy of layouts.json
            (build/types/layouts_gen.json). The candidate is a "view" with confidence 1.0, so
            fill_headers.py prefers it over weakly mapped views; its name is the strong views'
            name when one has the same kind there, else the most common non-placeholder name
            of the weak views of the same kind, else f_<off>.
  fill      fill_headers.py --layouts build/types/layouts_gen.json --only <the batch's headers>
            adds the fields where the header has room (pads nothing references, alignment
            gaps), checks the clang record layout before/after and gates (native, full
            match.py, check_calls; failing headers backed off).

  gen_headers.py --rank [--top 40]                 # the WIP ranking with coverage
  gen_headers.py --classes A,B --plan              # what would be added
  gen_headers.py --classes A,B --gate [--json F]   # edit + gate (TYPES_ALLOW_REPO=1 in a worktree)

Not done here (needs judgement, see the doc): growing a header to the inferred sizeof,
type fixes of existing fields, classes without a header (collect.py generates those and
migrate.py installs them), hierarchy splits (rename.py).
"""
import argparse
import collections
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import collect as K   # noqa: E402
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import classnames as CN

INT_TYPES = {"char", "unsigned char", "short", "unsigned short", "int", "unsigned int"}


def ctype_of(f, auth_classes):
    k, t, sz = f["kind"], f["type"], f.get("size") or 4
    if k == "float":
        return {4: "float", 8: "double"}.get(sz)
    if k == "int":
        base = t.split(" (")[0].split(" ->")[0].strip()
        if base in INT_TYPES and K.kind_of(base) == "int":
            return base
        return None
    if k == "ptr" and sz == 4:
        m = re.match(r"^(\w+)\*", t)
        if m and m.group(1) in auth_classes:
            return m.group(1) + " *"
        return "void *"
    return None


def augment(L, I, classes, min_conf):
    LC = L["classes"]
    auth = {X for X, c in LC.items() if c.get("authoritative")}
    L["views"]["<inferred>"] = {"confidence": 1.0, "bare": "<inferred>", "file": "data/types/inferred.json",
                                "class": None, "fields": [], "methods": [], "bases": []}
    stats = {}
    for X in classes:
        c, lc = I["classes"].get(X), LC.get(X)
        if not c or not lc:
            continue
        byoff = {f["off"]: f for f in lc["fields"]}
        n = 0
        for f in c["fields"]:
            if f["conf"] < min_conf:
                continue
            ct = ctype_of(f, auth)
            if not ct:
                continue
            sz = f.get("size") or 4
            kind = K.kind_of(ct)
            mf = byoff.get(f["off"])
            name = None
            if mf:
                strong = collections.Counter()
                weak = collections.Counter()
                for cand in mf.get("candidates", []):
                    if cand["name"] == "<cast>" or K.PLACEHOLDER.match(cand["name"]) or \
                            K.kind_of(cand["ctype"]) != kind or cand["size"] != sz:
                        continue
                    conf = max([L["views"].get(v, {}).get("confidence", 0) for v in cand["views"]] or [0])
                    (strong if conf >= 0.6 else weak)[cand["name"]] += cand.get("tus", 1)
                pick = strong or weak
                if pick:
                    name = pick.most_common(1)[0][0]
            cand = {"at": ["data/types/inferred.json"], "ctype": ct, "name": name or "f_%x" % f["off"], "size": sz,
                    "tus": 1, "views": ["<inferred>"]}
            if mf:
                mf["candidates"] = [cand] + mf.get("candidates", [])
            else:
                nf = {"aliases": [], "candidates": [cand], "ctype": ct, "in_base": False,
                      "name": name or "f_%x" % f["off"], "off": f["off"], "size": sz}
                lc["fields"].append(nf)
                byoff[f["off"]] = nf
            n += 1
        lc["fields"].sort(key=lambda x: x["off"])
        stats[X] = n
    return stats


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", default=os.path.abspath(os.path.join(HERE, "..", "..")))
    ap.add_argument("--classes", help="comma list (default: the --top WIP-ranked classes with a header)")
    ap.add_argument("--top", type=int, default=10)
    ap.add_argument("--skip", default="", help="comma list of headers to leave alone")
    ap.add_argument("--min-conf", type=float, default=0.8)
    ap.add_argument("--rank", action="store_true", help="print the ranking only")
    ap.add_argument("--plan", action="store_true")
    ap.add_argument("--gate", action="store_true")
    ap.add_argument("--json")
    a = ap.parse_args()
    root = os.path.abspath(a.root)
    L = json.load(open(os.path.join(root, "data/types/layouts.json")))
    I = json.load(open(os.path.join(root, "data/types/inferred.json")))
    fm = CN.function_map(root)
    import measure
    rank, users = measure.wip_classes(fm, L, I)
    if a.rank:
        for X in rank[:a.top]:
            print("%-28s wips %3d members %4d header %s" % (
                X, len(users[X]), I["classes"].get(X, {}).get("members", 0),
                (L["classes"].get(X, {}).get("authoritative") or {}).get("file", "-")))
        return
    if a.classes:
        sel = a.classes.split(",")
    else:
        sel = [X for X in rank if (L["classes"].get(X, {}).get("authoritative"))][:a.top]
    stats = augment(L, I, sel, a.min_conf)
    out = os.path.join(root, "build", "types", "layouts_gen.json")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    json.dump(L, open(out, "w"))
    skip = set(filter(None, a.skip.split(",")))
    headers = sorted({L["classes"][X]["authoritative"]["file"] for X in sel
                      if L["classes"].get(X, {}).get("authoritative")} - skip)
    print("classes: " + ", ".join("%s (+%d candidates)" % (X, stats.get(X, 0)) for X in sel))
    cmd = [sys.executable, os.path.join(HERE, "fill_headers.py"), "--root", root, "--layouts", out]
    for h in headers:
        cmd += ["--only", h]
    cmd += ["--plan"] if a.plan else (["--gate"] if a.gate else [])
    if a.json:
        cmd += ["--json", a.json]
    sys.exit(subprocess.call(cmd))


if __name__ == "__main__":
    main()

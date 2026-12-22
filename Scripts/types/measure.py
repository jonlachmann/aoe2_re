#!/usr/bin/env python3
"""Type-cleanup metrics (docs/type_consolidation.md, "Cleanup batches").

    ./venv/bin/python Scripts/types/measure.py [--json OUT] [--top N] [--classes A,B]

Reads data/types/layouts.json (collect.py) and data/types/inferred.json (infer.py); re-run
both first. Prints:
  views / unmapped views / byte-offset casts (collect.py summary), pointer casts and
  `*(int*)&` workarounds (token scan of Source/, not lifted/ or host/), inferred-vs-source
  disagreements by severity (headers), the unit-hierarchy views left and the action classes
  whose definition derives from C_vt61D2C0 (docs/unit_vtable.md), and per WIP-touched class the
  share of the bytes the binary accesses (infer.py fields) that the class's definition declares
  with a typed (non-pad) field.
WIP-touched classes: function_map state wip, ranked by how many WIP bodies use the class (its
own methods, plus bodies naming the class or a view mapped to it), then by member count.
"""
import argparse
import collections
import json
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import classnames as CN

MARK = re.compile(r"^\s*(MATCH_FUNC|WIP_FUNC)\s*\(\s*(0x[0-9A-Fa-f]+)", re.M)
PTR_CAST = re.compile(r"\(\s*(?:const\s+)?(?:struct\s+|class\s+|unsigned\s+)?[A-Za-z_]\w*(?:::\w+)*\s*\*+\s*\)")
INT_AMP = re.compile(r"\*\s*\(\s*(?:int|unsigned int|DWORD|unsigned long|long)\s*\*\s*\)\s*&")
IDENT = re.compile(r"\b[A-Za-z_]\w*\b")
COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)


def src_files():
    for d, _, fs in os.walk(os.path.join(ROOT, "Source")):
        rel = os.path.relpath(d, ROOT)
        if rel.startswith(("Source/lifted", "Source/host")):
            continue
        for f in fs:
            if f.endswith((".cpp", ".hpp", ".h", ".c")):
                yield os.path.join(d, f)


def wip_bodies(fm):
    """address -> body text of every WIP function (marker to next marker)."""
    wips = {int(f["address"], 16) for f in fm if f["state"] == "wip"}
    out = {}
    for p in src_files():
        if not p.endswith((".cpp", ".c")):
            continue
        t = open(p, errors="replace").read()
        ms = list(MARK.finditer(t))
        for i, m in enumerate(ms):
            a = int(m.group(2), 16)
            if m.group(1) == "WIP_FUNC" and a in wips:
                end = ms[i + 1].start() if i + 1 < len(ms) else len(t)
                out[a] = COMMENT.sub(" ", t[m.end():end])
    return out


def wip_classes(fm, L, I):
    LC, V = L["classes"], L["views"]
    name2cls = {}
    for k, v in V.items():
        if v.get("class") and v.get("confidence", 0) >= 0.6:
            name2cls.setdefault(v["bare"], collections.Counter())[v["class"]] += 1
    for X in LC:
        name2cls.setdefault(X, collections.Counter())[X] += 100
    resolve = {n: c.most_common(1)[0][0] for n, c in name2cls.items()}
    byaddr = {int(f["address"], 16): f for f in fm}
    users = collections.defaultdict(set)
    for a, body in wip_bodies(fm).items():
        own = byaddr.get(a, {}).get("class")
        if own:
            users[own].add(a)
        for tok in set(IDENT.findall(body)):
            X = resolve.get(tok)
            if X:
                users[X].add(a)
    mem = {X: c.get("members", 0) for X, c in I["classes"].items()}
    rank = sorted(users, key=lambda X: (-len(users[X]), -mem.get(X, 0), X))
    return rank, users


def header_leaves(X, L):
    """typed leaves of X's definition: the authoritative header, else Source/types/<m>/<X>.h."""
    import infer
    col = infer._collect_mod()
    LC, V = L["classes"], L["views"]
    lc = LC.get(X)
    key = None
    if lc and lc.get("authoritative") and lc["authoritative"]["key"] in V:
        key = lc["authoritative"]["key"]
    else:
        for k, v in V.items():
            if v["bare"] == X and v["file"].startswith("Source/types/"):
                key = k
                break
    if not key:
        return None, None
    return infer.flatten(V, key, 0, col), V[key].get("size")


def coverage(X, L, I):
    c = I["classes"].get(X)
    if not c or not c["fields"]:
        return None
    leaves, hs = header_leaves(X, L)
    acc = set()
    for f in c["fields"]:
        acc.update(range(f["off"], f["off"] + max(f.get("size") or 1, 1)))
    if leaves is None:
        return {"accessed": len(acc), "declared": 0, "share": 0.0, "hdr_size": None,
                "sizeof": c.get("sizeof")}
    typed = set()
    for off, size, es, kind, name, ct, pad in leaves:
        if pad or kind == "rec" and False:
            continue
        typed.update(range(off, off + max(size, 1)))
    dec = len(acc & typed)
    return {"accessed": len(acc), "declared": dec, "share": round(dec / len(acc), 3) if acc else None,
            "hdr_size": hs, "sizeof": c.get("sizeof")}


def scan_source():
    casts = intamp = 0
    for p in src_files():
        t = COMMENT.sub(" ", open(p, errors="replace").read())
        casts += len(PTR_CAST.findall(t))
        intamp += len(INT_AMP.findall(t))
    return casts, intamp


UNIT_CHAIN = tuple(CN.R(x) for x in ("C_vt627094", "C_vt61CE24", "C_vt627844", "C_vt627428"))
UNIT_SIDE = tuple(CN.R(x) for x in ("C_vt61DA40", "C_vt621A28", "C_vt61E328", "C_vt621518", "C_vt6205D0", "C_vt627D4C"))
ACTION_BASE = CN.R("C_vt61D2C0")


def unit_metrics(L, I):
    """Views left of the unit hierarchy (collect.py's unit-family evidence), and the action
    classes (infer.py: base C_vt61D2C0) whose source definition derives from C_vt61D2C0."""
    V, LC = L["views"], L["classes"]
    left = collections.Counter()
    poly = 0
    for k, v in V.items():
        if v.get("class") in UNIT_CHAIN + UNIT_SIDE and v["name"] not in UNIT_CHAIN + UNIT_SIDE \
                and any("unit family" in e for e in v.get("evidence") or []) and v.get("scope") == "top":
            left[v["class"]] += 1
            poly += bool(v.get("vslots"))
    acts = sorted(X for X, c in I["classes"].items() if c.get("base") == ACTION_BASE)
    defs = {}
    for k, v in V.items():
        if v["name"] in LC and v["name"] == v["bare"] and v.get("scope") == "top":
            defs.setdefault(v["name"], v)

    def derives(X, depth=0):
        v = defs.get(X)
        if not v or depth > 8:
            return False
        return any(b["type"] == ACTION_BASE or derives(b["type"], depth + 1) for b in v["bases"])
    on = [X for X in acts if derives(X)]
    return {"unit_views_left": sum(left.values()), "unit_views_left_polymorphic": poly,
            "unit_views_left_by_class": dict(left), "action_classes": len(acts), "actions_on_base": len(on),
            "actions_on_base_list": on}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--json")
    ap.add_argument("--top", type=int, default=30)
    ap.add_argument("--classes", help="comma list: report coverage for these instead of the top WIP classes")
    a = ap.parse_args()
    L = json.load(open(os.path.join(ROOT, "data/types/layouts.json")))
    I = json.load(open(os.path.join(ROOT, "data/types/inferred.json")))
    fm = CN.function_map(ROOT)
    s = L["summary"]
    casts, intamp = scan_source()
    sev = collections.Counter(d["sev"] for d in I["disagreements_header"])
    kinds = collections.Counter(d["kind"] for d in I["disagreements_header"] if d["sev"] in ("high", "medium"))
    rank, users = wip_classes(fm, L, I)
    sel = a.classes.split(",") if a.classes else rank[:a.top]
    cov = {X: coverage(X, L, I) for X in sel}
    res = {"views": s["views"], "unmapped_views": s["unmapped_views"], "byte_offset_casts": s["harvested"],
           "pointer_casts": casts, "int_amp": intamp,
           "disagreements": dict(sev), "disagreement_kinds_hm": dict(kinds),
           "wip_rank": [(X, len(users[X]), I["classes"].get(X, {}).get("members", 0)) for X in rank[:a.top]],
           "coverage": cov}
    um = unit_metrics(L, I)
    res.update(um)
    print("views %d, unmapped %d, byte-offset casts %d, pointer casts %d, *(int*)& %d" %
          (s["views"], s["unmapped_views"], s["harvested"], casts, intamp))
    print(("unit views left %d (%d polymorphic; %s), action classes on " + ACTION_BASE + " %d/%d") % (
        um["unit_views_left"], um["unit_views_left_polymorphic"],
        ", ".join("%s %d" % kv for kv in sorted(um["unit_views_left_by_class"].items())),
        um["actions_on_base"], um["action_classes"]))
    print("header disagreements: " + ", ".join("%s %d" % kv for kv in sorted(sev.items())))
    print("%-28s %5s %5s %9s %9s %7s" % ("class", "wips", "memb", "sizeof", "hdr", "typed"))
    for X in sel:
        c = cov[X] or {}
        print("%-28s %5d %5d %9s %9s %7s" % (
            X, len(users.get(X, ())), I["classes"].get(X, {}).get("members", 0),
            hex(c["sizeof"]) if c.get("sizeof") else "-", hex(c["hdr_size"]) if c.get("hdr_size") else "-",
            "%d/%d" % (c["declared"], c["accessed"]) if c else "-"))
    if a.json:
        json.dump(res, open(a.json, "w"), indent=1)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Canonical virtual-slot table of the unit hierarchy (docs/unit_vtable.md).

    ./venv/bin/python Scripts/types/vslots.py [--log build/match_base.log] [--md docs/unit_vtable.md]

Inputs: the original's vtables (AOE_BIN) for every class of the hierarchy (C_vt627094 static
object -> C_vt61DA40 animated -> C_vt621A28 moving -> C_vt61CE24 action -> C_vt61E328 combat ->
C_vt627844 creatable -> C_vt627428 building, plus the side branches C_vt627D4C, C_vt6205D0,
C_vt621518), data/types/layouts.json (collect.py: every view mapped to the hierarchy, with its
clang vftable), and a full match.py log (the symbol of every MATCH/WIP body, keyed by address).

Per slot index: the address each class's vtable holds, the class that introduces the slot,
the symbol of every implementation the source has (MATCH/WIP), the name/signature each
canonical header declares, and every name the views use (with how many views, which
signatures). Canonical name, in order:
  1. the MATCH/WIP body name of the introducing class's implementation, when it is descriptive
     (not a shared stub that fills several slots, not M_/Get_/F_/sub_ style);
  2. else the shallowest override with a descriptive MATCH/WIP name;
  3. else the name the canonical header already declares, when descriptive;
  4. else Slot_<OFF>.
Overrides keep their own `_ADDR` names (non-virtual bodies). The table says, per slot, whether the
header already uses the canonical name and what a rename would touch.

Writes data/types/unit_vslots.json and the markdown table.
"""
import argparse
import collections
import json
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXE = os.path.abspath(os.environ.get("AOE_BIN") or os.path.join(ROOT, "reference", "AOE2.EXE"))

# main chain, then side branches (binary levels; the source folds 0x61DA40/0x621A28 into
# C_vt61CE24 and 0x61E328 into C_vt627844)
LEVELS = ["C_vt627094", "C_vt61DA40", "C_vt621A28", "C_vt61CE24", "C_vt61E328", "C_vt627844", "C_vt627428"]
SIDE = ["C_vt627D4C", "C_vt6205D0", "C_vt621518"]
ROLE = {"C_vt627094": "static object (type 10)", "C_vt61DA40": "animated (20)", "C_vt621A28": "moving (30)",
        "C_vt61CE24": "action (40)", "C_vt61E328": "combat (50)", "C_vt627844": "creatable (70)",
        "C_vt627428": "building (80)", "C_vt627D4C": "tribe static", "C_vt6205D0": "doppelganger (25)",
        "C_vt621518": "missile (60)"}
SOURCE_CHAIN = ["C_vt627094", "C_vt61CE24", "C_vt627844", "C_vt627428"]
SRC_OF_LEVEL = {"C_vt627094": "C_vt627094", "C_vt61DA40": "C_vt61CE24", "C_vt621A28": "C_vt61CE24",
                "C_vt61CE24": "C_vt61CE24", "C_vt61E328": "C_vt627844", "C_vt627844": "C_vt627844",
                "C_vt627428": "C_vt627428"}
GENERIC = {"m", "f", "fn", "get", "set", "sub", "wrap", "slot", "v", "vt", "vat", "u", "s", "x", "call",
           "ret", "nop", "stub", "base", "t", "w", "g", "k", "n", "a", "b", "c", "d", "e", "h", "uv",
           "uvslot", "vslot", "pad", "dummy", "unk", "func", "method", "virt"}
SYM = re.compile(r"^(MATCH|WIP)_FUNC (0x[0-9A-F]+) (\S+): ")
ADDR = re.compile(r"_([0-9A-Fa-f]{6})$")
OFFNAME = re.compile(r"_(?:0x)?([0-9A-Fa-f]{1,3})$")


def demangle(sym):
    """'?Name_ADDR@Class@@...' -> ('Class', 'Name_ADDR'); C names -> (None, name)."""
    if sym.startswith("?"):
        parts = sym[1:].split("@@", 1)[0].split("@")
        return (parts[1] if len(parts) > 1 else None), parts[0]
    return None, sym.lstrip("_")


def stem(name):
    s = ADDR.sub("", name)
    s = OFFNAME.sub("", s)
    return s


def descriptive(name):
    if not name:
        return False
    s = stem(name)
    if s.lower() in GENERIC or len(s) < 3 or re.match(r"^[a-z]{0,3}_?\d+$", s, re.I) \
            or re.match(r"^(?:slot|vslot|uvslot|vt|vat|u|s|t|w|v)_?[0-9a-f]+$", name, re.I):
        return False
    return True


def binary_vtables(cm):
    import pefile
    pe = pefile.PE(EXE, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    img = pe.get_memory_mapped_image()
    out = {}
    for c in cm:
        if c["class"] in LEVELS + SIDE and c.get("vtable"):
            va = int(c["vtable"], 16)
            out[c["class"]] = [struct.unpack_from("<I", img, va - base + 4 * i)[0] for i in range(c["slots"])]
    return out


def symbols(log):
    out = {}
    for line in open(log, errors="replace"):
        m = SYM.match(line)
        if m:
            cls, nm = demangle(m.group(3))
            out[int(m.group(2), 16)] = {"state": m.group(1), "class": cls, "name": nm, "sym": m.group(3)}
    return out


def build(root, log):
    cm = json.load(open(os.path.join(root, "data", "class_map.json")))
    L = json.load(open(os.path.join(root, "data", "types", "layouts.json")))
    views, classes = L["views"], L["classes"]
    vt = binary_vtables(cm)
    syms = symbols(log)
    nslots = max(len(v) for v in vt.values())
    # shared stubs: an address that fills more than one slot index of one vtable
    stub = set()
    for cls, ents in vt.items():
        c = collections.Counter(ents)
        stub |= {a for a, n in c.items() if n > 1}
    # canonical headers' declarations
    hdr = {}
    for n in SOURCE_CHAIN + ["C_vt61E328", "C_vt621518", "C_vt621A28", "C_vt61DA40"]:
        a = (classes.get(n) or {}).get("authoritative")
        if a:
            v = views[a["key"]]
            hdr[n] = {"file": v["file"], "slots": v.get("vslots") or []}
    # views mapped to the hierarchy
    fam = set(LEVELS + SIDE)
    vnames = collections.defaultdict(lambda: collections.defaultdict(lambda: {"views": [], "sigs": collections.Counter()}))
    nviews = 0
    for k, v in views.items():
        if v["class"] not in fam or v["name"] in fam or not v.get("vslots"):
            continue
        nviews += 1
        for i, (nm, sig) in enumerate(v["vslots"]):
            if nm.startswith("~"):
                continue
            e = vnames[i][nm]
            e["views"].append(k)
            e["sigs"][re.sub(r"\s*__attribute__\(\(thiscall\)\)", "", sig or "")] += 1
    rows = []
    for i in range(nslots):
        ents = {c: vt[c][i] for c in LEVELS + SIDE if c in vt and i < len(vt[c])}
        intro = next(c for c in LEVELS + SIDE if c in ents)
        main = [c for c in LEVELS if c in ents]
        impls = []
        seen = set()
        for c in main + [c for c in SIDE if c in ents]:
            a = ents[c]
            if a in seen:
                continue
            seen.add(a)
            s = syms.get(a)
            impls.append({"level": c, "addr": "0x%X" % a, "stub": a in stub,
                          "sym": (s["class"] + "::" if s and s["class"] else "") + s["name"] if s else None,
                          "name": s["name"] if s else None, "state": s["state"] if s else None})
        base = impls[0]
        pick, why = None, None
        if base["name"] and not base["stub"] and descriptive(base["name"]):
            pick, why = base["name"], "base implementation"
        if not pick:
            for im in impls[1:]:
                if im["name"] and not im["stub"] and descriptive(im["name"]) and im["level"] in LEVELS:
                    pick, why = im["name"], f"override ({im['level']})"
                    break
        src_level = SRC_OF_LEVEL.get(intro)
        decl = None
        for h in SOURCE_CHAIN:
            if h in hdr and i < len(hdr[h]["slots"]):
                decl = {"class": h, "name": hdr[h]["slots"][i][0], "sig": hdr[h]["slots"][i][1]}
                break
        if not pick and decl and descriptive(decl["name"]):
            pick, why = decl["name"], "header name"
        if not pick:
            pick, why = "Slot_%03X" % (4 * i), "no descriptive name"
        vn = sorted(((nm, len(e["views"]), dict(e["sigs"])) for nm, e in vnames.get(i, {}).items()),
                    key=lambda x: -x[1])
        status = "declared" if decl and decl["name"] == pick else ("missing" if not decl else "rename")
        rows.append({"slot": i, "off": "0x%03X" % (4 * i), "intro": intro, "source_class": src_level,
                     "entries": {c: "0x%X" % a for c, a in ents.items()}, "impls": impls,
                     "header": decl, "views": [{"name": n, "views": c, "sigs": s} for n, c, s in vn],
                     "canonical": pick, "why": why, "status": status})
    return {"levels": {c: len(vt.get(c, [])) for c in LEVELS + SIDE}, "views_with_slots": nviews,
            "slots": rows}


def write_md(db, path):
    rows = db["slots"]
    w = []
    w.append("# Unit hierarchy: canonical virtual slots\n")
    w.append("Generated by `Scripts/types/vslots.py` (binary vtables, data/types/layouts.json views with "
             "clang vftables, the match.py symbols); rerun after collect.py and a full match.py.\n")
    w.append("Hierarchy (binary vtable, slot count, role; the source folds 0x61DA40 and 0x621A28 into "
             "C_vt61CE24 and 0x61E328 into C_vt627844):\n")
    w.append("| class | slots | role | source class |")
    w.append("|---|---|---|---|")
    for c, n in db["levels"].items():
        w.append(f"| {c} | {n} | {ROLE.get(c, '')} | {SRC_OF_LEVEL.get(c, '-')} |")
    st = collections.Counter(r["status"] for r in rows)
    wy = collections.Counter(r["why"] for r in rows)
    w.append("")
    w.append(f"{len(rows)} slots; canonical name from: " + ", ".join(f"{k} {v}" for k, v in wy.most_common())
             + f". Header status: " + ", ".join(f"{k} {v}" for k, v in st.most_common())
             + f". {db['views_with_slots']} views with a vftable are mapped to the hierarchy.\n")
    w.append("Rule: the MATCH/WIP body name of the introducing class's implementation (unless it is a shared "
             "stub such as 0x407C00 `return 0` or generic like `M_`/`Get_`), else the shallowest override with a "
             "descriptive name, else the header's descriptive name, else `Slot_<OFF>`. Overrides keep their own "
             "`_ADDR` names. `declared` = the canonical header already declares the slot under that name; "
             "`rename` = it uses another name; `missing` = no source class declares the slot yet.\n")
    w.append("| slot | off | intro | canonical | why | header (class: name) | implementations (level addr name) | view names (count) |")
    w.append("|---|---|---|---|---|---|---|---|")
    for r in rows:
        h = f"{r['header']['class']}: {r['header']['name']}" if r["header"] else "-"
        im = "; ".join(f"{x['level'][4:]} {x['addr'][2:]} {x['name'] or '-'}{' (stub)' if x['stub'] else ''}"
                       for x in r["impls"])
        vn = ", ".join(f"{v['name']} ({v['views']})" for v in r["views"] if descriptive(v["name"]))[:160]
        w.append(f"| {r['slot']} | {r['off']} | {r['intro'][4:]} | {r['canonical']} | {r['why']} | {h} | {im} | {vn} |")
    open(path, "w").write("\n".join(w) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", default=ROOT)
    ap.add_argument("--log", default=os.path.join(ROOT, "build", "match_base.log"), help="full match.py output")
    ap.add_argument("--md", default=os.path.join(ROOT, "docs", "unit_vtable.md"))
    ap.add_argument("--json", default=os.path.join(ROOT, "data", "types", "unit_vslots.json"))
    a = ap.parse_args()
    db = build(a.root, a.log)
    json.dump(db, open(a.json, "w"), indent=1)
    write_md(db, a.md)
    st = collections.Counter(r["status"] for r in db["slots"])
    print(f"{len(db['slots'])} slots, {dict(st)}, {db['views_with_slots']} views -> {a.md}")


if __name__ == "__main__":
    main()

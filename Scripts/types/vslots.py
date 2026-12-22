#!/usr/bin/env python3
"""Canonical virtual-slot table of the unit hierarchy (docs/unit_vtable.md) or the player
hierarchy (--family player: docs/player_vtable.md, RGE_Player 0x622368 -> TRIBE_Player 0x62B5A0).

    ./venv/bin/python Scripts/types/vslots.py [--family unit|player] [--log build/match_base.log] [--md docs/unit_vtable.md]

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

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import classnames as CN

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
TITLE = "Unit hierarchy"
STATIC_BODIES = {"M_4ADF90"}            # C_vt622368's static __stdcall slot body (same frame, ignores ecx)
FAMILY = "unit"
# per family: levels, side branches, roles, source chain, level -> source class, header slot limits
FAMILIES = {
    "player": dict(
        LEVELS=["C_vt622368", "C_vt62B5A0"], SIDE=[],
        ROLE={"C_vt622368": "RGE_Player (base player)", "C_vt62B5A0": "TRIBE_Player"},
        SOURCE_CHAIN=["C_vt622368", "C_vt62B5A0"],
        SRC_OF_LEVEL={"C_vt622368": "C_vt622368", "C_vt62B5A0": "C_vt62B5A0"},
        HDR_CLASS=[(83, "C_vt622368"), (101, "C_vt62B5A0")],
        CHAIN_VIS={"C_vt622368": ["C_vt622368"], "C_vt62B5A0": ["C_vt622368", "C_vt62B5A0"]},
        TITLE="Player hierarchy", FAMILY="player"),
}


def use_family(name):
    """Rebind the hierarchy globals to another family (default: the unit hierarchy)."""
    if name == "unit":
        return
    g = globals()
    for k, v in FAMILIES[name].items():
        g[k] = v
    g["FAM_ANY"] = set(g["LEVELS"] + g["SIDE"])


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
    cm = CN.class_map(root)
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
    for n in SOURCE_CHAIN + [x for x in [CN.R(y) for y in ("C_vt61E328", "C_vt621518", "C_vt621A28", "C_vt61DA40")] if FAMILY == "unit"]:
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
        if FAMILY == "player":
            # player rule: the introducing class's own MATCH/WIP body names the slot (its declaration is the
            # virtual), whatever the name; shared stubs, other classes' bodies and static helpers: Slot_<OFF>
            own = SRC_OF_LEVEL.get(intro)
            if base["sym"] and base["sym"].startswith(own + "::") and not base["stub"] \
                    and base["name"] not in STATIC_BODIES:
                pick, why = base["name"], "base implementation"
            else:
                pick, why = "Slot_%03X" % (4 * i), "shared stub / other class" if base["stub"] or not (
                    base["sym"] or "").startswith(own + "::") else "static body"
        if not pick and FAMILY == "unit" and base["name"] and not base["stub"] and descriptive(base["name"]):
            pick, why = base["name"], "base implementation"
        if not pick and FAMILY == "unit":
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
        if not pick and FAMILY == "unit" and decl and descriptive(decl["name"]):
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


def kinds(sig):
    """'RET (P1, P2)' -> (ret kind, [param kinds]): v void, f float, d double, p pointer, i1/i2/i4 integers."""
    sig = re.sub(r"\s*__attribute__\(\(\w+\)\)", "", sig or "").strip()
    m = re.match(r"^(.*?)\s*\((.*)\)$", sig)
    if not m:
        return None

    def k(t):
        t = re.sub(r"\b(?:class|struct|const|enum)\s+", "", t).strip()
        if t.endswith("*") or t.endswith("&"):
            return "p"
        if t in ("void", ""):
            return "v"
        if t == "float":
            return "f"
        if t == "double":
            return "d"
        if t in ("char", "signed char", "unsigned char", "bool"):
            return "i1"
        if t in ("short", "unsigned short"):
            return "i2"
        if re.match(r"^(?:unsigned\s+)?(?:int|long)$|^unsigned$", t):
            return "i4"
        return "r:" + t                      # a record by value (Vector3)
    ps = [x.strip() for x in m.group(2).split(",") if x.strip() and x.strip() != "void"]
    return k(m.group(1)), [k(x) for x in ps]


def disagreements(db):
    """Slots whose canonical declaration and the views' declarations disagree in kind (int vs float,
    int vs pointer, arity, return): the decisions a fold needs."""
    out = []
    for r in db["slots"]:
        h = r["header"]
        if not h or not descriptive(h["name"]):
            continue
        ck = kinds(h["sig"])
        if ck is None:
            continue
        var = collections.Counter()
        for v in r["views"]:
            if not descriptive(v["name"]):
                continue
            for sg, n in v["sigs"].items():
                vk = kinds(sg)
                if vk is None or (vk[0] == "v" and not vk[1]):
                    continue                 # `void ()`: a padding declaration, never called with arguments
                bad = len(vk[1]) != len(ck[1]) or (vk[0] != "v" and vk[0] != ck[0] and
                                                   not (vk[0][0] == "i" and ck[0][0] == "i"))
                for a, b in zip(vk[1], ck[1]):
                    if a != b and not (a[0] == "i" and b[0] == "i"):
                        bad = True
                if bad:
                    var[sg] += n
        if var:
            out.append({"slot": r["slot"], "off": r["off"], "decl": "%s::%s %s" % (h["class"], h["name"], h["sig"]),
                        "views": var.most_common(4), "n": sum(var.values())})
    return out


def write_md(db, path):
    rows = db["slots"]
    w = []
    w.append("# %s: canonical virtual slots\n" % TITLE)
    w.append("Generated by `Scripts/types/vslots.py` (binary vtables, data/types/layouts.json views with "
             "clang vftables, the match.py symbols); rerun after collect.py and a full match.py.\n")
    w.append("Hierarchy (binary vtable, slot count, role; the source folds 0x61DA40 and 0x621A28 into "
             "C_vt61CE24 and 0x61E328 into C_vt627844):\n" if FAMILY == "unit" else
             "Hierarchy (binary vtable, slot count, role):\n")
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
    if FAMILY == "player":
        w.append("Rule: a slot whose entry in the introducing class's vtable is that class's own MATCH/WIP body is "
                 "declared under the body's `_ADDR` name (the body is the virtual); shared stubs (one address in "
                 "several slots or classes), other classes' bodies and the static `__stdcall` 0x4ADF90 are "
                 "`Slot_<OFF>`. TRIBE_Player overrides keep their own `_ADDR` names (non-virtual bodies). "
                 "`declared` = the canonical header declares the slot under that name.\n")
    else:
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
    dis = disagreements(db)
    w.append("")
    w.append("## Signature disagreements (views vs the canonical declaration)\n")
    w.append("A view's slot can only be folded onto the canonical slot when the call sites push the same "
             "bytes: same arity, float vs int and int vs pointer must agree (integer widths may differ). "
             "These %d slots need a decision from the binary (which side is right) before the views that "
             "use them fold; `rename.py fold` reports the same per view.\n" % len(dis))
    w.append("| slot | off | canonical declaration | view declarations that disagree (views) |")
    w.append("|---|---|---|---|")
    for d in sorted(dis, key=lambda d: -d["n"]):
        w.append("| %d | %s | `%s` | %s |" % (d["slot"], d["off"], d["decl"], "; ".join(
            "`%s` (%d)" % (sg, n) for sg, n in d["views"])))
    open(path, "w").write("\n".join(w) + "\n")


HDR_CLASS = [(186, "C_vt627094"), (204, "C_vt61CE24"), (223, "C_vt627844"), (226, "C_vt627428")]
CHAIN_VIS = {"C_vt627094": ["C_vt627094"], "C_vt61CE24": ["C_vt627094", "C_vt61CE24"],
             "C_vt627844": ["C_vt627094", "C_vt61CE24", "C_vt627844"],
             "C_vt627428": ["C_vt627094", "C_vt61CE24", "C_vt627844", "C_vt627428"]}


def _rn(o):
    """Binary labels in the tables above -> the source names (data/types/class_renames.json)."""
    if isinstance(o, str):
        return CN.R(o)
    if isinstance(o, list):
        return [_rn(x) for x in o]
    if isinstance(o, tuple):
        return tuple(_rn(x) for x in o)
    if isinstance(o, dict):
        return {_rn(k): (v if k in ("TITLE", "FAMILY") else _rn(v)) for k, v in o.items()}
    return o


LEVELS, SIDE, ROLE, SOURCE_CHAIN, SRC_OF_LEVEL = _rn(LEVELS), _rn(SIDE), _rn(ROLE), _rn(SOURCE_CHAIN), _rn(SRC_OF_LEVEL)
HDR_CLASS, CHAIN_VIS, FAMILIES = _rn(HDR_CLASS), _rn(CHAIN_VIS), _rn(FAMILIES)
FAM_ANY = set(LEVELS + SIDE)


def owner_class(i):
    return next(c for lim, c in HDR_CLASS if i < lim)


def apply_plan(root, db):
    """Declarations for the slots no source class declares (204..225) and the `slot_NNN` placeholders:
    [(class, header, slot, old name or None, new declaration line)]."""
    L = json.load(open(os.path.join(root, "data", "types", "layouts.json")))
    views, classes = L["views"], L["classes"]
    sigs = {}
    for n, c in classes.items():
        a = c.get("authoritative")
        if not a or n not in FAM_ANY:
            continue
        for m in views[a["key"]]["methods"]:
            if m["addr"]:
                sigs.setdefault(m["addr"], (n, m["type"]))
    names = set()
    hdr = {}
    for n in SOURCE_CHAIN:
        a = (classes.get(n) or {}).get("authoritative")
        v = views[a["key"]]
        hdr[n] = v["file"]
        names |= {m["name"] for m in v["methods"]} | {f["name"] for f in v["fields"]}
    htext = {n: open(os.path.join(root, hdr[n]), "rb").read().decode("latin-1") for n in SOURCE_CHAIN}
    out = []
    for r in db["slots"]:
        i = r["slot"]
        h = r["header"]
        placeholder = h and re.match(r"^slot_\d+$", h["name"])
        sigless = h and re.sub(r"\s+", "", h["sig"] or "") == "void()" and not placeholder
        if r["status"] != "missing" and not placeholder and not sigless:
            continue
        cls = owner_class(i)
        sig = None
        for im in r["impls"]:
            if im["stub"] or im["addr"] not in sigs:
                continue
            sig = sigs[im["addr"]][1]
            break
        if sig is None:
            continue
        sig = re.sub(r"\s*__attribute__\(\(\w+\)\)", "", sig).strip()
        m = re.match(r"^(.*?)\s*\((.*)\)$", sig)
        ret, params = m.group(1).strip(), [x.strip() for x in m.group(2).split(",") if x.strip()]

        def vis(t):
            t = re.sub(r"\b(?:class|struct)\s+", "", t).strip()
            mm = re.match(r"^(\w+)\s*\*$", t)
            if mm and mm.group(1) in FAM_ANY:
                return (mm.group(1) if mm.group(1) in CHAIN_VIS[cls] else cls) + "*"
            if mm and mm.group(1) not in ("void", "char", "short", "int", "float", "double", "unsigned"):
                for c in CHAIN_VIS[cls]:
                    tg = re.search(r"\b(class|struct)\s+%s\b" % re.escape(mm.group(1)), htext[c])
                    if tg:                       # named in the header chain: elaborated (may be declared later)
                        return "%s %s*" % (tg.group(1), mm.group(1))
                return "void*"
            return t
        ret = vis(ret)
        params = [vis(x) for x in params]
        if sigless:
            if ret == "void" and not params:
                continue
            nm = h["name"]                   # a descriptive dispatch name: keep it, give it the real signature
        else:
            nm = r["canonical"] if r["canonical"] not in names and not r["canonical"].startswith("Slot_") \
                else "Slot_%03X" % (4 * i)
        names.add(nm)
        why = "" if nm == r["canonical"] or sigless else " (%s: name clashes with a non-virtual body)" % \
            r["canonical"] if not r["canonical"].startswith("Slot_") else ""
        line = "    virtual %s %s(%s);" % (ret, nm, ", ".join(params))
        line = line.ljust(80) + " // +0x%03X %s%s" % (4 * i, " ".join(
            "%s %s" % (x["level"][4:], x["addr"][2:]) for x in r["impls"] if not x["stub"])[:60], why)
        out.append((cls, hdr[cls], i, h["name"] if h else None, line))
    return out


def apply_edits(root, plan):
    by = collections.defaultdict(list)
    for cls, f, i, old, line in plan:
        by[(cls, f)].append((i, old, line))
    changed = []
    for (cls, f), items in by.items():
        p = os.path.join(root, f)
        txt = open(p, "rb").read().decode("latin-1")
        new_lines = []
        for i, old, line in sorted(items):
            if old:
                txt, n = re.subn(r"^[ \t]*virtual\s+[^;\n]*\b%s\s*\(\s*\)\s*;[^\n]*$" % re.escape(old), line,
                                 txt, count=1, flags=re.M)
                if not n:
                    raise SystemExit("placeholder %s not found in %s" % (old, f))
            else:
                new_lines.append(line)
        if new_lines:
            m = re.search(r"^class\s+%s\b[^{]*\{\s*\n\s*public:\s*\n" % re.escape(cls), txt, re.M)
            if not m:
                raise SystemExit("class %s not found in %s" % (cls, f))
            block = "    // Virtual slots this level introduces (Scripts/types/vslots.py --apply; docs/unit_vtable.md)\n" + \
                "\n".join(new_lines) + "\n"
            txt = txt[:m.end()] + block + txt[m.end():]
        open(p, "wb").write(txt.encode("latin-1"))
        changed.append(f)
    return changed


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", default=ROOT)
    ap.add_argument("--family", default="unit", choices=["unit"] + sorted(FAMILIES))
    ap.add_argument("--log", default=os.path.join(ROOT, "build", "match_base.log"), help="full match.py output")
    ap.add_argument("--md", default=None, help="default docs/<family>_vtable.md")
    ap.add_argument("--json", default=None, help="default data/types/<family>_vslots.json")
    ap.add_argument("--apply", action="store_true",
                    help="declare the slots no source class declares and rename/retype the slot_NNN placeholders "
                         "(signature of the introducing implementation; gate with rename.py check)")
    ap.add_argument("--dry", action="store_true", help="with --apply: print the declarations only")
    a = ap.parse_args()
    use_family(a.family)
    a.md = a.md or os.path.join(ROOT, "docs", "%s_vtable.md" % a.family)
    a.json = a.json or os.path.join(ROOT, "data", "types", "%s_vslots.json" % a.family)
    db = build(a.root, a.log)
    if a.apply:
        plan = apply_plan(a.root, db)
        for cls, f, i, old, line in plan:
            print("%s %-12s %s" % (cls, old or "(new)", line.strip()))
        if not a.dry:
            print("changed:", ", ".join(apply_edits(a.root, plan)))
        return
    json.dump(db, open(a.json, "w"), indent=1)
    write_md(db, a.md)
    st = collections.Counter(r["status"] for r in db["slots"])
    print(f"{len(db['slots'])} slots, {dict(st)}, {db['views_with_slots']} views -> {a.md}")


if __name__ == "__main__":
    main()

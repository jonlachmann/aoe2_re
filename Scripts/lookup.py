#!/usr/bin/env python3
"""Everything the repo knows about an address or class, in one call.

    ./venv/bin/python Scripts/lookup.py 0x4F8710 [0x...]   # per-address facts
    ./venv/bin/python Scripts/lookup.py C_vt6258F8         # a class: its methods and their state
    ./venv/bin/python Scripts/lookup.py --callers 0x4F8710 # catalog functions that call it
    ./venv/bin/python Scripts/lookup.py --park 0xADDR "remaining diff" "what was tried"
    ./venv/bin/python Scripts/lookup.py --unpark 0xADDR

Per address it prints: catalog entry (real start / interior alias / fragment of
which function), size (+ size override), library or hand-asm band, owning class
and module (function_map.json), marker kind with file:line and the symbol,
the last WIP distance (build/vc6/wip_status.json, written by a full match.py
run) and the parked note (data/parked.json).

Data file shapes, for ad-hoc scripts (so nobody has to guess them):
  data/disasm32_catalog.json  {"functions": [{"address": int, "name", "size", "entry_kind":
                              "start"|"alias", "is_thunk", "calls_to": [int]}]}
  data/function_map.json      [{"address": "0xHEX", "size", "class", "module", "state", "file"}]
                              real function starts only
  data/class_map.json         [{"class", "kind", "vtable": "0xHEX"|None, "methods": [{"address":
                              "0xHEX", "name", "state", "file"}], "extra_methods": [...]}]
  data/not_functions.json     {"fragments": {"0xFRAG": "0xPARENT"}}
  data/size_overrides.json    {"0xHEX": size}
  data/parked.json            {"0xHEX": {"file", "parked", "attempts", "remaining", "tried", "diff"}}
  data/reopened.json          {"0xHEX": "study target"} parked WIPs reopened by the colour-order study
  data/crt_ident.json         {"0xHEX": {"symbol", "object", "status": exact|near|unknown|fragment|thunk|data|region,
                              "score", "size", "parent"?, "xref"?: [ok, bad]}} (Scripts/crt_ident.py)
"""
import datetime
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
D = lambda *p: os.path.join(ROOT, "data", *p)
PARKED = D("parked.json")
REOPENED = json.load(open(D("reopened.json"))) if os.path.exists(D("reopened.json")) else {}
WIP_STATUS = os.path.join(ROOT, "build", "vc6", "wip_status.json")
CRT_IDENT = json.load(open(D("crt_ident.json"))) if os.path.exists(D("crt_ident.json")) else {}
MARK = re.compile(r"\b(MATCH|WIP|LIBRARY)_FUNC\(\s*0x([0-9A-Fa-f]+)\s*\)")


def load(path, default):
    return json.load(open(path)) if os.path.exists(path) else default


def markers():
    """{va: [(kind, rel path, line, next code line)]} from Source (lifted excluded)."""
    out = {}
    r = subprocess.run(["grep", "-rnE", r"(MATCH|WIP|LIBRARY)_FUNC\(0x", "Source",
                        "--include=*.cpp", "--exclude-dir=lifted"],
                       cwd=ROOT, capture_output=True, text=True)
    for line in r.stdout.splitlines():
        path, ln, text = line.split(":", 2)
        m = MARK.search(text)
        if m:
            out.setdefault(int(m.group(2), 16), []).append((m.group(1), path, int(ln)))
    return out


def signature(path, ln):
    with open(os.path.join(ROOT, path), errors="replace") as f:
        lines = f.readlines()
    for l in lines[ln:ln + 3]:
        if l.strip() and not l.strip().startswith("//"):
            return l.strip()
    return ""


def bands():
    sys.path.insert(0, os.path.join(ROOT, "Scripts"))
    import match
    return match.CRT_LO, match.CRT_HI, match.ASM_BANDS


def show_addr(va, cat, fmap, frags, ov, marks, ws, parked, owners):
    h = f"0x{va:X}"
    print(f"== {h}")
    f = cat.get(va)
    if h in frags:
        print(f"  NOT A FUNCTION: interior fragment of {frags[h]} (data/not_functions.json)")
    if f:
        kind = f.get("entry_kind")
        real = "real start" if va in fmap else ("interior block (alias)" if kind == "alias" else "catalog start, not in function_map")
        size = ov.get(h, f["size"])
        print(f"  catalog: {f['name']}  {size} bytes" + (f" (override; catalog {f['size']})" if h in ov else "")
              + f"  {real}  {len(f.get('calls_to', []))} calls" + ("  thunk" if f.get("is_thunk") else ""))
    elif h not in frags:
        print("  not in the catalog")
    lo, hi, asm = bands()
    if lo <= va < hi:
        print("  CRT/library band: not matched by the game track")
        c = CRT_IDENT.get(h)
        if c:
            extra = f" score {c['score']}" if c.get("score") is not None and c["status"] != "exact" else ""
            extra += f" inside {c['parent']}" if c.get("parent") else ""
            extra += f" xref ok/bad {c['xref'][0]}/{c['xref'][1]}" if c.get("xref") else ""
            print(f"  CRT identity (Scripts/crt_ident.py): {c['status']} {c.get('symbol')}"
                  f"  [{c.get('object')}]{extra}")
    if any(a <= va < b for a, b in asm):
        print("  hand-written asm band (match.py ASM_BANDS): not VC6 C source")
    r = fmap.get(va)
    if r:
        print(f"  owner: class {r.get('class') or '-'}  module {r.get('module')}  state {r.get('state')}")
    elif va in owners:
        print(f"  owner (class_map): {owners[va]}")
    for kind, path, ln in marks.get(va, []):
        print(f"  {kind}_FUNC at {path}:{ln}  {signature(path, ln)}")
    if not marks.get(va) and f and va in fmap:
        print("  unmarked")
    if h in ws:
        w = ws[h]
        blk = f", blk {w['blk']}" if "blk" in w else ""
        print(f"  last full run: {w['diff']} instructions differ{blk} (ours {w['ours']} bytes, original {w['orig']})")
    if h in REOPENED:
        print(f"  REOPENED (colour-order study target): {REOPENED[h]}  -> docs/agent_instructions.md what-if")
    if h in parked:
        p = parked[h]
        print(f"  PARKED {p.get('parked')}: {p.get('remaining')}")
        print(f"    tried: {p.get('tried')}")
        print(f"    attempts: {p.get('attempts')}  reopen when: {p.get('reopen_when', 'a new documented lever')}")


def show_class(name, classes, marks, ws, parked):
    # class_map labels are binary-derived; data/types/class_renames.json maps them to the source names
    try:
        rn = json.load(open(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                                         "data", "types", "class_renames.json")))
    except OSError:
        rn = {}
    hits = [c for c in classes if c["class"] == name or rn.get(c["class"]) == name]
    if not hits:
        sys.exit(f"{name}: not in data/class_map.json (try grep -rn 'class {name}' Source)")
    for c in hits:
        print(f"== {rn.get(c['class'], c['class'])} (label {c['class']})  kind {c.get('kind')}  vtable {c.get('vtable')}  region {c.get('region')}")
        seen = set()
        for m in c.get("methods", []) + c.get("extra_methods", []):
            va = int(m["address"], 16)
            if va in seen:
                continue
            seen.add(va)
            mk = marks.get(va, [])
            state = mk[0][0] if mk else "unmarked"
            where = f"{mk[0][1]}:{mk[0][2]}" if mk else (m.get("file") or "")
            extra = ""
            h = f"0x{va:X}"
            if state == "WIP" and h in ws:
                extra = f"  {ws[h]['diff']} differ"
            if h in parked:
                extra += "  PARKED"
            print(f"  0x{va:06X}  {state:<8} {where}{extra}")


def callers(va, cat):
    for a, f in sorted(cat.items()):
        if va in f.get("calls_to", []) and f.get("entry_kind") == "start":
            print(f"  0x{a:06X}  {f['name']}  {f['size']} bytes")


def main():
    args = sys.argv[1:]
    if not args or args[0] in ("-h", "--help"):
        sys.exit(__doc__)
    parked = load(PARKED, {})
    if args[0] == "--park":
        if len(args) < 4:
            sys.exit('usage: lookup.py --park 0xADDR "remaining diff" "what was tried" [attempts]')
        va = int(args[1], 16)
        h = f"0x{va:X}"
        ws = load(WIP_STATUS, {})
        mk = markers().get(va, [])
        parked[h] = {"file": mk[0][1] if mk else None, "parked": datetime.date.today().isoformat(),
                     "attempts": args[4] if len(args) > 4 else None, "remaining": args[2],
                     "tried": args[3], "diff": ws.get(h, {}).get("diff"),
                     "reopen_when": "a new lever is documented in docs/matching.md that addresses the remaining diff"}
        json.dump(parked, open(PARKED, "w"), indent=1)
        return print(f"parked {h}")
    if args[0] == "--unpark":
        h = f"0x{int(args[1], 16):X}"
        parked.pop(h, None)
        json.dump(parked, open(PARKED, "w"), indent=1)
        return print(f"unparked {h}")
    cat = {f["address"]: f for f in json.load(open(D("disasm32_catalog.json")))["functions"]}
    if args[0] == "--callers":
        return callers(int(args[1], 16), cat)
    fmap = {int(r["address"], 16): r for r in load(D("function_map.json"), [])}
    frags = load(D("not_functions.json"), {}).get("fragments", {})
    frags = {f"0x{int(k, 16):X}": v for k, v in frags.items()}
    ov = {f"0x{int(k, 16):X}": v for k, v in load(D("size_overrides.json"), {}).items()}
    classes = load(D("class_map.json"), [])
    owners = {}
    for c in classes:
        for m in c.get("methods", []) + c.get("extra_methods", []):
            owners.setdefault(int(m["address"], 16), c["class"])
    marks = markers()
    ws = load(WIP_STATUS, {})
    for a in args:
        if re.fullmatch(r"(0x)?[0-9A-Fa-f]{6,8}", a):
            show_addr(int(a, 16), cat, fmap, frags, ov, marks, ws, parked, owners)
        else:
            show_class(a, classes, marks, ws, parked)


if __name__ == "__main__":
    main()

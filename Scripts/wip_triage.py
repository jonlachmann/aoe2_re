#!/usr/bin/env python3
"""Triage the open WIPs by what kind of difference is left -> docs/wip_triage.md.

    ./venv/bin/python Scripts/match.py                 # full run first: fresh objs in build/vc6/
    ./venv/bin/python Scripts/wip_triage.py            # all WIPs -> docs/wip_triage.md (summary printed)
    ./venv/bin/python Scripts/wip_triage.py 0x4BF9D0   # one or more WIPs, detail printed, no doc
    ./venv/bin/python Scripts/wip_triage.py --json     # machine-readable, for batch scripts

Uses the objs of the last match.py run (it does not compile). For each WIP the
distance is recomputed at four levels of normalisation, on top of match.py's
address-free spelling:

    regs    registers folded (eax..edi, ebp and their 8/16-bit parts -> R)
    slots   also stack offsets folded ([esp + 0x1c] -> [esp + S])
    order   also instruction order ignored (multiset of the folded lines)

The distance splits into four parts (registers = distance - regs, slots = regs -
slots, order = slots - order, structure = what remains), and the WIP's category
is its largest part:

    registers   register choice                    -> permuter, Scripts/c2/ralog.sh / prio.sh
    slots       frame slot choice                  -> c2.py slotlog, local declaration/ref counts
    order       same instructions, other order     -> Scripts/c2/blocks.py / sched.sh / jumps.sh
    structure   different instructions             -> source shape (loops, inlining, switch, merges)

Independently it flags likely LOGIC differences, which should be checked first
(0x50A8A0 hid a +0x1DC/+0x1E0 bug behind a "codegen" diff):

    fields  struct displacements ([reg + 0x1e0]; not esp/ebp, not scaled-index) on one side only
    imms    immediate constants (other than 0/1/-1) present on one side only
    callees a call target (function, import, vtable slot) called on one side only; a
            callee called on both sides with another count is shown but not flagged
            (tail merging, duplication, loop rotation)

Filtered as codegen: lines touching esp (frame size, argument offsets, stack arrays),
constant signs (add -2 / sub 2 / lea [x-2]), ebp and scaled-index displacements, and
anything past the original's size (our switch tables). A `logic-check <date>:` line in
the WIP comment records an earlier verdict; the doc shows it as "checked".
"""
import argparse
import collections
import datetime
import difflib
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "Scripts"))
import match  # noqa: E402
import check_calls  # noqa: E402

OUT = os.path.join(ROOT, "docs", "wip_triage.md")
REG = re.compile(r"\b(e?[abcd]x|[abcd][lh]|e?si|e?di|e?bp)\b")
SLOT = re.compile(r"(esp|ebp) ([+-]) (0x[0-9a-f]+|\d+)")
FIELD = re.compile(r"\[(?:[a-z]{2,3}(?:\*\d)? \+ )*(?!esp)[a-z]{2,3}(?:\*\d)? ([+-] 0x[0-9a-f]+)\]")
IMM = re.compile(r"(?:^|, )(-?0x[0-9a-f]+|-?\d+)$")
CATEGORIES = ["registers", "slots", "order", "structure"]
ADVICE = {
    "registers": "permuter; Scripts/c2/ralog.sh + prio.sh",
    "slots": "c2.py slotlog: declaration order, ref counts, shared function-scope locals",
    "order": "Scripts/c2/blocks.py, jumps.sh, sched.sh: block layout / scheduling",
    "structure": "source shape: loops, inlining, switch layout, tail merges",
}


def dist(a, b):
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")


def facts(lines):
    """Logic fingerprints of one side: struct displacements and immediates as absolute values
    (`add r, -2` / `sub r, 2` / `lea r, [x - 2]` are one constant). Lines touching esp are
    skipped: frame size, argument offsets and stack arrays move with the frame, not the logic."""
    fields, imms, scaled = set(), set(), set()
    for t in lines:
        if "<reloc>" in t or "esp" in t:
            continue
        lea = t.startswith("lea")
        for m in FIELD.finditer(t):
            v = abs(int(m.group(1).replace(" ", ""), 0))
            # lea: arithmetic, not a field; ebp: usually the frame pointer; scaled index:
            # VC6 may strength-reduce it to a walking pointer with other displacements
            (imms if lea else scaled if re.search(r"\bebp\b|\*", m.group(0)) else fields).add(v)
        m = IMM.search(t)
        if m and not t.startswith(("j", "call", "ret", "loop")):
            v = int(m.group(1), 0) & 0xffffffff
            v = abs(v - 0x100000000 if v >= 0x80000000 else v)
            if v > 1 and not (0x400000 <= v < 0x800000):
                imms.add(v)
    return fields, imms, scaled


def _crt_names():
    try:
        d = json.load(open(os.path.join(ROOT, "data", "crt_ident.json")))
    except OSError:
        return {}
    return {r["symbol"]: int(a, 16) for a, r in d.items()
            if r.get("status") in ("exact", "near") and r.get("symbol")}


_PE = {}


def _pe():
    """(pefile, iat address -> import name, read(va, n)) for the original, loaded once."""
    if not _PE:
        import pefile
        pe = pefile.PE(match.EXE, fast_load=True)
        pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
        iat = {imp.address: (imp.name or b"").decode() or f"ord{imp.ordinal}"
               for e in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []) for imp in e.imports}
        base = pe.OPTIONAL_HEADER.ImageBase
        _PE.update(pe=pe, iat=iat, read=lambda va, n: pe.get_data(va - base, n), crt=_crt_names())
    return _PE


def _final(va):
    """Follow one `jmp rel32` thunk."""
    try:
        return check_calls.thunk_to(_pe()["read"], va) or va
    except Exception:
        return va


def callees(code, va, limit, rels=None):
    """Multiset of call targets: 0xADDR (thunks followed), imp:Name, v+0xNN (indirect through a
    register), reg, or ?name (ours, unresolvable). rels: our obj's relocations
    {offset: symbol}; None for the original."""
    P = _pe()
    out = collections.Counter()
    for ins in match.md.disasm(code[:limit], 0):
        if ins.mnemonic != "call":
            continue
        op = ins.op_str
        if rels is None:                              # original
            if ins.bytes[0] == 0xE8:
                out[f"0x{_final((va + int(op, 16)) & 0xffffffff):X}"] += 1
            elif m := re.fullmatch(r"dword ptr \[(0x[0-9a-f]+)\]", op):
                g = int(m.group(1), 16)
                out[f"imp:{P['iat'][g]}" if g in P["iat"] else f"g:0x{g:X}"] += 1
            elif m := re.search(r"([+-] 0x[0-9a-f]+)\]$", op):
                out[f"v{m.group(1).replace(' ', '')}"] += 1
            else:
                out["v+0x0" if "[" in op else "reg"] += 1
            continue
        name = next((rels[o] for o in range(ins.address, ins.address + ins.size) if o in rels), None)
        if name is None:
            m = re.search(r"([+-] 0x[0-9a-f]+)\]$", op)
            out[f"v{m.group(1).replace(' ', '')}" if m else "v+0x0" if "[" in op else "reg"] += 1
            continue
        if name.startswith("__imp_"):
            out["imp:" + re.sub(r"@\d+$", "", name[6:].lstrip("_"))] += 1
            continue
        addrs = check_calls.name_addrs(name)
        if addrs:
            key = f"0x{_final(addrs[0]):X}"
        elif name in P["crt"]:
            key = f"0x{_final(P['crt'][name]):X}"
        else:
            key = "?" + name
        if ins.bytes[0] == 0xFF and addrs:               # call [global]: an IAT slot under a C name
            key = f"imp:{P['iat'][addrs[0]]}" if addrs[0] in P["iat"] else f"g:0x{addrs[0]:X}"
        out[key] += 1
    return out


def triage(va, cpp, catalog):
    obj = os.path.join(match.OUT, os.path.splitext(os.path.relpath(cpp, ROOT))[0] + ".obj")
    if not os.path.exists(obj):
        return None
    full = match.read_coff_full(obj)
    funcs = {k: (d, m) for k, (d, m, _) in full.items()}
    sym = match.find_symbol(funcs, va)
    if not isinstance(sym, str):
        return None
    ours, masked = funcs[sym]
    same, nd, size, n, body = match.analyze(ours, masked, va, catalog)
    bk = None if same else match.blk_of(va, size, ours, masked, full[sym][2])
    blk = 0 if same else bk["blk"] if bk else nd
    orig = match.original(va, size)
    a = [match._distance_text(t) for _, t in match.asm_lines(orig, 0)]
    b = [match._distance_text(t) for _, t in match.asm_lines(body, 0, masked)]
    ar = [REG.sub("R", t) for t in a]
    br = [REG.sub("R", t) for t in b]
    as_ = [REG.sub("R", SLOT.sub(r"\1 \2 S", t)) for t in a]     # slots before registers: ebp frames
    bs = [REG.sub("R", SLOT.sub(r"\1 \2 S", t)) for t in b]
    d_regs = dist(ar, br)
    d_slots = dist(as_, bs)
    ca, cb = collections.Counter(as_), collections.Counter(bs)
    d_order = max(sum((ca - cb).values()), sum((cb - ca).values()))
    d_regs = min(d_regs, nd)                      # the alignment can shift between levels
    d_slots = min(d_slots, d_regs)
    d_order = min(d_order, d_slots)
    parts = {"registers": nd - d_regs, "slots": d_regs - d_slots, "order": d_slots - d_order,
             "structure": d_order}
    cat = "matches" if same else max(CATEGORIES, key=lambda c: parts[c])
    raw = match.asm_lines(orig, 0)
    tables = [int(m, 16) - va for _, t in raw for m in re.findall(r"\[\w+\*4 \+ (0x[0-9a-f]+)\]", t)]
    tables = [t for t in tables if 0 < t <= size]
    end = min(tables) if tables else size
    code = [t for (off, _), t in zip(raw, a) if off < end]
    # ours: only up to the original's size (our switch tables after a longer body decode as junk)
    bcode = [t for (off, _), t in zip(match.asm_lines(body, 0, masked), b) if off < size]
    fa, ia, sa = facts(code)
    fb, ib, sb = facts(bcode)
    # a value that is a displacement on one side and an immediate on the other is codegen
    # (`[eax + 0x16e]` vs `add eax, 0x16e`), not a different field: compare against both
    # (and a field the other side reaches through a scaled index / ebp is not one-sided either)
    va_, vb_ = fa | ia | sa, fb | ib | sb
    h = lambda xs: [f"{x:+#x}" for x in sorted(xs)]
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    first = next((i1 for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal"), len(a))
    rels = {o + k: n for o, _, n in check_calls.coff(obj)[sym][1] for k in range(4)}
    ka, kb = callees(orig, va, end), callees(body, va, min(len(body), size), rels)
    unresolved = sum(n for k, n in kb.items() if k.startswith("?"))
    # one-sided callees are the signal (strncpy vs memcpy, an extra _ftol); a callee on both
    # sides with another count is usually tail merging / duplication / loop rotation
    ua = [f"{k} x{n}" for k, n in sorted(ka.items()) if k not in kb and not unresolved]
    ub = [f"{k} x{n}" for k, n in sorted(kb.items()) if k not in ka and not k.startswith("?")]
    counts = [f"{k} {ka[k]}/{kb[k]}" for k in sorted(set(ka) & set(kb)) if ka[k] != kb[k]]
    na, nb = sum(ka.values()), sum(kb.values())
    return dict(addr=f"0x{va:X}", file=os.path.relpath(cpp, ROOT), size=size, ours=len(body),
                n=len(a), dist=nd, blk=blk, regs=d_regs, slots=d_slots, order=d_order, category=cat,
                first=round(100 * first / max(len(a), 1)),
                fields_orig=h(fa - vb_), fields_ours=h(fb - va_),
                imms_orig=h(ia - vb_), imms_ours=h(ib - va_), calls=(na, nb),
                calls_orig=ua, calls_ours=ub, call_counts=counts,
                unresolved=sorted(k[1:] for k in kb if k.startswith("?")))


def logic_flags(r):
    f = []
    if r["fields_orig"] or r["fields_ours"]:
        f.append(f"fields {len(r['fields_orig'])}/{len(r['fields_ours'])}")
    if r["imms_orig"] or r["imms_ours"]:
        f.append(f"imms {len(r['imms_orig'])}/{len(r['imms_ours'])}")
    if r["calls_orig"] or r["calls_ours"]:
        f.append(f"callees {len(r['calls_orig'])}/{len(r['calls_ours'])}")
    return f


def detail(r):
    print(f"{r['addr']}  {r['file']}  {r['size']} B (ours {r['ours']}), {r['n']} instructions")
    print(f"  block distance (match.py blk) {r['blk']}")
    print(f"  mostly {r['category']}: distance {r['dist']} = registers {r['dist'] - r['regs']} + slots "
          f"{r['regs'] - r['slots']} + order {r['slots'] - r['order']} + structure {r['order']}; "
          f"first difference at {r['first']}% of the body")
    if r["category"] in ADVICE:
        print(f"  try: {ADVICE[r['category']]}")
    for k, what in (("fields", "struct displacements"), ("imms", "immediates")):
        if r[k + "_orig"]:
            print(f"  {what} only in the original: {' '.join(r[k + '_orig'])}")
        if r[k + "_ours"]:
            print(f"  {what} only in ours:         {' '.join(r[k + '_ours'])}")
    if r["calls_orig"]:
        print(f"  callees only in the original: {' '.join(r['calls_orig'])}")
    if r["calls_ours"]:
        print(f"  callees only in ours:         {' '.join(r['calls_ours'])}")
    if r["call_counts"]:
        print(f"  same callee, other count (original/ours; usually tail merging, duplication or loop "
              f"rotation): {' '.join(r['call_counts'])}")
    if r["unresolved"]:
        print(f"  our callees without an address (original side not compared): {' '.join(r['unresolved'])}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("addrs", nargs="*", help="only these WIPs (detail printed, doc not written)")
    ap.add_argument("--json", action="store_true", help="print JSON rows instead of writing the doc")
    args = ap.parse_args()
    catalog = match.load_catalog()
    want = {int(a, 16) for a in args.addrs}
    parked = json.load(open(os.path.join(ROOT, "data", "parked.json")))
    fmap = {r["address"]: r for r in json.load(open(os.path.join(ROOT, "data", "function_map.json")))}
    rows, missing = [], []
    for cpp in match.all_marked():
        for kind, va in match.markers(cpp):
            if kind != "WIP" or (want and va not in want):
                continue
            r = triage(va, cpp, catalog)
            if r is None:
                missing.append(f"0x{va:X}")
                continue
            r["module"] = fmap.get(r["addr"], {}).get("module", "?")
            r["parked"] = r["addr"] in parked
            r["flags"] = logic_flags(r)
            text = open(cpp, errors="replace").read()
            at = text.find(f"WIP_FUNC(0x{va:X})")
            r["checked"] = "logic-check" in text[max(0, at - 3000):at].split("}\n")[-1]
            rows.append(r)
    if args.json:
        print(json.dumps(rows, indent=1))
        return
    if want:
        for r in rows:
            detail(r)
        for a in missing:
            print(f"{a}: no obj/symbol (run match.py on its TU first)")
        return

    when = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")
    by = {c: [r for r in rows if r["category"] == c] for c in CATEGORIES + ["matches"]}
    flagged = [r for r in rows if r["flags"]]
    L = ["# WIP triage", "",
         f"Generated by `Scripts/wip_triage.py` on {when} from the objs of the last full `match.py` run. "
         "Regenerate after a full run; don't edit. Method and levels: see the script's docstring.", "",
         f"**{len(rows)} WIPs.** Each distance splits into registers + slots + order + structure: "
         "what folding registers, then stack offsets, then ignoring instruction order removes, and "
         "what is left. The category is the largest part. \"Logic?\" counts one-sided struct "
         "displacements / immediates and call-count differences (original/ours); "
         "\"blk\" is match.py's block distance (switch tables compared on their own, blocks aligned; "
         "ranks the tables), \"differ\" the flat count the parts split. "
         "`Scripts/wip_triage.py 0xADDR` prints the values. Check those before tuning codegen; "
         "\"(checked)\" = the WIP comment already has a `logic-check` verdict.", "",
         "## Summary", "",
         "| category | WIPs | unparked | KB | blk <=20 | unchecked logic flags | next step |",
         "|---|---:|---:|---:|---:|---:|---|"]
    for c in CATEGORIES + ["matches"]:
        xs = by[c]
        if not xs:
            continue
        L.append(f"| {c} | {len(xs)} | {sum(not r['parked'] for r in xs)} | "
                 f"{sum(r['size'] for r in xs) / 1024:.0f} | {sum(r['blk'] <= 20 for r in xs)} | "
                 f"{sum(bool(r['flags']) and not r.get('checked') for r in xs)} | {ADVICE.get(c, 'promote to MATCH_FUNC')} |")

    def table(title, xs, note=""):
        L.extend(["", f"## {title}", ""] + ([note, ""] if note else []) +
                 ["| address | module | size | blk | differ | registers | slots | order | structure | first diff "
                  "| logic? | parked |",
                  "|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---|---|"])
        for r in xs:
            L.append(f"| {r['addr']} | {r['module']} | {r['size']} | {r['blk']} | {r['dist']} | {r['dist'] - r['regs']} | "
                     f"{r['regs'] - r['slots']} | {r['slots'] - r['order']} | {r['order']} | {r['first']}% | "
                     f"{', '.join(r['flags'])}{' (checked)' if r.get('checked') and r['flags'] else ''} | "
                     f"{'yes' if r['parked'] else ''} |")

    table("Possible logic differences", sorted(flagged, key=lambda r: (bool(r.get("checked")),
                                                                         r["category"] == "structure", r["blk"])),
          "One-sided field offsets or constants, or a different call count. Often real bugs "
          "(wrong field, missing call); sometimes codegen (a constant folded into an lea, an inlined "
          "helper). Ordered: unchecked first, then non-structural, then by blk.")
    for c in CATEGORIES:
        table(f"{c.capitalize()} ({ADVICE[c]})", sorted(by[c], key=lambda r: (r["blk"], r["dist"])))
    text = "\n".join(L) + "\n"
    open(OUT, "w").write(text)
    print("\n".join(L[:L.index("## Summary") + 4 + len([c for c in CATEGORIES + ['matches'] if by[c]])]))
    if missing:
        print(f"no obj/symbol for {len(missing)} WIPs: {' '.join(missing)}")
    print(f"-> {os.path.relpath(OUT, ROOT)}", file=sys.stderr)


if __name__ == "__main__":
    main()

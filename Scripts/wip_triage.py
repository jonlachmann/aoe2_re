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
    calls   number of call instructions differs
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
    """Logic fingerprints of one side: struct displacements and immediates (as ints), call count."""
    fields, imms, scaled, calls = set(), set(), set(), 0
    for t in lines:
        if t.startswith("call"):
            calls += 1
        if "<reloc>" in t:
            continue
        for m in FIELD.finditer(t):
            # ebp: usually the frame pointer (a slot); scaled index: VC6 may strength-reduce
            # it to a walking pointer with other displacements
            if re.search(r"\bebp\b|\*", m.group(0)):
                scaled.add(int(m.group(1).replace(" ", ""), 0))
                continue
            fields.add(int(m.group(1).replace(" ", ""), 0))
        m = IMM.search(t)
        if m and not t.startswith(("j", "call", "ret", "loop")):
            v = int(m.group(1), 0)
            if v not in (0, 1, -1) and not (0x400000 <= v < 0x800000):
                imms.add(v if v < 0x80000000 else v - 0x100000000)
    return fields, imms, scaled, calls


def call_arities(lines):
    """Calls counted by the pushes since the previous call/branch (an argument-count proxy)."""
    c = collections.Counter()
    for i, t in enumerate(lines):
        if t.startswith("call"):
            pushes = 0
            for k in range(i - 1, -1, -1):
                if lines[k].startswith(("j", "call", "ret")):
                    break
                pushes += lines[k].startswith("push")
            c[pushes] += 1
    return c


def triage(va, cpp, catalog):
    obj = os.path.join(match.OUT, os.path.splitext(os.path.relpath(cpp, ROOT))[0] + ".obj")
    if not os.path.exists(obj):
        return None
    funcs = match.read_coff(obj)
    sym = match.find_symbol(funcs, va)
    if not isinstance(sym, str):
        return None
    ours, masked = funcs[sym]
    same, nd, size, n, body = match.analyze(ours, masked, va, catalog)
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
    code = [t for (off, _), t in zip(raw, a) if not tables or off < min(tables)]
    fa, ia, sa, na = facts(code)
    fb, ib, sb, nb = facts(b)
    # a value that is a displacement on one side and an immediate on the other is codegen
    # (`[eax + 0x16e]` vs `add eax, 0x16e`), not a different field: compare against both
    # (and a field the other side reaches through a scaled index / ebp is not one-sided either)
    va_, vb_ = fa | ia | sa, fb | ib | sb
    h = lambda xs: [f"{x:+#x}" for x in sorted(xs)]
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    first = next((i1 for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal"), len(a))
    xa, xb = call_arities(code), call_arities(b)
    ua = [f"{n}x{k}" for k, n in sorted((xa - xb).items())]      # e.g. 2x6: two 6-push calls
    ub = [f"{n}x{k}" for k, n in sorted((xb - xa).items())]
    return dict(addr=f"0x{va:X}", file=os.path.relpath(cpp, ROOT), size=size, ours=len(body),
                n=len(a), dist=nd, regs=d_regs, slots=d_slots, order=d_order, category=cat,
                first=round(100 * first / max(len(a), 1)),
                fields_orig=h(fa - vb_), fields_ours=h(fb - va_),
                imms_orig=h(ia - vb_), imms_ours=h(ib - va_), calls=(na, nb),
                calls_orig=ua, calls_ours=ub)


def logic_flags(r):
    f = []
    if r["fields_orig"] or r["fields_ours"]:
        f.append(f"fields {len(r['fields_orig'])}/{len(r['fields_ours'])}")
    if r["imms_orig"] or r["imms_ours"]:
        f.append(f"imms {len(r['imms_orig'])}/{len(r['imms_ours'])}")
    if r["calls"][0] != r["calls"][1]:
        f.append(f"calls {r['calls'][0]}/{r['calls'][1]}")
    return f


def detail(r):
    print(f"{r['addr']}  {r['file']}  {r['size']} B (ours {r['ours']}), {r['n']} instructions")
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
    if r["calls"][0] != r["calls"][1] or r["calls_orig"] or r["calls_ours"]:
        print(f"  calls: original {r['calls'][0]}, ours {r['calls'][1]}; by pushes before the call "
              f"(count x pushes) only in the original {' '.join(r['calls_orig']) or '-'}, only in ours "
              f"{' '.join(r['calls_ours']) or '-'} (a missing/extra call, or calls tail-merged in one side)")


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
         "`Scripts/wip_triage.py 0xADDR` prints the values. Check those before tuning codegen.", "",
         "## Summary", "",
         "| category | WIPs | unparked | KB | <=20 differ | with logic flags | next step |",
         "|---|---:|---:|---:|---:|---:|---|"]
    for c in CATEGORIES + ["matches"]:
        xs = by[c]
        if not xs:
            continue
        L.append(f"| {c} | {len(xs)} | {sum(not r['parked'] for r in xs)} | "
                 f"{sum(r['size'] for r in xs) / 1024:.0f} | {sum(r['dist'] <= 20 for r in xs)} | "
                 f"{sum(bool(r['flags']) for r in xs)} | {ADVICE.get(c, 'promote to MATCH_FUNC')} |")

    def table(title, xs, note=""):
        L.extend(["", f"## {title}", ""] + ([note, ""] if note else []) +
                 ["| address | module | size | differ | registers | slots | order | structure | first diff "
                  "| logic? | parked |",
                  "|---|---|---:|---:|---:|---:|---:|---:|---:|---|---|"])
        for r in xs:
            L.append(f"| {r['addr']} | {r['module']} | {r['size']} | {r['dist']} | {r['dist'] - r['regs']} | "
                     f"{r['regs'] - r['slots']} | {r['slots'] - r['order']} | {r['order']} | {r['first']}% | "
                     f"{', '.join(r['flags'])} | {'yes' if r['parked'] else ''} |")

    table("Possible logic differences", sorted(flagged, key=lambda r: (r["category"] == "structure", r["dist"])),
          "One-sided field offsets or constants, or a different call count. Often real bugs "
          "(wrong field, missing call); sometimes codegen (a constant folded into an lea, an inlined "
          "helper). Ordered: non-structural first, then by distance.")
    for c in CATEGORIES:
        table(f"{c.capitalize()} ({ADVICE[c]})", sorted(by[c], key=lambda r: r["dist"]))
    text = "\n".join(L) + "\n"
    open(OUT, "w").write(text)
    print("\n".join(L[:L.index("## Summary") + 4 + len([c for c in CATEGORIES + ['matches'] if by[c]])]))
    if missing:
        print(f"no obj/symbol for {len(missing)} WIPs: {' '.join(missing)}")
    print(f"-> {os.path.relpath(OUT, ROOT)}", file=sys.stderr)


if __name__ == "__main__":
    main()

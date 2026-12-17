#!/usr/bin/env python3
"""pickdiff: where does our round-robin scratch-register phase leave the original's? (docs/c2_tools.md)

    ./venv/bin/python Scripts/c2/pickdiff.py <file.cpp> <0xADDR> [-a] [-s] [--tree T]

VC6's C2 gives expression temps registers in two passes (docs/matching.md "Round-robin picks"):

  rr     the local allocator (0x10723B05) walks the IL forward. A temp without a usable copy hint takes the
         next free register of eax, ecx, edx from a cursor that is reset to eax once per FUNCTION and is set
         past the register taken. One extra or missing pick shifts every later pick until a forced one
         (a pick with a single candidate re-synchronises the phase). Logged by ralog -l as `@L ... rr`.
  split  the Riscify-like pass (0x10723BFD) walks each BLOCK backwards and loads the memory operand of an
         add/sub/cmp/test/push/... into a register (`mov ecx,[esi]; add eax,ecx`). Its cursor is reset at every
         block and moved by every such instruction after it in the block (register forms too, also the per-call
         `add esp` pops that are later combined). Logged by the ranames tree as `@G`/`@S`.

The tool compiles the TU with the ranames tree (/FAsc listing), maps every logged pick to the instruction
of our listing that defines its register (same source line, a fresh write of that register), aligns our
instructions with the original's (registers masked), reads the register the original gave that instruction,
and replays the cursor:

  drift  = original cursor - our cursor (mod 3), known exactly after every pick whose original register is
           known (the cursor is set past the register taken), and constrained before a pick by which cursor
           positions would give the original's register with our busy set (skipped registers are busy).
  The first pick whose original register cannot follow from the drift carried over from the previous pick
  marks a change in the NUMBER of rr picks between those two picks (in IL = codegen order): +1 = the
  original made one more pick there (add one), -1 = one fewer (remove one; mod 3, so -1 = +2).

Output: the pick table (cursor before, ours, original, drift), then the first divergence with the source
lines and picks between the last in-phase pick and the first out-of-phase one, and the matching rows of
the drift -> spelling table. `-a`: every divergence, not only the first. `-s`: the split (Riscify) rows too, each
with the busy set its GetReg call was given (`@U`), and for a differing split whether the original's register was
busy there in ours. Scripts/c2/pickwhatif.py tests a shift at a pick without touching the source.
Picks whose instruction is not in our code (`gone`) were made by blocks that cross-jumping or dupB removed
later: they still moved the cursor.

Limits: the pick -> instruction map is by line and register (scheduling keeps line tags; two picks of one
register on one line are taken in listing order). An original register that is esi/edi/ebx/ebp, or an
instruction in a region the alignment could not pair, leaves the drift unknown until the next known pick.
"""
import argparse
import difflib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
import c2      # noqa: E402
import match   # noqa: E402

RR = ["eax", "ecx", "edx"]
REG = c2.REG
FAM = {}
for r32, r16, r8 in (("eax", "ax", "al ah"), ("ecx", "cx", "cl ch"), ("edx", "dx", "dl dh"),
                     ("ebx", "bx", "bl bh"), ("esi", "si", ""), ("edi", "di", ""), ("ebp", "bp", ""),
                     ("esp", "sp", "")):
    for n in [r32, r16] + r8.split():
        FAM[n] = r32
REGTOK = re.compile(r"\b(" + "|".join(sorted(FAM, key=len, reverse=True)) + r")\b")
FRESH = ("mov", "movzx", "movsx", "lea") + tuple("set" + c for c in
         "e ne z nz l le g ge b be a ae s ns o no p np c nc na nb nae nbe nl nle ng nge".split())
SELFCLR = ("xor", "sub", "sbb")      # `xor r,r` / `sub r,r` / `sbb r,r` define r without reading it

# the drift -> spelling table (docs/matching.md "Round-robin picks (C2 study, 2026-12-17)"), short form
ADD = [  # the original made one pick more: add one
    "a materialised setcc (`f(x == 2)`, `t = (x == 2)` stored/passed) = 1 rr pick; the if/else form is a copy hint"
    " (0). A setcc that only feeds a branch is folded (0 either way)",
    "a constant-arm ternary `n ? 3 : 5` (setcc/sbb arithmetic) = 1 pick; `n ? p->c : 5` into a local = 0",
    "an explicit per-site copy of a shared tail / goto target: cross-jumping deletes it later, its picks stay",
    "fold a cross-block local into its use (`g(p->f)` = 1 pick per read; a local reaching 2 blocks = 0)",
    "a pointer chain (`p->n->a`: 1 pick per level) instead of a cached pointer variable",
    "a byte/short load or a cast with movzx/movsx (1 pick; `mov al,[m]` into an int arg too)",
    "a virtual call's vptr load (1 pick; it skips ecx, so it is forced from cursor ecx and re-syncs the phase)",
    "`&local` as an argument (`lea r,[esp+x]; push r` = 1 pick), a global/param pushed (`mov r,[m]; push r` = 1)",
    "another codegen order: a block whose picks must come earlier (an arm written as the fall-through)",
]
REMOVE = [  # the original made one pick fewer: remove one
    "if/else into a local instead of a materialised setcc argument (copy hint: cursor-neutral)",
    "share a store/call at a join (`goto`, one tail) instead of a per-path copy that is merged later",
    "a named local that reaches a second block (coloured: 0 picks per use) instead of re-reading memory",
    "a call result used directly (`f(g())`, `t = g()`: eax copy hint, 0) instead of a value reloaded from memory",
    "compare memory against a constant directly (`if (p->f == 3)`: a split load, not rr) instead of a local",
    "a constant/immediate (`p->c = 0`, `push 5`: no pick); a ternary with branches into a local",
    "a destination that can merge with a dying source (`x = x->next`-style reuse: no pick)",
]


def norm(text):
    """Register-free, address-free shape of one instruction (for the alignment)."""
    return REGTOK.sub("R", match._distance_text(text))


def regs_of(text):
    return [FAM[m] for m in REGTOK.findall(text)]


def dest_of(text):
    """(dest register family, fresh) of an instruction, or (None, False)."""
    mn, _, ops = text.partition(" ")
    parts = [p.strip() for p in ops.split(",")]
    if not parts or parts[0] not in FAM:
        return None, False
    d = FAM[parts[0]]
    if mn in FRESH:
        return d, True
    if mn in SELFCLR and len(parts) == 2 and parts[1] in FAM and FAM[parts[1]] == d:
        return d, True
    if mn in ("or",) and len(parts) == 2 and parts[1] in ("0xffffffff", "-1"):
        return d, True
    if mn == "pop":
        return d, True
    return d, False


def listing(asm, sym):
    """{offset: absolute file line} of the function's instructions in a /FAsc listing."""
    on, line, out = False, 0, {}
    for l in open(asm, errors="replace"):
        if l.startswith(sym + "\tPROC") or l.startswith(sym + " PROC"):
            on = True
        elif on and " ENDP" in l:
            break
        elif on:
            m = re.match(r"; (\d+)\s+:", l)
            if m:
                line = int(m.group(1))
                continue
            m = re.match(r"\s+([0-9a-f]{5})\t", l)     # a long instruction continues on the next line
            if m:
                out[int(m.group(1), 16)] = line
    return out


def picks_of(log, key):
    """The function's @L / @G / @S lines (C2 relative lines), in log order."""
    out, on, busy = [], False, None
    for l in open(log, errors="replace"):
        if l.startswith("@F"):
            on = key in l
        elif on and l.startswith("@B"):
            out.append({"tag": "B"})
        elif on and l.startswith("@U"):          # the busy set of the next @G (rapatch.py)
            busy = int(l.split("=")[1], 16)
        elif on and l[:2] in ("@L", "@G", "@S"):
            d = dict(x.split("=", 1) for x in l.split()[1:])
            d["tag"] = l[1]
            if l[1] == "G":
                d["busy"], busy = busy, None
            out.append(d)
    return out


def busy_regs(mask):
    """C2's register bitset (bit n = register n) -> 'ecx,esi'; None (an older log without @U) -> '?'."""
    if mask is None:
        return "?"
    return ",".join(REG[n] for n in range(1, 9) if mask >> n & 1) or "-"


def align(orig, ours):
    """[(our index, original index)] of instructions the alignment pairs (equal shapes, and equal-length
    replace runs with the same mnemonics)."""
    a, b = [norm(t) for _, t in orig], [norm(t) for _, t in ours]
    pairs = []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(a=a, b=b, autojunk=False).get_opcodes():
        if tag == "equal" or (tag == "replace" and i2 - i1 == j2 - j1):
            for k in range(i2 - i1):
                if orig[i1 + k][1].split(" ")[0] == ours[j1 + k][1].split(" ")[0]:
                    pairs.append((j1 + k, i1 + k))
    return pairs


def scan(c, busy, reg):
    """The register the rr scan takes from cursor c with our busy set (reg, ours, is known to be free)."""
    for k in range(3):
        r = RR[(c + k) % 3]
        if r not in busy or r == reg:
            return r
    return None


def possible(c, busy, reg):
    """Registers the rr scan from cursor c can take with our busy set: a skipped register is busy, ours (reg)
    is free, a register our scan never reached may be either."""
    out = []
    for k in range(3):
        r = RR[(c + k) % 3]
        if r in busy and r != reg:
            continue
        out.append(r)
        if r == reg:
            break
    return out


def candidates(cur, busy, reg):
    """Cursor positions from which the rr scan (eax, ecx, edx from the cursor, skipping busy) takes reg."""
    out = set()
    for c in range(3):
        for k in range(3):
            r = RR[(c + k) % 3]
            if r not in busy or r == reg:
                if r == reg:
                    out.add(c)
                break
    return out


def run(cpp, va, show_all=False, splits=False, tree="ralog"):
    """Print the pick table and the phase breaks; return {sym, key, nd, log, rows, divs, base, src, split_rows}
    (rows: one dict per @L pick, in log order: line, reg, how, i, orig, cur/before/after for rr picks; divs: the
    phase breaks, {row, from, need, sync})."""
    log, asm, obj = c2.compile_tu(tree, cpp, fa="/FAsc", outname="pickdiff")
    sym, key = c2.resolve(obj, va)
    funcs = match.read_coff(obj)
    catalog = match.load_catalog()
    _, nd, size, _, body = match.analyze(funcs[sym][0], funcs[sym][1], va, catalog)
    masked = funcs[sym][1]
    ours = match.asm_lines(body, 0, masked)
    orig = match.asm_lines(match.original(va, size), 0)
    lines = listing(asm, sym)
    base = c2.first_line(asm, sym, cpp)
    src = open(cpp, errors="replace").read().splitlines()
    text = lambda n: src[n - 1].strip() if 0 < n <= len(src) else ""   # noqa: E731
    pairs = dict(align(orig, ours))
    ev = picks_of(log, key)
    if not ev:
        sys.exit(f"{key}: no picks in {log} (is the ranames tree current? `c2.py setup`)")

    # our instructions per line, with fresh destination registers
    by_line = {}
    for i, (off, t) in enumerate(ours):
        d, fresh = dest_of(t)
        if d and fresh:
            by_line.setdefault(lines.get(off, 0), []).append(i)
    claimed = set()

    def claim(line, reg, prefer_split, rr_only=False):
        """Our instruction index for a pick of reg at line (first unclaimed fresh write; a split prefers a
        load whose next reader uses it as a second ALU/compare operand or pushes it)."""
        cands = []
        for ln in (line, line - 1, line + 1, line - 2, line + 2):   # C2's line can be a neighbour of the listing's
            cands = [i for i in by_line.get(ln, []) if i not in claimed and dest_of(ours[i][1])[0] == reg]
            if cands:
                break
        if rr_only:     # an rr temp is rarely a register copy (a copy has a copy hint): those last
            cands.sort(key=lambda i: bool(re.match(r"mov \w+, \w+$", ours[i][1])))
        if not cands:
            return None
        if prefer_split is not None:
            def splitlike(i):
                if not ours[i][1].startswith("mov ") or "[" not in ours[i][1]:
                    return 0
                for j in range(i + 1, min(i + 4, len(ours))):
                    t = ours[j][1]
                    if reg in regs_of(t):
                        mn, _, ops = t.partition(" ")
                        ps = [p.strip() for p in ops.split(",")]
                        return 1 if (len(ps) == 2 and reg in regs_of(ps[1]) and reg not in regs_of(ps[0])) \
                            or mn == "push" else 0
                return 0
            cands.sort(key=lambda i: -splitlike(i) if prefer_split else splitlike(i))
        claimed.add(cands[0])
        return cands[0]

    # splits first where a line has both kinds and the same register: claim(.., True) takes split-like loads
    rows = []
    nsplit = {}
    for e in ev:
        if e["tag"] == "S":
            k = (int(e["line"]) + base, REG[int(e["reg"])])
            nsplit[k] = nsplit.get(k, 0) + 1
    split_rows = []
    chain = []           # GetReg calls of the current block in walk order (bottom up)
    for e in ev:
        if e["tag"] == "B":
            chain = []
        elif e["tag"] == "G":
            chain.append((int(e["line"]) + base, int(e["op"], 16), REG[int(e["reg"])] if int(e["reg"]) < 9 else "?",
                          e["ins"], e.get("busy")))
        elif e["tag"] == "S":
            ln, reg = int(e["line"]) + base, REG[int(e["reg"])]
            i = claim(ln, reg, True)
            k = max((n for n, c in enumerate(chain) if c[3] == e["ins"]), default=len(chain))
            split_rows.append({"line": ln, "reg": reg, "i": i, "before": chain[:k],
                               "busy": chain[k][4] if k < len(chain) else None})
    for e in ev:
        if e["tag"] != "L":
            continue
        ln, reg = int(e["line"]) + base, REG[int(e["reg"])]
        how = {"1072ebd5": "rr", "1072ec84": "pref"}.get(e["via"], "any")
        i = claim(ln, reg, False if nsplit.get((ln, reg)) else None, how == "rr")
        rows.append({"line": ln, "reg": reg, "how": how, "i": i})

    def orig_reg(i, reg):
        if i is None or i not in pairs:
            return None
        o = orig[pairs[i]][1]
        a, b = regs_of(ours[i][1]), regs_of(o)
        if len(a) != len(b):
            return None
        return b[a.index(reg)] if reg in a else None

    # replay the cursor: carry every possible drift d (original cursor = ours + d) through the picks, with
    # our busy set (the registers our scan skipped); a known original register keeps the d that give it
    drift = {0}          # possible (orig - ours) cursor offsets before the next rr pick
    cur = 0              # our cursor before the pick
    last_known = -1      # the last rr row whose original register was known and consistent
    divs = []
    for n, r in enumerate(rows):
        r["orig"] = orig_reg(r["i"], r["reg"]) if r["i"] is not None else None
        if r["how"] != "rr":
            continue
        busy, k = set(), cur
        while RR[k % 3] != r["reg"] and len(busy) < 3:
            busy.add(RR[k % 3])
            k += 1
        r["cur"], r["before"] = RR[cur], set(drift)
        pred = {d: scan((cur + d) % 3, busy, r["reg"]) for d in drift}
        o = r["orig"]
        if o in RR:
            ok = {d for d in drift if o in possible((cur + d) % 3, busy, r["reg"])}
            pred.update({d: o for d in ok})
            if not ok:          # the number of picks changed between the last known pick and this one
                need = {(c - cur) % 3 for c in candidates(cur, busy, o)}
                divs.append({"row": n, "from": set(drift), "need": need, "sync": last_known})
                after = {(RR.index(o) - RR.index(r["reg"])) % 3}
            else:
                after = {(RR.index(pred[d]) - RR.index(r["reg"])) % 3 for d in ok}
            last_known = n
        else:
            after = {(RR.index(pred[d]) - RR.index(r["reg"])) % 3 for d in drift if pred[d] in RR}
        drift = after or {0, 1, 2}
        r["after"] = set(drift)
        cur = (RR.index(r["reg"]) + 1) % 3

    info = {"sym": sym, "key": key, "nd": nd, "log": log, "rows": rows, "divs": divs, "base": base, "src": src,
            "split_rows": split_rows}
    # print
    print(f"# {sym}  (diff {nd}; raw: {log})")
    print("# picks in IL order. cur = our rr cursor before; orig = the original's register for the same"
          " instruction (? = not paired / not found);")
    print("# drift = original cursor - ours after the pick (mod 3; 1 = original one pick ahead). `gone` = the"
          " instruction is not in our code (merged away).")
    print(f"  {'#':>3} {'line':6} {'how':4} {'cur':4} {'ours':5} {'orig':5} {'drift':6} {'off':>5}  source")
    divrows = {d["row"]: d for d in divs}
    for n, r in enumerate(rows):
        off = f"{ours[r['i']][0]:5x}" if r["i"] is not None else " gone"
        o = r["orig"] or "?"
        dr = ""
        if r["how"] == "rr":
            dr = ",".join(("+0", "+1", "-1")[x] for x in sorted(r["after"])) if len(r["after"]) < 3 else "?"
        mark = " <-- phase break" if n in divrows else (" *" if r["orig"] and r["orig"] != r["reg"] else "")
        curn = r.get("cur", "") if r["how"] == "rr" else ""
        print(f"  {n:3d} L{r['line']:<5} {r['how']:4} {curn:4} {r['reg']:5} {o:5} {dr:6} {off}  "
              f"{text(r['line'])[:58]!r}{mark}")
    if splits:
        print("# split (Riscify) loads: per-block backward walk; a different register here comes from the")
        print("# add/sub/cmp/test/push instructions AFTER it in the same block, not from the rr phase.")
        for s in split_rows:
            o = orig_reg(s["i"], s["reg"]) if s["i"] is not None else None
            off = f"{ours[s['i']][0]:5x}" if s["i"] is not None else " gone"
            print(f"      L{s['line']:<5} split {s['reg']:5} {o or '?':5} {off}  {text(s['line'])[:58]!r}"
                  + (" *" if o and o != s["reg"] else "") + f"  busy={busy_regs(s['busy'])}")
            if o and o != s["reg"]:
                prev = s["before"][-1] if s["before"] else None
                print("        GetReg scans eax ecx edx esi edi ebx ebp from the entry after the previous call's register"
                      " (block start: eax), taking the first free one the function already uses (then any free);")
                print(f"        previous calls in this block (walk order, i.e. instructions BELOW it; busy set): "
                      + (", ".join(f"L{c[0]} op{c[1]:x}->{c[2]} [{busy_regs(c[4])}]" for c in s["before"][-6:])
                         or "none (first call)"))
                if s["busy"] is not None:
                    bz = busy_regs(s["busy"]).split(",")
                    print(f"        busy at this call (ours): {','.join(bz)}; the original's {o} was "
                          + ("BUSY here in ours: the original's live set differs (a value dies earlier/later)"
                             if o in bz else "free here in ours: the scan start (previous call) or the used-register"
                             " preference differs"))
                L7 = ["eax", "ecx", "edx", "esi", "edi", "ebx", "ebp"]
                if o in L7:
                    print(f"        the original's {o} needs the previous call to end on {L7[L7.index(o) - 1]} (or the"
                          f" registers between to be live); ours ended on {prev[2] if prev else 'none (reset)'}")
    bad = [s for s in split_rows if s["i"] is not None and orig_reg(s["i"], s["reg"]) not in (None, s["reg"])]
    if not divs:
        mism = [r for r in rows if r["orig"] and r["orig"] != r["reg"]]
        print("\n# no rr phase break" + (f" ({len(mism)} pick(s) differ without a phase change: copy hints,"
                                         " busy sets or colour-pass registers)" if mism else ""))
        if bad:
            print(f"# {len(bad)} split load(s) differ: see -s (per-block rule)")
        return info
    for d in (divs if show_all else divs[:1]):
        n = d["row"]
        r = rows[n]
        p = d["sync"] if d["sync"] >= 0 else None
        delta = sorted({(x - y) % 3 for x in d["need"] for y in d["from"]})
        inwin = [k for k in range((p if p is not None else -1) + 1, n) if rows[k]["how"] == "rr"]
        dtxt = []
        for x in delta:
            if x == 1:
                dtxt.append("+1: the original made one pick MORE here (or two fewer)")
            elif x == 2:
                dtxt.append("-1: the original made one pick FEWER here (or two more)"
                            + ("; ours makes no rr pick after the last in-step one, so the extra pick is in that"
                               " statement (its register still fit) or the original made two more (hidden, e.g."
                               " merged-away copies) or its busy set differs" if not inwin else ""))
        dtxt = " | ".join(dtxt)
        fmt = lambda S: "/".join(("+0", "+1", "-1")[x] for x in sorted(S))   # noqa: E731
        print(f"\n# phase break at pick {n} (L{r['line']}, ours {r['reg']} from cursor {r['cur']}, original "
              f"{r['orig']}): drift {fmt(d['from'])} -> {fmt(d['need'])}")
        print(f"# {dtxt}")
        lo = rows[p]["line"] if p is not None else base + 1
        print(f"# the extra/missing pick is in IL (codegen) order between pick {p if p is not None else '-'} "
              f"(L{lo}) and pick {n} (L{r['line']}):")
        k0 = (p if p is not None else -1) + 1
        while p is not None and k0 > 0 and rows[k0 - 1]["line"] == rows[p]["line"]:
            k0 -= 1       # the in-step pick's own statement can hold the extra pick (its register still fits)
        for k in range(k0, n):
            q = rows[k]
            print(f"#   pick {k} L{q['line']} {q['how']} {q['reg']}{' (in step)' if k <= (p if p is not None else -1) else ''}"
                  f"{' (gone: merged away, still counted)' if q['i'] is None else ''}  {text(q['line'])[:60]!r}")
        lines_between = sorted({ln for ln in lines.values() if min(lo, r["line"]) <= ln <= max(lo, r["line"])})
        print(f"#   source lines with code in between: {', '.join(f'L{x}' for x in lines_between[:30])}"
              + (" ..." if len(lines_between) > 30 else ""))
        if lo > r["line"]:
            print("#   (the later pick has a lower line: codegen order differs from source order here,"
                  " e.g. a goto target or a loop-sunk block)")
        # registers that differ in the window on instructions that are not picks: a colour-pass value or a
        # busy register differs there, so the break may not be a pick count at all
        i0 = rows[p]["i"] if p is not None and rows[p]["i"] is not None else 0
        i1 = r["i"]
        pickset = {q["i"] for q in rows} | {q["i"] for q in split_rows}
        other = []
        for i in range(min(i0, i1), max(i0, i1) + 1):
            if i in pickset or i not in pairs:
                continue
            a, b = regs_of(ours[i][1]), regs_of(orig[pairs[i]][1])
            if a != b:
                other.append(f"{ours[i][0]:x} {ours[i][1]!r} / orig {orig[pairs[i]][1]!r}")
        if other:
            print("#   caution: non-pick registers differ in this window too (a colour-pass value or a busy")
            print("#   register differs, so the phase may be fine and the busy set is not):")
            for o in other[:6]:
                print("#     " + o)
        nxt = [k for k in range(n + 1, len(rows)) if rows[k]["how"] == "rr" and rows[k]["orig"] in RR]
        if nxt and nxt[0] in divrows and sorted({(x - y) % 3 for x in divrows[nxt[0]]["need"]
                                                 for y in divrows[nxt[0]]["from"]}) == sorted((-x) % 3 for x in delta):
            print(f"#   the next known pick ({nxt[0]}) breaks back: pick {n} alone differs in kind (in the original it"
                  " is a copy-hint/merged register or sees another busy set), not the pick count")
        for x in delta:
            if x:
                print("# spellings to try (" + ("add one pick" if x == 1 else "remove one pick") + "):")
                for s in (ADD if x == 1 else REMOVE):
                    print("#   - " + s)
    if len(divs) > 1 and not show_all:
        print(f"\n# {len(divs) - 1} later phase break(s); -a lists them (fix the first one first)")
    if bad:
        print(f"# {len(bad)} split load(s) differ too: see -s (per-block rule, not the rr phase)")
    return info


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cpp")
    ap.add_argument("addr")
    ap.add_argument("-a", action="store_true", help="list every phase break, not only the first")
    ap.add_argument("-s", action="store_true", help="also list the split (Riscify) loads")
    ap.add_argument("--tree", default="ralog", help="c2.py tool/tree to compile with (default: ranames)")
    a = ap.parse_args()
    run(os.path.abspath(a.cpp), int(a.addr, 16), a.a, a.s, a.tree)


if __name__ == "__main__":
    main()

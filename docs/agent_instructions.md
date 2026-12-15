# Agent instructions — matching + class structuring toward a full decomp

Working instructions for an autonomous agent (opencode `/goal`, or any local agent).
The goal itself is one line; this file says how to work toward it.

This repo is a byte-exact VC6 matching decompilation of Age of Empires II (1999).

**Read once at the start:** CLAUDE.md, this file, and the "Current state" block at the top
of docs/agent_progress.md. Read docs/matching.md by section when a diff needs it
(`grep -n '^#' docs/matching.md`), not front to back. **After a context compaction,
re-read only this file and the Current state block.** Turns are the scarce resource: every
rule below exists to save them.

## End state (the goal)
- **Every game function is matched.** "Game function" means every non-CRT function in
  data/function_map.json. CRT/library code (>= 0x5F8EE0) comes last, if at all.
- **Every body lives in its real owning class TU.** The `free_*.cpp` files hold only true
  free functions.
- **One authoritative header per class.** It has named fields, a real inheritance chain,
  and no duplicate local views.

## Tools (use these instead of ad-hoc scripts)
| Need | Command |
|---|---|
| What is next | `./venv/bin/python Scripts/match.py --next 30` (unmarked, then open WIPs closest first; parked ones excluded) |
| Everything about an address | `./venv/bin/python Scripts/lookup.py 0xADDR [...]` (real start/fragment, size, owner, marker file:line, last diff, parked note) |
| A class's methods and states | `./venv/bin/python Scripts/lookup.py C_vt6258F8` |
| Who calls it | `./venv/bin/python Scripts/lookup.py --callers 0xADDR` |
| Original asm | `./venv/bin/python Scripts/match.py --target 0xADDR` |
| Diff one function | `./venv/bin/python Scripts/match.py Source/<mod>/<File>.cpp --func 0xADDR` (only that diff, plus any MATCH you broke; prints "N instructions differ") |
| VC6 listing | add `--asm`: written to `build/vc6/<dir>/<File>.asm`. Never write listings, scratch files or logs in the repo root |
| Register / block-order diffs | `Scripts/c2/{ralog,prio,jumps,inl,sched}.sh <file.cpp> 0xADDR`, docs/c2_tools.md |
| Park a function | `./venv/bin/python Scripts/lookup.py --park 0xADDR "remaining diff" "what was tried" "N compiles"` |

Data file shapes are in the `Scripts/lookup.py` docstring. Don't guess them in throwaway
scripts (function_map.json and class_map.json are lists; the catalog is `{"functions": [...]}`
with int addresses). Python is always `./venv/bin/python`.

## Priority order
1. **Open WIPs, closest first** (`match.py --next 30`). Their comment says what is left.
2. **Structuring** (see below), one cycle per ~4 matching cycles.
3. **Parked WIPs** only when docs/matching.md gains a lever that addresses their recorded
   remaining diff. Unpark with `lookup.py --unpark 0xADDR` and say which lever in the log.
4. XAudio's 10 unmarked bodies (VC5 toolchain, already wired in match.py), then CRT.

## Matching cycle
1. `match.py --next 30`, then pick 3–5 functions, preferably in one class/TU.
2. For each function:
   - `lookup.py 0xADDR`, `match.py --target 0xADDR`, and `grep -n "sub_00ADDR" Source/lifted/*.c`
     for the lifted C (logic and callers).
   - New body: find the owner **before** writing (ctor/vtable, `this` offsets, callers' ecx,
     matched neighbours). Write `WIP_FUNC(0xADDR)` + a name ending in `_ADDR` in the owning
     TU in address order.
   - Iterate with `match.py <TU> --func 0xADDR` until OK, then change the marker to `MATCH_FUNC`.
3. **Budget: 15 compiles of one function** (or ~45 minutes). Before attempt 10, look up the
   diff's category in docs/matching.md and try the documented lever for it. At the budget:
   leave `WIP_FUNC` with a one-line comment above it (remaining diff, what was tried), run
   `lookup.py --park ...`, and move on. Don't come back to it in this session.
4. Bodies over 2 KB: only when the queue has nothing closer.

## Structuring cycle (pick one)
- Fold a TU-local view class into its authoritative header (`structure_report.py --views`
  lists the TUs that still carry view-class MATCH bodies).
- Move bodies out of `free_*.cpp` into their owner TU once the owner is proven.
- Rename placeholders (`field_XX`, `M_xxxxxx`, `slot_NN`) where matched code proves the
  meaning; `structure_report.py` prints the counts.
- Put the scattered CRT / file-IO helper declarations into one shared header.

Structuring rules:
- One class or one file per commit.
- Moving a body to another TU changes VC6 per-TU state (docs/matching.md: the C1 symbol
  counter), so the destination file must still show every moved function OK. If it doesn't,
  move it back.
- Keep address order within a TU.
- The probe TUs must stay natively self-contained: `app/C_cluster_405790`,
  `app/C_cluster_40F0C0`, `app/C_vt61DA40`, `game/C_vt61E328`, `ui/C_vt6234C8`. Guard
  bodies there that call out with `#ifndef MATCHED_NATIVE`.
- Objects with a guest layout keep raw offsets, and never get a real vptr natively. Use
  `GPTR(T)` (Source/guest_ptr.hpp) for guest pointer fields.

## Proven VC6 tricks (more in docs/matching.md)
- Wrong callee convention or return type (thiscall vs stdcall, hidden struct return) is
  the #1 cause of a diff.
- Statement order steers store scheduling. For store-order-only diffs run
  `Scripts/hc_order.py SPEC.py` (spec format in its docstring).
- Base/index swapped in `[a+b*4]`: SIB order rule (docs/matching.md) — name the field
  pointer (`T** p = &field; (*p)[i]`) or add dead locals.
- Spill-reload order differs only by a symbol renumbering: the C1 symbol counter
  (`SymPad_<ADDR>` enum, docs/matching.md).
- `if (x > 1) return 1; return 0;` rather than `return x > 1;`.
- Ternary vs if/else changes tail merges. `static inline int Min(a,b)` keeps dead
  compares the original has.
- Put switch cases in body-address order, with an explicit `case 0:`.
- Re-read fields instead of caching them in locals (or the reverse).
- Real C++ ctor/dtor classes give EH frames. Define a callee *after* its caller (address
  order) or VC6 may drop EH-state stores.
- If the body continues past the catalog size, measure the real size and add
  `"0xADDR": bytes` to data/size_overrides.json.

## Commits
Commit per **batch** (a matching cycle of 3–5 functions, or one structuring change), not
per function.

Before every commit:
1. `./venv/bin/python Scripts/match.py` prints `[N/N] MATCH_FUNCs OK` with N ≥ the last
   commit's. **Never break a MATCH_FUNC.** If a header edit breaks another TU, fix it or
   revert your edit. (A full run also refreshes the WIP distances `--next` sorts by.)
2. `./venv/bin/python Scripts/check_calls.py` prints 0 MATCH mismatches.
3. `git status`: no binaries, no game data, no `*.asm`/scratch files, nothing under
   game/ reference/ refs/ build/. Stage only your own files.
4. Message: `Matching: <class/area> +N MATCH (<total> total)` or `Structure: <what>`.

Native build + boot: after a structuring commit, after any header change, and at the end
of a round (not after every matching batch):
```
Scripts/build_matched.sh && RUN=0 Scripts/build_matched_boot.sh
build/matched_boot/aoe_matched_boot --headless   # must print "menu populated"
```
build_matched must report 0 failed TUs and 0 probe failures.

## End of a round (~4 matching cycles + 1 structuring cycle)
```
./venv/bin/python Scripts/class_map.py && ./venv/bin/python Scripts/decomp_dashboard.py
./venv/bin/python Scripts/module_report.py                          # -> docs/module_progress.md
./venv/bin/python Scripts/phase_report.py data/call_phases.tsv      # -> docs/call_phases/
```
Rewrite the Current state block in docs/agent_progress.md (keep it under ~25 lines) and
commit these with the round's last commit.

## Progress log
Append one line per batch commit, without reading the file:
```
cat >> docs/agent_progress.md <<'EOF'
| 2026-12-16 | <hash or (this commit)> | 6475 | +4: 0x5EC1F0, 0x525F50 (...); parked 0x...; fact: ... |
EOF
```
Ownership facts and new matching levers go in the line too; levers that generalise go in
docs/matching.md.

## Don'ts
- Don't rewrite whole files, or regenerate a TU from a script: use small edits.
- Don't promote a function on a scratch compile. Only the real TU compiled by match.py counts.
- Don't use differential testing (verify_one.py) as proof of a match.
- Don't add new pointer-in-int stores in natively built code. Keep such bodies under
  `#ifndef MATCHED_NATIVE`.
- Don't reopen a parked function without a new lever.
- Don't edit CLAUDE.md, permissions, or tooling config.
- Don't push.

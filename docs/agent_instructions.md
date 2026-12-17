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
| Scratch register one step off (eax/ecx/edx rotation) | `./venv/bin/python Scripts/c2/pickdiff.py <file.cpp> 0xADDR [-s]`: first round-robin phase break, the statements around it and spellings (docs/matching.md "Round-robin picks") |
| Would one more/fewer rr pick fix it? | `./venv/bin/python Scripts/c2/pickwhatif.py <file.cpp> 0xADDR --scan` (what-if cursor shift at every rr pick, pairs round pickdiff's break; MATCH + the statement; `--at N --shift K` for one; docs/c2_tools.md "pickwhatif") |
| Which WIPs are rr pick-count problems, at which statement? | docs/pick_scan.md (generated); `./venv/bin/python Scripts/c2/pickscan.py --list <list>` rescans what changed (pickwhatif --scan per WIP, cached in build/study/pickscan/results.json; `--md` only rewrites the doc) |
| Is a register diff pure colour order? | the what-if allocator, `Scripts/c2/whatif/` (section "Register diffs: what-if first" below) |
| x87 expression trees, ours vs original | `./venv/bin/python Scripts/x87tree.py 0xADDR SIZE --sp` vs `... 0xADDR build/vc6/<dir>/<File>.obj --sp` |
| Which CRT function is this? | `./venv/bin/python Scripts/crt_ident.py [0xADDR]` -> data/crt_ident.json (band vs VC6 LIBC.LIB/LIBCMT.LIB objects; exact/near/fragment/thunk count as library); `lookup.py` shows it |
| How are the WIP diffs distributed? | `./venv/bin/python Scripts/wip_report.py` (after a full match.py run) -> docs/wip_distribution.md: buckets by distance and share, per module, largest, big-and-close, restructuring candidates |
| What kind of diff is left in a WIP? | `./venv/bin/python Scripts/wip_triage.py [0xADDR ...]` (after a full match.py run; reads its objs) -> docs/wip_triage.md: distance split into registers / slots / order / structure with the matching next step, plus logic flags (one-sided field offsets, constants, call counts) to check first |
| Permute one WIP body (random mutations) | `./venv/bin/python Scripts/permute/permute.py 0xADDR [--time 2h] [--jobs N] [--seed S]`; `--parked --max-diff 20 --time-each 30m`; `--report` (docs/permuter.md) |

Data file shapes are in the `Scripts/lookup.py` docstring. Don't guess them in throwaway
scripts (function_map.json and class_map.json are lists; the catalog is `{"functions": [...]}`
with int addresses). Python is always `./venv/bin/python`.

## Priority order
1. **Reopened colour-order WIPs** in data/reopened.json (14 functions). The register-colour study
   proved these are (mostly) a colour-priority order problem and recorded the target for each
   (e.g. "vis needs > 26 or o < 24"). Work them with the what-if workflow below and Rules 1-2.
   Remove an entry from data/reopened.json when it matches, or park it again with the result.
2. **Open WIPs, closest first** (`match.py --next 30`). Their comment says what is left. The
   "instructions differ" count is accurate now (relocation noise and jump tables are excluded).
3. **Structuring** (see below), one cycle per ~4 matching cycles.
4. **Parked WIPs** (data/parked.json, 186) only when docs/matching.md gains a lever that addresses
   their recorded remaining diff. Unpark with `lookup.py --unpark 0xADDR` and say which lever.
5. XAudio's 10 unmarked bodies (VC5 toolchain, already wired in match.py), then CRT.

## What usually closes a WIP (from waves 8-11, ~180 matches; details in docs/matching.md)
- **Logic bugs first.** 13 WIPs had real errors that looked like "register plateaus": wrong return
  type (a short override returning the base call's result), missing return, wrong variable tested,
  wrong call argument, wrong parameter written (re-derive `[esp+X]` offsets after every push),
  inverted test, wrong element width (`mov cx,[eax+ecx*4]` = 4-byte entries), wrong import called.
  Before tuning registers, check the body's logic against `--target` line by line.
- **Block structure**: single-exit nesting with one final return; one `switch` instead of a compare
  chain (unreachable case values still count for the switch tree); explicit loop latch
  `if (++i >= n) break;`; `while (1)` vs `for (;;)`; flag do-while instead of `goto retry`;
  which tail survives cross-jumping (`break` vs `return`, last `return` in source is the head).
- **Operand order** (`[a+b]`, `a + b`): C2 orders by symbol-id key (first-reference order). Named
  field pointer + dead `int padN = 0;` locals to move the id; read keys with `c2.py raw opdump5`.
- **Register picks**: named locals for call arguments, inline getters on one compare operand,
  re-reading a field instead of a cached local (or the reverse), parentheses as no-op nodes.

## Register diffs: what-if first
Before trying source variants on a register-allocation diff:
1. Copy the TU: `./venv/bin/python Scripts/c2/whatif/mkcopy.py Source/<mod>/<File>.cpp <name>`
   (writes build/study/<name>.cpp; never edit Source/ for experiments).
2. See the colour order: `Scripts/c2/ralog.sh build/study/<name>.cpp 0xADDR` (names, priorities).
3. Force one variable's priority: `bash Scripts/c2/whatif/whatif.sh <name> 0xADDR '_var$=PRIO'`
   (listing-name prefix, e.g. `_id$`, `_start$`). Or sweep: `./venv/bin/python
   Scripts/c2/whatif/autowhatif.py build/study/<name>.cpp 0xADDR`.
4. If forcing one range matches, the diff is a pure priority delta: find a source change that moves
   that variable's priority by the needed amount:
   - **Rule 1**: register allocation runs *before* cross-jumping, so writing identical case/arm
     bodies separately (they get merged back later) raises the priority of variables assigned in
     them, with no change to the final code (`Scripts/c2/whatif/splitcases.py` for the
     `case 2: case 3: case 56:` pattern). Matched six DropId functions.
   - **Rule 2**: give a variable redefined in a hot loop its own copy for that region:
     `int s = start; while (...) {...; s = c;} start = s;` (matched 0x455590). A copy with a single
     definition is coalesced away and does nothing.
   - Or end a live range earlier, or add/remove uses in busy blocks (priority = sum over blocks of
     block count x weight x uses).
5. If nothing matches when forced, it isn't colour order: stop tuning priorities (round-robin
   cursor, CSE, frame slots or scheduling instead) and use the other levers or park it.

**No forcing hacks without recording them.** A match that depends on artificial padding (dozens or
more dead locals, SymPad enums, `int padN` beyond a handful) is allowed but must say so in the
comment above the MATCH_FUNC, so it can be revisited when a natural form turns up.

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

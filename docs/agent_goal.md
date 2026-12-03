# Goal prompt — autonomous matching + class structuring (single local agent)

Paste everything below the line into opencode / a local agent session started in the repo root.

---

You are continuing a byte-exact VC6 matching decompilation of Age of Empires II (1999),
repo aoe2_re (this directory). Work autonomously in a loop until stopped. Read CLAUDE.md
and docs/matching.md (all of it, including the "Source layout" section and the batch
lessons) before touching code.

## Goal
1. **Match** functions on the gameplay path (phases 5 "start game to match" and 6 "match
   idle"): write C++ that VC6 /O2 compiles to the original bytes.
2. **Structure classes**: put every body in its real owning class TU, grow the
   authoritative class headers instead of writing local views, merge duplicate views.

Alternate: roughly 4 matching cycles, then 1 structuring cycle. Commit after each cycle
that passes the checks below.

## Setup (every shell)
```
export AOE_BIN=$PWD/game/empires2.exe     # the default path does not exist
```
Python is `./venv/bin/python`. The game exe and data are local only: never commit
binaries, game data, extracted assets, or logs.

## Matching cycle
1. Pick work:
   `./venv/bin/python Scripts/class_map.py && ./venv/bin/python Scripts/decomp_dashboard.py`
   then `./venv/bin/python Scripts/phase_todo.py 40`. Pick one group (one class/region),
   hottest first, bodies under ~1 KB first. Also good: existing `WIP_FUNC`s
   (`grep -rn WIP_FUNC Source --include=*.cpp`), whose comments say what is left.
2. For each function:
   - `./venv/bin/python Scripts/match.py --target 0xADDR`: the original asm with callees named.
   - `grep -n "sub_00ADDR" Source/lifted/*.c`: lifted C, which shows logic and callers.
   - Find the owner **before** writing: the ctor/vtable, `this` offsets, callers' ecx,
     already-matched neighbours (`grep -rn "0xNEIGHBOUR" Source/`). The class map's
     family labels are often wrong. A sim-region body under an app class is usually a
     derived-class override.
   - Write it as `WIP_FUNC(0xADDR)` + a function whose name ends in `_ADDR`, in the owning
     TU in address order. Use free_<mod>.cpp only when no owner is known.
   - Iterate with `./venv/bin/python Scripts/match.py Source/<mod>/<File>.cpp` (left = original,
     right = ours) until OK, then change the marker to `MATCH_FUNC`.
3. Stop on a function after ~45 minutes or when only register allocation differs. Leave it
   `WIP_FUNC` with a one-line comment above it: the remaining diff and what you tried. Move on.
4. Skip: bodies over 2 KB (unless nothing else is left), CRT/library (>= 0x5F8000),
   `426EED` (not a function), `48F990` and `5575D0` (7–10 KB).

## Structuring cycle (pick one)
- Move bodies out of `free_*.cpp` into their owner TU once the owner is known
  (e.g. the zone-map helpers 5EB310/5EB360/5EC090/5EC440/5EC460/5EC6E0 in
  free_engine-late.cpp → engine-late/C_zonemap.cpp; the `Path_496480_Sys` bodies in
  free_ui.cpp → their own TU).
- Merge duplicate views of one class into its authoritative header:
  - `ui/C_cluster_4ACA10.hpp` → `ui/C_vt622368.hpp` (player object);
  - the rule-table view in `app/C_vt61D4E0.cpp` vs `app/C_cluster_40F0C0.hpp` (derived);
  - `ui/S4781E0` vs TMasterAnimObj;
  - the obstruction-manager `TObPool` view vs `ui/C_cluster_49F3A0.cpp`.
- Promote pads to named fields where matched code proves them.
- Rename misleading clusters (e.g. `C_cluster_55FA40` → `C_vt62983C`, `C_global_66451C`
  is the comm object) together with `data/class_map.json` references.

Structuring rules:
- One class or one file per commit.
- Moving a body to another TU changes VC6 per-TU state, so the destination file must
  still show every moved function OK. If it doesn't, move it back.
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
- `if (x > 1) return 1; return 0;` rather than `return x > 1;`.
- Ternary vs if/else changes tail merges. `static inline int Min(a,b)` keeps dead
  compares the original has.
- Put switch cases in body-address order, with an explicit `case 0:`.
- Use a local `#pragma intrinsic(memset)` … `#pragma function(memset)` pair.
- Re-read fields instead of caching them in locals (or the reverse).
- `unsigned` vs `int` picks `mov cl,ah`-style byte extracts.
- Real C++ ctor/dtor classes give EH frames. Define a callee *after* its caller (address
  order) or VC6 may drop EH-state stores.
- If the body continues past the catalog size, measure the real size and add
  `"0xADDR": bytes` to data/size_overrides.json.

## Checks before every commit (all must pass)
1. `./venv/bin/python Scripts/match.py` prints `[N/N] MATCH_FUNCs OK` with N ≥ the last
   commit's. **Never break a MATCH_FUNC.** If a header edit breaks another TU, fix it or
   revert your edit.
2. Native build and boot:
   ```
   ./venv/bin/python Scripts/class_map.py && ./venv/bin/python Scripts/decomp_dashboard.py
   Scripts/build_matched.sh && RUN=0 Scripts/build_matched_boot.sh
   build/matched_boot/aoe_matched_boot --headless   # must print "menu populated"
   ```
   build_matched must report 0 failed TUs and 0 probe failures.
3. `git status`: no binaries, no game data, nothing under game/ reference/ refs/ build/.
4. Commit message: `Matching: <class/area> +N MATCH (<total> total)` or
   `Structure: <what>`, and list any MATCH_FUNC you had to break (only allowed if the
   total goes up).

## Don'ts
- Don't rewrite whole files, or regenerate a TU from a script: use small edits.
- Don't promote a function on a scratch compile. Only the real TU compiled by match.py counts.
- Don't use differential testing (verify_one.py) as proof of a match.
- Don't add new pointer-in-int stores in natively built code. Keep such bodies under
  `#ifndef MATCHED_NATIVE`.
- Don't edit CLAUDE.md, permissions, or tooling config.
- Don't push.

## Progress log
Append one line per commit to docs/agent_progress.md:
date, commit hash, +matched, WIP parked, structuring done, anything surprising. When you
find an ownership fact (what a class really is), add it there too. The next agent reads it.

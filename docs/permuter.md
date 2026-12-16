# VC6 permuter (`Scripts/permute/permute.py`)

A decomp-permuter-style hill climber for one `WIP_FUNC` body under VC6. It mutates
the target function's C++ source with tree-sitter-cpp, compiles candidate TU copies
in batches through `match.py`'s `compile_tus`, scores them with `match.py`'s COFF /
diff helpers (`score_obj` -> `analyze` + `diff_count`), and saves each new best.

All scratch work is under `build/permute/<ADDR>/` (git-ignored), with its own
`src/` and `obj/` dirs. `Source/` and `build/vc6/` are never written while
searching; the tool only reports the best file for manual integration.

## Usage

```sh
# one function, 2h budget, 4 parallel cl.exe workers
./venv/bin/python Scripts/permute/permute.py 0x467310 --time 2h --jobs 4 --seed 1

# parked near-misses (<=20 instructions differing), closest first, resumable
./venv/bin/python Scripts/permute/permute.py --parked --max-diff 20 --time-each 30m --jobs 4

# every WIP in build/vc6/wip_status.json, closest first, diff range selectable
./venv/bin/python Scripts/permute/permute.py --all --min-diff 0 --max-diff 40 --time-each 30m --jobs 4

# parallel functions: process N addresses concurrently (total cl.exe = addr-jobs * jobs)
./venv/bin/python Scripts/permute/permute.py --all --min-diff 41 --max-diff 150 --time-each 3m --addr-jobs 2 --jobs 2

# progress table from build/permute/batch_state.json + saved bests
./venv/bin/python Scripts/permute/permute.py --report

# rediscovery test against an old source revision without touching Source/
./venv/bin/python Scripts/permute/permute.py 0x470EA0 --git-rev 98d62546 --time 1m
```

Extra options: `--pop K` variants per round (default 120), `--git-rev REV`,
`--stall-rounds N` early-stop after N rounds without a new best (default 15,
0 disables), `--addr-jobs N` batch concurrency across functions (default 1).
Parallel functions have independent `build/permute/<ADDR>/` scratch dirs and
one parser per worker thread; batch state updates stay serialized in the parent,
so interruption/resume behavior is unchanged. Total concurrent `cl.exe`
processes is `addr-jobs * jobs`; choose e.g. `addr-jobs 2 --jobs 2` (4 total)
or `addr-jobs 4 --jobs 1` to avoid oversubscribing Wine/CPU. For faster sweeps use shorter `--time-each` (e.g. 2m) together
with the stall stop; plateaued functions stop in ~15 rounds instead of the
full budget.
Logs are line-buffered even when stdout/stderr are redirected to a file, and
per-function progress lines are prefixed with `[0xADDR]` so parallel batch logs
stay readable while running. Batch lines also print the address when a function
starts, and each round reports variants, best score, compiles/min, and elapsed
time; a long-running log can be inspected live to report progress.
Batch state is keyed by address and records a SHA-1 of the target body
(`source_hash`): finished entries (`done`, `plateau`, `matched_candidate`) are
skipped when the source is unchanged, and requeued fresh when the body changed
since the last run. `--report` shows initial/start, best, and committed (live
`wip_status.json`) diff per address.
Output on a 0-diff result is `build/permute/<ADDR>/best_0.cpp` plus
`best_0.cpp.chain.json` (the mutation chain). Each improvement saves
`best_<diff>.cpp` and its chain sidecar. Batch state is written atomically after
each address; `--parked` skips addresses marked `done` and resumes a
`running`/interrupted address from its saved best.

## Compile strategy and speed

- `match.py`'s `compile_tus` was refactored with optional `out_dir`, `tu_dir`,
  `quiet`, and temp-file stdout/stderr (no pipes: a persistent `wineserver -p`
  inherits pipe fds and hangs `communicate()`). Default full-run output stays
  byte-identical: verified old vs new `match.py` full-run diff is empty
  (`[6658/6658] MATCH_FUNCs OK, 361 WIP`).
- `compile_tus` compiles up to 40 candidates per `cl.exe` run; `--jobs N` runs
  batches in parallel; `wineserver -p` is started once at startup.
- Each round writes all candidate copies first, compiles/scoring in worker
  threads, and cleans the scratch batch dirs after reading the objs.
- Stripping: other function bodies in the TU copy are replaced with `{}`. The
  baseline full-TU copy and stripped copy are compiled once; the stripped copy is
  used only if the target's `(diff, size_diff)` score is unchanged, else the
  full TU copy is used (inline helpers before the target change its score, so
  those TUs correctly fall back to full).
- Measured compiles/min with `--jobs 4` (including baseline): 2287 total /
  572 per job (0x467310), 1363 / 341 (0x470EA0), 773 / 193 (0x455590),
  3756 / 939 (0x541440). Well above the 20 compiles/min per-job threshold.

## Scoring and search

Score is `(diff_count, |ours_bytes - original_size|)`: fewer differing
instructions first, ties broken by size difference. Compile/symbol failures
score `(999, 999)`. Each round mutates the current body with 1–3 mutations
(55% / 32% / 13%), compiles up to `--pop` variants, accepts a strictly better
candidate or an equal score with 30% probability, updates/saves the global best,
and restarts from the global best after 6 stagnant rounds or every 20 rounds.
Stop at diff 0 or the time budget.

## Mutations (weights)

| weight | mutation |
|---:|---|
| 10 | swap independent statements (same block, no shared writes, conservative call/alias rule) |
| 8 | reorder declarations (independent adjacent declarations) |
| 6 | inline a temporary (drop `T x = expr;`, replace uses with `expr`) |
| 6 | add a temporary (split assignment RHS into typed temp; cache typed field call argument) |
| 10 | swap commutative operands (`+ * & | ^ == !=`, pure operands) |
| 8 | add parentheses around an expression operand (biased to compare operands) |
| 8 | remove safe parentheses (precedence/context checked) |
| 8 | negate an if and swap its arms (also toggles a leading `!`) |
| 4 | ternary -> if (assignment / return / expression statement) |
| 4 | if -> ternary (same-LHS assignments, returns, general expressions) |
| 5 | `for(;;)` <-> `while(1)` |
| 4 | `while(1)` + trailing `if (cond) break;` <-> flag `do ... while` |
| 4 | `break` <-> `return` (safe tail contexts: switch/loop followed by matching return or void end) |
| 5 | Rule 2: split a hot reassigned loop variable into a new copy (`int s = x; ...; x = s;`) |
| 4 | Rule 1: duplicate a merged case body per label (`case 2: case 3: ...`) |
| 5 | dead pad locals `int padN = 0;` (add/remove, shifts symbol-id residue) |
| 4 | name a field pointer as a local (`T* p = &obj->field; (*p)`) using TU field types |
| 5 | pre/post `++`/`--` toggle when result is discarded |
| 6 | `x op= y` <-> `x = x op y` (compound assignment expand/collapse) |

## Validation

Self-test: `./venv/bin/python Scripts/permute/test_mutations.py` builds a mutant
for every mutation, parses it with tree-sitter-cpp (no ERROR/missing nodes), and
compiles it under VC6. Result: all 19 mutations parse + compile OK.

Rediscovery (pre-match source loaded via `--git-rev`; 0 diff found):

| target | revision | pre diff | result | time | compiles/min total (per job) |
|---|---|---:|---|---:|---|
| 0x467310 | 98d62546 | 2 | round 1, remove parens around `Z467310(d) * Z467310(d)` | 3.2 s | 2287 (572) |
| 0x470EA0 | 98d62546 | 2 | round 2, add parens around `rk->radius_1c` | 10.6 s | 1363 (341) |
| 0x455590 | 2a19a15c^ | 19 | round 1, Rule 2 split `start` in loop | 9.5 s | 773 (193) |
| 0x541440 | 2a19a15c^ | 72 | round 1, Rule 1 duplicate `case 2/3/56` body | 1.9 s | 3756 (939) |

Rate: 4/4 (100%) rediscovered, total ~25 s of compile time with `--jobs 4`.

## Batch results (parked list, <=20 diff)

Batch runs with `--jobs 4 --pop 160 --time-each 20s/30s` over the parked list
found 0 diff and were integrated/committed one per batch gate:
0x5F4100 (inline temp + comm order, dead pad for TU symbol counter), 0x4447D0
(3 dead pad locals), 0x48C330 (inline temp `n`, re-read field twice), 0x55D920
(Rule 2 split loop counter), and 0x4B3580 (inline temps `b`/`v8`). The batch
state (`build/permute/batch_state.json`) and saved bests make reruns resumable;
`--report` lists progress. Several other parked WIPs improved but did not reach
0 (e.g. 0x43E480 14 -> 5, 0x4C1240 14 -> 9, 0x52A460 17 -> 13).

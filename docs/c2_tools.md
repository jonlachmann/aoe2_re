# Patched-C2 logging tools

VC6 splits compilation between `C1XX.DLL` (front end) and `C2.DLL` (optimiser and code generator). The
gta2_re project reversed several of C2's decisions by byte-patching a copy of `C2.DLL` so it prints them
to stderr, and documented the rules it found. Their compiler is ours (12.00.8804, sha1
`285def38a91292497921fbfb032a889e0e1756fc`), so their patches apply unchanged. All credit for the patches,
the parsers and the rules below goes to gta2_re (`refs/gta2_re/Scripts/{regalloc,flowopt,inline_budget,
x87_sched}/README.md`, `refs/gta2_re/docs/matching_quirks.md`). gta2_re has no licence, so none of their
code is copied here: `Scripts/c2/c2.py` runs their scripts in place from `refs/gta2_re`.

The patches only add logging. With every tree, match.py gives the same `[N/N]` and the same bytes for every
function, WIPs included (checked on 4 TUs, 273 functions).

## Usage

```sh
Scripts/c2/ralog.sh Source/sim/C_vt61C8E4.cpp 0x4053A0      # register allocator (-l: also local picks)
Scripts/c2/jumps.sh Source/sim/C_vt61C8E4.cpp 0x404850      # cross-jumping (-v: instruction dumps)
Scripts/c2/inl.sh   Source/ui/Path_496480.cpp 0x496480 -a   # inliner budget (-a: also free sites)
Scripts/c2/sched.sh Source/sim/C_vt61C8E4.cpp 0x4053A0      # scheduler windows (-r: ready lists)
./venv/bin/python Scripts/c2/blocks.py <file.cpp> 0x404850 0x9f6   # block layout, orig | ours (stock obj)
LIM=69 Scripts/c2/sched.sh <file.cpp> <addr>                 # what-if window limit (stock 80)
./venv/bin/python Scripts/c2/c2.py raw <variant> <file.cpp>  # any other built variant; prints the log path
```

Each command compiles the whole TU the way `Scripts/match.py` does: the same `cl.exe` flags, include dir
and wine environment, plus `/FAs` for a listing. Only `C2.DLL` differs. The address is resolved to the
object's symbol the way match.py does it, and only that function's part of the log is printed. Raw output
goes to `build/c2/out/<tool>/last.{log,asm,obj}`. The first run builds the trees; one compile takes a
few seconds.

## Trees (build/c2/, git-ignored)

`./venv/bin/python Scripts/c2/c2.py setup` builds them (`-f` rebuilds). It needs `refs/gta2_re`,
`refs/gta2_re_compile_tools` (never modified) and `keystone-engine` in the venv
(`./venv/bin/pip install keystone-engine`; the regalloc and flowopt patchers assemble their hooks with it).

gta2_re's scripts look for `<root>/3rdParty/gta2_re_compile_tools` and write to `<root>/build_vc6/`, where
root is `__file__/../..`. setup creates a stand-in root, `build/c2/_root`:

- `Scripts/<tool>/` holds one symlink per file from `refs/gta2_re/Scripts/<tool>/`. Per-file links keep
  `__file__/../..` on the stand-in root; a directory symlink would resolve `..` back into refs/gta2_re.
- `3rdParty/gta2_re_compile_tools` links to the stock toolchain, `venv` links to ours.
- `build_vc6/x87_c2` links to `build/c2` and `build_vc6/inline_c2` to `build/c2/inline`.

So their builders write `build/c2/<variant>/VC98/Bin/` (symlinks plus a patched `C2.DLL`): `stock`, `log` and
`fast` (x87_sched/setup.py), `ralog` (regalloc/patch_c2.py), `cjlog` (flowopt/patch_c2.py) and `inline`
(inline_budget/setup.py). setup also gives each tree `VC98/Include` and `Common` links, so
`VC6_ROOT=build/c2/<variant> Scripts/match.py ...` works too. To build another of their variants, run its
script from the stand-in root, then compile with `c2.py raw`:

```sh
cd build/c2/_root && PYTHONDONTWRITEBYTECODE=1 ../../../venv/bin/python Scripts/regalloc/priolog.py
#   also: regalloc/slotlog.py, regalloc/reflog.py, regalloc/opdump.py, flowopt/ildump.py (then sinklog.py),
#   x87_sched/alias_log.py; flowopt/patch_c2.py --rev cjrev / --rank 5:0,17:1 rk (what-if merge orders)
cd - && ./venv/bin/python Scripts/c2/c2.py raw priolog Source/sim/C_vt61C8E4.cpp
```

Their parsers work on our logs in place: `inlsim.py <log> <name> --scan -200:200`, `nodes.py`, `sv.py`,
`ilshow.py`, `slotsim.py`.

Not ported:
- `regsearch.py`, `sweep.py`, `fullexp.py`, `opsearch.py` and their `jumps.py` need gta2's
  `Scripts/bin_comp` (target_asm.json, permuter_score). `jumps.sh` compares branch targets itself.
  For a window-limit search, loop `LIM=...` over `sched.sh` and match.py by hand.
- The DynamoRIO coverage clients (`x87_sched/drc`) need Linux, gcc `-m32` and DynamoRIO. They don't run
  on this macOS/wine host.

## What each tool shows

### ralog: global register allocation (colour pass)

One line per live range, in the order C2 colours them:

```
    4  prio=14    tie=5     w=8    k=0xa0804  -> esi  eax:1
```

- **Order:** priority descending, then tie descending.
- **prio:** the sum over blocks of `N_b * 2^loopdepth * (savings in b)`. A load or store of the
  variable saves 2. N_b is the number of live ranges referenced in the block. A block the range is only
  live through counts -1 instead of its savings. More uses in busy blocks or in loops raise it; being
  live across blocks it doesn't touch lowers it.
- **tie:** a counter that runs over the blocks in order and backwards within each block, read at the
  range's definition. In one block, the value defined earlier gets the higher tie. A redefinition in a
  later block beats one made only earlier.
- **Scores:** only the nonzero ones are printed. Each register's score is minus the range's own
  preferences for it (copies from or to that physical register, such as a call result in eax), plus the
  preferences of uncoloured neighbours, plus 100 times the priority of a neighbour that can only use it.
  The allowed register with the lowest score wins. On a tie the earlier one in
  **eax, ecx, edx, esi, edi, ebx, ebp** wins.
- **k:** 0xa0804 / 0x20a04 are named variables, 0x3 / 0x103 compiler temps, 0x100d constants.
  A variable gets a live range only if its uses reach another block. Single-block locals are folded into
  expression temps.
- **`-l`:** shows the local picks (`@L`). Expression temps get registers in IL order: first a copy hint,
  then a **round robin over eax, ecx, edx**. The cursor is reset once per function, not per block. A
  temp's register therefore depends on how many picks came before it. Blocks that cross-jumping later
  deletes still made their picks.
- The log has no variable names. Match ranges to variables by register and order against the listing.

### jumps: FlowOpts cross-jumping (tail merging)

This prints the per-label candidate lists (`@P`, head first), every comparison (`@J a=<candidate>
b=<target>`) and every merge (`@K`). Line numbers are converted to absolute source lines. A summary
then lists each merge as `jumper line -> kept line` with the source text, and the function's direct
branches are compared with the original's.

- **When it runs:** after register allocation and before dupB and the scheduler. Tails are compared on
  the **unscheduled** instructions with final registers. Two blocks that look identical after
  scheduling may not have matched at merge time, and the reverse.
- **Candidates:** only unconditional jumps to the label. Code that falls into the label never takes part.
- **Order:** the list holds the jumps in reverse creation order. The head is the first target P0, and
  each later candidate is compared with it, backwards from the jumps. **The first candidate that
  matches at all wins**, not the longest. Then the next candidate becomes the target. gta2_re found that
  codegen order is usually source order. A `dec/je` chain switch generates its cases in value order, and
  inner `break`s threaded through an outer `break` land ahead of it.
- **Swap rule:** if all of P0's block matched and the other's didn't, P0 jumps into the other instead.
- **Cost:** with the "20" global set (it is set in our builds), a merge needs the encoded size of the
  matched instructions plus the larger of the jumps' running totals to exceed **20 bytes**. A short
  tail merges only together with something else. The size estimate can treat some stores' tuple counter
  as a displacement, so code added earlier in a function can switch a merge on or off.
- **dupB (after FlowOpts):** each block reached by a `jmp`, up to its `ret`/`jmp`, is copied in place of
  the jump when it is **at most 20 encoded bytes**; a bigger block stays shared. Conditional jumps are
  never retargeted. A forward `jmp L` whose `L` has nothing falling into it gets the block moved up.
- **FPO/SIB rule:** C2's size estimate counts an `[esp+x]` operand's SIB byte only if the previously
  compiled function was FPO. A naked or inline-asm function in front changes it (gta2_re's
  `Marker_*_fpo` fix). With `/Gy` TUs, the function compiled before decides.
- **Head merging:** the same pass hoists identical heads of both arms of a `jcc` to just before the `jcc`.

### inl: inliner budget

This prints one line per call site in IL order: INLINE (charged), free (callee size <= 40, shown with
`-a`), force, OUT-OF-LINE, SKIP(argctor). Each line has the callee size, the budget before the site,
the sites left and the nested budget.

- Every function has a front-end size, roughly its node count before inlining. Its budget starts at
  `clamp(2*size, 1000, 35000)`.
- Sites are walked in IL order: call arguments right to left, binary operands left to right, inner
  before outer, `for` as init, inc, cond.
- A non-forced callee over 40 is rejected if its size is over the remaining budget. Otherwise it costs
  its size. Its own sites then get **budget / sites_left** (sites_left counts this site and all later
  ones, rejected and free sites included).
- Callees that need an EH frame are never candidates. Under /GX, a callee that returns a class with a
  destructor by value is charged and still called out of line.
- In practice, an extra free site (a getter for a field access) or a few more caller nodes can move the
  cut-off. Use their `inlsim.py <log> <name> --scan/--extra/--size` for what-ifs.

### sched: x87/list scheduler windows

`nodes.py` prints the windows per block, with node counts and no-op node positions. `sv.py` prints the
schedule for each window: cycle, IL seq, priority, earliest cycle, instruction and successors.

- The x87 order is fixed by codegen. The scheduler only moves integer instructions around it.
- It works per basic block in windows of at most **81 nodes** (limit 80). A window ends at a label or a
  branch, not at a call, and nothing moves across a window boundary. `FULL` marks a window cut by the
  limit.
- Priority is `height << 13 + mem << 16 + flags`, printed as `2*height + 16*mem`. Ties keep IL order.
  Calls don't pair, and an x87 instruction issues alone.
- No-op nodes (op 354) take a slot in the window. They come from a parenthesised float subexpression, an
  `(f32)` cast of a float expression, and a store to an f32 local. If our window breaks at a different
  place, the original had more or fewer no-op nodes before it. `LIM=<n>` (or `LIM=<#ord>:<n>,<n>`, per
  window of function #ord from the log) tests that. A limit under 80 that matches means about
  `80 - L` nodes are missing. LIM is a diagnostic: the original used 80.

## Example: 0x404850 (cross-jumping)

`jumps.sh Source/sim/C_vt61C8E4.cpp 0x404850` shows the `return 0` join with 44 candidate jumps. The list
is in near **source order** (head L421, then L430, L436, ...), so in each merge the earlier copy is kept:

```
  L446 -> L436  n=7   u->V_170(...); return 0;
  L702 -> L471  n=4   V_5C(2); return 0;
  L695 -> L526  n=4   V_5C(0xf2); return 0;
  L689 -> L618  n=4   unit_08->V_2EC(); return 0;
```

The two whole-block copies of `V_5C(3); return 0;` (labels `set_3a` L530 and `set_3b` L546) are compared
on every sweep, and all 4 instructions match. They are never merged: 9 bytes, both whole blocks, below the
cost threshold. The `V_5C(2)` pair above has the same 9 bytes but merges, because only one side is a
whole block. The tails the original shares (`V_5C(3)`, `V_5C(0xb)`, `V_5C(8)` reached from the 0xB group
and from cases 6/7) are single goto targets in our source, so FlowOpts never sees them. Their position
comes from block layout, not from merging.

## Worked examples (batch 46)

What the tools showed on the batch-45 near misses, and whether the lever they pointed to worked.

- **Labels don't place code; layout is reverse postorder.** On 0x404850, moving every goto label to the
  case where the original keeps the shared copy gave byte-identical output. A tail shared by `goto` is
  laid out after its last predecessor. A per-site copy stays where it is written, and cross-jumping later
  decides which copy survives. `blocks.py` (side by side: block, preds, the `mov r,[esi]` register and the
  vcall slot/argument of each copy) makes this visible.
- **Copies that cross-jumping deletes still took their round-robin pick.** When two consecutive visible
  copies in the original use the same register (edx, edx), a deleted copy sat between them at codegen.
  On 0x404850, writing the `idle` and `retry` tails out per site (instead of `goto`) restored the rotation
  through case 4 and put `idle` after case 8 like the original (normalized diff 319 -> 269, still WIP).
  The same lever on 0x541A80 fixed the targeted register but left an extra copy that the original merges
  away (worse, reverted). Copies with the right registers then merge by list order and the whole-block
  rule, which jumps.sh shows, but getting every merge right needs the exact original copy set.
- **ralog names the competing ranges but not the variables.** Map them by register, k (0xa0805 =
  parameter piece), preferences (`eax:-1` = assigned from a call result, `ecx:-1` = used as `this`) and tie
  (position). This was enough to explain every register swap:
  - 0x4522D0: prev is one web from `prev = 0` to the end (prio 80) and is coloured before the per-step
    chain-1 rec webs (prio 52 each), so it takes ebx. The original needs the reverse.
  - 0x570BF0: t (prio 81) is coloured first, but an uncoloured neighbour of prio 2 that can only use ebx
    adds +200 to t's ebx score, so t takes ebp and player then takes ebx.
  - 0x4DD780: a constant (5, two uses, prio -8) is coloured before the `who` piece (prio -148) and takes
    ebx. The original's uncached `+0x540` reads are a CSE temp that got no register there.
  The tool turns "swap ebx/ebp" into a priority gap. None of the source levers tried in this batch
  (literal arguments, local pointers, block scopes) closed that gap. Finding which range is the prio-2
  "only ebx" neighbour needs the priolog variant (`c2.py raw priolog`) or more logging.
- Awkward: ralog and jumps have no variable names or source lines for ranges, and match.py's diff counts
  relocation noise. For before/after comparisons, a normalized instruction diff is more useful (difflib
  over capstone text with jump targets and relocations masked).

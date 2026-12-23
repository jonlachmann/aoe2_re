# Patched-C2 logging tools

VC6 splits compilation between `C1XX.DLL` (front end) and `C2.DLL` (optimiser and code generator). The
gta2_re project reversed several of C2's decisions by byte-patching a copy of `C2.DLL` so it prints them
to stderr, and documented the rules it found. Their compiler is ours (12.00.8804, sha1
`285def38a91292497921fbfb032a889e0e1756fc`), so their patches apply unchanged. All credit for the patches,
the parsers and the rules below goes to gta2_re (`refs/gta2_re/Scripts/{regalloc,flowopt,inline_budget,
x87_sched}/README.md`, `refs/gta2_re/docs/matching_quirks.md`). gta2_re has no licence, so none of their
code is copied here: `Scripts/c2/c2.py` runs their scripts in place from `refs/gta2_re`. The register
allocator log (`ralog`) is our own patch, `Scripts/c2/rapatch.py`, written on their reversed addresses.

The patches only add logging. With every tree, match.py gives the same `[N/N]` and the same bytes for every
function, WIPs included (checked on 4 TUs, 273 functions; ranames on 5 TUs, 252 functions).

## Usage

```sh
Scripts/c2/ralog.sh Source/sim/rge_action_gather.cpp 0x4053A0      # register allocator, named (-l: also local picks)
Scripts/c2/prio.sh  Source/sim/tacticalaigroup.cpp 0x570BF0      # priority terms per block, named ([N]: Nth colour pass)
Scripts/c2/jumps.sh Source/sim/rge_action_gather.cpp 0x404850      # cross-jumping (-v: instruction dumps)
Scripts/c2/inl.sh   Source/ui/tu_4927C0.cpp 0x496480 -a   # inliner budget (-a: also free sites)
Scripts/c2/sched.sh Source/sim/rge_action_gather.cpp 0x4053A0      # scheduler windows (-r: ready lists)
./venv/bin/python Scripts/c2/blocks.py <file.cpp> 0x404850 0x9f6   # block layout, orig | ours (stock obj)
./venv/bin/python Scripts/c2/pickdiff.py <file.cpp> 0x5A78A0 [-s]   # round-robin phase vs the original (-s: split loads)
./venv/bin/python Scripts/c2/pickwhatif.py <file.cpp> 0x5A78A0 --scan  # would a cursor shift at pick N match? (what-if rr)
LIM=69 Scripts/c2/sched.sh <file.cpp> <addr>                 # what-if window limit (stock 80)
./venv/bin/python Scripts/c2/c2.py raw <variant> <file.cpp>  # any other built variant; prints the log path
```

Each command compiles the whole TU the way `Scripts/match.py` does: the same `cl.exe` flags, include dir
and wine environment, plus `/FAs` for a listing. Only `C2.DLL` differs. The address is resolved to the
object's symbol the way match.py does it, and only that function's part of the log is printed. Raw output
goes to `build/c2/out/<tool>/<TU>/last.{log,asm,obj}` (per TU, so parallel agents don't clobber each other; `C2_OUT` overrides). The first run builds the trees; one compile takes a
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
(inline_budget/setup.py). setup also builds `ranames` (ours: a copy of `stock` with `rapatch.py` applied to the
stock `C2.DLL`; `ralog.sh` uses it). setup also gives each tree `VC98/Include` and `Common` links, so
`VC6_ROOT=build/c2/<variant> Scripts/match.py ...` works too. To build another of their variants, run its
script from the stand-in root, then compile with `c2.py raw`:

```sh
cd build/c2/_root && PYTHONDONTWRITEBYTECODE=1 ../../../venv/bin/python Scripts/regalloc/priolog.py
#   also: regalloc/slotlog.py, regalloc/reflog.py, regalloc/opdump.py, flowopt/ildump.py (then sinklog.py),
#   x87_sched/alias_log.py; flowopt/patch_c2.py --rev cjrev / --rank 5:0,17:1 rk (what-if merge orders)
cd - && ./venv/bin/python Scripts/c2/c2.py raw priolog Source/sim/rge_action_gather.cpp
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

One row per colour decision, in the order C2 makes them, then the score terms that produced it:

```
    3  prio=96    tie=584   w=16   -> ebx  edi:-2                   temp (k=0x3) def L3343  'REG340->M_4BDFB0(1, name, ...'
             terms: own edi-2
    4  prio=80    tie=10    w=64   -> ebp  eax:2 ecx:-12 ebp:2400   this (local, k=0xa0804) def L3215  '{'
             terms: only ebp+2400 sel@L3219 (prio=-56 w=24); nb ecx+1 temp@L3355; nb eax+2 r@L3274; own ecx-13
```

- **Who:** the variable the live range belongs to, its kind and the file lines of the instructions that define
  it at colour time, with the first one's source text. Kinds: `local` (`this` is a local: it is copied from
  ecx), `param`, `global`, `temp` (a compiler temp without a name: a CSE, a multiply/strength-reduction
  copy, a loop pointer) and constants, shown as `#value`. A named front-end temp prints as `$T...`.
  A parameter's definition is its load from the stack, usually at its first use; `this`' is the `{` line.
- **Webs and pieces:** one variable can have several live ranges. `web i/n` marks ranges the web pass built
  (one per group of definitions reaching common uses, such as three separate `for (i = ...)` loops).
  `split piece` marks a range the splitter made after a failed colouring (not seen in the web pass). The def
  lines tell them apart.
- **Order:** priority descending, then tie descending. Split pieces are re-inserted, so a later row can have
  a higher priority.
- **prio:** the sum over blocks of `N_b * 2^loopdepth * (savings in b)`. A load or store of the
  variable saves 2. N_b is the number of live ranges referenced in the block. A block the range is only
  live through counts -1 instead of its savings. More uses in busy blocks or in loops raise it; being
  live across blocks it doesn't touch lowers it.
- **tie:** a counter that runs over the blocks in order and backwards within each block, read at the
  range's definition. In one block, the value defined earlier gets the higher tie. A redefinition in a
  later block beats one made only earlier.
- **w:** the weight `[lr+0x3C]`, the sum of the savings scaled by the loop weight. It only matters as a
  neighbour's term below.
- **Scores:** only the nonzero ones are printed. The allowed register with the lowest score wins. On a
  tie the earlier one in **eax, ecx, edx, esi, edi, ebx, ebp** wins. `terms:` lists each part of the sum:
  - `own r-n`: the range's own preference for r (a copy from or to r, such as a call result in eax or
    `this` from ecx; it grows by 1 per priority pass, so a range that was split collects more);
  - `nb r+n <who>`: a neighbour (an interfering range with w > 0, i.e. not yet coloured) prefers r;
  - `only r+100*w <who> (prio, w)`: a neighbour that has exactly one allowed register, r. The term is 100
    times the neighbour's **w** (`[nb+0x3C]`), not its priority. Such neighbours are often constants
    (`#0`) or low-priority parameters that are kept for a later, cheaper colouring.
  `<who>` is `name@L<first def line>`.
- A variable gets a live range only if its uses reach another block. Single-block locals are folded into
  expression temps.
- **`-l`:** adds the local picks: `@L <reg> <rr|pref|any> cur=<n> L<line> 'source'`. Expression temps get
  registers in IL order: first a copy hint (`pref`), then a **round robin over eax, ecx, edx** (`rr`;
  `any` is the fallback when all three are busy). The cursor is reset once per function, not per block.
  A temp's register therefore depends on how many picks came before it. Blocks that cross-jumping later
  deletes still made their picks. Not every eax/ecx/edx in the listing is an `@L` pick: the second operand of an
  add/sub/cmp/test/push read from memory is loaded by a later per-block pass (`mov ecx,[esi]; add eax,ecx`), logged
  as `@B`/`@G`/`@S` lines in the raw log (see "pickdiff" below).
- **Lines:** C2 numbers a function's lines from its opening `{` (= 1). The tools add the `{`'s file line
  minus 1, found from the /FAs listing's first `; N :` line (real file lines, also after a mid-file
  `#include`) and a scan back to the brace. A line marked `?` has no code in the listing. (C2's own
  absolute line, `[func+0x24] + n`, is wrong after a mid-file `#include`: that was the "+208" of batch 47;
  `-l` now prints the relative line mapped the same way.) jumps.sh uses the same mapping.

Raw lines (`build/c2/out/ralog/<TU>/last.log`) are documented in `rapatch.py`'s docstring. `@D` lines (web
binding) come before their function's `@F`.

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
  matched instructions plus the larger of the jumps' running totals to exceed **20 bytes**, or one side matched back to
  its label (wave 12, read from 0x10730632-0x107306E5). **Corrected in wave 12
  (0x4DE050, log with both totals):** the totals are set to 0 for each label at the start of its pass (0x1072F529), so nothing carries over from
  another label or pass, and a whole merge that ends at an unconditional jump skips the cost test and leaves the total alone. The comparison
  does not stop at a case label or at the `jmp EXIT` above it: a short tail merges when the case behind it merges in the same step. So copy the
  first switch's neighbour order into the second. A short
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
  limit. (VC5 closes a window at the first statement end past 80 nodes: 81 to 87 seen, wave 12.)
- Priority is `height << 13 + mem << 16 + flags`, printed as `2*height + 16*mem`. Ties keep IL order.
  Calls don't pair, and an x87 instruction issues alone.
- No-op nodes (op 354) take a slot in the window. They come from a parenthesised float subexpression, an
  `(f32)` cast of a float expression, and a store to an f32 local. If our window breaks at a different
  place, the original had more or fewer no-op nodes before it. `LIM=<n>` (or `LIM=<#ord>:<n>,<n>`, per
  window of function #ord from the log) tests that. A limit under 80 that matches means about
  `80 - L` nodes are missing. LIM is a diagnostic: the original used 80.

## Example: 0x404850 (cross-jumping)

`jumps.sh Source/sim/rge_action_gather.cpp 0x404850` shows the `return 0` join with 44 candidate jumps. The list
is in near **source order** (head L421, then L430, L436, ...), so in each merge the earlier copy is kept:

```
  L446 -> L436  n=7   u->V_170(...); return 0;
  L702 -> L471  n=4   V_5C(2); return 0;
  L695 -> L526  n=4   V_5C(0xf2); return 0;
  L689 -> L618  n=4   unit_08->V_2EC(); return 0;
```

The two whole-block copies of `V_5C(3); return 0;` (labels `set_3a` L530 and `set_3b` L546) are compared
on every sweep, and all 4 instructions match. They are never merged: 9 bytes, both whole blocks, below the
cost threshold (the condition read in wave 12 wants *one* side whole; two whole sides are not covered by it, so trust this log). The `V_5C(2)` pair above has the same 9 bytes but merges, because only one side is a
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
- Awkward (ralog has names and lines since round 2): ralog and jumps have no variable names or source lines for ranges, and match.py's diff counts
  relocation noise. For before/after comparisons, a normalized instruction diff is more useful (difflib
  over capstone text with jump targets and relocations masked).

## Worked examples (batch 47)

- **ralog names a CSE temp as the register thief.** On 0x4F1440, `this` (prio 80, `ecx:-12`) lost ebx to a
  compiler temp (k=0x3, prio 96, `edi:-2`): the cached `names[i]` of the registry-save loop, copied into edi
  for two inline strlens. Matching the original's second `strlen(names[i])` (a source bug: the address is
  saved with the name's length) raised that temp's weight and flipped `this` from ebx to ebp. The tool turns
  "ebx/ebp swapped" into "which range was coloured first"; no source lever was found yet to lower the temp.
- **Scheduling around a float compare can come from the constant's form.** 0x4701F0: `dist < 5.0f` let the
  scheduler put both x87 ops before the flag `|=`; comparing with the rdata global (`g_6209ec`, same bytes)
  interleaves them like the original. Likewise `t * dist / 3.0f` became `fmul [1/3]`; dividing by the global
  `g_6209e8` keeps `fdiv dword`.
- **slotlog shows why a frame is shifted.** `cd build/c2/_root && ../../../venv/bin/python
  Scripts/regalloc/slotlog.py` builds the variant once; `Scripts/c2/c2.py raw slotlog <file.cpp>` then prints
  `@SLOT name size refs` per function in frame order (lowest first). On 0x458120 it showed our `curId` ranking
  late (refs=3) where the original's slot order puts it 4th: the slot shift there follows from register
  choices (fewer memory refs), not from declaration order, so source reordering cannot fix it directly.
- `sched.sh` printed nothing for constructors (`??0...`): its function filter did not match the log's
  `@F ... X::X(...)` line. Fixed: ctors and dtors are found as `X::X(` / `X::~X(` in every tool.
- **ralog -l line numbers shifted after a mid-file `#include`** (fixed, see "Lines" under ralog). In C_vt627094.cpp (headers included just
  before 0x527B60) the `line=` values were a constant 208 lower than the file's lines; find the offset from
  the function header line before mapping picks to statements. On 0x527B60 the picks showed the toggles'
  temps as the place where the round-robin count differs: a version with an `unsigned char off` local made
  the later x/y adds pick the original's registers, the faithful toggle code (`c = g_65e3c7` twice, which C2
  hoists into cl like the original) left the cursor one pick behind. The missing pick is in a block whose
  bytes already match, so it must come from code that was emitted and then deleted; not found yet.

## Worked examples (c2 tools round 2)

What the named ralog and the ctor-aware sched.sh say about three WIPs (no source changes made):

- **0x4F1440** (`C_vt6251E4::M_4F1440`): row 3, the compiler temp (k=0x3, prio 96, `own edi-2`) defined at
  L3343, `REG340->M_4BDFB0(1, name, names[i], strlen(names[i]) + 1)`: the cached `names[i]` of the
  registry-save loop. It is coloured before `this` (prio 80) and takes ebx. `this` then gets ebp although
  `sel` (w=24, only ebp) adds +2400 there: every other register is taken or worse.
- **0x570BF0** (`C_vt629C38::Task_570BF0`): the "prio-2 only-ebx neighbour" is the constant **0** (`#0`,
  prio -190, w=2): +200 to ebx for t (web 1/4, `t = player->Get_410F20(f_fc)` at L533) and for every other
  range live with it. t takes ebp. The same term is in the scores of `this`, `ai` and the loop temps.
- **0x447E00** (`C_vt61EEA0_447E00` ctor): sched.sh now prints its windows. The only difference is in window
  55, the preheader of `for (i = 0; i < 3; i++)` (L353): three nodes of equal priority 4 (`xor ebp, ebp`,
  `mov edi, 115`, `lea ebx, [esi+2100]`) stay in IL order. The original has the `lea` before `mov edi`, so
  its IL already had them in that order: a codegen order difference, not a scheduler one. (Matched in wave 12, 8b10fddc:
  `y = 0x50; .. y + (i + 1) * 0x23`.)


## Worked examples (batch 48)

- **priolog per block closes a colour-order gap (0x570BF0, MATCHED).** ralog said t (prio 81) is coloured
  before the case-2 sites temp `&player->sites_1658` (prio 72, tie 456 > t's 372); the original has the
  reverse (sites temp ebp, t ebx). `c2.py raw priolog` plus a per-block sum of `@P add/sub` lines for both
  ranges gave t = 24 (def block) + 36 (big block, N=9) - 19 (7 blocks live through) + 40 (last block, N=5)
  and the sites temp = 72 (4 refs in the N=9 block). Two source changes moved only t:
  `if (t) { ... } return 1;` instead of `if (!t) return 1;` took the `return 1` constant out of t's last
  block (N 5 -> 4, t 73), and `if (f10 < 0x100) n = f10; else n = 0x100;` (assigned in both arms) added a
  block t is live through (t 72). At equal priority the tie put the sites temp first: MATCH. Lesson: N_b
  counts constants too (`mov eax,1` of a `return 1`, `cmp t,0`), so where a return sits changes the
  priorities of everything referenced in that block. The `#0` constant's w (the +200 "only ebx" term) was
  the number of dword stores of 0 (`f44 = 0`, `f10 = 0`); its web exists only with the byte store
  `b134 = 0` (pushes of 0 add nothing).
- **A per-arm copy of a joined statement creates the CSE temp the original reuses (0x4F1440).** The
  original's if-arm does `mov edi,ebp; jmp` into the shared strcpy, ebp being the strcmp's
  `&text_c2c`. Writing `strcpy(addrs[9], text_c2c)` in both arms gave that temp and also fixed the
  ralog-reported `this`/sel ebx/ebp swap (the temp changed the neighbour terms). Still WIP for frame and
  strcmp form.
- **A volatile read keeps a value out of a CSE (0x5A0640).** The original tests the selected group twice from
  one load (edi) but reloads it for the call (`mov ecx,[eax+0x41d4]`). (A diagnosis, not source: the matched body has no volatile.) Reading it through
  `*(C_vt629C38* volatile*)&view_1068->group_41d4` only in the call did that (diff 242 -> 66 lines).
- **sched.sh rules out expression spelling for an IL-order preheader (0x447E00).** Eight spellings of the
  loop's y and pointer expressions left window 55 at i, y, ptr. **Corrected in wave 12:** it was the expression after all, a row
  counted in two steps from a local (8b10fddc). Eight spellings do not rule out a construct.
- **A coalesced lea (0x56E5E0; matched in wave 12, 25c320fc, with the class's own accessor and one more `return`).** The inlined Grow's cap+32 is an optimizer
  temp (prio 16) whose only preference is the copy to nc (ebx), so it gets `lea ebx`; the original's
  `add ecx,0x20` means it took cap's dying ecx. Twelve spellings of the ternary kept the lea.
- **A copy temp reproduces `mov ecx,edi; push ecx` (0x4522D0).** A separate `first` local passed to the
  second call gives the original's copy and fixes the next block's scratch rotation, but `first` then
  takes a stack slot (frame 0xc vs 8).

## Worked examples (batch 49)

- **A zero register that ends mid-function is a split `#0` (0x4D9B10, MATCHED).** The original keeps 0 in
  ebx only up to a `push ebp` loop, then stores immediates; ours kept 0 in ebp throughout and spilled that
  loop's counter. ralog: `#0` (prio 21, w=41) was coloured before the loop counter (prio 4), so it got a
  register over its whole range. Writing the panel releases as `if (p) { delete p; p = 0; }` through a
  virtual dtor (instead of an explicit `p->Del_00(1)` slot-0 call, same bytes) dropped `#0`'s weight to
  w=19: the counter took ebp first, `#0` was split and only its first piece got ebx. Byte-identical vcall
  spellings can still differ in IL; `delete` through a virtual dtor is the one to try first.

## Worked examples (batch 49, s4)

- **jumps.sh: the list head merges into the first match (0x549B20, WIP).** A `SetCode_5C(8); return 0;`
  block written last in source (case 8's `!target_14` exit) is the head of the return-0 join's candidate
  list and merges (n=4) into the first earlier copy it meets (case 7's no-target exit); the original keeps
  it whole. In the same body, swapping two cases' source order flipped which of two no-target copies is
  kept (the original's direction) but moved the case layout with it: switch-case layout follows source
  order, so the merge direction has to come from something other than case order. Not solved.
- **ralog shows a negative-priority constant still taking a free register (0x501F70, WIP).** `#1` (prio -7,
  split around x1's range) got ebx in a loop tail where the original compares and pushes 1 as immediates.
  Removing one use (`> 1` -> `>= 2`) removed the register but changed the compare to `cmp 2; jl`.
- **Frame-slot pairs from operand order (0x538F90, MATCHED).** Two pairs of int locals had swapped stack
  slots; flipping the operands of the two sums they feed (`wc8 += d2c + d34`, `wca += d1c + d24`) fixed
  it. Cheap to try before slotlog when only `[esp+X]` offsets of same-lifetime locals differ.

## Worked examples (batch 49, s2)

- **Frame over 0x80 bytes: equal-key slots come out in quicksort order (0x457760, MATCHED).** Five 4-byte
  spill temps with 3 refs each sat in exactly reversed order. `c2.py raw slotlog` + `raw reflog` gave the
  list order; a simulator of gta2_re's K&R quicksort (key `refs*1000/size`, middle pivot) over our creation
  order reproduced our layout and showed the original needs the row-offset temp created last. Indexing the
  row copy through a pointer local (`TTechRow* rp = &rows_804[i]; TTechRow row = *rp;`, instead of
  `row = rows_804[i]`) changed the strength-reduced IV's creation (and its `rows + off` operand order) and
  fixed all five slots at once.
- **ralog tie = statement order inside a block (0x457760).** Two scratch temps (prio 36 each, both
  `own ebp-5`) got ecx/edx the wrong way round; the first coloured takes ecx. Tie is higher for the value
  defined earlier in the block, so moving `s.top = fdc4;` above `s.right = ... fe04 ...` flipped them.
  Brute-forcing the order of four independent stores (12 permutations) found it in one run.
- **A pointer walk outranks the variable you want in ebx (0x4712D0, WIP).** ralog: `t` (prio 24) took ebp
  because the final loop's `TFormSlot* s` (pointer `s++`, prio 25) was coloured first and took ebx.
  Indexing `s[i]` instead lets the loop's IV be a cheaper temp: t got ebx, g ebp, like the original.

## Worked examples (batch 49, s1)

- **sched.sh shows an IL-order tie it can't explain (0x42C2A0, WIP 8 B).** In case 3 the original puts
  `mov ecx,ebp` (this for the out-of-line 0x42DE50 call) before the `+0x20BC = 0` store. sched.sh: both
  nodes have priority 48 and IL order breaks the tie; ours has the store first because it carries a memory
  edge to the later `+0x10E4` store (the 0x20F4/0x10DC/0x128C/0x1294 stores in the same window have none).
  Store orders, field types (int/unsigned) and permute.py did not change the edge.
- **An x87 register variable reassigned in place gives `fstp st(1)` (0x43ECC0, MATCHED).** The original's
  `fld z; fld x; fmul x; fld st(1); fmul st(2); faddp; fsqrt; fstp st(1); fld r; fcompp` is
  `double v = d.z; v = (float)sqrt(d.x * d.x + v * v); if (v <= r)`. Without the `(float)` C2 gives the
  sqrt result its own web and pops the old `v` late (`fstp st(0)` after `fnstsw`); `float v`, a separate
  `dist`, block scopes and inline helpers (48 variants) did not.

## Worked examples (batch 50, s3)

- **jumps.sh names the merge that steals an error block (0x4F8000, WIP).** Two identical civ-check loops
  (`sprintf(text, Str(0x25E1), name); M_4A5D40(text, ...); return 0;`) were merged n=22 (whole block, the
  later copy kept). The callee alias `M_4A5D40_alias` in the first copy kept both, as in the original.
- **IL sinking is not cross-jumping (0x4F3B70, WIP).** Three if-arms ending in `dd->M_4B2910(buf, x)`
  shared one `mov ecx,[ebx+0xA0]; call` in our build, but jumps.sh listed no `@K` merge for them: the
  shared call is made before FlowOpts. Nested/flat/switch/goto shapes and per-arm copies of the following
  statement all kept it; a callee alias on one arm stops it for that arm only.
- **Out-of-line blocks follow the next unconditional transfer (0x4F8000, observation).** Error-return
  blocks inside loops were emitted right after the next `jmp`/`ret` in our layout as in the original;
  where the original has an extra `jmp` after a loop (and moves an `if` arm of an earlier loop behind it),
  no source shape tried produced that `jmp`.
- **A local for a call argument fixed the round-robin (0x500940, MATCHED).** `M_4B9B60(g->field_6c, path,
  -1, 1)` picked ecx/eax/edx; `int dd = g->field_6c;` first gave the original's eax/ecx/eax (the field
  load reuses the global's register). With fixed-arity typedefs for sprintf/_open (variadic prototypes
  flush the deferred pops), that ctor matched on the third compile.

## Worked examples (batch 50, s1)

- **jumps.sh: one `||` return block with many jumps merges into the wrong head (0x448B70, MATCHED).** The
  epilogue join's candidate list (reverse creation order, head = Help's `return 1`, the last in source)
  showed the six radio-button checks' shared `return 1` (a whole `mov eax,1` block, 6 incoming jumps)
  merging n=1 into Help's tail, while the slider returns (also whole blocks, 1-2 jumps) stayed put. The
  original jumps them into the music slider's return. Writing the checks as six separate
  `if (who == X && code == 1) return 1;` statements gave the original merge. Moving Help / Cancel / OK
  bodies earlier in source through `goto` labels changed the head as predicted (the head is the latest
  created return) but broke the OK/Cancel tail merge, so the list order alone is not the lever.
- **Two calls differing in one push = an if/else, not a ternary (0x486BC0, MATCHED).** The original's
  `test; jne; push 0; jmp; push 0x3f800000; L: push 0; push edi; ... call` is
  `if (!(b & bit)) Insert(NewNode(x, y, 0, 0, ...)); else Insert(NewNode(x, y, 0, 1.0f, ...));`:
  head merging hoists the common pushes and cross-jumping shares the tail. A `cond ? 1.0f : 0.0f`
  argument spills a float temp (frame 0x30 vs 0x20) and `(float)(cond ? 1 : 0)` gives sbb/fild.
  Writing `mark[x][y]` twice (test, then `+= bit`) instead of a pointer local let VC6 share the
  stack slots of the eight neighbour blocks like the original.

## Worked examples (batch 50, s4)

- **jumps.sh: a per-case copy kept in the wrong case (0x5C4C00, MATCHED).** The original's rr cursor
  needed one hidden `slot_004(0,0)` pick per switch case, so each case had its own
  `else M_4222C0(3,0,0); slot_004(0,0); return 1;` tail; cross-jumping then kept the earliest copy
  (case 0x82) where the original keeps the last case's. jumps.sh showed the candidate list in source
  order (earliest = target). Fix: the last case `break`s into the tail written after the switch; that
  jump is created last, so the earlier cases' tails merge into it (default case moved after it).
- **Head merging explains pushes before a `?:` (0x5BE0A0, MATCHED).** `f(0, c ? g() : x, -1, 0)` hoists
  the call before all pushes; the original's `push 0; cmp; push -1; jl` is
  `if (c) f(0, g(), -1, 0); else f(0, x, -1, 0);`, the common pushes hoisted by FlowOpts head merging.
  The same body also showed VC6 compiling `float == 1.0f` as integer compares (`cmp ebx, 0x3f800000`).
- **Loop counters and SIB order (0x55CD10, WIP).** One function-scope `i` shared by eight loops gave
  `[iv + base]`; a separate block-scoped counter per loop gave the original's `[base + iv]` everywhere.

## Worked examples (batch 50, s2)

- **Which loops share a counter sets the frame-slot packing (0x4C1910, WIP 314 -> 23).** VC6 packs
  spilled locals with disjoint lifetimes into one slot, so one `i` used by four loops put four
  counters in one slot where the original has two pairs. Reading the original's slot per loop
  (`[esp+0x30]` = record loop and team-member loop, `[esp+0x1c]` = distance loop, team loop and
  per-team loop) and giving each pair one named counter aligned every slot at once.
- **ralog: a negative-priority local still takes a free register (0x4C1910).** `slot` (prio -40) got
  edi because nothing else wanted it there; the original keeps it in memory. Searching with the
  shared counter and copying it out (`for (k...) ...; int slot = k;`) removed its range, but moved
  the free edi to a split piece of `t`: the colour pass hands a freed register to the next range.
- **Member vs local for a just-stored value (0x4C5AF0, MATCHED).** The original compares
  `land.y_0c` from a register and keeps it in a spill slot, but reloads `land.x_08`: the source
  reads the member, and only the last store's value survives CSE. A `y` local gave the wrong slots
  and registers; the member read matched.
- **Loop guards and member bounds (0x4C1910, 0x4C82E0).** An inner `for (k = 0; k < n; k++)` inside
  `for (i = 0; i < n; i++)` loses its `test n; jle` guard when `n` is a local; bounding it by the
  member (`land_count_1460`, CSE'd into the same register) keeps the guard like the original. In
  0x4C82E0 a register-cached bound was needed instead: `int last; if (first < 0 || (last = f2f2b8) < 0)`
  and `for (i = first; i <= last; i++, last = f2f2b8)` keep +0x2F2B8 in eax from the range check
  for every switch case's first loop test (reloaded at each latch), as in the original.

## What-if register allocator (Scripts/c2/whatif/)
From the parked-WIP study (docs/matching.md "Register-colour ties"). Work on copies in `build/study/`.
- `mkcopy.py Source/<mod>/<TU>.cpp <name>`: copy a TU to build/study/<name>.cpp with includes rewritten.
- `raforce.py <tree> NAME=PRIO ...`: build a C2 tree whose colour-list insert hook (0x1072215B) forces
  the priority `[lr+0xC]` of every live range whose listing name starts with NAME (`_id$`, `_start$`).
  Use with `VC6_ROOT=<tree> ./venv/bin/python Scripts/match.py build/study/<name>.cpp --func 0xADDR`.
  Named symbols only; compiler temps and constants (`?` rows) can't be targeted yet.
- `whatif.sh <name> 0xADDR 'NAME=PRIO' ...`: one forced compile (trees cached in build/study/force/).
- `autowhatif.py [-j 8] [-r 10] [-b spec] <copy.cpp> 0xADDR ...`: for each named range in the top R
  ralog rows, force it just above/below every other row and report re-orderings that match or reduce
  the diff (`-b` fixes extra specs for a second-order search).
- `cjwhatif.py`: stock vs a `build/c2/<variant>` tree (e.g. cjrev, merge lists reversed).
- `splitcases.py in out`: the duplicate-case-body rewrite (Rule 1). `localprobe.py`: the ra2-decomp
  dead-local probe as a sweep (inert here). `wipsrc.py`, `ra_top.sh`: helpers.

## pickdiff: the round-robin phase against the original (2026-12-17)

`./venv/bin/python Scripts/c2/pickdiff.py <file.cpp> 0xADDR [-a] [-s]` (docstring: `--help`). It compiles the TU
with the ranames tree (/FAsc listing, output in `build/c2/out/pickdiff/<TU>/`), maps each `@L` pick to the listing
instruction that writes its register on its source line (neighbour lines as a fallback), aligns our instructions
with the original's (registers masked, as match.py's distance does) and reads the original's register for the
same instruction. It then replays the cursor with every possible drift (original cursor minus ours, mod 3): a
skipped register is busy in both builds, ours is free, one our scan never reached may be either. The first rr
pick whose original register no carried drift can produce is a **phase break**: the number of rr picks between
the last in-step pick and it differs. It prints the pick table (`cur` = our cursor before, `orig`, `drift` after,
`gone` = the instruction is not in our code: a block cross-jumping or dupB deleted, which still counted), then for
the break the picks and lines in the window (including the in-step pick's own statement), a caution when
non-pick registers in the window differ too (then a coloured value or a busy register differs, not the count),
a note when the next pick breaks back (the one pick differs in kind, not in count), and the spellings to try.
`-a` lists every break (fix the first first: later ones are often its echo), `-s` the split loads.

Validated on 11 WIPs and one control (docs/matching.md "Round-robin picks"): it separates rr phase problems
(6 of 11) from split-load and colour-pass ones and names the window; it does not find the spelling.

**Two allocators, two cursors** (reversed with new ranames hooks, `rapatch.py`):

| | rr pick (`@L`) | split load (`@G`/`@S`) |
|---|---|---|
| pass | local allocator `0x10723B05`, IL order (= block order at codegen) | `0x10723BFD` (VC6's Riscify), each block walked **backwards** |
| which values | IL temps without a usable copy hint | the memory operand of an op with flag 0x400 in `0x107A0494` (seen: add, cmp/test, push of the call pops and args; c2scope's cl 13.10 list adds sub, and, or, xor, adc, sbb, inc, dec, neg, not, shifts, xchg; mov, lea, imul never) |
| cursor | `0x1079D710`, reset to eax once per function, set past the register taken | `0x107AC2DC`, reset at every block (`@B`), set to the register of **every** call, split or not (`add esp,4` pops of calls, `push reg`, `cmp reg,reg` too) |
| scan | eax, ecx, edx from the cursor; skip busy/conflicting; then first free of all seven | from the entry after the cursor over eax..ebp, first free register the function already uses (bit 0x10 of `0x107AC735[r*0x54]`, set by every pick), then any free |
| shift propagates | to the end of the function, until a forced pick | within the block, upwards (to instructions above) |

Raw lines: `@B block`, `@U busy=<mask>` then `@G reg= cur= op= line= ins= byte=` (GetReg `0x10729437` for instruction
`ins`; byte=1 the byte retry; `@U` is the busy set GetReg was given, bit n = C2 register n: 2 eax, 4 ecx, 8 edx, 0x10
ebx, 0x40 ebp, 0x80 esi, 0x100 edi), `@S reg= ins= line=` (the split itself). The hooks only add logging: 690
functions in 24 TUs gave identical bytes with the stock and the ranames C2 (`compile_tu` rebuilds ranames when
`rapatch.py` gains hooks); with `@U`, 1102 function COMDATs in 30 TUs (`pickwhatif.py --identity`).

**`-s` and the busy set (2026-12-17).** Each split row ends with `busy=` (our busy set at its GetReg call), and a
differing split prints the busy set of the calls below it and whether the original's register was busy or free
there in ours. Busy -> the original's live set differs (a value dies earlier there); free -> the scan start (the
previous call's register) or the used-register preference differs; first call of a block with nothing busy and an
original esi..ebp -> the original's value is not a split at all (coloured, or another block shape):
- 0x4C0F90 / 0x4C1240: the `i + list.p` / `&maps[i]` split is edi in ours, eax in the original, and eax is busy at
  that call in ours: something live in eax there in ours dies earlier (or lives elsewhere) in the original.
- 0x4356F0: the `n > 0` split is the first call of its block, nothing busy, original ebp: no GetReg scan from eax
  gives ebp there, so the original's reload is a piece of `n`'s live range coloured ebp (like its load at +0x77),
  not a split temp: a colour-pass question (ralog/raforce), not a split one.

## pickwhatif: the what-if round robin (2026-12-17)

`./venv/bin/python Scripts/c2/pickwhatif.py <file.cpp> 0xADDR --scan` answers "would this function match if the rr
cursor were shifted by k at pick i?" without touching the source; `--at N --shift K [--at N2 --shift K2] [--diff]`
tries one spec. It is the round-robin analogue of the priority what-if (`whatif/raforce.py`).

**Hook** (`Scripts/c2/rrshift.py`, tree `build/c2/rrwhatif` = the ranames C2 plus three hooks, rebuilt when
`rrshift.py` or `rapatch.py` is newer):
- `0x10723B6F` (the per-function reset of the rr cursor `0x1079D710` to eax): reads `RRSHIFT` once per compile
  (msvcrt `getenv`/`strtol` through C2's own imports; wine passes the variable through), counts functions
  (`@W fn=F`) and resets the pick counter;
- `0x1072EE00` (rapatch's `@L` hook): counts every local pick (rr, pref, any) = pickdiff's row number;
- `0x1072EB6A` (`mov esi,[cursor]`, the start of the eax/ecx/edx scan): for the function F, the first rr scan made
  after at least N picks advances the cursor K entries (with C2's own wrap after edx) and logs `@W shift`.
- `RRSHIFT="F N1 K1 [N2 K2 ...]"` (up to 8 pairs). K=1: one more rr pick just before pick N; K=2: one fewer (mod 3).
  The driver also takes `-1`, `insert` (= 1) and `skip` (= 2 at the next rr pick). A cursor shift, not a forced
  register: the rest of the rotation follows, until a forced pick re-synchronises it, exactly like a real extra or
  missing pick. It does not change any busy set, so a hit means "the count differs", nothing else.
- No control (or an `RRSHIFT` naming no function): byte-identical to the stock C2 on 1102 function COMDATs in 30 TUs
  (`pickwhatif.py --identity <TUs>` compiles each TU with stock, rrwhatif without/with a dummy control and ranames).
- The state lives in `.databe` past its virtual size (`0x107AEF40..`, after rapatch's `CTX`), the strings at
  `END-0x380` (rapatch's are at `END-0x200`, raforce's table at `END-0x300`).

**Scan.** pickdiff runs first on the same tree (pick table, first phase break, the function's ordinal F from the
`@W fn=` line after its `@F`; a warning if the `@L` count after the reset differs from pickdiff's rows). Then every
single shift (each rr pick x K in 1, 2) and every pair among the rr picks in a window around the first break
(`--before 12 --after 4` rr picks; `--center N` when pickdiff finds no break) is compiled in parallel (`-j 12`,
one scratch out dir per worker under `build/study/pickwhatif/`, removed afterwards) and scored with match.py's
`analyze` (the WIP distance). Output: baseline, every MATCH with the statement of each shifted pick (pickdiff's
pick -> source mapping), then the best singles and pairs; pairs containing a single MATCH are left out. Speed: one
compile is one cl.exe run of the whole TU; a 2 KB function (0x412C30, 63 rr picks) scans 126 singles in 7 s, a
small TU's 544 pairs take 40 s (14 workers).

**Reading a hit.** `@N-1` matching alone: the original made one rr pick fewer (or two more, mod 3) between the
last pick that does NOT match when shifted and pick N; the singles that match bound that window (a shift is
equivalent anywhere between two rr scans). A pair `@N+1 @M-1` with M the next rr pick: pick N alone differs in kind
(the original's is not an rr pick: a dying-source merge or a copy hint), not in count. No hit at all: the problem is
not the rr count (colour order -> raforce; busy/split set -> `pickdiff -s`; block order -> jumps/blocks).
Validation: docs/matching.md "Round-robin picks", pickwhatif table.
`Scripts/c2/pickscan.py --list <list>` runs the scan over many WIPs (worker per WIP with a timeout, pairs only
when no single matches, cached by address + TU hash) and writes docs/pick_scan.md, hits grouped by statement shape.


## match.py blk: the block distance (2026-12-17)
`match.py` prints `N instructions differ, blk M` for every differing function. N is the old flat count
(difflib over address-free lines). M (`blk_distance` in match.py) is the one to rank and judge by:
- switch tables are taken out of the instruction stream on both sides (the original: `jmp [r*4+T]` /
  byte-index loads with T inside the function, entry count from the `cmp r,N; ja` bounds check; ours: the
  relocations to the function's own section, `read_coff_full`) and compared per case value: a case counts
  when its target block is not the aligned partner of the original's target block. A switch with another
  case layout costs at most its number of distinct targets + 1;
- both sides are split into basic blocks; identical blocks anchor, the stretches between them are aligned
  by DP (gap = block length), blocks left over on both sides pair out of order at line distance + 1 (a moved
  block), and the line cost is never above the flat alignment of the same table-free streams;
- a direct jump on an equal aligned line whose target is not the aligned block counts 1 (targets are
  folded to `L` in the text, so this is the only place another tail-merge choice shows up);
- a byte miss never scores 0.
`match.py <tu> --func 0xADDR --blk` prints only the differing aligned blocks. `wip_status.json` carries
`blk` and `blk_tables` next to `diff`; `--next`, `lookup.py`, `wip_report.py` and `wip_triage.py` rank by blk
and still show the flat count. Examples: 0x4284B0 (parent of its match) 105 -> 5, 0x549B20 132 -> 11,
0x4FF020 255 -> 1 (one SIB order), 0x5CA7E0 118 -> 36.

## guided_search.py: mutation search at the first divergence (2026-12-17)
`./venv/bin/python Scripts/guided_search.py 0xADDR ... | --all [--exclude 0xADDR] [--exclude-file f.cpp]`
(`-j 6 --rounds 3 --pairs 8 --window 5 --windows 3 --timeout 120`; `--dry` prints the mutations of one WIP,
`--show 0xADDR` the cached best edit, `--md` rewrites docs/guided_search.md). Per WIP: compile a scratch copy
of the TU (build/study/gsearch/<ADDR>/, never Source/) with a /FAsc listing, take the first `--windows`
difference sites of blk (original's order), map each to its source line, and apply single mutations to the
statements within `--window` statements: goto_join, ret_goto, ptr_local (type from a VC6 C2440 probe),
copy_add, tern_split / tern_join, full_arms (incl. sink/hoist), narrow, drop_temp, assign_cond, swap, comm,
cmp, split_decl, inline_local, if_swap (the docstring has each rule and its safety conditions). Scored by
(blk, flat); the best `--pairs` singles are combined pairwise; the best candidate becomes the base of the next
round. Guard: a candidate with another call multiset or set of field displacements / immediates than the base
is rejected unless it matches. Each cl.exe batch has a timeout (120 s per file; on expiry the whole wine
process group and any process naming the WIP's scratch dir are killed, the batch is retried one file at a
time and hanging variants count as failed: VC5 loops forever on some XAudio 0x5F1F20 mutants). Results are
cached in build/study/gsearch/results.json by TU hash + script version. A full run over 324 WIPs takes
~22 min at -j 6 (12k compiles).

## prioscan: batch priority what-if (2026-12-17)
`./venv/bin/python Scripts/c2/prioscan.py --registers [--rest] [-w 4 -j 3]` (or `0xADDR ...`; `--md` only
rewrites docs/prio_scan.md; docstring: `--help`). The colour-order analogue of pickscan: per WIP (one worker
process with its own process group, killed after `--timeout`; each cl.exe killed with its wine tree after
`--ctimeout`), a scratch copy of the TU under build/study/prioscan/w/ is compiled with a raforce C2
(`whatif/raforce.py`, now importable: `build()` returns the file offset of the override table, `link_tree()`,
`cfg_bytes()`). Each compile slot has its own tree whose C2.DLL differs only in that table, rewritten in place
before each compile, so no tree is rebuilt per spec.
- **Targets:** every range in the top `-r 12` rows of the baseline colour order, then named ranges further down
  (`--max-targets 16`). Named locals/params are forced by listing-name prefix (`_x$`: every web of x); compiler
  temps and constants by their live-range pointer, `@<lr>` (new in raforce: a table record starting with byte 1
  compares `[lr]` instead of the name). C2's heap addresses depend on the compile's argument strings, so the
  pointers are read from compiles with exactly the forced compiles' arguments (same path lengths: slot trees
  `t00..`, out dirs `o00..`), checked across two slots (if they differ, temps are not forced), and every forced
  compile's log is checked: the forced range's @R rows must show the forced priority, else the result is
  dropped as `unapplied` (0 of ~20k so far).
- **Values:** every distinct order of the range against the other rows' distinct priorities (above, tied with,
  below each level), the value nearest the current one for each, up to `--levels 8` rows each way plus the very
  top and bottom. Ties are real positions: the tie counter then decides (0x52B110 `o` = vis's 24).
- **Pairs** (only when no single matches): the best `--pair-targets 5` ranges, their best two values each.
- **Score:** match.py's blk, flat as the tiebreak. Verdicts match / closer (<= 70% of the baseline blk) / no.
- Cache build/study/prioscan/results.json (address + TU hash + version; `--force`, `--retry`). Validation:
  it re-finds the four "proven pure colour order" WIPs of the parked study (0x52B110 o, 0x4B5320 s, 0x440A20
  c, 0x5CF1F0 pl: needs `--max-targets` since pl is not in the top rows) and 0x4AFAC0 (101 -> 50).
- **Reading a hit:** a named variable forced by prefix moves all its webs; 0x57D850's `_p$` hit was the
  inlined Grow's `p`, not the function's own `p` (check the rows: `values` lists every forced value with the
  best distance). A temp is named by its kind and defining line.
- Gate (a forced compile is only a diagnosis): the source fix must keep the logic; no forcing in Source/.

`guided_search.py --prio` (docs/matching.md "Priority levers") uses the scan's ranges to direct the mutation
search: centres are the statements that touch the ranges, every candidate is compiled with the same logging
C2 (`_prio_tree`; the C2 sections of one cl run are split per file by the target function's @F groups),
the target's priority is read per candidate, and among equal distances the candidate that moves it toward the
forced value wins (a priority step that does not change the code yet is kept as the next base). Three extra
mutation kinds run only with --prio: `select_arms` (`x = E; if (x OP F) x = G;` -> `if (E OP F) x = G; else
x = E;`), `inline_one` (one use of a single-def local re-reads its operand) and `name_arg` (a call argument
that is a call gets a named local). Own cache (results_prio.json); `--md` writes the "Applied" section of
docs/prio_scan.md.

## usediff and the competitor order (2026-12-17, prio-hit study)
`./venv/bin/python Scripts/c2/usediff.py <file.cpp> 0xADDR <range> [<range> ...] [--oreg R] [-a]`: the use-site
diff of a live range. Compiles the TU with the ranames C2 (/FAsc), takes the range's register from the colour log
(`pl`, `o@L2958` for one web, `temp@L135`), finds the original's register for it from the aligned equal-shaped
lines (or `--oreg`), and prints, per aligned block pair of match.py's blk alignment, the instructions that read or
write that register on each side plus the memory operands whose count differs, with our block's source line.
Run it for the target and the competitor. What it showed on the 11 hits: in every case the two ranges simply
trade registers (counts swap between the two columns); no block had a use the original adds or drops, so the
fix is never "the original re-reads here" but a change of N (ranges referenced) in a block one of the two
references. It is a quick confirmation of "pure colour order", not a pointer to the edit; prioscan does not need it.

**Competitor:** the row(s) the target crosses when its priority is forced from its own value to the needed one,
by the colour-order key (prio, tie). The table of the study (current TUs):

| WIP | target | competitor | gap |
|---|---|---|---|
| 0x5CF1F0 | pl 36 t253 | o web 3/4 (L2958, loop-1 cursor) 36 t270 | 0 (tie) |
| 0x4B8FA0 | y -21 t333 | x -21 t332 | 0 (tie) |
| 0x43C410 | u 8 t221 | this 7 t34 (and #0 8 t0) | -1 |
| 0x52B110 | o 26 t4 | vis 24 t30, me 24 t24 | -2 |
| 0x4A1500 | this 52 (split piece) | ctrl 50 t13 | -2 |
| 0x47CDF0 | np 1 | none in pass 0 (const #1 at -3) | -4 |
| 0x4B5320 | s 59 | src 56 | -3 |
| 0x52E380 | loop pointer 44 | this 40 | -4 (MATCH: this 40 -> 46) |
| 0x4EA260 | temp@L135 42 | temp@L125 48 (and L98, n, L137) | +6 |
| 0x518C20 | e 86 | the four strcmp temps 108 | +22 |
| 0x4E7CA0 | id 6 | idx -82, this -82 | -88 |

`guided_search.py --prio` now scores by this order: the competitors are found in the base compile's colour log
(`competitors()`), every candidate's target and competitor keys are read (`find_comp`: a named web by name and a
shared defining line, a temp by kind and line), and `order_progress` counts the pairs in the forced order (1000
each) minus the remaining gap. A candidate that flips more pairs ranks first even at a worse distance (the flip is
the diagnosis; the next round cleans up), then blk, then the old priority progress. The competitors' use sites are
search centres too (a named competitor's uses, a temp's defining line, every member-access line for `this`): the
0x43C410 hit (`ys` from `cmd[2]`, this 7 -> 9 over u) came from a centre next to `this`, not next to u.
Cache key suffix `-o3`; the default mode is unchanged.

## espmap.py: the original's frame, slot by slot
`./venv/bin/python Scripts/c2/espmap.py 0xADDR SIZE NPUSH` walks the target function (from `AOE_BIN`), tracks the
push depth (callee `ret N` read from the binary), and prints each frame offset with its reference count and the
instructions that touch it. Set it beside `c2.py slotlog` to see which original slot belongs to which variable, and
which locals need more or fewer references (slot-layout wave, docs/matching.md). Output is local analysis only;
don't paste it into commits or web searches.

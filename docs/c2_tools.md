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
Scripts/c2/ralog.sh Source/sim/C_vt61C8E4.cpp 0x4053A0      # register allocator, named (-l: also local picks)
Scripts/c2/prio.sh  Source/sim/C_vt629C38.cpp 0x570BF0      # priority terms per block, named ([N]: Nth colour pass)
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
(inline_budget/setup.py). setup also builds `ranames` (ours: a copy of `stock` with `rapatch.py` applied to the
stock `C2.DLL`; `ralog.sh` uses it). setup also gives each tree `VC98/Include` and `Common` links, so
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
  deletes still made their picks.
- **Lines:** C2 numbers a function's lines from its opening `{` (= 1). The tools add the `{`'s file line
  minus 1, found from the /FAs listing's first `; N :` line (real file lines, also after a mid-file
  `#include`) and a scan back to the brace. A line marked `?` has no code in the listing. (C2's own
  absolute line, `[func+0x24] + n`, is wrong after a mid-file `#include`: that was the "+208" of batch 47;
  `-l` now prints the relative line mapped the same way.) jumps.sh uses the same mapping.

Raw lines (`build/c2/out/ralog/last.log`) are documented in `rapatch.py`'s docstring. `@D` lines (web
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
  its IL already had them in that order: a codegen order difference, not a scheduler one.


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
  one load (edi) but reloads it for the call (`mov ecx,[eax+0x41d4]`). Reading it through
  `*(C_vt629C38* volatile*)&view_1068->group_41d4` only in the call did that (diff 242 -> 66 lines).
- **sched.sh rules out expression spelling for an IL-order preheader (0x447E00).** Eight spellings of the
  loop's y and pointer expressions left window 55 at i, y, ptr.
- **ralog explains but can't fix a coalesced lea (0x56E5E0).** The inlined Grow's cap+32 is an optimizer
  temp (prio 16) whose only preference is the copy to nc (ebx), so it gets `lea ebx`; the original's
  `add ecx,0x20` means it took cap's dying ecx. Twelve spellings of the ternary kept the lea.
- **A copy temp reproduces `mov ecx,edi; push ecx` (0x4522D0).** A separate `first` local passed to the
  second call gives the original's copy and fixes the next block's scratch rotation, but `first` then
  takes a stack slot (frame 0xc vs 8).

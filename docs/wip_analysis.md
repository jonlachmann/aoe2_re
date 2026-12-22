# WIP analysis: why the parked WIP_FUNCs don't match, and what fixes them

Snapshot: the 152 `WIP_FUNC`s outside `Source/lifted` on 2026-12-04. Each one
was diffed in its real TU and put in a root-cause bucket based on its diff,
not its comment. 38 of them sit in files or address bands owned by the other
agent (marked "(other agent)" in the table). Those were analysed but not
edited.

## Results

- **10 WIPs promoted to MATCH_FUNC.** Each was checked with match.py on
  the real file: every MATCH in the TU still OK, and the TU still builds
  natively. The list is at the end.
- One more fix was found in a file the other agent owns and is not applied:
  `0x477AA0` (ui/C_vt620C7C.cpp) matches with float literals, see finding 5.
  The exact change: `v == g_61c584` → `v == 0.0f`, `g_62117c / v` →
  `6.2831853f / v`.
- There is no compile-setting jackpot. Neither TU-wide flags nor
  per-function pragmas fix a cluster (see "Ruled out").
- Every remaining WIP in an editable file now carries a one-line
  `// Bucket X (docs/wip_analysis.md)` comment. The comment gives the
  permuter result (53D0E0 also notes its one checked partial fix).

## Buckets

Register allocation (the three RA buckets) accounts for 88 of the 152.
Statement/store scheduling, block layout and constants held in registers
come next.

| bucket | meaning | WIPs | promoted |
|---|---|---|---|
| RA-CS | register allocation: callee-saved role swap/rotation | 34 | 1 |
| RA-SCR | register allocation: scratch-register rotation (eax/ecx/edx) | 28 | 2 |
| RA-SPILL | register allocation: kept vs spilled / CSE vs reload / stack slots | 26 | 2 |
| SCHED | statement / store scheduling | 18 | 2 |
| LAYOUT | block layout, tail merging, cross-jumping, loop rotation | 16 | 0 |
| CONST | constant held in a register (zero/const CSE threshold) | 12 | 2 |
| X87 | x87 scheduling / folding | 8 | 0 |
| SIB | SIB base/index operand order | 5 | 1 |
| NOTFN | not a (whole) function / asm-only shape | 3 | 0 |
| PROTO | return-value materialisation / prototype | 1 | 0 |
| SWITCH | switch compare-tree shape | 1 | 0 |

## General causes confirmed

### 1. Callee-saved registers go by weight, then by definition order

Measured in one-function TUs: four pointer locals, each used across calls.

```cpp
// A: equal use counts, defined p,q,r,t          -> p=esi q=edi r=ebx t=ebp
T* p = this->p; T* q = this->q; T* r = this->r; T* t = this->t; ...
// B: same uses, defined t,r,q,p                 -> t=esi r=edi q=ebx p=ebp
// C: as A plus one extra use of t               -> t=esi p=edi q=ebx r=ebp
```

The next experiment separates declaration order from definition order:

```cpp
T* p; T* q; q = this->q; p = this->p;   // -> q=edi, p=ebx  (assignment order wins)
T* q; T* p; p = this->p; q = this->q;   // -> p=edi, q=ebx
// the order of first *uses* (q->b before p->a) changes nothing
```

VC6 sorts register candidates by weight (uses, with loop-nested uses
counting more) and hands out **esi, edi, ebx, ebp in that order**. Candidates
with equal weight go in order of their **first definition** (assignment) in
the source. Declaration order alone and first-use order don't matter. `this`
is defined at entry, so it wins every tie.

This is why so many WIP comments say "reordering declarations had no effect".
The declarations moved, but the definitions and the weights stayed put. The
levers that work:

- Swap the order of two *independent definitions* when their weights tie:
  `0x5DD0B0` (`x_lo = ...` before `x_hi = ...`), `0x5DCEF0` (`cur` before
  `last`, `changed >>= 1` before `new_bits >>= 1`), `0x5EB770` (`memset`
  before `int zone = 0`), `0x52C740` (`key += 4` before `sum += v`),
  `0x437880` (`field_110 = 1` before `field_10c = a1`, then `r` assigned
  apart from its declaration).
- Change a weight. Drop a cached local and re-read the field at every use:
  `0x403BD0` (`unit_08->...` everywhere) and `0x5C7AB0` (`map_110->` and
  `o->type_8->id_10` re-read). Or turn a named local into a temporary:
  `0x56C560`, finding 2.
- If the original **skips** a register (ebp in use while ebx stays free,
  e.g. `0x4BD5F0`), it had one more candidate that was coalesced away later.
  Look for a missing copy or temporary, not for a different order.

### 2. A comparison's left operand is evaluated first

In `0x56C560` the original builds the AI player's stock pointer before it
calls `cost->Get_4118C0(i)`:

```cpp
// WIP:   float* res = this->ai_f0->player_f0->res_a8;
//        if (cost->Get_4118C0(i) > res[i]) return 0;
if (this->ai_f0->player_f0->res_a8[i] < cost->Get_4118C0(i)) return 0;   // MATCH
```

Flipping the comparison gives the original's evaluation order. The chain is
now a temporary instead of a named local, so `this` outweighs it and gets
ebx. `a > b` and `b < a` are the same test, NaN included.

The same lever with a constant on the left fixed `0x574CA0` (2 KB): writing
`if (0 < f13c || 0 < f11c || f19c > 0)` moved a SIB operand order 0x2F8 bytes
further on.

### 3. Stack layout follows the declaration order of local arrays

`0x4FB500` (3.5 KB) matched once its buffers were declared in the order
`path`, `line`, `text` (the WIP had `text`, `line`, `path`). The fix also
needed one store moved (finding 4). Declaring `float dist[9]` before
`int cnt[9]` cut `0x53D0E0` from 160 to 62 diff lines. Frame offsets of
aggregates come from their declaration order, so a WIP whose diff is a
`[esp+X]` renumbering of arrays/structs should get its declarations
permuted.

### 4. A constant moves into a register at 3 uses (2 for bytes)

Two `field = 0` dword stores stay immediates. Three become `xor eax,eax`
plus register stores. For byte stores, two are enough. Compares against the
constant count as uses (`if (x == 0) a = 0; b = 0;` → `cmp edx,eax`). A call
in between doesn't reset the count: the zero just moves to a callee-saved
register. int, unsigned, short, pointer and float zeros all **share one**
register. `0.0f` vs `0` vs `NULL` never creates a second zero register,
which is why the "type of the zero" attempts in `0x5D1F50`, `0x532FB0` and
`0x5D9B00` failed.

For the CONST bucket, this means the original's region has a different use
count than ours: add or remove one use. In `0x4FB500`, storing
`field_d1c = 0` ahead of the two `= 8` stores stopped VC6 from caching 8 in
ebx. When the original has *two* zero registers (`0x5D1F50`, `0x5D9B00`,
`0x599FD0`), it holds the zeros in separately defined variables or values,
not in one CSE'd constant.

### 5. A float constant read from a global can alias a float store

`0x477AA0` stores `field_F0 = v`, then compares `v` with the rdata float at
0x61C584. Read through `g_61c584`, that load can't move above the float
store (it might alias), so VC6 stores first. The original compares first,
which is only legal for a constant:

```cpp
if (v == 0.0f) field_F4 = 3.40282347e38f; else field_F4 = 6.2831853f / v;   // MATCH
// (WIP: v == g_61c584 ... g_62117c / v)
```

`#pragma optimize("a"|"w", on)` produces the same bytes, but the literal is
what the source said. This is the batch-18 "float literals" rule, now with
the mechanism behind it. Other WIPs that name rdata floats (48C330, 495AD0,
496480, 53D0E0, 5EAF70) don't change with literals, because no float store
sits between their loads and uses. Writing literals is never worse, though.

### 6. Most of these are found mechanically

Every promotion above was found by `Scripts/permute.py` in the real TU,
except 0x56C560 and 0x477AA0, which were done by hand from findings 1/2 and
5. Runs: pass 1 (71 small WIPs, 10x60 variants), pass 2 (all 107 editable,
8-16x60-80), pass 3 (44 WIPs that improved partially, 12x60), plus 23 WIPs in
files owned by the other agent (analysis only). The wins were tie-breaks
(definition order, operand order, array declaration order) and cached
locals. On large register-phase diffs the score often drops by a third or
more without reaching 0. Those partial variants are not applied and their
numbers aren't quoted in the WIP comments: passes 1-2 ran before two
semantic guards were added (operator precedence for operand swaps, and
"operands unchanged" for local inlining), so some partials are not
equivalent code. The one checked by hand is 53D0E0 (array declaration
order, 160→62).

## Ruled out (measured, no effect)

- **TU-wide compile options.** Every WIP TU was recompiled with `/Oa /Ow /Op
  /Os /Oy- /G5 /G6 /Ob0 /Ob2 /Oi- /QIfdiv /Zi /Z7` added. `/G5` (the
  default) and `/Zi`/`/Z7` give byte-identical code. Every other flag breaks
  23 to 1351 of the 1861 MATCHes in those TUs and improves at most a handful
  of WIPs (none to 0 except 477AA0 under `/Oa`/`/Ow`, see finding 5). No TU
  or address cluster looks like it was built with different settings, apart
  from the known `#pragma optimize("", off)` region at 0x58F260.
- **Per-function pragmas.** `permute.py --pragmas` on all 152 WIPs tried
  `optimize("g"|"a"|"w"|"p"|"y"|"s"|"t"|"", on/off)`, `auto_inline(off)` and
  `inline_depth(0)`. Only 0x477AA0 reached 0 (aliasing, finding 5). Partial
  gains: `"p"` (float consistency) on 4845F0 263→154, and `"s"` on the three
  0x5953xx scans and 59A080 (other agent's files). None of these is a
  whole-cluster setting.
- **Identifier names.** 25 renames of locals and parameters in 0x56C560 gave
  identical code. Names matter only in the unoptimised region.
- **`register` keyword.** Ignored under /O2.
- **Type of a zero constant.** One shared register (finding 4).
- **Float literal vs rdata global** when no float store intervenes
  (finding 5).
- **SIB order via operand order.** `(i + p)->x`, `(p + i)->x`, `i[p]`,
  `p[i]` and a named temporary all keep `[off+base]` in 0x49B4D0. The SIB
  base/index order follows register allocation: fix the allocation and the
  SIB order follows (0x574CA0, finding 2).

## Tooling

`Scripts/permute.py TU 0xADDR` (the docstring has the details):

- `--pragmas`: one compile per per-function pragma wrapper, about 10 s.
  Answers "is this a compile-setting problem?".
- `--climb N --pop K`: random mutations and hill climbing on the function
  body, each variant in a full copy of its real TU, about 60-120 variants per
  batch of VC6 runs. Mutations: swap or move independent simple lines (a
  dependency check keeps semantics), commutative operand swap and compare
  flip (call operands allowed, precedence-checked), split `T x = e;`, inline
  a cached local (re-read the field), swap braced if/else arms. `--types`
  adds semantics-changing type and `< k` ↔ `<= k-1` mutations. `--loose`
  lets a field store move across a call.
- The winner is minimised hunk by hunk. A half-undone move is never
  accepted. It is printed as a diff and written to
  `build/permute/<ADDR>/best.cpp`. `Source/` is never touched.
- Scoring is the hc_order.py asm-line diff, with relocated operands
  normalised on both sides. match.py prints ours as `[0]` / `push 0`, which
  counts as a fake `!` line in hc_order.py and in match.py's diff output.

Typical cost: small TU, about 1 min per 8x60 run. free_ui.cpp-sized TU,
5-15 min.

## Recommendations for the remaining WIPs

1. Run `permute.py --climb 8 --pop 60` on every new WIP before
   hand-iterating. The tie-break cases it solves used to eat hours each.
2. Callee-saved swaps (RA-CS): count weights. Note which variable the
   original gives esi, edi, ebx and ebp, compare use counts in ours, then add
   or remove a use (cached local vs re-read, named local vs temporary,
   comparison operand order). Reordering declarations won't do it.
3. CONST: count the constant's uses in the region (3 dword / 2 byte →
   register) and change that count.
4. Frame-slot renumbering: permute the declaration order of local arrays and
   structs (finding 3).
5. Store-order-only constructors (52C930, 52CB90, 532CD0, 4B6890, 591BC0,
   473410): `Scripts/hc_order.py`, or `permute.py --loose`.
6. LAYOUT / SWITCH / NOTFN need individual work. 4B27DF is an interior chunk
   of the already matched 0x4B27C0 and should be dropped rather than
   matched. 522920 matches with `__asm nop` per error case (see its comment).
7. Big register-phase WIPs (4BC750, 4BA810, 56B130, 4A2D50, 53D0E0): rerun
   the current permuter with more rounds (`--climb 20`), then start a second
   run from its best variant (apply it in a scratch copy).

## Promoted in this round

- `0x403BD0` Source/app/rge_action_explore.cpp: re-read unit_08 instead of caching it in a local
- `0x437880` Source/game/tcommandqueue.cpp: +0x110 store before +0x10C; `r` declared then assigned
- `0x4FB500` Source/ui/tribe_screen_mp_setup.cpp: buffers declared path, line, text (stack layout); +0xD1C = 0 before the two = 8 stores
- `0x52C740` Source/sim/tu_52C6B0.cpp: pointer bump before the add
- `0x56C560` Source/sim/triberesourceaimodule.cpp: compare flipped so the stock chain (left) is evaluated first; no res local
- `0x574CA0` Source/sim/free_sim.cpp: case-6 tests written `0 < f13c || 0 < f11c`
- `0x5C7AB0` Source/sim/free_sim.cpp: re-read map_110 / type id instead of cached locals
- `0x5DCEF0` Source/engine-late/free_engine-late.cpp: `cur` before `last`, `changed>>=1` before `new_bits>>=1`
- `0x5DD0B0` Source/engine-late/free_engine-late.cpp: x_lo computed before x_hi (definition order)
- `0x5EB770` Source/engine-late/tzonemapdata.cpp: memset before `zone = 0` (definition order)

## Per-WIP table

| addr | file | size | bucket | key diff signature |
|---|---|---|---|---|
| 401500 | app/rge_action.cpp | 217 | RA-SCR | vptr loads in last two SetState blocks eax/edx swapped |
| 403A40 | app/rge_action_explore.cpp | 361 | LAYOUT | switch default target = epilogue after case 1 (short ja) vs final epilogue |
| 403BD0 | app/rge_action_explore.cpp | 162 | RA-SPILL | MATCHED: re-read unit_08 instead of caching it in a local |
| 407650 | app/rge_action_move_to.cpp | 821 | RA-SPILL | cases 1/13: unit_08 via esi then copied to ecx (ours straight to ecx) |
| 412C30 | app/C_vt61D890.cpp (other agent) | 1816 | SCHED | one slot: lea eax,[ebp+1] after the cmp/jle in inlined At(i) |
| 4135D0 | app/C_vt61D890.cpp (other agent) | 437 | RA-SPILL | rand seed kept only in frame slot; ours in ebp for whole body |
| 417A40 | app/C_vt61D890.cpp (other agent) | 3640 | RA-SPILL | frame 0x2c vs 0x30, ebx/edi roles, tail-merge placement in 3 cases |
| 41A760 | app/rge_active_sprite_list.cpp | 177 | LAYOUT | insert loop unrotated (jmp back) in original; ours rotated; head in ecx |
| 41AC60 | app/rge_active_sprite.cpp | 145 | RA-SCR | gfx kept in eax, copied to edi only inside the branch |
| 426740 | game/free_game.cpp | 704 | RA-SCR | temp rotation from first stmt, [ecx+eax] SIB order, new() temp slot |
| 437880 | game/tcommandqueue.cpp | 58 | SCHED | MATCHED: +0x110 store before +0x10C; `r` declared then assigned |
| 439030 | game/tcommspeedcontrol.cpp | 873 | RA-SPILL | __int64 max search: halves CSE'd into ecx/edx, t.lo spilled |
| 43E480 | game/rge_command.cpp | 654 | RA-SCR | scratch rotation around +0x25C0/+0x1610 loads and arg pushes |
| 440A20 | gfx/free_gfx.cpp | 111 | RA-CS | ebx/edi swapped + final two stores ([esi],[esi+0xc]) order |
| 445270 | gfx/diam_map.cpp | 742 | RA-SPILL | original re-runs ftol on view_x/y; VC6 CSEs into cached ints |
| 45D630 | gfx/rge_doppelganger_object.cpp | 363 | RA-SPILL | base result spilled, radius in bl (frame 0xC vs 0x10) |
| 460740 | gfx/tdrawarea.cpp | 310 | RA-SCR | free-register rotation for call-argument preloads (310/310 bytes) |
| 460880 | gfx/tdrawarea.cpp | 865 | CONST | 0 hoisted into edi in Blt tail (use-count threshold) + lea operand order |
| 460EC0 | gfx/tdrawarea.cpp | 95 | LAYOUT | exit block placement: 3 failure jumps target +0x59 vs after call |
| 473410 | ui/tu_473410.cpp | 159 | SCHED | ctor row-store scheduling: mov edi,[esi+14h]; mov edx,ecx; add |
| 477AA0 | ui/C_vt620C7C.cpp (other agent) | 59 | SCHED | FIX FOUND (forbidden file): float literals 0.0f/6.2831853f instead of rdata globals |
| 477C90 | ui/C_vt620C7C.cpp (other agent) | 272 | RA-CS | this edi/stream esi swapped; missing shared jmp |
| 47A080 | ui/C_vt620C7C.cpp (other agent) | 2184 | RA-CS | this ebx / tx0 edi / xa,xb ebp,ebx; master height x87-resident |
| 480C20 | ui/C_cluster_480C20.cpp | 807 | LAYOUT | two RemoveObj branches cross-jumped; (int)x/(int)y CSE'd |
| 480F50 | ui/C_cluster_480C20.cpp | 426 | RA-CS | result in ebp, id ax/dx, i edi, &objs[i] ebx; cross-jump |
| 4817A0 | ui/C_cluster_480C20.cpp | 767 | LAYOUT | dead `h<0` test on unsigned kept by original; stack-slot swap |
| 482760 | ui/C_vt6213C0.cpp | 241 | RA-SPILL | row+off kept as [edx+ebx] (orig) vs add eax,ebx materialised |
| 482D90 | ui/C_vt6213C0.cpp | 370 | RA-SCR | arg-load registers rotated (edx/ecx/eax) |
| 4834F0 | ui/tu_4834F0.cpp | 429 | RA-CS | level width in ebp, column counter spilled (ours reversed) |
| 483F00 | ui/tu_4834F0.cpp | 910 | LAYOUT | level pick: reload +0x8C on no-level path vs xor edi + re-test |
| 4845F0 | ui/tu_4834F0.cpp | 652 | RA-CS | open-node branch: dir ebx, x/y edx/eax; /Op helps (263->154) |
| 484A30 | ui/tu_4834F0.cpp | 425 | RA-SPILL | x2+1/y2+1 precomputed into dead arg slots vs lazy |
| 484BE0 | ui/tu_4834F0.cpp | 405 | RA-CS | setup: this edx, i edi, y1 ebx (ours eax/edx, ebx/edi swapped) |
| 4851C0 | ui/tu_4834F0.cpp | 726 | RA-SPILL | range locals zeroed with eax, dir in arg-slot byte; ours ebx/ebp |
| 48C330 | app/C_vt61CE24.cpp | 252 | RA-SCR | mov edx,eax copy before movsx [edx+0x60] missing |
| 48CC70 | app/C_vt61CE24.cpp | 517 | X87 | extra fxch, vptr eax vs edx, 27 bytes longer |
| 48CF00 | app/C_vt61CE24.cpp | 1275 | RA-SPILL | int temp of (float)n slot [1c] vs [28]; scratch rotation |
| 48D580 | app/C_vt61CE24.cpp | 246 | SCHED | movsx [eax+0x6e] loaded before the +0xc/+0x8c chain (orig) |
| 48EAE0 | app/C_vt61CE24.cpp | 964 | X87 | squares via fld st(1); fmul st(2) vs fmul mem; arg push order |
| 4919E0 | app/C_vt61CE24.cpp | 184 | RA-SCR | Vector3 temp copied through ecx/edx/esi vs one dword at a time |
| 492890 | ui/free_ui.cpp | 293 | X87 | na computed before den test; adx/ady/oy/ox in memory (frame 0x14) |
| 492F80 | ui/tu_4927C0.cpp | 1246 | RA-SPILL | frame 0x28 vs 0x24: one extra spill slot; end ptr spilled |
| 495880 | ui/free_ui.cpp | 424 | LAYOUT | r==0 latch `inc;cmp;jge NEW;jmp top`, NEW tail last |
| 495AD0 | ui/free_ui.cpp | 1188 | RA-CS | !d closed scan loads vert (ebp) before obs (ebx) |
| 496040 | ui/free_ui.cpp | 182 | RA-CS | this ebp, g ebx, n edi (ours this ebx, n ebp, g edi) |
| 496480 | ui/free_ui.cpp | 4505 | RA-SPILL | stack-slot numbering (+4 shift) and x87 operand order |
| 49B4D0 | ui/C_cluster_49B030.cpp | 272 | SIB | cell loop [cells+off] vs ours [off+cells] |
| 49CF60 | ui/free_ui.cpp | 1270 | RA-SPILL | frame 0x10 (n/max/nids edi/ebp/ebx) vs 0xc with iy0 enregistered |
| 49D7E0 | ui/free_ui.cpp | 811 | X87 | crossing block: ix/iy/dx/gdx/gdy in dead arg slots, only dy/t on x87 |
| 4A2D50 | ui/C_vt621F6C.cpp | 467 | RA-SCR | one-step eax->ecx->edx rotation from the first temp (permute 74->42) |
| 4AFAC0 | ui/C_pnl_btn.cpp (other agent) | 2209 | CONST | 0 kept in ebp through line-1 text checks; text2/x/y role swap |
| 4B1E60 | ui/C_pnl_lst.cpp | 2190 | SCHED | +0x118 loaded before +0x110; h/result ebp/edi swapped |
| 4B27DF | ui/free_ui.cpp | 15 | NOTFN | interior chunk of 0x4B27C0 (`if (f8) f8->V53(0,0)` tail); write 4B27C0 |
| 4B3580 | ui/C_pnl_edit.cpp | 267 | RA-SCR | border kept in eax (copied to edi around GetSystemMetrics) |
| 4B6890 | ui/C_pnl_msg.cpp | 259 | SCHED | ctor: +0x30C = a2 store scheduled after +0x304 |
| 4BA6E0 | ui/C_pnl_inp.cpp | 223 | LAYOUT | two identical prev==0 guards merged; append through eax vs tail edi |
| 4BA810 | ui/C_pnl_inp.cpp | 1461 | RA-CS | IAT pointer cached in ebx (ours edi), result ebp vs ebx, zero esi vs ebp |
| 4BAFB0 | ui/C_pnl_inp.cpp | 496 | RA-CS | src ebp, style ebx, cur/head/this in memory; frame 0x1234 vs 0x1230; size mismatch |
| 4BC750 | ui/C_pnl_inp.cpp | 1101 | RA-CS | this in ebp (ours ebx), arg in ebx (ours ebp) |
| 4BD5F0 | ui/C_pnl_inp.cpp | 133 | RA-CS | this ebx (ours) vs ebp (original) |
| 4BF450 | ui/rge_random_map_module.cpp | 90 | RA-SCR | pointer walk: cur ecx / link eax rotated |
| 4C2790 | ui/free_ui.cpp (other agent) | 366 | RA-CS | this ebp vs eax, frame slot shift |
| 4C3110 | ui/free_ui.cpp (other agent) | 473 | SIB | lea eax,[ecx+1] vs inc ecx; [ecx+eax] vs [eax+ecx] |
| 4C70C0 | ui/free_ui.cpp (other agent) | 32 | PROTO | bool via xor edx/setne dl vs direct setne al |
| 4C7900 | ui/free_ui.cpp (other agent) | 1969 | CONST | constant 2 kept in ebp over the 3..6 switch; cmd reloaded |
| 4CB0E0 | ui/rge_rmm_terrain_generator.cpp (other agent) | 447 | RA-SPILL | frame 0x18 vs 0xc: setup loads hoisted into registers in original |
| 4DB890 | ui/C_scr_game.cpp | 2369 | RA-SCR | rotation phase from +0x1B2 (first temp after +0xD0 vcall) |
| 4E1AC0 | ui/C_scr_game.cpp | 844 | SCHED | +0x1008 load scheduled before the +0x20 push (orig) |
| 4F4920 | ui/tribe_screen_mp_setup.cpp | 4464 | SCHED | ctor: call/push order around 0x126, EH slot +4 |
| 4FB500 | ui/tribe_screen_mp_setup.cpp | 3526 | CONST | MATCHED: buffers declared path, line, text (stack layout); +0xD1C = 0 before the two = 8 stores |
| 4FF020 | ui/tribe_screen_mp_setup.cpp | 2641 | SIB | [ebx+edi+0x27f6] vs [edi+ebx+0x27f6]; size mismatch 2641/3056 |
| 520170 | sim/tsound_driver.cpp | 499 | RA-SCR | one eax/edx choice at +0x129 |
| 5207B0 | sim/tsound_driver.cpp | 644 | RA-CS | this esi vs ebx, frame slot shift (+0x4) |
| 521470 | sim/tsound_driver.cpp | 108 | LAYOUT | two identical success tails merged at the later site |
| 522920 | sim/tsound_driver.cpp | 634 | NOTFN | needs `__asm nop` per error case (trace macro); verified byte-exact that way |
| 525D20 | sim/rge_sprite.cpp | 302 | CONST | zero hoisted (xor at entry) vs n in si tested against 0 |
| 527A90 | sim/C_vt627428.cpp (other agent) | 73 | RA-SCR | arg preloads eax/edx swapped at two call sites |
| 52A340 | sim/C_vt627094.cpp | 58 | X87 | fld [this+0x40] hoisted above case-1 dec eax |
| 52AA10 | sim/C_vt627094.cpp | 326 | RA-CS | bitfield value ebx vs eax, byte vs dword test |
| 52B110 | sim/C_vt627094.cpp | 264 | RA-CS | o/vis swap (o=ebx, vis=ebp) |
| 52BDB0 | sim/C_vt627094.cpp | 125 | RA-CS | &field_70 in edi from entry; +0x6e table load before +0x5e |
| 52BEA0 | sim/C_vt627094.cpp | 123 | RA-CS | same as 0x52BDB0 |
| 52C740 | sim/tu_52C6B0.cpp | 98 | SCHED | MATCHED: pointer bump before the add |
| 52C930 | sim/C_vt627428.cpp (other agent) | 533 | SCHED | ctor store order (+0x240, or eax,-1 position) -> hc_order.py |
| 52CB90 | sim/C_vt627428.cpp (other agent) | 509 | SCHED | ctor store order (+0x240) -> hc_order.py |
| 52DBA0 | sim/C_vt627428.cpp (other agent) | 128 | X87 | fst/fstp/fld of a temp vs shared tail; /Oa 32->20 |
| 52E420 | sim/C_vt627428.cpp (other agent) | 1535 | NOTFN | only first branch modelled; real body 1535 bytes |
| 52EA20 | sim/C_vt627428.cpp (other agent) | 107 | RA-SCR | arg preloads: a3/a4 in ecx/edx |
| 52EA90 | sim/C_vt627428.cpp (other agent) | 85 | RA-SCR | flag test loads cl (ours) vs al; x87 cast branch regs |
| 5306F0 | sim/C_vt627428.cpp (other agent) | 113 | RA-CS | a1 in ebp, list rebuilt per iteration; ours caches list in ebp |
| 530AD0 | sim/C_vt627428.cpp (other agent) | 457 | SIB | copy loop [eax+edx] vs [edx+eax] |
| 530F40 | sim/C_vt627428.cpp (other agent) | 87 | RA-SPILL | this kept in ecx, reload per iteration; ours strength-reduces |
| 531470 | sim/C_vt627428.cpp (other agent) | 210 | SCHED | byte store +0x248 before the call (orig) |
| 532CD0 | sim/C_vt627428.cpp (other agent) | 230 | SCHED | three 0.0f stores via ebx vs lea/xor; ctor order |
| 532FB0 | sim/C_vt627428.cpp (other agent) | 445 | CONST | three 0.0f stores at +0x170 with ebx (zero reg) vs fresh xor eax |
| 53D0E0 | sim/tribe_action_auto_convert.cpp | 948 | RA-CS | callee-saved roles across the scan |
| 53DA90 | sim/free_sim.cpp | 45 | LAYOUT | two code-3 call sites cross-jumped (orig keeps both: edx/eax vptr) |
| 53E790 | sim/free_sim.cpp | 69 | RA-SCR | this copied to eax first (mov eax,ecx); ours uses esi |
| 560E10 | sim/C_cluster_55FA40.cpp | 477 | SWITCH | compare-tree root 0x15 vs ours 0xE8; table split |
| 562620 | sim/C_cluster_55FA40.cpp | 366 | RA-CS | n in ebp, next spilled across free; ours reversed |
| 562F20 | sim/C_cluster_55FA40.cpp | 721 | LAYOUT | 0x2D case Add cross-jumped into 0x2A path |
| 56B130 | sim/tribemaindecisionaimodule.cpp | 2112 | RA-SPILL | i in ebp from `i = 1` (ours via eax + reload) |
| 56C560 | sim/triberesourceaimodule.cpp | 129 | RA-CS | MATCHED: compare flipped so the stock chain (left) is evaluated first; no res local |
| 573CC0 | sim/tribetacticalaimodule_5795F0.cpp | 650 | RA-SCR | GetObject_5EA420 args edx/ecx/eax vs ecx/eax/edx |
| 574CA0 | sim/free_sim.cpp | 1983 | SIB | MATCHED: case-6 tests written `0 < f13c || 0 < f11c` |
| 575F30 | sim/tribetacticalaimodule_5795F0.cpp | 494 | X87 | spill of n for fimul before the jl; mov ecx,esi position |
| 576120 | sim/free_sim.cpp | 1579 | RA-SPILL | push ecx frame slot; lea ecx vs eax; 165 bytes longer |
| 5767F0 | sim/tribetacticalaimodule_5795F0.cpp | 845 | SCHED | xor edx,edx after the f_fc store |
| 576B40 | sim/tribetacticalaimodule_5795F0.cpp | 615 | LAYOUT | region-equal check block emitted before the else block |
| 57DE40 | sim/tribetacticalaimodule_5795F0.cpp | 1038 | RA-SPILL | stack-slot numbering (0x20 vs 0x18), arg push order |
| 57E4E0 | sim/tribetacticalaimodule_5795F0.cpp | 658 | RA-SCR | GetObject_5EA420 arg registers (same as 573CC0) |
| 5806B0 | sim/tribetacticalaimodule_580B60.cpp | 590 | LAYOUT | case 5 cross-jumped into case 6; stack slots differ |
| 581F10 | sim/tribetacticalaimodule_580B60.cpp | 493 | RA-SCR | rotation from At(i) deref (same family as 573CC0) |
| 583510 | sim/tribetacticalaimodule_580B60.cpp | 349 | RA-SCR | info pointer edx vs eax; owner local reuse |
| 583930 | sim/tribetacticalaimodule_580B60.cpp | 769 | RA-CS | this edi vs ebx, constant 1 register |
| 58B050 | sim/tribe_command.cpp | 769 | SCHED | byte store +0x21c scheduled after lea/push |
| 591BC0 | sim/tu_591BC0.cpp (other agent) | 67 | SCHED | a2 store via ecx before xor eax; +4 zero store after cmp |
| 595380 | sim/tu_591BC0.cpp (other agent) | 66 | RA-CS | register rotation (n/i/key/base/zero); /Os & /Oy- help |
| 5953D0 | sim/tu_591BC0.cpp (other agent) | 69 | RA-CS | same as 0x595380 |
| 595420 | sim/tu_591BC0.cpp (other agent) | 66 | RA-CS | n=esi,i=edx,key=ebx,base=edi,zero=ebp vs ours |
| 599FD0 | sim/tribe_map.cpp (other agent) | 170 | CONST | four separately zeroed registers (ebp/ebx/edx/esi) vs one |
| 59A080 | sim/tribe_map.cpp (other agent) | 49 | RA-SCR | a1/a2 eax/edx swapped in lea [edx+eax*4] |
| 59A9B0 | sim/tribe_map.cpp (other agent) | 434 | LAYOUT | early-return epilogue duplicated in original; 34 bytes |
| 5A2800 | sim/C_vt62B5A0.cpp (other agent) | 2824 | RA-SPILL | owner in edi vs slot; case 0 tail not cross-jumped |
| 5A6030 | sim/tpnl_btn.cpp (other agent) | 1604 | RA-SCR | 2nd Draw_51EFF0 arg scheduling only |
| 5AAD10 | sim/tpnl_obj.cpp (other agent) | 1809 | RA-SPILL | u = f854 kept as a separate copy (mov edi,eax) vs coalesced load |
| 5ABD90 | sim/tpnl_obj.cpp (other agent) | 130 | RA-CS | ebx=a2/ebp=i (ours reversed) |
| 5ABE20 | sim/tpnl_obj.cpp (other agent) | 119 | RA-CS | a1 ebx, a2 ebp, this esi vs ours |
| 5ABEA0 | sim/tpnl_obj.cpp (other agent) | 464 | SCHED | guard cmp [m],ebp; rect stores vs push; found-block rotation |
| 5B88C0 | sim/C_vt62C1E0.cpp | 2425 | RA-SPILL | spill-slot numbering, shared return-0 block placement |
| 5C2370 | sim/C_vt62B214.cpp | 3166 | RA-CS | this/action/actor/target in esi/di/ebp/ebx at entry |
| 5C42D0 | sim/tu_5C3170.cpp | 1191 | RA-SPILL | ty reloaded at inner-loop top and after (orig) |
| 5C4880 | sim/tu_5C3170.cpp | 564 | RA-SPILL | py in edx/reloaded, player ebx; ours caches map_100 -> no cross-jump |
| 5C7AB0 | sim/free_sim.cpp | 473 | RA-SPILL | MATCHED: re-read map_110 / type id instead of cached locals |
| 5C7E60 | sim/free_sim.cpp | 883 | RA-SPILL | mov edi,eax placement; jump table/size |
| 5D0620 | engine-late/rge_victory_conditions.cpp | 212 | LAYOUT | search loop back-edge `n=next; if(!n) goto done; jmp test` |
| 5D1D70 | engine-late/rge_victory_conditions.cpp | 234 | RA-SCR | hoisted attr*4 offset reloaded in edx before fild (ours eax after) |
| 5D1F50 | engine-late/C_view.cpp | 702 | CONST | second zero register (xor edx,edx) for 4 stores vs reuse ebx |
| 5D2DA0 | engine-late/C_view.cpp | 462 | CONST | ebx as zero register for corner clears; b0 in memory |
| 5D46C0 | engine-late/C_view.cpp | 1247 | CONST | zero in edi, dy bx/dx cx; size short (1247/1792) |
| 5D4DC0 | engine-late/C_view.cpp | 651 | RA-CS | half_w/half_h edi/ebx; a and b folded (RMW order) |
| 5D6140 | engine-late/C_view.cpp | 2567 | LAYOUT | out-of-map block placed before `vis != 0` test (0x17 bytes) |
| 5D8B30 | engine-late/free_engine-late.cpp | 2176 | RA-CS | kind in ebx across part 2 (ebp frame, int3) |
| 5D9B00 | engine-late/C_view.cpp | 1051 | CONST | list-clear zeros: two zero regs (ecx/edx) vs one kept live into loop |
| 5DCDD0 | engine-late/free_engine-late.cpp | 281 | RA-CS | this ebx vs ebp, add esp,4 placement |
| 5DCEF0 | engine-late/free_engine-late.cpp | 444 | RA-SCR | MATCHED: `cur` before `last`, `changed>>=1` before `new_bits>>=1` |
| 5DD0B0 | engine-late/free_engine-late.cpp | 422 | RA-SCR | MATCHED: x_lo computed before x_hi (definition order) |
| 5DDD40 | engine-late/free_engine-late.cpp | 691 | RA-SCR | loop tail: reuse ebx (dead after store) for pointer bumps |
| 5DE120 | engine-late/free_engine-late.cpp | 497 | RA-SCR | x0 ecx / row edx swapped |
| 5DE450 | engine-late/free_engine-late.cpp | 473 | RA-CS | zero edi (ours ebx), x1 ebp / w edx |
| 5EAF70 | engine-late/C_vt62D238.cpp | 380 | X87 | square via fld [z]; fld st0; fmulp vs fmul [z] |
| 5EB770 | engine-late/tzonemapdata.cpp | 306 | CONST | MATCHED: memset before `zone = 0` (definition order) |

# Byte-exact matching (the gta2_re workflow)

The readable track's bar is **byte-identical machine code**: the C++ in
`Source/<module>/` compiled with the real MSVC 6 compiler must produce the same
bytes as the user-supplied local reference executable (`AOE_BIN`). Differential testing (`verify_one.py`) can
pass wrong code: with random object fields nearly every case takes an early
clip-return, so the interesting path never runs. The first "verified"
`sub_461370` wrote to the wrong row and still went 281/281 green. A byte
match leaves no room for that.

The long-running class-first procedure, state layers, layout-refinement rules,
and legacy-staging exit path are in **`docs/reconstruction_loop.md`**. Read it
before starting a loop session; this doc covers compiler and matching mechanics.

## Toolchain

- VC6 `cl.exe` 12.00.8804 (SP5) under wine (`/opt/homebrew/bin/wine`, 9.0), taken from
  gta2_re's `gta2_re_compile_tools`. `Scripts/match.py` looks at `$VC6_ROOT`,
  else `refs/gta2_re_compile_tools` (git-ignored; clone it with
  `git clone https://github.com/CriminalRETeam/gta2_re_compile_tools refs/gta2_re_compile_tools`).
- The original's rich header says C++ 12.00.**8447** (SP3). No difference has
  shown up so far. Suspect it only for a near miss that nothing else explains.
- Flags: `/O2 /Gy`. Measured: the first four functions matched on the first compile.
- One cl run per directory takes about 6 s, nearly all of it wine startup.
- Why VC6 picked a register, merged a tail, inlined a call or scheduled a window: the patched-C2 logs
  (`Scripts/c2/{ralog,jumps,inl,sched}.sh <file.cpp> <0xADDR>`, from gta2_re), see `docs/c2_tools.md`.

## Markers (`Source/Function.hpp`)

```cpp
#include "Function.hpp"

MATCH_FUNC(0x461370)                 // byte-exact; match.py fails the run if it breaks
void TDrawArea::HLine_461370(int x, int y, int len, int color) { ... }

WIP_FUNC(0x4613F8)                   // written, not matching yet; diffed, never fails
```

- The function's name **ends in `_<ADDR>`** (gta2_re's `Name_ADDRESS`). That's how
  match.py finds its symbol in the object file.
- One TU per class/subsystem (`Source/gfx/tdrawarea.cpp` holds `TDrawArea`),
  functions in address order. Put a struct's fields where the asm says they are, with
  the offset in a comment, and use real names once a class is identified.
- Write new bodies **directly in the owning module TU**. `Source/<mod>/free_<mod>.cpp`
  holds only bodies with no owner evidence yet; once the class map or same-class
  address neighbours give an owner, move the body into that class TU (module =
  address region of its functions, so inherited-slot overrides stay with the
  derived class, not the base).
- A type declared identically in several TUs lives in a shared header
  `Source/<mod>/<Type>.hpp`, #included where the copy stood. Copies that differ
  are still per-TU views; reconcile them into one layout before sharing.
- **Use the authoritative class headers; don't add a new local view.** These
  are complete: `app/C_vt61DF78.hpp` (basegame, 0x10A4) → `sim/C_vt62C1E0.hpp`
  (the game object; `extern C_vt62C1E0* g_6645c4`), `app/C_vt61CE24.hpp` (unit,
  204 slots), `gfx/TDrawArea.hpp`, `ui/C_vt621F6C.hpp` (panel base, 61 slots) →
  `ui/C_vt622060.hpp` (panel_ez) → `ui/C_TRIBE_Screen_Options.hpp`, the
  `ui/C_pnl_*.hpp` classes (derived from the panel base), `ui/C_cluster_49F630.hpp`
  (panel system, `g_66EA48`), `game/C_global_66451C.hpp` (the 0x47C4 comm object
  at app+0x1B0, also `g_664520`), `sim/C_cluster_520CE0.hpp` (sound manager),
  `sim/C_cluster_522EB0.hpp` (clip spans). Missing field or method: add it to the
  header at its offset (offset comment) and re-run match.py on the TUs that
  include it.
- COMDAT-folded tiny bodies (`return [this+4]`, empty `ret 4`, …) are called on
  unrelated objects: such a call site is not evidence for the class. Give it a
  neutral local name and add a native forwarding alias in
  `host/matched_pe_aliases.cpp`.
- Objects the native host addresses with the guest 32-bit layout keep raw
  offsets (CV_I32/ADDR) in code that builds natively, and never get a real vptr
  (it would shift every field natively). Guest pointer fields in shared headers
  use `GPTR(T)` from `Source/guest_ptr.hpp` (plain `T*` under VC6, 4 bytes natively).
- TUs that the native probes include (`Scripts/matched_probe*.cpp`, plus
  `ui/tribe_dialog_object_list.cpp` for the VA probe) must stay self-contained: a new body
  there that calls out needs an `#ifndef MATCHED_NATIVE` guard.
- Generated trees live under `data/`: `data/skeleton/` (class_map.py) and
  `data/autopilot/` (auto_port.py). `Source/verified/` holds the
  differential-verified (not byte-matched) reconstructions.
- Promote `WIP_FUNC` to `MATCH_FUNC` only when match.py says OK. match.py lists the WIPs
  that started matching.

## CRT / library code (the gta2_re policy)

The runtime band `0x5F8EE0–0x610000` (MSVC 6 libc; below it, `0x5EDA00–0x5F8ED0`, is XAudio) plus the
`THIS_COD` section `0x610000–0x61C000` (hand-written Inflate32 asm) is library
code: don't spend matching effort on it. gta2_re does the same: its
`reccmp/library.csv` lists the CRT and the build links VC6's real `LIBC.LIB`
(`/ML`) instead of reconstructing it. Parts of this CRT come from a different
code generator (`mov eax,-1` where VC6 SP5 always emits `or eax,-1`;
`/G6`-only `and eax,-4`; foreign push scheduling), so some of it can't match.

**Toolchains, from the exe's Rich header:** game code = VC6 **SP3** (Utc12 build 8447,
297 C++ objects); the CRT = VC6 RTM (8168) + MASM 6.13; 35 objects carry no @comp.id
(pre-VC6 or non-MS compiler). Our match toolchain (refs/gta2_re_compile_tools) is
C2 12.00.8799 / CL 8804 (SP5-era); refs/vc6sp3 (c2 8447) was tried repo-wide and changes
nothing useful (see the Toolchain notes), so remaining WIPs are source-shape problems.

**XAudio** (`Source/lib/xaudio/`, `0x5EDA00–0x5F8ED0`: 139 functions; region "xaudio" in class_map/dashboard, matchable via `--next`) is a prebuilt third-party MP3 lib
from that no-@comp.id group, built with **VC5** (cl 11.00). VC6 can't reproduce its epilogues
(return value loaded before the pops, pops never merged across calls); VC5 does. match.py's
`TOOLCHAINS` table compiles `Source/lib/xaudio/` with `refs/vc5sp3` (override: `VC5_ROOT`);
VC5 SP3 (c2 11.00.7303) is the right one, not RTM: the jump-table filler (`8d 49 00`) and the x87
code differ, and SP3 reproduces the original (2026-12-23). SP3's c2 can loop forever on some x87
bodies: compile experiments with a timeout. Measured 2026-12-09: VC5 kept all
41 VC6-era matches and matched 14 of the 18 bodies VC6 couldn't. Put every xaudio-range
body in that directory (the helpers once in crt/free_crt.cpp and engine-late moved there and
all match under VC5); its remaining WIPs are ordinary source-shape diffs.
For another prebuilt lib, add a TOOLCHAINS row; a per-TU flag need (0x5F91F0 wants /G6)
would also need a flags column there.

VC5 lessons from the XAudio pass (batch 32):
- Per-TU state flips pure scheduling ties: with no data dependence between loads (be32
  byte assembly, 0x5F3A80/0x5F38D0), unrelated earlier `extern` declarations change the load
  order. Fix: put such functions at the top of the TU (the only address-order break there).
- Non-contiguous case runs get separate jump-table entries even with identical code:
  `case 1: case 2: case 3: case 5:` reproduces two entries to one target (0x5F3CE0).
- VC5 never unrolls: unrolled code in the original means unrolled source (0x5F1D20, 0x5F4850).
- Read jump targets before blaming scheduling; several "schedule diffs" were semantics
  (original infinite-loop bugs in 0x5EFC10/0x5F0110 are kept as written).
- Local definition order steers allocation (0x5F34E0); in a function with an `__asm` block,
  local frame-slot order follows the identifier names (0x5F4280).
- Error strings aren't pooled: use distinct `static char[]`; a shared `return -102` after
  the if/else gives the original's cross-jumping (0x5EE570, 0x5EF1F0).
- `(cond ? 2 : 1) * K` gives `setne`/`inc`; write `f * 0.01f` and let VC5 negate constants.

- `match.py --next` skips the band.
- Mark a CRT function you wrote but can't match `LIBRARY_FUNC(0xADDR)`. match.py
  doesn't check it and doesn't count it as WIP.
- The CRT `MATCH_FUNC`s that already exist stay checked.
- Building needs no CRT. The boot build lifts the original's own CRT, and
  match.py never links. A future linked readable exe would link
  `refs/gta2_re_compile_tools/VC98/Lib/LIBC.LIB`.

### CRT identification (`Scripts/crt_ident.py`)

`./venv/bin/python Scripts/crt_ident.py` (3 s; `-v` lists the non-exact entries,
`crt_ident.py 0xADDR` explains one) names every real start in `CRT_LO..CRT_HI` against
the COFF objects of `refs/gta2_re_compile_tools/VC98/Lib` (LIBC.LIB, LIBCMT.LIB,
OLDNAMES.LIB, LIBCP.LIB and the loose *.OBJ such as CHKSTK/FP10) and writes
`data/crt_ident.json` (`{"0xADDR": {symbol, object, status, score, size, parent?, xref?}}`,
names only, never bytes). Library relocation fields are masked on both sides (the exe has no
.reloc). A piece is a primary symbol (external or function-typed) up to the next one; MASM's
static code labels (memcpy's `LeadUp1`, `UnwindUpVec` tables) stay inside. A match may run on
into the same section's next pieces (static helpers the catalog didn't split).

Result 2026-12-16 (563 band starts):

| status | count | meaning |
|---|---:|---|
| exact | 401 | masked bytes identical over the whole function (our later-SP LIBC.LIB body equals the exe's RTM one) |
| near | 7 | instruction-diff ratio >= 0.80, or >= 0.55 when an identified caller's relocation or a neighbouring start names the same object (`__dosmaperr` 0.96, `__setmbcp` 0.99, `__NMSG_WRITE` 0.99, `__heap_init` 0.72, `___sbh_heap_init` 0.94, two 3/10-byte stubs) |
| fragment | 26 | catalog starts inside an identified body (`__input` tails, 87disp entry points, `CallCatchBlock` pieces); 0x600006/0x60000D sit in `_acos`/`_asin` whose real start 0x600004 the catalog lost |
| thunk | 5 | linker import thunks `jmp [IAT]` (WSAStartup, WSACleanup, gethostname, gethostbyname, RtlUnwind) |
| unknown | 124 | see below |

exact + near + fragment + thunk (439) count as **library** in `docs/module_progress.md`
(Scripts/module_report.py) and as the `library` state in MATCHING.md (decomp_dashboard.py);
markers win (the 56 CRT `MATCH_FUNC`s stay matched). This moved 390 unmarked functions
from `left` to `library`. Unknown stays `left`.

Cross-check: of the 205 identified bodies with a relocation that lands on another identified
band function, 204 hit a function carrying that relocation's symbol; the one contradiction is
`__heap_init` (near): our SP calls `___heap_select`, which RTM doesn't have. Identical bodies
are common (`push [esp+4]; call X; pop ecx; ret` fits atoi/unlink/getc/...; memcpy=memmove,
`_ValidateRead`=`_ValidateWrite`, input.c's `_inc`=fgetc), so every covering piece's names are
kept as `alts` and the reported symbol is the one callers' relocations use, else the one whose
own relocations agree.

The unknowns were not MS CRT:
- 101 at 0x5F8EE0-0x5FC5EF: MicroQuill **SmartHeap** (the exe carries "SmartHeap Library" and
  the `MEM_*` error names). The LEGO Island decomp (github.com/isledecomp/isle) links the vendor
  lib unchanged and marks its functions LIBRARY (`LEGO1/library_smartheap.h`); its
  `3rdparty/smartheap/SmartHeap-3.31.img` is the SmartHeap 3.31 for Win32 distribution disk.
  Extracted into `refs/smartheap/img/` (git-ignored; `7z x`), `crt_ident.py` `EXTRA_LIBS` reads
  `MSVC/SHLW32M.LIB` (single-thread static, what an /ML exe links) then `SHLW32MT.LIB`. That
  identifies 71 of the 101 (38 exact, 33 near; heap/syswin32/shmalloc/info/check objects),
  plus the two getters 0x6004B7/0x6004BD. The disk also has SmartHeap's wrapper sources
  (`SOURCE/SHMALLOC.C`, `SHNEW.CPP`, `DEF*.C`).
  The 28 still unknown (best candidates score 0.23-0.76: `shi_New`, `MemPoolFree`,
  `shi_allocVar/Block`, `shi_initPool`, pool lock/mutex code) score the same against the
  single- and multi-thread libs, so they are a **different SmartHeap version** of the pool
  core (the exe is from 1999; 3.31 is ~1997). A 3.3x/4.x lib would probably close them;
  matching them as C isn't worth it. A few (0x5FB919 20 bytes, 0x5FB930) may be catalog
  mis-splits. **Decided 2026-12-16: they count as library** (status `region`: inside
  SmartHeap's band, symbol = best 3.31 candidate). Game code only calls SmartHeap through
  `operator new`, `free`, `calloc` and `malloc` (no `Mem*` API), so a portable build replaces
  the whole band with the host allocator.
- 20 in THIS_COD 0x610000+ (Inflate32 asm, a `jmp [0x774044]` THIS_DAT thunk at 0x61006E).
- 1 tiny CRT stub with no unique name: 0x5FC8EB (`ret`, between `__fpmath` and
  `__cfltcvt_init`), MATCH_FUNC.

With SmartHeap (2026-12-16): exact 439, near 42, region 28, fragment 28, thunk 5, unknown 21
(20 THIS_COD + 0x5FC8EB). Library = exact/near/region/fragment/thunk.

## The loop (one function at a time)

```bash
./venv/bin/python Scripts/match.py --next 20          # small unmarked candidates (fewest calls, smallest first)
./venv/bin/python Scripts/match.py --target 0x461370  # original asm, callees named + sized from the catalog
# write it in Source/<module>/<class>.cpp under WIP_FUNC(0x...)
./venv/bin/python Scripts/match.py Source/gfx/tdrawarea.cpp   # compile that TU, side-by-side diff of every miss
# iterate; when OK -> MATCH_FUNC, then:
./venv/bin/python Scripts/match.py                    # every marked TU: [N/M] MATCH_FUNCs OK, exit 1 if one broke
./venv/bin/python Scripts/decomp_dashboard.py         # refresh MATCHING.md / function_states.json
git commit                                            # one function or one class per commit
```

Picking targets: `--next` is the cold start. After that, grow from what's
matched: the callers and callees of a matched function share its class and
struct, so each match makes the next one cheaper. Methods of one class sit
next to each other in the binary, so walk the addresses around a match.
The lifted C (`Source/lifted/recomp_00XX.c`, `sub_00XXXXXX`) and
`rea decompile` are the readable starting points.

**The number to protect is N in `[N/M]`.** Don't break a `MATCH_FUNC`. The
exception: a shared struct change that breaks one but makes more match, so N
goes up. Say so in the commit message.

## What the check does and doesn't see

- It compares the function's whole `/Gy` COMDAT section against the original,
  for exactly the catalog's size (`data/disasm32_catalog.json`). It ignores VC6's
  trailing `nop` padding to 16 bytes.
- It masks relocated fields: call targets, global addresses, constants, imports. Since 2026-12-23 a match also needs equal
  switch-table targets (289a2d67). The other masked words are checked by `Scripts/check_calls.py`, the arguments by
  `Scripts/check_args.py`; run both after match.py. What is left unchecked, and why a match does not prove the source: "What is not
  a match" at the end of this file.
- A failed compile deletes the stale object, so the run goes red, never stale green.

### Tolerated differences and the rematch list (decided 2026-12-16)
- **No tolerated byte differences** (since 2026-12-23). The one exception, the 3-byte jump-table filler (`8d 49 00` in
  the original, `90 8b ff` from VC5 RTM), went away with VC5 SP3, which writes the original's bytes. Don't add a
  tolerance without a decision recorded here.
- **Lost compiler runs:** on a loaded machine wine can drop a cl.exe run (no obj, no error line; "no symbol with
  suffix" for whole groups of functions). match.py runs those files once more; a second loss still fails.
- **Padding matches count as MATCH, but go on `data/rematch.json`.** A match that
  needs artificial source (large dead-local padding, forced orderings with no
  readable reason) is listed there with what it depends on, so a later
  readability pass can try to replace it with a clean version. A few symbol-id
  pad locals (the SIB-order recipe, "SIB base/index order") are an accepted idiom
  and don't need listing. Anything bigger, like 0x5EC1F0's 1945 locals, does.

## VC6 quirks found here

Read the public gta2_re repository's matching-quirks notes first. It's the same compiler, with
months of patterns (branch order, signedness, inlining budget, x87
scheduling). AoE2-specific findings go below:

- **The original calls `memset`, not the intrinsic.** `/O2` implies `/Oi`, which would
  expand it inline. `Function.hpp` has `#pragma function(memset)`. Add other CRT
  routines there when one shows up as a `call` in the original (measured:
  `sub_461370` → `0x5FE3A0`).
- **A garbage eax means `void`.** If an early-out path leaves whatever was in eax,
  the function returns nothing, and the eax on the main path is a callee's leftover
  (`sub_461370`: memset's dst). A reconstruction that returns 0 there gets an extra `xor eax,eax`.
- **x87 `==` tests only C3** (`fnstsw ax; test ah,40h`), so a NaN compares equal.
  A plain `a == b` in VC6 produces exactly that (`sub_40B600`).
- **EH frames need `/GX` — it's per-TU, not per-function.** `TDrawArea::SetClipBounds_460740`
  has the fs:[0] prologue, EH state var (`0 -> -1` around the ctor) and unwind funclets
  (handler 0x609F3B, FuncInfo 0x644F48, unwindMap0 = free) from `new TClipSpan`. With
  `/O2 /Gy` alone VC6 emits none of it (the function shortens by 54 bytes). Adding `/GX`
  made the frame appear and broke none of the TU's 10 existing matches.
- **The full SP3 VC98 tree (c2.dll 12.00.8447) compiles a TU identically to SP5** here.
  `VC6_ROOT=refs/vc6sp3` gave byte-identical output for every function in draw_area.cpp,
  including the two register-rotation WIPs. Don't spend a recompile on the rich-header
  version unless a near miss has no other explanation.
  Full-repo re-run with `VC6_ROOT=refs/vc6sp3` (2026-12-09, 5376 MATCH / 332 WIP): no WIP
  flipped; one MATCH broke (0x4647C0, +4 bytes) and one WIP grew (0x470EA0). SP5 stays the default.
- **A register-rotation phase can be intrinsic to a function body, not the neighbours.**
  `SetClipBounds_460740` (310/310 bytes) and `FillRect_461490` differ only in which free
  register VC6 picks for argument preloads/first temporaries (e.g. original first temp in
  eax vs ours ecx; FillRect x0 in ebx vs ours ebp). Neither operand order, loop form
  (for/while/do-while/++y), nested ifs, local pointer copies, source order of definitions
  nor `/GX` moves the phase. Compiling the function in an isolated one-function TU gives
  the same miss, so it isn't inherited compiler state from a preceding function either.
  Park it and record the exact register pairs rather than hunting.
- **`push <reloc>` vs `push 0` can be a false diff.** For `SetClipBounds_460740`'s EH
  handler push the original's operand is a relocation and ours is masked, so the diff
  prints `push <reloc>` on the left and `push 0` on the right at offset 0x8; the bytes are
  equal under the mask. Read the mask before believing that line.

### Lessons from the WIP sweep (26 WIPs → MATCH)

- **Read the diff the right way round: left = original, right = ours.** Several WIPs
  had been "fixed" toward the wrong column.
- **A wrong `ret N` or field offset is a signature/layout bug, not codegen.** `41AAC0`
  ends in `ret 0xc`, so it takes three args (it uses one); its list node is
  `{obj, ?, next}` with next at +8. Check `ret N` and the offsets first, every time.
- **`add ecx, OFF` / `lea eax, [ecx+OFF]` then small displacements usually means a
  struct-typed value, not pointer arithmetic.** VC6 folds `(int*)((char*)this + OFF)`
  back into `[ecx+OFF]`. The base register comes from a struct copy:
  - `407CB0`/`407D00`: return a 3-int struct **by value** (hidden return pointer in
    eax, copy via edx/esi → `push esi; mov edx, eax`).
  - `42F0B0`: the four "int" args are one 16-byte struct **passed by value**;
    the body is `rect_12dc = r;`.
- **`mov eax, ecx` at entry + `ret` with eax == this → the function returns `this`.**
  `5D0370`/`595DF0` (vtable written as a literal) are inlined-ctor shapes: declare
  them `S* Init(...)` and `return this;`.
- **`mov eax, ecx; mov ecx, [eax+OFF]; ... call` is a thiscall on a member pointer**,
  not a stdcall free function (`4213D0`, `5B5C50`: `field_1b0->M(buf_924, 0xb0)`).
- **CRT code (≈0x5FE000+) is size-optimized.** `sahf`/`jb`, `push 1; pop eax` and
  `movzx` where /O2 gives `test ah,..`, `mov eax,1` and `xor`+`mov cl` mean
  `#pragma optimize("s", on)` at the top of the TU (`600FB9`, `5FF5E6` = `_mbsinc`).
- **Unsigned compare: `mov eax,K; cmp eax,x; sbb eax,eax; neg eax`** is
  `unsigned x > K`. `xor eax,eax; cmp; setg al` is the signed version (`42F620`).
- **`mov al, 1` vs `mov eax, 1` is the return type** (`bool` vs `int`, `487740`).
  The `class S487740` there also had field_8 at +0xc; real fields catch that.
- **A list walk that starts at `this` = the object is the head node.** `4A6A30`/`487710`:
  `p = this; while (p->next) p = p->next;` gives the original's register pattern and
  tail duplication, and none of the `n = head; do {...}` variants do.
- **Tail-duplicated compares come from an inlined getter**: `52AE20` is
  `int Value() { if (!f24) return 0; return f24->f4; }` +
  `if (Value() < x) return true; return false;`.
- **`push 1` / `push 0` in two arms before one call = two call sites that VC6
  cross-jumped** (`45FD90`). One call with a 0/1 argument gives `setne`.
- **`fld [mem]; fadd [g]` vs `fld [g]; fadd [mem]`: route through a local**
  (`float t = c->f4; t += g; c->f4 = t;`, `544FD0`).
- **A surviving duplicate store + load/inc/store instead of `inc [mem]`** was
  reproduced with a `volatile` field (`4A6930`). Treat it as a working hypothesis.
- **Natural code first.** `423A70`, `411900`, `465BB0`, `4BD5B0`, `5BE970`, `474400`,
  `42AF60`, `461C70` matched once they were rewritten with real fields/arrays and plain
  loops or `&&`. The `int zero = 0;` temporaries, manual strides and odd store orders
  had been chasing register choices that real types produce on their own.
- Experiment loop that stays out of other agents' way: copy `Source/` + `Scripts/` to a
  scratch dir (symlink local reference inputs: `reference/ data/ refs/`), write each variant as its own one-function TU
  in one directory (unique class names), and run match.py on all of them, which is one
  wine start. Keep the scratch path short or batch the TUs: one `cl` command line for
  ~300 files under a long path silently produces no objects.

Still WIP after the sweep: `43A420` (base-pointer stores, not reproduced by inline
ctor/Init/explicit ctor/return &t), `433E50` (dword load then `shr al`), `4238D0`
(explicit `test` after `add`), `4A6A90` (field loaded before the `v == 1` branch),
`460EC0`, `460740`, `461490` (see above).

### Lessons from the hard batches / WIP round 4

- **Variadic prototypes flush pending stack pops.** VC6 never merges an
  `add esp` across a call to a `...` function, so call sprintf/fopen/log
  helpers through fixed-arity typedefs when the original pops several calls at
  once (`462BA0`, `425750`, `4647C0`).
- **Only a register pair differs? Copy the rect as a struct** (`r = *p;`) instead
  of reading fields into scalars (`45EF10`, `460180` Blt tail merge).
- **`extern "C"` callees are non-throwing under `/GX`**: EH-state resets around
  them become immediates and the state isn't bumped (`41BC80`).
- **Cached member pointers cost a register**: re-read `this->field` at each use
  when the original has no callee-saved register for it (`4A5C10`, `460180`).
- **Failed guards `break` to one shared tail** rather than early-`return`
  (`4A0CD0`); success-block-first ordering fixed `472B20`.
- **Big functions must be measured in the real TU.** EH epilogue duplication
  and register choice in `41FAC0`/`41E760` differed in one-function scratch TUs.

### Lessons from batch 6 (phase-5 functions, 1.6–6 KB)

- **Stack slots follow variable lifetimes.** VC6 shares slots between locals whose
  lifetimes don't overlap and orders them by use count, so one shared loop counter vs
  separate counters moves every `[esp+X]` (`5D6B70`). Block-scoped `char buf[500]` per
  branch keeps cross-jumping as short as the original; one function-scope buffer
  merges far more (`5E5CF0`).
- **Switch: `default:` inside the switch, cases in body-address order.** A base call
  after the switch moves the shared null-return block (`545850`). For two switches
  sharing tail-merged case bodies, the outer *and* inner case orders matter (`5C3730`).
- **An empty `case N: break;` is dropped**; give it a statement (`continue;`).
- **Search loops: a `found` flag + `break`**, not `goto` (`5D6B70`).
- **`a % 60` gives `idiv`; `a -= (a/60)*60` gives the multiply-back.** If/else with
  constants beats a ternary when the original branches instead of using `setcc`.
- **Two identical call sites the original keeps separate**: VC6 merges them unless
  something differs. `418930` needed two declared names for one callee (probably two
  identical functions folded by the linker); `4DB890` (WIP) passes a string's address
  as a symbol instead of the literal. Treat both as workarounds to revisit.
- **Late `push ebp`**: a callee-saved register used only inside one block whose only
  exit is its end gets saved late, giving each early return its own epilogue (`5AAD10`).

### Lessons from the WIP sweep after the typing cleanup (batch 12)
- **Constructors and initialisers whose only diff is store order:** VC6 reorders
  stores through `this`, so the source order only steers its scheduler. Search the
  order instead of guessing with `Scripts/hc_order.py SPEC.py`. It compiles hundreds
  of orders per VC6 run and hill-climbs, so a 12-store ctor takes under a minute
  even from a reversed start (5433C0, 53F520). The spec format is in its docstring.
- A ternary feeding one call becomes an if/else with the call in both arms;
  VC6 then tail-merges the shared call the way the original did (4FA930, 4FAA80).
- Re-read a field in the expression instead of caching it in a local: that
  alone fixed an ebx/ebp swap (4C32F0).
- A separate `case N: return x;` ahead of `default:` gives the original's early
  `dec eax`/return block (410710).
- Assigning back to an int parameter (`a3 = a2;`) gives the full-register
  `mov edx,eax` instead of a byte move (5BB000).
- A destructor whose vtable store must come before the EH state=0 store needs a
  compiler-generated vptr store. Under VC6, use a local base class with a vptr;
  keep the raw-store form under MATCHED_NATIVE so the native layout doesn't change (4A2C00).
- A dead condition can pin evaluation order: `if (!x && (t = 0, 1))` keeps
  `t = now - last` ahead of the branch (5DF040). Such a body may only match as
  the first function in its TU.
- Not yet cracked: VC6 hoisting a zero register, `this` in ebx vs ebp, and the
  load order of two loop-invariant values. Each one's WIP comment lists what failed.

### WIP root causes (WIP analysis, details in docs/wip_analysis.md)

All 152 WIPs were bucketed. Register allocation accounts for 88 of them.
Statement scheduling, block layout and constants held in registers make up
most of the rest. These rules were measured, and 10 WIPs matched with them:

- **Callee-saved registers go esi, edi, ebx, ebp, by weight.** Candidates are
  sorted by use count (loop-weighted). Ties go to whichever is **defined
  (assigned) first** in the source; declaration order and first-use order
  don't count. To swap two roles, swap two independent definitions
  (5DD0B0 `x_lo` before `x_hi`, 5DCEF0, 5EB770, 52C740, 437880), or change
  a weight: re-read the field instead of caching a local (403BD0, 5C7AB0),
  or use a temporary instead of a named local (56C560). An original that
  leaves ebx free but uses ebp had an extra candidate that was coalesced
  away.
- **A comparison's left operand is evaluated first.** Flip `a > b` into
  `b < a` to change the evaluation order (56C560). `0 < x` vs `x > 0` also
  moves allocation (574CA0).
- **Local arrays get frame slots in declaration order.** Permute the
  declarations when only the array/struct `[esp+X]` slots are renumbered
  (4FB500; 53D0E0 160→62 diff lines).
- **A constant goes into a register at 3 dword uses or 2 byte uses** in a
  region, compares included; calls don't reset the count. int, pointer and
  float zeros share one register, so changing the type of a zero never
  helps. Change the use count instead (4FB500: +0xD1C = 0 moved before the
  two `= 8` stores).
- **A float constant read from an rdata global may alias a float store**,
  so VC6 won't hoist the load above the store. Write the literal (477AA0).
- **Ruled out:** TU-wide flags (/Oa /Ow /Op /Os /Oy- /G6 /Ob0 /Ob2 /Oi-
  /QIfdiv /Zi; /G5 = default), per-function `#pragma optimize`/`auto_inline`
  across all WIPs (only 477AA0, via aliasing), identifier names, `register`.
- **First step for any WIP:** `Scripts/permute.py <tu> 0xADDR --climb 8
  --pop 60` mutates the body in the real TU (definition order, operand
  order, cached locals, if/else arms) and prints a minimal diff.

#### WIP sweep 2 additions (15 promoted; each rule fixed at least one WIP)
- **Argument order follows locals** (4 WIPs: 583510, 583930, 52BDB0, 52BEA0): when the original
  evaluates call arguments or an inlined accessor (`AtG(i)`) in a different order, move *all* of
  them into locals declared in the original's load order. Partial extraction does not match.
  `int entry = T[idx]; int n = w->field_5e; f(entry, n, &field_70);`
- **Introduce named locals, then try every definition order** (484A30): `int x3 = x2+1; int y3 = y2+1;`
  — only one order matches; it steers the spill schedule. permute.py does not add locals yet.
- **Drop a named copy when the original keeps the value in a scratch reg** (480F50): re-read the
  field everywhere; copies (`ret = id`) then stop propagating into the wrong register.
- **Store-only ctors: write stores in field-offset order** before hc_order (4B6890).
- **Loop entry `cmp n,1; jl`** => write the loop 1-based: `for (i = 1; i <= n; i++) a[i-1]` (45D630).
- **Search-loop layout**: a `static inline` helper returning a found flag with the cursor by
  reference, used as `if (!Find(n)) goto done;`, threads the not-found exit like the original (5D0620).
- **Kept dead compare against 0** (`test al,al; jae` on unsigned): compare to a local `int lo = 0` (4817A0).
- **Two loops swapping spill homes**: one function-scope counter shared by all loops (4817A0).
- **Original reloads a field ours constant-folds**: put the use after a merge, e.g.
  `node = 0; loop { node = f(); break; } if (!node) node = field;` and try both arm orders (483F00).
- **Address of a local equals a param slot**: VC6 reused a dead/enregistered param's home — declare
  a separate local, don't take the param's address (496040; found a real logic bug).
- **Volatile first read** keeps a test+reload pair from being CSE'd (53E790; can misplace a later mov).
- **Compare spelling moves layout**: `x >= 0` vs `x > -1` change loop rotation/spills (5C42D0).
- **`__asm nop` swallows the rest of its line**: put it on its own line (522920).
- **permute.py caveats**: re-check its best variant in the real TU (its score scale differs from
  match.py's line count); `--types`/`--loose` often propose semantics-changing edits; it may move an
  address-taken local's read across the call that fills it — reject those.

### Lessons from batch 33 (app + game module sweep)
- **Frame-slot ties in save functions**: slot order follows use counts; block-scope one of two tied
  locals (a `float fv` declared inside each loop) to lower its count (40BD60).
- **Cross-jumped tails come from structured code**: repeat the same call in each if/else arm and VC6
  tail-merges like the original; goto-based shared tails don't (4090D0). Likewise two arms each doing
  `p = A/B; if (p) f(p);` beat a ternary plus one call (435EB0).
- **Late `push edi` on one path**: put the success block in an inline helper (4159D0, 415A70).
- **Indexed-pointer stores block hoisting**: `int* p = &field_08; p[0..4] = -1;` keeps a later field
  load below them (41EB60). Conversely `arr[field] = x` forces a reload of `field` for a later
  `arr2[field]`; a constant index lets VC6 fold it (42E730).
- **Read a field into a local after a call** to reproduce the original's reload (416AC0).
- **EH ctors**: callees must have C++ linkage (`extern "C"` dropped 40CAF0's frame); load-ctor dtors match
  with a local base class with a virtual method, so the compiler stores the vptr itself.
- **Equal-pointer compares follow source order**: `int p = Find(); if (Get() == p)` (4206A0).
- **`t = a ? a : b`** gives `mov ecx,[a]; test; mov edi,ecx; jne`; `t = a; if (!t) t = b;` doesn't (436240).
- **Increment-before-store copy loops**: `while ((c = s[i]) != ',') { i++; buf[n++] = c; }` (42E120).
- **Loop rotation**: `int cur = n; while (cur > lim) { cur = f(); ... }` tests `n` on entry, `cur` at the bottom (42D020).
- Comm-object row loops to 0x6D98/0x2EF8 are `unsigned i <= 501` (502 rows).

### Structure lessons (S6: TU-local views -> owner headers)
- Folding a method onto its real class didn't change VC6 output in any of 456 folds: adding the decl to a
  header class (with or without vptr), returning `Owner*`, replacing a Td cast with a direct non-inline call,
  same-width char*/int param swaps, moving an inline helper into the header. /O2 inlines only `inline`.
- Cheapest big win: promote a whole TU-local class into its owner header, with its by-value deps
  (structs, typedefs, inline helpers); forward-declare pointer-only types.
- function_map `class` is unreliable for shared base slots (0x409CC0 sits in 34 vtables): take the slot
  class with the greatest anchor <= the address; if that isn't the file's class, don't guess.
- Method-only views are always safe to fold; views with fields only when all their methods are MATCH
  (the byte check then catches offset mismatches).
- Address-named ctor/dtor views (`T_xxx`) stay: match.py needs the address in the name.

### Lessons from batch 34 (small/medium bodies, all modules)
- **/Od stack slots are ordered by a hash of the local names**, not declaration order (same bucket = decl
  order). Bucket order, lowest address first: o n m l k j i h g f e d c b a p (e.g. `len` sorts with k,
  `total` with g, `scale`/`idx` with p). Fixed every /Od body in 0x58F260-0x5919A5. Probe that prints slot
  offsets via /FAs: scratchpad b34_j5/probe/run.sh (copy it into Scripts/ if it proves generally useful).
  Under `#pragma optimize("", off)` strlen still inlines unless `#pragma function(strlen)`.
- **Cross-jumped tails**: repeat the whole call (or `X(); return 1;`) in every arm; a ternary argument
  compiles to setne and a local selector doesn't merge (4DA260, 4F1390, 4E8A70, 447D10, 52F210).
- **Partial prologue** (early return before the pushes): put the main body in a `static inline` helper (4CE6E0).
- **Loop-head duplication**: `while (1) { ...; if (more) continue; return 1; }` avoids it where for/do/goto don't.
- Record-pointer locals (`S* r = &arr[i]`, `T* m = arr[i]`) move the strength-reduction anchor / load order.
- Param widths from the push: raw `mov ax,[..]; push eax` = callee takes `short`; movsx first = `int`;
  a byte local pushed with a dword mov = `char`.
- Copy a param into a local to free its home slot for spills (446CA0); declare locals at function scope
  ahead of an `if` when ours lands them in dead param homes (5C7220, 59DB40 with a `new` temporary).
- `int r = 0; if (p) r = p->f(); return r;` gives xor-before-test + tail jmp; `result = 1` in the last block
  (not `return 1`) gives the stack-slot reload of a function-scope result (5DA620).
- `memcpy(dst, s, strlen(s)+1)` keeps src in esi where strcpy doesn't (4CE5B0). MAKELONG needs
  `(unsigned short)w | ((unsigned)(unsigned short)h << 16)`.
- A real C++ ctor + class `operator new` keeps duplicate ctor stores an inline helper loses (46FC10 family).
- `delete p` on children with virtual dtors gives `push 1; call [vptr]`. `__declspec(nothrow)` on a member's
  dtor drops its EH state in the owner's dtor (56E4F0).
- Switch HRESULT mappers: cases in body-address order, `default:` before `case 0:`.
- A function that never touches ecx can still be thiscall: its scratch-register choice gives it away (51F8B0).

## Lessons from batches 35-37

- Magic constant `0xAE147AE1` is division by **-100**.
- A 1-based loop (`p` instead of `i + 1`) gives the original's byte-offset strength reduction (5C1A50).
- Index record arrays directly (`conds[q][k].f`, or the full cast on every use) with no cached record/type
  locals: fixes the pointer anchor and argument load order (5C1C30, 526160).
- Nested `if` filters instead of `continue` put the spilled-`this` reload at the join (5D9F20).
- Screen ctors: `int dd = g_6645c4->field_6c;` before `M_4B9B60` fixes the eax/ecx rotation
  (4EAB30, 4EA260, 4F25D0, 4E91A0, 51D140, 51BB40).
- Load ctors: function-scope locals reuse dead param homes; block-scoped dummies share an enregistered
  param's home; mixing both reproduced 526FD0 / 5CFFB0.
- `x = (x != 3) ? 3 : 0` on a char gives `cmp; sete; dec; and 3`; `x == 3 ? 0 : 3` gives `sub/neg/sbb` (50A3E0).
- Duplicating a block in two arms (no goto) reproduces a partial tail merge (4EDD40). The reverse is open:
  SP5 merges identical arms the original keeps apart (4F1F50, 51A120, 5199A0 still WIP).
- Don't add `#pragma intrinsic/function(strcpy)`: it flips later functions in the TU to call vs inline;
  /O2 already inlines it.
- `atoi(...) - 1` in a local, then `+ sel`, gives dec/add instead of lea (4EA870).
- Trailing zero-store order can be brute-forced (120 perms found 4D3F90).
- Ctor view class names must end in `_ADDR` (`Trig_5BEF80`), or match.py won't find them.

## Lessons from batch 38 (big bodies)

- Near a match, `match.py -v` marks every relocated line and trailing jump/index tables with `!` even when the
  masked bytes agree. Count real misses instead: `match.read_coff` + `match.original`, then
  `[o for o in range(size) if o not in mask and orig[o] != ours[o]]`.
- Big switches transcribe ~1:1: cases in body-address order, plain `return` per case; VC6 rebuilds the
  cross-jumps, duplicated epilogues and index table itself (5B5D00, 44 cases).
- Long registration bodies can be generated from the asm (5575D0, 10 KB, first compile).
- A `nop` after an empty `if` in the original is `__asm nop` (also forces the ebp frame).
- Spilled loop locals land in dead param homes in an order set by the outer loop variable's scope:
  block-scoped `{ for (int pl = ...) }` reproduced it, a function-scope `i` didn't.
- A load common to both arms, hoisted between cmp and jcc, comes from writing it in both arms.
- Inner loops over `list->items/count`: cache `items` and `n` in locals, re-read `items[k]` at each use.
- Local declaration order can change register roles (511830; permute.py found it).

## Lessons from batch 39 (big bodies)

- **Keeping identical exits apart** (the SP5 tail-merge problem from batches 35-37): give each failure exit
  its own label, `goto fail_N;`, with all the labels stacked before the closing brace. One shared label
  merges again; exits the original does merge (inside loops) stay plain `return` (5CA7E0).
  **Not general:** it failed for 51A2E0 (two inline `return 0` epilogues) and for 5633D0's switch tails;
  the tail-merge problem is still open there.
- Compute call-bearing arguments into locals first (`x = M_5C07A0() - 0x69; y = ...;`) for the original's
  call order; an argument local (`x = (int)g_6645c4->field_68;`) fixed an ecx/edx rotation.
- Read array sizes off the stack frame: the tab list is `[10]` though the code checks `< 9`; `char spec[260]`.
- `while (1) { if (n >= 100) break; ...; if (findnext(...) != -1) continue; break; }` reproduces the
  original's findnext loop and size.
- Small init blocks stored one by one need explicit statements; a loop compiles to `rep stosd`.
- One local reused for disjoint roles (outer loop variable, `me`, `any`) got closest to the original's
  stack-slot sharing.
- 44F1D0 / 5CA7E0 are full-size WIPs whose diffs are scratch-register / slot choices only (notes in source).

## Lessons from batch 40 (big bodies)

- A remainder done as `shl 4 / sub / neg / lea [x+r*4]` is `secs -= mins * 60`, not `%` (which gives `idiv`):
  took 4D0D60 from 733 diff lines to MATCH.
- Where memset/strcmp/strlen/strcat compile as calls in a TU, a local `#pragma intrinsic(...)` before the body
  and `#pragma function(...)` after it gives the inline form. Always restore with `#pragma function`, or later
  functions in the TU flip (batch 36). `rep stosd` with `lea edi` last = the memset intrinsic; `lea edi` first =
  a plain loop.
- One wrong `char` buffer size (36 vs 52) shifts every stack offset: read sizes off the frame.
- `out[0] = 0;` before `len = strlen(buf);` gives the immediate store; after it, VC6 stores the zero `al`.
- `for (j = 0, o = 0; ...)` fixed the order of two register zeroings; `itoa(f(), buf, 10)` pushes constants
  before the call, while the original computes `v = f();` first.
- EH ctors: a zero store before the vptr store is a mem-initializer; the same field assigned in the body lands
  after the vptr (571B70). Grouping trailing mem-init fields into a small member struct with an inline ctor
  moved the EH-state store to the original's slot. Repeated stores through an inline sub-object
  (`pos_4.Set(0,0,0)`) keep the original's shared pointer register.
- Open: SP5 cross-jumps repeated switch-case tails (Clamp+Decay) further than the original, even hoisting a
  constant push to lengthen the shared tail (5633D0).

## Lessons from batch 41 (big bodies)

- Long repetitive switches/registration runs: generate from the asm (push-tracing script + a small macro);
  56CBD0 (49 cases) and 452CE0's 44 placement steps compiled right first time.
- Tail merging, more pieces: of several identical tails VC6 keeps the full copy in the **last** one in source
  order, so reorder arms to put the original's surviving copy last. `if (code == 0 && ...) {} if (code == 1 &&
  ...) {}` keeps two tails apart where `else if` merges them. Cross-jumped switch stubs after the epilogue:
  `default: icon = -1; break;` then one `if (icon == -1)` exit, the case owning the shared store first.
- A whole-function constant register (edi = 1) can be lost to one unrelated block: delete top-level blocks one
  at a time to find it (4F6C50, 198 -> 40 lines, then MATCH).
- A constant-index reload the original repeats (`heap[1]`) comes from an inline helper taking the index.
- An inline accessor (`p->Tree()->M(id)`) gives `mov eax,[eax+off]; mov ecx,eax` and the original's call
  tails where direct field access gives `mov ecx,[..]`.
- `if (head_81c == 0) return 0; for (a = head_81c; a; ...)` keeps the loop-entry test; testing a local drops it.
- `(float)sqrt(x) < r` gives `fcomp dword [r]`; the double compare gives `fld r; fcompp`.
- Writing two-int pairs x-first in source gives the original's y-first order.
- `refs/vc6sp3` compiled C_tpnl_obj.cpp byte-identically: remaining diffs there are not a compiler-version effect.
- Set aside for a dedicated pass: 0x48F990 and 0x488930 (path following: EH + x87 + ~200 calls).

## Lessons from batch 42 (big bodies)

- **Inline budget:** in a very large function VC6 stops inlining once there are many small `static inline`
  helpers (list AddUnique/Grow became calls, 330 B short). `#define` accessors restored full inlining (579AF0).
  Try this on big WIPs that come out short.
- Source order of switch cases need not be body-address order: moving case 0x88 above 0x201 fixed a register
  rotation without changing the layout.
- `int a = f(); int b = g(); cnt = a + b;` gives the original call order and frees a register;
  `hr = f(...); g(hr, "str")` stops the literal being pushed before the call.
- `if (A < 4 && (c != 'C' || !q[0x10])) return 0;` shares one return-0 epilogue; two separate returns don't.
- Dead stores into a stack struct (copied whole, then partly overwritten) mean a real struct copy; scalars let
  VC6 drop it and shrink the frame.
- A whole-function zero register can come from where a loop counter is initialised: `i = 0;` early, before the
  `if` preceding the loop (4E4CE0). Deleting cases one at a time finds what loses it (5C56B0, as 4F6C50).
- Layout A, POST, B: put POST inside the then-arm under a label, the else-arm ends in `goto post;`. A shared
  tail jumped into mid-case: an out-of-line `goto special;` block followed by `goto common;`.
- Address-taken locals land in dead param homes only when declared in the innermost block.
- `if (show) {...} else {...}` with a call taking `show` in both arms gives `push 0` in the else arm; the
  original's `push esi` in both comes from one call after the if/else.
- Pass a `char` field as `(unsigned char)` for `xor/mov al` instead of `movsx`; a double-returning virtual
  compared as `(float)obj->Get() == 0.0f` gives `fcomp dword`.
- Loops bounded by a strength-reduced address (`cmp edi,0x1f9`): loop over `i`, coordinate `i*K + base`,
  `[i + 1]` for 1-based player indexing; rebuilds the two stack induction slots.
- Cross-switch merges: whole duplicate case bodies merge fine under SP5; a partial merge into an earlier
  `call + epilogue` tail did not reproduce (4DE050).
- Not attempted, notes in the b42 report: 0x568DA0 (two guarded function-local statics, EH, Vector3 returns).

## Lessons from batch 43 (big bodies)

- **Breaking SP5 tail merging (works):** declare a second name for a callee that identical arms both call
  (e.g. `Show_4AD680` for 0x4AD680) and use it in one arm. Call targets are masked, so the bytes don't change,
  but SP5 no longer sees identical arms. 0x517440 went from 249 diff instructions to 4. Try it on the open
  merge WIPs (4F1F50, 51A120, 5199A0, 51A2E0, 5633D0). The reverse (original merges, we don't: 5064B0) is open.
- SP5 folds `a*0.25f + a` into `a*1.25f` however it is spelled; only a static inline helper with a local keeps
  three FP ops. With an extern constant it factors to `a*(g+1)`.
- A copied parameter (`int c = key;`) is copy-propagated and counts as uses of `key`; modify `key` in place to
  give that segment its own register (4DCBF0).
- Small sparse compare sets (Alt+'t'/digit, Esc/F1) were switches in the source.
- Notify switches: every "go to base" exit is one `goto dflt;` with `dflt: return Base(n, t);` after the final
  `return 2;`; explicit empty cases (`case 15: case 24: return 1;`) keep their own jump-table entries.
- `else if (A) goto L; else if (B) { L: ... }` keeps an `A || B` body inline where VC6 moved it to the end.
- Guard bit + `atexit` = function-local `static Obj s;` (inline ctor, empty dtor), declared at first use.
- A value kept on the x87 stack and popped at scope end (`fld st0 ... fstp st(0)`) is a `double` local;
  `x1 = x2 = expr;` gives fst/fstp pairs; `arr += (float)q` gives `fld st(0); fadd [mem]`.
- SIB order `[ecx+eax]` vs `[eax+ecx]` for `g->arr[f()]`: an inline helper `int me = f(); return arr[me];`.
- `(unsigned char)V()` into an `int` gives `and eax,0xff; mov edx,eax`; `int v = (unsigned short)f();` places
  the store after the mask.
- Clearing 16 bytes: a `for` loop gives four dword stores; memset gives lea + stores; explicit stores create a
  function-wide zero register.
- `char buf[0x1001] = "";` declared after the `vtbl = ...;` assignment keeps the vptr store first.
- Store order of byte copies from a struct follows the source order of the loads.

## Lessons from batch 44 (WIP sweep)

- **Check call targets before fighting a diff.** match.py masks relocations, so a wrong callee passes the byte
  check. 0x5633D0 called Decay where the original calls 0x473820 (FillRectAt), and the wrong callee caused the
  "extra" tail merges. Compare the call targets in order against the original's.
- The callee-alias trick promoted 0x4F1F50 (339 byte misses -> 0): a local `struct Alias_4F1F50` gives second
  names to five callees, used in one copy of each identical tail. It also kept 0x51A120's fopen arms apart
  (alias `Open_5FCE01`). It only works when the tail ends in a call: identical constant-store tails
  (`mode = 3`) can't be split, and a `return x;` there is constant-folded (5199A0).
- A whole case identical to one in another switch that the original jumps into: `case N: goto other_label;`
  reproduces the jump-table target (5633D0).
- One-register rotations: read a loaded field into a local before storing it (`snd = g->field_90;
  field_c84 = snd;`, 4CFC10); move trailing increments into the `for` header (`units++, field_834++`, 517440).

## Call-target check (Scripts/check_calls.py)

match.py masks relocations, so a MATCH_FUNC that calls the wrong function or reads the wrong global still
passes it. (Wave 12: the script now also compares the words whose symbol has no address in its name, by content, import name or one
address per symbol: 1c155611, 00f20ab8.) `./venv/bin/python Scripts/check_calls.py` (after match.py) resolves every relocation whose target
symbol carries an address in its name and compares it with the original: REL32 call/jmp targets (a `jmp`
thunk in between is accepted) and DIR32 absolutes (original dword == name address + addend). It exits 1 on a
MATCH mismatch; `--wip` adds WIPs (offsets that drifted are skipped). Run it before every commit, like match.py.

Its first run found 9 real wrong callees in MATCH functions (all byte-exact): 0x4266B0 (set +0x14 instead of
+0x28), 0x51FF10 (Play_520A80 for Play_520C90), 0x4A76D0, 0x5C09E0, 0x497C80, 0x5BC3A0 (atol for atoi), and a
swapped float-operand load in 0x5CE560 -- since fixed. Reviewed exceptions go in its `KNOWN` dict with a reason.

Naming rules it relies on:
- A symbol that stands for an original function/global carries **that** address: `g_6645c4`, not a name
  after the function that uses it. Local helpers named after their caller (`Log_40B060` used in 0x40B060) and
  ctors/dtors of a class with several marked bodies must stand for one address everywhere (skipped before wave 12).
- Callee aliases (the batch 43 trick) keep the real address plus a suffix: `M_548550_alias`, not `M_548551`.
- Calls whose order VC6 decides (two side-effect-free calls in one sum) can come out swapped; check that the
  swap cannot change behaviour before adding them to `KNOWN`.

## Lessons from batch 45 (big bodies)

5 of 15 matched (44D7E0, 4CB4A0, 4CEDF0, 528BB0, 5815E0); the other 10 are full- or near-full-size WIPs
with notes in the source.
- **Reverse tail merges were the main blocker** (404850, 541A80, 543560). Our guess that SP5 always keeps
  the last copy was wrong: `Scripts/c2/jumps.sh` on 0x404850 shows cross-jumping keeping the *earlier* copy,
  and the tails the original shares are single goto targets in our source, so cross-jumping never sees them;
  their placement is block layout. See docs/c2_tools.md before trying source variants.
- Diff size counts COMDAT jump tables: compare block lengths between `ret`s before judging a big switch.
- Per-case `{}` blocks with their own locals reproduce the original's shared stack slots (570BF0: frame
  0x234 -> 0x22c).
- Loop shape: `if (n < cnt) { while (n < cnt) { if (!Pop()) break; if (ok) {...} } }` instead of
  `do/continue`, `if (a && b) {...}` instead of `if (!a) continue;`, and `&heads[k]` instead of a
  hand-advanced pointer took 4CB4A0 from 181 diff instructions to MATCH.
- Short locals: one VC6 keeps in a register spills to its home slot with dword moves; one that never gets
  a register uses word stores. `int len` used as `(short)len` gives the same bytes (4CEDF0).
- A `null` test after a dereference is `delete`'s own check: use a real `delete` (4CEDF0).
- Read buffer sizes off the frame (`char buf[260]`, not 256; 44D7E0). Three adjacent pointer zeroes via
  `lea; xor ecx,ecx; mov [eax],ecx x3` come from `for (i = 0; i < 3; i++) a[i] = 0;`.
- `cmp n,4; mov eax,4; jle` is `if (n > 4) r = 8 - n; else r = 4 - n;`.
- `if (A || (B && C && D)) x = 8; else x = 0xb;` block order came from
  `if (A) goto eight; if (!B || !C || !D) x = 0xb; else eight: x = 8;`.
- Blocking jump threading: repeat the memory read (`o->f8->f16`) in each compare instead of caching it,
  so VC6 can't see the value and keeps the original's fall-through.
- A float passed in an int-declared parameter needs a float-typed callee alias, else VC6 converts it.
- A variadic debug hook called as `push this` cdecl is a variadic member function (implicitly `__cdecl`).
- permute.py's line-diff score rewards alignment shifts on large bodies; check candidates by byte misses.

## Lessons from batch 47 (big bodies)

4 matched (46ECF0, 46FC10, 592110, 5B2F20); 9 full-size WIPs, the closest: 56E5E0 (2 B, `lea` vs
`add ecx,0x20` in an inlined Grow), 447E00 (one preheader instruction scheduled differently), 4701F0
(one x87 square: `fld st(0); fmulp` vs `fmul [mem]`, same open pattern as 46B270/5EAF70).
- Catalog sizes keep lying on big bodies: 4480F0 was the middle of the 0x447E00 EH ctor (2880 B), 5B2F20
  was 3734 B not 2106, 4701F0 2825 B not 2173. Check before writing.
- Switches generated from the jump-table decode in body-address order matched first compile (5B2F20).
- An inline `Zero()` on a member called from the ctor keeps duplicate ctor stores in the original order.
- EH ctor member zeroing: arrays with the dtor's exact sizes, each cleared by a `for` loop, reproduce the
  `lea`/`[eax+4]` pattern and alternating zero registers. A field stored before the vptr is a mem-init.
- `fdiv dword [const]` in the original means an extern const divisor; a literal becomes `fmul [1/x]`.
  Comparing with the rdata global instead of a literal can change scheduling too.
- Reusing one count local (`n = count; ...; n = count;`) fixed a scratch-register rotation.
- `Vector3 v; v = a * s;` gives the original's temp + copy; `Vector3 v = a * s;` builds in place.
- `case 3:` plus an identical separate `default:` gives the dead `dec eax; jmp`; `case 0` plus one gives
  the leading `sub eax,0`.
- Writing `world_8c->` member expressions repeatedly can reproduce a `mov edi,ecx` copy a named local loses
  to coalescing. Definition order of spilled sprintf-argument locals matters (brute-force the orders).
- C2 tools, second trial: ralog pins the gap (a CSE temp coloured before `this`; a missing round-robin pick
  located) but its lack of variable names makes it hard to act on. sched.sh skips ctors (`??0` filter).

## Lessons from the range agents (waves 2-4, 2026-12-15)

Process
- Adding ANY member declaration to a shared class header can flip a MATCH in another TU that includes it
  (VC6 per-TU state): two non-virtual decls in `C_vt62C1E0.hpp` broke 0x556D50 in `C_cluster_456360.cpp`.
  Run match.py on every includer. (The 0x556D50 case is now understood and padded; see the next section.)
- TU position matters beyond EH states: 0x54FED0 gets its shared EH epilogue only after 0x54FD40..0x54FDB0;
  0x548BC0's arms match only after 0x548870; 0x47FE40's `height * width` operand order is exact only as the
  first function in its TU. Keep functions in their owning TU in address order.
- Decode switch jump tables before blaming registers: 0x537F70 was missing `case 136`; 0x54CAB0's inner
  switches were mapped to the wrong states.
- check_calls does not check vtable slot offsets (a view had `Done_360` at +0x364 and passed everything). check_args.py finds one only if the
  slot's argument size or int/float differs.
- Check `push` immediates for swapped arguments (a swapped `calloc(0xC,1)` hid in 0x41A760's layout diff),
  and check `[esp+X]` against push depth: a "reload from the arg slot" diff was the wrong argument (0x5E3D90).
- To iterate on a body whose catalog size is wrong, put a private `data/size_overrides.json` in the scratch dir.
- Never use `volatile` to force codegen in a promoted body; it is only a WIP stand-in.

Loops
- VC6 rotates for/while(cond)/do/goto loops. `while (1) { ...; if (!c) break; ... }` (or `...; if (more)
  continue; return x;`) keeps a single top test (0x4A6A50, 0x4B4400, 0x5BC8A0); an end-marker read loop
  wants `return`, not `break` (0x4057F0).
- `for` wrapped in `if (n > 0)` loads n into a register; a plain `for (i = 0; i < n; i++)` keeps the
  in-memory compare (0x534FB0/0x535020).
- Box loops with a speculative next-row load: `for (p = &rows[y0][x0], j = y0; j <= y1; j++,
  p = &rows[j][x0]) for (i = x0; i <= x1; i++, p++)` (0x4C2790, 0x4C26C0, 0x4CB0E0).
- Index small record arrays (`m->cost[k].flag`) to get the strength-reduced pointer at the tested field.
- VC6 folds a loop variable to a constant inside `if (j == 6)`; writing `[j-1]`/`[j]` there reproduces an
  extra pointer (0x4D2900). `while (d > 3) d -= 3;` gives closed-form `q*4 - q` (0x4C0910).
- One plain zeroing loop over two arrays gives `rep stosd` with no stosb tail; memset adds the tail (0x5E1F30).
  Single-array clears of <=5 elements unroll with a fresh zero register.

Tails, cross-jumps, block layout
- Short (<=20 byte) tails duplicated with different registers are dupB copies of one exit: write `break`
  to the shared tail (0x584AC0, 0x4B6560).
- Tails the original does NOT merge: give each its own block-scoped buffer (0x4990E0); two identical case
  bodies on a dec-chain switch were two source bodies VC6 merged (0x4999B0).
- An explicit `continue` after the call in the else arm moves a shared tail into the later block (0x497620).
- A goto into an if arm reproduces a fall-off block shared by two branches (0x536730).
- Entry pushes with a shared epilogue: duplicate the final tail + `return;` per arm, else VC6 shrink-wraps
  the pushes (0x5D9410). An early `f(); return;` can force an early callee-saved save (0x4B4030).
- In unit-action Update bodies the inner status-switch case order (body-address order, `break` in every
  arm) is the main block-layout lever (0x5409A0, 0x542E00).
- Hoist a shared global load above a test by giving the condition its own early-return exit (0x5C7840).

Registers and locals
- Reading a member directly instead of caching it in a local fixes many eax/ecx swaps (0x53DAC0, 0x5A9780,
  0x4C9C30); the reverse also holds, so try both. After a memcpy through void* the original re-reads (0x436E70).
- Call arguments put in locals in the original's load order fix register roles downstream (0x5C73C0,
  0x51C320). One-use named locals (`int t = v; Contains(t);`) steer round-robin picks; count them with
  `ralog.sh -l`.
- Inline wrappers/getters fix rotations: owner method (`world->Make(...)`, 0x47F030), world getter
  (0x419B20), field getter for fld/fstp vs mov (`static inline float LenP(P* p)`, 0x4A7CC0), float setters
  (`Set(g, o->x, o->y, o->z)`), cross-link setters (0x505C60), null-checked count helper (0x52E420 family).
- `short v = p ? p->f : -1;` shares the -1 register; `x = !(v & 1) ? 1 : a4;` gives `mov eax,1; je;
  mov eax,a4` while if/assign hoists x into a callee-saved register.
- Address-taken locals: at function scope VC6 reloads pointer fields after storing through them, at block
  scope it doesn't (0x5D03F0); function-scope out-params stop dead-param-home reuse; a frame 4 bytes short
  can be two locals the source shared (0x5E4E80). Reassigning a dead param (`fa = ...`) reproduces its reuse
  as a local (0x534C10).
- A callee-saved register left un-restored after an inner block: look for `outer = Add(...)` (0x497620).
- A zero-initialising ctor on a local struct gives immediate `mov [esp+x],0` stores (0x52D630).

Return types and signatures
- Returning a null pointer param on an early path: `return (int)a1;` (0x593D30). A scratch-register miss at
  the end of a "void" function can mean it returns the last call's result (0x5E2760). `and reg,0x80` means
  an `unsigned char` return (0x416E20). `test; ja/jbe` on flag masks is an unsigned `> 0` compare (0x4A7140).
- A float passed through a param declared `int` gives store-to-home-then-push (0x534E10).

x87
- A value kept on the x87 stack across non-destructive uses is a `double` local (0x49CEE0, 0x4A70C0).
- Float literals instead of rdata float globals fix scheduling (0x477AA0); `x*c + c` with the same constant
  folds to `(x+1)*c`, so use a literal for one and the global for the other.
- Dot products: brute-force the 48 term/operand orders (0x5CFDF0). Footprint bounds: re-read `field_08` in
  each expression and use int locals (0x52DD40). `(int)ceil((double)a/b)` through a static inline with an int
  parameter gives the fild-from-spill shape. Keep `rand()*t*c1*c2 + t` unfactored via a named float.

Ctors and EH
- Ctor stores all before the vptr: mem-init list, inline member ctors for embedded vectors, and
  `__declspec(novtable)` on a split base sharing the vtable (0x411D20). Inline-ctor sub-objects reschedule
  stores (0x52CD90).
- An EH frame with no state stores: a dead call (`if (0) f();`) in an inline helper used in the mem-init
  list (0x4108D0). **Corrected in wave 12 (8a807558):** a list ctor with an initial size, `if (n > 0) { data = new int[n]; cap = n; }` and n = 0.
- `__forceinline` is refused above the inline budget (>=1000); nest forced helpers to get the nested budget.

Pragmas
- `#pragma function(strcmp)` affects every later function in the TU; pair intrinsic/function locally.
  Per-function `#pragma optimize("s",on)` stops loop rotation but changes tails; don't use it.

## 0x556D50 and the C1 symbol counter (S7 phase C3)

- The knob is the C1 symbol number. C1 numbers every name (declaration, member, enumerator, label,
  string literal) in a TU with one counter; `_p$4254` and `$L4273` in a listing show it. One more
  declaration anywhere above the function, in the .cpp or in any included header, adds 1 to every number
  in the body. Adding one at the end of the file changes nothing.
- 0x556D50's only diff when broken: the two spill reloads at the end of its first loop body
  (`mov ebx,[table]` / `mov esi,[i]`, +0x2FD) swap. They have equal scheduler priority, so their IL order
  decides, and that order follows the live-range order, which C2 takes from the symbol numbers. ralog
  shows the same colour decisions with the neighbour lists reordered.
- The result is exactly 64-periodic in the number of names declared above the function: 192 shifts of a
  one-function TU repeat `XOOOOXXXOOOOXXXOOOOOOOOOOOOXXXXXXXXXXXXXXXXXOOXOOOOXXOOOOXXXXXXX` (O = match).
  Hoisting locals, swapping `int i; int val;`, `int* table`, a second loop counter, and moving the globals
  next to the function all gave the same pattern, only rotated. No source shape is robust, and neither is
  a separate TU, because the function needs the class headers.
- Fix: `enum SymPad_556D50` right before the function. It costs enumerators + 1 numbers and puts local `a`
  at number mod 64 == 34. 33..44 is the longest O run (12), so the function now survives up to 10 more
  names above it (5+5 dummy members in `C_vt62C1E0.hpp` / `C_cluster_40F0C0.hpp`, 3+3+3 with
  `C_vt622368.hpp`: OK; +11: FAIL) but not a removal. If it flips, read `a`'s number and resize the enum:
  `Scripts/c2/ralog.sh Source/sim/C_cluster_456360.cpp 0x556D50 >/dev/null;
  awk '/@D .*_a\$/{a=$NF} /^@F .*sub_556D50/{print a; exit}' build/c2/out/ralog/last.log`
  gives `_a$N`. Add `(34 - N) mod 64` enumerators, or remove `(N - 34) mod 64` if that is smaller.
- Any "only matches in this TU" body may share the knob. To test, prepend k dummy declarations to a
  one-function copy of the TU and scan k = 0..63 (about 0.4 s per compile). A pattern that repeats with
  period 64 means symbol numbers, and a pad is the fix.

## Lessons from wave 5 (WIP sweep, 2026-12-15)

- VC6 substitutes a single-use local into its only use, which can sink a computation into one branch arm; if the original computes it before the branch, give the local a second use (CSE keeps the code identical). Replaced the volatile stand-ins in 0x5C7E60/0x5C81F0.
- Keeping a local in a dead parameter's slot: reuse the param (`bf = 0; ... int& n = bf;`) (0x5D3320, partial).
- A list pointer local (`T629C5CList* l = &list_x;`, declared first at function scope) flips SIB base/index order and register roles (0x5836B0, 0x581F10, 0x57B420); declared just before the loop it does not.
- A loop bound read through an inline helper taking a pointer stops VC6 hoisting the bound load above a store to another member (0x582250).
- Two selects on the same condition get jump-threaded when they share a local; re-read the field in each condition (0x583DD0).
- Grow: `nc = cap + 32; if (nc <= n) nc = n;` gives `lea; cmp; jg; mov`; the ternary gives `add; mov`.
- Check `ret N` of virtual-slot callees: 0x586000 called slot +0x90 with 2 args where it takes 3 (logic bug).
- Frames >0x80 with many equal-density locals: slot order is a quicksort over creation order (= order of each local's first non-address use). Take the permutation P from our build (list -> frame) and apply its inverse to the original's frame order to get the source order; matched 0x4788C0 on the first rebuild. Size char buffers to the original slot (`name[120]`).
- A getter called with ecx already loaded may be a thiscall on that object, which shifts the round-robin cursor (0x437B50).
- A separate ebp "shift" register driving the loop test is VC6 strength-reducing `(p-1)*2`: write the loop on p (0x43A1F0).
- Check every cmp operand against the variable it should test: the original 0x4C09F0 compares x1 where y1 was meant (an original bug we must reproduce).
- A store from a register known to hold a constant (e.g. the zero left after `while (p)`) was a literal in the source; that constant is the hidden extra register candidate behind an ebx/ebp shift (0x4BD5F0).
- Store through a field pointer local (`int* q = &r->f; *q = v;`) as an alias barrier when VC6 hoists a store above loads of the same record (0x4CA390).
- One local for a cell address used by both a call and an assignment; chained `a = b = 0` as separate stores in field order (0x4C3DB0).
- Default case aimed at the wrong exit copy: choose break vs return per exit; brute-force the combinations (32 for 5 exits fixed 0x403250).
- Repeated read loops with different slot layouts: declare each loop's locals block-scoped inside the loop (0x40B7D0).
- Explicit vptr store scheduled late in a view: give the view a dummy virtual method so the vptr store is emitted at entry (0x411F80).
- "Own EH epilogue only as first function in the TU" held again (0x402D50, new one-function TU). Conversely 0x5431C0 needs a predecessor: an empty class dtor (ICF-folded by the linker, no own address) placed before it fixes it.
- Cross-jumped-away arms still make round-robin picks: reorder the arm in source to shift eax/edx (0x54CAB0).
- `return 0` on one arm instead of `break` stops SP5 cross-jumping identical tails (0x548BC0).
- Nested `if (a) { if (o) {...} fail; } fail;` puts the early-guard fail arms at the end (0x541440).
- Dead-param-home sharing follows source live ranges: move the last read of a param (`q = arg->...`) after a local's definition so that local can't take the param's home (0x47A930).
- An address-taken temp the original keeps in an enregistered param's home should be block-scoped where used (0x479B10).
- In tile-free loops, `if (t->f10) { o = t->f10; ... }` instead of `o = t->f10; if (o)` keeps `&rows[y][x]` unfolded (0x47BC70).
- `x - (short)x == 0` as one expression makes VC6 reload the member after ftol instead of keeping it on x87 (0x47A930).
- Bit tests on a shifted mask: `(hi & 1) == 1` gives `and eax,1; cmp al,1`; a `(char)` cast makes the variable byte-only (ebx only). Reuse the source variable for the low half (`v &= 0xffff`) instead of a new local (0x52AA10).
- A hoisted fld across switch arms: the default arm reads the field into a local and `goto`s the shared `return r` (0x52A340).
- `int n = sel + 1;` instead of `sel++` lowers the local's weight enough to swap this/local registers (0x5195E0).
- A byte local the original keeps in a live pointer param's home: copy the param (`int* o = out;` after its last direct use) so the home is free (0x4ACC80).
- `char ret = 1` kept in bl with `mov al,bl` at the end comes from single-exit source (`ret = 0; break;` instead of early returns) (0x49EAE0).
- `f() > +g()`: unary plus on the right-hand call evaluates it first into a temp while keeping `cmp eax,temp` (0x4B1E60).
- `p->M(...)->N(a,b)` pushes N's args before calling M; a named local `o = p->M(...); o->N(a,b);` gives call-then-push (0x495880).
- An explicit latch in the arm (`if (++i >= n) break; continue;`) reproduces a mid-body `inc; cmp; jge exit; jmp top` (0x495880).
- static inline world/field getters (`g_6645c4->field_41c`) reproduce a reload after a null-check return that a cached local CSEs away; they also fixed later register order (0x5162E0, 0x4D3C60).
- Write a shared trailing call in both if/else arms: VC6 merges the copies but the round-robin cursor lands where the original has it (0x5162E0, 0x5181C0).
- x87 squares: `fld [m]; fld st(0); fmulp` comes from two calls to an inline accessor (`Z(v)*Z(v)`), not `v.z*v.z` (which gives `fmul [mem]`) (0x5EAF70; may also fix 0x46B270, 0x4701F0).
- Pointer bumps in the for header: permute their order (only 1 of 24 matched 0x5DDD40) to fix scratch-register choice in the loop tail.
- A named difference local (`h = y1 - y0`) coalesces with its minuend, which then takes a callee-saved register for the whole function; write the expression inline (0x5D5C70).
- Some join-block layouts don't follow source order at all (0x5D6140, 0x5E1470, 0x5DA7F0): source rearrangement won't fix them.
- `ralog.sh -l` shows each pick with its round-robin cursor: a ternary assigned to a local takes a copy-hint pick, shifting later scratch registers; store the constant in both arms instead (0x482D90).
- A bool computed with setl + test (no branch) was an `ok` flag variable, not `||` (0x481100).
- An operand order exact only as the first function in a TU points to a TU boundary in the original: give it its own S<addr>.cpp (0x47FE40, also 0x402D50).
- Read a field twice (`r + t->elev` and again) instead of a float local to reproduce a spilled value and early evaluation (0x47D410).
- Decode the original's unwind map first (FuncInfo at handler+1: maxstate, then one funclet per state): it says which subobjects got EH states. A member ctor with no state store before it is `__declspec(nothrow)`; states that exist but are never stored come from the dropped `new` of a sized list ctor (wave 12; not `if (0) f();`, which gives a wrong unwind table). One missing/extra state store reshuffles register roles across the whole function (0x56E030) and moves scheduler windows (0x571760).
- Storing through a pointer raises a store's scheduler priority (`int* p = &x->f; *p = v;`) (0x5767F0, 0x575F30).
- A struct member with its own inline ctor moves its stores relative to body statements (0x56F9C0).
- VC6 can reassociate a float sum written as one expression; a `t = a; t += b; ...` chain keeps source order (0x5685F0).
- Stores made by an inline sub-object ctor get a dependency edge to every later store (scheduler priority about +2, plus +0.1), so which members sit in a sub-object is a scheduling lever (moving one byte member out fixed 0x52CD90's `ecx=1`). Ties go to the lower node number (earlier in source).
- `test/jbe` on an unsigned char local means `if (x > 0)`, not `if (x)` (0x534770).
- Re-testing a condition after a switch (`case X: if (i == 0) {...} else ...; break;` then `if (i == 0) ...`) makes VC6 thread both tests and cross-jump the else arms: this reproduced a switch layout per-case gotos could not (0x5A9C40). Same for a flag (`busy = 0; if (s == 4 || s == 0x20) busy = 1; if (!busy && ...)`).
- Min clamp: put `cnt - 1` in a named `last` local first (0x5A9C40).
- A frame-slot swap between two address-taken locals follows the order of the calls that take their addresses; it exposed a write-order bug (0x596C80).
- Two movsx reads of different slots in "parallel" lookups: check which local is really the index (0x595C20's original uses p1 twice, an original bug).
- A local that should stay in its frame slot but lands in a callee-saved register: route several `f(x); return;` exits through one `goto done` tail; it lowers the local's priority and VC6 still duplicates the tail (0x4135D0).
- `fstp` into a dead argument slot then `mov`/`push` = a float passed where the callee's param is an int: `*(int*)&f` through a view whose slot takes an int (0x4354E0, 0x434CB0).
- Two walks over one list: reuse one cursor and re-read the head ("head in ecx, cursor in eax") (0x41A760).
- A rotation miss at function start can come from load order: move a pointer-chain load ahead of a field read (0x434CB0).
- `[base+index]` SIB operand order depends on C2 symbol ids, not on spelling (see "SIB base/index order").

## Lessons from wave 6 (former local-agent files, gfx/, 2026-12-15)

- Shared tails: when the original merges the final call into an early arm's copy but a middle arm keeps its own copy, write the middle arm as a fall-through to the final call; VC6 copies the short tail back and the round-robin lines up (0x54A720, 0x5429A0).
- Give one early exit an explicit duplicate of the shared `goto fail` tail: VC6 merges it away but its register pick still moves the round-robin cursor (0x5223E0).
- When the original re-reads an array base after every store, index `recs[k][i].f` directly each time; a record pointer local adds frame and changes roles (0x566E60).
- `W()->map_34->Fn()` through a view with a typed `map_34` reproduces the `mov eax,[g]; mov eax,[eax+41c]; mov ecx,[eax+34]` chain; a map getter doesn't (0x567EB0).
- Ref-grow layout: a local helper with the grow test inverted (`if (n >= cap) nc = ...; else nc = n;`) (0x56A0A0).
- Using a struct returned through eax (`fld [eax]`): consume it as a reference (`*sum += o->Pos()` with `operator+=(const Vec&)`); a local copy reads the stack temp (0x569C80).
- A `new`-per-case switch whose original shows two alternating copies of the null/store exit: end each case with `break` to one shared store, not `return` (0x4ABBD0, first try).
- A body with xchg, a 1-byte `push ebx` pair and `mov [ebp-4]` around user-saved registers is an inline `__asm` block (0x4A9630).
- `cmp word [mem], dx` after `movzx dx, byte [arg]` = comparing a short against `(short)(unsigned char)arg` (0x4ADD70; signed `jge` = `(short)x < a3`).
- Early-out tests that read the member rather than its local copy keep the loop-entry null test and an immediate compare in the loop (0x488730).
- Original loads the call's object first, then `lea reg,[arg]` right before the push: put the object pointer in a named local first (`S* src = g->f; src->M(&s);`) (0x4FE070, 0x4F9520).
- Typed member/array fields instead of `*(int*)((char*)this+off)` casts stop VC6 hoisting a byte store (0x4C8A60).
- `f(c ? 0 : g())` gives `xor eax`; `if (c) f(0); else f(g());` gives `push 0; jmp` (0x4FED00).
- `test ecx,ecx; jle` around `rep stosd/stosb` = a plain zeroing loop, not memset (0x4C6240).
- Separate `return 1` blocks kept apart in the original need distinct exits (0x4F9170).
- Watch for swallowed pragmas: `#ifndef MATCHED_NATIVE#pragma intrinsic(strcpy)` on one line silently drops the pragma (0x5049E0).
- An FP value that must stay on the x87 stack through a conditional `fidiv` is a `double` local (0x4066B0).
- Reset a counter before its guarding if, not inside it, to keep it in its frame slot (0x42B300).
- A byte-perfect switch dispatcher can still call the wrong targets: case bodies must be in original body-address order; check_calls catches it (0x43A750), and match.py compares the table targets since wave 12.
- A call argument in a named local (`int n = cmd[2];`) before a store of 0 lets the zero constant take the original's register (0x43C1A0).
- A cross-jumped duplicate tail still makes a round-robin pick: `if (r) { f(r); return; } ...; if (r) f(r);` fixed a vptr register (0x5A5840).
- A 2-entry byte switch table needs explicit case labels that goto the default label; a plain `break` case is dropped before lowering, and a separate `return 0` adds a third entry (0x59F6B0/0x59F750).
- Compare-before-branch on struct bytes: put the right-hand field first (`c->x1 > c->x0`) for the original's load order (0x58B360).
- Constant-arm ternaries (`b == 1 ? 2 : 3`) become setcc; `push 2 / push 3` before one shared call comes from if/else with a call in each arm (0x593D50).
- `static inline C_vt62D238* W() { return g_6645c4->field_41c; }` then `W()->players_4c[p]` makes the global load come before the call args (fixed arg rotation in 0x5AF080 and this ebx/ebp in 0x5AF540).
- A separate index local (`int ix = (p-1)*cols + col; r = items[ix];`) fixed an index/base register swap; reading an array element into a local before stores reproduces an early load (0x5AF080).
- One body shared by many cases gives a byte-indexed two-level table; writing identical case bodies separately gives a single jump table (0x5AF760).
- `acc += frac` loads the operand defined first: define frac before acc to fix fld/fadd order (0x5AEE00).
- The first local to die with a param's home free takes that home: add an earlier-defined local to absorb it when a local needs its own slot (0x5BDFB0).
- A byte write into a dead int's home (`*(unsigned char*)&x = z;`) reproduces a zone-byte store in place (0x5EC0B0; a real byte store, not a volatile hack).
- A switch table covering a value that goes to default needs that case written with its own body; grouped labels (`case 2: case 3: case 4:`) can turn the table into a range compare (0x457EC0, 0x459090, 0x45AFE0).
- A pointer local for the first member read (`t = tech_80c; t->Find(...)`) can raise `this` above another callee-saved candidate (0x456360).
- Overload pitfall: `F(0)` binds to the int overload, so two identical tails can't cross-jump; write `(const char*)0` (0x45A820).
- A float local compared inside a nested `if (vy >= 0)` gives `fld; fst [local]; fcomp`; with `&&` in one condition it is copied through an integer register (0x4511A0).
- Pure-getter call order in a commutative sum (0x44B500, 0x459400): the order in which the class DECLARES the two getters decides it, no spelling in the function does (wave 12, d1cff4df: x before width in `C_vt621F6C.hpp`). Both call the right getters since then; check_calls.py has no exceptions left.
- An inline helper taking a local by reference (`AddXZ(p, pos)`) stops VC6 caching member reads in stack temps (0x46BC20); `Add(sum, u->Get())` with a `const Vector3&` param adds straight from the returned temporary (`fadd [eax]`, 0x46D500).
- A vector copy into a member through a pointer base (`lea r,[esi+off]`) comes from an inline setter on a view of the enclosing record (`((Rec*)&target_34C)->Set(v, r)`), not a pointer local or struct assignment (0x46E2D0, 0x46FE80).
- Dead stores the original keeps (a reset then overwrites) come from an inline `Reset()` on a record view (0x46FE80).
- `fld [g]; fadd [mem]` with the constant loaded first needs the rdata float global (`g_6209f8 + x`); a literal gets commuted (0x468560).
- A colour counter `dec ebx` set after the zero-trip test is `0xff - i` written inline, not a separate counter (0x468560).
- Float zeros as immediates instead of the int-zero register: construct the zeroing struct before `int n = 0` (0x46D500).
- `{ unsigned* f = &flags; *f &= ~m; }` keeps the flags load late, after an x87 sequence (0x46E2D0, 0x46FE80).
- Open: `Z(v)*Z(v)` does not reproduce `fld st0; fmulp` in 0x46DEF0/0x4701F0; the scheduler hoists x*x, so the 0x5EAF70 fix is context-dependent.

## Lessons from wave 7 (2026-12-15)

Symbol-counter lever, measured: about 70 near-miss WIPs were scanned with 0..63 dummy enumerators
across all 10 ranges. Only 0x501120 responded (pure spill-reload order; SymPad_501120, match window
16..42). Register-role, SIB-order, frame-slot and block-layout misses are NOT counter-sensitive, so
scan once (cheap) and move on. SymPad-protected functions so far: 0x556D50 (sim/C_cluster_456360.cpp),
0x501120 (ui/scr_multim.cpp); re-check their TUs after header changes they include.

The SIB base/index order family (0x4C0AE0, 0x49B4D0, 0x4C2050, 0x4C2210, 0x416610, 0x414D30, 0x41C330,
0x55AE40, 0x55B520, 0x582D30, 0x5EC1F0, 0x5A9C40) is explained in "SIB base/index order" at the end of
this file; 10 of them (plus 0x4678E0) are closed.

- A return arm that duplicates the shared final call: rewrite as `if (a1 == 1) {...} else {...}` with one shared tail; VC6 jumps the arm past the later test (known x = -1) and copies the short tail back, reproducing save/restore placement (0x459E20).
- `f(a, b, c ? p : 0)` gives sbb/and; `push p; jmp / push 0` before shared pushes comes from `if (c) f(..., p); else f(..., 0);` (0x4598F0).
- A fld-constant / fild-int join before a shared fadd comes from a ternary inside the expression, not a float local (0x455930).
- The SymPad scan (0..64 dummy enumerators above the function, ~65 compiles) is cheap; in W7-2 it showed 13 register-role WIPs are NOT counter-sensitive: use it to rule the lever in or out quickly.
- An RMS handler keeping 1 in ebx and ending every exit with `mov al,bl` = single-exit source (`if {} else if (...) log(); else switch {... break;}` ending in `return ok;`); the log calls cross-jump to one (0x4C8EF0, 0x4C8B20).
- `rep stosd` with `mov ecx,N` before `lea edi` = memset intrinsic (a plain loop puts lea edi first); it also flips register allocation (0x4AA600). A 0xff fill gives `or eax,-1`.
- `push ebx / jmp / push eax` before one shared call = two calls (one per arm), not a ?: argument (0x4A9FD0).
- Element pointers typed through a struct plus direct `b->p[k].f` (no element local) fix lea vs mov+add (0x4C0AE0).
- The SIB base/IV order family is solved: see "SIB base/index order" at the end of this file.
- x87 squares, the general fix: `x*x + (Z(v)*Z(v))`: the parentheses add a no-op node to the scheduler window, giving `fld z; fld st0; fmulp` ahead of x*x (closed 0x46DEF0/0x4701F0, which wave 6 left open; 0x489DD0 too).
- A late fmul after a call: a separate `s *= dt;` statement keeps the fmul right after the call (0x489C60).
- Frames >0x80 with swapped slots: `c2.py raw slotlog` plus a K&R quicksort simulation with key refs*1000/size reproduces our layout exactly and tells which refs or creation-order change the original needs (0x4915B0).
- A block-scoped `{ int z = 0; f(&z); }` lets z reuse a dead param home; at function scope it takes its own slot (0x46C980).
- `near`/`far` are keywords in VC6.
- Check the callee's `ret N` against the argument count even in MATCH callers: a push that looks like a virtual call's arg can be the callee's last arg (0x55F9B0 calling 0x55FA40 with 14 args, not 13; a real arity bug in a matched body).
- Dead-param-home reuse can be absent in the original for no visible reason (0x565E30): neither moving declarations nor block scoping changes it.
- VC6 moves the block of `if (a || b) { ...; return 0; }` to the end of the function; `if (a) goto L; if (b) { L: ...; fail: return 0; }` keeps it inline, and earlier failing tests can `goto fail` into its epilogue (0x520FB0, 0x521DC0, 0x521F30).
- A parenthesised float call result `f = (p->V());` adds a no-op scheduler node that delays a dependent fmul past integer loads (0x534E10); the same trick as `x*x + (Z*Z)`.
- `push reg | push 0` in two arms before a shared call = one call per arm assigned to a local (VC6 cross-jumps them); a ternary argument gives lea/xor (0x518730).
- An original keeping strength-reduced cursors in dead param homes: write indexed stores (`a[count]`), not explicit cursor pointers (0x520FB0).
- A ctor's store order can need body statements instead of the mem-init list, then a brute force of the statement order (0x51E060).
- SymPad lever, wave-7 result: ~50 near-miss WIPs scanned over 64 offsets in 4 ranges, none counter-sensitive (incl. 0x52CD90's xor tie). The counter matters for specific equal-priority spill-reload orders like 0x556D50, not for general register-role misses.
- Address-taken read locals that the original keeps in dead argument homes need block scope inside each version `if`; two reads using two different homes are two separate locals (0x5CA230).
- A 9-byte flags reset as `mov eax,0x1010101` with folded `[esi+off]` stores is a plain byte loop, not memset (memset gives lea ecx) (0x5CA230).
- An empty class allocated with `new` gives a 1-byte allocation (0x5CA230).
- Storing through a pointer local pulls a store the original schedules early ahead of a block clear (0x5E28B0).
- Calling an inline search helper (loop with `return i`) in one switch case stopped VC6 holding 0 in a register for the whole function; an open-coded search with `goto found` restored it (0x4284B0).
- `(float)u / dt > 0.4f` with unsigned values gives fild qword + fidiv dword + fcomp dword (0x42B3F0).
- A ternary sprintf argument vs an if/else with one call per arm can reorder the frame slots of several char buffers (0x4302F0).
- Raw byte pushes masked in the callee = `unsigned char` params, not int (0x438550; a signature fix in a MATCH body).
- A vtable load hoisted above a member store: store through a pointer local (`int* st = &g->stamp_e0; *st = g_669554;`) (0x43C9B0).
- Frame-slot swaps between this and a loop counter: give each loop its own counter (0x43C9B0); conversely, reusing the outer counter for a later loop fixed slot sharing (0x43F460).
- A byte local shared by two loops reproduces store / reload / `and 0xff` compare (0x445AC0).
- A not-found result held in a callee-saved register (`xor ebp,ebp ... mov eax,ebp`) = `res = &arr[i]; break; ... return res;` (VC6 tail-duplicates the return) with the bound read straight from the member (`i < count_0`); a cached `int n = count` folds res into eax (0x595380/5953D0/595420/595470).
- An early-return guard (`if (v < 1 || v > 5) return 0;`) gives a separate epilogue and shrink-wrapped pushes; a wrapping if gives entry pushes (0x593BD0).
- An else-arm success block placed out of line after the next jump = `if (!fits) x = 0; else { ...; goto L; }` (0x59A3D0).
- Fresh zero registers for small 5-dword clears in a ctor come from a plain loop, not five unrolled stores (0x59C600).
- A param that indexes a 0x28-byte record by value may really be a struct passed by value (0x59A080: S59A0Rect).
- Notify handlers with a YesNo dialog: write the `code == 0` (yes) arm first, then the else tail; this stops VC6 cross-jumping identical save tails (0x500410; 0x5054C0 257 -> 173).
- A spilled pointer IV next to a counter is `&arr[i]` that VC6 strength-reduced, not an explicit `p++` (0x503350, 0x5038A0).
- An original frame 4 bytes larger can be an unused array slot (`ring[7]` with 6 entries passed).

## SIB base/index order (C2 study, 2026-12-15)

**Rule.** `[A+B]` comes from an IL `add A, B` that C2 folds into the address; the first operand becomes
the SIB base. The operand order of every commutative add is set by C2's tree reshaping pass
(pass `0x1070A82D` -> `0x10706785`, between the global optimiser and the lowering), not by the source:
the front end gives `a[i]`, `*(a+i)`, `i[a]`, `*(i+a)` and byte-offset casts the same IL. The pass gives
each operand a key `need<<24 | leaves<<16 | hash16` (`0x107086A7`) and puts the **larger key first**.
Two simple operands (a register symbol and a memory load, or two symbols) tie on need and leaves, so
the 16-bit value-numbering hash (`0x10708766`) decides:

| operand | hash16 |
|---|---|
| compiler temp (CSE address, strength-reduced IV, loop pointer), id t | `(t * 64) & 0xFFFF` |
| named local / param / inlined-callee symbol, id k (k < 0x800) | `k * 32` |
| memory `[base+disp]` | `((hash(base) << 8) + small) & 0xFFFF`: `((t & 3) << 14) + c` for a temp base, `((k & 7) << 13) + c` for a named base (c is 7 for a dword load) |

`id` is the symbol's slot in C2's per-function symbol pool (`[sym+0x1C]`; records come from 32-slot chunks
and freed records are reused LIFO with their old id). Named symbols are numbered in order of **first
reference** in the function (an initialiser or a dead store counts; the declaration alone does not),
params and `this` first, inlined callees' symbols after the function's own. Compiler-temp ids come from
the optimiser and are effectively fixed for a given body (dead locals, inline accessors and the previous
function in the TU did not move them in 0x5EC1F0). The tie between a strength-reduced offset and a field
load is therefore decided by id bits nobody would guess from the source: that is why spelling, permute and
SymPad (C1 enumerators, a different counter) never moved it, and why unrelated statements sometimes did.

Verified on 1889/1889 adds with both keys non-zero in app/C_vt61D890.cpp, and by predicting then closing
11 WIPs.

**Minimal example** (tiny TU, `At()` is the grow accessor of C_vt61D890):

```cpp
for (int i = 0; i < num_a0; i++)
    Get(At(i));            // add([this'+0x9c], off): this' = CSE temp id 0xF2 -> 0x8007,
                           //   off = SR temp id 0x15F -> 0x57C0  => [arr+off]
A* self = this;            // At's `this` is now a named symbol, the &arr_9c temp gets
... Get(self->At(i));      //   id 0x149 -> 0x4007 < off 0x6380  => [off+arr], same code otherwise
```

**Recipe.**
1. Build the operand dump: `cd build/c2/_root && ../../../venv/bin/python Scripts/regalloc/opdump.py 10765a67`
   prints operands at the reshaping boundary; to see the keys, print `[op+0xC]` as well (change the
   `push dword ptr [edi+0x10]`-style operand print to `[edi+0xC]`; trees `build/c2/opdump4` (all boundaries)
   and `build/c2/opdump5` (boundary 0x10765A67) were built that way, plus symbol fields, `[sym+0x1C]` = id).
   `c2.py raw opdump5 <file.cpp>` then shows lines like
   `16d ... D 6/0/..{18007} 2/..{157c0}/3/10000/4<id=15f> 2/..<id=f2>`: opcode 0x16D = add, `{key}`,
   kind 3 = compiler temp (`10000` = strength-reduced IV), kind 4/5 = named local/param; a memory operand's
   address operands are listed after the add's operands.
2. Compute which operand must win and steer an id:
   - Replace a compiler-temp base by a **named field pointer** (`T** pp = &m->p_34; ... (*pp)[i]`,
     `int*** lp = &lists_1144;`); C2 folds it back to `[reg+disp]`, so the code is unchanged, and its hash
     is `(k & 7) << 13`. Choose its first-reference position (or a `pp = 0;` first reference) to get the
     k you need.
   - Shift all later named ids (and inlined-callee ids) with dead locals `int pad0 = 0, ...;` (no code).
   - Calling an inline member through a `self` pointer local changes which temps exist.
   - Each change can re-order other adds in the function: re-check all of them in the dump.
3. Confirm with match.py; named temps that split expressions (`int id = f();`) usually change codegen,
   field pointers and dead pads did not.

Closed this way: 0x414D30 (self->At), 0x416610 (`int** pa = &arr_9c`, id 7), 0x41C330 (`char** rp`, id 7),
0x4C0AE0 (`pp = 0` first reference, id 0x17), 0x4C2050 / 0x4C2210 (`pp = &m->p_xx`, id 3), 0x49B4D0
(`TObCell** cp`), 0x55AE40 (two pads + lp + rp), 0x582D30 (four pads move the inlined AtG `this` ids
0x13 -> 0x17), 0x4678E0 (`TFormSlot** sp`, id 0x10). Still open: 0x5EC1F0 (the competitor is the named
`i`, hash 0xE0, against a temp row IV with id 0xBC; needs a temp id 1..3 mod 4), 0x5A9C40 (a `py`
field pointer fixes the leas but moves register roles), 0x55B520 (SIB part follows the 0x55AE40 recipe;
the body also has frame and register misses).

The gta2_re "older temp first" lea rule is the same mechanism seen through int-widening temps.

## Lessons from the large-function pass (2026-12-15)

- A parenthesised member as a float call argument (`v * (g->f)`) gives fld/fstp instead of mov/push; parenthesised ternary operands keep the result on the x87 stack and change lea/fcomp scheduling (0x466D00, 0x4678E0).
- An if/else hoisting a shared member load above the branch: write the following common store in both arms (0x466D00).
- Two same-size locals whose frame slots swap regardless of declaration or first-use order can be one struct in the original (0x4678E0 TFormAxes).
- A plain element copy loop becomes `rep movsd` with no movsb tail; memcpy adds the tail (0x4688C0).
- Frame-slot order fixed by an extra use: giving non-mobile units their own `Order(...); continue;` arm (cross-jumped back by VC6) added a read of `target`, moving it first in the slot sort (0x43AB50; check with `c2.py raw slotlog`).
- `push eax` instead of `push 0` after `if (!Get(id)) SetTarget(0);` is a register-pick effect: VC6 uses the known-zero eax only when the vtable load lands in edx.
- `fld [a]; fsubr [b]` comes from an inline accessor on the RIGHT operand (`t->x - ACT->Get()->HomeX()`); cached pointer locals or negated forms give fsub.
- A point read from two sources (`x = targetX` else `x2 = field_5c`) needs two separate locals; one local makes VC6 merge the call setup at IL level.
- Cross-jump "bang line" counts can mislead: a variant that cross-jumps whole tails scores fewer diff lines while being 70 bytes short. Always check the size.
- `rand() * (2*half)` always folds to `imul [half]; shl 1`; a named local `int full = 2*half;` used everywhere keeps `add eax,eax; imul ecx,eax` (copy-propagated after the fold). Promoted 0x4C6240 outright.
- Batch scoring: a ~15-line wrapper around `permute.Scorer.score_many` on full-TU variant files scores ~40 files per wine start (324 variants in ~10 s); give it its own build dir.
- Panel ctor/dtor bodies match on the first compile with a TU-local base view (virtual + base ctor/dtor declared) plus an `_ADDR` derived view; fields stored before the vptr go in the mem-init list (0x4CC540, 0x4F6080).
- A per-site early exit (`slot_31(); return 0;` as its own copy instead of goto shared tail) takes one round-robin pick that can line up all later registers (0x488930).
- The epilogue follows the last `return` in source order: put the final `return 1` after the loop (break out) to move the epilogue to the end.
- Partial CSE of a 2-D length (x*x CSE temp spilled, z*z recomputed): write the second length as `sqrt(Z(v)*Z(v) + v.x*v.x)` with an inline accessor; plain spellings CSE the whole sqrt.
- `fld y; fld z; fld st0; fmul st1 ...`: double locals for y and z with `x*x + (z*z + y*y)`.
- Head merge of an inlined World() across a call pair: take `w = World();` before `if (grp) call(..); else call(..);`.
- A cached array-base local (`int* ids = grp->ids_d8;`) gives the strength-reduced pointer cursor in a call loop; direct indexing doesn't.
- permute.py's score can disagree with diff shape; tool `scratchpad/l2tools/l2dis.py OBJ VA SIZE [-s] [-r]` (ignore esp offsets / register names) separates frame/register noise from shape.
- A local whose spill home should be a specific dead parameter: assign that parameter itself (`z15 = GetHeight() - 28;`); a new local takes a different dead home (0x5AD5E0).
- An inline flag helper with a range check (`Clr(&f, b)`) moves the clear-store after the following field store (0x568DA0).
- A real C++ function-local static and a hand-written guard byte + atexit compile to the same guard code.
- VC6 SP5 always emits `add reg,-K` for `unsigned - K` after a `<= K` test; the original's `sub` came back by reading the field again through the accessor in the second operand (0x568DA0, matched).
- On 3.6 KB bodies, deleting top-level blocks one at a time locates the allocator driver (here the zone-search x/y loops) even when no source shape fixes it.
- An early fld then fstp of a float arg-temp after `push` = an inline getter copying through a local (`{ float s = f; return s; }`); a plain getter gives mov/mov (0x43FAC0).
- Locals loaded before a call with the add after it = a sum written in the argument (`n1 + n2`); a `total` local folds the add before the call (0x4400F0).
- A zero vector stored as immediates after the arg pushes = a block-scoped float struct with `= 0` stores; an int struct ctor gives `xor eax` stores before the pushes.
- `if (!a->fn)` without call parens compiles to `mov eax, offset fn; test eax,eax` (an original-game always-true bug in 0x4400F0); write it as `&View::fn`.
- A Vector3 passed by value with `sub esp,0xc` + copy: check WIP signatures that take three floats instead (0x43E7F0).
- In a big EH ctor, one missing `field = 0` store can flip the function-wide zero register and the whole allocation: check every store against the original before tuning registers (0x45B600).
- A single-use test plus a later identical test with no cached local gives the original's unthreaded join; a cached local lets VC6 jump-thread the true arm past the second test (0x455D00).
- A spill store at a loop's exit rather than at the definition = a separate variable for that loop (`first`, then `id = first;`).
- Function-wide reload oddities can come from a catalog size that's too short: check that `match.py --target` ends at a real `ret` (0x458960 was 1388 in the catalog, really 1840; 0x458D80 is its second half).
- `fld [eax]; fadd [member]` (temporary first): an inline `Add(Vector3& s, const Vector3& v) { float a = v.x; s.x += a; ... }`; `s.x += v.x` gets commuted (0x46CE10).
- `fild n; fld st(0); 3x fdiv; fstp st(0)`: pass `(float)n` to an inline `Div(Vector3&, float)` (the by-value param copy survives) (0x46CE10).
- VC6 turns `/ 1.2f` into a multiply by the reciprocal: use the rdata global to keep fdiv (0x46CE10).
- x87 square-sum order is reversed: `x*x + z*z` emits z first (0x46D7B0, 0x4712D0).
- An else-if chain whose identical arms were not merged in the original came from separate source arms; the ones VC6 cross-jumps still shift the round-robin (0x4712D0).
- `int id = e->ids_D8[0]; World()->Get(id)` loads the id before the world global; indexed `s[k].field` beats a `s++` cursor (0x4712D0).
- OPEN: a float argument pushed with fld/fstp after the same field was compared: VC6 CSEs plain/getter reads into a spill; only an FP expression like `(float)(x * 1.0)` reproduces it (0x4712D0, 0x470EA0).
- In a while(1)/continue body, put the post-loop tail outside the loop and reach it with `break`: return blocks land in the original's order and an early `return 0` shares the final xor eax,eax (0x48F990, ~300 lines).
- With a CSE'd 2-D length VC6 emits products in reverse source order: write `d.z*d.z + d.x*d.x` to get x first.
- `fst [a]; fstp [b]` can be a CSE temp spilled next to a variable, not `a = b = expr` (that coalesces both).
- `fld [mem]; fcomp st(1); ...; fstp st(0)` = a float local kept on the x87 stack until its last use (`float len = sqrt(..); if (best2 > len)` inside the guarding if); folding the sqrt into an && chain gives fcompp.
- A virtual slot pushed with float immediates takes a float; retyping or renaming a virtual must happen in the base header too, else the derived class gets a new slot and the vtable shifts (0x48F950).

## Hand-written asm bands (Scripts/asm_band.py)
The 0x5EC8E8-0x5ECE60 copy tails and the Inflate32 coroutine 0x5ED0C0-0x5ED9D6 are MASM,
not compiler output. They are matched as generated `__declspec(naked)` `__asm` transcriptions
in Source/engine-late/inflate_asm.cpp (empty under MATCHED_NATIVE; miniz HLEs Inflate32).
Inline-assembler quirks the generator handles: string ops drop their implicit operands
(`rep movsd`); reg,reg `xchg` is encoded with the operands swapped relative to capstone's
spelling; absolute memory needs `ds:`, which adds a 3E prefix, so those instructions and
branches into another function's interior are `_emit`ted verbatim. Regenerate, don't edit.

`asm_band.py --this-cod > Source/crt/this_cod_asm.cpp` does the same for the 15 unmarked
MASM helpers of the THIS_COD section (0x610000-0x61C000: frame-pointer routines around the
0x774000 globals, sharing branch tails across function boundaries). Extra quirks: `int3`
is spelled `int 3`; `popal`, `ljmp`, `ins*`/`outs*`, `cmpsd` and similar are `_emit`ted;
0x617461 is a jump table of in-band code addresses the catalog lists as a start
(`DATA_STARTS`, all bytes raw); seven functions (`RAW_FUNCS`) use padding/branch encodings
the inline assembler chooses differently (`8b c0` vs `89 c0` `mov eax,eax`, short vs near
jumps), so they are raw bytes with each instruction's disassembly as a comment. With these,
every real function start in the exe has a marker or a library identity (2026-12-16).

## XAudio x87 kernels (feasibility study, 2026-12-15; outcome 2026-12-16)
0x5F2C80 (synthesis window + clamp, mpg123 `synth_1to1` shape), 0x5F16A0 (dct12),
0x5F0E20 (dct36) and 0x5F1F20 (DCT-32, dct64 family) were parked then; all matched in wave 12.
XAudio shares mpg123's algorithms (dct36 pre-adds are identical) but not its source: constants
are compile-time literals in .rdata 0x62EC34–0x62ECF0. On 0x5F2C80 the integer code and every
x87 expression tree match (`Scripts/x87tree.py` compares trees: equal trees + different bytes
= pure scheduling diff), yet 433 instructions differ. The blocker: VC5 folds a float operand
into `fmul [mem]`; the original loads both operands (`fld; fld; fmulp`) and hoists them.
`(double)` casts produce split loads but no float/double mix (all 3^8 on one block) reproduced
the pattern. Moves the schedule: double operands, `a += b` vs `a = b + a`, term order and
grouping, TU position, `/G6` (turns fxch scheduling off). No effect: `/G3 /G4 /G5 /GB /Op /Ox
/Ot /Ob* /Oi- /QIfdiv- /TC`, `b*w` vs `w*b`, pointer vs
global tables. **Corrected in wave 12:** the different c2 was the answer. This study ran VC5 RTM; VC5 SP3 is the library's compiler, and with it, the
library's file split and the right source shape all four match (rules: end of this file).

**Outcome of the unmarked-body pass (2026-12-16).** Every XAudio body now has a marker. The last
nine unmarked starts got C in two new TUs (existing xaudio TUs untouched):
- `Source/lib/xaudio/xaudio_kernels.cpp`: 0x5F50C0 (L3 scale factors, MPEG-1) and 0x5F74C0
  (L2 scale factors) MATCH. WIPs: 0x5F5A20 (L3 LSF scale factors, 99 instr: tab/i/nr slot
  allocation), 0x5F7CE0 (L2 samples, 38: SIB order of the grouped-table load, one fxch),
  0x5F8460 (L1/L2 synthesis feed, 27: the single-output tail homes its synth in the dead `left`
  slot), 0x5F5C60 (L3 Huffman + requantise, 1487: allocation and get1bit tail duplication).
- `Source/lib/xaudio/xaudio_imdct.cpp`: 0x5F0E20 dct36 (1074), 0x5F16A0 dct12 (882), 0x5F1F20
  DCT-32 (1635), WIP. They are **compiler output, not hand asm** (MSVC frames, dead argument slots
  reused as float spills, `pop` scheduled between x87 ops), so they stay C (no naked `__asm`).
  Their bodies were generated from the original by `Scripts/x87_to_c.py` (symbolic x87 stack +
  linear integer model; one C statement per store, stack spills as SSA temps, in-place updates
  snapshotted when still pending). (Wave 12: all three match with hand-written sources.) Checked against the original under unicorn on random inputs:
  same outputs to float rounding (max rel. diff ~3e-6). VC5 schedules them its own way, as above.
- Lessons: chained assignment `a[0] = a[1] = a[2] = 0` gives the original's reversed store order
  (sfs zeroing, L2 shared scale factors); `for (...; sb++, p++)` instead of `p++` at the end of the
  body moves the pointer bump after the counter (0x5F74C0 matched on it); getbits results feeding
  float math need an `(int)` cast (unsigned gives `fild qword`); per-TU state again decided a
  register swap (0x5F50C0's last diff vanished when view structs were added above it).
- match.py display quirk: an unresolved reloc with a zero displacement prints `[eax]` /
  `[eax*4]` on our side against `[eax + <reloc>]` on the original's, and counts as a differing
  instruction in the WIP distance, although the byte check (`same`) masks it correctly.

## Wave 8 lessons (2026-12-15)
- **Commutative add order (generalises the SIB rule).** C2 orders `a + b` by key, larger first;
  a named symbol's key comes from its per-function id (first-reference order), a field's from its
  own id, and a 2-leaf subtree beats a leaf. The first operand becomes the destination register.
  Fix an `add a,b` swap by giving the second operand a named local defined first
  (0x45A820 `int h = tm.tmHeight;`) or an earlier dead first reference (0x4400F0 `int n2 = 0;`);
  re-reading a base breaks an address-temp CSE and renumbers it (0x43FAC0). Diagnose with
  `c2.py raw opdump5`: opcode 16d lists operands with their keys in braces.
- Sums of `this->` fields come out in one order whatever the source spelling (0x457EC0, 0x459E20).
- `a == b || a == c` with one body: two `else if` arms with identical bodies (VC6 cross-jumps them
  back) fixed a pointer/type register swap (0x4CA390).
- `fld st(i); fop [mem]` comes from a copy local: `t = v; t += m;` / `q = r; x += q * m;`.
  Operand order alone is canonicalised (0x406830).
- An explicit copy of the shared fail tail at the first failing exit shifts the round-robin by one
  pick (0x5B9240; same lever as 0x5223E0).
- An inline getter on the LEFT compare operand fixed an eax/ecx load pair (0x46AB90).
- `default: goto done;` with the label on the final `return result;` (0x46DCE0).
- `delete p` instead of a direct free call gives the pointer a copy-hint pick (0x5B0530).
- Mem-init list order sets IL sequence numbers: keep only the field whose load must come first
  in the init list, move the rest to the body (0x504EB0).
- `first = 1; sub = 0;` (that order) stores the 0 as an immediate, not from a zero register (0x5AEE00).
- Store order of a struct block can simply be reversed field order: read it off the original (0x4C2360).
- Field-store before taking its address (`field_8 = 0; int* tail = &field_8;`) adds a `this` use
  and lifts `this` in priority; link a list via a new-tail local without a named prev (0x595C20).
- **Logic bugs hide behind "register" diffs.** If a short override never touches eax, it may
  return the base call's result (0x4CC4F0, was `void`); if eax holds a field at a fall-off-the-end
  exit, that field is the return value (0x438730). `mov eax,[esp+X]` before `add esp,0xc` refers to
  a slot 0xc lower than after the pop: 0x4AB2C0 tested the wrong variable. Check element width
  (`mov cx,[eax+ecx*4]` = 4-byte entries, low short; 0x4AB660).
- First-match loop with 2+ tests ending `jge exit; jmp top`: explicit latch
  `for (i = 1; i < n; ) { if (a && b) {...; return;} if (++i >= n) break; }` (0x54D820, 0x54D2C0).
- A compare tree with range checks (`cmp 0x201; jg table; je; cmp 0x75; jg ...`) is one `switch`;
  `mov eax,a4; sub eax,K1; je; sub eax,K2; jne` is an inner switch (0x5A1D30, 800 -> 609 bytes).
- Constants used twice each go to registers when their live ranges overlap: write the stores in field
  order (0x5C85D0). `lea eax,[esi+off]` + `[eax]` stores sinking into the epilogue come from a plain
  byte-fill loop placed last, not memset (memset keeps an alias edge; 0x5C8FF0).
- A switch arm `return (int)(...)` keeps the x87 value live (`fsubr` + `fstp st0`); assign and break
  to the shared return (0x5A4E00).
- Early fails as one `if (a || b || ...) return 0;` put the fail block at the end with the `return 1`
  blocks inline; a `goto fail` chain merges them instead. Re-reading a field in a join test stops
  jump-threading past it (0x59A9B0).
- Separate close sequences at each exit give the original's duplicated join block (VC6 cross-jumps
  them from the compare on; 0x44EF90). A block-scoped address-taken local lets an earlier temp share
  its slot (0x4E3D00).
- Check callee argument semantics in "logic complete" WIPs: 0x4E68A0/0x4E6680 passed the object where
  the original passes the record (`&(*plist)[i]`); fixing it removed 60-80 diff lines each.
- for(;;)/while loops that set a flag get rotated and VC6 threads the exit on the known constant;
  `do { s = Next(); if (s) {...; any = 1;} } while (s);` keeps the original's unrotated
  `mov bl,1; jmp head` shape (0x58EF30).
- When x87 operand order won't follow source order, an inline accessor on one operand sets it
  (`amt * Rate(c)`, `Val(have) * c->rate`; 0x58BF30). A small memset whose original is folded
  dword stores is a plain byte loop (0x58E700).
- BFS neighbour visits: inline helpers with an (nx, ny) signature, reading the mark byte once in the
  helper, reproduce the spilled address (0x486210, 292 -> 41).
- A conditional goto's target block is laid out right after the test and cross-jumping keeps its
  tail: put the arm whose tail survives at the label (0x521470).
- A named local for a call argument (`int f = w->f5e;`) is globally coloured instead of taking a
  round-robin pick: shifts the cursor for the rest of the function (0x48E790, 0x48DA30). Conversely
  dropping a named pointer (`T* e = &arr[i];`) for the repeated expression restores a rotation (0x48CF00).
- `default: __assume(0);` removes VC6's `cmp N; ja` range check when the original has none (0x4923D0).
- Frame-slot ties: simulating the slot list + K&R quicksort with slotlog reference counts predicts
  the frame order exactly; use it to see whether any ref-count/IL-order change can reach the original
  (0x4915B0, 0x4C2B50).
- An early `goto out` after a log call stops VC6 cross-jumping identical log-call suffixes; a
  structured if/else nest with the error arm last lets them merge (0x4C6E50).
- Cross-jump target choice (`jumps.sh`): the head of the return-join list is the last `return` in
  source, and identical tails merge into the first matching target in that order. Ending a copy with
  `break` instead of `return 0` takes it out of the return join (0x53ECA0, 136 -> 92). Inner-switch
  case order still shifts the scratch round-robin even when the bodies are cross-jumped away.
- The parenthesised float-member argument lever (fld/fstp instead of mov/push) applies to virtual-call
  arguments too (0x44A440, 414 -> 287).
- An explicit early copy of the shared fail tail (`if (!p || p->err) { err = 1; return 0; }`) can
  give `this` an entry piece in a callee-saved register, freeing the zero register (0x5B0A90).
- Sequential loops guarding on the same bound: a separate counter per loop (`int j = i;`) stops VC6
  jump-threading the bound exits past later guards. Indexing a global array directly (not through a
  local pointer) lets VC6 prove no alias, hoist the global bound and emit `dec [global]` (0x43E7F0).
- Explicit empty switch cases mapping to default turn the two-level byte table into a single-level
  table; drop them when the original has the byte table (0x5AF950).
- Shared-tail merge direction follows descending source line: the later copy is kept (0x549B20).
- Dropping a cached field local (use `score_84` directly) can free a callee-saved register for an
  earlier loop's variable (0x4AB660, found by permute.py on its first round).
- When the original puts a parameter in different registers per branch, give one branch its own
  copies (`top`/`bot`) and loop on the copy (0x5235A0, 134 -> 89).
- Identical `return` blocks are merged after constant propagation: `return vis` with `vis` known 0
  doesn't stop the merge (0x52C240).
- Tooling: run match.py with stdout to a file and stdin from /dev/null when scripting it;
  `subprocess(capture_output=True)` can hang on a lingering wineserver holding the pipe.
- A spilled down-counter in the original comes from an up-counting `for (i = 0; i < n; i++)` that VC6
  reverses into a compiler temp; a named `do {} while (--n)` counter competes for callee-saved
  registers instead (0x442260).
- `cmp byte [dir], cl` with cl reloaded from the old value at the loop bottom is a "previous value"
  variable, not a constant: 0x4A9710's WIP pushed every tile instead of only direction changes
  (logic bug; 145 -> 43 from the fix alone). 4 unused frame bytes above a point local can be a
  16-byte point type. In a bool function `return f() ? true : false;` gives test/setne; `!= 0` and
  `(bool)` give neg/sbb/neg.
- Single-exit nesting: a shared return-0 epilogue in mid-function that falls straight into the
  "else" code comes from nesting the body under `if (ok)` blocks with one final `return 0`; write
  `if (!t) {A} else {B}`, not `if (!t) {A; return 0;} B` (0x470EA0, 384 -> 27). Return statements
  steer cross-jumping: of two identical dispatch copies, the one without inner returns merges
  (0x5054C0). `int* ids = e->ids_d8; f(ids[0])` fixed a round-robin pick where an `int id` local took
  a copy-hint register; `(float)(field * 1.0)` reloads a float field per use and raised a pointer's
  weight enough to fix the whole allocation (0x470EA0).
- ftol store alias order: address-taken local arrays at function scope keep each `mov [arr],eax`
  before the next pointer load; block-scoped arrays let C2 sink the store (0x580290). Two tied arrays
  get slots in creation order; a local struct `{lo[2]; hi[2]}` pins a reversed layout.
- Writing out case bodies VC6 merges anyway raises a local's ref count and moves its frame slot (and
  fixed 0/1 constant registers; 0x45AFE0). A `T& sp = arr[i]` reference renumbers the address temp
  and flips commutative-add order against a named local (0x45AFE0).
- Retry loops: a flag do-while (`bad = 1; break;` ... `while (bad)`) — VC6 removes the flag — gives
  the original's shape where `goto retry` leaves the inner loop unrotated (0x4C1560, 0x595FC0).
- A direct N-entry jump table whose entries share one target: distinct case labels with
  `case k: goto mid;` (duplicated bodies distort register weights; grouped labels give a compare
  chain or byte table; 0x4447D0, 312 -> 40).
- Another logic bug behind a register diff: "callee-saved register saved late" was a wrong call
  argument (`span` instead of `pnew`; 0x438C50).
- Two computed subscripts: VC6 evaluates the second first; hoist the first into a named local
  (`int cx = x*4/w; cells[cx][y*4/h]++;`) to evaluate it first (0x55D580, 121 -> 50).
- `add reg,-K` appears where K is subtracted from a value that is itself a sum; from a plain field
  load VC6 emits `sub` whatever the spelling (open in 0x55F200).
- A pass/register-argument split usually means a call argument was precomputed into a named local
  (`int ft = ...->f6e;` before the call; 0x55F200).
- The symbol-counter padding scan is cheap (~0.8 s/compile); run it before register tuning. It was
  flat for nine C_cluster_55FA40 WIPs.
- **Unreachable case values count in switch lowering** (0x424C20, 1016 -> match): VC6 picks
  compare-tree pivots by case count, so a case the original had but can never reach (`case 0:` after
  `if (hr == 0) return;`) changes the tree and table ranges, then its code is dropped. Labels that
  only fall into `default:` don't count. With the switch last, a `break` in one case (others
  `return`) makes that copy the cross-jump survivor.
- A flag set in one else-if arm, then `if (!flag) A; else B;`, reproduces an arm laid out of line
  after the shared code; VC6 threads the flag away (0x5ACDD0, 266 -> 183).
- Field-pointer recipe for SIB / commutative-add order inside one loop: read operand keys from
  `c2.py raw opdump5` (opcode 16d), add `T** pp = &field;` before the loop plus `int padN = 0;` dead
  locals so pp's id lands in the right residue mod 8 (0..2 puts the load after an index temp,
  0x530AD0; 4..7 before an IV temp, 0x4691A0). Fails when C2 copy-propagates the pointer back into an
  existing CSE address temp (0x4B1E60).
- Ctor store plateaus can be Pentium U/V pairing ties (`sched.sh`): sub-object stores tie the xor and
  win on node number (0x52CD90/0x52CB90/0x52C930, parked).
- Parentheses as a no-op node work beyond x87 squares: `(v) + m` flips a commutative float add
  (0x49DB10), `? (a) : (b)` moves a picked float through the FPU instead of integer moves,
  `(w*w) + h*h` fixes the sqrt operand scheduling (0x435170).
- Field pointers serialise read-modify-write pairs: `int* p = &t->f; *p += x` twice keeps
  load/add/store, load/add/store where plain field stores load both first; a named sum local then
  picks the register (0x5D28D0).
- An early `return hr;` on a failure path splits hr's live range and lowers its priority so `this`
  wins esi; an inline helper taking `this` as a parameter dilutes `this`'s use count (0x42E3E0).
- An inline getter on a compare operand can move the round-robin pick for a whole function
  (0x460740). A byte-constant store written before the store that still needs eax keeps the
  immediate (0x42BA80). A mirrored box is `t = -x0; x0 = -x1; x1 = t;` (0x526350).
- SIB fix when one operand is a call result: an early-numbered named local (`int me = 0;` at the top)
  assigned via the comma operator inside the && chain (0x4284B0).
- Logic bug: 0x42E1E0's second parameter is a 0/1 flag (callers pass 0/1); the WIP printed it as a
  string pointer.
- Re-reading a member into the local (`t = target_10;`) before a repeated `t && t->f == K` test stops
  VC6 reusing the first test's result and gives the original's reload (0x543560; cf. 0x59A9B0).
- The parenthesised float-member argument (`(rk->radius_1c)`) also fixes "float argument pushed with
  fld/fstp after the same field was compared", replacing the `(float)(x * 1.0)` stand-in
  (0x470EA0 27 -> 23, 0x4712D0).
- Open: the original keeps null tests every predecessor already proved non-null (0x5C2370 actor
  at +0x595, target at +0xBC3); our VC6 removes them and no source form brings them back.
- Two-flag nested if laid out TT, FT, TF, FF: a flat `if (a&&b) ... else if (b) ... else if (a) ...
  else` (the nested form can turn constant arms into a neg/sbb select; 0x5AB8B0).
- An else arm that should land after a test block: point its goto at the test block whose condition
  is already known; jump threading redirects it but keeps the layout (0x576B40).
- Late callee-saved push in a void function: route every return in the region through one
  `goto done` block; re-read a field instead of the cached local to keep a re-test (0x523B10).
- SIB with several leas: put the named field pointers late in the function so earlier ids don't
  shift, brute-force 0-7 dead pads for id&7 == 0, and give the pointer several uses or it folds back
  into the CSE temp (0x5A9C40).
- A member argument evaluated before a call means a local read before the call
  (`int fc = g->f_fc;`; 0x577200, 84 -> 8). To stop two identical store tails merging, write the
  stores in a different order in one copy; the scheduler restores the order (0x5782D0).
- Logic: re-derive param offsets after each push; 0x5ABE20's "register plateau" was a write through
  a5 instead of a4.
- `for (;;) { call; if (c) break; ... }` is rotated with the head call duplicated; `while (1) { call;
  if (c) return; ... }` keeps the unrotated jmp-back, and the rotated copy's extra uses had flipped
  register roles for the whole branch (0x5235A0, 89 -> match). A min/max swap through `top`/`bot`
  copies is copy-propagated into the parameter's home; swap the parameters themselves to get
  `mov ecx,esi; mov esi,ebp; mov ebp,ecx` (0x5235A0).
- Byte read through a named pointer vs by index changes which variables get callee-saved registers
  (0x4BF9D0, 692 -> 580); `f(*ids++)` vs `ids++` in the for header swaps esi/edi between the walk
  pointer and the call result (0x43CEC0, 48 -> 18).
- Copy-through inline getter for an integer call argument (`{ int s = g->f; return s; }`): the
  field loads into the base register before the `this` register is set for `new T(arg, ...)`
  (0x4DB890; integer form of 0x43FAC0). `int c = color;` instead of re-reading a global byte shifted
  the round-robin cursor by two picks and fixed a function-long rotation (0x527B60, 232 -> 134).
- Logic: check call arguments that read through an out-pointer; 0x5BEC70 read `*player1` where the
  original uses the `p1` local it just stored there (192 -> 125).
- **The symbol-id hash wraps**: a named symbol's key is `(id*32) & 0xFFFF`, so id 0x800 hashes to 0.
  ~1945 dead locals (macro-generated, `ZM_PAD*`) push a symbol there so the competing operand wins
  the add order (0x5EC1F0, the only way to beat a temp hash of 7). Padding can also renumber compiler
  temps (0x42AFB0: 823 pads moved them ~800), so check opdump5 after padding.
- Named field pointers (`char** bp = &buffer_14;` at id 8 via pads) closed 0x473410 and fixed
  0x50A060's SIB orders; route every use of the field through the pointer or a CSE folds it back.
- VC5 (xaudio): if/else with one shared trailing return stops the neg/sbb select (0x5F0AA0); where a
  pointer increment sits between two stores decides two walked pointers vs a difference index
  (0x5F6D60). VC5 codegen depends on earlier functions in the file (0x5F3740 changes broke 0x5F6D60).
- 0x5F87D0/0x5F8900 were byte-exact except the 3-byte filler before the jump
  table (original `8d 49 00`, VC5 RTM `90 8b ff`); every xaudio table filler in the original is
  `8d 49 00` (0x5F3AB0 too). Closed 2026-12-23: VC5 SP3 emits it.
- Constant-register lever: when the original holds a constant in a register and ours uses
  immediates, find a source shape with more uses of it (two `blink = 1` byte stores in an if/else +
  `break` instead of one shared call; 0x5A72E0).
- An early-out written as `goto` into the body of a later `if (!dir) x = 0;` keeps the original's jump
  into that store block instead of threading it to the return (0x451BA0).
- Reading through a pointer to the field the original anchors on (`float* pz = &a[k].z`) moves the
  strength-reduced loop pointer onto that field (0x43E7F0). Re-assigning `cur = headB_824` (a CSE
  copy) instead of `cur = first` makes the loop guard test cur's register (0x452CE0).
- Logic: 0x5A6B60 called 0x61C074 (SetBkMode) where the original calls 0x61C06C (SelectClipRgn).

## Register-colour ties: the parked-WIP study (2026-12-15)
VC6 C2 colours live ranges in priority order, `prio = sum over blocks of N_b * bw * tally`, and
**register allocation runs before FlowOpts** (cross-jumping, tail merging). Two rules follow:
- **Rule 1: cross-jumped duplicates raise priority.** A block that is later merged away still counts
  in the sum. Writing identical case/arm bodies separately raises the priority of the variables
  assigned there with zero change to the emitted code. DropId `case 2: case 3: case 56: id = 0x248;`
  as three separate bodies: id 13 -> 17 (t and the unit temp each -2), coloured before them like the
  original. Matched all six: 0x54A470, 0x549480, 0x54A5A0, 0x5426A0, 0x542800, 0x541440
  (`Scripts/c2/whatif/splitcases.py` does that rewrite).
- **Rule 2: split a hot redefinition into its own variable.** `int s = start; while (...) {...; s = c;}
  start = s;`: both have independent definitions so they aren't coalesced; the hot web no longer pays
  the live-through cost of cold blocks and the cold remainder takes the same register via the copy
  preference (0x455590: s 284 > cols temp 266, 19 -> match). A copy with a single definition is always
  coalesced away and is no lever.
- **What-if first.** Before trying source variants on a register diff, force priorities with the
  what-if allocator (docs/c2_tools.md): if forcing one named range matches, it's a pure priority delta
  (read the needed delta, then pick Rule 1/2, an earlier end of a live range, or N_b in busy blocks);
  if nothing matches, stop tuning priorities. Odd deltas only come from live-through blocks with odd N
  at loop depth 0 (why 0x5CF1F0, needing +1, is hard).
- Proven pure colour order, lever not found yet: 0x52B110 (vis > 26 or o < 24), 0x4B5320 (src >= 60 or
  s <= 50), 0x440A20 (p >= 32), 0x5CF1F0 (pl +1 over o). Mostly colour order (one forced range removes
  most of the diff): 0x433890 186 -> 15, 0x5C42D0 71 -> 13, 0x45AB50 19 -> 5, 0x4C9C30 23 -> 7,
  0x48D580/0x48D680 14 -> 4, 0x528570 25 -> 11, 0x5A6030 35 -> 12, 0x46FA60 36 -> 16.
- Cross-jump direction: the reversed-merge what-if tree (`build/c2/cjrev`, gta2_re
  `flowopt/patch_c2.py --rev`) cuts 0x402230 71 -> 21 and 0x457460 56 -> 26; next step is selective
  `--rank`. 0x403A40, 0x54B9D0, 0x4CA540, 0x52C240, 0x586820, 0x5CE750, 0x4BA6E0 are not merge order.
- Negative: ra2-decomp's `localprobe` (0..15 dead named locals at the top) is inert for our compiler
  (12.00.8804; theirs 12.00.8447 SP3) on all 141 parked functions.
- Other projects' policies worth knowing: ra2-decomp marks hand-MASM last resorts `RECONSTRUCTED` and
  lists "forcing" matches (dead locals, pads) in a REMATCH.md to replace once a natural form appears;
  reccmp has an "effective match" for register-bijection-only diffs.

## Lessons from the three largest WIPs (2026-12-16)
0x5CA7E0 1009 -> 926 (real ~39 -> 20), 0x4D70C0 1160 -> 686, 0x50A8A0 2688 -> 1911.
- **match.py's count overstates big same-size WIPs.** Relocation masks are applied at our offsets, so one
  4-byte shift early on turns every later relocated operand into a "difference" (0x5CA7E0: 926 reported,
  ~20 real). Before judging a big body, align on a register/offset-normalized stream (difflib on mnemonic +
  operand shape, call targets and image addresses folded) and count the real misses per region.
  **Fixed in match.py the same day:** `diff_count` now normalises each side on its own (ours by
  its relocation mask, the original by image addresses 0x4xxxxx-0x7xxxxx; direct branch/call
  targets folded on both; zero-displacement relocs and `fs:[0]` handled). Sum of all WIP
  distances 55,887 -> 34,806; 0x5CA7E0 926 -> ~118, 0x50A8A0 1911 -> ~493. Six WIPs rose a little
  (0x43E7F0 52 -> 80, 0x5F1F20 1635 -> 1685): the alignment now pairs different lines, and the
  extra lines are real register differences. Permuter scores before this change aren't comparable.
- **Frame slots pack by liveness, list order first.** Slots are created walking the list (size asc, refs
  desc, first reference); each local joins the LAST created slot it doesn't interfere with. To make a local
  share another's slot, give the slot owner more refs or get the local processed before the slot that would
  otherwise take it: three block-scoped `int log` locals (2 refs each) instead of one (6 refs) let `seen`
  join `grp`'s slot; a direct `(float)call()` instead of `v = call(); (float)v` removed 2 refs from `v`;
  reusing `me` as a later loop counter moved that loop's spill into me's slot (0x5CA7E0, 39 -> 20).
- **`a || b || Setup()` with one fail block vs split checks.** One `||` made the fail block a join target
  that cross-jumped into the previous Setup's identical inline block; splitting null/dc and Setup into two
  `if`s keeps two inline copies like the original (both non-whole blocks, under the merge cost).
- **Inline copies vs one `||` block for a fail tail.** Six whole-block `{ f_dc = 1; return; }` copies (Rule 1)
  made the constant 1 an ebp range (`mov [esi+0xdc],ebp`); they cross-jump into the single `||` block of
  the six Setup calls, which then lands at the end of the function like the original.
- Two-pointer link stores `a->f390 = b; a->f394 = c;` with all loads before the stores: an inline helper
  `Link(a, b, c)` (arguments evaluated first); plain stores reload through the possibly aliased member.
- A byte test the original splits into `mov al,[r+14]; cmp al,bl` (no instruction to pair with) was only
  reproduced by a volatile read (`!*(volatile unsigned char*)&p->valid_14`); recorded as forcing. Those two
  missing eax picks had kept the scratch round-robin one step off for the next 3 KB.
- Round-robin realignment, one site at a time: named argument locals (`hk = APP->f_6c; M(hk, ...)`,
  `v = APP->f_10a0`, `{ int t = ...; f = t; }`, `{ T* vv = f_1064; m->f_154 = vv; }`) each moved the first
  divergence further; check the first-diff offset after each change, not only the total.
- **Logic bug behind a 2.7k diff:** 0x50A8A0 read app +0x1DC where the original reads +0x1E0 (both
  fields exist); with strcpy made intrinsic the real diff fell from ~1355 to ~464.
- Open: VC6 ignores source position for the return layout of 0x50A8A0 (exit after the first `return 1`,
  every `return 1` jumping to its `mov eax,1`): goto-moved bodies, `if (who) {...} return 0;`, ret0
  labels, a trailing `return 0`, the cjrev tree and the SP3 compiler all give byte-identical output. The
  original keeps register re-tests VC6 threads away (0x4D70C0 `cmp edx,ebx; jne` x2), same open pattern
  as 0x5C2370.

## Lessons from the top-10 WIP wave (2026-12-16)
Distances (match.py, address-independent): 0x4BF9D0 599 -> 18, 0x4A83B0 914 -> 553, 0x4BAFB0 573 -> 156,
0x561340 568 -> 552, 0x5F16A0 847 -> 496, 0x5F0E20 1031 -> 873, 0x5F5C60 1203 -> 1005; 0x48F990 (642),
0x458960 (508) and 0x5F1F20 (1683) unchanged. No padding or volatile tricks.
- **A local read twice is a real variable; one use is propagated.** `unsigned char t` read twice per step
  (`if (BF_COST[t] > 0) ng = g + BF_COST[t]`) is spilled like the original (`mov [esp+18],dl; ... and
  eax,ff`); a single use or a pointer local keeps it in a register (0x4BF9D0, 599 -> 311).
- **Block-looking variables are often one function-scope variable.** One `ng` (24 refs) for all eight
  pushes, one `h` for four steps, one `t` for the start check and the steps; slotlog ref counts give the
  original's slot order. Splitting one byte flag in two (okW/okE) fixed the byte-slot order.
- **Rule 1 applies to switch cases:** one case per value instead of grouped cases gives a variable its
  register piece; VC6 merges the emitted cases back anyway.
- `if (n > 0) do {...} while (n > 0)` places the exit block after later goto targets; `while (n > 0)`
  lays it out right after the loop (0x4A83B0).
- **Whether a constant stays in a register depends on its number of store sites.** 0x4A83B0's 0xFE
  "blocked" stores: per-site stores on fall-through sites, shared `bad`/`bad2` labels on jump sites,
  found by a greedy per-site climb over generated variants in a scratch copy.
- A subtraction deferred past a later call (`cost[idx] - h(...)`) needs the memory operand read into its
  own variable first (`int g = cost[idx]; g -= h(...)`).
- **Separate loop cursor for a long-lived pointer parameter.** A parameter alive through a long cold
  prologue and then walked in a hot loop loses its register to the loop's variables; `char* p = src;`
  (reassigned in the loop) lets the cold entry range take ebp first (0x4BAFB0, 573 -> 159).
- **VC6 jump-threads a known-null pointer** (`o = 0` from an initialiser or `else o = 0`) into a following
  `if (o && ...)`. The original tests a zeroed register on every path; ternary, goto, inline helper,
  nested ifs, bool flag, `register` and SP3 all get threaded. Open (0x4BAFB0, ~50 of its 156).
- An `||` chain of early fails ending in `{ st->x = 0; return 0; }` moves the fail block to the end and
  makes later `return 0`s share it; a goto chain into the last inline copy keeps it inline (0x561340).
- **XAudio kernels are public decoder source.** dct36 and dct12 are mpg123 `layer3.c` (NEW_DCT9 dct36,
  DCT12_PART1/2); the DCT-32 at 0x5F1F20 is maplay's `compute_new_v`. Check candidates against the
  original's constant pool (0x62EC34 on): literals appear in first-use order, and compiler-invented
  constants (a -0.5 the original lacks) rule a source shape out.
- VC5 x87: take `in`/`out`/`ts` pointers from struct fields so the alias check keeps `in[0]` on the FPU
  stack; parenthesise `a + (b * 0.5f)` or VC5 rewrites it to `a - b*(-0.5f)`; when two buffers alias
  (dct36 out1 == out2) write the stores that read the old data first.
- **VC5 codegen depends on earlier functions in the TU:** dct12 went 485 -> 566 when only dct36 above it
  changed. Measure the whole TU after each edit.
- A VC5 compile that hangs (>12 min on a maplay-shaped DCT-32 odd half) means the source shape is wrong;
  the original's odd outputs group sums differently (p15+p11 shared by new_v[9] and new_v[11]).
- get1bit-style branches that need duplicated paths: a statement macro `XK_IFBIT(b, T, F)` (if/else)
  instead of an expression gives the original's duplicated sign stores (0x5F5C60 3888 -> 4304 B of 4337).

## Logic-check wave (2026-12-16)
Three agents checked the 62 unparked WIPs `Scripts/wip_triage.py` flagged (one-sided field
offsets, constants or calls). 6 real bugs, 56 codegen; each WIP comment now carries a
`logic-check 2026-12-16:` verdict line.
- **0x42A6E0** copied chat text with memcpy where the original calls strncpy (0x5FCB40); fixing it made
  the function MATCH (the inlined memcpy was also the source of the register/frame diff).
- **0x534940** called `__ftol` (0x5FCA14) as `int f(float)`: `__ftol` converts ST0, so the pushed float
  was ignored and the result was garbage. Write `(int)x`. 0x41BC80 (MATCH) had the same reliance on ST0
  left by `CpuSpeed_4BD830()`; now `(int)CpuSpeed_4BD830()`, same bytes. Never declare 0x5FCA14 as a
  callable function.
- **0x5D5210, 0x5DA7F0**: permuter temps `int tmp1 = pk.x;` truncated a float coordinate before a
  float parameter (extra `_ftol` + `fild`). A permuter "temp" must keep the source expression's type.
- **0x4522D0**: missing `rec->fc = 6` stores for nine chain-2 buildings and `b7c = 2` for 0xEC. Original
  bug kept: its 0x75 block calls `Add_4567F0(0xEC)`, so 0x75 is never marked placed.
- **0x4AFAC0** (regression, not logic): a `#pragma function(strlen)` after the previous function made
  this one call `_strlen`; a local `#pragma intrinsic(strlen)` restored it (254 -> 103).
- False-positive patterns, now filtered in wip_triage.py: frame size and `[esp+..]` offsets, our switch
  tables past the original's end, constant sign (`add -2`/`sub 2`/`lea [x-2]`), and call counts that
  move with tail merging/duplication/loop rotation (calls are now compared per callee; only a callee
  missing on one side is flagged). Flagged WIPs fell from 95 to 36.

## Lessons from the close-WIP wave (2026-12-17)
Three agents on the 128 WIPs at <= 20 instructions: 10 MATCH (6 of them parked: 0x577200, 0x43C1A0,
0x5C3660, 0x5AC770, 0x482760, 0x4E1AC0; plus 0x433890, 0x460FC0, 0x503350, 0x5ACDD0), 9 closer, no
forcing tricks, no logic bugs. Roughly 50 of the 128 were not reached.
- **Count a path's round-robin picks, not only its bytes.** A store or value computed on one path takes
  scratch picks even where the bytes look the same, shifting every later register:
  - 0x482760: the `n == 0` path had its own `list->count = n; return;`; sharing the store
    (`if (n == 0) Free(); else if (...) {...}`) removed one pick. A "dead" `lea r,[a+b]` next to loads
    that use `[a+b]` directly means base and CSE'd sum got different registers: fix the phase, not
    the spelling.
  - 0x4E1AC0: a setcc argument `slot(f == 2)` takes one pick more than
    `int x; if (f == 2) x = 1; else x = 0; slot(x);`.
  - 0x527B60: storing a global in both arms instead of after the join restored the phase.
  When `ralog -l` shows the pick cursor off by one, try join/split and setcc/if-else forms on the
  statements before it.
- **First function in a TU.** VC6 gives an early `return` its own inline epilogue only in the first
  function compiled in a TU. The original options-screen TU starts with the ctor 0x503350; moving it
  (and its view classes) to the top matched it with all 104 other MATCHes in the TU intact.
- **Scope of an address-taken local controls store sinking.** An array whose address goes to a call
  keeps its stores ahead of later pointer loads (alias edge) only when declared outside the block with
  the stores. At function scope it also gets a new frame slot (0x577200); at the top of the enclosing
  loop body it can reuse a dead param's slot (0x43C1A0, 0x43C410 7 -> 3).
- **Shrink-wrapping runs before cross-jumping.** A block that uses a callee-saved register written once
  per arm keeps the push at entry; VC6 merges the copies afterwards (0x5C3660, edi; same mechanism
  open in 0x594C40 with two `return 1` blocks merging after `pop edi`).
- **Named differences survive, single-use ones fold to lea.** `w = width - 2` read two or more times
  keeps `sub 2; add l` (`sub 2; inc` for +1); single-use `width - 2 + l` becomes `lea`
  (0x5AC770, 0x5ACDD0).
- **An assignment inside a condition costs one slot ref**: `else if ((speed = x) > 2.0)` 4 refs,
  `speed = x; if (speed > 2.0)` 3, enough to flip a slotlog tie (0x5ACDD0).
- **Zero-extending a byte global from the register**: `color = g; int c = g;` gives the original's
  `xor edx,edx; mov dl,al`; `int c = color` (memory local) reloads with `and 0xff` (0x527B60).
- **Defining a copy first changes param load order**: `int t = id;` before the other locals moves the
  param load to the top; then check with the what-if allocator whether only priority is left
  (0x5539E0/0x553A80: pure priority, no natural lever yet).
- **Re-check permuter edits against the original.** 0x5E7330's permuter swap of two loads cost 5
  instructions in one loop (11 -> 6 when reverted); 0x5D5210/0x5DA7F0 had type-changing temps.
- Open shared pattern (0x50A060, 0x48C240, 0x5A3E70): a field tested through the CSE temp, then a
  register copy made and later reads going through the copy; ~10 spellings and what-if found no hit.

## Lessons from close-WIP round 2 (2026-12-17)
Two agents on the 52 WIPs round 1 didn't reach (all but one parked): 3 MATCH (0x42C2A0, 0x488160,
0x459C90), 4 closer (0x5AEAA0 20 -> 4, 0x528570 7 -> 6, 0x52C930/0x52CB90 4 -> 2), no forcing, no logic bugs.
- **Store chaining: the scheduler's per-base alias location list** (gta2_re docs/matching_quirks.md,
  "The scheduler tells field stores apart per base pointer"). C2 gives distinct location bits only to the
  last 31 distinct `[base+disp]` locations of a base pointer (first-appearance order); earlier ones share
  bit 31 and are chained. Stores through another base (a sub-object's inline member, a pointer local)
  alias `this` stores via points-to intersection and chain too. Symptom: constants or `mov ecx,this`
  scheduled differently around a run of field stores. Diagnose with the `alog` C2 variant
  (built in build/c2/alog: `cd build/c2/_root && Scripts/x87_sched/alias_log.py`, then
  `Scripts/c2/c2.py raw alog <tu>`; list each base's `@D` location bits).
  - 0x42C2A0: +0x20BC was this's 32nd location; the case-6 GUID copy through `TCommGuid* g` took one
    location off the list -> MATCH.
  - 0x488160: +0x88..+0x94 and +0x98..+0xAC as sub-objects cleared by inline `Clear()`/`Reset()` members
    chain like the original -> MATCH. Same mechanism as the B52CD90x inline-ctor trick; a
    {+0x20C,+0x210} sub-object fixed `or eax,-1` in the 0x52C930 ctor trio.
  - Not every pointer local or inline member is a new base: `T* l = &list_1054;` and an inherited inline
    `Clear()` still counted as `this` locations (0x571B70); a member of a non-derived struct
    (`pos_1078.Zero()`) and `int* p = &f1090` came off the list. Check in alog.
- **Combine partial fixes back to the plainest source.** 0x459C90 had two separate partial fixes from
  earlier waves (no count guards; case 1 sets ret and breaks); together they matched. A small script
  pasting variant bodies into a scratch copy tested 16 combinations in a minute.
- **A missing sign extension shifts later scratch registers.** `int left = (short)rows;` gave the
  original's `movsx eax,ax` and fixed the inner loop's rotation 16 instructions on (0x5AEAA0 20 -> 4).
- **A named constant keeps `add r,-c`.** `half = 12` used as `sx0 - half` twice gives `add ecx,-0xc` +
  `lea [ecx+0x18]`; `bx = sx0 - 12` gives `sub`; literal `sx0 - 12 + 24` folds to `sx0 + 12` (0x528570).
- Open, same as 0x4BAFB0: VC6 jump-threading a known value past a guard (0x5AEAA0's rows=1 arm).

## Round-robin picks (C2 study, 2026-12-17)
Question: the original's scratch-register rotation is one step ahead/behind ours. Which constructs take a pick,
and how to add or remove exactly one without changing the logic? Tool: `Scripts/c2/pickdiff.py` (docs/c2_tools.md
"pickdiff"). Probes: `build/study/rr/t2..t5.cpp` (scratch, not committed), each construct between two
`sink(p->a + p->b)` markers, read with the ranames log.

**Prior art.** gta2_re (`refs/gta2_re/Scripts/regalloc/README.md` "The rule (local temps)", "Which values get colour
live ranges"; `docs/matching_quirks.md` "Expression temps rotate", "Which values are round-robin temps";
`Scripts/flowopt/README.md` "Code generation order") reversed the forward allocator on our exact C2 (12.00.8804):
copy hint, else eax/ecx/edx from a per-function cursor, else first free; every IL temp is one pick; a local that
reaches another block is coloured instead; merged-away blocks keep their picks. c2scope
(https://github.com/NoahBPeterson/c2scope, `docs/c2/regalloc.md` §6, for cl 13.x-15.x, not 12.00) adds: the cursor
is set past the register **taken** (a forced pick re-synchronises the phase), and a per-block backward
"Riscify" pass with its own cursor. Both rules hold here (checked with new ranames hooks). swgb-recomp,
aoe2-decomp, isledecomp/reccmp, decomp.me, decomp-permuter and th08 have nothing concrete on this.

**Two allocators.**
- **rr picks** (`ralog -l` `@L rr`): forward over the IL in codegen (block) order, one cursor per function, scan
  eax, ecx, edx from the cursor skipping busy/conflicting registers, cursor := the entry after the register taken.
  A pick from cursor ecx while ecx is reserved (the vcall `this`) takes edx and moves the cursor to eax: one forced
  pick advances it by two and re-synchronises any earlier drift.
- **split loads** (`@S`): after allocation, each block is walked bottom-up; the memory operand of an
  add/cmp/test/push-class instruction is loaded into a register (`mov ecx,[esi]; add eax,ecx`, `mov eax,[f]; cmp
  eax,2`). Its cursor is reset per block and set by every candidate instruction below (even `add esp,4` pops and
  `push reg`), and it prefers registers the function already uses. A split register that differs is a per-block
  question (what is below it in the block, what is live there), never the rr phase.

**What takes an rr pick** (probes; L = line of the construct):

| construct | picks | notes |
|---|---|---|
| `a + b` of two fields, result passed/stored | 1 | the second load is a split, not rr |
| a field/param/global pushed or stored elsewhere (`sink(p->c)`, `g1 = g2`, `sink(f)`) | 1 each | `f2(g1, g2)` = 2 |
| pointer chain `p->n->a` | 1 per level | `p->n->m(3)`: the `this` load into ecx is no pick |
| byte/short load or extension (`p->by`, `(short)x`, `p->sc`) | 1 | movzx/movsx or `mov cl,[m]` |
| array element `p->arr[n]` (load) | 1 | the store `p->arr[n] = 3` takes none |
| `&local` argument | 1 | `lea r,[esp+x]; push r` |
| virtual call | 1 (vptr) | conflicts with ecx: from cursor ecx it takes edx (forced) |
| materialised setcc: `f(x == 2)`, `f(!n)`, `f(Is2(n))` | 1 | the f load is a split |
| constant-arm ternary `n ? 3 : 5` | 1 | branchy `n ? p->c : 5` into a local: 0 |
| shift `p->c << n`, `p->c >> 3` | 1 | |
| single-block local `int t = p->c; sink(t);` | 1 | forward-substituted: same as `sink(p->c)` |
| inline getter / copy-through inline | same as the expression | the inline boundary adds nothing |
| duplicated tail copies (`if (n==1) { sink(x); return; } if (n==2) { sink(x); return; }`) | per copy | kept even when cross-jumped away |

**What takes none:** a constant (stores, pushes, `mov r,imm`); a call result used directly (copy hint eax, `pref`);
an if/else-assigned local (`pref`); a local reaching another block (coloured); a compiler temp (CSE address,
`i*3` copy: coloured); a compare of memory with a constant (`if (g1 == 3)`, `p->c > 3 && p->d < 5`: split); a setcc
that only feeds a branch (`int on = x != 0; if (!on)` folds back to a jump); a switch index (param/CSE temp:
coloured; a byte selector is a `pref`); x87 values and `fnstsw ax`; `neg`/`inc` on a coloured variable; dead code
(`if (0) sink(z)`: removed before allocation); dupB copies (made after allocation). A destination that merges with a
dying source (`mov eax,[eax+4]`) is logged as a pick only when the scan happens to land there.

**When:** IL order within a block, blocks in codegen order (RPO + loop sink, gta2_re), which can differ from source
order: a goto target written last is generated where it is laid out. Deletion never gives a pick back after
allocation (cross-jumping, dupB, tail merging); only deletion before it does (dead code, forward substitution,
setcc folding).

**Drift -> spelling** (drift = original cursor - ours; +1 = the original made one pick more before the break):

| need | spelling (logic unchanged) | evidence |
|---|---|---|
| +1 | setcc argument `f(x == 2)` instead of if/else temp | probes; 0x4E1AC0 (reverse) |
| +1 | explicit per-site copy of a shared tail/goto target (merged later, picks stay) | 0x5223E0, 0x5B9240, 0x5A5840, 0x488930 |
| +1 | read the field/global again instead of a cross-block local (`int t = p->f; if (..) ..; g(t)`) | probes (Q_local1/2); 0x48CF00 |
| +1 | pointer chain instead of a cached pointer variable; byte/short read or sign extension | probes; 0x5AEAA0 (`(short)rows`) |
| +2 / forced | one more vcall vptr pick from cursor ecx moves the cursor by two | 0x5A78A0 variant (final pick fixed, copy not merged) |
| -1 | if/else into a local (copy hint) instead of a materialised setcc argument | 0x4E1AC0 (matched), control below |
| -1 | one shared store/call at a join instead of per-path copies | 0x482760, 0x527B60, 0x5162E0 |
| -1 | a named local that reaches a second block instead of re-reading memory (coloured) | 0x48E790, 0x48DA30 |
| -1 | call result directly into the use (`f(g())`: copy hint) | probes (P_callret) |
| -1 | compare memory with a constant directly instead of loading it first (split, not rr) | probes (R_test) |
| order | change the codegen order of the arm that holds the picks (fall-through vs goto arm) | gta2_re 545AF0; did not move here (0x5866B0) |

Mod 3: -1 = +2. When the window between the last in-step pick and the break holds no pick of ours, "one fewer"
must come from the in-step statement itself or the original made two hidden picks.

**Validation** (pickdiff verdict; the fix tried; distance before -> after):

| WIP | pickdiff verdict | tried | result |
|---|---|---|---|
| 0x5A78A0 | break at the final `SetRedraw_20` vptr, -1 (needs cursor eax), window after the Contains_CC args empty | per-arm `Refresh(); SetRedraw(1); return;` copy (+1 forced vptr pick) | final vptr eax like the original, but the copies differ in register so they no longer merge (2 -> 8); reverted |
| 0x5866B0 | break at the `V_E8` vptr, -1, window empty after `V_54(1)` | inverted if (else-arm first in source) | codegen order unchanged (14 -> 14) |
| 0x58EA60 | break at the first `Show_14` vptr after GetStr, -1 (window empty); a second at the Font colours (L159) | `int on = ... != 0; if (!on)`, if/else flag, `== 0` | setcc folded into the branch, no pick (17 -> 17 each) |
| 0x45BFD0 | break at the sprintf `lea buf`, -1, window empty after the Latency call | none found in the table (no pick to remove) | open |
| 0x5D1C80 | break at `total_1C = s - it->value + total_1C`, +1, window = the player loop (one pick gone: merged) | per-arm copy of the total update, players load moved, `d` local, `continue` arm | 5 -> 59 / 86 / 5 / 5 |
| 0x5782D0 | break at `g->f100 = (short)s->f4`, +1 (the original's `movsx eax` = one pick more, or a merge with the dying `s`) | (prior waves: sid/sf locals, f100 first, 15 permute rounds) | open |
| 0x52A460 | no rr break: `u` (coloured) is edx in the original, ours eax; picks follow | - | colour-pass, not rr (matches its park note) |
| 0x44E450 | no rr break: one pick is esi in the original (all three scratch busy there) | - | busy set, not phase |
| 0x4356F0 | no rr break: the `n > 0` test's split load is ebp in the original (first call of its block) | - | per-block split rule, not rr |
| 0x4C0F90 / 0x4C1240 | no rr break; one split load differs | - | split/SIB (matches the parked SIB key note) |
| control: 0x4E1AC0 with `slot_10(f == 2)` | break right after that statement, -1, the in-step setcc picks listed, first spelling "if/else into a local" | the matched if/else form | 4 -> MATCH (known) |

**The goto-join trick (0x5866B0, commit 30d7650d, 2026-12-17).** To supply hidden rr picks where the window
between the last in-step pick and the break holds none of ours, duplicate the tail statement(s) the arm executes
anyway at the end of that arm and jump to a label placed after the surviving copy:

```c
    if (cond) {
        A();
        V_54(1);
        V_1C(n);          // duplicate of the tail the path executes anyway
        goto done2;
    } else {
        ...
    }
    V_1C(n);              // surviving copy (shared tail)
done2:
    return 2;
```

VC6 cross-jumps the two identical copies away (no code-size change, layout preserved), but the vptr pick (or
whatever rr pick) of the dead copy is allocated *before* cross-jumping and still advances the round-robin
cursor. That is the hidden pick pickwhatif saw. The copies must allocate to the same registers to cross-jump:
a single statement at the end of an arm whose operands don't depend on the arm's locals is ideal; a copy that
picks a different register from the surviving copy breaks the merge (see 0x5A78A0's earlier per-arm
`Refresh(); SetRedraw(1); return;` attempt, 2 -> 8). The label goes after the surviving copy so the join is
plain C and the logic is unchanged. Template diff: `git show 30d7650d` (0x5866B0: then-arm `V_1C(n); goto
done2;`, label `done2:` after the shared `V_1C(n);`, pick at `V_E8` drops -1, 14 -> MATCH). Variants worth
trying: duplicate the target call or the call right before it in each branch/early-exit path; duplicate two
statements; put the copy before a `return`; combine on two paths for two hidden picks.

Verdicts: pickdiff names the statement window and separates rr phase breaks (6 of 11) from colour, busy-set and
split-load diffs (5 of 11), which earlier park notes had all filed as "one pick off". The table gave no new match:
on the five real phase breaks the window either holds no pick of ours (0x5A78A0, 0x5866B0, 0x58EA60, 0x45BFD0: the
original needs two hidden picks or a different busy set) or the obvious single-pick edits change more than one
thing (0x5D1C80).

Open / next: (1) the "two hidden picks" windows: list which merged-away shapes give exactly two picks with the same
registers in both copies (a cross-jump only merges identical copies, so the extra copy must land on the same
registers); (2) a what-if C2 hook that adds/removes one rr pick at a chosen `@L` index (like `raforce.py` for
priorities) would turn the verdict into a yes/no before any source search; (3) the split pass's busy set: log the
live registers at each `@G` to explain 0x4356F0-style splits.

**pickwhatif validation (2026-12-17).** `Scripts/c2/pickwhatif.py --scan` (docs/c2_tools.md "pickwhatif") compiles
the TU with the rr cursor shifted at every rr pick (and every pair in a window round the break) and scores it. All
six phase-break WIPs match under a shift, so all six are pure round-robin count (or pick-kind) problems: no colour,
busy-set or split difference is left once the cursor is right. Open items (2) and (3) above are done (the hook;
`@U` busy sets in `pickdiff -s`). Singles/pairs that match, in pickdiff's numbering:

| WIP | dist | hit (the only one in the scan) | where | spellings tried (distance) | verdict |
|---|---|---|---|---|---|
| 0x5A78A0 | 2 | single `@5-1` | before the final `SetRedraw_20(1)` vptr; a shift at the Contains_CC arg picks (1-4) does not match | (earlier waves: per-arm tail copies, parent local, ternary) | the original makes two more rr picks (or one forced) after the Contains_CC args, where ours makes none: hidden picks |
| 0x5866B0 | 14 | single `@3-1` | before the `V_E8(0)` vptr, after the then-arm `V_54(1)` vptr | shared `V_54(flag)` 33, then-arm `V_1C; return 2` 40, goto join 14, task local 14, switch on the task 19 | one fewer rr pick (or two more) between the then-arm vptr and V_E8 |
| 0x58EA60 | 17 | single `@10-1` | before the first `p_810->Show_14(0)` vptr; the Font-colours break (pick 13) is its echo | (earlier: setcc flag forms, all folded) | one fewer / two more after the GetStr chain |
| 0x45BFD0 | 2 | single `@3-1` | before the sprintf `lea buf`; pick 2 (the `g_664520` load, which pickdiff maps as `gone` but is in step) must stay | state local 43, `buf` vs `&buf[0]` 2, a text-panel local 2 | two more rr picks (or one forced) between the Latency call's global load and the lea: hidden picks |
| 0x5D1C80 | 5 | single `@7+1` | before the delta temp of `total_1C = s - it->value + total_1C` | no `q` pointer 35, float local 44, `old` local 5, early return 5 (and close2's ten forms) | one more rr pick between the player loop and the delta |
| 0x5782D0 | 2 | pair `@2+1 @3-1` (no single) | `g->f100 = (short)s->f4` alone | (earlier: sid/sf locals, short reads, setters, 15 permute rounds) | the original's movsx takes eax without moving the cursor (a dying-source merge, not an rr pick): pick kind, not count |
| control 0x4E1AC0 `slot_10(f == 2)` | 4 | single `@15-1` (+6 redundant pairs) | the pick after the setcc statement | the matched if/else form | MATCH (known) |

No source fix found in this round (nothing committed in Source but the verdict lines). What the hits add over
pickdiff: the window is proved (a shift just before pick N matches, one at the previous rr pick does not), the
busy set is ruled out, and "differs in kind" (a pair N+1 / next-1) is told apart from "differs in count". Open: the
"two more" windows (0x5A78A0, 0x45BFD0, and the mod-3 reading of 0x5866B0 / 0x58EA60) need a construct that makes
two rr picks (or one forced from cursor ecx) and leaves no trace in the original's bytes after allocation.

**Scan of the close WIPs (2026-12-17, `Scripts/c2/pickscan.py`, docs/pick_scan.md).** 122 WIPs at <= 20 instructions
(50 triage "registers" first, then 72 others; 96 parked): 9 single hits (8 parked), 1 pair (0x5782D0), 22 "closer"
(a shift lowers the distance but does not match: an rr miss plus something else; nearest 0x5A3E70 6 -> 2, 0x58B050
11 -> 2, 0x546CC0 5 -> 3, 0x486210 9 -> 3), 90 "no" (76 of them have no rr phase break at all in pickdiff). Of the 50
"registers" WIPs only 7 are pick-count problems: most one-register WIPs are colour order, busy set or split loads,
not the rr count. New singles beside the six above: 0x5D1B90 (`@7+1`, the same delta temp after the player loop as
0x5D1C80), 0x401930 (`@54-1` at the SetState(0xE) vptr after Poll_10's vptr), 0x54CDE0 (`@10+1` at the Clear_422240
id load: one pick is enough, against its W8 note) and 0x5AF320 (`@3-1` inside the clip `y + hi > bottom_198`). Hit
shapes: vptr loads of a virtual call (4: 0x5A78A0, 0x58EA60, 0x5866B0, 0x401930, all "-1", i.e. one fewer or two
hidden picks right after an earlier vcall/call), the delta temp after a loop (2, "+1"), one byte load after a loop
(+1), one `lea` buffer after a call (-1), one lea in an add/compare (-1). The vptr "-1 after a call" shape is the
common open construct.

## Lessons from the big-WIP wave (2026-12-17)
Agent big_1 (21 WIPs > 100 instructions): 0x44F1D0 118 -> MATCH; no other list member moved (the rest are
colour-pass, x87 scheduling or block-placement problems already described in their WIP notes).
- **difflib inflates repeated blocks.** 0x44F1D0 has five near-identical resolution blocks; once one
  instruction per block differs, SequenceMatcher pairs block 2 with block 3 and the distance jumps (the
  uniform, correct source went 118 -> 293 while the multiset "structure" part fell 15 -> 5). The permuter's
  earlier "gains" there (ternaries in two of the five blocks) only bought alignment. On repeated code,
  compare block by block (same jump structure, same constants) before trusting the number.
- **The original's in-body switch tables count as differences.** 0x5CA7E0's 118 is ~10 real instructions:
  match.py strips our appended tables but decodes the original's (inside the catalog size) as junk.
- **pickwhatif first, then the spelling.** On 0x44F1D0 `pickwhatif --at 182 --shift 2` gave 293 -> 37
  before any source change; the window was one statement (`(*pp)->fill_bg_f4 = 1;`), and a block-scoped
  `{ T* p = *pp; p->fill_bg_f4 = 1; }` removed exactly that pick (293 -> 21).
- **`a = b; a += c;` gives the original's copy-then-add.** `ff08 = fe78 + fe74` with fe78 still live
  compiled to `add edx,eax` (result merged into the dying fe74 register); the original's
  `mov ecx,eax; add ecx,edx` came from `s->ff08 = s->fe78; s->ff08 += s->fe74;` (both operand orders match).
- **A just-stored constant passed as an argument:** the original pushed the constant register for
  `Set(..., 0x24, 0x24)` right after `fe58 = fe5c = 0x24` stores; passing the fields reloaded them. Use the
  literal when the original's push is the constant's register.
- autowhatif on 0x4AFAC0: forcing one named range's priority (text `x`, 123 -> 119) gives 103 -> 47; the
  lever in source is still open. Slots shared by two lines' locals (text/text2 both at [esp+0x10]) are
  liveness packing, not one variable: merging them made it worse (117).

Agent big_0 (24 WIPs): 0x4284B0 105 -> MATCH; closer: 0x5A2800 104 -> 85, 0x58C420 135 -> 117, 0x534940
102 -> 95; logic bugs re-fixed in 0x5D5210 and 0x5DA7F0 (244 -> 253, 144 -> 149); no forcing.
- **Read the real diff, not the count.** Our switch byte-index tables disassemble as junk past the body, and
  a 2-byte shift misaligns them: 0x4284B0's 105 was one load-order difference (fixed by writing the clamp as
  `p = a - off > p ? a - off : p`), 0x5A2800's 104 three real lines, 0x429A50's 413 one rr pick.
- **Head merging exists.** Two if/else arms that both start `{ *cursor = 3; *help = base + K; }` compile to
  the original's shared prefix (base load and cursor store above the branch); a ternary or a local `h = base`
  does not (0x5A2800).
- **`push a; jmp; push b` in the original = two whole calls in source.** VC6 cross-jumps the identical call
  tails, leaving only the differing pushes in the arms. A ternary argument gives setcc (`neg/sbb/and`) or a
  register select instead (0x58C420: `V15C() == 1 ? o : 0` and `cond ? 0x6e : 5`, both now two calls).
  Scan the original for that push/jmp/push shape before permuting.
- **Permuter temps come back.** A later permute round re-added `int tmp1 = pick.x` in 0x5DA7F0 after the
  logic check had removed it, and the same truncation existed for pk.y in 0x5D5210. Never accept a
  `T tmp = expr` whose type differs from expr's; grep permuted bodies for `int tmp` next to float fields.
- **Permuted shapes that win on count can be the wrong structure.** 0x4C7900 (five SetFrame copies for one
  original call, `?:` for a branchy if/else) and 0x49CF60 (if/else stores for a materialised bool) both
  score better than the original's shape only because a register question elsewhere is open; their WIP
  notes now say what the original looks like.
- `unsigned char` field tested `<= 0` gives the original's `test bl,bl; ja` (0x534940).

## Lessons from the big-WIP wave (2026-12-17)
List 2 (19 WIPs over 100 instructions): 0x4F4920 195 -> 10, 0x4D70C0 188 -> 25, 0x543ED0 101 -> 39,
0x5C56B0 361 -> 315; no MATCH, no logic bugs found, no forcing.
- **Run `pickwhatif --scan --no-pairs --before 400 --after 400` on every big "registers" WIP first.** It
  takes a minute and says whether one rr shift is worth anything: three of the four gains above came from
  windows it pointed at; on 0x4E6C30, 0x4E03B0, 0x4BAFB0, 0x492F80, 0x543560, 0x404850 and 0x588560 no
  single shift saved more than 16, so their misses are colour, slots or layout, not the rr count.
- **A pointer local for field stores through an array element.** `f_1074[N]->f_2e4 = 100` reloads the
  element into an rr register; the original's `mov eax,[esi+X]; mov [eax+2e4],..` on every site (always
  eax, or the dying `&a[i]` register reused: `mov edi,[edi]`) is a block local, `{ T* b = a[N]; b->f = v; }`:
  a local takes the first free register or merges with the dying source, no rr pick. Fixed 26 sites in
  0x4D70C0 (188 -> 27) and 2 in 0x4F4920. When the original loads the element once for several stores,
  the local holds all of them (0x4E4CE0's hotkey block; there it moves the zero register, still open).
- **`int dd = g_6645c4->drawArea_6C;` before the screen-ctor setup call** (as in the matched siblings
  0x4D3C60, C_vt625008): two rr picks the inline expression lacks (0x4F4920 197 -> 65).
- **Head merging needs both arms on the same register.** 0x543ED0 case 6 loads `this`'s vptr once above
  the `work_44 > 0` test: both arms' vptr loads picked edx and were hoisted. That needs the SetTarget arm
  first with its own `SetState(3); break;` copy so the 7-arm's pick comes after it in codegen order
  (101 -> 39); a goto label or a shared post-if SetState(3) keeps the arms on edx/eax.
- **Address-taken locals take a param home only when their scope starts after the param's last use.**
  0x5C56B0 case 0x6F: `void* objs; int n;` declared at the top of `if (sel)` (Find_130 still reads x/y)
  got own slots; declared inside the `obj || Pick(...)` block (with the `special:` tail moved in) they
  share x/y's homes like the original: frame 0x28 -> 0x20 (361 -> 315).
- **Permuter leftovers cost picks.** 0x4F4920's `fp1 = &field_20->field_00` made the first rr pick of the
  function; dropping it (+2 alone) was what let the later fixes line up. Check the first pick in pickdiff.

## Guided search and the block distance (2026-12-17)
**blk.** match.py now reports `blk` (docs/c2_tools.md "match.py blk") beside the flat count and ranks by it.
The flat count overstated big bodies by switch-table junk and difflib misalignment: sum over WIPs 27136 ->
22497 blk; 0x4FF020 (255) is one SIB order, 0x5A2800 (85) and 0x5C4880 (55) were 2 and 4. On 0x44F1D0's
history the "293" uniform version is blk 129 against 115 for the older 118 version: the rr-shifted registers
after one pick are real lines, not alignment. Judge a WIP by `--blk` output, not the flat diff.

**Guided search** (Scripts/guided_search.py) over 324 WIPs (all but C_vt61CE24.cpp and the local agent's
three): mutations of the statements around the first blk differences, singles then pairs, greedy rounds.
6 MATCH: 0x5C4880 (a declaration moved: both ftols before the player_fc load), 0x457EC0 (copy-then-add,
parked), 0x5BB930 (an arm ending with its own copy of the shared tail call + return, parked), 0x402230
(an early `return 0` -> goto the final one), 0x42D6C0 (two ternary strcpy args -> if/else of whole calls),
0x5027B0 (full arms: the shared `name = 0` store in both arms, parked). Big drops applied: 0x5E1470 54 -> 1,
0x53F670 93 -> 47 (sink a per-arm Notify after the if/else), 0x5A0640 43 -> 15, 0x5BFD10 29 -> 6, 0x5DFF50
8 -> 2, 0x53ECA0 9 -> 1, 0x588560 61 -> 40, 0x507F10 14 -> 7; the rest is in docs/guided_search.md.
- **Tail shape is the strongest lever.** goto_join / ret_goto / full_arms (the same statement or return
  written once more on one path, or one fewer time) made 4 of the 7 matches. VC6 cross-jumps the copies, so
  the bytes don't show the source shape, but the picks, the shrink-wrapping (0x5BB930's `push esi`) and the
  constant registers (0x5027B0's -1) do. When the original has a shared tail, try both "copy in the arm"
  and "jump to the other copy" before anything else. The goto results usually have a plain spelling:
  `break` out of a switch to the final return, `return` instead of goto-to-end, both arms written out.
- **Ternary arguments are two calls** (0x42D6C0, again after 0x58C420): scan for `?:` in call arguments.
- The search finds what is *near* the first difference; WIPs whose difference is colour order, slots
  (0x4FF020 SIB ids) or x87 scheduling did not move (287 of 324 "no").
- Hits by kind (run 2, best edits): swap 9, ret_goto 8, goto_join 7, tern_split 4, ptr_local 4, cmp 3,
  copy_add 2, if_swap 2, assign_cond 2, one each of inline_local, comm, full_arms, drop_temp, narrow.
  Generated most (comm 1284, split_decl 1090) hit least: next time weight the tail-shape kinds.
- The logic guard (calls and fields/immediates per candidate) rejected 326 of 12k candidates; check its
  reason before trusting a drop that changes call counts.

## Priority levers: which source edits move a live range's priority (2026-12-17)
Study set: the `match` hits of docs/prio_scan.md (the scan forced each range's priority and found 13 WIPs where
one forced order gives distance 0). Each edit below was compiled in a scratch copy with the logging C2 and the
range's priority read from the colour log (first pass, its highest web); the manual probes are on the named WIPs,
the "search" rows are the first-round singles of `guided_search.py --prio` over the 42 match/closer WIPs (813
candidates; 53 moved a target priority at all). Rule of thumb from the mechanics (docs/c2_tools.md "ralog"):
prio = sum over blocks of N_b * 2^depth * (2 per reference), minus 1 per block the range is only live through.

| edit | example | effect on the range |
|---|---|---|
| **compare the expression, don't read-modify the variable**: `x = a; if (x <= b) x = b;` -> `if (a > b) x = a; else x = b;` | 0x440A20 c, 0x57D850's inlined Grow nc | **-8** (31 -> 23): one def+read pair gone; MATCH / 10 -> 3 |
| **default + conditional override -> assign in both arms**: `s = src; if (k) s = f();` -> `if (k) s = f(); else s = src;` | 0x4B5320 s (search: both_arms) | **-10** (59 -> 49); its source src -15 and dst -14 (their last use moves into one arm) |
| the same for a second variable of the same if (`d = dst`) | 0x4B5320 | s -4 only (s 53, src 46) |
| drop one top-level use (`ys = xs + m` instead of recomputing from n) | 0x43C410 n | -26 (104 -> 78; busy entry block, N=13) |
| re-read a field instead of a single-def local, one use (`tw` -> `width_184`) / all uses (inline_local) | 0x45AB50 yb, 0x4E7CA0 id | -12 / -3 (the local's own range disappears; neighbours' N_b change) |
| name a call argument (`Get(Unit(u))` -> `int id = Unit(u); Get(id)`) | 0x43C410 u, 0x4F3B70 | +4 / +12 (a new block-level value next to the use) |
| cache a loop bound (`cnt = g.count; u < cnt`) | 0x43C410 u | +10 (and the loop changes shape: blk 3 -> 19) |
| one more read inside a loop (`i < c && c > 0` bound) | 0x440A20 c | +8 (2^1 * 2 * N) |
| operand order of a guard (`b > 0 && p` for `p && b > 0`), drop a redundant `b > 0` before `for (i < b)` | 0x57D850 p | +2 on the guard web (59 -> 61), b +2 |
| commutation / compare operand order (`a + b` -> `b + a`, `x == 2` -> `2 == x`), swap of independent statements | search: comm 8/145, cmp 3/127, swap 15/125 | 0 for most; +2..+12 when the IL order changes N_b of a block (no code change in 15 of 26) |
| cross-jump copies (goto_join, full_arms: a statement written once more on one path) | search: 7/66 | +2..+12 (Rule 1 of "Register-colour ties": deleted copies still count) |
| `T x; x = e;` instead of `T x = e;` (split_decl) | search: 1/172 | 0 (one outlier -100: a temp that became a named web) |
| **no effect** (0, same code): statement order of independent declarations; `!x` / `x == 0` / `x != 0`; `if (!o) return; {..}` vs `if (o) {..}`; nested `if` vs `&&`; `while` vs `for`; loop counter declared outside the loop; one variable for two loops (separate webs anyway); a single-def copy `T y = x;` (coalesced); a copy for one loop (`m2 = m`); a redundant extra test (`o && r > 0`); `v = table[i]` in a loop; `this` cast to a local; else after continue; ret_goto (0/38), ptr_local (0/7), narrow (0/18) | 0x52B110, 0x52E380, 0x4A1500, 0x43C410, 0x57D850 | 0 |

What this means for the remaining hits:
- Priority moves in steps of 2*N_b*2^depth, so a lever is a change in the **number of references** in a block or
  in **how many blocks the range lives through**. Syntax that C1 normalises (spelling, order, scope) never moves it.
- The two levers that matched or nearly matched (read-modify -> compare; default -> both arms) change the
  def/use structure of the range itself. Try them first on a `match` row whose range has a default plus an
  override, or a `x = a; if (x ..) x = b` clamp (the Grow/clamp idiom recurs: other TUs already use the
  `(cap + 32 > n) ? cap + 32 : n` form).
- Most hits need a priority step the edits above overshoot (0x4A1500 this -2, 0x4B8FA0 y -1, 0x5CF1F0 pl +1,
  0x52B110 o -2): odd or small deltas come only from live-through blocks (one block more or less on the path of
  the range), i.e. from where a return or a test sits, not from spelling.
- A forced priority is a diagnosis, not a target value: in 0x4B5320 the search reached s = 55 (the forced value)
  and still had blk 12, because the same edit moved src too. Read the competitor's priority after each edit.

### Prio hits, round 2 (2026-12-17): flip the order against the competitor
The 11 single-range hits of docs/prio_scan.md were worked against their competitor (docs/c2_tools.md "usediff and
the competitor order"; every try is in build/study/prio_hits_log.txt). Results: 0x52E380 MATCH, 0x43C410 3 -> 2,
nine unchanged.
- **Raise the competitor, don't lower the target.** Both wins raised `this` by naming a call argument or dropping
  a use of a local in a block where `this` is referenced several times: 0x52E380 `int id = field_1c4 - 1;
  GetObject(id)` (this 40 -> 46 over the loop pointer 44, MATCH); 0x43C410 `ys = ... + cmd[2]` instead of `+ m`
  (this 7 -> 9 over u 8). A named argument raises every range referenced in that block by 2*bw per reference,
  so it moves the range with the most references in the block (usually `this`) furthest.
- Edits inside the loop or block both ranges live in move both by the same amount (0x43C410 `int id = Unit(u)`:
  u and this +4 each; 0x5CF1F0 o++ in the test: pl and o both 38). Look for a block only one of the two touches.
- A store between a load and its reuse breaks the CSE: 0x5CF1F0 flips (pl 50 > o 34) when `count = 0` moves after
  the cursor init, but the store makes the second `pl[0]` a reload (13). A redundant `pl = players_4c` before
  loop 2 is CSE'd away and only turns pl into a CSE temp with the same priority.
- Copies coalesce: `TSedTrig* t = e` per iteration or before the loop (0x518C20) and `rr = r` both-arms forms
  (0x52B110) leave every priority as it was.
- Ties from argument pushes (0x4B8FA0 y/x: M_4A1D50(x, y) loads y first) and split pieces (0x4A1500 `this`)
  did not move with any source form tried.

## Lessons from the blk-near run (local agent, 2026-12-18)
The local agent worked the open WIPs closest first by block distance, one edit per try (every try is in
build/study/blk_near_log.txt, about 340 lines; the per-function summaries are in the WIP comments).
Result: 3 MATCH (0x576120, 0x514980, 0x452CE0), about 15 kept drops, about 40 functions recorded as no drop.
- Edits that moved a lot: loop form (0x576120 `while` with the guard in front, 24 -> 2, then MATCH); computing
  a value in source order before its user (0x53D0E0 `x0` before `cy`, 34 -> 1); inlining the success tail
  into the success arm (0x5207B0 Lock tail, 31 -> 4); a ternary split into two whole calls (0x588560 40 -> 29);
  a pointer local for a repeated base, with loop counters scoped per loop (0x5F8DC0 `sb`, 54 -> 39).
- **A WIP edit can break a MATCH elsewhere in the same TU.** 0x5F3380's do-while resync (blk 17 -> 16) changed
  0x5F6D60 later in xaudio.cpp (VC5) from 78 to 80 bytes; it was committed after a TU-only check that was
  misread, and reverted (b9228473). Always run the full `Scripts/match.py` and confirm `[N/N]` before a commit,
  WIP drops included.
- A drop with a growing flat count is acceptable for a WIP when blk falls (0x53FE60 switch_ret: 40 -> 28,
  flat 46 -> 78): blk counts blocks, the flat diff counts every shifted instruction after the first change.

## Lessons from the close-WIP wave (2026-12-18)
Result: 1 MATCH of 14 (0x53D0E0); the other 13 (blk 1-9) are parked with their blocker in data/parked.json.
Near misses at this distance are mostly one internal C2 decision (which tail-merge copy survives, one block's
placement, one register pick); syntax that keeps the flow graph compiles to the same bytes.
- **`mov r16, ax` after `__ftol` = a short CSE temp, not a named short.** 0x53D0E0 had `short cx = (short)u->x_38;
  x0 = cx - 3; x1 = cx + 3` and got `mov edi,eax`; the original's `mov di,ax` came from no `cx` local at all:
  `x0 = (short)u->x_38 - 3; ... x1 = (short)u->x_38 + 3` (C2 CSEs the conversion as a short-typed temp and copies
  it 16 bits wide) -> MATCH. A named narrow local is coalesced with the int ftol result; a 16-bit register move
  in the original means the value was only ever an expression.
- A movsx into the dying base register (0x5782D0 `movsx eax,[eax+4]`) can come from a coloured variable rather
  than an rr pick: reusing an existing local (`id = (short)s->f4; g->f100 = id;`) reproduced it, but then the
  rr cursor lags by one for the next statement. pickdiff's "+1 pick" can mean "non-rr pick here AND one more rr
  pick elsewhere"; check the pick after the fixed one before keeping such a form.
- **Block layout follows the flow graph, not the statement order** (0x5D6140): rewriting an if/else with gotos
  so the source lists the blocks in exactly the original's order compiled to the same bytes (blk 4). To move a
  block you must change the graph: a statement written once more on one path (`if (m == 0x28) vis = 0; else if
  (m == 0x2a) vis = 0; else continue;` gave the 0x28 edge its own copy, blk 4 -> 7). A conditional jump that
  lands on another path's identical `x = 0; jmp` block is not cross-jumping (only unconditional jumps are
  candidates, and a 5-byte tail is under the 20-byte cost): look for a source form where both paths reach one
  statement.
- **"Shared call + jmp back after the return" = per-arm call + goto to the final return** (0x451440): writing
  `ff10 = SelectCiv(); goto fwd;` at the end of both other-civ arms (`fwd:` on the final `return Forward(..)`)
  reproduced the original's layout byte for byte (the own arm falls into the shared call + return, the other
  arms sit after the `ret` with their own call copy and `jmp` back) except the direction of one cross-jump between
  the two arms. blk rose 8 -> 26 because every block after the arms shifts, so a closer shape can score worse:
  look at the diff, not only the number.
- **A reload from a variable's home in one arm = a CSE temp that held the register** (0x527B60): ralog showed the
  `sx0 + 23` temp (stored to sx1, reused for `sx2 = sx0 + 23`) colouring eax before sy1; the original reloads sx1
  from [ebp-4] and gives sy1 eax. `sx2 = sx1` turns the temp into an sx1 web that still gets a register (edi).
  Find the range that holds the register in ralog before trying spellings.
- An inlined helper's parameter (`ny = y - 1`) is a named symbol assigned before the body: its lea is scheduled
  before the body's loads (0x486210). opdump5 showed the SIB operand order was already right, so the remaining
  diff there is scheduling, not hash order.
- **An explicit `default: return 0;` moves a switch's shared return block** (0x53ECA0): without it the
  `xor al,al; ret` that all `break`s reach was laid out after case 7's last SetState; with it (anywhere in the
  switch, or a case falling into it) it sat after case 4 like the original, and the later cases got their own
  copies as in the original. The same edit turned the epilog join's pred list ascending (jumps.sh `@P`), so the
  cross-jump kept the first full copy in source order instead of the last one: one fixed layout, other merges
  broken (blk 1 -> 7, nothing below 7 over ~850 scripted return/break combinations). When a fix moves the
  layout right but the kept copies wrong, compare the `@P` list order before and after.
- `return 0` vs `break` to a final `return 0` (while no `default: return` exists), an inverted test with `break`, `!(a >= b)` / `b > a`, and labels
  placed anywhere are normalised away (same bytes) in 0x53ECA0 and 0x5E1470; only graph changes (an extra
  return block, a copy on one path) move blocks.

## Lessons from the slot-layout wave (2026-12-18)
Result: 3 MATCH of 7 far WIPs whose triage distance was mostly slots (0x4C33C0 110 -> 0, 0x49CF60 209 -> 0,
0x5D3320 53 -> 0), two frames fixed (0x532030 279 -> 114, 0x55B520 157 -> 117), two unchanged (0x415160,
0x488930); 1197 -> 620 blk in about 30 minutes. A slot-dominated distance is the best lever per agent-hour so far:
first make `sub esp,N` equal, then the slot order (reused variables, per-loop scopes), then a small scripted brute
force over which variable each loop uses or the order of independent increments.

- A frame 4 bytes short can be a logic bug: 0x49CF60 passed `iy0` where the original pushes the `flags`
  home (Collect's second argument). Map every pushed `[esp+X]` back to a variable with the push depth
  before blaming the allocator; the fix alone took 236 -> 150 and freed iy0's register.
- Small frames (< 0x80): slots are first-fit over the parameter homes in parameter order, then new
  locals, walking the list sorted by refs (ties by order of last use). When the original puts the
  high-ref ints (ix0/iy0) in later homes than ours, look for a local that the original processes
  earlier: one function-scope `x, y` pair serving both a shift walk and the later loop counters doubles
  its refs and takes the early homes (0x49CF60, blk 150 -> 106).
- Read the matched siblings first: Blocked_49C310 already had the right prologue order
  (`filter_1FC` store first, ternary bool, `point` before `useIds`) and `ObMin(*lx_, *ly_)` for both
  level computations; copying them took 0x49CF60 from 106 to 4 instantly.
- Commutative `a + b + c` operand order is canonicalised by VC6 (source order is ignored); what moves it is
  the operand's form: `this->levels_118[lv].base_C` vs `l->base_C` through a level pointer local flipped
  the add order in the inner loop (the last 4 instructions of 0x49CF60).
- A struct temp the original fills after a pending `push` (depth 4 at the stores) is computed inside the
  call's argument list: an inline helper that fills the local and returns its address reproduces it
  (0x488930 `h`).
- An esp-depth tracker over the original (CFG walk, callee `ret N` from the binary) plus the /FAs listing
  of ours, aligned with difflib, gives the original-offset -> our-variable table in one run; it found
  the iy0/flags bug and the fp1 local that the original does not have (0x488930).
- **Two address-taken scratch buffers at one address = one buffer in the source.** 0x55B520's old-version
  skip read `d2` and `d3` (8 bytes each) where the original's two reads both go to `[esp+0x2c]` after
  push-depth correction: one `int d[2]` read twice fixed the 4-byte-larger frame (157 -> 134).
- **Per-loop count/value locals.** When one function-scope `n`/`v` serves several read loops but the
  original gives each loop a different slot, the source had block-scoped locals per loop (k-loop, slot
  loop, each list loop `{ int ln; ... { int lv; ... } }`): 134 -> 117 on 0x55B520. Try the scopes in
  combination; single changes went the wrong way (e.g. only the slot loop: frame grew to 0x130).
- **A frame-slot split of one loop variable means two variables.** 0x4C33C0's fill loop and the four
  border-strip loops shared `yy/xx`; the original keeps the fill loop's yy with the `(float)i` temp and the
  strips' counter elsewhere. A brute force of which name each of the six loops uses (256 compiles, ~3 min)
  found 45 matching assignments, all "strips get their own counter" -> MATCH. Cheap to script; do it before
  reasoning about the quicksort.
- **One function-scope byte local for two loops** (0x4C33C0 `terr`): two block-scoped `unsigned char terr`
  sat in different slots (one joined the `done` byte's 1-byte slot); one function-scope `terr` joins a dword
  slot like the original (110 -> 45). Byte locals widened to size 4 in slotlog behave like ints in the sort.
- Check store order against the binary even when the old WIP comment says a permuter "swapped independent
  stores": 0x4C33C0's permuter had put the pool store before the terrain store (the binary has the
  reverse), which cost 11 lines once the slots were right.
- 0x415160 (open): the original loads `t` into eax for `t == cur` and reuses it for `t->master_08` in the
  next block (dist then takes edx, which forces the `o` spill that is the frame's missing dword). Ours
  compares from memory. `t->master_08->f_2c + 10.0f < r->dist_4` reproduces the eax reuse but flips the
  fild/fld order; a `master` pointer local, a float local, `cur == t`, `cur->master_08` and nesting all
  stay at 56.
- **Two shared param homes = two reused variables (0x5D3320, MATCH).** The original put the edge-loop
  counter and the pixel-loop counter in af's home and the edge-id byte and the alpha-list counter in df's
  home, while ours (four separate locals) put out/pa/pb (5 refs) first. One function-scope `int i` for
  both loops and one `unsigned char c` for both byte uses doubled their refs, moved them ahead of
  out/pa/pb in the list and gave the original's homes for all six (53 -> 6); `out++; pa++; pb++; k++;`
  order did the rest (brute force of the five increments).
- **Permuter loop-variable splits are extra slots.** 0x532030's `s_s1/s_s2/s_s4` (permuter "split
  reassigned s") were three of the four extra dwords (frame 0x64 vs 0x54); the original runs every loop
  on one `s` in p's dead home. Undo permuter splits first when a frame is too big.
- **C1 folds `a * 2 + b * 2` into a CSE with an earlier `a + b`** (`fld T; fadd st,st`), which keeps the
  `a + b` temp alive across the function in its own slot. `(a * 2) + b * 2` keeps the two `fadd st,st`
  and drops the slot (0x532030, the fourth extra dword; also `(rx * 2) + px * 2 + x0` fixed the add order).
- A slot list (slotlog) vs the original's memory-ref counts per slot (an esp-depth tracker over the
  target, then `grep | uniq -c`) shows which locals need more or fewer refs; for chained float corner
  assignments (`t = x2 = E; x1 = t;`) the direction of the chain decides which of the pair gets the
  propagated refs (0x532030, 168 -> 114 by flipping chains in setup and ring).
- **Address-taken locals at function scope block slot sharing (0x596FC0, frame 0x24 -> 0x14).** The
  ToScreen output shorts `x0..y3` were declared at function scope after the part loop (`if (!outline)
  return; short x0, ...`); an address-taken local overlaps its whole scope, so the loop's n/save/i and
  the part offset could not share their slots and the frame param's home was not reused. Moving the
  outline into `if (outline) { short x0, ...; }` gave the original's 0x14 frame and the frame-home
  reuse in one edit (153 -> 147). Check every address-taken local's scope before blaming registers.
- **Renaming a loop variable does not move slots when the uses are separate webs (0x5B88C0).** Giving
  the p-loop's k, the anyHuman loop's ptype or the s-loop's p their own names changed nothing (16
  combinations, all blk 57): C2 already splits them into separate webs, and the slot list counts each
  web's memory refs only. Variable reuse moves slots only where it merges webs (shared counters whose
  live ranges touch, as in 0x5D3320/0x4C33C0).
- **Permuter "increment swaps" can be unfaithful and still score better.** 0x4A83B0's permuter had
  moved `field_ce630++` to the loop end and `iter++` after the heap pop; the original does the reverse
  (`inc` of +0xCE630 right before the pop, `iter++` at the loop end). Restoring it cost 9 blk because
  the real lever (iter in memory with no register piece, one dword more frame) is still missing; check
  increments against the binary before trusting a permuter comment.
- A quick slot map from match.py's side-by-side output (track push depth on both columns, pair the
  `[esp+X]` operands of aligned lines) gives the orig -> ours slot table without a separate disassembler;
  noisy where alignment is poor, but enough to see swapped pairs (count/nextId, the two bytes).
- **A dummy `push ecx` before a float argument is not an argument (0x55E710, MATCH).** VC6 reserves a
  float argument's slot with `push ecx` and later fills it with `fstp [esp+N]`; ecx happened to hold
  `o->type_8`, so the WIP declared the +0x1C0 virtual with an extra `Type*` parameter. Count the slots the
  call really uses (pushes + `sub esp` for by-value structs, minus slots overwritten by `fstp`), and compare
  with a sibling call of the same vtable slot (Test_1C0 at 0x565B80 had 7 args). That fix took 21 -> 0.
- **An int pair at the top of the frame that skips the dead param homes is a struct (0x55E710).** The
  original's cx/cy sat in their own slots at entry-8/-4 (with the next lower slot free), while ours put
  them in the dead x/y homes. `struct { int x, y; } c;` (an aggregate gets its own slot pair, placed last)
  gave that layout, freed the homes for left/dir like the original, and was still needed after the
  argument fix (ints: blk 50). An unreferenced 4-byte slot next to such a pair was a separate out-local
  (`int res`) passed as `&res` where the WIP passed `&kind`.
- `int v = c.f0; v += rand() % 100; v += c.own_4 * 25;` keeps f0 loaded before the call (esi across it),
  which one `f0 + rand() % 100 + own * 25` expression never does (0x55E710, 63 -> 21).
- 0x561340 (open, 467): equal frame, but slots follow the register roles (`this` ebx over the head in the
  original, split to memory in ours with the `#0` constant taking ebx); no source lever found yet.
- **A CSE address shared by a pointer local and a later loop is a slot (0x4E03B0, 199 -> 22).** `out =
  &rows_11b0[first]` and the final `for (i = first; i < 15; i++) rows_11b0[i]` share one CSE of
  `&rows_11b0[first]` that got its own dword; the original recomputes it. An index (`rows_11b0[row]`,
  `row = first; ... row++`) dropped the slot. Alone it moved blk 199 -> 189; together with an unrelated
  select shape (`f = 0x14; if (lag <= 1100) f = 0x13;`, alone 170) it gave 35: try fixes in combination
  (a 2^n script over the candidate edits), single-edit scores can hide a big joint win.
- **`F(cond ? 8 : 0xb)` vs if/else calls:** a ternary argument gives the original's block order for the
  condition chain but `mov eax, imm; push eax`; two calls (if/else, gotos, nested ifs, every negation
  tried) give `push imm` but put the else arm first. The ternary scored better (29 -> 22, 0x4E03B0).
- **One address-taken struct per call site = three slots (0x5DA7F0).** Three block-scoped `POINT pt` for
  three ClientToScreen warps each got a slot; the original keeps all three at one address. One
  function-scope `pt` fixed the frame (0x28 -> 0x24).
- **Duplicate tails: a second copy of the closing compare in the default arm (0x5DA7F0, 116 -> 94 with the
  pt fix).** The original has the `if (vx == ... ) return 0; redraw; return 1;` tail twice (once after
  case 6, once at the end of the default arm): the default arm ends with its own copy instead of
  `break`. Note blk can rise when the layout gets closer (writing the tail into each case was 184 before
  the pt fix): look at the diff, not only the number.
- Open (0x5DA7F0): a load CSE (`world` read at entry for vx/vy) running into the default arm's first call
  takes edx and forces the drag_x CSE to a spill slot; the original reloads world there. A World()
  getter, a world local, vx/vy order and a named px local did not change it.
- Open (0x4E4CE0): our `i` is spilled where the original keeps it in edi and uses it as the zero for the
  pushes in the same region (ralog: our `#0` constant web takes edi). Moving `i = 0`, block-scoping,
  reusing i for later loops (16 combos) and loop shapes left the frame unchanged; a pointer local for
  the four btn_1074[3] stores, which the old note said hurt, helped once i = 0 moved (240 -> 175).

## Lessons from the cleaned-types wave (2026-12-20)
- **A width hint in an old WIP note is a type bug, not an allocation problem (0x534770, 32 -> MATCH).**
  The note said "max is int, the original does `mov bl / test bl,bl / jbe / and ebx,0xff`": the
  master's +0x198 batch size is an `unsigned char`, and the original never held it in an int local
  (it reads `m->f198` twice; an `unsigned char max` local scored 49, no local 18). Then the random
  step and the count share one variable (`count = 1` / `count = rand()..`, no `k`), and the
  "no step" block that the class-0xD test and the `count >= n` test both reach is written once with a
  `goto` into the `if (count >= n) { ELSE: ... }` arm: that put it between the two tests like the
  original (goto-into-else-arm moved the block where goto-to-a-label-after did not).
- **A load the original does before a store through another pointer = a local read first**
  (0x562620, 27 -> 23): `int fl = nd->open_4 == 0;` before the `e->f4/count_8` stores and one
  `int len = nd->len_0` for three uses reproduced the original's single load and early compare
  (C2 does not move a read of `nd->...` above a store through `e->...`).
- **One spelling per use of a CSE value (0x5A9040, 48 -> 39).** `SetRect(.., y + off, .., ty + 0xe)`
  with `TextOut(.., ty, ..)` scored better than `ty` everywhere; when every frame-correct form ties
  (here 24 combinations at 55), the colour order in ralog (temps/ty at 240 ahead of off at 176) is
  the real blocker, not the spelling.
- Corner/rect locals filled through `&x0..&y1` take ascending homes in the original's declaration
  order of their first *use* (0x52B670: left,top,right,bottom gives the original's slots), even when
  that order scores worse on blk because the register colours still differ.
- `(g->f104)` parentheses around a float call argument changed codegen (fld/fstp vs mov/push, 0x5774F0):
  permuter-added parens are not always neutral; check them against the binary.
- `Scripts/guided_search.py` (even with explicit addresses) always rewrites docs/guided_search.md at the
  end (no flag turns it off): when another session owns that file, save a copy first and put it back.
- (agent B, ui map/panels) **Undo permuter reorderings against the binary first.** 0x483080 went 56 -> 3
  only by restoring the original's statement order read off the target: the window computed x0, y0
  before the view local (the permuter had moved y0 last), both object coordinates read into locals before
  the four compares (`movsx` x and y first, then the compares), the shrink step in the order the `add/sub`
  run, and a permuter `{ T* gp = n->p; gp->f = 0; }` block back to `n->p->f = 0`. Same in 0x4C94B0
  (52 -> 44): the four default stores in binary order (cost first), not the permuter's.
- **Typed record fields beat `*(int*)((char*)this + base + (row*N + i)*4)`** only when the pad is filled
  in the shared header (0x4C94B0: four `[40]` arrays added into RmsArea6239A8's pad); same bytes for the
  address math, but the rewrite made the real remaining miss visible.
- **A constant that is both a `return 1` (char) and a stored dword 1 is one C2 range with an own eax
  preference** (from the `mov al,1` exits); every range live with it gets `nb eax+1` and avoids eax
  (0x4C94B0: i goes to edx). Diagnose by changing the stored constant (7 -> blk 1). 1u/1L/true/(char)1,
  return locals and bool returns all fold to the same #1; still open.
- `delete p` through a declared (unchecked) destructor gives the cached-pointer delete shape
  (`mov edi,[..]; test; mov ecx,edi; call dtor; push edi; call free`) but its blocks reference fewer
  ranges than the uncached spelling: the `sub N` live-through terms of other constants change (prio.sh:
  N = number of ranges a block references), which flipped the #1/#-1 register choice in 0x47C270.
- **Check the WIP's tests against the binary before tuning registers (0x51A120, agent C).** The WIP tested
  `Name_4CE680() == 0`; the original reads the first byte (`mov cl,[eax]; cmp cl,bl`), i.e.
  `*Name_4CE680() == 0`. The logic fix moved blk by one only, so the number hides such bugs. The same body
  also had a `name = 0` store at the top in the original (`mov [esp+0x10],ebx` before the first call) that
  an earlier blk-driven edit had removed: keep stores the binary shows even when blk goes up.
- **A per-arm temp can block head merging (0x4F6610, blk 25 -> 17).** With `snd = sm;` at the end of each
  arm the identical `IsPlaying(b9c)` heads of the changed/same arms were not hoisted above the `je`; with
  no snd local (the shared tail reads `g->sm->LoadEx` itself) C2 hoisted them and compared ba0 from a
  register like the original. When the original hoists a call setup above a branch and ours doesn't,
  look for a local that differs between the arms.
- **Two named locals fix a store's load order (0x4D70C0, blk 23 -> 15).** `vv = f_1064; m = f_1068;
  m->f_154 = vv;` (and `m = f_1128; w = f_1064; w->f_364 = m;`) reproduced the original's register picks
  where the direct store, a field-pointer local or one local did not; `v = g->f_b48; if (v)` reproduced
  `mov eax,[..]; cmp eax,ebx` (load then compare) where `if (g->f_b48)` folds to `cmp [..],ebx`. Brute-force
  the 2-4 spellings with a small script; they cost ~1 s per compile.
- **Frame-slot quicksort simulator (0x4F4920).** For frames over 0x80 a ~20-line K&R quicksort over the
  slot table (key `refs*1000/size`, sizes from slotlog, dword slots after sharing from the listing's
  `_x$ = -N` offsets) reproduced our layout; searching all ref counts for the four dword slots found no
  table that puts spec[260] below num[256] like the original, so the arrays' own ref counts differ there
  (spec 3 or num 1), not the scalars. (Wave 12: wrong, see "Frame order of local arrays" below.) Use it to rule out whole families of edits before compiling.
- **An inline helper whose parameter feeds a call argument stops the CSE (0x466430, MATCH).** The original
  computes `count_04 + count_C` twice (`lea edx,[ecx+eax]` for the guard, `add ecx,eax; push ecx` for the
  Grow argument); every spelling at one level (commuted, casts, nested if, locals) was CSE'd. A static inline
  `GrowBy(f, extra) { return f->Grow(f->count_04 + extra); }` makes the second sum use the inline's own
  symbols, so it is recomputed: blk 12 -> 0. Try it whenever the original recomputes an expression that a
  call argument repeats. (It did not help the three repeated sqrts of 0x46C980.)
- **`goto` to one shared final store, which VC6 tail-copies into each arm (0x460880, MATCH).** Each GDI arm
  ending with its own `g = 0; return;` split the #0 web and hoisted 0 into edi; both arms `goto done;` with
  `done: g = 0;` at the end of the function gave the original's per-arm copies of the store plus epilogue,
  and no hoist. A small store-then-return block reached by a goto is duplicated like an epilogue.
- **Scripted small orders x body spellings (0x462250, MATCH).** 3! orders of the three GetPixelPtr calls x
  3 inner-loop spellings: only `a, b, o` (the call order from the unlock order) with `*o = t[*a][*b]; a++;
  b++; o++;` matched; the order alone was 43 and the body alone 41. Single edits can hide a joint 0: script
  the cross product while it stays under ~50 compiles.
- **Read the binary for loads that happen before a call which clears the field (0x4712D0).** The WIP
  passed `range_360` after `Reset_471BE0()`, which zeroes it; the original loads +0x360 into a temp first.
  A logic bug like this makes block-shape searches meaningless (the fix alone moved blk 46 -> 63 in the old
  goto shape, and a plain if/else then gave 28).
- Scratch copies of a TU outside Source/<module> must rewrite `#include "X.hpp"` to `#include "<module>/X.hpp"`
  (symlinked headers get included twice under two paths: C2011 redefinitions).
- **A post-loop re-test the original threads away = a flag (0x431960, blk 25 -> 11).** The original's scan
  `for (j..) if (busy(j)) break; if (j > count) {all done}` had no re-test at all: the loop exit jumped straight
  to the all-done block and the break straight to the next iteration (`ja out; jmp top` loop tails). Written
  with `int done = 1; ... { done = 0; break; } if (done) {...}`, VC6 threads the constant flag on both edges
  and the re-test disappears; `j > count` is never threaded. Same family as the `busy` flag note above.
- **Count the calls in a rotated loop (0x5F3380, MATCH).** The original's resync had 2 find calls and 1 check
  (ours 2 + 2): `r = find(); while (r == 0) { if (check()) goto found; r = find(); } return r;` gives exactly
  that rotation. The same edit alone broke a later MATCH in the VC5 TU; writing the preceding `if (x == 0)
  goto find; ...` as `if (x != 0) {...} else goto find;` kept everything green.
- **Two strength-reduced temps for one array element (0x43E7F0, blk 36 -> 12).** C2 makes one pointer temp per
  index form, so `pts[i]` before `i++` and `pts[i - 1]` after it are different temps. When the original stores
  two fields of one element through different registers, move the `i++` between the two stores (the
  post-increment store is written with `i - 1`). The register colours (hi esi vs the temp) followed.
- **Bound spelling stops jump threading between loops (0x43E7F0).** VC6 threaded loop 1's `i < 0x200` exit
  past loop 2's identical guard; giving loop 2 its own counter (`int n = i;`) kept the guard like the original
  and let loop 1 keep `i < 0x200` (jl). `i <= 0x1ff` also blocks the threading but turns jl into jle.
- Read the push offsets of every fsub/fadd against the parameters even in a "registers only" WIP: 0x43E7F0's
  left edge subtracted margin where the original subtracts step (`[esp+0x2c]`).
- `unsigned u = read(); ... (table[n] + (float)u)` instead of `float f = read();` moved the table-index load
  before the qword conversion store (0x5F8B00, 44 -> 29); the original still keeps the converted value on the
  x87 stack, which no spelling reproduced yet.

## Lessons from cleaned-types wave 2 (2026-12-21)
- **Index a global array directly, not through a local alias (0x43E7F0, blk 12 -> MATCH).** The WIP wrote
  `Vector3* pts = g_667958_43E7F0;` and indexed `pts[i]`. C2 constant-propagates the alias, but the field
  offset of `pts[n].z` stays outside the strength-reduced pointer (`lea edi,[n*12 + g]`, store `[edi+8]`),
  while `g[n].z` folds the +8 into the symbol (`lea edi,[n*12 + g+8]`, store `[edi]`), which moves the
  anchors of every induction pointer and with them the register roles. The old `float* pz = &pts[k].z`
  stand-in that forced a .z anchor became unnecessary. Look for `T* p = g_array;` in WIP bodies.
- **A function-scope pointer set before a loop is re-emitted per use; a loop-body one is a CSE temp
  (0x427200, blk 18 -> MATCH).** `char* p = buf_24;` inside the loop made one CSE temp of `this+0x24` that
  also served the later `buf_24` argument (edi, live to the end of the iteration). Declared and set once
  before the loop (before the GetMessageCount call, where the original's first-reference order puts it),
  the original's `lea ebx,[ebp+0x24]` in the body and a fresh `lea eax,[ebp+0x24]` at the last call came
  back, and the freed register fixed two other locals. Placement mattered: at the top of the function 16,
  right before the `for (;;)` 71, after `count = 0` MATCH; brute-force the position (a few compiles).
- `float f = (float)u;` (u the unsigned read) reproduces the original's x87 shape in 0x5F8B00 (`fild; fld
  table; fadd st(1); ... fstp st(0)`: the converted value stays on the FPU stack and is popped at the end),
  but its table-index load then lands in eax after the conversion store instead of ecx before it (34 vs 29);
  both halves together are still open.
- (agent D, sim) **A named local for a sub-expression adds a range to its block, and N moves two priorities at
  once (0x55D580, 22 -> MATCH).** prio.sh: a use in a block earns ~2*N*bw, a range only live through it loses
  N*bw. `int cy = y * 4 / height_2b0;` before `cells[cx][cy].f0++` raised that block's N 7 -> 8: the x*0x1C
  temp's live-through term went -14 -> -16 and x's use +28 -> +32, both 264, and x won the tie (esi) like the
  original. When ralog shows two ranges a few points apart, look for a block where one is used and the
  other only live through, and split an expression there into a local. (Same body: `i++, tiles++` in the
  for increment fixed the loop-end load order i-before-tiles; `tiles++` as the last body statement loads
  tiles first.)
- **Float copies from the same object get interleaved; a source pointer keeps the loads first (0x5774F0,
  37 -> 26).** `SetTarget(g, g->f104, g->f108, g->f10c)` storing to g->x_114.. was fld/fstp per field: C2
  proves same-base fields apart. `float* sp = &g->f104; SetTarget(g, sp[0], sp[1], sp[2]);` gives the
  original's fld z, fld y, fld x, then three fstp (same as when the source is another object).
- **A record copy instead of scalar copies stops a CSE (0x562620, 23 -> 18).** The original re-read x1_10 in
  both arms after `cmp x0,[x1]`; `e->x1 = nd->x1` scalar copies CSE'd x1 into a register (and that took ebp
  from n). Copying the (x, y) pairs as one 8-byte record (`e->p0_18 = nd->p0_8`, anonymous-union views in
  the header, no offset change) re-reads it and also brought back the `add [esi+0x14], edx` RMW.
- **Old WIP notes can read the diff backwards.** 0x57D850's note said the original computes cap+32 in ecx and
  copies it; left = original shows the opposite (`lea ebx,[ecx+0x20]`), and the matching shape was one
  plain spelling away. 0x52B670's guided `r >= right` swap was against the binary (`cmp cx,[r]; jg` =
  `right <= r`). Re-read the left column before trusting a note's "orig ..." claim.
- Cross-jump/layout puzzles (0x549B20, 0x53ECA0, 0x53FE60, 0x404850, 0x543560): C1 normalises
  return/break/goto/`if (0)` spellings of a tail to the same IL, so they rarely move FlowOpts; an inner
  `break` threads to the same join as `return 0`. Don't spend more than a few compiles on spellings there.
- Scratch dirs: keep helpers in a per-agent subdirectory; a crossf.py-style script (replace text in the whole
  scratch TU, compile, print blk per combination) made the 2-4 spelling cross products cheap. Count a missing
  `blk` as a compile error, not as 0 (`[N/N] MATCH_FUNCs OK` still prints when the target fails to build).
- (agent E, sim 0x58..0x5C / engine-late) **Apply a split-call lever at every site at once (0x595060, 30 ->
  MATCH).** `int id = ...; Find_(id)` had been tried per loop (one site 39 -> 30, all four loops 123). A 2^5
  script over the five Find_ sites (four loops plus the two inline Back_ helpers) matched only with the local
  at all five; the helpers alone were 13. When one site of a repeated idiom helps, script the cross product of
  all sites instead of judging them one by one.
- **Named call-argument locals in push order remove rr picks (0x5A78A0, parked, 2 -> MATCH).** `Contains_CC(
  p->f12d8, p->f12dc)` made the two loads rr picks and left the final vptr load one pick off. `int y = ..f12dc;
  int x = ..f12d8; if (Contains_CC(x, y))` (last argument first, the push order) matched; x before y is 4.
  pickwhatif's "rr cursor -1 before pick N" verdict pointed at exactly that window.
- **Inner-loop counter defined first in the outer loop body, row pointers from it (0x5DE120 46 -> MATCH,
  0x5DE450 58 -> MATCH).** The originals keep x0 in a register across the row loop and start each row with
  `mov edi,ecx` (tx = x0) before the pointer math. `int tx = x0; p = rows[ty] + tx; v = &g[ty][tx]; t =
  &map[ty][tx]; for (; tx <= x1; tx++)` reproduced it (any tx use 4, x0 everywhere 46); then the pointers in
  the binary's computation order (p, v, t; the permuter's t, v, p was 78) and one permuter store swap undone.
- **A conditional jump into the middle of a block = an arm written twice and cross-jumped (0x5DFF50, parked,
  2 -> MATCH).** The original's `nsel <= 1` jle entered the Unsel+Sel block after its `mov ecx,player` (the
  test had just loaded it). Writing `if (bit tests) { if (nsel > 1) {A} else {B} } else {B}` with B (incl.
  its Redraw_20) duplicated lets FlowOpts merge the inner B into the outer one past the redundant load. W9 had
  tried the same nesting while Redraw was still after the if/else (172): the copies must be complete tails.
- **A min written as the original computes it (0x5A6B60, 57 -> 30).** `if (f80 < a) a = f80;` vs the binary's
  ftol into eax, `cmp eax,[sum]; jl; mov eax,ecx`: `t = (int)(..); a = (int)f80; if (a >= t) a = t;`.
- **Store order in an init block by script (0x5BFD10, 6 -> 2).** Moving one store (`cap_1c = 0`) through the 9
  positions of a store run took 9 compiles; the first position gave 4, and moving the same field's store first
  in a then-arm gave 2. Compare such runs against the matched sibling with the same source (Init_5BFCC0): the
  original Load did not use the same order.
- Open: 0x5C42D0 needs `tx > -1` (binary `cmp bp,-1; jle`) but that moves the ty spill reload (2 -> 7); only
  one of the tx/ty tests written `>= 0` gives the reload layout. 0x595FC0: `while (pick && !(start > t))` gives
  the original's loop rotation (jne to the start test) but VC6 then copies the field_10 = t epilogue per exit.
- (agent C, ui/app) **Run prioscan on the current source before the spelling search.** Re-scanning 14 WIPs
  (Scripts/c2/prioscan.py in a scratch repo copy, ~8 min) found a fresh single-range MATCH that the 2026-12-17
  scan of the older source missed: 0x4AB660 with `_players$` <= -31. The cause is a priority tie in a later
  colour pass: the players split piece (def at the item loop, prio 20, tie 127) and `flag` (prio 20, only ebx)
  tie and players wins on tie, so it keeps ebx in the item loop where the original has flag in ebx and reads
  players from its home. No source lever found yet (gameMode local, test spellings, stance-loop id forms,
  score_84 forms, guided_search --prio 3 rounds). A tie is a one-step target: look for a code-neutral edit
  that moves one range by 1 (a block-count change on its path), not by 2*N.
- **Check the statement order against the binary in RA-only WIPs, then what-if the priorities of the
  corrected order** (0x44BD30): the original calls M_4A0890 (pushes 0x146/0x13c first) before computing y;
  ours computed y first and only differed in that block (36). Moving y after the call is right but costs blk
  (69) because mp (-15) then beats #0 (-16) for ebx; raforce `_mp$=-20` on the moved order is a MATCH. When a
  correct reordering makes blk worse, keep the old source but record the what-if target in the WIP comment.
- `y = 0x3b; if (mp) y = 0x29;` (default + override) and `y = mp ? 0x29 : 0x3b;` differ in two ways: the
  ternary/both-arms if/else become VC6's neg/sbb/and/add select and keep the select's operands in one block
  (N=4 there), the default+override form branches and puts mp's use in a smaller block (lower priority).
  So a select in the binary fixes the source to a ternary or both-arms if/else; the priority must come
  from elsewhere.
- guided_search's `--prio` mode only reads build/study/prioscan/results.json: in a scratch copy, run prioscan
  on the WIP first (it records match/closer specs), then `guided_search.py 0xADDR --prio`. It found the
  0x484BE0 declaration swap (x0 before size, 34 -> 33). Both tools rewrite docs/prio_scan.md /
  docs/guided_search.md: make the scratch copy's docs/ a real copy, not a symlink.
- Permuter "swapped fx/fy initialization" comments are worth undoing even in far WIPs: 0x480C20 had both the
  entry zero stores and case 1's two stores in reverse binary order (99 -> 98, small but a real fix).
- (agent B, ui screens) **Name call results passed as call arguments, many at once (0x518C20 33 -> MATCH,
  0x507F10 parked 7 -> MATCH, 0x4F3B70 152 -> 71).** `e->SetE(k, L->Value(L->Sel()))` -> `v = L->Value(
  L->Sel()); e->SetE(k, v);`. A named *call result* becomes its own range (a named arithmetic expression
  folds and moves nothing), so the block gains one referenced range and every range used there rises.
  It is a threshold effect: in 0x518C20 one to five named cases left blk 33, any six or more matched (e
  rose over the strcmp temps); in 0x507F10 any six of ten named results flipped the tab parameter's split.
  guided_search's single name_arg never shows it. A small script (scratchpad agent B `namecalls2.py`): find
  statements whose argument is a call, name it as `{ int r = call(..); f(r); }` (type from a VC6 C2440
  probe when int does not compile), compile each alone to drop invalid ones, then all at once and a greedy
  pass. Check the result against the binary: in 0x4F3B70 the arm that moved the priorities is not the
  original's (it loads the vtable before the argument call, i.e. the nested form), and 0x4F8000 went 66 -> 21
  by blk only through a cross-jump side effect of reordering GetString before PlayerName (flat 79 -> 88,
  wrong order: not committed).
- **New names in a symbol-counter TU shift its pads**: the ten names above moved 0x51A2E0 (C_scr_sed.cpp,
  kSymPad51A2E0; the pad is gone since 94e6106b: inline helpers of an earlier function were missing) 90 -> 94; a 0..40 enumerator scan gave 90 at 2/3/9/10/12/13/18/21/23/30 (now 21). Re-scan
  the TU's SymPad after adding locals to any body in it.
- **What-if before judging a faithful shape by its blk (0x4C7900, 113 -> 97).** The faithful dispatch (one
  SetFrame call, branchy case 3) had been rejected for its flat diff; by blk it already beat the permuted form,
  and `whatif.sh` with `_cmd$` forced low gives 51 for it but 92 for the old `?:` case 3: the shape is right
  and the remaining lever is cmd's colour priority.
- **An array-size hint in the frame (0x4F4920).** The num/spec frame slots: with the original sizes
  (spec[260] at the lower address, num[256]) the key refs*1000/size ties at 7 for both (2 refs each), so the
  quicksort order is not decided by the arrays' refs; declaration order (120 permutations) moves nothing.
  num[260]/spec[256] gives blk 8 (vs 10) but the wrong sizes; not committed. (Solved in wave 12: two arrays share one slot.)

## Lessons from wave 3 (2026-12-21)
- (agent A, gfx/game/xaudio) **Write the loop on the variable the original tests, not on a count (0x442190,
  parked 2 -> MATCH).** The original's `cmp esi,eax; je` + `sub esi,eax` before a `dec esi; jne` loop is
  the guard and the count-to-zero preheader of `for (; total != 1 << maxbits; total--)` (C2's linear test
  replacement); our `over = total - (1 << maxbits); do {...} while (--over);` put the sub before the
  hoisted invariant (`lea edi,[edx-1]`). When a down counter in the binary starts with a `sub` of the
  loop bound, try the up/down loop on the original quantity first.
- **A base pointer set inside the loop body keeps the base out of the induction variable.** VC5
  (0x5F8DC0, 39 -> MATCH) and VC6 (0x45A1D0, parked 84 -> 31) both fold a function-scope base (`sb =
  s->sb` above the loop, or `this` for member arrays) into a pointer IV with a separate down counter;
  the originals index `[base + iv + disp]` / `[esi + ebx*4 + 0xeec]` with a constant-start offset IV
  (`cmp esi,0x70`) or no strength reduction at all. `XaL1Sb* sb = s->sb;` as the first statement of the
  row loop, or `int* ag = feec; C_pnl_txt* (*t0)[2] = txt_1c80;` inside the loop, reproduced it. Then
  0x5F8DC0 needed `sb++` in the k loop (IV anchored on the second channel: `fld [eax-0x30]`) and `*o++`
  stores (n in edi), found by a 2^4 cross product (any two of the three loops with `*o++` match).
- **A `self = this` pointer flips which operand of `field + field` lands in a callee-saved register
  (0x45A1D0, 31 -> MATCH).** In a long run of `w->slot_07(a + fee4, fee8 + b, ..)` calls VC6 loads one
  operand of each sum into ebx/edi/ebp; operand order in the source is canonicalised (no single swap and
  no 2*3*3 cross product moved blk), but reading the two scroll offsets as `self->fee4/self->fee8`
  (`C_TribeTechHelpScreen* self = this;` before the run) changes their value-number hash (named base k
  instead of `this`) and gave the original's choice in all six statements. Same mechanism as the SIB
  rule's named field pointers. It did not help a sum whose order is set by `need` (0x459E20: `fe4c / 2`
  always goes first).
- **prioscan on mid-size WIPs (50-70 blk), then a block-local name where the target range is used
  (0x46FA60, parked 23 -> 11).** prioscan said t 54 -> 61 (above the Path vptr temp) gives 5;
  `{ int tid = t->id_04; int id = ids_D8[i]; if (!InRange(id, tid)) continue; }` raised that block's N
  and gave the original's t/ebx, vptr/ebp, i/spill roles (cross product of 4 shapes x 2 x 2, ~20
  compiles). The rest is one rr pick (pickdiff: the original's InRange block picks t->id before the
  ids base). prioscan's near-WIP scan (13 WIPs at blk 2-14) found nothing; the 14 mid-size WIPs gave 4
  "closer" hits (0x46FA60 5, 0x46C770 26, 0x4688C0 41, 0x445270 47).
- Lever 1 (named call results at many sites) found few candidates in this pool (multi-line calls are
  skipped by namecalls2.py) and moved nothing where applied by hand (0x44A440: 16 combinations, all 64;
  0x457460: 32 combinations, best = base).
- Gate scripts: never chain `gate.sh ... | tail && git commit` (the pipe hides the exit code); a full
  `match.py` run while other agents compile can print `no symbol ... in the obj` for thousands of
  functions: re-run before judging.
- (agent C, ui/app) **A slot pointer stops a CSE that every spelling of the member load hits (0x483080
  3 -> MATCH, 0x4A2D50 parked 39 -> MATCH without its volatile, 0x48C240 parked 6 -> 2).** When the
  original loads the same field twice (`mov eax,[edi+0x9034]` ... `mov esi,[edi+0x9034]`, or re-reads
  `[edx+0x28]` after an earlier read of it), read one of the uses through a pointer to the field's slot:
  `M6213View** pv = (M6213View**)&res_9034; x0 = (*pv)->x_f8 ..; v = (M6213View*)res_9034;` or
  `T4A2D50Sys** ps = &render_area_20->DrawSystem_0; (*ps)->flags_28 &= 1;`. C2 CSEs the loads through
  the same base symbol (casts, inline getters, `*(T**)&field`, index spellings all CSE'd) but not a load
  through a pointer-typed local with a load of the member itself. It replaced a `volatile` read that
  was the only previous way to get the re-read. Bodies that do this cast a field address, so keep them
  under `#ifndef MATCHED_NATIVE` when the field is an int holding a pointer.
- **A named pointer result in a block where the target is only live through, and the competitor is a
  constant (0x44BD30, 36 -> MATCH).** After the binary-order fix (M_4A0890 before y) mp (-15) beat the
  #0 constant (-16) for ebx. `T41F840Player* p = g_6645c4->CurrentPlayer_41F840(); if (!p->field_a2)`
  instead of `!g_6645c4->CurrentPlayer_41F840()->field_a2` adds a range to that test block: mp (live
  through) loses 1 per site while #0's references there are c0 (no saving, `add2 +0` in prio.sh), so #0
  does not move. Any two of the three mp/save/quit tests named gave the match (2^3 cross product).
  When the competitor is a constant, look for blocks where the constant is referenced (it gains nothing
  from N) and the target is live through.
- **Read the per-block terms of the pass that decides, not pass 0** (`prio.sh <file> <addr> N`; a
  small helper that lists each block's referenced ranges by name helps). In 0x4AB660 the decisive pair
  are split pieces (flag 20 vs players 20, players wins on tie), and the lr pointers are reused across
  pieces, so prio.sh's names (taken from the final @R rows) can label one variable's piece with
  another's name: check the `@D`/`@X` lines of the raw ralog log for the real owner. There
  `short k = 0;` before the stance flag test (k's def in the flag-test block, N 3 -> 4: flag 22,
  players 19) gives every register of the original, but VC6 then schedules the `xor eax,eax` above
  `test ebx,ebx` (blk 3): a def in the right block is not always a def at the right place.
- (agent D, sim below 0x580000) **Check the call prototypes of a WIP against the callees' real mangled names
  (0x5787C0 158 -> 122, 0x57CCA0 64 -> 58).** C_vt629C5C.hpp declared `Pick_55EB60(.., int* p1, int* p2, ..)`
  while 0x55EB60 itself is `PAM` (float*): the callers' `a = 0; b = 0` were ints, so their zero stores came
  from the zero register instead of the original's immediates (and the frame/slots moved with them). A
  scan that lists, per WIP, the called `Name_ADDR` symbols whose signature (class names normalised away)
  differs from the definition in any obj under build/vc6 found it in a minute (scratchpad D3/t/protowip.py);
  most other hits were harmless (char vs uchar params pushed as constants, void vs int returns), so read
  each against the binary.
- **A cast pointer into an object blocks the CSE the original made (0x5685F0, parked 22 -> 6).**
  `char* t = (char*)ai + pid; t[0x130c] ... t[0x1315]` took eax in a colour-order fight; indexing the
  header arrays (`ai->a1315[o->owner_0c->player_id]`) let C2 CSE `ai + pid` like the original (`mov al,
  [edx+ebx+0x130c]; lea ecx,[edx+ebx]`) and the register roles followed. Look for `(char*)x + n` locals in
  WIP bodies once the header has the field.
- **An inline setter defeats store-to-load forwarding (0x5787C0, 122 -> 98).** The original reloads
  `sub_f8` for `Task_570BF0(.., g->sub_f8, ..)` right after storing 6 (an old note: "a volatile read
  reproduces it"); `static inline void SetSub(T629C5CGroup* h, int v) { h->sub_f8 = v; }` (or a store
  through `int* p = &g->sub_f8`) gives the reload: the store and the load no longer share a base
  expression. When a volatile read fixes a reload, try a helper boundary instead.
- **Permuter parens can turn a float copy into fld/fstp (0x541A80).** `cap = (t->f44);` gives fld/fstp, the
  original copies with `mov ecx,[edi+0x44]; mov [esp+0x14],ecx` = plain `cap = t->f44;` (blk 26 -> 45: the
  correct copy then exposes a one-pick rr shift at `cap -= q`, pickwhatif @85-1 -> 20). Kept the parens,
  noted the shape; same family as 0x5774F0's `(g->f104)`.
- **`add r,-K` vs `sub r,K` (micro tests, 0x55F200/0x568DA0):** VC6 emits `sub r,K` when the minuend is a
  fresh single-use load and `add r,-K` (or `lea r2,[r-K]` when r stays live) when the value was used before
  (e.g. compared first: `if (now <= K || t >= now - K)` always gives `add eax,-K`, for every spelling,
  type and constant form). So 0x568DA0's original `cmp eax,K ... sub eax,K` and 0x55F200's `add eax,-2`
  loop bounds are still unexplained; `i + 2 < w` (instead of `i < w - 2`) fixed 0x55F200's frame size
  (55 -> 34) without reproducing the add.
- Scripted levers 1 and 2 found nothing in this pool: the sim bodies have almost no call results passed as
  call arguments (a multi-line-aware namecalls variant found 0-8 candidates per WIP, all neutral or worse),
  and prioscan on 31 near WIPs (blk 2-30) gave only the known 0x52B110 o = 24. A full `match.py` in the main
  checkout races other agents' full runs (thousands of `no symbol` lines); the gate then ran the full
  checks (match.py, check_calls, build_matched) in an rsync mirror of the checkout.
- (agent E, sim from 0x580000 / engine-late) **"SP3/SP5 cross-jump direction" is a source shape (0x5B84F0,
  parked 9 -> MATCH).** The parked note said VC6 here merges the first of three identical "back to the
  previous screen" copies into the last where the original keeps the first. Each copy was `if (prev..) {
  Set; Destroy; Hook(); return 0; } M_5B4520(); Hook(); return 0;`; written as `if (prev..) { Set;
  Destroy; } else M_5B4520(); Hook(); return 0;` the tails become different candidate sets and the merge
  keeps the first copy. A 3^3 script over the three copies (return per arm / if-else with shared tail /
  inverted test) matched only with all three as if/else (mixed forms 19-55). The same body had a width
  bug first: `unsigned char ok = Load()` where the original zero-extends (`and eax,0xff`) and keeps an int
  in ecx (`int ok`, 9 -> 3). When a note blames the compiler version for a merge direction, script the
  return shapes of every copy before parking.
- **Width hints by scan: `cmp eax,K` in the original against our `cmp ax,K` = an int copy of a short
  (0x58C420 71 -> 67, 0x5C56B0 225 -> 218).** The original sign-extends once (`movsx eax,ax` / `movsx
  eax,word ptr [..]`) and compares the int: `int iw = w; if (iw == 9 || iw == 0x11)` / `int lv =
  g[i].level; if (lv == 1 || lv == 2)`. A script over the --blk diffs that pairs aligned lines with the
  same mnemonic and different operand widths (16/8-bit register or `word/byte ptr` on one side only)
  found both in seconds; most other hits were alignment noise.
- **Retest rejected edits after the body changed (0x5DF7F0, parked 11 -> 9).** The note said defining
  `out` in the 0x50 arm (where the original stores it) "makes SP5 cross-jump case 9's tail into case
  15's"; with today's body the same edit is a plain gain. Old "tried, worse" lists are relative to the
  body they were tried on.
- Permuter parens in float sums are worth undoing by default: 0x586820's kept `dy * dy + (dx * dx)`
  gave `fstp`+reload where the original does `fst dy; fmul dy` (`dy * dy + dx * dx`: 9 -> 5).
- An int local that only feeds two calls can be the wrong shape: 0x5BCAD0's `int code = scan << 16;`
  gave `shl eax; mov edi,eax`, the original `mov edi,eax; shl edi` = `scan << 16` written in both calls
  (CSE'd into edi), 14 -> 12.
- **Constant-zero webs are the common blocker in this pool** (0x5BFD10, 0x5ABEA0, 0x5D2DA0, 0x5D9B00,
  0x58C420): either the original has a register holding 0 where ours uses immediates/`test`, or the
  reverse. In 0x5BFD10 every register matched with `count_18 >= 1` (single cap store after the if, as the
  binary), but the binary's `test eax,eax; jle` needs `> 0`, whose zero joins the init stores' #0 web and
  keeps it alive across two calls (ebx, 29); no spelling of the compare or the init order separated them.
  `if (x)` vs `if (x != 0)` did not change whether #0 gets a register (0x5ABEA0).
- Slot packing check on 0x5DA460 (frame order of four address-taken outs + the loop index): with the
  gta2 rule (list by refs desc then first reference; a parameter whose home is dead joins the first
  earlier slot it does not overlap and that slot lands at the home), a 9-line simulator reproduces ours
  exactly, and the original's assignment (dx->sx, w->sy, h->pt, dy and i new) needs w and h ahead of dy
  in the list, i.e. more memory refs than dy; dead `w = h = 0` stores are not removed (they add code), so
  the original's extra refs are still unexplained.
- (agent B, ui screens 0x4B..0x51) **Copy a matched sibling's shape before anything else (7 MATCHes:
  0x4C94B0, parked 0x4C96D0, 0x4FFE70, 0x51A120, parked 0x4E7CA0, 0x5064B0, 0x4E7930).** Most of these had
  long "register allocation only" notes; the fix was the shape of a matched function next to them:
  the RMS parsers 0x4C94B0/0x4C96D0 took 0x4C8B20's `char ok = 1;` + one if / else-if / else-switch chain
  with `break`s and one `return ok` (the per-path `return 1`s gave #1 an own eax preference; a bare
  `return 1` once at the end matches too) plus, for 0x4C96D0, an explicit empty `case 58:` (the
  original's jump table has its own entry for it: read the index table); the MP save screen ctor
  0x4FFE70 took 0x4F25D0's field-order zero stores, `int dd = ..drawArea_6C;` and one reused
  `C_pnl_btn* b` for both hotkey blocks (the permuter's store order and `&field` pointer locals were the
  61); 0x51A120 took 0x519B40's function-scope t/j/i, `W519B40()` and `if (!t) continue;`; 0x4E7CA0 took
  0x4E7A80's `int idx_s1 = idx;` second-loop copy (prioscan on the current source had said `_id$=-82`).
  For every WIP, grep the file for a MATCH with the same callees / string / loop and diff the shapes.
- **Inline accessors for global member reads are a cheap scripted lever (0x5064B0 MATCH, 0x4E7930 MATCH,
  0x51A2E0 90 -> 4, 0x50A8A0 421 -> 368, 0x4F6610 17 -> 7, 0x4DD780 29 -> 17, 0x4F4920 10 -> 6, 0x4E9C20
  42 -> 38).** `static inline T X() { return g_6645c4->member; }` (or a no-argument call) used instead of
  `g_6645c4->member` changes the IL the same way the matched `W5xxxxx()` world getters in C_scr_sed.cpp
  do. Script it (scratchpad B3/tools/acc2.py): for each distinct `g_6645c4->m` / `g_664520->m` read in
  the body, probe its type with a C2440 error, then try the accessor at all sites and at each single
  site. Which sites matter is not predictable: 0x4E7930 matched only with the accessor at the first of
  five CurrentPlayer sites (all five: 26), 0x50A8A0 best with six of seven (2^7 scan). A template
  identity accessor around the global pointer itself (`AccX_(g_6645c4)->m`) changes nothing: the
  boundary must wrap the member load or the call.
- **Named call results, all sites of one idiom at once:** the three `fonts[k] = *(int*)Font(..)` values in
  0x4EA260 (36 -> 6; one or two named: 42/52) and both SelectObject font handles in 0x501F70 (98 -> 86;
  singly 99/100). The multi-line-aware namecalls variant found 0-38 candidates per WIP; per-file
  idioms (repeated font/string reads) are the ones that moved.
- Symbol-counter TUs: every new inline accessor or function-scope name in C_scr_sed.cpp shifted
  0x51A2E0 (4 -> 8 per name); re-scanning its SymPad after each change (5, 8, 7 enumerators) kept it.
- A `volatile` stand-in can be half right: 0x4B8FA0's dead `if (d > 0) mov ecx,[+0x13C]` forced in both
  arms gave the x/y register swap (35); keeping it only in the y arm gives the original's roles (8),
  while every plain dead-read spelling is dropped by C2. (Wave 12, 305f8263: no volatile; the load is left over from an arm that computes `d` again.)
- prioscan on 45 WIPs of this pool (75 min, scratch copy) gave 3 single `match` specs (two known) and 8
  `closer`; the useful output was the direction ("raise `this` by 23" in 0x4C0380, "s <= 55" in
  0x4B5320) rather than an edit. 0x4C0380: `this` 90 must reach 113..137; the only edits that moved it
  changed the code (re-reading `height / 3` in a loop bound: 129, blk 49).
- Full `match.py` runs in the main checkout race the other agents' runs (objects of whole ui/ TUs
  missing: hundreds of `no symbol` lines); the gate's full run in an rsync mirror of Source/ + Scripts/
  (own build/) is equivalent and race-free.

## Lessons from wave 4 (2026-12-21)
- (agent B, ui screens 0x4B..0x51) **No record-pointer local for field addresses; declare the field
  pointers in field order (0x4C0F90 and 0x4C1240, both parked at 9 -> MATCH).** The load ctor and its save
  twin took `r = i + list.p` (`&maps_571c[i]`) and then `&r->b_30`, `&r->b_40`, `&r->b_38` (the permuter's
  b3-before-b2 order). Indexing the list per field (`h = &list.p[i].hdr_04; b1 = &list.p[i].b_30; b2 =
  &list.p[i].b_38; b3 = &list.p[i].b_40;`) matched both; the old notes had each half alone (field order:
  23, the address forms `list.p + i`, `&p[i]`, char offsets with an `r` local: 9..17) and blamed SIB temp
  ids. Same family as cleaned-types wave 2's "index a global array directly". It is not universal: the
  same rewrite in 0x4B7850's shape rows went 124 -> 170..188.
- **A pointer to an int field read several times moves a whole block's registers (0x4DD780, 17 -> 8).**
  `int* mode = &g_664520->cmdLog_1610->field_540; if (*mode == 0) {..} if (*mode == 1) ..` instead of four
  full-chain reads gave the original's this/game/settings registers for the block (the full chain, a
  `C_cluster_423AC0* c` local, mixed `*p`/chain/`c->` spellings (48 combos), value and pointer inline
  accessors: 17..46). What is left there is the opposite of a CSE: the original re-reads +0x540 from memory
  for each test (`cmp [eax+0x540],K`) while its matched sibling 0x4E45C0 CSEs the same chain into ecx;
  (Wave 12, fd0ea398: an inline getter with two equal returns, full chain at each test, keeps the reads apart; the slot pointer is gone.)
- Lever 3 (slot pointer) for an `int` field is copy-propagated away (0x4CBFC0 `int* pl = &land.left_20`:
  byte-identical); it worked for pointer-typed fields only.
- Scripted helpers in scratchpad B4/tools: rep.py (JSON spec: one old text, N alternatives; avoids
  crossf.py's `||` separator clashing with C `||`), body.py (whole-body variants), padscan.py (SymPad
  enumerator scan). Check `now matching` for the target address only: another WIP in the same TU that
  already matches prints the same line (two false 0s here before the check was fixed).
- What-if before rejecting a "correct but worse" reorder (0x511830): `below = field_d54` after the d54
  call is what the original does (it reloads +0xD54) but costs 30 -> 67 because half (420) then beats
  below (406); raforce below >= 421 gives 27 and with `_p$` <= 300 13 (prioscan: pairs only). The p
  priority (462 vs x 412 / y 328) needs a loop shape, not a spelling: the index form `field_a54[k]` gets the
  roles but adds a per-row base IV.
- 0x4DE050's refused case-24 cross-jump is the FlowOpts cost rule: the two tails match n=3 (call, `mov
  ecx,esi`, jmp; 7 bytes) and other n=2/n=3 merges in the same pass do happen, so the "running totals" of
  the jumps decide; jumps.sh -v shows identical IL kinds for the pair. (Solved in wave 12, ea68895f, by case order: 149 directly behind 24
  in both switches, so one comparison runs through both cases.)
- (agent C, ui/app) **Write a shared tail once and let VC6 duplicate it (0x48C240, 2 -> MATCH).** The
  original has three `mov edx,[esi]; mov ecx,esi; call [edx+0x2f4]; pop esi; ret` copies (one per
  if/else-if arm and the fall-through); the WIP wrote `Sync(); return;` in each arm and was one rr pick off
  in the second copy. `if (a < 0) f = a + 2pi; else if (a > 2pi) f = a - 2pi; } Sync();` matched: VC6
  tail-duplicates a small call+epilogue join into its jmp predecessors itself, and the picks of the
  duplicated copies follow the single source statement. Before scripting picks, try the plain form for
  WIPs whose arms end in identical short `call; return` tails (a grep for `stmt; return` pairs that occur
  twice in a body lists them).
- **Accessor scan generalised to any member read (0x414720, parked 22 -> MATCH).** The world read
  `g_6645c4->world_41C->GetObject_5EA420(..)` at all three loop sites through the file's existing matched
  getter `W413810()` matched (first site alone 8, the others alone 18). A variant of acc2.py
  (scratchpad C4/t/accx.py) probes every `p->a`, `p->a->b`, no-arg `p->f()` and bare `this` member read in a
  WIP for its parameter and result types (C2440 casts at the first site) and tries `static inline RT
  AcX(PT p) { return p->...; }` at all sites and each single site; `MODE=self` tries `self->m` with `Cls* self
  = this;` instead. Over 38 ui/app WIPs it found this one, 0x4AFAC0 (101 -> 21: parent_40 through an accessor
  at either DrawBackground call, the test sites alone nothing) and 0x496480 (399 -> 379); skip lvalue sites.
- **Dead pad locals act through C2's heap, not the symbol count (0x47E0D0).** Any three dead `int padN = 0;`
  (anywhere in the function) give 6, fewer give 8 (a cross-jump direction in the f-tests). jumps.sh shows the
  join/predecessor pointer order changing; enum SymPad 0..30, renaming locals to any length, blank lines and
  real named locals change nothing. Such pads have no source-level equivalent to look for; keep the note.
- prioscan on 27 ui/app WIPs (blk 2-101): new single-range matches only for 0x47CDF0 (`_np$=-3`); block-local
  names in loops without calls fold and do not move priorities (all eight forms 8).
- (agent A, gfx/game/xaudio) **Name the index when an inline getter's element load merges with the dying
  index (0x432470, parked 11 -> MATCH).** `rec->f98 = Player(i)->b155` through `static inline P* Player(i)
  { W* w = g->world; return w->players_4c[g->Get_422210(i)]; }` loads the element into eax (merged with the
  dying call result) and zero-extends through edx; the original loads it into edx and widens through eax.
  Writing that one site out as `W* w = ...; int idx = g->Get_422210(i); rec->f98 = w->players_4c[idx]->b155;`
  matched (a `pl` / `int b` / `unsigned char*` local did not). The old note had diagnosed "one more rr pick".
- **Accessor sweep first, then read pickdiff/ralog on the result (0x426740, 94 -> MATCH).** The +0x149C
  panel through an inline accessor (both sites, B3's acc2.py) gave 58; pickdiff's break was a colour-pass
  difference (t coloured eax before the `last` piece); `unsigned long dt = now2 - t; if (dt > 40000)` gave
  3; then `int me = GetMe(); g->array_1095[me]` (SIB order, 2), the `CanSave` failure as the else arm of
  `if (CanSave(..)) {..} else return 0;` (the original shares the following `return 0` block; ours jumped
  straight to the epilogue with eax known 0, 1) and the out value in its own uninitialised local `n`
  instead of reusing `flag` (the new() `$T` then packs into flag's slot like the original: MATCH).
- **A slot pointer works for a parameter re-read (0x4356F0, parked 2 -> MATCH).** After the loop the
  original reloads n into ebp (`mov ebp,[esp+0x24]; test ebp,ebp`, a piece of n's range); ours loaded it
  into eax. `int* pn = &n; if (*pn > 0 && dmg < 1.0f)` gives the original's piece (unlike agent B's int
  field above, which was copy-propagated away).
- **The accessor sweep also works on this-member chains** (scratchpad A4/tools/accg.py: `field_hex->m`
  through `static inline T Acc(Cls* t) { return t->field_hex->m; }` called as `Acc(this)`): 0x44E450
  parked 4 -> MATCH (the world getter at all six sites; the first alone 2), 0x488930 333 -> 295
  (`nearest_B8->group_id_78` at its three FindEffect sites).
- **Failure blocks before the success path = early-return failures (0x472470, parked 21 -> MATCH).** The
  nested `if (ids) { if (recs) { if (vals) {..} } free(ids); }` put the fail blocks at the end; one
  `if (!x) { free..; return 0; }` per allocation gave the original's layout. Then the two Reset loops
  spelled with the member structs' own inline `Zero()` (instead of the struct's `Reset()` with nine float
  stores) moved the strength-reduced record pointer to +0x14 and the -1 into a register (as in the
  matched new[] ctor loop), and the record copy read through `TUGRec** pr = &recs_DC;` fixed the copy
  source's operand order (`mov esi,eax; add esi,ecx`).
- **Sibling shape, one line (0x457460 and its twin 0x4575E0, 24 -> 1 each).** The matched sibling
  0x456FD0 reads `int id = a10->list_24[i]; S595470Rec* ch = Find(id);`; adding just the `id` local to
  both WIP loops fixed every register and the row load order. Left in both: the zero-trip `jbe` targets the
  found path's return copy (ours lays the real exit block out last; every loop/return/goto shape tried).
- **A store written before a strcpy is scheduled after the copy (0x439BD0, parked 28 -> 12).** With the
  Save call and its return duplicated in both arms (the original cross-jumps the first arm into the
  second's call after its own `lea ecx,path`), `h->valid_18 = 0;` written before `strcpy(h->name_1c,
  path)` lands after the rep movs like the original; written after, it was hoisted above them. Left:
  `if (!Save()) return 0; return 1;` folds to neg/sbb/neg (the original: test/jne and two epilogues) in
  every spelling tried.
- Sweeps that found nothing here: naming array-element call arguments (A4/tools/nameidx.py, 47 WIPs, one
  333 -> 317), naming the sum/difference in an `if` compare (namecmp.py, 10 candidates), Vector3* locals to
  break a sqrt CSE (0x46C980), a pointer to a never-incremented counter to stop it folding (0x43A0C0).
- Staging race: another agent's commit picked up files I had staged after my gate (my gated note hunks
  landed in f4b7c6f1). `git diff --cached --name-only` right before `git commit` does not close the window;
  `git commit -- <own files>` (pathspec commit) commits only the named paths whatever else is staged.
- (agent E, sim from 0x580000 / engine-late) **A permuter `off += K` side counter is C2's strength-reduced
  `i * K` (0x5ABEA0, 18 -> MATCH).** The original kept a constant 0 in ebp from the entry (`xor ebp,ebp`,
  `cmp [f84c],ebp`, `cmp a3,ebp`, the i = 0 store) and then used ebp as the row offset in the loop. That is
  the #0 constant web coalesced with the IV that C2 builds for `y_10 + i * 0x14 + 0x48`: written that way
  (no off/off_s1 variable) #0 gets ebp from the entry like the original. The permuter's `for (i = off_s1;
  ..; i++, off_s1 += 0x14)` (and a hand-written `off += 0x14`) never coalesce. When the original holds a
  zero register from the entry that later becomes a loop's stride variable, write the stride as `i * K`.
- **Slot pointer for a copy the original makes (0x5A3E70 6 -> MATCH, 0x5AAD10 10 -> 3).** Wave 3's slot
  pointer also produces the opposite of a CSE break: where the original copies a loaded pointer into a
  second register (`mov ecx,eax; cmp word [ecx+0x16],4` after `mov eax,[esi+8]`), reading the second use
  through `T** pp = &c->proto_08; (*pp)->class_16` reproduced the copy exactly. In 0x5AAD10 the type test
  through `O5AADObj** pu = &obj_854` plus `u = obj_854` inside the arm moved 10 -> 3 (the original's
  `mov edi,eax` copy itself is still a reload in ours). A grep of the --blk diffs for left-only
  `mov r32, r32` lines lists the candidates.
- **Replace a `volatile` with a slot pointer, then the read order (0x5A0640, parked 15 -> MATCH).** The
  WIP's `(*(C_vt629C38* volatile*)&view_1068->tact_40e4.group_f0)->NthUnit_570AA0(0)` (the original reloads
  the group pointer for the call) became `C_vt629C38** pg = &..group_f0; (*pg)->NthUnit_570AA0(0)` (11);
  then the four group field reads in the binary's load order (task, units, type, id: the order of the
  `mov reg,[ecx+K]` lines, not the sprintf argument order) matched: one of 24 orders.
- **f32 `+=` chains from the permuter add scheduler no-op nodes (0x58D4E0, 4 -> MATCH).** `y = a; y += b;
  y += c;` (three stores to an f32 local, three no-op nodes in the window) issued an fadd two pushes early;
  `y = a + b + c;` matched. Undo such split float sums before anything else.
- **A matched sibling's local can be the whole fix (0x58B050, parked 11 -> MATCH).** The parked note was a
  b14-store scheduling puzzle; the sibling Do105_58B360 (same Find_43A700/HasGroup/Target loops) has
  `int* ids = c->ids;` after `count`. With that local (any site but the first two using it gives the same
  8) and `Find_43A700(ids[k])` without the `id` local in the last loop the body matched. tools: a small
  `sites.py` (insert a declaration, replace an expression at subsets of its sites: none/all/single/all-but-one
  or the full 2^n) found it in two runs.
- prioscan on a cross-jump puzzle can name the arm (0x5BCAD0, parked 12 -> 6): "a ternary temp of the final
  arm 18 -> 13" pointed at the arm the merge keeps; naming one ternary there (`char* c = alt ? alt_s : g;`)
  makes the arms differ and the merge disappears, but it evaluates alt before shift (6, not a match).
  Naming all three in the original order makes the arms identical again (12): the original keeps two
  byte-identical arms unmerged, so the real cause is elsewhere.
- The scripted run of statement permutations (every run of 2-3 independent simple assignments in a WIP body,
  all orders; ~60 WIPs) found nothing beyond 0x5A0640 and is slow on the big TUs (C_vt62B5A0, C_view: several
  minutes per WIP under load): use it on small TUs or on one function's chosen runs.
- (agent D, sim below 0x580000) **An inline accessor turns `x - K` into `add r,-K` (0x55F200, 34 -> 10).**
  Wave 3 found that VC6 emits `sub r,K` for a fresh single-use load and `add r,-K` for a value used before,
  but no spelling of `zmap->w_14 - 2` gave the original's `add eax,-2`. Reading the field through
  `static inline int W(VisGrid* g) { return g->w_14; }` does: the inline's return value counts as a reused
  value. With W()/H() at all four grid-size sites the bounds became the natural `i < W(zmap) - 2` (and the
  edge tests `i + 1 > W(zmap) - 1`). The scripted accessor sweep found it from one site (h at the edge
  test, 34 -> 26). The reverse case (0x568DA0: original `sub`, ours `add` after a compare of the same
  value) moves with a second accessor read of the field (`sub` appears, with an extra copy; 200 -> 199).
  When a diff pairs `add r,-K` with `sub r,K`, try an accessor at that site first.
- **Generic accessor sweep (scratchpad/D4/t/accg.py):** for every member read `a->b->c` in a WIP body
  (each prefix of the chain, and no-argument calls), probe the base and member types with C2679 errors
  (`{ GsP q_; q_ = (expr); }` inserted before the statement: an assignment, not an initialiser, so `goto`s
  past it still compile), build `static inline TE Acc(TB b) { return b->m; }` and try all sites plus each
  single site. Over ~45 WIPs it gave 0x54CDE0 (8 -> MATCH, world getter at all four sites or only one),
  0x56B130 (26 -> 21, one of twelve player-id sites) and 0x55F200 (34 -> 26 -> 10). A template slot reader
  (`RdS(&a->b)`, lever 3 as an expression) and `this`-member accessors (`Acc(this)` for bare fields,
  accm.py) found nothing extra in this pool.
- **Greedy break / return-0 flips (scratchpad/D4/t/retshape.py):** in switch-shaped Update bodies whose
  switch is followed by `return 0`, every `break;` and `return 0;` exit is a site; flipping one at a time
  and keeping improvements gave 0x543ED0 61 -> 41 (three exits) and 0x541A80 26 -> 21 (two exits); the
  6x6 return shapes of 0x549B20's two duplicated no-target tails gave 11 -> 9. FlowOpts' cross-jump
  survivor depends on these per-site exit shapes even though C1 normalises single tails (wave 2's note).
  The script compiles semantics-blind: check each accepted flip leaves a switch, not a loop.
- Our sim pool is mostly register-tie and cross-jump plateaus: prioscan on 9 mid-size WIPs (blk 13-58)
  found no single or pair match; the int-width scan and the prototype scan gave nothing new
  (0x54FED0's AddCost takes a short, no codegen change).
- Tool hygiene: a script that reads a TU as latin-1 must also write it as latin-1 (a UTF-8 write of the
  decoded text turns every em dash in the comments into mojibake; compile results do not change, so it
  goes unnoticed until the diff).

## Lessons from wave 5 (2026-12-21)
- (agent B, ui screens 0x4B..0x51) **Accessor sweep over bare `this` members at all sites (0x4B5320, parked 12
  -> MATCH).** A pure colour-order WIP (src/s pointer locals swapped between ebx/ebp, "no natural lever" in
  four waves) matched with every read of the short member `caret_1d4` through `static inline short
  Caret(C_pnl_inp* p) { return p->caret_1d4; }`; any single site alone changed nothing. accx (C4/t/accx.py)
  found it only because the body had few pointer chains: it truncates its candidate list (MAXC) and bare
  members come last. Run the member pass on its own (`ONLYTHIS=1`, scratchpad/B5/tools/accx5.py).
- **`self = this` plus ONE `self->` read fixes a SIB key order (0x4B1E60, parked 2 -> MATCH).** The last
  miss was `lea ecx,[eax+ecx+1]` with +0x110/+0x118 loaded in the wrong order (C2's commutative-add key:
  CSE address temp ids, the SIB section). `C_vt622744* self = this;` as the first statement and `int old =
  self->drop_state_108;` matched; the accx `MODE=self` sweep found ~10 early single sites that all work,
  while self at the faulty `cw` statement itself, or self for a whole block, did not. A named pointer with
  one use is the non-padding way to shift the ids; try it on any SIB-order WIP before pads.
- **Adjacent independent statements, swapped (scratchpad/B5/tools/swapadj.py).** Trying every swap of two
  adjacent one-line statements found 0x50A060 (`g->field_424 = r;` before `g->field_428 = 0;`, 20 -> 18,
  then MATCH, below) and 0x4F8000's `teams++` before the `used[] = 1` store. Source order is not asm order:
  the binary stores +0x428 first. Most other hits swapped two calls or a call and a store and so changed
  the original's call order (0x4F3B70 71 -> 60, 0x4C7900 97 -> 72, 0x501F70, 0x4F1440): reject those.
  One kept on purpose (documented in its note): 0x4C0380 60 -> 23 calls Unlink before the store the
  original does first; the reload after the call adds a `this` use and the whole first half then matches.
- **Cross product of equivalent spellings of one pointer read (0x50A060, 18 -> MATCH).** The master
  pointer was read as `m`, `(*masterp)` and `u->master_18`; trying each of the three spellings at the test
  and the two `n =` reads (27 compiles) gave two exact matches (the test through `u->master_18`, the reads
  through the slot pointer). The four SIB pads of an earlier wave are still needed there (without: 2).
- **Undo the permuter's split loop counters (0x4F8000, 66 -> 5).** `int i_s1 = i; for (i_s1 = 0; ..) ..;
  i = i_s1;` was a permuter artefact; the plain `for (i = 0; ..)` gave 7. Grep WIP bodies for
  `_s1`/`tmpN`/`fpN`: most kept ones are real gains (0x4BAFB0 wood_s1/s2, 0x4E6C30 fp1: removing them costs
  2..15), this one was not.
- **A rep-stosd neighbour loop in index form: declare the counter early and copy through a named sum
  (0x4F8710, parked 13 -> 4).** The original zeroes the counter (`xor edx,edx`) before two `rep stosd` fills
  and runs `lea eax,[edx+1]; mov [esp+edx*4+0x1c],eax; mov edx,eax` (no strength reduction): `int c = 0;`
  before the fills plus `while (c < 8) { int v = c + 1; colors[c] = v; c = v; }`. Every for/while/unsigned
  counter form strength-reduces to a pointer.
- **Fail arm as `if (!r) { fail(.., r, ..); return 0; }` (0x4F8710).** With `if (r) goto ok; fail(.., r,
  ..); return 0; ok:` VC6 laid the fail block out last and pushed a propagated `0`; the guarded block is
  inline after `jne` like the original and pushes `eax`.
- **An index loop beats a pointer walk for register roles (0x511830, 30 -> 21)**, although C2 then rebuilds
  the row base per outer iteration (the original walks one pointer across both loops).
- Symbol-counter TU (C_scr_sed.cpp): two accessors and one removed local moved 0x51A2E0 4 -> 8; padscan
  found SymPad 11 (and 19) for 4 again.
- **A slot pointer to a spilled local (0x4C3110, 3 -> 2).** `int* pya = &ya; if (j > *pya + 1)` (ya lives in a
  stack slot, the original reloads it there) is the only spelling that keeps the arm's block shape; `ya + 1
  < j` costs 6. A local-slot sweep over the other WIPs (B5/tools/localslot.py) found nothing else; C2
  copy-propagates `&count`-style pointers to register locals (0x4E9C20).
- Re-measure the applied edit in the real file before the commit: rep2-style tools number the base 0 and
  the alternatives from 1, and an off-by-one read of that list committed a 3 -> 6 edit here first.
- Found nothing: a slot-pointer sweep (`T** pp = &E; (*pp)` per read site, B5/tools/slotx.py), `&param`
  pointers (`RmsCmd** pc = &cmd`: byte-identical), accessors on `*(int*)((char*)this + K)` macro reads,
  on struct fields of a local or an indexed member array, and on member arrays (all byte-identical: only
  loads through a pointer or `this` change the IL), break/return flips that skip a shared `beep; return 0`
  tail (retshape is semantics-blind: its 0x4B3DB0 "gain" dropped the beep).
- (agent A, gfx/game/xaudio) **A loop guard that jumps to the wrong return copy: put the exit test at the top
  of an endless `for` (0x457460 and 0x4575E0, 1 -> MATCH each; 0x43A0C0 40 -> 34).** The search loops'
  zero-trip `jbe` went to the found path's `return result` copy (laid out last) where the original jumps to
  the copy right after the loop; jumps.sh showed the after-loop return merged into the found path's (a
  whole-block candidate always becomes the jumper). `for (i = 0; ; i++) { if (i >= n) return result; ..
  goto found; }` gives the original's layout; every break/goto/return/do-while shape of the classic `for`
  had stayed at 1. Script: scratchpad/A5/tools/loopx.py tries the top-exit form (`break`, and the return
  that follows the loop) for each for/while in a WIP.
- **`if (!f()) return 0; return 1;` in both arms of an if/else folds to neg/sbb/neg; the original's
  `test/jne` with two epilogues is `return 0` per arm and one `return 1` after the if/else (0x439BD0,
  12 -> MATCH).** Every single-arm spelling (ternary, `!= 0`, flags, bool, `r` locals) folded or set a
  flag. Script: A5/tools/tails.py hoists the identical last statement of both brace arms of an if/else
  (and duplicates a following `return X;` into both arms); over the pool it also moved 0x468CF0 78 -> 58
  (a `pts[i].z = lo->z` written once after its if/else).
- **Callee-saved pushes sunk into one switch arm = the cases returned on their own (0x468CF0, 58 ->
  MATCH).** The original pushes ebx/esi/edi before the `switch (n)` (each case pops all four); ours pushed
  ebx/edi only on the default path (VC6 shrink-wraps the saves into the only arm that uses them when the
  other arms end in their own `return 1`). Writing the cases with `break`, the rest of the function as the
  `default:` case and one `return 1` after the switch puts the saves before the switch (58 -> 10). A scan of
  the --func diffs for mismatched `push/pop ebx|esi|edi|ebp` lines (A5/tools/pushscan.py) lists the
  candidates; most hits are plain register-role swaps.
- **`fst [a]; fstp [b]` in the original = the same expression assigned twice, not `a = E; b = a;`
  (0x468CF0).** With `carry = E; pts[i].x = carry;` C2 either kept carry on the x87 stack for the whole
  loop (initialised before it) or stored it and copied it with integer movs (no initialiser). `carry = E;
  pts[i].x = E;` (E written twice, CSE'd) gives `fst carry; fstp pts`, and with that carry stays a memory
  variable even with its `carry = 0.0f` (stored from the #0 register like the original). The last 8 were
  store orders (`side = k` after the point stores, a 2^5 cross product), and side 3's z store back in both
  arms (the hoisted form had moved the IV bias).
- **Wave 4's `off += K` lesson again, plus the early return (0x456840, parked 21 -> 5).** `rec = arr + o`
  with `o += 0x90` in the loop header became `&arr_4[idx]`; dropping the `if (count <= 0) { feec[0] = 0;
  return; }` let the loop's own guard jump to the original's separate `feec[0] = 0` epilogue copy (the
  saves are sunk past the guard); `float scale = (fdd8);` gives the original's fld/fstp copy (a plain copy
  is an integer mov).
- **Call-argument pushes above a `je` in the original = head merging of two arms that both start with
  the same call (0x46C770, 50 -> 40).** Both arms of `if (t) {d = t->Dist(p..); tests} else {d =
  u->Dist(p..); tests}` push the same three slot coordinates; the original computes d in its own if/else
  and then tests `if (t)` again (VC6 threads the second test): `if (t) d = t->Dist(..); else d =
  u->Dist(..); if (t) {..} else {..}`.
- Sweeps that found nothing in this pool: retshape.py (break <-> return 0, 51 WIPs), accx.py (any member
  read through an inline accessor; slow on the big game TUs, no hit in the WIPs it finished) and
  `v = E; T = v;` -> `T = E;` (A5/tools/dupx.py; it does not check E for calls, so read a hit before
  applying it). An adjacent-statement swap sweep (A5/tools/swap2.py: call-free assignments that do not
  mention each other's target) gave two small ones: 0x459090 57 -> 51 (`step = k;` before the colour
  load in all three switch cases; one or two of them alone: 54/57) and 0x455D00 23 -> 20 (top before bot
  in both arms, found in two passes: rerun the sweep after accepting a swap).
- (agent D, sim below 0x580000) **Name call arguments as locals in left-to-right order when the original
  loads them before the pushes (0x55F200, 10 -> MATCH).** The original read `tbl_60[ft]` and `tbl_cols_5e`
  into registers before the `lea` of the third argument (`&tmp`) and before two unrelated stores; ours
  pushed `&tmp` first (C2 evaluates arguments right to left). `int tv = tbl_60[ft]; int cols = tbl_cols_5e;
  Build(tv, cols, &tmp);` matched; either local alone (and tbl/world locals, accessors, store order) stayed
  10-17. A diff where the original computes the later-pushed arguments first and the `lea`/push of the
  first-pushed one comes last is this shape.
- **The same lever for one argument, also into an existing local (0x5774F0, 26 -> MATCH).** A scripted
  sweep (scratchpad/D5/t/argloc.py: for every call with a non-trivial argument, hoist all of them / each
  one / all but one into `T aL = (arg);` before the statement, types from C2679 probes) found `int key =
  g->f128; Find_57FDA0(key, -1, -1, -1)` (26 -> 19); then the permuter's `(g->f104)` parens dropped (20)
  and `id = g->f_fc; Get_410F20(id)` before the call (the original loads the id after the `aboard = 0`
  store, into the eax that store frees) matched. Over the other ~55 sim WIPs the sweep moved only 0x550600
  (88 -> 69, superseded) and 0x55EB60 (175 -> 158: the field's own `unsigned char` type for the local;
  an `int` local gave 174): rare, but cheap (argloc1.py does the single-argument
  calls, argsub.py all subsets for one call).
- **A store into the function's own argument slot is a local reusing a dead parameter (0x550600, parked 88
  -> 50).** The original kept `mark` in a7's slot (`mov [esp+0x28],1`, a7 dead after `if (a7 != -1)
  M_56BC40(a7)`) and had only `c` in its frame; `build` is the never-read a3. Writing `build` as the a3
  parameter and `int& mark = a7;` gave the original's frame and slots. scratchpad/D5/t/argslots.py lists
  every WIP whose original stores into its argument slots (espmap.py per function); most of the 30 hits
  are already modelled or are C2 temps packed into a dead slot (0x562620's offset IV, 0x5685F0's tot),
  which no parameter reuse reproduces.
- Tool pitfalls: a text replacement of a statement that also occurs in an earlier function of the TU
  (0x5774F0's `Find_57FDA0(g->f128, ...)` line is in 0x577200 too) edits the wrong function and looks like
  "my change breaks a MATCH": make replacements unique (D5/t/tv.py refuses ambiguous ones). argloc/slotp
  insert before the statement, so a hit on the body of a braceless `if (c) f(x);` hoisted the read above
  `c`'s call: check each hit's semantics before keeping it.
- Sweeps that found nothing here: slot pointer `T* p = &a->b; (*p)` at each member-read site (slotp.py, 50
  WIPs: one 83 -> 82), a value local at each member-read site (namep.py, 51 WIPs), statement-order
  permutation of adjacent simple statements (sperm.py, 30 WIPs up to blk 30), a shared inline helper for 0x549B20's two
  no-target copies (9 -> 9..44), backward/forward gotos for 0x53FE60's head (28 -> 42).
- (agent A) **Run both accx modes over every WIP, parked ones included: three MATCHes in one TU.** The
  member-read accessor sweep (C4/t/accx.py, default and MODE=self) gave 0x4556E0 (parked 83 -> MATCH: one
  of eight `rows_804` reads, the strncat destination, through `static inline TTechRow* Rows(C* p)`; the
  next two sites alone match too, all eight or the others do not), 0x459E20 (parked 17 -> MATCH:
  `self->fe4c` in the SetScrollX arguments; wave 3 had tried `self->fee4` there) and 0x455930 (47 -> 2:
  `fdd8` through an accessor at the second of two sites), plus 0x4712D0 28 -> 20. It is slow on the big
  game TUs (a few WIPs per hour); running the list from both ends in two scratch copies halves the wait.
- **`jcc exit; jmp top` at the bottom of a loop = a do-while (0x455930, 2 -> MATCH).** The
  first-used-cell search `for (r = 0; r < 5; r++) for (k ..) if (..) { ..; goto next; }` compiled to `jl
  top; jmp next` where the original has `jge next; jmp top`; `r = 0; do { ..; r++; } while (r < 5);` gives
  the original's polarity (for, while, top-exit, `!=`, found-flag and goto-out shapes all stayed at 2).
- (agent C, ui/app) **Name a repeated small expression, or un-name a local, and script both directions
  (0x47DD60 99 -> MATCH, 0x4866B0 23 -> MATCH, parked 0x486210 9 -> MATCH, parked 0x45AB50 18 -> MATCH).**
  The elevation pinch pass took `short dl = w - 1; short dr = w + 1;` next to its `ul/up/ur` offsets instead
  of the inline `t[(short)(w - 1)]` indices (the type matters: an `int` local gave 4, `short` like `w` the
  match); the two reachability floods took the matched sibling 0x486BC0's `int xm = x - 1, xp = x + 1, ym =
  y - 1;` (every old note had tried spellings of the inline `x - 1`, never a name). The reverse matched the
  popup layout 0x45AB50: no `int yb = b + 10;` local, `y = b + 10` and the height `h - ((b + 10) + (b +
  10))` written out; the original CSEs the three `b + 10` itself, and a named local takes another colour
  order (its six earlier y/yb forms all kept yb). The same named offsets replaced 0x47E0D0's three banned
  pad locals (6 -> 4; then the width of the first x1 clamp through an inline accessor: 2) and moved
  0x47E630 101 -> 97, 0x4A83B0 446 -> 396 (`int ym = ny - 1;` for one of its four `ny - 1` reads).
  Tools: scratchpad/C5/t/namesub2.py (greedy rounds; for every repeated `a +- k` declares `T nsK = a +- k;`,
  T = a's declared type, at the start of the innermost block holding all uses, after a's last assignment
  there; tries all uses and each single use) re-found 0x47DD60 from the old source in one compile round;
  unname.py (each call-free single-assignment local with <= 4 uses replaced by its expression) found
  0x45AB50 and two small ones (0x4A83B0 `m = tobj->master_08` 396 -> 394, 0x480C20 98 -> 96 with a
  statement swap). Both are semantics-blind: check that nothing the expression reads is written between
  the declaration and the last use (pointer aliasing is not checked).
- **The matched sibling's local, in the right order (0x5049E0, 21 -> MATCH).** The hotkey bind took its
  matched twin 0x504BB0's `sel` local, but only as `int row = sel >> 16; int col = sel & 0xff; hrow = row;`
  (the twin's own order `hrow = sel >> 16; row = hrow; col = ..` gave 54): try the sibling's locals in each
  order of their definitions.
- What-if results that rule out colour order: 0x4AFAC0's line-1 `cx` forced anywhere from 10 to -200
  changes nothing (the original's zero register in ebp through the text null checks is the #0 web's extent,
  not cx winning ebp); 0x47ED40's x0/x1 tie at 19 broken either way gives 14 (from 4).
- Sweeps that found nothing in this pool: retshape.py (break <-> return 0, 22 WIPs), namesub3 (`*`, `<<`,
  `&` and member-based `p->f +- k` named the same way), int-punned stores (`*(int*)&g[n].x = *(int*)&q->x`)
  to make C2 reload 0x492F80's global like the original (129, same as the plain store; the volatile view
  stays), x+1/y+1 locals in 0x4858E0 (folded), the clean `res[p + 1]` forms of 0x4858E0 (res always folds
  into a pointer IV, 51-65; the original keeps an offset IV and re-reads res from its slot).
- **Take the best measured form from the old notes (0x4AB660, 23 -> 3).** Waves 3 and 4 had measured
  `short k = 0;` before the stance test at 3 (every register of the original, one hoisted `xor`) and left
  the body at 23 because the def was "not at the original's place". A WIP comment that reports a lower blk
  than the body's own is a free commit; grep the notes for `-> N` / `gives N` below the current blk.
- Statement-order permutation (scratchpad/E4/tools/runperm.py over 31 WIPs) and the unname/namesub sweeps
  each gave a few one-to-four point steps (0x4858E0 31 -> 29, 0x480C20 98 -> 96, 0x492F80 117 -> 113);
  removing the permuter's `fp1` slot pointer in 0x415160 was neutral (removed), in 0x4A83B0 it costs 2.
- Also found nothing here: the this-member accessor / `self` sweeps in both modes (B5's accx5.py
  ONLYTHIS=1, 18 WIPs), A5's loopx.py (top-exit loops) and tails.py (hoisted/duplicated tails) over 37 WIPs,
  slot pointers to the params of 0x495AD0's reload-order miss.
- (agent E, sim from 0x580000 / engine-late) **The accessor sweep over the whole pool first, then a cross
  product over the sites it lights up (3 MATCHes: parked 0x580290, 0x5940C0, 0x5D3170; 0x5C56B0 204 -> 122,
  0x5AB8B0 75 -> 24, 0x5AFE40 87 -> 72, 0x593D50 82 -> 70).** C4's accx.py over all 63 open and parked WIPs
  of the pool (two mirrors in parallel) gave single-site hits that no earlier wave had tried: tile a's `slp_0c`
  at one of its two sites (0x5D3170, 10 -> MATCH), the player's `tech_102c` at the first of two sites
  (0x5940C0, 54 -> 7), a group's `f_f4` (0x580290, 37 -> 5), the `pressed_82c` index at the fourth of six
  reads (0x5AB8B0). Where a single site helps, combine the sites of related reads: 0x5C56B0's `obj->x_38`
  / `y_3c` / `z_40` were 152..159 alone and 131 as the `pick.x = X(obj); pick.y = Y(obj);` pair (71
  compiles over the x/y/z site subsets); 0x5AFE40's two Lerp height reads 74 (12 combinations). The marker
  regex in accx.py misses `WIP_FUNC(0x..)   // comment` lines: allow `[^\n]*` before the newline.
- **Short call arguments: re-read the field instead of casting the int local (0x5940C0, 7 -> MATCH).** The
  original copies an int `id` into a second register for a `short` argument (`mov dx,ax; push edx`) where
  ours pushes the int register; `M_5903AB((short)r->field_0)` instead of `M_5903AB((short)id)` (id =
  r->field_0 was loaded just before) gives the copy: C1 CSEs the re-read with id and C2 materialises the
  16-bit conversion as its own temp. A `short sid` local, `short id` and the plain `(short)id` do not.
- **Two block-scoped locals of the same name and type can be one function-scope local (0x580290, 5 -> 4).**
  The `float h` of each loop made two symbols ahead of the inlined `AtG`'s `this`; one `float h` at
  function scope shifts that inlined symbol's id and flips the SIB order of the list load (`[ecx+edx]`
  as the original). The same lever as the old dead pad locals (matching.md "SIB base/index order"), but
  with real source: look for reusable locals before the SIB load when a SIB order is the last diff.
- **Permuter parens kept "for gain" can turn harmful after a later fix (0x580290, 4 -> MATCH).** `(g->y_118)
  - h` had been kept at 45 because it moved the loop-1 Clamp argument loads; with the accessor and the
  shared h it was the last diff (an f32 no-op node in the scheduler window: Decay's argument loads came
  out one slot early). Re-run the "undo permuter artefacts" step after every other lever.
- **A pointer taken before the loop gives the original's pointer IV (0x593D50, 93 -> 82).** The original
  walks the tech records with one `recs_0` load ahead of the loop and `add esi,0x44` per row; ours re-read
  `world->techs->recs_0[m]` per row (calls in the body make the chain non-invariant). `C_cluster_58F260_Rec*
  trecs = g->world_41c->techs_1f4->recs_0;` before the `for` and `tr = trecs[m]` fixed the loop; the
  permuter's `fp1`/`fp2` slot pointers were the old workaround for the same thing.
- **The original's jump table is evidence for duplicated case bodies (0x5C56B0).** A merged `case 0xc:
  default:` scored 3 better than two identical arms, but the original's byte table starts at 0xC (`add
  ecx,-0xc`, the 0xC slot pointing at the default block): the source had an explicit `case 0xc:` with its own
  copy of the default arm that cross-jumping merged. Decode the table (index bytes + targets) before
  merging or splitting case arms; prefer the table-faithful form when blk differs by a few lines.
- **Switch functions that `return 1` from every case: `default: return 0;` plus a `return 1` after the
  switch lets a case `break` (0x5C56B0, 218 -> 204).** Flipping each case's `return 1;` to `break;`
  greedily (25 exits) found one exit whose `break` changes the cross-jump candidate lists the way the
  original merged them (D4's retshape idea for switches that end in `return 1` with a `return 0` default).
- **Permuter-duplicated case bodies merged back (0x5C2370, 183 -> 177),** but not blindly: of three
  duplicated groups, two merged gained and one (the s cases 0/15/16/17) cost 21; check the jump table.
- **Agent A's tails.py matched a parked "scheduling only" WIP (0x5A6030, parked 12 -> MATCH):** both arms of
  the focus if/else ended in `render_area_20->Unlock_45FE10(..)`; written once after the if/else, the second
  Draw's argument loads came out in the original's order (the old note blamed "[204] lands in edi because the
  scratch registers are taken"). Run tails.py over every WIP, not only the ones with layout diffs.
- **Slot-pointer combinations, not single sites (0x5DA7F0, 94 -> 29).** The note said the world pointer
  loaded for vx/vy at the entry is CSE'd into the default arm (so drag_x is spilled); `ViewWorld** pw =
  &world;` with `(*pw)->` at single sites was no better than 47, and a greedy walk from the base stops at
  61, but the 2^6 subsets of the six world reads of the two edge-scroll SetPos lines gave 29 (eight
  different subsets, all with the first SetPos's object read). scratchpad/E5/tools/slotcombo.py tries all
  subsets (<= 7 sites per member, else singles and pairs) of `(*pp)->` for each pointer member.
- **Greedy accessor search across candidates (scratchpad/E5/tools/accgreedy.py):** accx's candidates (chains
  and bare members) as single-site toggles, accepted while blk drops, two passes. On the near WIPs it found
  nothing accx had not; on big bodies it added one more site each (0x5C56B0 131 -> 122 with a world
  accessor in the alt2 Find_130, 0x5C2370 177 -> 175).
- **Name a value like its siblings are named (0x59B0E0, 24 -> 10).** The north offsets were `short o_nw/o_n/o_ne`
  locals but the south-diagonal ones written inline as `t[(short)(wd - 1)]` / `t[(short)(wd + 1)]`; giving
  them `short o_sw = wd - 1; short o_se = wd + 1;` next to the others moved the width load into ecx in the
  prologue (the old "rr pick" diff) and gave the original's `lea eax,[edx+1]` (C2 still evaluates them at
  their uses). When some members of a family of expressions are named locals, name the rest.
- **A store through a pointer as the alias barrier the original had (0x5D4DC0, 22 -> 21):** with start_tx
  written directly, C2 forwards `start_tx = centre_tx - a` into the later `start_tx += b` (one register
  sum); the original keeps the `+= b` as a memory RMW. Writing the statement between them (`start_x = ..`)
  through `short* px = &start_x` stops the forwarding and lets the start_tx store sink like the
  original's, which the old `short* tx` for start_tx itself did not.
- Reject sweep hits that undo structural evidence: slotcombo's 0x5C56B0 122 -> 111 put `(*pp)->` into the
  explicit `case 0xc:` arm only, which makes it differ from the default arm the original's table merges;
  retshape's 114 there flipped a `break` of the inner type switch into a `return 0` (semantics).
- Sweeps that found nothing here: prioscan on 10 mid WIPs (none closer except the known), statement
  permutations of assignment runs on 24 small WIPs, the int-width and `mov r,r` copy scans (the copies
  sit in colour-order differences, not CSE breaks).

## Lessons from wave 6 (2026-12-21)
- (agent E, sim from 0x580000 / engine-late) **Greedy unname over the whole pool (3 MATCHes with the follow-ups:
  0x5AF950 61 -> MATCH, parked 0x5AEE00 24 -> MATCH; 0x5C56B0 122 -> 96, 0x596FC0 147 -> 130).** C5's unname.py
  replaces one local per compile; scratchpad/E6/tools/unnameg.py applies the best one and rescans (block-scoped:
  the replacement stops at the declaring block, so a same-named local in a later case is not touched). 0x5AF950's
  label layout went 61 -> 43 in three rounds (tw, hw and the permuter's `fp1` slot pointer), the tx ternary
  assigned straight to tx instead of through a `tmp3` local gave 37, another round (yy, the second tw, fp2) 3.
  The parked 0x5AEE00 (four waves of "const 1 web vs wait0 web") had a named `wait0 = si - 1` whose web took
  eax: written `wait = si - 1` at both sites it was 2. Check each hit for a reordered call: unnaming 0x5D5210's
  `fx = (short)pk.x` scored 250 -> 185 but moved the pk.x `_ftol` after the pk.y one (rejected).
- **`x -= 1.0` on a float vs `x = (float)(x - 1.0)` (0x5AEE00, 2 -> MATCH).** The compound form scheduled the
  `w++` between the fsub and the fstp; the explicit narrowing gave the original's fstp-then-inc. Same value
  (C's compound assignment converts back to float). scratchpad/E6/tools/compound.py tries `v = v op (e)` and
  `v = (T)(v op e)` per compound assignment; nothing else moved in this pool. Reject its `(short)` hits on
  int/unsigned operands (0x5806B0, 0x5D5210): a narrowing the source did not have.
- **The last diff was a jump-threaded `else if` (0x5AF950, 1 -> MATCH):** `if (!shape) {..} else if
  (!shape->count) ok = 0;` gave `jmp`, the original `je` reusing the shape test's flags; written as a separate
  `if (shape && !shape->count)` it matched. A sweep of the same rewrite over the pool's 34 other else-if chains
  (tools/elseif.py) found nothing else; it needs the first arm not to change the tested value.
- **Move each declaration through its block (tools/declmove.py; 0x5D2DA0 15 -> MATCH, 0x5AFE40 72 -> 44,
  0x5AA870 56 -> 50, 0x5AA4C0 73 -> 70).** `int n = 0;` before the list fills instead of between `list[2]` and
  `list[3]` (where the permuter had put it) gave 4, and then the permuter's other "kept for gain" edit, the
  swapped `b1 = 0; b0 = 0` corner clear, turned harmful: back in b0/b1 order it matched (wave 5's "re-run the
  undo-permuter step after every other lever" again). The tool only checks that the variable and the init's
  operands are not touched in between: reject moves of a field read across a call or above its null test.
- **One function-scope local for block locals of the same name (tools/scopehoist.py; 0x5AFE40 30 -> 15,
  0x593D50 51 -> 40).** Both arms of 0x5AFE40's mode test declared `int hi`; one `int hi;` at function scope
  halved the diff (the SIB-order lever of 0x580290 in wave 5, here moving register roles). The two `for (int j`
  effect loops of 0x593D50 likewise. Merging differently named block locals of one type (tools/mergevars.py)
  and hoisting loop-invariant member chains into locals before loops (tools/loophoist.py) found nothing.
- **Greedy argument locals (tools/argg.py = argloc.py applied and rescanned; 0x5AFE40, parked 0x586330 35 -> 24,
  0x5D5210 250 -> 237).** 0x5AFE40's e-Lerp took `int ea = ..; int bc = ..;` in argument order (declmove then
  moved bc after ea: 36 -> 30) and the first Lerp an `int ha` for its ra height; 0x586330 an `int id` right before
  CanReach (the same id named at the loop top for all three reads: 58..62). accgreedy over the changed bodies
  afterwards: one more site (0x5806B0's IsSet `player_f4`, 25 -> 24).
- Smaller: 0x5DA7F0 29 -> 25 (the warp's drag stores x before y like cases 7/8, swap2), 0x59B0E0 10 -> 9 (`t++,
  x++` loop step order), 0x5806B0 26 -> 25 (`by` before `bx`). Tool fixes: C5's namesub2.py took the local's type
  from the first match in the whole file (a `float fy` of another function gave 0x5D5210 a float temp and a fake
  139); search only the function (fixed in E6/tools). A5's swap2.py crashed on statements whose lvalue has no
  identifier (5 WIPs never swept). With fixed types namesub2 found nothing in this pool.
- (agent A, gfx/game/xaudio) **A "struct" that models two adjacent stack slots can be the wrong model: 0x4522D0
  (315 -> MATCH) had a `count` and a `first` local.** The WIP used `struct { int count; TTechNodeA* first; } st`
  with `st.first = cur;` to reproduce the original's store of the first node after the first BuildBoxes call.
  The sweeps lit it up from two sides: argloc (the first call's `rec->field_0` as a local, 315 -> 236) and a
  semantics-breaking swap hit (`st.first = cur` above the call, 120), both saying that store is not what it
  looks like. It is the home of a named `first` local (C2 stores a spilled web at its def even when every use
  is served from the register), and block 2 passes `first`, which gives the original's `mov ecx,edi; push ecx`
  copy that pickwhatif had located ("one more rr pick in the first block"). `int count = 0;`, `TTechNodeA*
  first = BuildBoxes(..);`, `cur = first;` after the 0x6D BoxCount and `first` in block 2: MATCH (a separate
  `first` next to the struct had cost a frame slot). When the original stores a value nobody reads, look for
  a named local whose home that is before modelling the slot as a field.
- **Re-derive "original quirk" claims from the asm (0x43A0C0, 34 -> 19: a logic fix).** Three waves had worked
  around a third counter the original "zeroes and reads but never increments". Following each `inc [esp+X]`
  showed three real counters: agree (all seven values equal), differ, and the players in state 2, which ours
  added to differ; the test is `agree + differ < dropped - 1`, the result `differ > agree`. Same calls and
  immediates, so the call/immediate logic check could not see it. When a note says the original does something
  odd (a dead counter, a value read but never written), map every stack slot's def/use first.
- **argloc over the big WIPs too, in rounds (0x458120 227 -> 162, 0x453FC0 182 -> 176).** FillRect coordinates
  as locals before the call (`int yb = ..;` in both j loops: 189; the bar's `xs`/`xe`: 166; `xs`/`xe`/`c` in the
  other start/end block: 162), re-running argloc after each accepted site; the Find_5953D0 result before
  Deps_5958F0. Wave 5 ran it only up to blk ~100. It also took 0x456840 5 -> 2 (`TTechRow* r = &rows_804[i];`).
- **Block-scoped locals at function scope (A6/tools/hoistdecl.py: 0x488930 287 -> 254, 0x46B270 208 -> 196,
  0x5F5C60 728 -> 715).** For each local declared in a nested block (all same-name same-type declarations
  together) it moves `T x;` to the top of the body and keeps `x = e;` in place; GREEDY=1 repeats. The hits were
  frame-slot sharing: 0x488930's `Vector3 h` shared a slot with `d` (its WIP note listed the original's offsets;
  with h at function scope the permuter's `tmp1` copy became pointless and was dropped), 0x46B270's `int z` is an
  address-taken out-parameter. The reverse (sinkdecl.py) and for-init hoists (hoistfor.py) found nothing here.
- **A swap hit can be the binary's own statement order (0x488930, 254 -> 248):** the original stores
  `nearest_B8->id_04` to its slot before pushing the FindEffect argument, so `self2 = ..` goes above the
  `grp = FindEffect(..)` line. Check the original before rejecting a load/call swap; the call-order hits in the
  same run (Inc vs field_B4, Reset vs slot_31, two FillRects) contradicted the binary and were rejected.
- **A guard's spelling picks the entry registers (0x43CEC0, 11 -> 3):** `if (ids == 0 || 0 >= n)` loaded cmd
  into eax and built ids with `lea`; `if (!ids || n <= 0)` gives the original's `mov edi,cmd; add edi,8`. A
  comparison-flip sweep (A6/tools/cmpflip.py) found nothing else over 33 WIPs.
- **namesub2 names member + local sums too (0x459090, 51 -> 45):** `int py = fe64 + y;` for the icon y used in
  two Draw calls; the position matters (after y: 46, before the +0x1FC switch: 45).
- **Undo permuter/guided-search edits again (0x445270, 69 -> 67):** dropping a `fp1 = &r->x_02` slot pointer and
  turning `left <= x1` back into `x1 >= left`. Most kept ones are still gains (0x46B270's i_s1/tmp1/tmp2,
  0x488930's fp1: 203..408 without).
- **Tool pitfall: the wave-5 scripts' marker regex `WIP_FUNC\(%s\)\n` skips WIPs whose marker line carries a
  comment (7 WIPs in this pool: 0x4522D0, 0x456470, 0x44A440, ...).** Those runs die with a traceback that a
  summary only shows as a missing `base N` line, so the WIP looks swept. Fixed copies in A6/tools
  (`[^\n]*\n`); 0x4522D0's argloc/swap hits came from rerunning on these.
- Found nothing here: cmpflip, parens (redundant parentheses around simple operands), sinkdecl, hoistfor,
  slotcombo, accgreedy up to blk 105, loopx/tails on the marker-comment WIPs; prioscan on 0x43A0C0 (best 14)
  and guided_search --prio on 0x456470 (prio pair 4, no spelling).
- (agent B, ui screens 0x4B..0x51) **Compare the jump tables themselves, not only blk (0x4FF020, parked 1 ->
  MATCH; 0x4E4CE0 175 -> 164).** blk counts no table difference when the tables only differ in length: 0x4FF020's
  last diff after the SIB fix (below) was a population switch whose original dword table has a ninth entry (an
  explicit `case 75:` whose body equals the default, so the two share a target but own a table slot); 0x4E4CE0
  had two `switch (cur)` jump tables where the original has byte compare chains (`test al,al; cmp al,1; ..`): `if
  (cur == 0 || cur == 1 || cur == 2) .. else if (cur == 3) ..` and a 4-arm else-if chain also gave the original's
  0x478 frame. scratchpad/B6/tools/jtcmp.py decodes every `jmp [r*4+T]` / byte index table of the original
  (entries counted while they point into the body) and of our obj (relocated entries) and prints switches whose
  entry count or index bytes differ; over 39 WIPs it flagged these two plus the parked 0x4DE050/0x4CA540.
- **A matched sibling's inline helper shifts C2's temp ids (0x4FF020: the SIB order of a temp + hoisted base
  add).** The opdump (docs/matching.md "SIB base/index order") showed `i + 0x27f6` (temp id 0x3F2, key 0x1FC80)
  beating the hoisted `&s - 0x27f6` (0x5B7, 0x16DC0); any +14..+584 on the temp ids before the loop flips it,
  which no spelling of the loop did. The 44 default stores written as the same `Init4FE070(&s)` inline that the
  matched sibling 0x4FE070 uses moved the temp to 0x412 (key 0x10480) and the load became `[base+i]`. When a SIB
  order is decided between two compiler temps, look for a block a sibling writes through an inline helper;
  scratchpad/B6/tools/opid.sh FILE FUNC REGEX prints one function's opdump5 rows.
- **`f(i) != f(j)`: C2 calls the operand with the larger reshaping key first but keeps the source operand order
  in the cmp (0x4F8710, 4 -> 2).** The original calls Get(j) first and compares `cmp eax,ebp` (Get(i)'s result
  first); the WIP had written `Get(j) != Get(i)` to get the call order. `Get(i) != Get(j)` keeps the call order
  and fixes the compare. A sweep that swaps the operands of every comparison (scratchpad/B6/tools/swapcmp.py,
  `all` = every compare, GREEDY=1 accepts) found one more: 0x50A8A0's `who == field_a30` as `field_a30 == who`,
  356 -> 296 (one of ~200 compares; a greedy second pass found nothing).
- **E's scopehoist lever again, here the biggest step (0x4BF9D0 18 -> 4, 0x4E6C30 139 -> 131).** The path
  finder's six step blocks each declared `int ny`; one function-scope `ny` fixed the hm1/temp slot order of the
  old note (any single block alone: 18); 0x4E6C30's three `short k = SlotIndex(..)` the same way. My copy of the
  sweep: scratchpad/B6/tools/hoistdecl.py (each declaration, each same-name/same-type group, all).
- **Run C5's name/unname sweeps on the big WIPs too (0x4BA810 196 -> 106, 0x4E6C30 131 -> 111).** namesub2 named
  the four `size[0] = width + 1` sentinels (`int limit = width + 1;` in the measuring block); unname removed a
  `SRec1224* r = f121c` snapshot taken before a call where the original re-reads +0x121C after it; after that the
  permuter's `int* fp1 = &f121c->f0` (kept "for gain" in an older wave) cost 6 and went.
- **`while (1)` and `for (;;)` are not the same to VC6 (0x4BC750, 112 -> 108).** A5's loopx hit came from `while
  (1) { if (!(n != 0)) break; .. }`; the same loop written `for (;;)` stays at 112. When a top-exit loop form is
  suggested, try both spellings (scratchpad/B6/tools/loopform.py swaps them per site).
- argloc's insertion point is the statement start: on a braceless `if (c) f(x, nb++);` it hoisted `nb++` above
  the test (0x4E4CE0 "164 -> 81", an unconditional increment): the D5 pitfall again, reject.
- A statement order "kept for gain" that differs from the binary was restored (0x4C0380, 22 -> 60: the original
  clears the cell before Unlink; the reversed order only won through an extra `this` use).
- Sweeps that found nothing in this pool (39 open + parked WIPs): tails (A5), argloc beyond 0x501F70 (86 -> 85),
  accx5 both modes and the chain mode (one 1-point accessor in 0x4E6C30), swapadj/slotcombo/dupx, zero-test
  spellings (`!E` <-> `E == 0`, `E` <-> `E != 0`, scratchpad/B6/tools/zsweep.py), mergeloc.
- (agent A, later the same wave) **The wave-5 sweeps pay off on the big WIPs too, and again after every accepted
  edit.** accgreedy (E5) over blk 105..450: 0x429A50 92 -> 50 (the "Rejecting player" log handle through an
  accessor at one site), 0x488930 248 -> 224 (path->count_0c and path->flags_20, two sites each), 0x46B270
  196 -> 170 (ids_D8 / recs_DC at one site each); namesub2: 0x449290 264 -> 160 (`int k2 = k + 2;` for the third
  stance button). Re-running unname after removing 0x445270's `fp1` slot pointer found the `left`/`right` locals
  that the pointer had hidden: written out like the middle rows' tests, 67 -> 41. Keep a per-WIP loop: accept,
  re-run the cheap sweeps (namesub2, unname, argloc, swapadj, cmpflip), then accgreedy.
- (agent D, sim below 0x580000) **A named block-local counts in N_b: un-name it to flip a priority tie
  (0x562620, 18 -> MATCH).** prio.sh showed n (49) tying with the offset IV temp (49, higher tie) and losing
  ebp; both differed only in the loop-body block (N=11: the IV gains 2*N*2 there, n is live-through and
  loses N*2). The open-byte flag `int fl = nd->open_4 == 0;` was a folded block local that still counted in
  that block's N. Writing it as the store itself, moved to fl's place (`e->flag_0 = nd->open_4 == 0;` before
  the f4/count stores) made N 10 and n won; inlining it at the old store (C5's unname.py) gave 2, because the
  compare then moves. scratchpad/D6/t/unmove.py tries both (move the using line up to the declaration, or
  inline in place) for every single-use local.
- **Un-name several locals at once (0x563200, parked 46 -> MATCH).** `int dy = ..; int dx = ..; int d = dx*dx
  + dy*dy;` -> `int d = (recs_2bc[i].x_8 - (int)u->x_38) * (..same..) + (recs_2bc[i].y_9 - ..) * (..);` (C1 CSEs
  the repeated differences; the named dx coalesced with the x byte across the ftol). Either one alone gave
  26/31; both, plus the element read through `recs_2bc[i]` instead of the `r` pointer, matched.
  scratchpad/D6/t/unnamex.py tries subsets (size <= 3) of the unname candidates, substituting in declaration
  order; it rediscovers this one from the old source.
- **The wave-4 slot-pointer copy, for a local copy of a member (0x52A460, parked 5 -> MATCH).** The original
  loads master_08 once and copies it (`mov eax,edx`) for PickGfx's `from`; with `C_vt621200* u = master_08;`
  used for both the index and `from`, ours had one register. `C_vt621200** pu = &master_08;` with the index
  reading master_08 and `from` = `*pu` (no u) matched. scratchpad/D6/t/copysub.py: for each `T v = E;` with E
  a member chain, tries every assignment of v's read sites to {v, E, (*pp)} with `T* pp = &E;` (3^n).
- **One more live range in a block a range is referenced in raises it by 2 per reference: name a value there
  (0x5539E0/0x553A80, parked 6 -> 4).** prio.sh: t (16) lost esi/edi to i (18) and t wins a tie (redefined
  later); t is pushed in the final Can() call block (N=4), i is dead there. `EJ_Me552* g = g_ej_741f68;
  g->Can(...)` made N 5 there (t 18, the register roles right); left: g's load is scheduled before the pushes.
  Read prio.sh's per-block rows of the two competing ranges and look for a block only one of them is
  referenced in: a named local there (or one fewer, see 0x562620) moves only that one.
- Symbol-counter TU (C_cluster_456360, 0x556D50): the two `g` locals broke 0x556D50 ([120/121]); removing two
  SymPad_556D50 enumerators (name count unchanged) restored it. Run the TU's full match after any edit there.
- Rejected: swap2's `*y = -5000; *x = 0;` (0x52C240, 21 -> 15) reorders stores through two pointer params
  (aliasing changes the result; the binary stores *x first); ids_11cc[k] = o->id_4 instead of the equal
  recs[i].id_0 (0x566500, 12 -> 6) reads another location.
- x87 note (0x5685F0): a float local stays on the x87 stack across a conditional branch unless its live
  range crosses a call (then it is a memory variable, `fstp tot; ... fld tot`); the original's `fst
  [ai home]; fstp total` sum must therefore be a memory variable, which none of 13 spellings here gave
  (sum written twice, no local, parenthesised orders, scratch-TU tests with up to 6 more float locals).
- **Wave-5 sweeps over the whole pool, again: one more parked MATCH and four big drops.** A5's tails.py
  matched parked 0x53F670 (47 -> MATCH: one fail block's `Notify(...)` written in both arms of its if/else,
  written once after it like the four sibling blocks); E5's slotcombo moved 0x5350A0 (12 -> 5: the post-loop
  `inside_obj_20->` reads through `T** pp = &inside_obj_20`); B5's accx5 `self` mode moved the load ctor
  0x55B520 (117 -> 69: `&self->count_f14` as one sub_4BE980 read target) and the this-member mode 0x5633D0
  (190 -> 137: one `recs_2bc[i]` through an accessor); copysub moved 0x5633D0 (234 -> 190: `x > width_2ac - 5`
  instead of the `w` copy) and 0x55EB60 (158 -> 139: two class tests re-read `t->type_8->cls_16` instead of
  the c2 copy). A local copy of a member is a candidate for per-site re-reads: copysub's {v, E, *pp} choice
  covers both directions.
- **The this-member accessor sweep at single sites is worth running on every big WIP (0x550C70, parked 66 ->
  4).** The parked note was "this/u ebx/ebp swap, permute 6x60"; prioscan had shown a forced pair (x 58, u 57)
  giving 4. B5's accx5 `ONLYTHIS=1` found that the second `f308` read (the inner bounds test) through `static
  inline int W(T* p) { return p->f308; }` gives exactly that colour order; both sites, or f30c too: 19..77.
  Left: two frame slots swapped. E5's accgreedy then moved 0x404850 61 -> 43, 0x543ED0 41 -> 39, 0x561340
  467 -> 423, 0x568DA0 200 -> 150, 0x5787C0 96 -> 78, 0x532030 114 -> 101 (one or a few single sites each; a
  second greedy round on the new bases found nothing more). Generated accessors on incomplete types must sit
  inside the body's `#ifndef MATCHED_NATIVE` (the native gate caught one).
- prioscan on 7 near sim WIPs (blk 5..16, current sources): no single or pair match; killing a running
  prioscan needs its parent `prioscan.py 0x...` process killed first (it respawns `--one` workers).
- (agent C, ui/app) **A struct field written through a second base register = a member sub-object used as an
  object (0x412530, 225 -> 222; shared S4199Rec.hpp).** The ring-record ctor in the original stores pos_c.x/y/z
  as `[ebx]`, `[ebx+4]`, `[ebx+8]` with `ebx = lea [rec+0xc]` (the member-init ctor of the S4199Vec pos_c set
  that base up) while pos_20's body stores stay `[edi+0x20..]`; ours wrote only pos_c.x through ebx. The ctor
  body's `pos_c.x = 0; pos_c.y = 0; pos_c.z = 0;` as an inline `pos_c.Zero()` (the sub-object's own `this` is
  the member-init base) gives the original's stores. Read big register-swap diffs for such shape lines: they
  are cheap structural fixes hidden among hundreds of colour lines.
- **Frame one slot short with two block locals sharing a slot: declare one at function scope (0x412530, 222 ->
  201).** The original reads the event count into its own slot ([esp+0xc], frame 0x210) where ours packed it
  with the ring loop's `n` (frame 0x20C). The same `int ne;` at the top of the function (declaration order
  irrelevant: 120 permutations, all 201) gives the extra slot; block-scoping the other counts costs 9-25.
  scratchpad/C6/t/widen.py tries each address-taken block local at function scope.
- **`this->f` against a local view's `m->g` fixes a commutative operand load order (0x47C270, 7 -> 5).** With
  `S47C270Map* m = (S47C270Map*)this`, `m->width * m->height` loaded width first and imul'd height (the
  original: height into the register); every spelling of `m->a * m->b` and accessor at either operand kept or
  broke the order, `this->width * m->height` (the real class's field for one operand) gives it: the same
  CSE-key family as wave 5's `self = this` + one `self->` read. scratchpad/C6/t/viewsite.py tries each
  `view->f` site as `this->f`.
- **Run accgreedy over the big WIPs too: four hits there (0x47C270 15 -> 10, 0x417A40 223 -> 213, 0x496480
  373 -> 364, 0x4A83B0 394 -> 385)**, then read the remaining diff by hand: in 0x47C270 caching the s8ef4
  delete pointer (wave 3: worse) became a gain after the accessors (10 -> 7). Re-try a rejected form after
  every accepted step.
- Sweeps that found nothing new in this pool: swap2 (all 37), viewsite (0x47C270, 0x417A40), argloc, loopx,
  tails, dupx, slotcombo (one-point hits only, 0x415160/0x419850 not taken), guided_search (12 mid WIPs).
  prioscan: 0x412530 `_fd$` >= 707 gives 107 (pure colour order r vs fd; no source lever yet), 0x417A40 best
  200 (no), 0x47C270 none. Reload order before a call follows the live ranges' ids, ascending (corrected in wave 12;
  this note said heap addresses; 0x47E0D0).

## Lessons from wave 7 (2026-12-22)
- (agent G: tpnl_obj, tu_5BDDB0, xaudio_kernels, unitaimodule, tribe_map, small ui/sim TUs) **Put a counter's
  increment where the original's `inc` is (0x5AA4C0 70 -> 50, 0x5AA870 50 -> 25).** Both panel draw loops had
  `k++;` right after the AddCell call; the originals increment k at the end of the body, after the column
  wrap (0x5AA870 fused with the `if (k > last) break;` test: `inc eax; cmp eax,[last]; jg`). Moved there (k is
  not read in between and no `continue` sits in between, so the value is the same) the row y took the
  original's frame slot (in 0x5AA870 the dead `busy` parameter's home, as the old note had described) and half
  the register diff went. scratchpad/G7/tools/sinkinc.py moves every `x++;` / `x--;` / `x += e;` line alone to
  each legal earlier or later boundary of its block (it stops at a use of x, a jump, a label or a nested
  block): over this pool it also found 0x5BEC70's `n++` (34 -> 22). Read where the original's `inc`/`add` of a
  local sits before trusting the source order of side-effect-free updates.
- **Failure blocks that the original lays out at the end of an arm: `goto` forward to a label there (0x5BEC70
  34 -> 15, 0x5AA4C0).** 0x5BEC70's original places its "unset" block (`if (used != 2) return 0;`) after the
  switch, at the end of the `if (used)` arm; `if (v == -1 && (i == 10 ? !f6c : (i != 11 || !f70))) goto unset;
  ... switch {..} continue; unset: if (used != 2) return 0;` gives that layout, where the old `ok` flag
  materialised a setne and the goto forms with an `if (0) { unset: }` block or an else-if chain gave 32..44.
  In 0x5AA4C0 the type scan stores 0xa489 on the loop's fall-through and 0xa48a on a branch target behind it:
  `for (..) if (diff) goto diff; str = 0xa489; if (0) { diff: str = 0xa48a; }` (break + `if (i >= cnt)` or
  `if (i < cnt)` forms add a compare). Left in 0x5BEC70: the ternary's first arm becomes a `sete`.
- **A local that the permuter added to one copy of repeated code belongs in every copy (0x5F7CE0 14 -> 5).**
  The jstereo branch kept `int tmp1 = getbits(..); code = tmp1;` "for gain" and was the only copy with the
  original's `[code*12 + group]` SIB order; the same two statements in the XK_SMP macro fixed three of the
  four other copies. (VC5; the first copy has the plain order in the original, and a plain first instance
  flips the second one instead: per-copy temp ids again.)
- **The original's blocks are evidence for an if-chain over a ternary (0x5AB8B0, not applied).** kind is
  built with branches (a4 tested first: 6/4, else 5/3, a byte in a3's dead slot) where `a4 ? 4 : 3` folds to
  setne; `else if (a4) kind = 4; else kind = 3;` gives the block shape but moves the &rec[pressed] pointer from
  eax to edi (24 -> 35). Noted in the WIP comment; a later lever may make it pay.
- Sweeps that found nothing more here (A5/B6/C5/D5/D6/E5/E6 tools copied to G7/tools, marker regexes fixed):
  tails, loopx, swap2, swapcmp, unnameg, namesub2, argg, unmove, copysub, scopehoist, hoistdecl, compound,
  declmove over the near WIPs (0x5AAD10, 0x59B0E0, 0x4C1910, 0x49D7E0, 0x5AB8B0, 0x5A9040, 0x4C9C30,
  0x447E00, 0x586820, 0x586330) and accx5 (this/self), accgreedy, slotcombo, swapadj over part of them; the
  shared machine made each tpnl_obj WIP take ~1 h per tool set, so 0x5A7950 / 0x417A40 / 0x412530 were only
  partly swept. Statement-order permutations of the found arm in 0x5BEC70 gave the `found = 1` move
  (18) that is NOT the binary's order (noted in the WIP).
- (agent E: C_scr_game, tu_4834F0, scr_sed, tpanel, tsound_driver, rge_player and small TUs) **A local copy of a
  pointer member, read through the member at every site (0x4DF6B0 3 -> MATCH, parked 0x41AC60 8 -> MATCH).**
  Symptom in the original: the value is loaded into eax, tested, and only then copied into a callee-saved
  register (`mov eax,[esi+0x1214]; test eax,eax; je; mov edi,eax`) inside the taken arm; ours loads it straight
  into edi. In both bodies the source had a named copy (`SGSelObj* o = (SGSelObj*)player_1214;`, `g = (Gfx*)gfx`
  with `field_04 = g`); writing every read as `((SGSelObj*)player_1214)->` / `((Gfx*)field_04)->` (no local)
  gives exactly that copy (C2's CSE web of the member read). In 0x41AC60 the right expression is the member the
  parameter was stored into, not the parameter (`((Gfx*)gfx)->` for the flag test also matches, `gfx` everywhere
  does not). Six waves had tried slot pointers, an `int sel` copy, helpers taking o, re-reading field_04 in
  the branch: the plain un-named form was never in the list because C5's unname.py skips locals with more
  than 4 uses (o had 7): scratchpad/E7/tools/unname7.py lifts the limit, E7/tools/varsub.py greedily
  replaces single read sites of a variable by an expression.
- **Check such a substitution against the original's loads before keeping it.** varsub on 0x4E6C30's `sel`
  (also a `player_1214` copy) scored 110 -> 83 with three sites read from the member, but the original reads
  those sites from sel's stack home (`mov eax,[esp+0x1c]`); its five `[esi+0x1214]` loads are exactly the
  source's five member reads. Rejected (it reads a different location than the binary).
- **accgreedy's bare-member mode on a big WIP, again (0x4E4CE0 164 -> 79):** one `player_1214` read (the
  M_52C040 test) through `static inline int Sel_4E4CE0(TRIBE_Screen_Game* p) { return p->player_1214; }` put
  the #0 constant web back into edi and ebx = 1 for the rest of the function (the old note's "const #0 web
  takes ebx"). Wave 6's accx5 sweep on this body had found nothing; accgreedy's toggle list (113 sites with
  MAXC 30) reached it.
- **loopx on a short scan loop inside a huge body (0x50A8A0 293 -> 239):** `for (i = 0; ; i++) { if (!(i <
  10)) break; if (who == field_918[i]) return 1; }` (`while (1)`: 297, do-while: 307). The edit moved the
  symbol counter of the SymPad TU (0x51A2E0 4 -> 6); `Scripts/types/sympad.py Source/ui/scr_sed.cpp 0x51A2E0
  40` in a mirror found 4 enumerators (runs 3-4, 11, 13, 34) that give 4 back. Run the SymPad scan after any
  edit in scr_sed.cpp, not only after declaration changes.
- G's sinkinc.py (same wave) on parked 0x441330 (42 -> 40): the 8-bit flush path's `g_6696f0 -= 8;` moved
  below `g_66A484 >>= 8;`, the binary's store order (+0x66A488, +0x66A484, +0x6696F0); the natural 16-bit
  path without the guided-search goto still loses (46).
- Smaller: 0x484BE0 33 -> 27 (D6 unnamex: x0, x1 and y1 un-named into the loop bounds together; each alone
  33..36) and 27 -> 25 (`maxd = (float)(maxd + 0.5f);` for `maxd += 0.5f`, E6 compound.py).
- Rejected: compound's `g_66A484 = (short)(g_66A484 | code << g_6696f0)` (0x441330 42 -> 29, a narrowing),
  swap2's rec.f10/rec.f14 store swap in 0x4E4CE0 (79 -> 75; the binary stores +0x70 before +0x74), copysub's
  `(*pp_p)` reads of src->parent in 0x4845F0 (95 -> 87; the original reads p from its stack home). Clean
  rewrites from the asm of 0x4845F0 (156) and 0x4851C0 (191) scored worse than their permuter forms (95, 175).
- Sweeps that found nothing more in this pool (E6/D6/B6/A6/G7 tools in E7/tools): tails, loopx, swap2, unname,
  argloc, namesub2, scopehoist, declmove, compound, elseif, accgreedy (MAXC 30 and 80), unname7, copysub,
  unnamex, swapcmp, zsweep, loopform, cmpflip, hoistdecl, sinkinc (one hit, above). Hand tries that did not move: 0x51A2E0's
  exits with the natural Wallace_scn1 chain (14 return/goto/label placements, 15..17: the name-empty return
  then merges into the shared epilogue), 0x520170's `ch` spellings, 0x4A15B0 (a4/a5 tie at prio 26, a5's live
  range is created first), 0x4834F0's levelW/levelH re-reads (18 at best), 0x484BE0's `j = size + y0` first
  def for the original's spilled sum.
- (agent B: engine-late view / tribe_main_view, gfx rge_unit_group, sim tribe_player / tribe_game / tribe_command,
  small ui/sim TUs) **A `sub reg,K` per iteration with `lea [reg+K_i]` uses is C2's strength reduction of
  `n * K`, not a hand-decremented variable (0x5A6B60, 30 -> MATCH).** The inventory blink loop draws each
  active row at its DrawRow column minus 0x43 per row drawn so far. Five waves wrote the compiler's output
  (`xoff += 0x98` once, `xoff -= 0x43` per drawn row, per-case `xoff + K`) and C2 then strength-reduced one
  `xoff + K` into a second IV in every spelling. The natural source, a drawn-row counter, `int n = 0; .. n++;
  switch (i) { case 0: case 1: Draw(xoff + 0x17f - n * 0x43, ..); ..}`, matched on the first compile: the
  `sub ebp,0x43` is the SR of `n * 0x43` and an SR temp is not reduced again, so the per-case `lea` stays.
  When a WIP steps a variable by a constant inside a loop and reads it with several offsets, write the
  counter-times-constant form.
- **Undo the permuter's "kept for gain" edits that contradict the binary, after the other levers (0x46B270,
  170 -> 52).** Its WIP header listed them: a commutative swap `dir * 3.0f` (the binary calls the same cdecl
  scalar*vector operator as the `5.0f * dir_10` line below it; `3.0f * dir`: 164 -> 107), float temps
  tmp1/tmp2/tmp3 for the DrawLine arguments (wave 6 had measured them as gains; after the next fix both
  DrawLine blocks are byte-identical without them), SaveValues and a flag clear swapped (the binary calls
  SaveValues right after Refresh and clears bit 9 after the relayout: restored in the binary's order). Grep
  the `permute:` notes and compare each listed edit with the original's code. Some were logic changes the
  permuter accepted as "store swaps": 0x5D5210's fourth search loop had `x1 = x0 + 5` after the x1 clamp
  (fixed to the binary's order, 237 -> 231).
- **A float compare whose memory operand is loaded onto the x87 stack (`fld [r]; fcompp`) where the
  original has `fcomp [r]`: assign the left side to a float local inside the condition (0x46C980, 18 -> 6).**
  The third test already read `(l = sqrt(..)) > nearR`; writing tests 1/2 as `(l = sqrt(..)) < farR` gave
  the original's `fcomp [farR]`. Likewise `(float)fabs(..) > g` (fabs returns double) gave 0x46B270's `fcomp
  [g]`. Before that, copysub.py found the re-read `form_F0->type_00 != 1` in place of the cached `ft != 1`
  (34 -> 18): the member read between the tests stops C2 from CSE-ing the sqrt across them (the original
  recomputes it per test).
- **`{ unsigned* f = &flags; *f &= ~m; }` for clears inside an `if` that tested the same flags (0x46B270,
  110 -> 52):** with plain `flags_FC &= ~m` C2 reused the tested value across the x87 compare; the original
  reloads `[esi+0xfc]` after it. The same form for the bit-9 clear kept the form_F0 load after the store.
- **Small dword clears in a load ctor: a 5-int `for` loop gives fresh `xor r,r` + `[ebp+disp]` stores (C2
  unrolls it), unrolled source stores reuse the function's zero register (0x59BC60, 93 -> 26).** Same lesson
  as the matched 0x59C600 in that TU. With both clears as loops the clear bytes are exactly the original's,
  but an i-reconstruct temp in the 9.13 loop exit then loses its split piece (`add eax,ebx` instead of `lea
  ecx,[ebx+eax]`) and every later round-robin pick is one off (98); memset for the 9.17 clear scores 26. The
  faithful form can score worse while an upstream pressure effect is still missing; note both.
- **Layout of an if/else whose arms share a returning tail (0x4712D0, analysis only).** RPO lays out the
  jcc fall-through first and the target arm last; with a tail copy per arm the original's A, T, B-jmp-T
  needs cross-jumping to keep the then-arm's copy, but the epilog join's candidate list is in reverse
  creation order, so the else-arm's (later) copy survives (A jumps). Inverted/dup/goto/label/no-else forms
  all gave A, jmp, B, T or B first. The same function's entry block needs `t = 0;` and `e = 0;` each right
  before its own `if` (the original zeroes e after t's arm).
- Tool pitfalls: C6/t/namesub2.py still has the file-wide type lookup; copying it after E6/tools overwrote the
  fixed one (its 0x5D5210 "237 -> 151" was the known float fake; with `short` it is 243). Copy E6's last.
- Found nothing over the 31 open and parked WIPs of this pool: tails, loopx, swapadj, unmove, unname,
  namesub2, argloc, scopehoist, hoistdecl, accx5 (this/self), declmove, compound, zsweep; copysub only the
  0x46C980 hit; guided_search on 5 near WIPs; SymPad scan 0..64 on 0x5A2800 (flat: its last diff is the
  back-edge reload order edi/ebp); `while (1)` for its `for (;;)` (2 -> 21); the dead-store `volatile` of
  0x5D8B30 cannot be replaced by plain locals or an inline no-op call (both eliminated, 342). (Wave 12, e1729b50: an inline helper
  with a test whose arms both return 0 does it, no volatile.)
- (agent C: tribeinformationaimodule, tribetacticalaimodule, rge_victory_conditions, tu_445850, tribe_world*,
  diplomacy, rmm land, path finder, objective, make_obj, tu_465490, shear) **A switch compare tree is built
  before cross-jumping: explicit `case X: return -1;` ids must be separate case bodies (0x560E10, parked 91 ->
  MATCH).** The original roots its id map at 0x15 (left: a [4..0xB] dword table) where ours rooted at 0xE8 with
  one [4..0x9B] table; "the -1 group written out moves the root to 0x21A" (old note). The byte index tables
  show which ids are explicit (own index, default's address: 0x9B; 0xEB/0x14A/0x166; 0x1DA..0x2B6) and 0x1BA is
  a tree node; written as one `case a: case b: ...: return -1;` group they count as one target, as separate
  `case X: return -1;` bodies each counts (cross-jumping merges them into the default return afterwards, so
  the bytes and the index tables come out identical). One more explicit id sat in the dword table (no index
  information): a toy switch in a scratch TU (C7/t/toy.py: every case returns its own value, compile, print
  the cmp/base/table sequence; C7/t/swtree.py for the real body) found that only 5 or 6 there gives the root
  0x15; 6 (the Elite Skirmisher, top-of-line like the other -1 ids) was taken. VC6's tree is not a plain
  median split: probe it with toys instead of reasoning about it.
- **Full cross product of exit forms, not greedy flips (0x562F20, parked 2 -> MATCH).** The last diff was the
  inner class switch's fall-through (`je case_0x20` + default block next vs ours `jne default`). Every single
  break/return flip had been tried; 0x9F's fail arm `return 0;` AND the inner `default: return 0;` together
  (with the inner cases on `break;`) matched. C7/t/xshape.py lists the exits that are provably equivalent
  (`break;` leaving a switch whose next statement is `return K;`, `return K;`, `goto L;` to a `L: return K;`,
  `break;` <-> `continue;` at a loop body's end) and tries the full product when small, else singles + pairs +
  greedy.
- **Map the original's frame per variable before guessing scopes (0x55B520 69 -> 38).** C7/t/slotmap.py
  pairs the original's and our `[esp+X]` operands on aligned lines (same push depth there), adds the delta to
  our symbol's `_x$ = -N` from the /FAs listing and prints the original's frame offset for each of our
  variables; t/origslots.py prints the original lines that touch a given frame offset (a slot we have no
  variable for: here a spilled `&e->last_10` CSE temp, in 0x55EB60 a spilled `this`). Shared slots in the
  original are scope facts: the track-loop n shared the k-loop count's slot (n block-scoped), len shared the
  list values (len wrapped in a block, the six list loops on one function-scope lv): 69 -> 46 from a 2^5
  scope product; then a greedy over declaration edits (C7/t/scopex.py: hoist same-name block locals, sink
  function-scope `T v;` into the innermost block, wrap a mid-body declaration and its uses in `{ }`, split a
  nested `for (v =` into `for (T v =`) took kn to function scope: 38 (that one fixes the frame size at the
  cost of kn's slot; the original shares kn with n). Over the other 28 WIPs scopex found one step (0x4A83B0
  385 -> 382: its two `cnt` locals as one).
- **Check which column is the original before trusting an old note.** match.py's LEFT column is the
  original; 0x446090's notes (two waves) said "the original loads the width after the null test" where the
  original loads it before malloc and stores `any = 0` after the test (ours does the reverse). Re-derive such
  claims from `match.py --target`.
- Rejected (logic or binary order): copysub's 0x58EA60 `b`/p_80c site split (17 -> 8) re-reads p_80c twice
  (two loads the original does not have; the Font colours' rr phase then lines up by accident); swap2's
  0x571760 next/prev (14 -> 12) and 0x5787C0 sub_f8/f_fc (78 -> 76) stores reverse the binary's store order;
  declmove's 0x566500 `int id = -1;` at the function top (12 -> 2) adds an entry store (the found path's
  registers then match: the #-1 web and a split grow-block pointer become only-edi neighbours of the i*24
  temp; ralog), noted in the WIP.
- Sweeps that found nothing more here (copies of the A5..E6 tools in C7/t, marker regexes fixed): loopx, tails,
  swap2, dupx, argloc, unname, unmove, namesub2, compound, declmove, scopehoist, hoistdecl, swapcmp, cmpflip,
  elseif, copysub, widen, zsweep, loopform, swapadj over the 18 WIPs up to blk 36 and the big ones up to
  0x565E30; accgreedy, accx5 (self and this modes) and slotcombo over the 18; xshape over the switch WIPs;
  jtcmp flagged only 0x560E10. pickwhatif on 0x5D1D70: no single or pair shift matches (the reload's position
  is scheduling, not the rr phase).
- (agent H, stat_obj / pnl_txt / tu_4927C0 / rge_command / tribe_combat_object / tu_591BC0 and five more TUs)
  **Read the original's call order against ours: hoisted call results are permuter debris (0x534940, 86 -> 64).**
  `int r1 = rand(); int r2 = rand(); fa = r1 * ..; fb = r2 * ..;` where the original computes fa between the
  two calls: each `rand()` written inside its own fa/fb expression. A call-sequence diff finds such spots fast:
  scratchpad/H7/tools/callseq.py FILE ADDR (after `match.py FILE --asm`) aligns the original's call targets
  (direct, vtable slot, IAT) with the /FAs listing's; a block of calls that moves (0x496480's Find/Add pair)
  points at a layout or cross-jump difference, a missing/extra call at a merged copy.
- **`if (k < d) A else B` and `if (k >= d) B else A` lay out differently (0x534940, 97 -> 86).** The swapped
  form put the lower arm after the V170 block like the original; an older note said "else-first gives the
  same layout" -- re-try arm order whenever the original's arm sits out of line.
- **A dead `cmp` in the original = an if/else whose arms are identical (0x593D50, 40 -> 34 -> 31).** The
  original's `movsx ecx,[eax+2]; cmp word [eax+4],1; push 3; push ecx; push 3` came from
  `if (w4 == 1) Set(3, a, 3); else Set(3, a, 3);` with `int a = w2` read first (the arms cross-jump into one
  call, the compare stays); `short v = 3; if (w4 == 1) v = 3;` folds the compare away. The sibling arm with
  different constants also wanted `int a = w2;` before the if/else (movsx hoisted above the jcc).
- **A goto into the arm that holds the original's surviving copy (0x496480, 359 -> 346).** The original's
  `!Clear` arm jumps into the goalIdx block's `node = Add(goal)`; `if (!Clear) goto addGoal; ... if (goalIdx
  < 0) { addGoal: node = Add(..); }` reproduces it where the two separate copies did not merge.
- Literal scale constants again (0x534940: `* 3.0518509e-05f`, `* 0.5f` instead of the rdata globals fixed the
  fmul operand order), and a loop counted on the variable the original reloads (`n--` instead of `k--`, k == n
  there: 61 -> 58).
- Found nothing (record so nobody repeats): a struct view of g_66e804/g_66e808 or int-punned / struct-copy
  appends instead of 0x492F80's volatile (all 129: the global stays promoted in ebp); text/clip pointer locals in
  0x4B7850 (all byte-identical); width spellings in 0x4BA810 (`width -= 10` gives the original's `sub` but
  spills the pre-sub value: 141); a local dllimport SelectObject there (the original's `call esi`, but hdc and
  the zero register swap: 134).
- (agent D: rge_moving_object, Com_hand, tzonemapdata, tribetacticalaimodule, rge_sprite, pnl_edit, ...) **One
  positive accept test per arm, then `break` to the shared `return 0` (0x526550, parked 8 -> MATCH).** The
  frame-box hit test had `if (mir) { if (x < -x1) break; if (x > -x0) break; } else if (x < x0 || x > x1) break;
  if (y < y0 || y > y1) break; return 1;`; the original's two arms each end in a `jg` that the other arm's tail
  jumps into, followed by one y test. Written as `if (mir) { if (x >= -x1 && x <= -x0 && y >= y0 && y <= y1)
  return 1; } else { if (x >= x0 && x <= x1 && y >= y0 && y <= y1) return 1; } break;` VC6 cross-jumps the two
  y tests and the two `return 1` blocks into the original's single copies. So identical `return <const>`
  blocks *are* merged by cross-jumping (the older "never merged" note is not a rule); what decides is
  whether the tails before them are identical at merge time. Four waves had tried splitting/combining the
  negative tests. D7/t/posret.py tries the simple form (a guard run directly followed by `return R;` ->
  `if (!A && !B) return R; X;`); it found nothing else in this pool.
- **Inline "refuse" copies in the original can be dupB copies of a `goto` (0x4B3DB0, parked 29 -> 15).** The
  filter's original has one accept block, one beep/return-0 block at the end and four more beep/return-0
  copies inside the switch. Written out as `MessageBeep(-1); return 0;` VC6 cross-jumps those copies into the
  final one (jumps.sh shows the @K merges); written as `goto reject;` the jump is replaced by a copy of the
  15-byte reject block (dupB copies any jmp target block of <= 20 bytes up to its ret), which is the
  original's shape. Two steps: (1) `break` from the switch to a single `return 1;` after it and `goto reject`
  for the refusals (29 -> 22), (2) `goto reject` also for the in-switch copies (22 -> 15). Left: one arm
  whose `goto` changes the cross-jump direction of two other tails. Reading the original: a small block that
  repeats at several sites and ends in `ret` is a dupB candidate, not necessarily repeated source.
- **Compare the frames of the whole pool first (D7/t/frames.py: ours vs original `sub esp`).** Four of 31
  WIPs differed. 0x48F990's permuter had added three `Vector3 tmpN = a - b; e = tmpN;` copies ("kept for
  gain"); assigning straight to e/to made the frame the original's 0x344 (was 0x32c, the copies' and the
  operator temps' slots shared differently) and took 517 -> 500; accgreedy then found five accessor sites on
  the right frame (488). The scalar permuter temps in the same body are still gains (removing them: 504-674).
- **A named local for an indexed load moves the load order (0x48D580/0x48D680, parked 4 -> 2 each).**
  `Mask(((float**)pl->tbl_60)[master_08->terrain_table_6E])` loaded the owner chain first; `float* row =
  ((float**)pl->tbl_60)[...]; Mask(row);` gives the original's master-first order. Left: row takes eax where
  the original reuses the index register (edx); inline Row()/Mask() helpers, an int index local, int* row: 2..8.
- Rejected: compound.py's `t = (int)(t / len)` for a float t (0x4915B0, 22 -> 13): the tool took the type
  from a multi-declarator line (`float tx, tz, t;`); a truncation is a logic change. Swap hits that reverse
  the binary's store/load order (0x488930 field_1c/field_2c 212 -> 201, 0x4923D0 ty/tx 94 -> 92) rejected.
- Found nothing in this pool: guardmerge.py (merge/split guard ifs with the same exit), G7's sinkinc,
  posret, round-2/3 sweeps of swap2/unname/namesub2/argloc/declmove/copysub/hoistdecl/unmove/accgreedy on the
  big WIPs beyond the hits above; jump-table shapes all equal (B6 jtcmp). Helpers: D7/t/fx.py (variant runner
  that edits only inside one function's region), accapply.py (re-applies an accgreedy FINAL state, the tool
  only writes it with $OUT set).
- (agent E, later the same wave) **A constant assignment the binary stores after a loop's zero-trip guard
  (0x4E03B0, 19 -> 17).** The original stores `i = 1` before the `Get9B3() >= 1` test and `k = 1` only after it
  (k is dead after the loop); `k = 1; for (i = 1; i <= n(); i++)` puts both before the guard. Written as the
  guard plus a do-while (`i = 1; if (i <= n()) { k = 1; do { .. i++; } while (i <= n()); }`, the same calls
  in the same order) the loop head matches. The old note had tried the comma init, a declaration initializer
  and a while form.
- **Tool pitfall: loopx.py rewrites a brace-less `for (..) if (c) { a; return 1; }` wrongly.** Its statement-end
  scan stops at the first `;`, so the new loop's closing brace lands after `a;` and `return 1;` moves out of the
  loop: still compiles, scores far better (0x50A8A0 235 -> 204, all of the round's "hits" on such loops), and
  is a logic change. Hand-written correctly the same loop gave 235/236. Diff every loopx (and loopxg) hit
  before believing it; the one kept here (the field_918 scan, 293 -> 239) was written by hand.
- 0x50A8A0 239 -> 235: C5 unname removed the permuter's `TSedObj** fp1 = &SEDPL->sel_1a4` slot pointer (both
  reads through `SEDPL->sel_1a4`); SymPad unchanged. Re-run unname after every accepted edit in big bodies.
- (agent A: tribetechhelpscreen, mp_setup, tpnl_tml, rge_master_static_object, tu_551480, small ui/sim TUs)
  **Edits that are worse alone can be the pair that matches: pairx.py (0x5AFE40 15 -> MATCH).** The else arm's
  first Lerp argument as a local (`int ha = ra->rec_20->field_8;`, the original loads both arguments before the
  pushes like the mode-1 arm) scored 24 alone, dropping that arm's `lim` local (the original loads y before
  `bottom + top`) 29 alone; together 2. scratchpad/A7/tools/pairx.py generates singles in the WIP body (argloc:
  each non-trivial call argument as a C2679-probed typed local; unname: a call-free single-assignment local
  inlined; declmove: a declaration line moved within its block), compiles them, then combines the K best that
  CHANGE the score (better or up to +SLACK worse; singles equal to the base are mostly no-ops) pairwise when
  their line ranges are disjoint (difflib hunks). It rediscovers the 0x5AFE40 pair from the old source; on the
  pool it also took parked 0x459310 14 -> 12 -> 10 (x before y, then x0 un-named: tools/pxg.sh applies the best
  and reruns). pairx3.py also tries each new argument local hoisted up to 6 statement boundaries (not across a
  call): that rediscovers 0x45ABD0's `int tw = width_184;` before the tx clamp (right before the call: no
  change; 6 lines up: 49 -> 28), and pairx2/3 treat a bare member name as a non-trivial argument. Reject hits
  that reorder calls: on 0x47A080 the best pairs (217) put the _ftol calls back into the wrong order. Run it
  after the single sweeps; one function costs singles + K*(K-1)/2 compiles (~1 h for a 2 KB body here).
- **SIB order of two named locals = their first-reference order; an initialiser counts (0x5AFE40, 2 -> MATCH).**
  `y + hi` was `[hi + y]` in one arm and `[y + hi]` in the other in the original: one function-scope `hi`
  whose first reference came after `int y = top_190;` (key = id * 32, larger first). `int hi = 0;` at the top
  of the function makes hi's id smaller than y's, so y becomes the base where the original has it (the else
  arm's add kept its order). docs/matching.md "SIB base/index order" lists `pp = 0` first references for
  pointers; a dead init of an existing int works the same way: 0x4598F0's `int cy = 0;` gave the original's
  `lea ebx,[ht + cy]` (26 -> 25). scratchpad/A7/tools/initx.py tries `T v = 0;` for every uninitialised
  declaration (greedy).
- **Check the _ftol order against the binary (0x47A080, call-order fix, 228 -> 239).** The permuter had kept
  `tx0, ty0, tx1, ty1` "for gain"; the original converts x0, x1, y0, y1 (follow the `fld [esp+X]` before each
  `call _ftol` to its float). Call-target checks (check_calls, wip_triage facts, scratchpad/A7/tools/callseq.py)
  can't see it: every target is _ftol. The other callseq differences in this pool were layout (a return block
  duplicated where the original jumps into a shared tail: 0x5C56B0 case 0x64, 0x4F6610; different cross-jump
  merges: 0x458960, 0x451440), not logic.
- **A byte local that C2 re-reads from memory: widen it (0x4598F0 38 -> 25, the volatile stand-in removed).**
  `unsigned char cnt = cell->b20c;` was folded back into `cell->b20c` at each test (the copy is the memory
  byte itself), so the original's frame slot for cnt never appeared and the WIP used a volatile read.
  `unsigned int cnt` (zero-extension = its own web) is kept in the original's [esp+0x28] slot and gives the
  original's `jbe` (int: `jle`, 28); only the byte-sized store is left. When the original spills a value
  that ours re-reads, try a wider (unsigned) type before slot pointers or volatiles.
- **A second counter as the store index moves the pointer IV's bump (0x45ABD0 49 -> 15).** `spot_100[cnt].x =
  icons->x[i]; .. cnt++;` (cnt == i in every iteration) puts the spot pointer's `add eax,0x14` right after
  `cnt++` like the original; `spot_100[i]` bumps it at the loop latch. With `int tw = width_184;` before the tx
  clamp (the original loads the width into ebp there: 49 -> 28) the loop body matched. When the original bumps
  a strength-reduced pointer in mid-body, look for the counter that is incremented there.
- **Arm order from the jump direction (0x5C56B0 96 -> 85).** The original jumps out of line on `obj != 0` and
  lays the hit-scan inline: `if (!obj) { scan } else if (building) obj = ..;` instead of `if (obj) {..} else {
  scan }`. A switch case that owns a table entry but shares the default's body is `case 0xc: default:` (one
  block like the original; here it rotated the round-robin picks from an earlier case, 99, so not applied).
- **Frame order of local arrays (0x4F4920, solved in wave 12).** Declaration order (120 permutations), names, block scopes
  and reference counts (an extra use, a dropped use) never moved `num[256]`/`spec[260]`; only the sizes did
  (equal sizes put num on top like the original, the larger one goes on top otherwise). The original has
  spec (260) below num (256). It is no tie-break: two arrays in separate blocks (title[256], name[260]) share one slot, with the larger size and
  the creation order of the smaller (2cbba973).
- Smaller: greedy declaration moves (scratchpad/A7/tools/declmoveg.py) 0x456470 40 -> 38, 0x459090 45 -> 43;
  0x4E9C20's `int frame = 2;` at the top gives 26 (38) but the original materialises 2 in the loop preheader
  (not applied); initx.py's only hit: 0x4E9C20 `int sel = 0;` 38 -> 37. Sweeps with no further hits here: tails, loopx, swap2, unname, argloc, namesub2, scopehoist,
  compound, elseif, loopform, unmove, copysub, hoistdecl, swapcmp, declmove (E6/B6/C6/D6 tools) over all 31.

- (agent F, rge_map / building object / xaudio / rmm / sim TUs) **A frame larger than ours while ours packs
  locals into dead parameter homes: the parameters may be one by-value struct (parked 0x4CB0E0, 36 -> MATCH).**
  The RMS placement test was declared with 13 int parameters; its three callers already called it through a
  `Check_4CB0E0_alias(int x, int y, S4CB4A0Rec rec)` declaration (the 0x2C-byte record by value). Defined as
  `(int x, int y, S4CB4A0Rec rec)` with the body reading `rec.data[k]`, VC6 no longer puts x1/y1/the row pointer
  into the homes of the unused fields, and the frame grows from 0xC to the original's 0x18 with every slot right
  (four sessions had tried locals, scopes and 127 subsets of separate radius-box locals). When a note says "the
  original doesn't reuse the dead parameter homes", look at the callers: a `rep movsd` into the outgoing area or
  an `_alias` declaration taking a struct means the parameters are that struct.
- **`if (p) delete p;` for a non-virtual destructor plus free (0x47C270, 5 -> MATCH).** The original keeps the
  pointer in a callee-saved register for both calls (`mov edi,[esi+X]; test edi,edi; je; mov ecx,edi; call
  dtor; push edi; call free`); the explicit `p->Dtor_49B030(); free_5F90B0(p)` (cached or re-read, with or
  without accessors, 81 combinations in wave 3) never gave that. Declaring `~T49AFB0();` on the TU-local class
  and writing `delete` does: operator delete is the free at 0x5F90B0 (crt_ident alias `??3@YAXPAX@Z`), and
  check_calls only counts dtors of classes without a marked body. After it the shade size went back to the plain
  `m->width * m->height` (wave 6's `this->width * m->height` workaround was only needed for the old register
  roles). Look for `Dtor_X(); free_5F90B0(p)` pairs in WIP bodies whose original keeps p in a register.
- 0x47E0D0 (2: the reload order before the Smooth call): sched.sh shows the four reloads in one window at equal
  priority (20) in IL order x0, y0, x1, this (symbol order); the original's x0, x1, this, y0 is exactly our
  colour order (ralog rows x0, x1, this, y0), which was a coincidence: the order is ascending live-range id
  (wave 12, a694309f). SymPad 0..70 flat; whatif forcing of any of the four
  ranges (even to its own priority) blows the function up (200-300).
- **declmove found the colour lever of 0x47CDF0 but only as a store move (8 -> 5, not taken).** The old note said
  "forcing `_x$` to 2..11 matches" (x must outrank np so np is split and borrows edi in the grow loop). Moving
  `int nx = 0;` from the top down to the e-field block does exactly that (prio.sh: N of the entry block 7 -> 6,
  of the e block 11 -> 12, both blocks reference x), but the original stores nx at the top. A declmove hit on a
  zero init is a pointer to which block's N matters; look for a reference that moves N there without moving the
  store (none found yet: combined/chained inits, a capExt local, named e-field temps).
- Found nothing (14 near/parked WIPs): unnameg, argg, swap2, scopehoist, declmove, namesub2, copysub, unmove,
  tails, loopx, accgreedy. xaudio is a VC5 TU: the c2 tools and prioscan do not apply there; and in it a
  semantically neutral rewrite of 0x5F3740's tail (if/else instead of early return) broke the MATCH 0x5F6D60
  further down the TU (TU state), so run the whole TU after every xaudio edit.

## Lessons from wave 8 (2026-12-22)
- (agent D: tribe_action_hunt, xaudio, view, Com_hand, mp_setup, rge_command, tribe_combat_object and small
  ui/sim TUs) **One function declared in two view classes is two call symbols, and calls to different symbols
  never cross-jump (0x543560, 83 -> 39).** T6288B8MoveObj, T6288B8MovePt and T6288B8Attack each declared
  `SetByte_409E10`, so case 12's `a->f3d = 1; Prepend(a); a->SetByte(1); return;` and the queue copy in case 8
  called `?SetByte_409E10@T6288B8Attack@@..` and `..@T6288B8MoveObj@@..`: FlowOpts compares operands, jumps.sh -v
  showed identical kinds and no @K. With the three classes deriving from S40SetBulk (one declaration,
  C_vt6288B8.hpp) the tails merge like the original's, and the old `goto queue` workaround went away (case 4
  got its own `mv` and queue code, merged into case 8's). scratchpad/D8/t/dupobj.py lists, per function COMDAT
  in the .obj files, direct calls whose `_XXXXXX` address suffix appears under more than one symbol; over the
  whole tree the WIP hits were 0x4F1440 (`Box_4A5D40`/`MessageBox_4A5D40`, `M_437C60`/`Name_437C60`), 0x449290
  (`M_4AD440`/`Stance_4AD440`) and this one (the 0x5CA7E0 sprintf typedefs are deliberate; class names that
  carry an address, `C_cluster_4A6990` and the `B_`/`G_` ctor views, are false positives). When the original
  shares a tail that ours keeps twice, check that both copies call the same symbol before anything else.
- **Arm order sets the rr phase of identical copies, and only copies with the same registers merge (0x543ED0,
  39 -> 16).** The original cross-jumps all `SetState(1)` copies into one and all `SetState(2)` copies into
  case 8's; ours had one copy each with eax and edx where the original needs the other order. Writing the
  chains else-first (`else if (!M_48F970()) SetState(2); else SetState(1);`, in case 8 and case 11/15)
  generates the SetState(2) arm before SetState(1), so the vptr picks come out edx/eax as in the original and
  the copies merge. pickdiff showed no phase break because the merged copies were gone; read the surviving
  copies' vptr registers in the original instead. scratchpad/D8/t/armswap.py swaps the arms of every `if (C) A
  else B` (B not an if; == / != and ! inverted, else `!( )`) singly and greedily: over this pool's 47 WIPs it
  found nothing beyond this function. Then a pair scan of `break` <-> `return 0;` (t/flip.py, flip2.py; most
  single flips are no-ops) gave 16 -> 5 (case 4's timer exit and case 12's outer break as `return 0`).
- **`short k = f; if (k == -1) k = g;` stores k in both arms; `if (f == -1) k = g; else k = f;` gives the
  original's single store after the join (0x543ED0 16 -> 13).** The same rewrite as a ternary scored the same.
- **`(float)sqrt(..) > x` removed a dead x87 copy (0x543560):** with the double compare C2 kept dy on the stack
  (`fmul st(1)` and an `fstp st(0)` after the compare), the original's `fmulp` appears with the cast (80 -> 78).
- Why short identical tails stay apart (refs/gta2_re/Scripts/flowopt/README.md, "Cost check"): a merge needs
  the jumper's matched bytes plus the larger running total of the two jumps (grown by earlier merges into the
  target) to exceed 20. A `mov edx,[esi]; push 8; mov ecx,esi; call [edx+0x5c]` tail is 9 bytes, so two such
  copies merge only into a target that has already absorbed something; 0x543ED0's last two diffs (case 8's
  `!target2_14` SetState(8), case 12's SetState(3) copy) are of this kind. A `goto` into case 7's block (decls
  hoisted so the jump is legal) gives `jne; jmp L`, which dupB copies, not the original's `je L` (30).
- Found nothing (record so nobody repeats): armswap over the whole pool; arm-order, `goto fail` (label in case 4,
  at the end of case 4) and per-site forms for 0x543560's case 6 SetState(0xc) copies (pickwhatif @58-1 @62-1
  gives them eax, but the merged copy then survives at case 6's last site where the original keeps case 4's);
  `double`/`long double`/`register` temps and three temp-free butterfly forms for xaudio 0x5F6DB0 (185..262);
  IV spellings for parked 0x447E00 (2).
- (agent E: tribe_building_object, tpnl_obj, tribe_scenario, C_scr_game, tribetacticalaimodule, xaudio_kernels,
  tu_445850, tribe_world_5CE750 and small ui/sim TUs) **A constant arm that the original lays out of line with a
  `jmp` past a later test is a jump-threaded edge: put the test after the if/else (0x52F320, 3 -> MATCH).**
  `if (ok) { frac = (t - b) / t; if (frac > 1.0f) frac = 1.0f; } else frac = 0.0f;` laid the zero block after
  the compute block; the original jumps to it near the end and back. With the clamp after the if/else
  (`if (frac > 1.0f) frac = 1.0f;` once), the zero arm's clamp test is known false, C2 threads that edge past it
  and places the zero block exactly where the original has it. Same logic, one statement moved out of an arm.
- **The reverse: an arm the original does NOT thread (`xor eax,eax; mov [v],eax; jmp test`) while ours jumps
  straight to the else block: assign through a ternary (0x5CE750, parked 19 -> 5).** `if (fseek(..)) size = 0;`
  before `if (size > 0)` was threaded into the else write; `size = fseek(f, 0, 0) != 0 ? 0 : size;` keeps the
  original's block order and the write block at the end. Left: VC6 makes that ternary `neg/sbb/not/and` where
  the original branches (every arm type/cast/order spelling: 5; inline helpers 19..129). **Corrected in wave 12 (882b0861):** no ternary. A plain
  `if` arm, and the later test has a redundant operand: `if (f && size > 0)`.
- **n*K strength reduction again (0x5A9040, 39 -> MATCH, first compile).** The score panel's rows used
  `off += 0xe` per drawn row with `ty = y + off` and `ty + 0xe` for the rect bottom; the original's ebp is C2's
  IV for `n * 0xe` (frame 0x90 vs our 0x8C was the clue). `y + n * 0xe` for the text/rect top and
  `y + (n + 1) * 0xe` for the bottom (no `ty` local) matched. Grep WIP bodies for `v += K;` (K constant) first.
- **A pointer member the original re-reads after a call: read the later uses through the member, and keep the
  original's statement order (0x5AA4C0, 50 -> 28).** After AddCell the original reloads `o->master_08`
  (`mov ebx,[ebp+8]`) for the +0xB4 test and maxhp; `int maxhp = o->master_08->hit_points_2a;` plus the shape
  pick moved before the `x` _ftol (the binary's order) took half the diff (each alone 64 / 50). Left: the
  +0xB4 test from the same reload (every form that drops the cached t across the call shifts the frame: 109+).
- D's dupobj lever checked on 0x4F1440: unifying `Box_4A5D40` into `MessageBox_4A5D40` is worse (90 -> 112,
  SymPad 0..40 best 112) and `Name_437C60` -> `M_437C60` is neutral: there the alias symbols are load-bearing
  (they keep the two message-box exits apart like the original). dupobj's other hits in this pool were ctor
  view false positives.
- Found nothing (record so nobody repeats): sinkinc, xshape, guardmerge, posret, initx over the 22 nearest WIPs;
  the full G7 sweep set (tails .. swapadj, accx5 3 modes, accgreedy) over 0x532030 and 0x5C2370 (flat at
  101 / 175); pairx3 on 0x5AA4C0 / 0x5AAD10; declmoveg/scopex/initx/pairx3 on 0x550C70 (its last diff is a
  refs=2 slot tie of `this` and `obj`). Hand tries: 0x532030's corners as `float X[4], Y[4]` (frame right,
  197..382), the tmp1/tmp2/tmp4 copies are load-bearing (frame 0x4C..0x50 without them), named extents/wx/wy
  locals 119..481; 0x5A7950's `enemy ? 0x267e : 0x267f` (eq/ne/casts/char/short: 31..194; the original pushes
  the constants in branches) and sum operand orders (C1 canonicalises them: all 31); 0x5AB8B0 with a record
  pointer local (24..82); 0x5787C0's else-chain as continue/goto/nested/switch (all 78: layout unchanged);
  0x4B8FA0 without the volatile (d-first / nested / else-if guard forms: 29..50); 0x5F8460's chosen-synth
  ternaries (19..58); 0x5AA870 with SR `row * 42 + 4` (25..34); 0x5CF1F0 pl[0] reuse and increment
  placement (8..41); 0x4DD780's `mode_540` spellings (17..44: the original reloads it after each team store).
- (agent B: unitaimodule, rge_moving_object, tpnl_tml, tribe_map, tribe_world, rmm script, diplomacy, small TUs)
  **Hand-written countdown loops are the compiler's output; write the plain `for` with the original's counter
  type (0x5AEAA0 parked 3 -> MATCH, 0x48CF00 parked 5 -> MATCH).** Both originals run a counter that is
  incremented and a second one that is `dec`-ed to zero (`dec ebx; jne`). The sources had spelled that out
  (`int left = (short)rows; do { .. row++; left--; } while (left);`, `int i = n; do {..} while (--i);`) behind
  an explicit `> 0` guard. VC6 builds the down-counter itself from `for (short row = 0; row < (short)rows;
  row++)`; with the hand form C2 jump-threaded the `rows = 1` else arm past the guard (0x5AEAA0) and coalesced
  a CSE into the wrong dying register (0x48CF00). The counter type matters: `int` counters 35..51, `short`
  (like the count) 0. In 0x48CF00 the plain loop then let the old slot fix (`fn` declared before px/py/pz)
  work without rotating the loads, which an earlier wave had rejected for that reason: re-try rejected
  edits after a shape fix.
- **`if (c) continue;` at the top of a loop body and `if (!c) { body }` are different code (0x5CA7E0 36 ->
  28, 0x59B0E0 9 -> 6).** The wrapped form changed which pieces of the compared variable (`me`) and the
  row pointer stay in registers at the loop head (the original compares me with its stack home / reloads t
  at the head through a jump past the reload). scratchpad/B8/tools/contwrap.py wraps the rest of the block
  for every `if (X) continue;`, contunwrap.py does the reverse for a loop body ending in `if (X) {..}`,
  cwgreedy.py chains both (over 47 WIPs: these two hits and 0x48F990 488 -> 482).
- **Arm order of an `if (x <= 0) error; else work;` inside a switch case (0x4C7900 97 -> 88).** The original
  falls into the work path for case 6 and jumps to the error print shared with cases 4/5 (which keep the
  error arm first). tools/ifswap.py (every `if (C) A else B` as `if (!C) B else A`) found it; read the
  original's fall-through per case before accepting such a swap.
- Rejected: sinkinc moving `if_depth_289f8++` below the stores that index with it (0x4C7900 97 -> 80: a
  logic change, the tool did not see the uses inside `if (..) x[if_depth] = ..` lines); typesw's `short` for
  a variable filled by a 4-byte read (0x412530); declmoveg's loads moved across calls/tests (0x417A40 165).
- Unifying 0x449290's two 0x4AD440 symbols (agent D's lever) left 0x449290/0x44A440 at 160/64: the
  remaining diff there is colour order, not the merged call.
- (agent C: rge_map, tu_5680B0, tribeinformationaimodule, tu_4927C0, rge_unit_group, tzonemapdata, tribe_player
  and 14 smaller TUs) **A `lea` of a store address left in eax at the end of a `void` body, with the following
  reload avoiding eax, is a return value (parked 0x49ADD0, 6 -> MATCH).** The list Add stored v through `lea
  eax,[edx+ecx*4]; mov [eax],ecx` and then reloaded the count into ecx; eight waves had tried pointer locals,
  references, struct copies, placement new and inline helpers (all 6). `int* Add(int v) { .. int* p =
  &data[count]; *p = v; count++; return p; }` matched on the first compile: eax holds the return value to the
  `ret`, so the store goes through it and the split count load takes ecx. The one caller ignores the result
  (check the callers' code after the call before changing a return type; the mangled name changes, so grep
  Scripts/matched_stubs.cpp too). A byte-copy loop `for (k = 0; k < 4; k++) d[k] = s[k];` is folded by C2
  into one dword move that also forms the address first (6 -> 3), a hint when nothing else gives the lea.
  scratchpad/C8/t/eaxret2.py lists void WIPs whose original writes eax/al before an epilogue without reading it
  again; over the tree it found no other candidate.
- **Three levers that only matched together (0x46C980, 6 -> MATCH).** (1) `l = sqrt(..); if (l > nearR && l >
  farR)` in its own else block gives the original's `fcom [nearR] .. fcomp [farR]` on one value, where the
  condition-assignment form `(l = sqrt(..)) > nearR && l > farR` duplicated it (`fld st(0); fcomp`); (2) the
  original's `cmp ebx,6; je shared; jmp join` (the jcc goes INTO a cross-jumped `type = 2` block, the fall
  through jumps past it) is `if (type == 6) goto set2;` with `set2:` on the surviving `type = 2` (the plain if
  gives `jne join; jmp shared`); the goto needed the path declaration split from its initialiser; (3) the
  late `type = 2;` after the guards, which alone had cost 26 (wave 7 note), is right once (2) is in: 2.
  Re-try a rejected "binary order" edit after every structural fix.
- **`sub reg,K` vs `add reg,-K` (toy tests, 0x568DA0):** VC6 (SP3 and SP5 alike) emits `add r,-K` whenever the
  left operand is a variable or a CSE temp carried in from another block, and `sub r,K` only for an expression
  temp loaded in the same block (`return g->t - 900000;` subs, `return now - 900000;` adds). 0x568DA0's
  matched body reads the field through the accessor in both operands (`W()->t <= K || x >= W()->t - K`), which gives `sub`.
- Found nothing (record so nobody repeats): the full sweep set (loopx, tails, retshape, sinkinc, unname7,
  namesub2, argloc, swap2, initx, xshape, posret, guardmerge, scopex, declmoveg, cmpflip, accgreedy, accself,
  slotcombo, pairx3) on the three PRIORITY WIPs 0x480C20 / 0x47E630 / 0x568DA0; sinkinc, initx, posret,
  guardmerge, xshape, unname7, scopex, declmoveg over the 14 near WIPs; pairx3 on 7 of them; the same plus
  loopx, tails, swap2, namesub2, argloc over 8 near parked WIPs. Hand tries are in the WIP notes (0x480C20's
  (int)x/(int)y CSE, 0x404850's SetState(0xF2) copy registers, 0x53FE60's return-join order, 0x5BEC70's nested
  -1 test, 0x5685F0's E-written-twice sum, 0x46C770's dupB return copies).
- (agent C, later) **An inline helper around a call adds a named range per call without changing the code
  (0x4EA260, 6 -> MATCH; the target came from the 2026-12-17 prioscan row).** The ctor's font table was
  `int f0 = *(int*)g->Font(0x1a); fonts[0] = f0;` x3: the named f0..f2 raised the font block's N_b enough
  for the &panel_804 address temp (prioscan: 42 -> 48) to win ebp over &text_7f0, but each f took eax by
  copy hint where the original makes rr picks (eax, ecx, edx); the plain stores had the picks right and the
  roles wrong (36). `static inline int* Font_4EA260(int id) { return (int*)g_game_6645c4->Font_41F6A0(id); }`
  with `fonts[k] = *Font_4EA260(K);` matched: ralog shows one `$T` front-end temp per inlined call (the
  returned pointer, already in eax), so the block gets the same three extra ranges while the loads stay rr
  temps. `TRIBE_Game* g = g_game_6645c4;` before each call does the same; an inline getter without a call
  inside (`Game()->Font(..)`, `a[i]` wrappers) is folded and adds nothing. Use it when a prioscan row says a
  range in a block with calls needs a few points more (or a range live through that block needs fewer):
  prio = sum of N_b * 2^depth * 2 per reference, minus N_b per block a range is only live through
  (prio.sh shows `sub N` there, not `sub 1`).
- **Old prioscan rows stay useful as targets when the WIP has moved on.** docs/prio_scan.md (2026-12-17) had
  0x4EA260 at its blk-36 form with "temp 42 -> 48 gives 0"; the later named-local form had reached the
  priority by another route at the cost of the rr picks. Read the row against the current and older bodies.
- Fresh prioscan (scratch mirror, 20 of this pool's WIPs): matches 0x47CDF0 (`np` 1 -> -3) and parked
  0x566500 (`di` 60 -> 78); "no" for 0x5A2800, 0x47E0D0, 0x495AD0, 0x5A4E90 (the blk-2 reload-order WIPs
  are not colour order), 0x47ED40, 0x546CC0, 0x5685F0, 0x5BCAD0, 0x495880, 0x55CD10, 0x4712D0, 0x55B520,
  0x53FE60, 0x525D20, 0x46FA60, 0x5BEC70 (11), 0x59BC60; 0x46C770 `this` 29 -> 22 gives 21. Inline wrappers
  that take pointers/floats or contain no call (Dist, IsIdle, FreeIf, a[i] getters, Ftol) add no `$T`.
- (agent A: tribetechhelpscreen, stat_obj, pnl_txt, tribe_main_view, tactical AI, rmm, tu_551480, tsound_driver,
  xaudio_imdct and small TUs) **An add the original performs after a loop's zero-trip guard, into a dead
  parameter's slot, is an induction variable written at the use (0x45ABD0, 15 -> MATCH).** The icon layout did
  `y += h - rows * 0x44 - border; for (..) { spot.e = y; .. if (wrap) y += 0x44; }`; the original computes
  `h - rows*0x44 - border` before the guard but adds y only after it and keeps the sum in y's home. Written as
  `int ry = h - rows * 0x44 - border; .. spot.e = y + ry; .. ry += 0x44;`, C2 strength-reduces `y + ry` into its
  own IV whose start value is formed in the preheader (after the guard) and lands in the dead y slot: 15 -> 2;
  `for (int i = 0; ..)` (i declared after cnt) then gives the original's cnt-first zero stores. Wave 7 had tried
  `int t` + `y += t` placements, an explicit guard, do-while. When a value is "sunk" past a guard the source
  can't express directly, look for a per-iteration sum C2 turned into an IV.
- **A zero-trip guard and an in-loop exit that share a later arm's block: an explicit guard and `goto` into that
  arm (0x455D00, 20 -> 17).** The original's search loop sends its zero-trip test and the id-mismatch exit to the
  `t < 0` arm's `top = bot = -1` block, while the loop's fall-off keeps its own -1 block. `k = i; if (k >=
  count) goto none; for (; k < count; k++) { if (cur != id[k]) goto none; if (marked) { ok = 1; break; } }`
  with `none:` inside the `t < 0` arm reproduces that routing, and `b = h + t` then stays ahead of the test
  (lea) as in the original. The plain for-guard (k = i) cannot route the zero trip there.
- **Bisect a "TU-state" diff by deleting bodies in a scratch copy (0x5DF370).** With every function above it
  removed, 0x5DF370 drops 25 -> 10; ANY single function before it, even `int f() { return 0; }`, brings the
  sink of `now - last` back. 0x5DF040 (which matches only as a TU's first function) placed first and 0x5DF370
  right after: 0x5DF040 OK, 0x5DF370 25 again. **Corrected in wave 12 (9feee6fa):** it was a
  source shape, not TU state. With `moved` declared inside the guard 0x5DF370 matches in its place. (0x5DF040 still matches only as the first function of its file.)
- **Shrink-wrapping follows a variable, not a register (0x4598F0).** Making one statement constant in a scratch
  copy moved `cell` from ebx to ebp; ebp was then pushed at entry and ebx was shrink-wrapped to its first def.
  The original pushes cell's register right before the HitTest call. **Corrected in wave 12 (1fb14989):** early-return spellings do move it: C2
  shrink-wraps only if the region behind the early return has a single exit.
- **A local whose first value has one use is forwarded to that use (0x459310).** `int h = fe64; if (clip)
  return; h -= 2;` compiles to a load after the clip test: C2 propagates the load into the `h -= 2`. An "early
  load" in the original therefore means the first value has a second use, or the load cannot be forwarded.
- **Riscify split registers follow the candidate ops below them (pickdiff -s, 0x520170, 0x456840).** A split
  whose register differs while the code below it in the block is byte-identical means the original made one
  candidate GetReg call more or fewer below it (parity of the eax/edx alternation). **Corrected in wave 12
  (0x456840, f74c6e0f):** an unsplit `cmp byte [eax],0` has nothing to do with free registers. C2 always splits it and folds the pair back if the
  scheduler leaves it adjacent; ours had an fmul in between. Expression order moves it: `6.0f * scale` in one expression.
- **XAudio x87 kernels (VC5): IEEE-exact greedy rewrites (scratchpad/A8/tools/x87greedy2.py).** Per statement:
  commute `+`/`*` operands, add a no-op paren on any node, `a += b` <-> `a = a + (b)` / `(b) + a`, swap two
  independent statements or move one up to K statements (array refs with distinct constant indices and the
  out1/out2 alias group checked); a change is kept when the function's blk drops. Never drop parens around a
  product: VC5 folds `a += (b * k)` into `a - b * (-k)`, a constant the original's pool lacks, and blk does not
  see it (relocations are masked). dct36 682 -> 644, dct12 441 -> 419, dct64 1474 -> 1311 (statement swaps/moves
  gave most); check the result bit-exact natively on random inputs and diff the `$T` constant sets.

## Lessons from wave 9 (2026-12-22)
- (agent D: tpnl_obj, tribe_world_5CE750, tribe_map, tribeinformationaimodule, rge_unit_group, tribe_action_shear,
  rge_victory_conditions, unitaimodule and small sim/ui TUs) **Hand-written countdown loops again, this time with a
  pointer walk (parked 0x5CF1F0, 8 -> MATCH, first compile).** The class-15 count loops were `T** o = l->items; for
  (i = l->count; i > 0; i--, o++) if ((*o)->..)`, which is C2's own output (`dec eax; jne` with `add reg,4`). Written
  as `T** o = l->items; int n = l->count; for (i = 0; i < n; i++) if (o[i]->..)` the colour order of the players
  pointer and the cursor came out like the original (the parked note had asked for "+1 priority, odd delta"). The
  count read once into a local matters: `i < l->count` in the test (31) or indexing through the list (36) re-read
  it, since `count++` on the address-taken counter may alias it. Grep WIP bodies for `i > 0; i--, p++` and
  `} while (--k)` before anything else; over this pool no other WIP had one.
- **prioscan names the range, not the variable: read prio.sh for which one (0x566500).** The 2026-12-17 row "_di$
  60 -> 78" is the new-record path's function-scope di; the found path's di is block-scoped (`_di$NNNNN`) and only
  exists as split pieces. Its 60 is blk N=9 x 3 refs + 8 - 2, so the lever is one more reference in that block
  or three more ranges there; `di + di` folds to `di * 2` in C1 (no extra reference).
- **A label does not stop jump threading; a loop header does (toy, 0x5CE750).** The original's `xor eax,eax; mov
  [v],eax; jmp test` arm (not threaded past the `v > 0` test) appears in a toy only when the test block is a loop
  header; `goto` labels at the end of the arm's block or at the test itself still thread in the real body. (Wave 12: a second operand in the test,
  `f && size > 0`, stops it too, and that was the source.)
- Found nothing (record so nobody repeats): ifswap, contwrap, sinkinc, xshape, armswap over the 15 nearest WIPs
  (0x5AAD10 .. 0x55B520); greedy break<->`return 0` over all of 0x549B20 (jumps.sh: case 0xCA's `break` copy is
  merged at pass 3 into an earlier return tail with n=2, before case 7 becomes the candidate-list head); nested-if
  and goto forms of 0x5BEC70's v == -1 test (39..48: the i == 11 arm goes out of line); record-pointer locals in
  0x5AB8B0 (24..75); natural `attributes[attr]` indexing and no-n-local loops in 0x5D1B90 (5..58); tile pointer /
  `for (int i` forms in parked 0x599E60 (16).
- (agent E: rge_map, Com_hand, rge_command, rmm modules, rge_moving_object, pnl_txt, tribe_main_view, tpanel,
  diplomacy, game_mission, path_finder, tu_588330, explore, tpnl_tml, convert, tu_5BFCC0, trade, tribe_command)
  **`new T[n]` is not `(T*)operator new(n * sizeof(T))`: the new-expression adds a `$T` range in its block (0x47CDF0
  8 -> MATCH, parked 0x5BFD10 2 -> MATCH).** Both are byte-identical calls of `??2@YAPAXI@Z`, but the
  new-expression's result goes through a front-end temp, so the allocating block gets one more live range (prio.sh:
  0x47CDF0's pair-list block N 16 -> 17), which moves the priorities of every range referenced in or live through it.
  0x47CDF0 needed np one step lower (prioscan `_np$=-3`): `pairs_8edc[n] = new M6213Pair[cnt + 2]` alone matched,
  after four waves of named temps, helpers and accessors. 0x5BFD10's last diff (`cmp eax,1; jl` for the original's
  `test eax,eax; jle`: the `> 0` compare's 0 joined the init stores' #0 web and took ebx) went with `new T*[count]`
  plus the natural `count_18 > 0`. Grep WIP bodies for `(T*)operator new(` and `(T*)new_5F8F60(`: in the tree the
  WIP hits are 0x492F80, 0x495AD0 (tu_4927C0), 0x4834F0, 0x4858E0 (tu_4834F0), 0x55B520, 0x566500
  (tribeinformationaimodule), 0x427600, 0x42BAF0 (Com_hand). Scratch test with every allocation as new[]:
  **0x4834F0 19 -> 0** (`terrainCost = new float[n]`, `levels = new C_cluster_483790_Cell**[4]`, `levels[i] = new
  C_cluster_483790_Cell*[w8]`, `levels[i][j] = new C_cluster_483790_Cell[h8]`; agent C's file, not applied here);
  the others unchanged (0x566500 12, 0x55B520 38, 0x495AD0 2, 0x4858E0 29, 0x492F80 113, Com_hand 6 / 7).
- **Read the original for a store before keeping an initializer (0x4E9C20 37 -> MATCH).** Wave 7's initx had kept
  `int sel = 0;` (38 -> 37), but the original never stores sel (only `*out = 0` for names: ScenarioNames writes sel);
  the dead init registered #0 in ebx for the whole entry. With `int sel;` the entry was right and the remaining
  diff was frame's `mov ebx,2`: the original sets the loop's second IV in the preheader after the `count > 0`
  guard, ours before it. The wave-7 lesson's explicit guard did it: `i = 0; if (i < count) { int frame = 2; for (;
  i < count; i++, frame += 4) {..} }` (the do-while form also matches; `frame = 2` at the top 26, `i * 4 + 2` 58:
  C2 then derives frame from the button pointer IV). When the original materialises a loop variable's start after
  the zero-trip test, put its init inside an explicit guard.
- (agent A: tribe_screen_mp_setup, tribe_player, rge_player, view, tu_4927C0, tribe_building_object, tu_5680B0,
  rge_object_manager and 12 smaller TUs) **Run the other agents' wave-8 tools over your pool: each tool had only
  seen one fifth of the WIPs (0x568DA0, 150 -> 63).** B8's cwgreedy (contwrap + contunwrap) found that the shore
  x-loop's `if (x >= 0 && x < map->width) { for (y ..) .. }` is `if (x < 0 || x >= map->width) continue;` in the
  original: 150 -> 68 in one edit, after the wave-8 owner had run every older sweep on this PRIORITY WIP. Then
  a reverse loop whose original re-tests its start (`mov eax,[f]; test eax,eax; jle; lea ebp,[eax-1]; test
  ebp,ebp; jl`) is `if (g->f > 0) for (int j = g->f - 1; j >= 0; j--)`; the old `int j = f; if (j > 0) for (j--;
  ..)` gives `dec; js` (68 -> 63). armswap, cwgreedy and ifswap over all 45 pool WIPs found nothing else that
  keeps the binary's layout (0x59BC60's 26 -> 17 arm swap is the known one that puts the memset arm first).
- **Frames over 0x80: count each variable's memory references in the original before you chase the slot order
  (0x5D46C0, 0x4F4920; analysis).** Slots there sort by refs * 1000 / size (gta2_re regalloc README, "Slot
  offsets"). Count the original's references per frame offset with espmap (scratchpad/A9/t/espmap_all.py prints
  every line, not the first four) and ours from the /FAs listing (`grep -c '_dst\$\['`). 0x5D46C0's dst has 16
  references in the original and 14 in ours, so r1 (15) sorts first; the two missing ones are reloads of
  dst.right / src.right in the overlap test under register pressure, so the real lever is upstream register
  roles. (An alias-breaking `((int*)&dst)[3] = ..` makes C2 reload a dst field and flips the order, 100 -> 77:
  a diagnostic, not applied.) scratchpad/A9/t/qs.py simulates the K&R quicksort: on 0x4F4920's slotlog table it
  reproduces our order exactly and no ref-count, membership or creation-order change of the existing slots gives
  the original's num/spec and this/$T ties, so the table itself must differ there (it did: wave 12, two arrays in one slot).
- **Before taking a `goto` shape, check its rr phase with pickdiff (0x5DA7F0).** A case-6 compare copy with
  `goto redraw` into case 7's tail scored 25 -> 20 with the same pick phase as before, but the original has no
  such copy: its join compare sits after case 6 because case 8's `drag = x, y` two-store tail cross-jumped into
  case 6's identical one (9 bytes; the merge needs > 20 including the jumps' running totals), and ours keeps both
  copies, so dupB lays the join after case 8. Not applied; noted in the WIP.
- Found nothing (record so nobody repeats): xshape, posret, guardmerge, sinkinc, initx, unname7, tails over the 10
  nearest non-parked WIPs; swap2, unname7, namesub2, argloc, sinkinc, initx, loopx, tails, unmove, compound,
  guardmerge, posret, swapadj over 0x404850, 0x5D9B00, 0x4688C0, 0x5D46C0, 0x492F80, 0x5C2370, 0x496480 and the new
  0x568DA0; `new Node_496480` (also `[1]`) for 0x495AD0's node (2); Project_47D410 return/param types for
  0x49F1C0's late y1 load (2); `inline` on Intersect_49CEE0 for 0x49D7E0 (inlines its other callers, 30);
  `tx > -1` for 0x5C42D0 (7, as the old note says); clear loops for 0x5D9B00's two zero registers (41..107).
- (agent C: tribetechhelpscreen, tu_4834F0, tribetacticalaimodule_5795F0, tribe_action_hunt/kidnap, xaudio, pnl_btn,
  pnl_scbr, scr_sed, rmm and small sim TUs) Agent E's new-expression lever, applied in the real file: **parked
  0x4834F0 19 -> MATCH** on the first compile (all four allocations as `new T[n]`). In this pool no other WIP
  allocates through a cast `operator new(`/`new_5F8F60(` except 0x4858E0 (`new Run`: 29, unchanged) and the
  inline Grow of 0x57D850 (`new int[nc]`: 3 / 10, unchanged).
- **`lea dst,[src+K]` in the original where ours does `add src,K; mov dst,src` is a colour-order fact (0x57D850,
  ralog).** The +K temp (prio 16) is coloured after its source's CSE web (the `l.cap` load, prio 24, ecx), so it
  picks up `own ecx-2` from the dying source and beats its copy target's `ebx-1`; it would take ebx (and VC6
  would emit the lea) only with a priority above the source web's. Writing the sum straight into the target
  (`nc = cap + 32; if (nc <= n) nc = n;`) gives the lea but raises nc's priority above the buffer pointer's (roles
  swap, 10). Read the temp's ralog row before trying more spellings of the sum.
- **A blk-1 WIP whose bytes equal the original except jcc lengths and targets (0x53ECA0): one surviving copy of a
  dupB-duplicated return block sits elsewhere** (`xor al,al; pop esi; ret` after case 7's last block instead of
  case 4's; the 24 extra bytes are long jcc's to it). The full 2^9 product of `break` <-> `return 0` over the nine
  case-level exits (no `default:`) stays at 1; gotos that route the `!target` fails into case 11's AI test (the
  original's block map) 17..59.
- Found nothing (record so nobody repeats): cwgreedy, ifswap, armswap, sinkinc, initx, guardmerge, posret, typesw
  over the 20 WIPs up to blk 58; unname7, namesub2, argloc, swapadj, scopex, declmoveg, compound over the 11 up
  to blk 29; dupobj over the 19 TUs (only matched bodies); goto from case 12's null-target arm into case 10's
  SetState(3) copy in 0x543ED0 (7..16); base/f20 locals and k spellings in 0x5F3740 (17, and they break a later
  MATCH in the VC5 TU); inline call helpers for 0x45BFD0's Latency/GetMe/timeGetTime ($T ranges: 2).
- (agent B: tu_551480, xaudio_kernels, tribe_combat_object, tribeconstructionaimodule, C_scr_game, stat_obj,
  tribetacticalaimodule, tzonemapdata, tu_445850, tsound_driver and small ui/sim TUs) **A guard-then-tail-call
  as a ternary return moves a priority by the join (0x5539E0 and its twin 0x553A80, 4 -> MATCH).** Both had
  `if (!s) return 0; EJ_Me552* g = g_ej_741f68; return (unsigned char)g->Can(t, 0, (float)s->f14, 1, 1, x);`,
  where the named `g` was the wave-6 lever (one more range in the Can block lifts t over i) but pins the this-load
  in ecx before the float slot's `push ecx` (the original loads ecx after it). `return s ? (unsigned char)
  g_ej_741f68->Can(..) : 0;` with no `g` matched on the first compile: the select's join changes the block the
  tail lives in, t gets the priority g used to add, and the this-load stays a temp. When a named local is
  only there for its priority and costs a scheduling diff, try the guard as a ternary/select before helpers.
- **`if (!match) continue;` -> `if (match) { rest }` fixed a frame-slot tie (0x550C70, 4 -> MATCH).** The last
  diff was `this` and `obj` (refs=2 each) in swapped frame slots. reflog's walk showed obj reaching its second
  reference (the CanPlace this-load in the inner loop) before `this` reached its second (the outer latch's
  reload), and the tie in the slot list goes to whoever reaches its final count first. B8's cwgreedy found the
  fix: wrapping the rest of the outer loop body after the type test in `if (type == u || type == -1) { .. }`
  changes the walk order without changing a byte of code. Slot ties between same-count locals are worth a
  contwrap/cwgreedy run even when no register differs.
- **Tool pitfall (scratchpad/B9/t/elsewrap.py, fixed): an arm "ending in goto" is not an unconditional jump.**
  The first version accepted `if (C) { ..; if (!V24(..)) goto place; }` as a jumping arm and wrapped the rest in
  `else`, a logic change that scored 5 -> 3 on 0x5350A0. Check that the arm's last top-level statement is the
  jump before moving code into an `else`.
- **ralog's `only ebx+200 area@L` term is a lever of its own (0x52B110, diagnosis).** A `char` parameter live
  across a call can only use bl, so every range coloured before it pays +100*w on ebx; that is what sends `o`
  to ebp where the original has o = ebx, vis = ebp (prioscan's other fix: o 26 -> 24). An `int` copy of the
  char (`int a = area; if (..) a = 0; .. if (!a)`, homed in area's slot) drops the term and gives the
  original's roles at once (8 -> 5) but costs a movsx and dword store/test; a spelling that keeps the byte
  in memory without the term is still open. Read the `terms:` lines of the rows that land wrong before
  chasing priorities: a neighbour's "only" preference decides ties as much as the order does.
- **Home store at the definition vs a conversion temp at the use (0x575F30, 0x536450; both solved).** In both the
  original's int value lives in a register and is written to the stack only where an x87 `fimul`/`fild`
  needs it (0x536450: into a temp slot shared with ay/angle), while ours stores the variable's home right
  after its def (0x546CC0 is the mirror case: the original has the extra home store). Toy TUs
  compiled with `c2.py raw stock`: a named local, a CSE'd field read, an inline accessor or an int-parameter inline helper all
  give the store at the def. Solved: 0x575F30 by an inline getter (wave 11); 0x536450 was slot order, `steps` computed
  whole in each arm (wave 12, aedede27).
- Sweeps over this pool (B8 cwgreedy/ifswap, D8 armswap, guardwrap, elsewrap, ternret over 44 WIPs; prioscan
  on 19): the two levers above plus prioscan's known 0x52B110 `o` row; prioscan "closer" only for 0x534940
  (the spawn loop's master_08 CSE temps 84 -> 118 give 35: target must lose ebp to them) and 0x4E03B0
  (lagFrame 62 -> 51: 15).
- (agent E, later) **Run the wave 8 shape tools over the WIPs their authors did not own (0x47E630 97 -> MATCH,
  0x4BAFB0 138 -> 97, 0x48F990 488 -> 482).** B8's contwrap (`if (X) continue;` -> the rest of the body in `if (!X) {..}`) and D8's
  armswap had each been run only over their own wave-8 pool. On this pool contwrap took the terrain-grow loop's
  `if (t->terrain == ter) continue;` to `if (t->terrain != ter) {..}` (97 -> 11, the whole register story of the
  wave 3..8 notes); the rest was source order the binary shows directly: ul, up, ur, dl, dr (the matched 0x47DD60's
  order, 11 -> 4) and the eight flag zero stores in the original's store order (read the `_n$` .. `_se$` offsets
  from the /FAs listing, map them to the original's `mov [esp+X],reg` sequence: 4 -> 0). armswap's only hit was the
  last arm of a tag `else if` chain in 0x4BAFB0 (`else if (mbsicmp(tag, "i") != 0) <unknown>; else {..; goto
  addRun;}`). The other agents' pools have not had both tools either (scratchpad/E9/w8/sweep.sh runs armswap
  greedy + contwrap + ifswap over a list).
- Found nothing (record so nobody repeats): prioscan over 0x43CEC0, 0x427600, 0x431960, 0x4BF9D0, 0x53FE60, 0x588560,
  0x4312B0 (all "no"); armswap/contwrap/ifswap over every WIP of this pool (hits above only); a dead-init sweep
  (each `T v = K;` dropped singly, E9/tools/dropinit.py: no hit that keeps the logic); an explicit-guard sweep
  (E9/tools/guardx.py: the previous statement of each `for` moved inside `i = a; if (c) {..}`: no hit beyond
  0x4E9C20); `new T[n]` on 0x427600/0x42BAF0; `float**` tbl_60 without the cast for 0x48D580 (2); hand tries in
  the WIP notes (0x47E0D0, 0x43CEC0, 0x427600, 0x42BAF0, 0x431960, 0x429A50, 0x48D580).

## Lessons from wave 10 (2026-12-23)
- (agent E: tpnl_obj, rge_player, tribe_combat_object, tribe_map, tribetacticalaimodule, rge_sprite, pnl_btn,
  tribe_world, tu_445850, tribe_game, cliff generator, tu_465490, tu_5C5330, tribe_building_object, tribe_scenario,
  xaudio_imdct, tribe_dialog_config, tcommspeedcontrol, tribe_action_kidnap, tribebuildaimodule, tribe_dialog_vote)
  **Run every wave-9 tool over the files its author did not own: B9's elsewrap matched 0x5CA7E0 (28 -> MATCH)
  on its first run over that file.** The .per scan loop's `if (n >= 100) break; ..; if (findnext(..) != -1)
  continue; break;` became `if (n < 100) {..} else break;` (variant B). The same sweep: 0x5A7950 31 -> 24 (`if
  (icon != -1) {AddRow; ..; return;} else {..; return;}`), 0x5B88C0 57 -> 53 (`if (Ptr9A9()) {sprintf; ..} else
  return 0;`). Agent B had run elsewrap over its own pool only; dropinit / guardx (E9) and ternret / guardwrap
  (B9) found nothing new here. Tools: scratchpad/E10/b9t (elsewrap, plus elsecase.py: the same rewrite for an
  `if (!x) {..; return;}` at case level, R cut at the next case label; 18 sites over this pool, no gain).
- **A dropped initializer that scores better can be a logic fix, not a logic change: read the original first
  (0x534940, 57 -> 55).** dropinit's `int n = 0;` -> `int n;` hit looked like a change (the `mb <= 0` path jumps to
  the gate, which reads n), but the original reads n's slot unset there too; and its gate tests projectile_144
  only when `changed` (the !changed path jumps straight to the `n > 0` test), so our `proj >= 0 || n > 0` was a
  logic difference. `(changed && proj >= 0) || n > 0` plus no initializer gives the original's jumps. A
  per-WIP count of calls / jcc / cmp-immediates, original vs ours (scratchpad/E10/t/shape.py, imms.py) is a cheap
  screen for such spots: over this pool it flagged 0x534940, 0x5C56B0's gather-point copies and the
  0x5C2370 / 0x5787C0 constant registers (the latter two RA, not logic).
- **Layout is decided in dupB when nothing falls into the return block (0x53ECA0, diagnosis).** With gta2_re's
  ildump C2 (built privately: a stand-in root with 3rdParty/gta2_re_compile_tools and build_vc6/x87_c2/stock
  symlinked, `Scripts/flowopt/ildump.py`; compile with `c2.py raw <abs tree path>`, since compile_tu joins the
  tool name onto build/c2), the boundaries after the 2nd FlowOpts (`10765cda`) and dupB (`10765ced`) show the
  whole story: our layout ends [case 7's SetState(8) head][a `mov ecx,esi; call` tail kept from n=2 SetState
  merges][xor al,al][epilog], so the return-0 block is fallen into and dupB's first loop moves that chain up behind
  case 7's `jmp`. The original's join sits behind the first `jmp` to it (case 4's SetState(6)), which dupB does
  when nothing falls into the return block. So look at the IL at those two boundaries before scripting more
  break/return products: they show which merge builds the chain.
- **A `goto` into a shared block lays the target out early, a per-arm copy can restore a test's sense
  (0x531470, parked, 17 -> 16).** Reverse postorder visits jump targets first, so `goto change` from the top test
  visits the change block before the store and the store is laid out first; the original's `jne store`, change
  falling through, means its top test reached a separate copy (laid out last and later cross-jumped away). With
  its own M_531550 copy in the top arm the 0x80 test comes out like the original; the copy stays because its
  argument register (ecx) differs from the kept copy's (eax; the original's edx).
- Found nothing (record so nobody repeats): 0x53ECA0: case-7 test spellings (else-if: 17, nested / && break /
  return: 1), empty cases / `default: break` / the return cases moved: 1..47, the six fail guards as else arms
  (2^6 product): 1 at best, cjrev (all lists reversed): 90. 0x5C56B0: direct `obj->world_x_38` copies (the
  original's movs) shift the rr phase (154; accgreedy from there 111). 0x5AAD10: inline type/identity helpers
  for the edi copy (3 / 24). armswap / contwrap / ifswap / cwgreedy, and E9's polish set (loopx, tails,
  retshape, posret, swap2, unname7, namesub2, argloc, initx, sinkinc, xshape, compound, unmove, guardmerge) over
  the eight tpnl_obj / tribe_map / tribe_game / cliff WIPs; dropinit / guardx over all 42; ternret / guardwrap /
  elsewrap over the 25 non-B, non-xaudio WIPs (hits above only). Tool pitfall: running w8/contwrap, ifswap or
  armswap through a symlinked mirror path breaks `#pragma once` (C2011 redefinitions): pass the real path.
- (agent B: tribe_screen_mp_setup, view, unitaimodule, tribe_world_5CE750, xaudio, tu_4927C0 and small sim/ui TUs)
  **Give each arm its own copy of the shared tail and let cross-jumping merge them (0x4F6610, 7 -> MATCH; parked
  0x5D45E0 8 -> 4).** 0x4F6610's `if (-1) {..} else if (changed) {..} else {..}; LoadEx; Play; return 0;` became
  `LoadEx; Play; return 0;` at the end of the -1 arm and of the changed arm (the same-civ arm keeps the tail after
  the chain): the two identical copies cross-jump (the changed arm jumps into the -1 block's `ba0 = M()` like the
  original), and the register allocator saw three copies, which is what the original's manager loads needed. Four
  waves had tried per-arm locals, gotos, three LoadEx copies; guided_search's goto_join (one copy plus `goto`)
  found 3 and the second copy 0. A script now does the subsets: scratchpad/B10/tools/tailcopy.py (if/else-if
  chains followed by a tail ending in return/continue/goto, or the end of a void function; every subset of
  arms; `GREEDY=1` iterates), tailsw2.py (switch-level `break;` sites -> tail copy, greedy). Over 44 WIPs/parked
  of this pool: the two hits above, 0x412530 201 -> 175 (whole-function tail copied into two version arms:
  diagnostic only, not a plausible source), nothing else.
- **C2's block layout can be read off the IL now (0x4F8000).** `c2.py raw ildump FILE` (variant built once with
  build/c2/_root Scripts/flowopt/ildump.py) plus scratchpad/B10/tools/rpo.py prints the IL blocks at boundary
  10765998 (kind 26 = label, 17.389 = jcc, 17.390 = jmp), the simulated reverse postorder (jump target first) and
  the actual order after the layout/loop-sink pass (107659c0). On 0x4F8000 that order already had loop2's return
  block right after the loop (as the original); FlowOpts moved it down afterwards. Use it to tell RPO/sinking
  effects from FlowOpts ones before trying source shapes: `if (c) A else B` puts B (the jcc target) first in the
  DFS, so an arm only goes out of line when it is the jcc target (`if (!c) B else A`), and an `else ;` alone adds a
  block that changes register priorities (0x4F8000 5 -> 67).
- Found nothing (record so nobody repeats): B9 ternret/elsewrap/guardwrap, E9 dropinit/guardx over the whole pool
  (dropinit's hits all drop a needed init); guided_search (3 rounds) over all 44; strength-reduction escapes for
  0x4F8710's colour loop (unsigned/long, 2D array/struct for colors/civs/ai: 58); `#pragma optimize("p", on)`
  with unnamed bdy/bdx/na for 0x492890 (54); x87/flag folds for 0x5CE750's zero arm (`x -= x`, `x &= 0`: 19).
- (agent A: tribetechhelpscreen, scr_sed, tribe_action_hunt, pnl_edit, tu_4834F0, stat_obj, tribe_command, rmm
  script/land modules, pnl_msg, tribe_master_building_object, tu_488160, tzonemapdata, tsound_driver, C_occgrid,
  tu_43F8B0, tpnl_tml, tribecivilianunitaimodule) **Exit copies are a two-way lever: write one `goto` target out in
  place and turn one written-out copy into a `goto`, greedily over both (0x4B3DB0 15 -> MATCH).** The edit filter's
  last diff was the '-' arm's `MessageBeep; return 0;` (the original keeps it as an inline dupB copy of the reject
  block, ours cross-jumped it into the reject tail); wave 7 had found `goto reject` there alone worse (35..48). With
  case 4/5's filename refusal written out first (`goto reject` -> its own beep/return, 15 -> 8) the '-' arm's `goto
  reject` matched. Which copies cross-jump and which jump dupB copies depends on all the copies together, so try
  the pair moves jointly. Tools (scratchpad/A10/b9t): gotoinl.py (every `goto L` replaced by L's straight-line run
  up to its jump), gotoinl2.py (+ every written-out copy of a label's run replaced by `goto L`), gotoinl3.py (+ a new
  label at one block tail and a `goto` to it from an identical tail; most of those hit C2362, jumping past an
  initialisation). Also 0x488930 189 -> 173 (two exits written out), 0x4C7900 88 -> 69 (gotoinl3: the final
  `return 1` into the remark block's own `return 1`, i.e. one shared return: written naturally as the remark
  switch's cases `break`-ing and the rest of the function as its `else`).
- **Run B9's elsewrap greedy on every pool (0x543560 39 -> 13, 0x488930 212 -> 189, 0x50A8A0 235 -> 193).**
  0x543560's case 6 `if (!o) {fail}` as `if (o) {rest} else {fail}` let its SetState(0xc) cross-jump (21), then
  case 11/15's `if (a) {queue} else {fail}` (13). 0x50A8A0's hit (`if (who != button_940) {..} else return 1;`) is
  the same code as the natural `if (who == button_940 || who == button_944) return 1;`: when a shape tool finds
  an odd form, try the plain-C spelling of the same control flow.
- **0x52B110 (diagnosis): the shared #0 constant web is one of a block's N.** prio.sh: o = +6 (blk0, N=3: #0, o,
  this) - 10 (live through blk1..6) + 30 (3 refs in blk7, N=5: #0, area, o, me, vis). Any source with one block-7
  range fewer gives o 20 / vis 22 and the original's roles; the #0 web counts there because of the sete's `xor`.
  Spellings that keep the code but change the constant (`r >= 1` -> `cmp eax,1`), address-taken area, char copies,
  and goto / do-while(0) / for-break block splits (merged before regalloc) do not move it.
- **0x585060 (pickdiff, not applied): the first phase break sits at task 0x278's vptr load, one pick early.** An
  inline copy of the `drop:` tail before it adds two picks (both merged away later, cursor unchanged); the original
  needs exactly one extra pick (or four) between slot_24's vptr and V_3C's.
- New tools that found nothing here (record so nobody repeats): elseunwrap.py (`if (C) A else B` with a jumping arm
  -> guard + fall-through, the inverse of elsewrap), taildup.py (the tail after an if-chain copied into one arm,
  the 0x4F6610 lever) over all 44 WIPs of this pool; B9 ternret/guardwrap, E9 dropinit/guardx over all of them;
  ifswap/armswap/cwgreedy over the 8 big C/D WIPs (0x4845F0 .. 0x453FC0). dropinit's constant regex accepts
  hex-letter identifiers (`T v = b;`), and `T v;` with a one-arm assignment is a logic change: check the original
  for the initial store (0x4845F0's flag has it; 0x52C240's vis and 0x4858E0's b_s1 hits were rejected).
- (agent C: tribeinformationaimodule, rge_unit_group, Com_hand, rge_command, rge_map, pnl_txt, tribe_main_view,
  rmm modules, tribestrategyaimodule, tribe_action_make_obj and small TUs) **B10's tailcopy over a pool it had not
  seen: 0x561340 423 -> 292.** The `best == -1` exit's `st->state_10c = 0; return 0;` also written at the end of
  its `cat == 4` arm: the copies cross-jump, and the deleted copy flips the global roles from the entry on (`this`
  now ebx as in the original). It also registers #0 at the function's end (`mov [esi+0x10c],ecx`, `cmp [u],ecx`)
  where the original has immediates, so the shape may not be the original's; the rest is frame slots and an rr
  phase. tailcopy/tailsw2 over the other 43 WIPs of this pool: nothing.
- **A by-name raforce scan answers "pure colour order?" in about a minute (~1.3 s a compile): loop every named
  local over -200..500 (`raforce.py TREE "_x$=V"` + `VC6_ROOT=TREE match.py --func`).** 0x566500: besides wave 8's
  `_di$`, `_i$` 79..83 matches (a window above the i*24 temp's 78 and below j's 84; 100+ gives 55) and the
  found-path di alone (`_di$19766` >= 79). 0x546CC0 (v's home store: v, t, id, x, y, u, type, obj) and 0x427600
  never move below their blk, so those are not colour-order misses (h's field webs print as unnamed `local`
  ranges and cannot be forced by name).
- **Read the forced compile's ralog to see why the forced order wins (scratchpad/C10/t/fralog.py TREE FILE ADDR:
  c2.ralog through a raforce tree).** In 0x566500's forced match the i*24 temp does not win ebp on its own terms:
  i coloured first in ebp makes the found-path di (which interferes with i) only-edi, and di's `only edi+800`
  sends the temp to ebp. So the lever is i +26 (2 refs in the found block, N=6; 2 in the latch, N=4, bw=2) or
  di +37, not the temp.
- **A tail copied into a clamp arm is constant-folded and never cross-jumps (0x566500, diagnostic).**
  `if (d > 255) { d = 255; R } R` raised i 53 -> 77 (the copy's references count), but in the clamp arm d == 255.0
  is known, `(int)d * 2` folds to `mov [..],0x1fe`, and the copies stay apart (125). A tail copy only helps where
  the arm leaves the copy's inputs unknown.
- **0x55CD10 and 0x561340 break their rr phase at the same spot: right after an inlined List55FA40::Ref/Grow.**
  0x561340: the original loads the data pointer into eax with no pick (`mov eax,[esi+0xf8]; mov eax,[eax]`, the
  dying source merged with v), ours makes an rr pick (ecx). A `int* d = l.data` local in a local Ref copy puts the
  phase back in step (287) but colours d esi; local Grow/Ref spellings (loop forms, nc forms, by-value/pointer
  returns): 292. pickwhatif on 0x55CD10 (singles + 544 pairs): no match, best 12. The matched 0x55D920 uses the
  same Ref in plain `v = l.Ref(i)` loops, so the header inline is right there.
- Found nothing (record so nobody repeats): B9 ternret/guardwrap/elsewrap, E9 dropinit/guardx over all 44 WIPs of
  this pool (cross-pool); B10 tailcopy (greedy) and tailsw2 over all 44; A10 gotoinl2 (greedy), gotoinl3, B9
  elsewrap greedy over all 44 (no change anywhere); inline Find/Cnt/Rec/Id helpers, a found flag (threaded, same
  code) and the 0x566E60 sibling's `(int)d` spellings for 0x566500 (i stays 53); `k < 50` with `a = &nodes[2k]` for
  0x4BF890 (16); direct `Get(*ids)` for 0x43CEC0 (49); an unsigned return type for 0x431960 (its #1 web must reach
  the final `return 1`, the original enters the epilogue past `mov eax,1`).
- (agent D: tribe_player, tribetacticalaimodule_5795F0, xaudio_kernels, C_scr_game, rge_rmm_database_module,
  tsyncchecker, tu_591BC0, diam_map, tu_5502B0, tu_5680B0, diplomacy, rge_moving_object, rge_path_finder, tpanel,
  monk/trade/explore and small TUs) **Run the shape tools again after a WIP moves: a two-step MATCH (0x4C1910, 12 ->
  2 -> MATCH).** Step 1 was E9's guardx (run here over the files E did not own): the j-loop's `int win = dist[i];`
  went inside an explicit guard (`j = 0; if (j < dist[i]) { int win = dist[i]; for (; ..) } }`; the original stores
  win after the zero-trip test), plus `team[i]` read into `int tt` before the k-loop (`pos[k] == tt`; `tt == pos[k]`
  is one worse): 12 -> 2. The 2 looked like a spill-reload order at the for(;;) back edge (nl before win; the
  original's ebp reload cross-jumps into the loop-top reload block), and SymPad 0..64, decl positions, prioscan and
  guided_search all stayed at 2. A5's loopx, run over the new body, then matched
  with its first hit: the far scan `for (q = nl - 1; q >= 0; q--)` as `for (q = nl - 1; ; q--) { if (!(q >=
  0)) break; ..}` changes where its zero-trip edge goes, and that edge is the one that has to join the reload
  block. A WIP that a lever moves is a new body for every older sweep; re-run the cheap shape tools (loopx, tails,
  retshape, cwgreedy) on it before diagnosing the new residue.
- **A back-edge reload order with equal scheduler priority follows ascending live-range id, not creation order (0x5A2800,
  corrected in wave 12).** sched.sh shows the reloads (cls, this, obj; id after the flags store) in one window at priority 20,
  so IL order decides; priolog's per-pass @R rows show cls's piece made after colour pass 3 and this's after pass 5
  (the original needs this's reload first). Not the C1 counter (SymPad 0..64 flat), not a single priority
  (prioscan 482 compiles). Freed ids are used again as a stack, so look for a source change that makes one web more or
  less before that point (4c37d8e2; or, as in 0x4C1910, a CFG change that makes the order irrelevant).
- **A temp's `own` preference for a register can come from later priority runs only (0x57D850, diagnosis).**
  priolog's @Q lines (ret=1072079e: a mov with a physical register) give the cap+32 temp its ecx preference only in
  runs 3 and 4 of 6, once the cap web is fixed in ecx; it is coloured in run 4. The runs come from the id
  parameter's only-ebp pieces losing ebp (Order_30's this temp, the b-loop count temp, b). The matched siblings
  colour the temp in run 1 with only the copy's ebx-1, which is why the same header AddUnique gives lea there and
  add/copy here. Count the `@P enter` lines and read when the preference appears before trying spellings.
- **Tool pitfall: E9's dropinit regex spans lines.** `^(\s+)[\w:]+\s+(\w+) = K;` with re.M matches
  `default:\n        mark = 1;` as a "declaration" and drops a case's store (0x550600: 50 -> 28, a logic change).
  Its other hits here (0x568DA0 first/all12, 0x57CCA0 a/b, 0x4E6C30 queue) drop initializers the original does
  store: rejected. Check the original for the store before taking any dropinit hit.
- Found nothing (record so nobody repeats): B9 ternret/guardwrap/elsewrap over the A/C/E files of this pool;
  dropinit and guardx over the A/B/C files; a guardx variant for `for (T i = ..)` loops and guard-alone forms
  (D10/e9/guardx2.py) over all 40 WIPs; prioscan over 12 close WIPs (only 0x4A15B0 closer: 6 -> 2, known) and
  guided_search over 15; tails/loopx/retshape/namesub2/unnameg/argg/compound/copysub/accgreedy/cmpflip/swapadj
  over 34 WIPs (hits above plus unnameg's 0x568DA0 63 -> 61: the candidate record read as
  `recs_2bc[i].f` at each use, no `r` pointer local); `> -1` / `>= 0`, continue/wrap and loop-top-exit forms of 0x5C42D0's tx/ty loops
  (C2 gives identical code for each family); loop-end and while(1) shapes of 0x5A2800 (while(1) 21 where for(;;) is 2).

## Lessons from wave 11 (2026-12-23)
- (agent A: tribe_main_view, Com_hand, ...) **A block the original lays out where no arm order, label or goto puts
  it: leave the arms with a status and test it after them; C2 threads the test away (parked 0x5E1470, 1 -> MATCH;
  0x42BAF0, 7 -> MATCH; both on the first compile).** 0x5E1470's unit loop had `goto close` / `goto bad` exits; with
  `int err = 0; .. err = 1; break; .. err = 2; break; .. if (err == 1) A; else if (err == 2) B;` every value is known
  on its edge, so C2 redirects the edges and deletes `err`, but only AFTER the block order is fixed: A lands between
  the loop's big block and B, as in the original. In 0x42BAF0 the variable was there already: `if (live) {hr = Send ..}
  else hr = 0;` in both arms, then `if (live) { tag join }` where the old source had `else goto none;`. Signs in a
  WIP: the diff is one moved block (or a join that sits behind a block it is not the textual successor of) and the
  source has a `goto` around a join. Replace the goto by the condition the original programmer would have tested
  again (a flag, a count, a pointer). `switch (err)` does not thread (361).
- **A pick that is `gone` in the original is a merged source copy: find which one (0x5DF7F0, 9 -> 0; 0x404850, 43 -> 12).**
  pickdiff shows a constant drift from some pick on: the original made N more picks before it. Look for a run of
  picks elsewhere in the function that starts at the cursor you have there and ends at the cursor you need: that
  code was written a second time at this place and cross-jumped away (same registers, so it merges). In 0x5DF7F0 a
  drift of +1 before case 15 was `case 21: Slot63(3, ..); return 1;` as its own body after case 24, not a
  fall-through from case 2/3/17 (its five picks start at ecx and end at edx). In 0x404850 the `A || (B && C)` guard
  before a SetState was two ifs with two copies of the call. Shared labels, fall-throughs and `||` guards are the
  places to look. Merge failures left after that: flip `return 0;` / `break;` per site.
- `mov eax,[p]; lea ebp,[eax+K]` for a scan base (ours `mov ebp,[p]; add ebp,K`) is an indexed loop off a local
  pointer (`T* v = p; .. v->arr[k]`), strength-reduced; a pointer walk coalesces the base with the cursor.
- **`if (A || B) { calls; }` in the original is often two ifs with two copies of the body (0x588560, 29 -> 0; 0x404850;
  0x46B270, 52 -> 0 for gotos to one shared tail written as three copies).** The copies cross-jump into one, so the
  asm shows a single body, but each gone copy still took its rr picks. Count the picks missing between the two
  halves of the condition: if they equal the picks of the body, it is this. Afterwards flip `break;` / `return x;` per
  copy to get the merge direction (0x588560: first copy `break`, second `return 2`).
- When the frame is one slot too large and everything else matches, scope the address-taken local (`int z;`) to the
  block that uses it: a spill of a later loop can then share its home (0x46B270).
- Aligned blocks that differ only in a slot number can hide a real logic error: map each slot to its variable from
  the stores first (0x4BA810 tested `hasCR` where the original tests `cr`).
- **An earlier "gain" can be the blocker (0x56B130, 21 -> 0).** An inline accessor added in wave 4 (26 -> 21) hid the
  match: with the plain read back and the loop guard as `if (!a || !b) continue;` it is exact, while either change
  alone is not. Re-test old accessor/`_s1` workarounds together with a new structural change (0x5C56B0: 85 -> 76 by
  dropping one). `if (a && b) { rest of loop }` against the `continue` form also decides whether the counter stays in
  its register from `i = 1`.
- (agent E: tu_4927C0, stat_obj, tsound_driver, ...) **A variant with a worse blk can be the right one: read which
  defect is left, not the number (0x58EA60, 17 -> 34 -> 0; 0x5207B0, 58 -> 0).** In 0x58EA60 `world = g->world;` as a
  local gave the missing rr phase but swapped edi/ebp through the whole function (34). A second local
  (`font = GetFont(); colors[i] = font[0];`) raised N of the last block, so the web used there is coloured first: 0.
  Each edit alone looks useless. Run prioscan/pickwhatif on the variant whose instruction order and picks are
  right; a single MATCH hit there names the web to move. Block terms are refs * 2N, so an extra local in the block
  that uses web A but not web B lifts A over B.
- **`x = c ? field : param;` into a new local, not `if (c) param = field;` (0x52B110, 8 -> 0; 0x5207B0, 4 -> 0).** For a
  default argument (`-1` = use the field) the two forms give the same code but other priorities. In 0x5207B0 the
  ternary also keeps the later `id > -1` test a block of its own until after RA.
- **The status-flag lever also fixes `jne top` + copied epilogue vs `je done; jmp top` (0x495880, 8 -> 0):** `hit = 1`
  before the inner loop, `while (1) { ..; if (j == n) break; }`, `break;`, then `if (!hit) { make new }`, instead of
  `goto done` around the block. `hit = 1` after the loop, or do/while with the same flag, stays at 8.
- One body per case label or per `||` operand (0x4CA540, 8 -> 0; 0x52C240, 21 -> 0): copies whose picks are a multiple
  of 3 apart get the same registers and cross-jump; the count of copies sets the phase after them.
- Below a split reload the statement order decides how many reload candidates there are, so it picks the register
  (0x520170, 2 -> 0: nChannels stored after nBlockAlign).
- Many exits with the same call: search the spelling of each exit (`return` / `break` / `goto`) jointly, not one at a
  time (0x541A80, 21 -> 0: every SetState exit its own copy, two `break`, one `goto done`, one case moved last).
- Found nothing (agent E): an automatic sweep over 29 WIPs that puts every subexpression in a typed local (type read
  from the C2440 message), inlines single-use locals, splits `||` / `&&` / case labels, turns `if` into `?:`, moves
  statements, and tries pairs of the edits that change the code. It has only the 0x52B110 kind of hit; the
  0x58EA60 fix was found by hand from the priority terms (two edits, one of them three calls long).
- (agent C: tribetechhelpscreen, scr_sed, tribe_game, mp_setup, ...) **Rewrite the function as the author would have,
  as a grid of whole-body spellings, and search the grid jointly (coordinate descent + restarts, one compile each):
  9 matches in one evening on WIPs that single-edit sweeps had given up on (0x456470 38 -> 0, 0x459090 43 -> 0,
  0x5DCDD0 42 -> 0, 0x451440 8 -> 0, 0x4F8000, 0x4C9C30, 0x5BCAD0, 0x5199A0; 0x5B88C0 47 -> 32).** Write a Python
  `body(choices)` that prints the C++ body from 10-20 independent choices (loop form, guard polarity, declaration
  style, one body per path or shared, named local or re-read, operand order), start from the plainest text, take
  any choice that lowers blk, restart from random points. Usually 50-150 compiles. Start it from a CLEAN body:
  permuter leftovers (`hit_s1`, slot pointers, gotos) are local minima that hide the match. What the hits were:
  - every local `= 0` at its declaration, real values assigned later (this author's style: 0x459310, 0x459090,
    0x456470), and **all variables set in every arm** (`w/h/ix/iy` in each kind arm, `step = 0;` in the switch cases
    that don't change it): the dead or equal stores vanish but change priorities.
  - the same call at the end of every path, `else` arms included, instead of once after the join (0x451440).
  - `if (a == 2 || a == 4) { if (a == 2) X; else Y; }` instead of `if (a == 2) X; else if (a == 4) Y;`: the X arm is
    laid out of line behind the next loop (0x4F8000).
  - an else-if chain that repeats the first test in every arm (`type == 0x46 && ..`, 0x5199A0): keeps two equal
    `mode = 3` exits apart; no inline helper. It also removed the need for 0x51A2E0's SymPad.
  - `if (scan) {..} else {..} return s;` against `if (scan) {..; return s;} ..; return s;`: decides which of several
    equal calls merge (0x5BCAD0).
  - `for (i = 0; i < n; i++) if (i + 1 == half)`, not `for (..;) { i++; if (i == half)` (0x456470).
  - an index computed in the inner loop and used twice (`int i = y * 32 + x; if (a[i] ..) a[i] = ..`), or an element read
    into an int and the array indexed again for the store, not a pointer to the element (0x5DCDD0, 0x4C9C30).
  - a plain else-if chain with a strcpy per arm, not `src = ..; goto` around one shared strcpy (0x5B88C0).
- **Adjacent constant fills are often one source loop (0x4F8710, 2 -> 0):** C2 splits constant stores off a loop into
  `rep stosd` and leaves the rest indexed (sign: an early `xor edx,edx` before the first rep stosd). Three
  separate loops or memsets give strength reduction instead.
- `else id = 0; if (id == 0) return 0;` after an if-chain threads completely (no compare left) but keeps the inline
  epilogues that a `return 0` in the last else merges (0x51A2E0, 17 -> 2 -> 0).
- A byte or word slot that looks like a named count can be C2's own CSE of a field tested several times: drop the
  local (0x4598F0, 25 -> 17).
- (agent C, later) More hits of the whole-body search: 0x5F3AB0 (50 -> 0: each mode arm sets up its own channels, no
  `goto mono`; the shift local zeroed before the first call) and 0x5F3740 (17 -> 0: `int left = n - k;` in its own local
  gave 17 -> 1, `int n;` declared first fixed the operand order of `lea [src+n]`).
- **A new match can move the C1 symbol count and break pad-dependent neighbours: rescan the old pad starting at zero.**
  0x5F3AB0's match broke 0x5F8DC0; with its SymPad deleted (0 names) the file is clean, so the pad had only made up
  for the wrong 0x5F3AB0 body. The same happened with 0x51A2E0 after 0x5199A0.
- A mirror can disagree with the main checkout on such count-sensitive functions (xaudio.cpp: 125/127 in a mirror, 127/127
  in main, same source): take the mirror's baseline first and decide in the main checkout.
- (agent A, second pool: tribetacticalaimodule, tpanel, C_scr_game, rge_moving_object, tu_5680B0, ...) **What the hits were
  (57CCA0 58, 53FE60 28, 4E03B0 17, 4A1500 35, 586330 24, 5685F0 6, 4923D0 94, 57D850 3, all -> 0; 44A440 64 -> 30):**
  - no pointer to the current element: `cands_18[i].f` at every use (0x5685F0), `p[i].x` instead of `p++` (0x57D850).
  - no named temps at all: a count byte and an id both read through the table at each use (0x586330). Dropping one of
    the two scores 17 or 35, so an "each local alone" sweep rejects it.
  - or one more named temp, copied from a matched sibling (`int pct = Percent(d); Order(.., pct)`, 0x57D850). Its special
    inline Grow/AddU helpers were a red herring: the plain `list.AddUnique(id)` of the siblings is exact.
  - test + call written out in each arm of `if (shift) .. else ..` (0x4A1500): the copies cross-jump, but their extra
    `this` references raise its priority above the parameters. The same trick did nothing for 0x4A15B0.
  - a flag set in every arm and tested after them choosing between two calls (0x4E03B0 font pick).
  - guards as if/else nests around the rest, then `break` / `return 0` flipped in pairs over all exits (0x53FE60).
  - two symmetrical loops end the same way: `break` on success, the "not found" value after the loop, one test (0x57CCA0).
  - guard polarity per switch case, `if (at edge) { turn } else step;` (0x4923D0: 39 -> 0 once the grid had it).
- **Read every sweep log, not only its last line or your wrapper's summary.** An unread orsplit log held the 0x54FED0 match
  while its note said "no gain", and a wrapper printed "same" for a run whose log had 64 -> 30 (gotoinl3 restores the
  file). A grid where every variant fails to compile also ends without a hit: check one variant's compiler output.
- (agent D: unitaimodule, view, tribeinformationaimodule, tu_445850, ...) **Undo hand-made and permuter locals first:
  write the expression where it is used and let C2 do the CSE (0x5D5210, 231 -> 0; 0x55EB60, 138 -> 0; 0x445AC0,
  132 -> 0; 0x5D46C0, 100 -> 14).** `(short)pk.x - 2`, `rows[row].x`, `t->type_8->cls_16`, `recs[k][i].id` at every
  use. The named copy changes priorities and the rr phase of the whole function. The exception is a pointer chain
  read right before a call (`world = game->world; t = world->Get(recs[k][i].id);`), which wanted the local.
- **Write equal tails out in every arm (0x43FAC0, 2 -> 0; 0x585060, 8 -> 0).** 0x43FAC0's compare that sat "too early"
  between an fsub and its fstp: the arms were `if (x == .5) Z; else if (z != .5) {X; Z;} else X;`, not nested ifs with
  one X. 0x585060's shared `drop:` / `none:` labels were one copy of the three calls per task arm.
- Same for pointers: `if (dir == 1) p = bits + row * stride; else p = bits + (h - row - 1) * stride;` in full per arm,
  not a partial offset plus a common tail (0x446090, 34 -> 0; 0x445850, 96 -> 0).
- **A block in the wrong place: let the first `if` only set the flag and test the flag again (0x5D6140, 4 -> 0):**
  `if (in map) inmap = 1; else { inmap = 0; if (..) continue; } if (inmap) {..} else vis = 0;`.
- One variable for two values stops a fold (0x5D4DC0, 21 -> 0): `n = cols / 2 + 2; tx -= n; n = rows / 2 + 1; tx += n;`
  keeps both memory updates; with `a` and `b` C2 folds them to `tx += b - a`.
- Short constant loops `for (k = 1; k <= 4; k++) a[k] = 0;`, one per array, unroll fully and give one zero register
  per loop; hand-unrolled stores share one (0x5D9B00, 37 -> 2).
- **Frame slots:** out-params of the wrong width shift the frame: check what the callee stores (`short*`, 0x5DA460,
  11 -> 0). When the frame is large, map each of our locals to its original offset: two locals at one original offset
  are the same variable or live in sibling scopes (0x55B520, 38 -> 2; 0x561340, 292 -> 56).
- Array growth: `delete [] member;`, not `free_5F90B0(member)`: the direct call makes one rr pick more (0x412530,
  0x55CD10, 0x561340).
- `short k; if (flag == 0) for (k = 0; ..)` against `short k = 0;` before the if, a flag declared at the top and
  assigned later, and the inner null test of an inlined delete (0x4AB660, 3 -> 0) matched only in combination: each
  alone is equal or worse. Agent C's joint grid is the tool for this; 10-14 groups of 2-6 spellings took 20-150
  compiles per match here.
- (agent B: tribetacticalaimodule, tpnl_obj, tribe_combat_object, tribe_map, tu_4834F0, tribe_screen_mp_setup_load, ...)
  Joint whole-body grids closed 0x599E60 (16), 0x4C2B50 (19), 0x484BE0 (5), 0x4858E0 (29), 0x59B0E0 (6), 0x5350A0 (5),
  0x525D20 (9) and 0x4F3B70 (49), all -> 0, most within 100 variants. All had resisted thousands of one-axis variants.
- **The original re-reads a receiver after a nested argument call: use a plain member receiver (0x4F3B70, 49 -> 0).**
  For `((T*)this)->ctl[i]->V14(game->F(i))` C1 duplicates the receiver: one load for the vtable before the call, one
  for ecx after it. Through an inline (`Base()->ctl[i]`) it is a temp, kept in a callee-saved register across the call,
  which takes the register of `this`. Sign: `mov ebp,[ecx]` / call / `mov ecx,[mem]` again / `call [ebp+N]`.
- **Compare the return type with the sibling function (0x525D20, 9 -> 0).** "Falls off the end, returns garbage" was
  `char f() { int i; ... i = 1; return i; }`; as `int` the same body scored 38 and had been rejected.
- **Loop control on the byte offset (0x4858E0, 29 -> 0):** `cmp edx,0x48` with the array base re-read from its slot is
  `for (int off = 8; off < 0x48; off += 8)` with a separate bit index. Index loops fold the base into a pointer.
- A flag set in both arms and one `if (flag) {..}` around the rest, not `continue` in each arm (0x59B0E0). The threaded
  jumps look the same either way; the difference showed only as a stack reload elsewhere.
- **`mov ebp,eax; mov [slot],eax` is a homed CSE temp of repeated member reads, not a named local** (0x546CC0, 5 -> 0).
- An int from an inline getter used in a float expression is stored to its fild temp at the use, a member or local int
  at its load (0x575F30, 2 -> 0). Setter/getter inlines also move rr picks (0x5782D0, 0x5AAD10).
- Exits: sample `break` / `return` jointly over all exits, together with the arm shapes (0x53ECA0, 0x543ED0).
- Start from the form whose structure is right, not from the best score: 0x5BEC70 went 15 -> 37 -> 0.

More from agent A's second pool (0x449290 160 -> 0, 0x4E6C30 110 -> 76):
- In `a->b->f(g()->h)` the original may load `a->b` before calling `g()`; ours loads it after. Name the object first
  (`World* world = game->world; world->players[i]->Stance(Current()->id)`): 107 -> 0 in 0x449290. Only do it where the
  listing shows the load before the call (the same edit in 0x4E6C30 and 0x568DA0 is much worse).
- A per-row loop with accumulators (`y += 0x1e; k += 3`) and `i - 1` indices: try counting from 0 with y and k computed
  from the row inside the loop (160 -> 93).
- A shape that is right by the listing can score worse than a wrong one (0x449290: 55 wrong, 107 right, then 0). When a
  search stops, fix the branch layout by the listing first and look at what is left.
- Look at matched siblings of the same class for the source form (0x4E6680 / 0x4E68A0 gave the `idx` local in 0x4E6C30).
- (agent B, later) **On a big function whose frame size is wrong, search on a distance with `[esp+X]` masked.** 0x488930 had
  blk 133 with 28 real differences left; blk hid the gradient, the masked count found the next edits at once. When a hit
  is found, revert its edits one by one and keep only those that matter (21 permuter-chain edits became 6).
- Check a hit's types against the store widths: `double tdist` scored 1 better there, but the original stores a dword.
- Score structure apart from registers (mask registers, frame slots, branch targets and relocations). A diff that
  cascades over the whole function then becomes a short list of local differences: score each natural fix alone, then
  combine them (0x4B7850 124 -> 0, 0x453FC0 176 -> 0).
- `lea edx, [ecx+eax]; add edx, base` in some statements while the others use the strength-reduced pointer: those
  statements go through an inline accessor (`Unit(civ, id)`). Use it in every pass that shows it (0x453FC0).
- `for (...; i++, a = a->next)`: the order in the header fixes the order of the two spill stores. A last pass with its
  own loop variable fixes the frame slots (0x453FC0).
- An arm laid out at the end of the function with a shared `dec / test / jge`: one clamp (`if (oy < 0) oy = 0;`) after
  all the arms, threaded by C2, not one clamp per arm (0x4B7850).
- Loops over positions: write `200 + col * 75, 22 + row * 44` over the counters; C2 makes the end-position compares
  itself (0x511830).
- A search loop with flags and gotos whose start index is copied to a register first: an inlined helper returning the
  value or -1 (0x455D00 13 -> 12; still a WIP).
- A flag that seems to be carried over the loops (zeroed at the end of the item) is a plain `int hx = 0;` at the top of
  the item (0x4596A0 105 -> 75).
- When a search stalls, start it again from a body in another shape, even a worse one: 0x4688C0 at 73 (`int n` declared
  between two arrays) has the original's length and mostly one register pair wrong; searches from the
  older minimum at 67 never reached that shape.

More from agent B's second pool (0x48D580, 0x48D680, 0x5680B0, 0x4915B0, 0x44A440 -> 0; 0x568DA0 56 -> 2; 0x48F990):
- **Float constants through `extern float g_flt_*` that sit in .rdata are usually literals (0x5680B0, 24 -> 0; 0x4915B0,
  22 -> 0).** match.py masks the operand, so both forms look right. With `1e-7f` / `0.0f` C2 can fold a compare on an edge
  (`s = 0` straight into `s < 1e-7f`) and sorts the frame slots differently. Replace all of a function's uses together:
  the best partial replacements scored 5 and 10. A sweep over all 109 WIPs found no third case; try it first on new ones.
- **`c ^= 0xff;` as its own statement, not `(c ^ 0xff)` in the test, together with dropping the row local (0x48D580,
  0x48D680, 2 -> 0).** Each edit alone looked worse. Try compound assignments jointly with un-naming.
- **One repeated register load that the original does not repeat = an inline helper with the object as parameter
  (0x568DA0, 56 -> 26):** `if (!u || !u->AI()) return 1; return u->AI()->Knows(o->id, 1);`. The original loads u into edi
  once; `u && u->AI() && !u->AI()->Knows(..)` reloads it from its slot. The slots of three other locals came right with it.
- **Restart the search from the form with the right branch layout, not from the best score.** 0x568DA0: 26 with an own copy
  of the exit code, 35 with the right `goto fail`. From the 26 nothing moved, from the 35 the count getter gave 2 at once.
- **Copy the loop idiom of the sibling loop in the same function (0x44A440, 2 -> 0):** `for (i = 0, p = 1; ..; i++, p++)` with
  `a[i * 3]` and `b[p - 1]`. Derived pointers are stepped where their counter is stepped, so the order of the `add` / `inc` at
  the latch tells which pointer belongs to which counter.
- A byte local used once (`unsigned char cheat = F(); if (G() != cheat)`) kept a zero register alive from the function's entry;
  the call written in the compare removed it (0x44A440, 30 -> 2).
- A repeated `cmp [mem], k` after a first load is not always an alias effect: a CSE temp that gets no register is folded
  back to its memory operand (0x4DD780; its reads are separate because of a two-return inline getter, wave 12). Compare with a matched sibling before looking for a store that kills the load.
- espmap against our .asm listing: compare the slot *sizes* too. An 8-byte slot for an int whose address is passed is an int[2]
  or a small struct (0x488930, self / self2).
- Reject search hits that narrow a type, reuse a variable after changing it, or cache a member the original reads again
  (0x48EFC0 at 22, 0x586820 at 4, 0x5787C0 at 50 were all of these).
- **Old permuter temps in a big function may only serve the frame score (0x48F990, 482 -> 362, masked 362 -> 144).** Removing
  them raised blk to about 610 and opened the way down. Judge such a function on the masked distance only.
- When a search stalls, write the parts the listing contradicts by hand, even if that scores worse, and start it again
  from there (0x48F990: stuck at 222, restarted from 272, then 160 in 7 minutes and 145 later).
- Reduce a search hit in one pass: score each hunk's revert alone, then revert all the harmless ones together (longest prefix
  that is not worse). Read the result again: reverting half of a moved store wrote `rec.f0 = v2c` in 0x4E4CE0.
- A getter must return what the source's type says: `Flags(p).v` with the flag struct returned by value is not the same as a
  getter returning `p->flags_20.v` (12 differences in 0x48F990).
- A local assigned once after a loop can share the loop counter's variable (`i = 0; .. i = p->F(3); if (!i ..)`, 0x4E4CE0, 79 -> 65
  with two orders).
- (agent A, round 3) **A symbol id can be raised as well as lowered (0x55B520, 2 -> MATCH).** The SIB operand
  order is decided by the hash of a compiler temp's id, `(id*64) & 0xFFFF`, which wraps at 0xC00. Ours was 0xBBA;
  giving every loop its own counter (about 5 ids per loop) moved it past 0xC00. Convert all the loops together:
  one at a time looks worse or does nothing.
- (agent A, round 3) **When two values swap registers, look for a local that is live across one more statement
  (0x596FC0, 74 -> MATCH).** `int dx = p->dx_8;` read before the draw key store adds a live value in the loop, which
  put f over `this` in the colouring order. The hint was a wrong type: `short dy` gave the right layout (39) with
  the wrong code, so the original had one more value there, not a narrower one.
- (agent A, round 3) **Dead parameter homes left unused by the original: check the total size of the locals
  (0x565E30, matched in wave 12, 4bb96a91).** Exact rule: if a local landed in a home and the new slots still need 0x70 bytes or more, C2 packs
  again without homes. There the tile was one by-value struct, which is one home. To test it, add
  an address-taken `int zz[2]` in the mirror: if every slot then lines up, a local is missing or too small. An
  out-param in the last slot with unused bytes after it is a bigger object than declared (`int res[2]`). The probe is
  a diagnosis only: don't commit it or a fake size.
- (agent A, round 3) **Hidden slot references (0x561340, still open).** Compare slotlog's refs per symbol with the
  number of times the symbol appears in the /FAs listing. A surplus is code merged after the slots were sorted (two
  loop exits that reload the same variable, equal switch arms); only those symbols can lose a reference, which cuts
  the slot simulation's solutions to a few.
- (agent A, round 3) On big functions, score with the `[esp+X]` numbers masked and count the slot mismatches
  separately: real order differences (a save's store order in 0x561340) are otherwise lost in the slot noise.
- **Only `[esp+X]` offsets differ: count references per slot on both sides, then run slotlog.** The frame pass orders
  slots by size, then by reference count (most first), and a slot's count is the sum of what shares it. In 0x5B88C0 the
  original's order needed one variable with 5 + 3 references: `nextId` also held the last loop's player number
  (blk 32 -> 0, one rename; declaration order and separate names per loop had done nothing).
- A lower blk can hide a wrong shape: 0x4851C0's `switch` scored 102 but compiled to a jump table the original does not
  have. The if chain scored 154 at first and 73 after the scans were fixed. Check the listing for constructs that
  the original lacks before building on a search result.
- prioscan on the body with the right shape (even at blk 172, 0x4845F0) names the one range that has the wrong rank.
- (agent D, round 2) **Points by value and bounds as two point structs (0x5EC0F0, 0x5EC270, 25 and 27 -> MATCH).** A
  struct passed by value never has its parameter homes reused, and `ZonePt lo, hi;` get contiguous slots even when partly
  enregistered. Symptom: same code, the original's frame is bigger, our locals sit in the parameter homes.
- (agent D, round 2) **A repeated check on computed coordinates: evaluate them once, in block locals (0x5EB8F0, 279 ->
  MATCH).** Nine neighbour checks written as `(x - 1) < w && (x - 1) >= 0 ..` had led to a hand-made x+1 loop and a slot
  pointer; with `{ int c = x - 1; int r = y - 1; if (..) }` and plain loops VC6 builds those IVs itself.
- (agent D, round 2) **Flip all `break` / `return 0` exits together (0x549B20, 9 -> MATCH).** When everything after a
  switch is one return, each exit can be either. Greedy single flips stop at 9; three flips together match (38 sites,
  random 1-4 flips from the best results).
- (agent D, round 2) **A construct the binary proves can cost 50 alone: make it mandatory and search the rest (0x4F1440,
  90 -> 73).** The original copies a GUID to the stack before comparing. Every search dropped the copy because it spills
  `this`; with the copy fixed in all candidates the other choices moved to fit it.
- (agent D, round 2) `x0 += a + b` on two corners stops the CSE of `a + b` that `left = x0 + a + b` always gets
  (0x52B670, 45 -> 28). A message read through a typed struct copies floats as ints, a `*(float*)(c + 0xc)` cast goes
  through the x87 (0x58C420, 67 -> 59).
- (agent D, round 2) Field reads that lose their register to a later one: read both into locals after the first statement
  that uses them (0x4CBFC0, 15 -> MATCH).
- (agent D, round 2) For joint searches, compile 16 candidate files per cl.exe run (`match.compile_tus` with `out_dir`) and
  score each obj: most of a single match.py run is wine startup. Print the best result, not the end of the log: a match
  sat unread for an hour here.
- (agent E: xaudio_kernels, diam_map, tribe_player, tu_591BC0, scr_multim, rge_victory_conditions, tribe_building_object, ...)
  **Which constructor stores belong to a member decides their order (0x52C930, 0x52CB90, 0x52CD90, 2 -> 0 each).** Stores
  of an inline-constructed member go through the member's address; C2 cannot tell them from the stores through `this`
  and chains the two groups in the scheduler. Print the priorities with `sched.sh`: a plain store that ties with, or
  beats, a later `xor reg,reg` is in the wrong group. The original had the fields *before* the odd store in a member
  (+0x214..+0x238, init list), not the odd store itself, which five waves of sub-object splits had tried.
- Drop the pointer, index and count locals together (0x5D1B90/0x5D1C80/0x5D1D70, 5/5/3 -> 0; 0x445270, 41 -> 0):
  `player->attributes[item->attr]` and `world->player_count` at each use. Every single removal ties or is worse.
- A status flag set in the arm and tested after the `if` or loop, as an extra block that C2 threads away late:
  0x594C40, 0x5C42D0, 0x43A0C0, 0x593D50 (-> 0) and 0x5DF370 (25 -> 10, replaces the `(elapsed = 0, 1)` comma trick).
- `if (fade >= 100) { field = 2; level = fade; } else level = fade;`: the assignment in both arms, not once after
  them (0x501F70, 85 -> 0). The same value assigned again in the other switch arms raises its priority (0x550600, 50 -> 0).
- A call result in its own int before the test gives the extra vptr copy (0x46FA60, 11 -> 0); `sel ? sel : other` with the
  member read twice, for both text picks at once, not `t = sel; if (!t) t = other;` (0x4AFAC0, 21 -> 0).
- Counters: one variable for several loops was right in 0x593D50 and wrong in 0x59BC60; put it in the grid.
- Cross-jumps over many `Call(); return 0;` exits: search return / break / shared exit for all sites together (0x403A40, 8 -> 0
  after 275 compiles; 0x404850, 12 -> 5).
- Check that a grid starts from the checkout body: a mirror that still holds the previous run's last variant makes the
  replacement a no-op, and every option then scores the same number.
- A search hit that is illegal can still name the cause. 0x4BA6E0 (4 -> 0): the joint search's 3 allocated each node twice
  (rejected), but showed that the rest falls into place once `tail` is not a copy of `nn`; the legal form of that,
  `tail->next = New(); .. tail = tail->next;` with `tail = head` *after* the head stores, matches. Each half alone was 8 or 4.
- x87 corner blocks (0x532030, 101 -> 40): write the points out plainly in corner order with the world position in locals.
  Which reads are locals and which are members decides what C2 merges: equal values stay separate when spelled differently.
- A second `if (t)` after `if (t) d = ..; else d = ..;` keeps d in its home and is threaded away (0x46C770, 40 -> 0,
  together with early `return 0` guards and the slot array in a local; the joint grid from the 24 body hit after 67 compiles).

## Lessons from wave 12 (2026-12-23)
For an agent with one stuck function and an hour. Commits `3c2d7681..66155638`, about 81 functions matched. The source
shape in each table row was checked against the commit's diff; the symptom is the agent's description. "(guess)" = the bytes match, but the binary cannot show that the source was spelled like this.

### Method: what worked
1. **Save the WIP body, then write the function again from the listing without looking at it.** Finish it before you open the old body. The
   old one carries years of permuter debris and a structure that nobody questions any more. Read matched siblings first (same class,
   same message, neighbour address): 0x45BFD0 and the parameter types of 0x4A15B0 / 0x47ED40 came from there.
2. **Compare the two bodies part by part** (entry, each loop, each arm, the exits) and take each part from the body whose instructions fit.
   Count instructions without a counterpart, with registers and stack slots masked, per address region (`BB12/md.py`).
   Do not use blk for this.
3. **The right structure often scores worse at first.** 0x5F1F20 went 637 -> 1173 -> 0, 0x5F5C60 322 -> 376 -> 0; the right shape of 0x455D00
   scored 62 against 12, the right local of 0x4E6C30 103 against 2. So label each candidate with the byte patterns of the original that
   it has (`lea` pair, `cmp r,5`, a second copy of an exit) and keep those that gain a pattern. Test the pattern on the
   original's bytes and on the current body first; write regex specials as a class (`[\x24]`).
4. **"0 of 4600 bodies have the pattern" means the construct is wrong**, not that the search was too short. Count distinct codes
   too: 2280 bodies with 13 codes is a finished direction.
5. **Ablate the rest of the function** to find what controls a pattern: remove or repeat one statement, test or exit at a time, diagnosis only. The
   cause is often far from the symptom (0x4712D0, 0x536450).
6. **Force the one C2 decision first** (`Scripts/c2/whatif/raforce.py`, `prioscan.py`). Exact under force: the shape is right and you
   look for one missing or surplus reference. Not exact: fix what remains *while forcing*, or the register shuffle hides every gain (0x417A40).
   Then turn the gap into a count: a priority is the sum over blocks of `N * 2^depth * 2` per reference, so +4 or +6 is one or two uses.
7. **Then small natural edits in pairs and random sets of 2 to 10**, not one by one (`II12/mix.py`). List 20 to 80 of them: local or
   no local, getter or field, `||` or two ifs, own exit or shared exit, declaration place. Many matches needed two edits that do
   nothing alone (0x568DA0 is one). 0x5A2800 and 0x47E0D0 fell within about two minutes each.
8. After every real step repeat the old grids: neutral spellings stop being neutral. After the match undo each edit alone and keep only what
   is needed. **Read every winning body**: searches narrow types, swap arguments and change logic.
9. **List what the binary does not show, and search those choices together.** Where a case stands that merges away whole, `return` or `break`, the
   order of arms, `if (!x)` or `if (x == 0)`: match.py and the tables cannot tell. 0x4DE050 had resisted about 4000 bodies aimed at the missing
   merge; a random search over these choices hit within a minute (1601 bodies, 543 codes, `RR12/g1.py`). Compare the hits: they shared one edit,
   the order of two neighbouring cases. Permute what is there before you look for a construct that vanishes.
10. **Stop** when one decision is left and about 3000 random sets give no new code; write that decision into the WIP note.

### Symptom -> source shape
Exits, merges and block order

| symptom in the listing or C2 log | source shape that solved it | function, commit |
|---|---|---|
| the round-robin register is off by one after an early exit | own copy of the exit at that ONE site, plus the receiver in a local; neither works alone | 0x568DA0 f99a196f |
| the priority of a parameter is too low by several steps | each failing path has its own copy of the tail (merged late, but its uses count) | 0x417A40 1dd85e2e |
| many copies of the exit that all use the SAME scratch register | one if/else chain with one exit | 0x5A7950 1c8d52c1 |
| a callee-saved push stands behind the early return | `int result` and ONE exit behind it | 0x4598F0 1fb14989 |
| a short tail is copied into every exit | both loops inside one `if (list) {..}` | 0x595FC0 fd62d38f |
| a merge begins in the middle of the argument pushes; `xor esi,esi .. mov eax,esi` on one failure path | packet local per arm; `ok` set on every path, single return | 0x4312B0 4bcf6240 |
| a `jmp` into the middle of case X, the case behind X merged whole; ours keeps X's short tail apart | the two cases are neighbours in BOTH switches | 0x4DE050 ea68895f |
| a case value has its own jump table entry that leads to the exit | `case 112: return;` (`break;` is joined with the default) | 0x4DE050 1844fdf2 |
| case bodies in the order 5..8, 9..16, and 1..4 jump into 9..12 | write 1..4 and 9..12 out; the copies count for the priorities | 0x5D8B30 e1729b50 |
| a merge that ours does not make | the long arm in `if (target2) {..}`, the short arm last, no shared `goto` label | 0x404850 569e3b81 |
| one instruction pair in the wrong order after a call | own tail per arm, nested ifs | 0x4712D0 89186844 |
| shared `mov eax,5` in front of the last good arm | `result` in nested if/else, some early returns stay | 0x586820 79553f03 |
| exits in the wrong place in a switch | one combined guard; `break` or `return` chosen per case | 0x4C7900 ab4593f3 |
| a case body has its own tail copy and comes first | write that case first, with its own tail | 0x401930 e87e9f13 |
| two cases share an exit, a constant loses its register | both cases `break` to one statement behind the switch; `obj` per case | 0x5C56B0 bd16b04d |
| two tests with one result, more jumps than ours | one arm per reason, `return 1` in every case | 0x566500 4134644d |
| a chain of tests jumps past a block with no code of its own | one EMPTY arm per reason, then `else if (x == 2)` | 0x4E6C30 b60c5a9e |
| a constant arm is not threaded into the next test | the test has a second, redundant operand: `if (f && size > 0)` | 0x5CE750 882b0861 |
| a block is reached from two arms of a chain | flag set in the arms, `if (flag) {..}` behind the chain | 0x4BAFB0 7598d029 |
| arms in an order that a `goto` cannot give, no flag in the code | `ok = 0; switch {.. ok = 1; break;} if (ok) {..}`: the flag is threaded away late | 0x5C2370 8f79bb91 |
| tangle of a ternary and `||` | flag set in nested ifs, tested after them | 0x4845F0 d6beadda |
| bad-tile cases that jump to one place | flags (`blocked`, `open`) with one test behind the switch | 0x4A83B0 368095b7 |

Registers, priorities and reloads

| symptom | source shape | function, commit |
|---|---|---|
| `mov eax,[p]; mov eax,[eax+X]`, same register at each step; `cmp r,2` after a load | the member reads of that chain through inline getters, all together | 0x48EFC0 e78ccd8f, 0x419850 707e700b |
| the field test `->Error()` at many creation checks: some sites wrong | the inline at EVERY site, not at some | 0x4D70C0 814e954f |
| the result of a call is stored to a home that nobody reads | a use that dies later (`if (v == 2) count++` with an unused count) | 0x4D70C0 814e954f |
| a field is read again at each use, no CSE | inline getter with two equal returns (guess) | 0x4DD780 fd0ea398 |
| a member is loaded into slots that nobody reads | inline helper that returns 0 on every path (guess) | 0x4C56B0 9fee6795 |
| `mov eax,ecx` where ours loads straight into eax | ONE read site through a reference (`T*& head = member;`) | 0x488930 d70284e3 |
| a later read loads the pointer again, ours reuses the register | the FIRST read through a reference to the pointer | 0x5DA7F0 9727eefa |
| two reloads swapped at a block boundary | array element used through a pointer: `int* up = &used[level]` | 0x5D9B00 ba511675 |
| the same | an inline where the code was written out | 0x495AD0 5415eb23, 0x47E0D0 a694309f |
| the same | `(f & 0x100) \|\| (f & 0x400)` for `f & 0x500`, game object in a local | 0x5A2800 4c37d8e2 |
| `cmp r,5` on a loaded value, ours has `cmp [m],5` | value in a local that is tested a second time | 0x429A50 3cc9f6c5 |
| `mov`/`xor` of constants differ from block to block | `while` with the advance written at each skip, not `for`; setters for all fields | 0x5787C0 066e6800 |
| a priority is exactly one step short, neighbours too | a call result kept in a local and tested again in another block | 0x4E4CE0 211a9ab7 |
| a priority is far below that of any local | no local: write `(short)x` at each use, the CSE temp has the low priority | 0x47A080 43c135d8 |
| `this` or `hdc` loses by 1 or 2 | an arm repeated in the source and merged away | 0x4F1440 476ff479 |
| the same in GDI code | `__declspec(dllimport)` prototypes, not `g_iat_*` variables | 0x4BC750 97d2211c, 0x4BA810 c26d3c2e |
| `[edx+eax]` for `[eax+edx]` | one variable shared by two parts of the function, so it is referenced first | 0x5D8B30 e1729b50 |
| a local's priority is too low | declare it inside the guard, use it for the first call | 0x5DF370 9feee6fa |
| the same, no spelling of the loop moves it | calls through inline getters with parameters and a named result (guess) | 0x50A8A0 94e6106b |
| a temp should leave eax free behind a byte test | the test written twice (guess) | 0x5E7330 ff9af53e |
| a dead load after `test; jle` | an arm that computes the same value again (guess) | 0x4B8FA0 305f8263 |
| `movsx` above an unrelated `jne` | `int idNum = id;` in front of the earlier test | 0x480C20 c78f884c |
| a `lea` from an inlined grow is coalesced wrongly | the class's own accessor, not a private copy in the file; one more early return | 0x56E5E0 25c320fc |
| whole-function register shift with several loops | count the variables: one counter `i` everywhere, or one per phase | 0x4BA810 c26d3c2e, 0x492F80 3adc5cf3 |
| the same | one `y` / `yb` for all sites, no row pointer; search helper with out-parameters | 0x458120 333125ff, 0x455D00 6c2cffe5 |
| a value is reloaded though a register has it | reuse the head variables for the best position | 0x4851C0 e93e1ce2 |
| wrong width of a parameter, all pushes shifted | take the type from the matched override | 0x4A15B0 b066fd48, 0x47ED40 f9a95930 |
| two argument loads swapped behind a call in a `__stdcall` function | make it a member that does not use `this` (its callers set ecx) | 0x49F1C0 0a6eb57a |
| the last scratch register or priority is one off | one more or one less named local for a call result or a receiver | 0x561340 5821eae9, 0x45BFD0 2438c67f |

Arithmetic and frame

| symptom | source shape | function, commit |
|---|---|---|
| `lea eax,[edx-1]` where ours has `dec` or `inc` | the bound in a named local at the top (`last`, `maxx`) | 0x4C0380 cbc49824, 0x4C3110 41cb5f7e, 0x5633D0 9794f03a |
| `add r,-0xc`; `lea r,[..-1]` then `dec`, or two `lea`s in the wrong order | the constants in named locals (`height = 1`), not `const` | 0x528570 19e97134, 0x527B60 70f75784 |
| an edge is loaded from its slot, ours computes it | copy it: `sx2 = sx1`, not `sx0 + 23` | 0x527B60 70f75784 |
| dead stores in another slot than ours | one value per store, not one variable (inline helper, guess) | 0x5D8B30 e1729b50 |
| EH frame without state stores, unwind entry without a visible call | list ctor with an initial size (`new` is dropped, the state stays) | 0x40A480, 0x4108D0, 0x56DEA0 8a807558 |
| a preheader has its `lea` / `mov` in another order | the sum in two steps from a local: `y = 0x50; .. y + (i + 1) * 0x23` | 0x447E00 8b10fddc |
| a counter steps 10, 15, 20 | `r = ring * 5` | 0x5806B0 4c636903 |
| 32-bit `lea`/`add` on short fields, `cmp di,dx` | corners and parameters are `short`, no copies | 0x52B670 5aedb78d |
| far edges are computed again, not from the near edge | write the whole sum (`a + b + c + w`) for each edge | 0x4596A0 c8084a81, 0x458960 b588809f |
| `cmp byte [eax],0` in the original, load and `test` in ours | the constant is the left factor in ONE expression: `6.0f * scale` | 0x456840 f74c6e0f |
| a float sum is not shared though it "must" be | `x0 = wxa; x0 -= ex;` in two statements | 0x532030 302b6419 |
| `fild` temp in the wrong slot | `steps = abs((int)dy) * 2` whole in each arm | 0x536450 aedede27 |
| `fild`/`fdivr` hoisted above the arms | `step` float local, assigned in each arm | 0x48CC70 435f7f3b |
| x87 differences that are kept in locals in ours only | an inline with the differences written out in the expression, no locals | 0x49D7E0 078f7e31 |
| a 64-bit value is read twice | a struct of two dwords, cast in the compare | 0x439030 1d5f4125 |
| struct copy uses other registers | plain struct assignment, not a user `operator=` | 0x4688C0 98d0d31d |
| the frame is bigger than ours, dead parameter homes stay unused | x and y are ONE struct by value | 0x565E30 4bb96a91 |
| the frame is one dword short, a slot that nothing touches | a two-element array (`int ids[2]`, `int n[2]`) | 0x417A40 1dd85e2e, 0x4A83B0 368095b7 |
| two arrays in a frame order that no edit gives | the arrays are in separate blocks and share a slot | 0x4F4920 2cbba973 |
| the frame order needs more references to a counter | each reject has its own `ids[n++] = id; k++; continue;` | 0x415160 b6fabd5f |

XAudio (VC5)

| symptom | source shape | function, commit |
|---|---|---|
| exact x87 tree, other order or registers | the function belongs in another file: split along the library's address ranges | 0x5F8B00 d24af73e, 0x5F5A20 + 0x5F6DB0 296ffd93, 0x5F2C80 845f5604, 0x5F0E20 f8fc0f48 |
| repeated blocks use different slots | `{ }` with own temporaries for the odd one, one shared set for the others | 0x5F16A0 c596e484 |
| a slot takes v, v+x, v+x+y | one temporary per half, extended by `+=`; other sums plain | 0x5F1F20 85fa8b48 |
| a pointer is spilled that ours keeps | one `p++` after the if/else, not one per arm; own `i` per loop | 0x5F5C60 63b94ed1 |

### C2 and VC5 rules found or corrected
VC6 C2 (addresses in C2.DLL, base 0x10700000)
- **Reloads at one block boundary come in ascending live-range id** (0x1072002E, 0x107026DB). Ids are reused as a stack; constants get the
  first ones, then symbols in order of first reference. The replay of the free list had no deviation in 360 functions, and choosing another free id made 0x47E0D0,
  0x5D9B00, 0x495AD0 and 0x5A2800 exact. So such a swap asks for one web or symbol more or less *earlier*, not for another register.
- **Dead parameter homes** (0x10744132, 0x10744388): locals are packed into the homes first. If one landed in a home and the new slots still
  need 0x70 bytes or more, the packing is redone with no homes. Fewer homes (x/y as one struct) can therefore raise the frame.
- **Shrink-wrapping** needs a single exit behind the early return (0x4598F0).
- **References are counted before tail merging and threading**, so code that leaves no instruction still raises priorities and slot keys. Each
  live range referenced in a block raises N for all ranges there; constants and dllimport addresses are live ranges too.
- **CSE goes one level deep.** An expression over a CSE temp is computed again, an expression over a named variable is shared.
- `a + b` gives `lea` if both are plain variables, `mov`/`add` if one is a temp (0x107157A8). `lea r,[r-1]` becomes `dec r` when both registers coincide.
- C1 turns `v += a + b` into `(v + a) + b`, but leaves `v -= a + b` alone.
- **Joint split** (0x107429EE): with 100 blocks or more and at least 3 ranges that fail at once, C2 cuts all of them at region borders. One early
  temp then decides the entry registers of the whole function. The log is `AA12/ralg.py`.
- After each split the priority pass runs again and adds the copy hints again.
- **Tail comparison does not stop at a case label or at the `jmp` of the block above.** It can run through several cases in one step. The running
  totals start at 0 for each label in each pass, so an earlier merge at another label helps nothing (0x1072F529, docs/c2_tools.md).
- A missing inline function can show up as a SymPad in a later function: 0x51A2E0 needed one until 0x50A8A0 got its helpers (94e6106b).
- Inline getters use up the inline budget: a getter too many sends another helper out of line (0x417A40).
- `cmp byte [m],0` is always split, and folded back only if the scheduler leaves the pair adjacent.
- `D >= S` and `S <= D` differ for NaN (`test ah,1` / `test ah,0x41`). `T12/nan.py` lists our compares and the original's.

VC5 SP3 (XAudio), read from the binary and its logs, checked on 0x5F16A0, 0x5F0E20 and 0x5F1F20 unless noted
- The passes are x87 schedule, x87 stack, frame, final schedule. The x87 order is fixed before spills exist, so spills are a consequence.
- `a + b` of two memory operands loads the one with the HIGHER symbol number; `b + a` changes nothing. What the file declares above the
  function decides ties: 0x5F0E20 was exact and scored 197 in the wrong file. Test with the real neighbours in address order.
- Each parenthesis round a float operation and each float cast is a scheduler node of its own. Search the macro's spelling once for the whole function.
- A window closes at the first statement end past 80 nodes (81 to 87 seen). Stores through different float pointers keep source order.
- Slots are tried newest first. For VC6 the agents disagree: oldest first (VC5 log comparison), last created first (0x5D8B30). One variable has one slot everywhere.
- `a + b + c` stays left to right, except that C2 forms `a + (b + c)` when `b + c` is a common subexpression. Check the object's tree.

Old text that was wrong is corrected in place: search this file and docs/c2_tools.md for "wave 12".
- A `volatile` read (0x4B8FA0, 0x5A0640) and "compiler version" (0x586820) were each a source shape in the end. So were the "TU state" of
  0x5DF370 and the "heap addresses" of 0x47E0D0. So treat "compiler state" as unproven until a source shape has been looked for. VC5 does depend on what
  the file declares above the function, and one VC6 body (0x5DF040) still matches only as the first of its file.
- **Open between agents:** a reference to a member pointer changed 0x488930 and 0x5DA7F0, but about 90 forms on 0x5AF320 / 0x58C420 folded to
  the plain name. A helper with a reference parameter worked in 0x5DA7F0, not in 0x488930. No explanation yet.
- **Open:** where a `default:` arm stands is neutral if all copies of its tail merge (0x417A40, 10 places); otherwise the order of the arms decides which
  copy survives (0x5DA7F0, 0x401930).

### What is not a match
- `volatile`, padding locals, dummy declarations, dead locals, `y ? y : y`, a cast that only moves a register. They are fine as a **probe** (how many symbols
  or references are missing?). Then find the real construct. No commit with them.
- A test that is meaningless in the source stays a guess even if it matches. Committed ones: 0x5E7330 (doubled test), 0x4C56B0, 0x4DD780, 0x4B8FA0, the edge
  helper in 0x5D8B30, the getters in 0x50A8A0, the unused `count` in 0x4D70C0, `<stdio.h>` in 0x5F5C60 (only the number of declarations above is known).
- **Mark a guess above the function**: what the binary shows, what it cannot show, which other spellings give the same bytes. The comment of 0x5E7330 is a good example.
- **A byte match does not prove the source, and equal code bytes are not yet a match.** Three checks see the rest; run all three:
  - `match.py` compares the switch-table targets (289a2d67). 7 functions that had matched sent cases to the wrong block (b65b1096).
  - `check_calls.py` compares named targets and, since 1c155611, the unnamed ones: literals, float constants, statics, imports, CRT, vtables, EH
    data. 27 functions that had matched were wrong (8a807558; its title says 21): `floor` for `ceil`, `"rb"` for `"r"`, 0.5f for 6.0f.
  - `check_args.py` compares argument sizes with the callee's `ret N`, a lost `this`, and int against float in virtual slots. `Outer(Inner(a, b), c)` and
    `Outer(Inner(a), b, c)` push the same bytes. Found this way or by hand: 346b426f, ae81cb7d, 661ae86f (about 50 forwarders without `this`).
- **Still not checked:** vtable slots that a view fills with an unnamed placeholder (391), the length of a vtable, the unnamed words of WIP functions,
  the order of arguments, int against float in direct calls (`check_args.py --types` lists them), and index tables with other entries but the same
  targets (`N12/rel.py` compares them).
- A lower score with another NaN test, sign of zero or signedness is a logic error, not progress.

### Scratch tools worth promoting (nothing moved yet)
All in `build/mirror/`, which is git-ignored. "vlib" = needs the 40-line `vlib.py` beside it and a mirror in `w/`; `mv` = needs `Scripts/search/mv.py`.
- `II12/mix.py`: named edits alone, then in random sets, grouped by code. 0x5A2800, 0x47E0D0. vlib. Promote this first.
- `P12/levers_fixed.py`: sweeps this wave's levers (type, pair, getter, doubled test, guard, uncopy) over a WIP. No match recorded; has a usage text (it names `Scripts/search/levers.py`, which does not exist yet). mv.
- `BB12/md.py`: unmatched instructions per region with slots masked. 0x5D8B30. vlib.
- `S12/ps.py`, `H12/pscan.py`: random sample of a grid spec, ranked by byte patterns; ps.py also shows which option a pattern depends on. No match recorded; paths hardcoded. mv.
- `G12/abl1.py`: turns each return into a goto, one at a time. Diagnosis; paths hardcoded. mv.
- `K12/abl.py`, `V12/abl.py`: random ablation of statements. Diagnosis. mv; V12's is the shorter.
- `V12/fr.py`: compile, log and score with colour rows forced, by row or name. vlib and a second mirror `w2/`.
- `HH12/pr.py` + `ff.py`: colour rows for 50 bodies per compile, score under force. 0x417A40. vlib; ff.py also needs `fr.py`.
- `FF12/raforce_FF.py`: raforce that can also force unnamed split pieces (`@lr/old=new`). Needs `Scripts/c2/rapatch.py`, keystone.
- `L12/{lrpatch,lrlog,lrb,stack,why,force}.py`: log and force live-range ids, for swapped reloads. 0x495AD0; rule in `L12/reload_order.md`. One set, own C2 tree.
- `AA12/ralg.py`: log of colouring, joint splits and regions. Used on 0x4E4CE0. vlib and `w2/`.
- `GG12/anneal.py`: pool search over choices, best body per code. 0x455D00. Needs its `gg.py`.
- `KK12/slim.py`: cuts the other marked functions out of a mirror's file, so forced compiles are fast. Needs its `t1.py`. It can change the result (0x496480: 188 -> 208).
- `CC12/g_all.py`: guard probe (each statement under each condition). 0x595FC0. vlib.
- `MM12/qs/e2.py` + `qs.py`: frame-order simulator, lists the creation orders that give the original's frame. 0x4F4920.
- `RR12/tot.py` + `pcj.py`: cross-jump log with the running totals of both jumps. 0x4DE050. vlib; paths hardcoded, own C2 tree.
- `RR12/g1.py`: random search over whole-function choices the binary leaves open. 0x4DE050. Tied to it (`base.py`); take the method, or feed `mix.py`.
- `N12/rel.py`: static comparison of all that match.py masks, for WIPs too, with index tables. Needs `N12/dx.py`; no match of its own.
- `TT12/rw.py`: score, code features and colour priorities for 40 bodies per wine call. Used on 0x496480 (open); imports its `g2.py`, extract it.
- `OO12/ralg3.py`: `ralg.py` plus which use gets a reload. Used on 0x496480 (open). vlib and `w2/`.
- `W12/thr.sh`, `RR12/thr.py`: compile with another cross-jump limit, show how many bytes a merge lacks. 0x4BA810; file and mirror hardcoded.
- `T12/nan.py`: NaN sense of each float compare. Tied to 0x496480, needs `T12/one.py`; small, rewrite it.
- `U12/{patch5,extra_ra,ralog5,split5,prio5,sl5,fc,scan}.py`: C2 logs and forcing for VC5. 0x5F5C60; paths hardcoded. `M12/{patch5,ev,ids}.py`: score by exact prefix and symbol numbers. 0x5F1F20.
- `U12/chk.py`: links one XAudio function at its address, compares all bytes, then runs the original and ours on random state. Needs `E12/t`.

### The last three (0x48F990, 0x58C420, 0x496480; commits 126377ae, ee11d650, d4910294)
- **Blk 0 under a forced priority does not prove the structure.** 0x48F990 had been exact with `target` forced; the cause was the arm order of one if/else
  far from the wrong registers (failure exits first, the use of the path in the `else`). Same code either way, other pieces of the live range. 0x496480 looked like a
  tie of `radius` with four parameters; it was one variable too many (`node` beside `best`) and a wrong exit test (`stop || found`).
- **Find the region with a probe:** `if (x) S; else S;` around single statements folds away, but changes the pieces of `x` where it matters. Then
  `if (cond) ; else {...}` on every guard, then arm swaps in the region that reacts. Never keep the probe.
- **Vanishing probe for one missing pick:** wrap one value in many rewrites that keep it (`+0`, struct field, helper, address taken, `?:`), see which
  ones flip the pick, then look for the natural code with that property (`WW12/probe.py`, 250 bodies in 3 s).
- **A local record with two or more fields, set and read, is not copied through early.** Two globals passed through one gave the pick in 0x58C420 that
  otherwise needed a redundant test (guess). It does not work for a copy of a local (0x5AF320).
- **Frame before registers.** The slot map (which locals share a slot) named the wrong variables of 0x496480. A local whose address is taken is live at
  every call in its scope: `cnt` had to open later, so two `if (startObs >= 0)` in a row.
- **A `dec` in one arm of a wrap-around only** is an inline with two returns: `if (v == 0) return n - 1; return v - 1;`.
- **Repeat single edits after every new best.** The decisive ones did nothing on the older bodies. blk alone misleads: 4 blk had 14 wrong instructions, 12 had 3.
- **A logic check with random numbers must sample the boundaries,** or off-by-one bodies pass.

### Open function (details in the WIP note)
- 0x5AF320 (4) matches only with a redundant test (`y ? y : y`) or a constant that cancels in a local record (`top = y + 1; bottom = top + hi - 1`).
  Nothing in the binary shows either, so neither is used.

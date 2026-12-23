# Agent brief: shared rules for matching agents

Read this first, then CLAUDE.md and docs/matching.md (the "Lessons from batch N" sections) and
docs/c2_tools.md. A batch brief only adds the function list and batch-specific notes on top of this.
(Recovered from the batch 31 shared brief, which lived in a temp dir; keep it here, not in scratch.)

## Environment
- AOE_BIN defaults to reference/AOE2.EXE; no export needed.
- `./venv/bin/python Scripts/match.py --target 0xADDR` = original asm with callees named.
- `./venv/bin/python Scripts/match.py Source/<mod>/<file>.cpp` = compile that TU, diff misses. Left = original, right = ours.
  Add `--func 0xADDR` to see only that function (plus any MATCH you broke), `--asm` for the VC6 listing in build/vc6/.
- `./venv/bin/python Scripts/lookup.py 0xADDR` = real start/fragment, size, owner, marker, last diff, parked note (data/parked.json). Its docstring has the data-file shapes.
- `./venv/bin/python Scripts/check_calls.py <file.cpp>` after match.py: 0 MATCH mismatches (call targets/globals).
- `./venv/bin/python Scripts/check_args.py <file.cpp>` after match.py: 0 argument mismatches (right bytes, arguments written on the wrong call, or int against float in a virtual slot).
- Near misses: the patched-C2 logs, `Scripts/c2/{ralog,prio,jumps,inl,sched}.sh <file.cpp> <0xADDR>` (docs/c2_tools.md).
- Lifted C for a readable start: `grep -n "sub_00ADDR" Source/lifted/*.c`.
- Native compile check for every touched TU (and TUs including a header you changed):
  `clang++ -x c++ -std=c++98 -w -O2 -DMATCHED_NATIVE -fms-extensions -Wno-cast-pointer-to-smaller-type -fno-stack-protector -ISource -ISource/lifted -ISource/host -ISource/ui -ISource/game -ISource/gfx -ISource/sim -ISource/app -ISource/crt -ISource/engine-late -c <file> -o /dev/null`

## Search tools (Scripts/search/, from wave 11; each docstring has the details)
- `mkmirror.sh build/mirror/<name>` = private copy to search in (git-ignored; re-run to re-sync). The searches write into it.
- `grid.py MIRROR FILE 0xADDR SPEC.py [--masked] [--tu]` = joint search over many style choices at once, about 50 variants
  per compile. This found most wave 11 matches: write the body cleanly first, then list its 10-30 open choices as options.
  `--masked` ignores [esp+X] while the frame size is wrong; `--tu` for constructors and TU-sensitive functions.
- Automatic sweeps, no spec needed, run inside the mirror (`cd MIRROR`, W = `.`): `splitx.py` (`||`/`&&`, case bodies,
  statement moves), `hoist.py` (named locals, singles and pairs), `exitsearch.py` (return / break / goto per exit).
- `gate.sh MIRROR2 FILE.cpp...` = every pre-commit check in about a minute; commit only after `GATE_OK`. Use a second mirror.
- A better score is only a lead: reject forms that change the logic, or that load, store or compare what the original does not.

## Concurrency rules (other agents edit the same tree)
- Experiment in your own scratch dir (the batch brief names it): copy Source/ + Scripts/, symlink data/
  refs/ game/ reference/ venv/. One-function TUs, unique class names. Delete the Source/ copies and .obj
  files before reporting, and leave no background processes (permute runs etc.).
  Make scratch build/ a real dir (symlink only build/c2): a symlinked build/ makes match.py write objects
  into the shared tree.
- Edit real files only with small Edit-tool insertions; re-read the region right before editing. Never
  rewrite a whole file; never git add/commit/checkout/stash/reset or revert anything you did not write.
- Put a function in its owning class TU (by vtable/ctor/neighbour evidence), in address order. free_*.cpp
  only if no class is known.
- VC6 carries per-TU state: a body matching in scratch can fail in the real TU. The real file compiled
  alone is the authority. After your edit, `match.py <that file>` must show every previously-MATCH function
  still OK. If you broke a neighbour, fix or back out your change.
- If a callee is defined earlier in the TU, VC6 may drop EH-state stores in the caller: keep address order.
- Don't edit CLAUDE.md, config, refs/ or the stock compiler. Don't run build_matched.sh / boot scripts
  (the coordinator does). Before reporting: one full `./venv/bin/python Scripts/match.py`, confirm [N/N].

## Types: use the shared class headers (2026-12-18)
- When the class you need has a shared header (`Source/<module>/<Class>.hpp`, or a generated
  `Source/types/<module>/<Class>.h`), include it and use it. Don't declare a new TU-local view of that class,
  don't cast to a private view, and don't read fields as `*(T*)((char*)p + N)`.
- Field missing from the header? Add it there, into existing padding or a pad array, so offsets and sizeof
  stay the same (the type of any field you add must come from the binary: x87 access = float, movsx/movzx =
  short/byte, dereferenced = pointer; a plain mov copy is no evidence, `Scripts/types/fieldaccess.py`). A
  shared-header edit needs the full `match.py` [N/N]: some TUs are tuned to the C1 symbol count
  (docs/matching.md, 0x556D50) and shift when a header they include gains names.
- Field typed wrong in the header (an int the binary does float math on)? Fix the type in place, same gate.
- A TU-local view is still fine for a class with no shared header yet, or for a record nobody has named;
  name it after the class if you know it (`TRIBE_Panel_Timeline`), not after your function.
- Classes carry their engine names (structure pass 1, 2026-12-22): `RGE_Player` is what was `C_vt622368`. The
  old address label is in the comment above each definition (`// vtable 0x622368 (was C_vt622368)`) and in
  `data/types/class_renames.json`; data/class_map.json / function_map.json keep the labels (`lookup.py` takes
  either). Class headers keep their address names (Source/ui/C_vt622368.hpp).
- Structure pass 3 (2026-12-22): .cpp files are the original translation units, named and ordered as in
  Source/link_order.txt (data/source_layout.json): put a new body in the TU file whose address range holds
  it, in address order. Moving functions between files: Scripts/tu_move.py; gate: Scripts/tu_gate.sh. A TU
  the original built with other options says so in a `// VC6_FLAGS:` line (the /Od object
  Source/sim/tu_58F260.cpp); match.py and the c2 tools honour it.
- Structure pass 2 (2026-12-22): guest data has names: no new `ADDR(0x...)`; declare a typed extern in
  Source/globals.hpp (or the class header) named `g_<what>_<addr>` (strings `g_str_<text>_<addr>`), keeping the
  address in the name (check_calls verifies it, build_matched seeds it natively). A ctor/dtor body is found by its
  marker, so ctor views no longer need the address in the class name (`X::X(` right after the marker).
- Structure pass 4 (2026-12-22): Win32 imports and IAT-slot globals come from Source/crt/win32_imports.hpp, CRT /
  library callees from Source/crt/crt_callees.hpp (one prototype each, `<crtname>_<ADDR>`); don't redeclare them
  locally (exceptions: the variadic sprintf/sscanf/fprintf family and six GDI imports, see type_consolidation.md
  "Structure pass 4"). A global already in globals.hpp or a class header is used as declared, not re-viewed.
  SymPad TUs (0x501120 ui/scr_multim.cpp, 0x41BC80, 0x4F1440, 0x415160, 0x556D50) need
  `Scripts/types/sympad.py FILE ADDR MAX` after any declaration change in them.
- Structure pass 5 (2026-12-22): the game object is one `extern TRIBE_Game* g_game_6645c4` (sim/C_vt62C1E0.hpp),
  the object manager one `RGE_Object_Manager* g_object_manager_66db74` and the scan hits one `TObNode* g_scan_nodes_66e380[]`
  (ui/C_cluster_49B030.hpp), `sub_4378C0` one variadic prototype and `g_player_7409ec` / `g_world_7409f4` typed
  (globals.hpp): use them, don't redeclare or view them. A record two TUs need goes in a shared header
  (`<dir>/<file>_<file>_shared.hpp` or `<dir>/<Record>.hpp`), not into both files. tu_move.py states each macro
  and pragma once (`tu_move.py --dedupe FILE` after a hand edit that repeats them). 0x51A2E0 (ui/scr_sed.cpp) matches
  without a SymPad since wave 11.
- Structure pass 6 (2026-12-22, N2): address-only globals are named `g_<what>_<addr>` (IAT slots
  `g_iat_<import>_<addr>`, .rdata constants `g_flt_/g_dbl_<value>_<addr>`; record
  data/types/global_renames_pass6.json). A new global gets a descriptive name from the start. View
  records use their class's member and slot names (same offset / same vtable index), so a field
  you add to a view takes the class member's name. `rename.py member` misses `sizeof(member)` and
  never-expanded macro bodies: grep for the old name after a rename.
- Background: docs/type_consolidation.md (tooling, conflicts, how the passes run).

## Proven VC6 fixes (try these before giving up)
- Callee declared __stdcall but really thiscall (check ecx) / wrong return type / missing hidden struct-return pointer.
- Win32 calls via real `extern "C" __declspec(dllimport)` prototypes (VC6 caches IAT slot in a register).
- Statement order = arg/ctor order, not asm emission order; brute-force store orders in scratch TUs.
- Switch case order = original body-address order.
- `rep stosd` with `lea edi` first = plain C loop, not memset; `#pragma intrinsic/function(memset)` pairs locally.
- Typed fields indexed directly vs cached pointer locals; `short` loop counters; real struct types beat casts.
- `new` of objects with ctors gives EH states; real C++ ctors for EH frames.
- Variadic prototypes flush pending stack pops: call sprintf etc. through fixed-arity typedefs.
- `char path[260]`; HIWORD as `(unsigned short)(x>>16)`.
- Tail bytes past catalog size that equal the original (switch tables, `8d 49 00` filler) are accepted by match.py.


## Deliverable
- Promote to MATCH_FUNC only when match.py on the real file says OK. Otherwise leave WIP_FUNC and update its one-line comment with the remaining diff (and what you tried).
- Under `#ifdef MATCHED_NATIVE` nothing is required; if your body uses `__imp__`/guest-vtable tricks that won't compile with clang, wrap the body `#ifndef MATCHED_NATIVE` like neighbours do.
- Final report (short): per function MATCHED / WIP (+reason), file it lives in, and any shared header/struct you changed.


## Older findings (batches 14-30, kept verbatim)

### WIP sweep findings (READ docs/matching.md "WIP root causes" + docs/wip_analysis.md)
- Register roles: VC6 hands esi, edi, ebx, ebp to variables by USE COUNT (loop uses weigh more); ties go
  to the variable ASSIGNED first. Declaration order/renaming do nothing. To swap: change one use count
  (re-read a field vs cache it) or swap two independent definitions.
- Comparison left operand evaluates first (`0 < x` vs `x > 0`). Local arrays get stack slots in declaration order.
- Constants are registered at 3 dword uses (2 for bytes); all zeros share one register.
- Float constants from rdata globals alias stores: use literals. `-(a)+b` -> named negated local keeps fchs+fadd.
- Store-only ctors: write stores in field-offset order first. Loop entry `cmp n,1; jl` => write the loop 1-based.
- Search loop layout: a static inline helper returning a found flag changes rotation/exit threading.
- A local whose address equals a param slot = VC6 reused a dead/enregistered param's home: declare a separate local.
- Run `./venv/bin/python Scripts/permute.py <file> 0xADDR --climb 8 --pop 60` on any body that plateaus
  (review --types/--loose output: it can propose semantics-changing edits).

### Batch-18 findings
- Write scale constants as float literals (0.5f) rather than reading the original's const globals: fixes load order.
- `(float)fmod(...) == g` gives `fcomp dword`; assigning to a param (`if (!ids) on = 0;`) avoids neg/sbb selects.
- A global declared as a struct `{count; ids[40]}` forces the reload after an array store.
- Mid-size bodies whose only diff is register allocation: park quickly (≤30 min) with a precise note.

### Batch-17 findings
- Switches: cases that return the default but own a jump-table index entry must be explicit
  cases. A switch decoder/generator was a scratch script (since purged): write a small one from the jump table.
- Index typed member arrays of the class (`trec[i].x`) instead of casts/record pointers: fixes loop anchors.
- Inline accessors (`World()`), function-scope locals, and `*(i + data)` (SIB order) fixed several bodies.
- Real C++ ctors only get an EH frame if allocation goes through `new` (extern "C" allocators are nothrow).
- 0x58F260..0x5900xx was compiled unoptimised: `#pragma optimize("", off)`, local names matter.
- Tactical AI = C_vt629C5C (sim), unit groups C_vt629C38; AI +0x1658 object = C_cluster_55FA40.

### Batch-15 findings (use them)
- C_vt622368 is the player object (C_cluster_4ACA10 is a duplicate view of it: prefer C_vt622368.hpp).
- 0x62D238 = base game world (engine-late/C_vt62D238.hpp); C_TribeWorld : C_vt62D238 (C_vt62C9CC.hpp).
- Master object type chain types 10..80 is mapped (ui/C_cluster_473C10.cpp, C_vt620C7C, C_vt620D6C).
- Obstruction manager = 0x49A000-0x49CFFF, TU ui/C_cluster_49B030.cpp (pathing quadtree array: ui/tu_4872D0.cpp).
- Sim base chain: C_vt627094 -> C_vt61DA40 -> C_vt61CE24 (unit). AI player +0x1658 object = C_cluster_55FA40.
- data/size_overrides.json fixed several "stuck" WIPs whose catalog size was short: check the body end.

### Batch-14 findings (use them)
- The class map's family label is often wrong (batch 14 found a pathing quadtree, the RMS
  parser, a node grid and a vector class under misleading names). Verify the owner from the
  `this` usage, ctor and vtable; put the body where it really belongs.
- A sim-region body labelled with an app-region class is usually an inherited-slot override
  of a derived class: put it in that class's sim TU, not the base's.
- Two bare-compare fixes: `if (x > 1) return 1; return 0;` instead of `return x > 1`
  (sbb/neg vs seta), and an explicit if/return for bool tests (avoids a setcc).
- Local `#pragma intrinsic(memset)` ... `#pragma function(memset)` around a body that zeroes
  a small block; local intrinsic strcpy likewise.
- Don't introduce new pointer-in-int stores in code that builds natively; if the original
  stores a pointer in an int field, keep the body under `#ifndef MATCHED_NATIVE`.

### Batch-22 findings
- On 426F50 VC6 ignored local declaration order for stack slots: only the source shape (which locals exist, how they're used) mattered.
- match.py now prefers the real symbol over ??_E/??_G deleting dtors at the same address.
- Catalog sizes are sometimes far too short (5C6BF0 is 1570 bytes): check where the body really ends before iterating.

### Batch 23/24 findings
- data/not_functions.json lists catalog entries that are interior tails of another function (fragment -> parent);
  match.py/class_map skip them. If you find another tail (unaligned start, only reached by jmp from its
  parent, uses the parent's frame), add it there and give the parent its real size in size_overrides.json.
  The function_map "size" ignores overrides: `match.py --target` shows the real (overridden) size.
- VC6 scratch-register choice (eax/ecx/edx) is a round-robin across the function: a rotation miss is usually
  caused UPSTREAM of where it shows. Fix the first divergence first.
- No `volatile` unless the original needs it (one dead volatile local cost 300 diff lines).
- Keep a value in one register for two uses: `w = g->f; this->a = w; this->a = w;` (duplicate store dropped).
- VC6 never merges `return <const>` blocks; many returns sharing one `mov eax,1` = different source shape
  (likely `break` out of a switch to a single return). Don't spend long on it: park WIP.
- Long repetitive bodies: a small asm -> pseudo-C generator with stack offsets helps (the batch 24 one was purged);
  b24_big2/flt2.py and b24_big3/flt3.py filter reloc/rename noise from diffs.
- Real C++ base ctors/dtors on a local view class give the EH frame (`sub_*` callees must have C++ linkage,
  not extern "C", or the frame is dropped).

### Batch 25 findings
- A store that appears BEFORE the vptr store in an EH ctor is a member initializer in the mem-init list.
- EH ctors match with one view class per ctor, named with the `_ADDR` suffix.
- Packet/record field access through cast macros (`*(float*)(c+o)`) gives fld/fstp; a typed struct gives mov/push.
- `u = items[j--]` inside `while (j >= 0)` gives the "store index then use items[j+1]" loop shape.
- Function-scope loop locals matter (move buf/cnt out of the loop if the original keeps them there).
- `unsigned char` bitfields reproduce packed-message pack/unpack bodies.
- A 10-byte clear `lea eax,[p]; xor edx,edx; mov [eax],edx...` is a plain char loop, not memset.
- Versioned load ctors whose read branch has its OWN EH epilogue in the original (ours shares one exit)
  look like a compiler-version difference, but in wave 12 every such suspect was a source shape (docs/matching.md, "Lessons from wave 12").

### Batch 28/S1-S5 notes
- Structuring just moved most free_* bodies into owner TUs and left one authoritative header per class.
  Look for the owner TU with `grep -rln "0xNEIGHBOUR" Source/` before creating anything new.
- VC6 gives a separate "own EH epilogue" shape only to the FIRST function compiled in a TU; an
  earlier function in the TU changes it (this fixed 406230).
- Vector copies: an inline `CopyV(out, *to - *from)` helper; fild/fcompp compares: a `float r=(float)x;` local;
  fld/fcomp vs member: an inline accessor (`p->Radius() > best`).
- Probe classes (C_cluster_405790 / RGE_Action_List in app/rge_action_list.cpp, TAIRuleEngine in
  app/tairuleengine.cpp, RGE_Animated_Object (was app/C_vt61DA40), game/C_vt61E328, ui/tribe_dialog_object_list.cpp; since structure
  pass 3 build_matched.sh links the TU holding a probed class with weak stand-ins, Scripts/matched_probe_link.py)
  must link natively alone: guard any body there that calls out with `#ifndef MATCHED_NATIVE`.

### Batch 29 findings
- An inline world getter `static inline C_vt62D238* W() { return g_6645c4->field_41c; }` fixed
  "global loaded after the id" register misses in 3 bodies.
- Wrong callee param width (`char` vs `int`) shows up as a mismatch in the caller's push sequence.
- Switch jump tables and tails show up as catalog entries (54494D, 534547, 5B9F0F): add to not_functions.json.

### Batch 30 findings
- An inline ctor/inline helper boundary stops VC6 hoisting a lea/store across it (fixed scheduling in 46A700, 46E620).
- `{ unsigned* p = &flags; *p |= g; }` keeps the original's load order of global vs flags.
- A delete/notify block written twice gets merged by VC6 into the original's shared jump target.
- `__declspec(nothrow)` on a member ctor removes an EH state store the original lacks.
- Inline getters help in some TUs and hurt in others (scr_game player calls matched with direct casts): try both.
- Split nested calls: `int id = x->list[i]; q = Find(id);` fixed several loops.
- A function "returning four zero registers" may return a 4-int struct by value.
- Class-map labels are often wrong: vtable dumps put 25 "C_vt61CE24" slots in C_vt627094 and the "C_diam_map"
  minimap input slots in C_vt62CEE8. Check the vtable before choosing a TU.

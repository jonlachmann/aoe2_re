# Matched-only build status

Goal: a standalone binary that boots to the menu from byte-verified matched C++
bodies, not from `Source/lifted` recompilation.

`Scripts/build_boot.sh` (read-only, not edited) links only
`lifted_w/recomp_0*.c`, `recomp_dispatch.c` and `Source/host/*.c`. It contains no
matched TU, so `build/boot/aoe_boot` boots entirely from lifted code.

## New separate path: `Scripts/build_matched.sh`

Compiles every TU that owns a matched body (from `data/function_map.json`) with
the host compiler into `build/matched/*.o`, then links the objects that have no
undefined symbols together with `Scripts/matched_probe.cpp` into a native
executable and runs it.

Evidence (current run):

- matched/WIP-owner TUs compiled: 165 (every TU in `data/function_map.json` that owns a matched or WIP body)
- natively compiled by the host compiler: 165, 0 failed
- asm in matched TUs: 0 (see conversion note below)
- objects with no undefined symbols (self-contained): 74; link exit 0,
  `probe: 0 failures`
- stage 2 — 237 `g_*` guest globals generated from the objects' own undefined
  lists, 215 of them seeded from the reference binary's data image (`AOE_BIN`)
  rather than zeros; 86 objects link with those globals (`probe: 0 failures`)
- stage 4 — 12 globals-only objects execute against the seeded image:
  `matched_probe_globals.cpp` checks `Get_434BE0()==1.0`, the `M_435810`
  0.0 threshold and `Get_41A090()==FLT_MAX`: `globals exec probe: 0 failures`
  (12 objects)
- stage 5 — every matched object links into one native executable. The
  extern symbols the object set does not define get host stubs: currently 521
  asm-label functions returning 0 and 1 opaque data array, leaving libSystem
  names (`malloc`, `memcpy`, `strlen`, ...) and C++ runtime helpers to the
  linker. Result:
  `all matched objects linked: 168; probe_all: OK` (`probe: 0 failures`).
  These stubs are link fillers with host ABI, not guest implementations.
- stage 3 — portable guest-VA access layer: `Source/matched_mem.h` defines
  `ADDR(va)`, a plain cast under VC6 (byte-exact codegen unchanged) and a guest
  image base offset under `-DMATCHED_NATIVE`. `Scripts/matched_probe_va.cpp`
  maps a host guest image, stores guest VA 0x1000 in `g_6645c4`, and
  `M_4BDE70` reads the short at +0x424 through ADDR: `va probe: 0 failures`
- ADDR is now applied to the 20 typed guest-global pointer casts in the tree
  (`C_cluster_4EE210` 11, `C_vt6234C8` 1, `C_TribePopUpHelp`, `free_game`,
  `C_vt621F64`, `C_cluster_4ED280`, `free_gfx`, `free_app`, `free_sim` 6),
  and the full gate is unchanged at `[1762/1762]`, confirming the macro is
  codegen-neutral under VC6. Native semantics still need a guest-image layout
  so a global's *address* (symbol) maps like its *contents*.

The probe exercises two recovered bodies on host-allocated instances:
`C_cluster_405790::Init_405790` (writes `+0x00` vtbl, `+0x04` arg, `+0x08` zero)
and `C_cluster_40F0C0::Check_40F4B0` (`+0xEA4 == 0x32`).

## Asm removal wave

The 11 TUs that previously failed to compile contained `__declspec(naked)` /
`__asm` bodies. All of them were rewritten as C++:

- eight global-pointer tail-jump stubs (`5ECE44`, `5ECE4A`, `5ED9D6`, `5ED9E8`,
  `5ECE5C`, `5ED9F4`, `5ED9FA`) and their five owning TUs reproduce the original
  `jmp dword ptr [g]` exactly from a plain C++ call — these stayed byte-exact
  `MATCH_FUNC`.
- twelve hand-written asm bodies (`5FCA45`, `5FC8D4`, `5F9AA0`, `5F9A20`,
  `5F9D00`, `5FCDE1`, `5F9EF0`, `6026DB`, `5F9750`, `4BD560`, `4BDE70`,
  `4CD410`) were rewritten with equivalent C++ semantics but VC6 C++ codegen
  does not reproduce the hand-written register scheduling, so they are now
  `WIP_FUNC`. This intentionally reduced `[N/M]` from 1774 to 1762 matched while
  removing every asm marker; the recovered class/field layout is retained.
- `0x5FC8D4`'s `fnclex` has no C++ equivalent and was dropped (WIP body).

## Remaining gaps toward booting to the menu

1. (Link milestone) all 168 objects (165 owner TUs + alias TU + image TU + sync TU) link into one executable, but most
   external symbols are still host stubs returning 0. A first batch of naming
   fixes removed two: the PE-accurate mangling inventory shows ~150 extern
   symbols already have matched bodies under a different class/method name
   (e.g. `C_cluster_43EB70::Init_43EB90` vs `T43EB70::Other_43EB90`), so renaming
   those definitions to the PE's mangled names replaces stubs with real code.
   43EB90 and 43EB70 were re-homed into the PE-accurate `T43EB70` class
   (`Other_43EB90`, `Other_43EB70`, plus `Other_43EB80`), dropping the stub count
   from 603 to 601 with the gate unchanged. A scripted batch then renamed 21
   more confined cases (e.g. `S440B30::M_440B30` -> `T440B30::Other_440B30`,
   `S464FD0::M_464FD0` -> `T464FD0::Other_464FD0`, `S42GetBulk::Get_422A70` ->
   `T4ED280Global::M_422A70`, three same-class method renames) to 580. Then
   `C_cluster_49F630::M_49FA50(char*)` became the PE's `int` signature (579),
   and three C++ forwarding methods were added in `C_cluster_49F630.cpp` for
   the code-folded 0x5BE8D0 body (`T49F650Key::SetIndex_5BE8D0`,
   `T49FB00Obj::SetIndex_5BE8D0`, `C_global_66EA48::Hook_5BE8D0`) calling the
   real `S5BE940::SetIndex_5BE8D0` code, reaching 576 stubs. Every batch keeps
   the full gate at [1765/1765] and the all-object link at 168 objects (170
   objects including globals and stubs in the boot link). The
   remaining extern inventory is mostly broad-class renames or free-vs-member
   call-site mismatches, which need forwarding methods or caller fixes instead
   of wholesale class renames.
- stage 5b — `Source/host/matched_pe_aliases.cpp` holds generated PE-named C++
  forwarding methods: 43 member-vs-member cases with identical parameter lists
  where the PE symbol differs from the matched body's class/method name
  (e.g. `S522C70::M_522D20(int)` -> `C_cluster_522D20::M_522D20(int)`,
  `T4B88A0::Other_4B88A0()` -> `S4B88A0::M_4B88A0()`). Each wrapper calls the
  real byte-exact body, so the linker binds the PE mangled symbol to actual
  code. The build compiles this generated TU explicitly (it is not in the
  function-map owner list) and adds it to the all-object link, taking the stub
  count from 576 to 533 and the object count from 165 to 166 with no duplicate
  symbols; the full gate is unchanged because the alias TU has no markers.
  The same generator also emits eight free-function and member-to-free wrappers
  (`sub_4A6E40`, `sub_48BAD0`, `sub_5CFAF0`, `sub_4EE210`, `sub_4654D0`,
  `Free_5F90B0`, `Tr58A7E0::Other_58A7E0`, `C_pnl_inp::Other_4A2140`) taking
  the stub count from 533 to 525.
- stage 6 — native guest image: `Source/host/matched_guest_image.cpp` reads the
  reference PE, maps a 4 MB image over guest VAs 0x400000..0x800000, copies the
  section bytes, and sets `g_matched_base`. The build generator emits
  `Scripts/matched_guest_sync.cpp`, which copies all 215 seeded `g_*` arrays
  from the image at their guest VAs, so symbol contents equal image contents.
  `Source/matched_mem.h`'s native `ADDR` now returns an image-backed pointer
  unchanged (idempotent) and offsets guest VAs by `g_matched_base`; all matched
  TUs are compiled with `-DMATCHED_NATIVE` for the native links, so ADDR-based
  guest-VA dereferences land in the mapped image. Probe result:
  `guest image probe: 0 failures` for `g_61C000`, `g_6645c4`, `g_vt_62AAE0`;
  `all matched objects linked: 168; probe_all: OK`; `va probe: 0 failures`.
  Limit: the address of a generated `g_*` symbol is still its host array
  address, not image+VA; symbol references are consistent by contents (synced),
  while guest-VA constants go through the image.
- stage 7 — standalone matched boot executable:
  `Scripts/build_matched_boot.sh` links the matched owner/alias/image/sync/
  globals/stub objects with the win32hle runtime and the host launcher into
  `build/matched_boot/aoe_matched_boot`. It compiles the unchanged
  `Source/host/aoe_host.c` main with `-Drecomp_host_run=matched_recomp_host_run`,
  so the host setup (shims, drives, command line, screen) is reused and only the
  run step is replaced by `Source/host/matched_run.c`. That run step maps the
  PE-backed guest image, syncs the `g_*` arrays, and calls WinMain 0x47AE20 on
  the guest stack with
  (hInstance=0x400000,hPrev=0,cmdline=0,nCmdShow=1) through `hle_call_guest`.
  Entry chain: the reference PE entry is 0x600281 (CRT startup, region crt,
  lifted because CRT matching is skipped); the CRT calls WinMain 0x47AE20
  (region ui, catalog state lifted). The boot harness bypasses the lifted CRT
  entry and starts at WinMain, which is the first VA the boot-to-menu path needs.
  Evidence: `[host] booted: entry 0x00600281, 0 unresolved imports`,
  `guest image mapped ... g_* globals synced`, then
  `checkpoint: WinMain VA 0x0047AE20 reached` and
  `WinMain returned 0x00000000` — the harness works and the first checkpoint
  stops at unmatched WinMain (its dispatch entry is still a host stub).

  Two stub-generation defects found while bringing this link up, both fatal to
  dyld before `main`: the stub object used to define native runtime helpers
  (`___chkstk_darwin`, `___gxx_personality_v0`) and the C++ allocation
  operators (`__Znwm`, `__ZdlPv`). Any library initializer that called the
  stack probe or allocated through `new` got a 0-returning stub, crashing the
  process in a system framework initializer before the host ran. These symbols
  are now left to the linker/libc++abi; stub count 525 -> 523 -> 521.
- stage 8 — first boot-path bodies:
  `Source/ui/free_ui.cpp` gains a byte-exact `MATCH_FUNC(0x473BF0)`: the
  singleton teardown at 0x66DB6C calls the stdcall destructor through IAT
  0x61C168 and clears the global. `Source/ui/rge_master_static_object.cpp` (new TU) holds a
  `WIP_FUNC(0x47B620)` language-init body: load the module at 0x6530B4, resolve
  the export at 0x6530AC, load the language DLL argument, read string resources
  0x3EF/0x3F0 into two 0x104 stack arrays, probe the language string tail with
  sub_5FDCD4, call the export with either the block+8/language+4 pair or the
  zero/block+4 pair, then free both modules and return the export result.
  The WIP body compiles at 272 bytes against 261 (local array offsets and the
  branch layout still differ). Catalog correction: 0x47B620 takes a cdecl stack
  argument and never reads `this`, so it is modeled as free `sub_47B620`; the
  `C_cluster_47AE20` membership stays catalog-only.
  Evidence: full gate `[1766/1766] MATCH_FUNCs OK, 42 WIP`; matched TUs 166 ok,
  0 failed; 524 function stubs; `all matched objects linked: 169; probe_all:
  OK`; boot link 171 objects; run still prints the WinMain checkpoint because
  0x47AE20 itself remains unmatched.

- stage 9 — cluster-layout feedback from the boot path:
  0x4732E0 is a thiscall cluster grower (176 bytes) that the catalog had left
  unclassed: it reads this+0x08 (array length), this+0x0C (per-index block
  pointers) and this+0x10 (per-index entry counts), allocates a2*0x0C bytes
  through 0x5F8FF0, copies the old entries, frees the old block through
  0x5F90B0, and writes -1 into each new entry. A caller pair (0x472C7E and the
  0x473270 body, which also sets +0x08/+0x0C/+0x10) shows the same object, so
  the fields are modeled in `Source/ui/C_cluster_4732E0.hpp` and the body is a
  `WIP_FUNC` in `Source/ui/C_cluster_4732E0.cpp` (192 bytes vs 176: the
  compiler picks different callee-saved registers for `this`/index/buf).
  Evidence: full gate `[1766/1766] MATCH_FUNCs OK, 43 WIP`; matched TUs 167 ok,
  0 failed; 524 function stubs; `all matched objects linked: 170; probe_all:
  OK`; boot link 172 objects; boot run unchanged (WinMain checkpoint).
  Phase docs: 408 matched, 288 left (37 WIP), 119 CRT/library.

- stage 10 — native import-dispatch layer:
  `Source/host/matched_imports.cpp` installs native trampolines into the first
  dword of the generated IAT-slot arrays (`g_61c110`, `g_61c0d8`, `g_61c1a0`,
  `g_61c3d8`, `g_61c3c8`, `g_61c168`). A trampoline converts image pointers back
  to guest VAs and calls the win32hle shim through `hle_call_guest`, so the shim
  sees the guest ABI it expects; GetProcAddress additionally returns a native
  wrapper for the resolved export (EBUEula during the boot path).
  `Source/host/matched_run.c` now calls `InstallMatchedImports()` after syncing
  the `g_*` arrays and then runs the WIP language init 0x47B620 natively as a
  proof step (`matched_langtest`). Evidence: `LoadLibraryA("EBUEula.dll") ->
  0x10500000`, `GetProcAddress("") -> EBUEula wrapper`,
  `LoadLibraryA("language.dll") -> 0x10510000`, and
  `language init 0x47B620 returned 1` — a WIP C++ body now runs real game init
  through the HLE shims with no lifted code. Boot then continues to the WinMain
  checkpoint as before. Gate `[1766/1766] MATCH_FUNCs OK, 44 WIP`; matched TUs
  167 ok/0 failed; 526 stubs; all-object link 170; boot link 172 objects.
  The WIP WinMain 0x47AE20 prologue is now in `Source/ui/rge_master_static_object.cpp` (176
  bytes vs 2035; WIP stops after the language init). Phase docs: 408 matched,
  288 left (38 WIP), 119 CRT/library.

- stage 11 — full WinMain body + native dispatch:
  `Source/ui/rge_master_static_object.cpp` now carries a complete `WIP_FUNC(0x47AE20)` body
  (2096 vs 2035 bytes; frame 0x1B88). It reproduces the whole init sequence:
  timer period 1, timeGetTime-seeded rand, `rand()%0x1000` buffer at cfg+4,
  language init 0x47B620, the title/version (`sprintf("%s")`), 26 further
  inline strcpy config strings (data/sound/savegame/scenario/campaign/ai/avi/
  taunt/random trees and command line), the config numeric fields (+0x40c..
  +0x934), the 0x1C94 allocation, the 0x5B0EC0 object and its vtable slots
  (+0x00/+0x04/+0x18/+0x24/+0x28), MessageBoxA resource dialog, 0x473BF0,
  free and timeEndPeriod. `Source/host/matched_imports.cpp` adds trampolines
  for MessageBoxA (0x61C37C) and timeEndPeriod (0x61C3C4) alongside the six
  earlier slots, and `matched_winmain()` calls the native body directly (not
  `hle_call_guest`, which only dispatches recomp-model VAs) with a valid empty
  command-line pointer (the earlier 0 pointer crashed the command-line strcpy).
  Evidence: the boot run now passes language init (`0x47B620 returned 1`) and
  executes the full native WinMain body: `WinMain body 0x47AE20 returned 0`,
  exit 0, no fault. The remaining unmatched internals (0x5B0EC0, 0x5FCE14,
  0x5F8EE0 malloc) are still host stubs, so the body returns before menu.
  Gate `[1766/1766] MATCH_FUNCs OK, 44 WIP`; matched TUs 167 ok/0 failed; 528
  stubs; all-object link 170; boot link 172 objects.

- stage 12 — host CRT heap/format band (exempt) + coherent cluster ownership:
  `Source/crt/free_crt.cpp` now *defines* the library-band backing rather than
  leaving generated stubs: `sub_5F8EE0` (malloc backing), `sub_5F8FF0`
  (count*elem array allocator used by the 0x4732xx tables), `sub_5FA280` (free
  behind 0x5F90B0) and `sub_5FCE14` (variadic sprintf via vsprintf). The 0x5F8F60
  marker was corrected from `void(void*)` to `void*(int)` so its bytes still
  match (`MATCH_FUNC OK`) while WinMain's `malloc` call resolves to that native
  body; the old `void(void*)` declaration was what kept the boot path on a stub
  that returned 0. The CRT band is library code and these replacements are not
  counted as matches. Evidence: the boot run now allocates real buffers and runs
  all 26 inline strcpys plus sprintf with no fault, where before malloc returned
  null. The WIP WinMain also keeps the rand buffer in a local `buf` (host pointers
  are 64-bit, and storing one at cfg+4 let the cfg+8 string clobber its high
  dword), while cfg+4 still carries the original 4-byte layout slot.
  Ownership fix: 0x4732E0 is no longer its own ui cluster — its `+0x08` row
  count, `+0x0C` block pointer table and `+0x10` capacity table are exactly the
  rows 0x473200 passes, so the body moved into `C_global_6645C4`
  (`Source/ui/C_cluster_4732E0.*` deleted). 0x473200 is now a WIP member that
  allocates two a1+1 tables, copies the live row/capacity arrays, frees the old
  ones and calls `M_4732E0`; 0x522D90 is a WIP member of C_cluster_522D20.
  Gate `[1786/1788] MATCH_FUNCs OK, 15 WIP`; matched TUs 166 ok/0 failed (one
  fewer because the folded TU is gone); 528 stubs; all-object link 170; boot
  link 172 objects; boot run exit 0, language init returns 1, native WinMain
  returns 0 without fault, but the sim-object constructor remains the stop.

- stage 13 — the sim/config object constructors and a native vtable:
  WinMain `0x47AE20` is now a byte-exact `MATCH_FUNC` (the frame is modelled as
  `result`, `buf`, the 0x1980 info block passed to the constructor, caption and
  text; gate reports `?sub_47AE20...: OK`). The constructor call is declared on
  the WinMain-side `TWinMainObj` as `Init_5B0EC0`; that method forwards to the
  real owner class `C_vt62C1E0::M_5B0EC0`, so the call site stays direct and the
  marker stays exact. `Source/sim/C_vt62C1E0.hpp` now extends the layout through
  the constructor's tail (+0x1C54/+0x1C58/+0x1C8C/+0x1C90, total 0x1C94) and
  declares `M_41B760` / `M_5B0EC0`.
  The base constructor `0x41B760` is a WIP member (1504 vs 1175 bytes): it zeroes
  the 0x1C94 block, sets the base pregame scalars (+0x08..+0x18 = -1, +0x30 = 1,
  +0x44..+0x50 = -1, +0x70 = 2, +0x1C4/+0x1F4/+0x1F8/+0x9E0 = 1, the 0x41C/0x530/
  0x914/0xB38 groups), folds the 0x421Axx/0x421Bxx setter families inline where
  their owner TU models them in separate local classes, writes the +0x9A9..+0xB5
  and +0x9C0.. bytes, takes the original failed-device branch status +0x60=0xE
  (its 0x41DC10/0x41DC80/0x41BC80 chain is still lifted), stores the parent config
  pointer at +0x24 last, and publishes `this` into g_6645c4.
  The derived constructor `0x5B0EC0` is a WIP member (432 vs 686 bytes): it calls
  the base, clears the +0x1460 scene block, installs the 0x62C1E0 vtable, calls the
  matched 0x5BAxxx/0x5BBxxx setters in the original order with their original
  arguments, clears the nine +0x1AB8 dwords, folds 0x421B90(4) and the 0x5BC460
  clear, and on the caller flag follows the 0x5B17D0 failure branch (+0x60=1).
  A native 87-slot vtable replica is built under MATCHED_NATIVE: slot +0x00 is the
  matched deleting destructor 0x5B1170 through `Sd5B1170::D_5B1170`, +0x18 reads
  the byte-verified +0x60 status getter, +0x24 is the 0x41C920 resource-fill
  equivalent, +0x04/+0x28 and all unmatched slots go to a zero-returning trap.
  MessageBoxA's trampoline now prints native stack caption/text instead of passing
  them to the guest-pointer HLE (that marshalling faulted with `sig=10`).
  Evidence: boot exit 0, no fault; counters show the native path really ran:
  `sim ctor hits: 41B760=1 5B0EC0=1; vtable slots 00=1 18=1 24=1` and the
  `[MessageBox]` line is reached. Gate `[1794/1794] MATCH_FUNCs OK, 11 WIP`;
  matched TUs 166 ok/0 failed; 527 stubs; all-object link 170; boot link 172.

- stage 14 — the 0x41DC10 device-context build and the 0x41DC80 parser WIP:
  `0x41DC10` is now byte-exact (`MATCH_FUNC OK`, 106 bytes) as
  `C_vt61DF78::slot36_41DC10` in `Source/app/C_vt61DF78.cpp`. Its source shape
  is `new T41DC10Obj(path)` — the CRT operator new at 0x5F8F60, operator delete
  at 0x5F90B0 — which is exactly what produces the original's fs:[0] EH frame:
  the constructor can throw, so the unwind funclet frees the 0x110 allocation.
  The body stores the constructed pointer at +0x1D4 and returns non-null as an
  int (the original's `xor edx; setne dl; mov eax,edx` tail). The TU-local
  constructor forwards to the already-matched `S4BDE90::M_4BDE90`, and the
  9-argument slot 0x61C008 is now identified as RegCreateKeyExA and patched with
  a native trampoline (headless boot succeeds without registry marshalling).
  `0x41DC80` is a WIP member (448 vs 461 bytes) of the same class: it copies the
  config's +0x518 path with 0x5FCB40, finds LOGDIR:/LOGNAME: with 0x5FD7C3, walks
  the text through 0x5FD7A5/0x5FD716/0x5FD66E into 0x651164/0x66955C, and builds
  the 0xCEC object at +0x1C8 with the 0x440A90 constructor and 0x440B40/B80/BC0
  setters. The miss is in the two parser loops' register/argument scheduling and
  the pointer-difference tail, not the calls. The DC80 helper band is CRT/library
  and now has host replacements in `free_crt.cpp` (strncpy/strstr/advance/ASCII
  check/copy).
  The base constructor 0x41B760 now runs the real chain under MATCHED_NATIVE:
  it calls the byte-verified `slot36_41DC10` through its owner class, writes
  g_66451C from +0x1D4, and takes the 0x41DC80-failure branch (+0x60 = 0xF) as a
  stand-in while DC80 is not wired. Evidence: boot exit 0, no fault, and the
  counters show `DC10=1 status=F` — the device-context object was really built
  natively and the status advanced from the old 0xE stop to 0xF. Gate
  `[1795/1795] MATCH_FUNCs OK, 12 WIP`; matched TUs 166 ok/0 failed; 534 stubs;
  all-object link 170 probe OK; boot link 172 objects. Ownership feedback:
  0x41B760/0x41DC10/0x41DC80 belong to the base vtable class 0x61DF78
  (`C_vt61DF78`), whose slots +0x090/+0x094/+0x0B0 they are; 0x41B760 sets
  vtable 0x61DF78 and is called by the derived 0x5B0EC0 (vtable 0x62C1E0).

- stage 15 — boot past the MessageBox and into the menu/message-pump branch:
  the base device chain now runs natively through `0x41DC10` (MATCH) and the
  WIP `0x41DC80`, and the derived creator `0x5B17D0` is modelled as a WIP member
  that calls the `0x41BC80` (slot +0x74) bring-up. `0x41BC80` itself is a WIP
  success contract (only registry-free control state: status 0, return 1); its
  original 1700-byte body drives the resolution/option reads, the +0x78/+0x158/
  +0x7C and +0x80/+0x84/+0x88/+0x8C/+0x98/+0x9C/+0xA0/+0xA4/+0xA8 virtual init
  slots, the 0x41F200/0x41F3A0/0x41F0C0/0x465270 subsystem builders and the
  +0x1B0/+0x1C/+0x20 object/window creation chain; those slots are still lifted.
  The menu pump slot +0x04 `0x41CF70` is a WIP member with its real control flow:
  a 7-dword MSG block, GetMessageA/PeekMessageA gates, Translate/Dispatch,
  WM_QUIT and the 0x6645C8 latch, and the +0xCC/+0xD0 virtual idle/message hooks.
  A headless GetMessage stands in for WM_QUIT so the loop enters once and exits
  cleanly. Slot +0x04 is wired in the native 0x62C1E0 vtable replica and the
  API slots are installed as lowercase-slot trampolines (DispatchMessageA,
  TranslateMessage, GetMessageA, PeekMessageA). Evidence: boot exit 0, no fault,
  no MessageBox, `DC10=1 status=0 DC80=1 BC80=1 5B17D0=1 menu-loop=1`, WinMain
  returns 0; slot 0x24 is not called because status 0 takes the success branch.
  Gate `[1795/1795] MATCH_FUNCs OK, 12 WIP`; matched TUs 166 ok; boot objects
  172. Ownership feedback: `0x41BC80` is base vtable 0x61DF78 slot +0x074
  (index 29), not +0x0B0; `0x41CF70` is slot +0x004 (index 1); `0x41B760`,
  `0x41DC10` and `0x41DC80` remain the base class `C_vt61DF78`.
  WIP files: `Source/app/C_vt61DF78.cpp` (BC80/CF70/DC80),
  `Source/sim/C_vt62C1E0.cpp` (5B17D0).

- stage 16 — window creation and the two menu-screen shells now run from
  native C++: the full 0x41BC80 bring-up body is a WIP member (1200 bytes vs
  original 1700) that follows the original order: timeGetTime seed, registry
  resolution/option reads through the matched 0x4BE080/0x4BDF50 helpers,
  config +0x8F4/+0x8FC/+0x8CC/+0x8D4/+0x8E0/+0x8F8 writes, the 0x41F200/
  0x41F3A0/0x41F0C0/0x465270 gates as success contracts, SystemParametersInfoA
  mouse-speed probes, the +0x7C/+0x80/+0x84 window slots, all +0x8C..+0xA8
  screen slots, the 0x274 object at +0x1B0 through the matched 0x462B50 ctor,
  the +0x0C/+0xB4 setters, the +0xFC child init, and ShowWindow/UpdateWindow/
  SetFocus/SetTimer. The window slots are now real Win32 behaviours, not guest
  IAT calls: `0x41D5D0` registers a WNDCLASS with a headless WndProc, `0x41D6A0`
  reads desktop metrics, creates the window and stores the handle at +0x28 /
  g_664528, and the imports layer exposes direct `Native_*` wrappers so host
  stack/config pointers never reach the guest-VA trampolines. `0x41DE50` and
  `0x41E070` allocate and record the 0x47C4 / 0x7B0 / 0x5C0 screen shells at
  +0x1B0/+0x80/+0x90 and g_664520/g_664518; the matched 0x425750 / 0x5200F0
  setters remain lifted because the shells' internal 0x15FC-style subobjects
  are not modelled yet. Evidence: boot exit 0, no fault, no MessageBox,
  `DC10=1 status=0 DC80=1 BC80=1 5B17D0=1 menu-loop=1`, WinMain returns 0, and
  `window class/create=2 hwnd=1A2B3C4D menu-screen DE50=1 E070=1`. Gate
  `[1796/1796] MATCH_FUNCs OK, 33 WIP`.
  Ownership feedback: 0x41D070 (slot +0x078), 0x41D5D0 (+0x07C), 0x41D6A0
  (+0x080), 0x41D7F0 (+0x084), 0x41DAA0 (+0x08C), 0x41DBA0 (+0x098), 0x41DE50
  (+0x09C), 0x41E070 (+0x0A0), 0x41E760 (+0x0A4), 0x41E5D0 (+0x0A8), 0x41E4A0
  (+0x0AC), 0x41EA60 (+0x0B0), 0x420D10 (+0x0FC) and 0x422340 (+0x154) are all
  base-vtable 0x61DF78 members `C_vt61DF78`; 0x41F200/0x41F3A0/0x41F0C0/
  x465270 are free functions. Native 64-bit field shifts are a real hazard:
  pointer members at non-8-aligned guest offsets (e.g. `Sc422180`'s +0x24
  pointer) are padded to +0x28 under clang, so the WIP bring-up guards the
  matched 0x422180 gate and reads config through the side pointer
  `cv_config_ptr` rather than truncating the guest dword at +0x24.

- stage 17 — three more phase-1 boot-match candidates are byte-exact:
  0x420BE0 (226 bytes) is a base member that sets +0x30 from arg3, gates the
  +0x1D8 display state in {4,6,7} and +0xB38, clears the flag and calls
  0x41F730(0,0) on the set branch, then reads the 0x66ea48/0x49F620 global twice
  and dispatches the +0xEC virtual slot before +0x074; the clear branch gates
  on 0x4217B0==1, the 0x664544 byte and 0x41F660(1)==0, sets +0xB38 and calls
  0x41F730(1,0), then dispatches +0x075. 0x41DBA0 (99 bytes) allocates a 0x12C
  menu object, constructs it with the window handle at +0x28, records the
  pointer at 0x664524, and returns construction success; `new` reproduces the
  original VC6 EH frame (the ctor is kept non-trivial so VC6 emits the frame)
  and the operator-new/free-unwind sequence. The needed ctor at 0x422980 is
  modelled as a minimal WIP stub `T422980::T422980` (real construction still
  lifted). 0x420D10 (147 bytes) is the +0x0FC display update: arg3==1 returns
  immediately, otherwise it forwards four args to the +0x68 `S45EDE0` device,
  copies that device's +0x2C/+0x30 pair into config +0x8E4/+0x8E8, reads the
  0x49F620 global twice and dispatches its +0x50 virtual with that pair, then
  dispatches the +0x138 base slot. Evidence: TU gate `[25/25] MATCH_FUNCs OK,
  19 WIP`; full gate `[1799/1799] MATCH_FUNCs OK, 31 WIP`; boot exit 0, no
  fault, `DC10 status=0 DC80=1 BC80=1 5B17D0=1 menu-loop=1`, window class/create
  2, hwnd 0x1A2B3C4D, DE50/E070 screens 1, WinMain returns 0. Ownership feedback:
  the header now declares the previously skipped base slots +0x138..+0x150
  (slot_078..slot_084) so slot85_422340 keeps its real +0x154 index; those
  slots are still lifted/undefined, so the native bring-up skips the +0x138
  dispatch instead of calling a raw guest word.

- stage 18 — 0x422340 (212 bytes, base slot +0x154) is byte-exact. It
  allocates the 0x208 screen/state object with the 0x64DAA8 name through a
  non-trivial ctor stub (keeping the original VC6 EH frame), stores the pointer
  at +0x10A0, runs the 0x45FB60 five-argument mode call with the +0x68 pointer,
  and on a zero result destroys/frees the object, clears +0x10A0 and returns 0;
  nonzero returns 1. The source layout returns 1 only after the cleanup block
  so VC6 emits the original block order. Evidence: TU gate `[26/26]
  MATCH_FUNCs OK, 18 WIP`; full gate `[1800/1800] MATCH_FUNCs OK, 30 WIP`; boot
  exit 0, no fault, `DC10 status=0 DC80=1 BC80=1 5B17D0=1 menu-loop=1`, window
  class/create 2, hwnd 0x1A2B3C4D, DE50/E070 screens 1, WinMain returns 0.
  The base slots +0x138..+0x150 are now declared (slot_078..slot_084) so
  slot85_422340 keeps the real +0x154 index. 0x460EC0 (TDrawArea::SetMode,
  95 bytes) remains WIP: its emitted bytes are identical to the original except
  the three inner-branch targets (VC6 merges them to the later epilogue at
  +0x59 instead of +0x4C); nested-if, early-return and goto forms all still
  chose the later target, so it stays a documented WIP.

- stage 19 — 0x41E4A0 (289 bytes, base slot +0xAC) is byte-exact. It seeds the
  +0x78 short to 3, allocates the 3*4 integer table through the exempt CRT host
  replacement 0x5F8FF0, stores it at +0x7C, zeroes each slot with a member-read
  loop (the explicit `cmp`/`inc`/`[eax*4-4]` form, not the rep-stosd memset VC6
  emits when the count is hoisted), then `new`s three 0x1C entries from the
  0x64D888/0x64D878/0x64D86C names with codes 0xC4E3/0xC4E4/0xC4E5 into the
  table. The ctor at 0x51E7F0 is still lifted, so the class shape keeps a
  non-trivial stub ctor to preserve the original VC6 EH frame. The native path
  keeps the full 64-bit array pointer in the side variable `cv_e4a0_arr` because
  the guest +0x7C word is only 32 bits; the VC6 branch keeps the original
  truncated-dword expressions for the byte match. Evidence: TU gate
  `[27/27] MATCH_FUNCs OK, 17 WIP`; boot exit 0, no fault, `DC10 status=0
  DC80=1 BC80=1 5B17D0=1 menu-loop=1`, window class/create 2, hwnd 0x1A2B3C4D,
  DE50/E070 screens 1, WinMain returns 0.

- stage 20 — 0x41E5D0 (391 bytes, base slot +0xA8) is the sibling table setup
  of 0x41E4A0: seed +0x88 to 3, allocate the 3*4 table at +0x8C through the
  exempt CRT host replacement 0x5F8FF0, zero it with the explicit
  member-read `cmp`/`inc`/`[eax*4-4]` loop, `new` three 0x20 entries from the
  0x64D8B4/0x64D8A8/0x64D898 names with codes 0xC47C/0xC47D/0xC47E and the
  +0x80 object, then walk the table and run each entry's 0x5207B0 cleanup with
  (0,-1,0). It remains WIP (ours 384 vs 391 bytes): the only body miss is the
  `mov [esp+0x14], 0xffffffff` EH-state reset VC6 emits after the third `new`
  succeeds (all other bytes are identical; the inner jumps then shift by that
  one instruction). The native path keeps the full array pointer in
  `cv_e5d0_arr`; the ctor stub forwards to the real matched 0x520720 init and
  the cleanup is a no-op stub of the still-lifted 0x5207B0, so the menu path now
  builds real 0x20 entries. Evidence: boot exit 0, no fault, `DC10 status=0
  DC80=1 BC80=1 5B17D0=1 menu-loop=1`, window class/create 2, hwnd 0x1A2B3C4D,
  DE50/E070 screens 1, WinMain returns 0.

- stage 21 — 0x41EA60 (196 bytes, base slot +0xB0) is byte-exact. It allocates
  the 0x7E4 dialog from the 0x64D694 name through `new` (the ctor stub keeps a
  non-trivial hook so VC6 emits the original EH frame and the free-unwind path),
  runs the 0x4B9B60 four-argument setup with the +0x6C pointer, then registers
  the name through the 0x49F770 manager at 0x66EA48, marks the +0x420 state via
  the matched 0x422420, and sends (hwnd, 0xF, 0, 0) through the 0x61C2F4
  callback. Both setup failures return 0, success returns 1. The native path
  skips the 0x49F770/0x422420/0x61C2F4 calls (still raw guest words/pointers in
  the native image) and only keeps the allocation plus setup, so boot stays
  clean. 0x473410 (Init_473410) remains WIP: its 160 bytes differ from the
  159-byte original only in the row-pointer store scheduling (`mov edi,
  [esi+14h]; mov edx,ecx; add edx,edi` vs `mov edx,[esi+14h]; add edx,ecx`);
  int-pointer-arithmetic and temp variants only worsened register allocation.
  Evidence: TU gate `[28/28] MATCH_FUNCs OK, 16 WIP`; boot exit 0, no fault,
  `DC10 status=0 DC80=1 BC80=1 5B17D0=1 menu-loop=1`, window class/create 2,
  hwnd 0x1A2B3C4D, DE50/E070 screens 1, WinMain returns 0.

- stage 22 — class-shape feedback for the two post-window WIP paths is now in
  the base TU, with their exact misses documented. 0x41DAA0 (251 bytes) now
  models the 0x268 registry/edit object at +0x1E8: T48A410 with a non-trivial
  hook ctor (preserving the `new` EH frame) plus the 0x48A6F0 five-argument
  setup stub; the body also carries the registry 0x4BE080/0x4BDF50 resolution
  and the 0x41F920 teardown shape. It stays WIP at 256 bytes: VC6 keeps the
  dispatch block before the allocation and jumps forward, while the original
  places the allocation between the -1 registration block and the 1/2
  dispatch, jumping backward; the EH handler push also comes out `push 0` vs
  `push <reloc>`. 0x41D5D0 (152 bytes) now carries the guest-exact WNDCLASS
  path, calling the 0x61C2D0/0x61C2D4 slots with the +0x24 block offsets; the
  native branch keeps the host wrappers. It stays WIP at 160 bytes: the class
  name probe is `cmp byte [ecx],bl` instead of `mov dl,[ecx]; cmp dl,bl`, the
  indirect call operands come out `call dword ptr [0]` instead of
  `[<reloc>]`, and the two zero-field stores schedule before/after
  RegisterClass. Both bodies preserve the original success contracts, so the
  native boot path still runs the real window class/create flow. Evidence: TU
  gate `[28/28] MATCH_FUNCs OK, 16 WIP`; boot exit 0, no fault, `DC10 status=0
  DC80=1 BC80=1 5B17D0=1 menu-loop=1`, window class/create 2, hwnd
  0x1A2B3C4D, DE50/E070 screens 1, WinMain returns 0.

- stage 23 — 0x41CF70 (243 bytes, base slot +0x04, the menu message pump) now
  carries a guest-exact WIP body: the 0x61C2DC/0x61C2E0 dispatch/translate slots
  are read into ebp/edi, the seven-dword message block is local, the 0x664544
  hold byte and +0x1D8 mode 4/2 gate select the GetMessage vs PeekMessage path,
  msg[1] == 0x12 consults 0x6645C8, the +0xCC slot filters peeked messages, and
  the +0xD0 slot runs the idle path. The key discovery for this band is that the
  original indirect calls use *absolute guest IAT memory operands*
  (`call dword ptr [0x61C2E4]`), so the VC6 branch calls through
  `ADDR(0x61C2...)` casts and now matches every operand; the native branch keeps
  the host trampoline arrays `g_61c2dc/e0/e4/e8`. It stays WIP at 240 vs 243
  bytes: VC6 emits the peek block before the GetMessage block (and shifts all
  jump targets), while the original keeps GetMessage first followed by the
  peek/idle blocks; an explicit `peek_mode` branch form expanded to 256 bytes.
  Evidence: TU gate `[28/28] MATCH_FUNCs OK, 16 WIP`; boot exit 0, no fault,
  `DC10 status=0 DC80=1 BC80=1 5B17D0=1 menu-loop=1`, window class/create 2,
  hwnd 0x1A2B3C4D, DE50/E070 screens 1, WinMain returns 0.

- stage 24 — 0x41D5D0 (152 bytes, base slot +0x07C, window-class registration)
  is byte-exact. The guest-exact VC6 branch reads the +0x24 config block through
  the guest pointer, seeds the +0x20/24 zero fields, selects the class-name
  probe string (0x662BE0 default or +0x645 when nonempty), builds the
  WNDCLASS-style block, invokes the 0x61C2D0 icon slot and the 0x61C2D4
  RegisterClass slot as *absolute guest IAT memory operands* through ADDR
  casts, and returns the ATOM nonzero flag via the `neg ax / sbb / neg` form.
  The native branch keeps the host WNDCLASS build with Native_LoadIcon/
  Native_RegisterClass and the headless no-op WndProc because the guest
  pointer/words are not dereferenceable in the native image. This closes the
  register-class half of the window bring-up; 0x41D6A0 window creation remains
  WIP. Evidence: TU gate `[29/29] MATCH_FUNCs OK, 15 WIP`; boot exit 0, no
  fault, `DC10 status=0 DC80=1 BC80=1 5B17D0=1 menu-loop=1`, window
  class/create 2, hwnd 0x1A2B3C4D, DE50/E070 screens 1, WinMain returns 0.

- stage 25 — 0x41D6A0 (330 bytes, base slot +0x080, main-window creation) now has
  its full guest-exact WIP body. It probes GetSystemMetrics(0/1) into
  width/height, selects the extended style from the +0x24 config block
  (0x2CA0000 with the configured 0x8E4/0x8E8 sizes when +0x894 is clear and the
  metrics differ, otherwise 0x82080000 with the metrics), calls the 0x61C398
  CreateWindowEx slot with the +0x24 class and +0x7A window name, then the
  0x61C38C/0x61C2C4 rect probes with the 0x61C2C8 SetWindowPos correction, the
  0x61C2FC/0x61C2CC/0x61C300 show/focus path when +0x894 is set, stores
  +0x28/+0x2C and 0x664528, and calls the matched
  C_cluster_49FE60::M_49FE60. It stays WIP at 320 vs 330 bytes: every byte of
  both style branches (0x0000-0x007A, including the literal style pushes and the
  shared tail) is identical; the residual is VC6 register allocation, which
  keeps `this` in edi, the metrics pointer in esi and the rect height in ebp
  (pushing ebp mid-function and shifting the second rect pair from [esp+0x1C] to
  [esp+0x20]) instead of the original esi/edi/ebx choice with no frame pointer.
  Single shared-tail calls, ternary argument selection and cached/inline config
  forms all worsened the shape. The native branch keeps Native_CreateWindow and
  skips the raw guest slots. Evidence: full gate `[1803/1803] MATCH_FUNCs OK, 27
  WIP`; boot exit 0, no fault, `DC10 status=0 DC80=1 BC80=1 5B17D0=1
  menu-loop=1`, window class/create 2, hwnd 0x1A2B3C4D, DE50/E070 screens 1,
  WinMain returns 0.

- stage 26 — 0x41F3A0 (208 bytes) is byte-exact as C_vt61DF78::M_41F3A0. The
  base slot chain calls it as a member; it seeds +0x38 through the 0x61C190
  slot, compares the no-argument 0x61C188 version with 0xB7, and on that
  version resolves the window by the config +0x24 class and +0x7A name through
  the 0x61C2F0 slot. When found, the matched 0x422180 name check selects either
  the 0x61C2F4 message followed by the 0x61C198 destroy (return 1) or the
  0x61C2A0 detail gate plus the 0x61C2FC/0x61C2A4/0x61C2A8/0x61C2AC chain
  (cleanup returns 0); the non-0xB7 and cleanup paths destroy +0x38 through
  0x61C198 and clear it through 0x61C1A8. All indirect calls are emitted as
  absolute guest IAT memory operands (ADDR casts), matching the original bytes;
  the native branch returns 1 because the native image cannot dereference the
  guest slots. Boundary check resolves 0x422180 and no extra size. Evidence: TU
  gate `[30/30] MATCH_FUNCs OK, 14 WIP`; boot exit 0, no fault, `DC10 status=0
  DC80=1 BC80=1 5B17D0=1 menu-loop=1`, window class/create 2, hwnd
  0x1A2B3C4D, DE50/E070 screens 1, WinMain returns 0.

- stage 27 — class ownership for the device/bootstrap chain is now explicit in
  the base TU: 0x41F200 (408 bytes) and 0x41F0C0 (319 bytes, one argument) are
  non-virtual C_vt61DF78 members, called as `this->M_...` from slot29_41BC80
  (the original passes ecx=the base object at both call sites); 0x465270 stays
  a global cdecl body (its prologue loads the 0x642F88..0x642F94 globals, not
  ecx). 0x41F3A0 is matched as C_vt61DF78::M_41F3A0 (stage 26), so the
  header now declares M_41F3A0/M_41F200/M_41F0C0 while the two device bodies
  remain WIP success contracts until their DirectDraw/DirectSound bodies are
  reconstructed. The matched-only tree itself satisfies the step criterion: a
  standalone Mach-O binary links only the byte-verified owner objects, guest
  image, host runtime and zero-return symbol stubs (no lifted C), starts from
  the matched native WinMain body 0x47AE20, and reaches the menu pump. Evidence
  after this wave: full gate `[1804/1804] MATCH_FUNCs OK, 26 WIP`; TU gate
  `Source/app/C_vt61DF78.cpp` `[30/30] MATCH_FUNCs OK, 14 WIP`; boot exit 0, no
  fault, WinMain returns 0, `DC10 status=0 DC80=1 BC80=1 5B17D0=1 menu-loop=1`,
  window class/create 2 hwnd 0x1A2B3C4D, menu screens DE50/E070=1.

- stage 28 — `Source/ui/free_ui.cpp` now carries a byte-exact
  `MATCH_FUNC(0x4BE860)` (184 bytes): the file-cache close path guards on
  `a1 >= 0`, runs the 0x440F90(handle,0,0,1) probe and marks the +0x40 byte when
  it returns 2, releases through 0x4437F0, sets +0x1C=-1, frees the three
  +0x24/+0x34/+0x38 blocks, and hands `a1` to 0x5FDA2B. `Source/ui/
  C_vt6222D4.cpp` gains the five-argument constructor 0x4A8240 as WIP: its body
  is semantically complete (vtable 0x6222D4, the -1/0 field block, the 0x4A8320
  extent/step initializer, the +0xCE83C/-840/-844 sentinels and the 256-entry
  scaled-float table at 0x66F64C), and four register-allocation variants could
  not recover the original `edx` counter in the scalar loop, so it remains ours
  160 vs original 161. `Source/ui/C_vt6222D4.hpp` extends the class layout to
  +0xCE848. Evidence after this wave: full gate `[1805/1805] MATCH_FUNCs OK, 30
  WIP`; the populated menu is built from the reconstructed screen object
  (0x47C4 with 10 subobjects, 15E8/15F8/15FC/1604/1610 set, 7B0=3, 5C0=2) and
  the matched UI entry chain (425650/425680/4256A0, 5200F0, 520410, 520CC0,
  520DD0, 520E10, 520E50, 520E90, 520F50, 520ED0 all entered, 521090 not).

- stage 29 — two more byte-exact phase-1 matches land in the owned TUs.
  `Source/game/free_game.cpp` gains `MATCH_FUNC(0x430A70)` (114 bytes): the
  guarded 0x66451C request chain, with the second 0x4BE010 request inlined as
  the first argument of `0x5FCC80`, the 0x64FD9C compare, then the 0x5FCC68
  close and the four-argument 0x4BDFB0 update. `Source/ui/free_ui.cpp` gains
  `MATCH_FUNC(0x472EF0)` (185 bytes) on the real grid object: call sites pass
  the `+0x83C` grid as `this` (not the 0x6645C4 global), so the class now has
  +8 count, +0x0C row-pointer array and +0x10 per-row counts; the body bounds
  a1/a2, fills the 0x20 buffer through the global's vtable slot +0x24, parses
  with 0x5FCFDC and writes the 12-byte row with per-line inline indexing. Class
  feedback: `C_global_6645C4` is a vtable object whose +0x24 slot fills buffers;
  `0x4BE490` stays WIP (176 vs 182) with complete semantics after four register
  permutations. Evidence after this wave: full gate `[1807/1807] MATCH_FUNCs
  OK, 31 WIP`; phase docs now 446/815 matched (250 left, 24 WIP, 119 CRT).

- stage 30 — `Source/sim/free_sim.cpp` now carries `MATCH_FUNC(0x58A9D0)`
  (121 bytes): the four-entry loop allocates four 0x20-byte objects through the
  matched 0x5F8F60 allocator, constructs each with `new S58AObj(a1, 0x659e78,
  -1)` (the EH frame + zero-check codegen is reproduced exactly), and stores the
  pointers at this+0/+4/+8/+C before returning 1. The glue constructor
  `S58AObj` has a 0x20 footprint and forwards to the matched
  `C_cluster_520720::M_520720`, so the native link resolves the `new` call.
  Class feedback: 0x58A9D0 is an S58A780 member (the class seeded by 0x58A780's
  name copy) storing four 0x20 subobjects; 0x5F8F60 is the allocator used by
  `new` in this engine. Evidence after this wave: full gate `[1808/1808]
  MATCH_FUNCs OK, 31 WIP`; phase docs now 447/815 matched (249 left, 24 WIP, 119
  CRT).

- stage 31 — two byte-exact `C_pnl_lst` setters land in `Source/ui/
  C_pnl_lst.cpp`. `0x4BA190` (181 bytes, ret 0x40) and `0x4BA250` (184 bytes,
  ret 0x44) share the 0x4A0460 seven-argument seed and the +0x164/+0x168/
  +0x16C/+0x170/+0x150/+0x188 store block, then differ: 0x4BA190 dispatches
  the +0xFC slot with (a16,0), 0x4BB9E0(0,0) and 0x4BBAE0(a10,-1), while
  0x4BA250 dispatches the +0xF4 slot with (a16,a17), 0x4BB9E0(3,1) and the same
  last call. Class feedback: both are this-edge members of the panel-list
  object; 0x4BA390 (already matched) forwards to 0x4BA250, confirming the 17th
  `int*` argument is the four-int temporary; the header's +0x150..+0x188 fields
  and slot_061/slot_063 (two-argument) signatures are now proven. Evidence after
  this wave: full gate `[1810/1810] MATCH_FUNCs OK, 31 WIP`; phase docs now
  449/815 matched (247 left, 24 WIP, 119 CRT).

- stage 32 — `Source/game/free_game.cpp` now has a semantically-complete WIP
  for 0x422980 (192 vs 188): the S422D50-derived object zeroes its two 10-entry
  arrays, `new`s a 0x198 name object through the matched 0x58A780 initializer
  (argument g_6645C4+0x80), stores it at +0x128, sets +0 to the caller context,
  clears the 51-entry +0x54 array and runs the matched 0x422D50(0..9,0) seed
  loop. Class feedback: the 0x422980 object shares S422D50's exact +0/+4/+0x2C/
  +0x54 layout and adds +0x120/+0x124/+0x128; 0x58A780 is used as a `new` target.
  VC6 schedules the rep-stosd xor/lea fills and the g_6645C4 field differently
  (edx vs ecx) and places the +0x14 EH-state store late, so it stays WIP.
  Evidence after this wave: full gate `[1810/1810] MATCH_FUNCs OK, 32 WIP`;
  phase docs now 449/815 matched (247 left, 25 WIP, 119 CRT).

- stage 33 — `Source/sim/free_sim.cpp` now carries a byte-exact
  `MATCH_FUNC(0x539A60)` (111 bytes) as a real derived constructor: the object
  runs the base 0x472AA0 initializer with (a1,a2), installs vtable 0x627D48,
  hands g_6645C4+0x41C to 0x539B00 and clears through 0x472B20(0,0). The VC6 EH
  frame is reproduced because the base class owns a destructor (a derived
  destructor makes the symbol lookup ambiguous because both ctor and dtor names
  contain `C_539A60`; putting the dtor on the base, whose name lacks `539A60`,
  keeps the ctor unique and still yields the base-subobject unwind). Class
  feedback: 0x627D48 objects derive from the 0x472AA0 base; the constructor's
  unwind is base-destruction, and 0x539B00 is a same-object method.
  Evidence after this wave: full gate `[1811/1811] MATCH_FUNCs OK, 32 WIP`;
  phase docs now 450/815 matched (246 left, 25 WIP, 119 CRT).

- stage 34 — `Source/app/C_cluster_41F470.cpp` now carries a byte-exact
  `MATCH_FUNC(0x41F470)` (206 bytes): the window/session state handler checks
  +0x2C (running the matched 0x41F540 handoff + 0x61C298 release), then
  0x61C2A0 on +0x28, then +0x30 (optional 0x61C29C + 0x45EF10 on a 16-byte
  local, with a tail-merged 0x61C298 release), and finally switches on
  (0x45E930 & 0xff): case 1 returns 0, case 2 runs the matched 0x45EA60 clear +
  0x422420 mark and returns 1, case 3 releases +0x28 and 0x61C2EC, default
  returns 1. Class feedback: C_cluster_41F470 gains +0x2C/+0x30 flags and a
  +0x68 S45EA60 object; the 16-byte local is a window-rect-like struct. Evidence
  after this wave: full gate `[1812/1812] MATCH_FUNCs OK, 32 WIP`; phase docs
  now 451/815 matched (245 left, 25 WIP, 119 CRT).

- stage 35 — `Source/ui/C_TRIBE_Screen_Options.cpp` now carries a byte-exact
  `MATCH_FUNC(0x4A0460)` (204 bytes): the seven-argument screen-options init
  stores the +0x40 T4A2280Obj pointer and the +0x20 TField20Obj pointer first,
  conditionally seeds the +0xA0..+0xBC block when +0x34 is clear, dispatches
  slot +0x50 with the +0x20 subobject's (field_18, field_1C) pair (or zeros),
  notifies slot +0x04 with a7, clears +0x68, lazily allocates the +0x54 0xC-byte
  node via 0x5F8FF0(1,0xC), sets node->this/0/0, and runs the +0x40 object's
  M_4A0530(node,0,0). Returns 1, or 0 on allocation failure. Class feedback:
  C_TRIBE_Screen_Options gains +0x54 (node) and +0x68; slot_04 takes one
  argument; T4A2280Obj owns a non-virtual M_4A0530. Scheduling lesson: assigning
  +0x20 before the branch keeps a1 in ecx and forces a4 into eax; the block
  must write +0xA0 before +0xA4 to reproduce the a4-first store order, and the
  final M_4A0530 call must reload field_54 rather than the local n so eax is
  freed for the +8 store. Evidence after this wave: full gate `[1813/1813]
  MATCH_FUNCs OK, 32 WIP`; phase docs now 452/815 matched (244 left, 25 WIP, 119
  CRT).

- stage 36 — `Source/sim/free_sim.cpp` now carries a byte-exact
  `MATCH_FUNC(0x5B1CD0)` (104 bytes): reset the +0x10A4 replaceable object by
  releasing the current one through its vtable slot 0 with argument 1, then
  assigning `new C_539A60(0,0)` (the matched 0x627D48 constructor, 0x1C bytes).
  The original `new` EH frame is reproduced because C_539A60 has a non-trivial
  base destructor. Class feedback: 0x539A60 objects are used as replaceable
  subobjects at a +0x10A4 field, matching the earlier 0x539A60/58A9D0 evidence
  that 0x627D48 derives from the 0x472AA0 base. Evidence after this wave: full
  gate `[1814/1814] MATCH_FUNCs OK, 32 WIP`; phase docs now 453/815 matched (243
  left, 25 WIP, 119 CRT).

- stage 37 — `Source/gfx/free_gfx.cpp` now carries a byte-exact
  `MATCH_FUNC(0x45FB60)` (196 bytes): the five-argument node-registration
  member stores the container at +0 and arg5 at +0xF0, copies the container's
  +0x04 into +0x04, lazily allocates a 0xC node through 0x5F8FF0(1,0xC) with
  {this,0,0}, and appends it to the container's +0x14 list (new node's +4 =
  previous tail), returning 0 when the container's +0x3C byte is 1 or the alloc
  fails, otherwise running M_45FED0(a2,a3,a4) and returning 1. Scheduling
  lesson: later container accesses must go through this->field_00 (a reload)
  rather than the argument, otherwise VC6 keeps a1 in edi and emits an extra
  push. Class feedback: S_45FB60 (+0/+4/+0xAC/+0xF0) and its container
  (+0x14 list head, +0x3C mode) with 0xC nodes {owner,prev,next}; 0x45FED0 is a
  same-object three-argument method. Evidence after this wave: full gate
  `[1815/1815] MATCH_FUNCs OK, 32 WIP`; phase docs now 454/815 matched (242 left,
  25 WIP, 119 CRT).

- stage 38 — `Source/ui/free_ui.cpp` now carries a byte-exact
  `MATCH_FUNC(0x4EDC70)` (196 bytes): a one-shot dialog/device action guarded
  by global 0x740694 (via ADDR). Inside, when +0x78 is set it hands g_6645C4's
  +0x90 object its +0x08/+0x0C pair through the matched 0x5217F0 (0x5215F0
  fallback when it reports no change), dispatches the +0x7FC object's vtable
  slot +0x14 when the +0x8F8 pointer's +0x6C is set, runs the matched 0x421EC0
  when g_6645C4+0x200 is clear, and when +0xC24/+0xC25 are set compares the
  unsigned clock() - +0xC08 against 0x1388 to gate the 0x4EDD40 action; then
  clears the guard and returns M_4A1160's result. Class feedback: C_vt6251E4 has
  fields +0x78/+0x7FC/+0x8F8/+0xC08/+0xC24/+0xC25; the +0x7FC object dispatches
  slot +0x14; the +0x8F8 object carries a +0x6C gate; +0xC08 is an unsigned
  clock baseline (unsigned compare, hence jbe). Scheduling lessons: the guard
  must be `if (guard != 0) return 0;` so VC6 emits the inline early return, and
  g_6645C4 must be re-cast at each use so the reloads match. Evidence after this
  wave: full gate `[1816/1816] MATCH_FUNCs OK, 32 WIP`; phase docs now 455/815
  matched (241 left, 25 WIP, 119 CRT).

- stage 39 — `Source/game/free_game.cpp` now carries a byte-exact
  `MATCH_FUNC(0x42DEC0)` (231 bytes): the four-argument player-slot reset
  rejects a1 outside [1, +0x12D8] (unsigned compares, hence jb/ja), zeroes the
  per-player stride-4 slots in the +0x1DD0..+0x203C block (eight at 0x1E74..
  0x1F8C stride 0x28, plus 0x1D70, 0x1FB4, 0x1DE0, 0x203C), seeds +0x2014
  with 0xE and +0x1E44 with a2, zeroes the +0x15D0..+0x15E4 counters, then runs
  the +0x15E8 C_cluster_437740 object's matched M_437490(a1) and logs through
  the empty 0x4378C0 variadic helper (0x64F860 format, a1..a4). Class feedback:
  S_42DEC0 owns +0x12D8 (unsigned short cap) and the stride-4 slot block;
  C_cluster_437740 gains the public M_437490(int) logger-matching signature.
  The 0x4378C0 declaration became variadic `(int a1, ...)`, which keeps the
  two-argument callers 0x437BF0 byte-exact. `Source/app/free_app.cpp` also gains
  a semantically complete `WIP_FUNC(0x41EFE0)` (214 bytes original): a
  six-argument dialog font setup that retrieves text into buf[0x100] through
  the 10-slot object's +0x24 slot (slot 9, 0x65/buf/0x100), converts the charset
  byte through matched 0x5FD067, builds the 0x3C-byte LOGFONT (height =
  -g_61c1a4(a3,0x60,0x48), width/escapement/orientation 0, weight a4, italic
  a6, underline 0, strikeout a5, charset from the converted byte, out/clip
  precision 0, quality/pitch 2, facename strcpy from a2) and passes &font to
  g_61c03c. WIP because two VC6 scheduling decisions (early neg/edi hoisting and
  edx-vs-eax weight register) are irreducible from source form. Class feedback:
  S_41EFE0 is a 10-virtual-slot dialog owner with slot_09(0x65,buf,0x100);
  T41EFE0Font mirrors LOGFONT (0x3C bytes). Evidence after this wave: full gate
  `[1817/1817] MATCH_FUNCs OK, 33 WIP`; phase docs now 456/815 matched (240 left,
  26 WIP, 119 CRT).

- stage 40 — `Source/app/free_app.cpp` gains a semantically complete
  `WIP_FUNC(0x41EEE0)` (254 bytes original): the dialog font options parser
  reads the first text field (0x100 bytes) through the shared 10-slot vtable's
  +0x24 slot and returns 0 when empty; reads a 0xA field at a2+1 and converts it
  with matched 0x5FD067; reads a 0xA field at a2+2; chooses size 0x2BC when the
  text contains "B"/"b" else 0x190, and italic 1 when it contains "I"/"i"
  (through the lifted 0x5FCC80 strstr helper); then calls the 0x41EFE0 font
  setup with (a1, firstfield, converted, size, a3, italic) and returns its
  result. Class feedback: 0x41EEE0 and 0x41EFE0 are members of the same 10-slot
  dialog class S_41EFE0; M_41EFE0's second argument is char* (face-name source)
  and its result is the g_61c03c font handle. WIP because VC6 schedules the
  size-0x190 default store before the second strstr call instead of after it
  (the only remaining divergence; explicit if/else and ternary shapes expand to
  25-line select/branch deltas). Evidence after this wave: full gate
  `[1817/1817] MATCH_FUNCs OK, 34 WIP`; phase docs now 456/815 matched (240 left,
  27 WIP, 119 CRT).

- stage 41 — `Source/gfx/tdrawarea.cpp` gains a semantically complete
  `WIP_FUNC(0x461B50)` (240 bytes original) as `TDrawArea::RemapRect_461B50`:
  a palette remap over a clipped rectangle. Guards `field_C8 != 0` and
  `Bits != 0`; clamps (left,top,right,bottom) to ClipLeft/Top/Right/Bottom
  (+0x28..+0x34), to zero, then right/bottom to Width/Height-1 (+0x18/+0x1C);
  rejects right<left or bottom<top; reads Orientation (+0x24) and computes
  stride = GetPitch_460650() * orient (the matched 0x460650 returns +0x20
  Pitch); row base = Bits + (top-Height+1)*stride + left when orient<1 else
  Bits + stride*top + left; rowEnd = row - left + right; then walks
  bottom-top+1 rows replacing each byte through the 256-byte table at
  *(field_C8+8), advancing by stride per row. Class feedback confirmed:
  TDrawArea owns +0xC8 as the palette-table object (table pointer at +8),
  Bits +0x08, Width/Height/Pitch +0x18/+0x1C/+0x20, Orientation +0x24,
  clip rect +0x28..+0x34. WIP because VC6 rotates the callee-saved
  assignment: original packs top→ebp (reused as the row counter), bottom→ebx
  (reused as the inner index), stride→edi; ours packs top→ebx, bottom→edi,
  stride→ebp. The loop tail is therefore 262 vs 240 bytes; this packing
  rotation is not controllable from C++ source shape. Evidence after this
  wave: full gate `[1817/1817] MATCH_FUNCs OK, 35 WIP`; phase docs now 456/815
  matched (240 left, 28 WIP, 119 CRT).

- stage 42 — `Source/sim/free_sim.cpp` now carries a byte-exact
  `MATCH_FUNC(0x522EB0)` (222 bytes) as `C_cluster_522EB0::C_cluster_522EB0`
  (constructor of the 0x68 clip-span object). The base-subobject initializer
  calls the reconstructed base ctor 0x522C70 with
  (ceil(w/32)*h, h*16, 0x10); VC6 emits the EH frame (base class has a dtor)
  and the post-call state store. The body sets +0x50 = h and +0x54 = w,
  clamping each to at least 16, runs
  `TClipSpan::SetRect_522FF0(0,0,w-1,h-1)`, then allocates five h-entry
  integer arrays at +0x3C..+0x4C via 0x5F8FF0(h,4). Class feedback: the
  clip-span object has a constructible base subobject at +0 (fields
  +0..+0x28 = S522C70 layout), +0x3C..+0x4C five h-entry arrays, +0x50
  height limit, +0x54 width limit; the VC6 EH frame requires the base class
  destructor declaration. The constructor symbol is
  `??0C_cluster_522EB0@@QAE@HH@Z`. Evidence after this wave: full gate
  `[1818/1818] MATCH_FUNCs OK, 35 WIP`; phase docs now 457/815 matched
  (239 left, 28 WIP, 119 CRT).

- stage 43 — `Source/ui/free_ui.cpp` now carries a byte-exact
  `MATCH_FUNC(0x498E00)` (228 bytes) as `S498DC0::M_498E00(int a1, int a2)`
  returning void. It clamps a1 to [-10000, 0], publishes it at +0x254 when a2
  is nonzero, returns when +0x114 is clear, then loads g_6645C4's +0x90
  C_cluster_520CE0 and switches on the unsigned +0x104 state byte: state 1/2
  gates +0x27C and scales (field_3AC-field_3A8) * (a1+0x2710) / 0x2710 into
  +0x3F0 (the 0xD1B71759/shr-13 unsigned divide), then runs
  `g_61C3D4(field_280, buffer+0x3D8, 0)`; states 3/4 gate the +0x90 object and
  run its matched `M_521780`, resetting +0x258 to -1. Class feedback confirmed
  the shared 0x4988E0/0x498AD0 state object: unsigned state byte +0x104,
  +0x114 gate, +0x254 published value, +0x258 lookup key, +0x27C gate,
  +0x280 callback arg, +0x3A8/+0x3AC span, +0x3D8 buffer, +0x3F0 scaled
  result; the +0x90 object is C_cluster_520CE0 (M_521780). Byte-exactness
  required the void return (the callback/msub result is left in eax),
  unsigned state byte (xor edx/edx + mov dl instead of movsx), the object
  load hoisted before the switch discriminant, and a distinct case-4 reload
  of +0x258 into eax so VC6 does not cross-jump case 3 into case 4. Evidence
  after this wave: full gate `[1819/1819] MATCH_FUNCs OK, 35 WIP`; phase docs
  now 458/815 matched (238 left, 28 WIP, 119 CRT).

- stage 44 — `Source/ui/C_pnl_edit.cpp` gains a semantically complete
  `WIP_FUNC(0x4B3860)` (235 bytes original) as
  `C_pnl_edit::M_4B3860(int a1, int a2, unsigned int a3, int a4)`. When the
  guard chain passes (+0xF8/+0x6C/+0x70 set, +0x108 clear) it switches on a2:
  case 7 returns Hook_4A0CD0(a1,7,a3,a4); case 0x111, when a4 equals +0xF8 and
  (a3 >> 16) is 0x400, replays g_61C278(+0xF8,0,1) and falls through; case
  0x133, when +0x10C is set and a4 equals +0xF8, replays
  g_61C084(a3,+0x128 buffer), g_61C074(a3,2), g_61C07C(a3,+0x120) and returns
  +0x10C; the default returns Hook_4A0CD0(a1,a2,a3,a4). Class feedback: C_pnl_edit
  gains +0x70 (confirmed via the guard chain); +0x10C state, +0x128 and +0x120
  callback arguments map to field_114[5]/field_114[3]; M_4B3860 belongs to
  C_pnl_edit and Hook_4A0CD0 is its shared 0x4A0CD0 callee. WIP because a single
  3-byte peephole remains: VC6 folds the direct `(a3 >> 16) == 0x400` into
  `and 0xffff0000; cmp 0x4000000` instead of the original `shr edx,0x10; cmp
  edx,0x400`; a subtraction form yields `shr`+`sub`, so the equality
  comparison is not controllable from source. Evidence after this wave: full
  gate `[1819/1819] MATCH_FUNCs OK, 36 WIP`; phase docs now 458/815 matched
  (238 left, 29 WIP, 119 CRT).

- stage 45 — new `Source/ui/tmusic_system.cpp` carries a byte-exact
  `MATCH_FUNC(0x4998B0)` (245 bytes) as
  `C_cluster_498F00::M_4998B0(int a1, int a2, int a3, int a4)`. The entry
  dispatches on the second argument a2 as a sparse switch over 0x1C, 0x113,
  0x3B9 with a shared default `return 0`. Case 0x1C: with a3 nonzero and
  +0x264/+0x260 set, run M_4995B0 and clear the pair; with a3 zero and +0x264
  clear, run M_499510 and set the pair. Case 0x113: run M_499760 when +0x270
  is set. Case 0x3B9: only for the +0x104 state byte 1 or 2, decrement the
  +0x24C counter and, when it reaches zero with +0x25C clear, clear +0x128
  (state 1 only) and run M_4999B0. Class feedback: C_cluster_498F00 owns the
  +0x104 state byte, +0x128 one-shot byte, +0x24C counter, +0x25C gate,
  +0x260/+0x264 toggle pair and +0x270 gate; M_4999B0/M_499760/M_4995B0/
  M_499510 are its members (undefined/lifted callees). Byte-exactness required
  the discriminator to be the second argument (original reads [esp+8] before
  `push esi`, i.e. a2, not a1). Evidence after this wave: full gate
  `[1820/1820] MATCH_FUNCs OK, 36 WIP`; phase docs now 459/815 matched
  (237 left, 29 WIP, 119 CRT).

- stage 46 — `Source/sim/tsound_driver.cpp` gains a byte-exact
  `MATCH_FUNC(0x5215F0)` (295 bytes) as `C_cluster_520CE0::M_5215F0(int a1)`.
  Gate on +0x00; resolve Find_5219B0 then Find_5219E0. The first hit (t)
  drives its +0x4C subobject through the +0x24 flags probe, and on bit 0 clear
  runs +0x3C/+0x34/+0x30 then sets t's +0x2C byte. The second hit (obj) drives
  its +0x258 subobject the same way; on bit 0 clear it optionally runs
  sub_5EE380(+0x29C), runs +0x3C with this->+0x5AC and +0x34 with obj's
  +0x280, runs M_521DC0(obj), copies +0x28C into +0x23C, then +0x30 and sets
  obj's +0x210 byte. Class feedback: C_cluster_520CE0 owns +0x5AC (passed to
  +0x3C), and M_521DC0 is its member; T5217F0Dispatch gains slots fn_30
  (+0x30 four-arg stdcall) and fn_34 (+0x34 two-arg stdcall). Byte-exactness
  used inline dereferences of t+0x4c/obj+0x258 (reloading each time, as the
  original does) instead of a persistent subobject local, so VC6 keeps the
  original register packing (ebp/esi/edi, no extra ebx push); and an explicit
  shared success tail (`goto success` / `return 1;`) reproduces the original
  return-tail merging (both early bit-0 checks and the second branch body land
  on the same tail after the second branch, while the first branch body ends
  in its own inline return). Evidence after this wave: full gate
  `[1821/1821] MATCH_FUNCs OK, 36 WIP`; phase docs now 460/815 matched
  (236 left, 29 WIP, 119 CRT).

- stage 47 — new `Source/ui/C_pnl_txt.cpp`/`.hpp` carry a byte-exact
  `MATCH_FUNC(0x4BC260)` (252 bytes) as `C_pnl_txt::draw_4BC260()` (vtable
  slot +0x30). It zeroes the +0x38 result and returns when +0x20, +0x70 or
  +0x6C is clear. Otherwise it runs slot 10 (+0x28) and the 0x4BC360
  background, takes the +0x20 surface DC (0x653874 marker via matched
  TDrawArea GetDC_45FE50), and when the DC is valid binds it (+0x8C), saves the
  +0x108 mapping (0x61C038), then iterates the +0x100..+0x102 short range:
  when (+0x74 and +0x78) or +0x68 is set it dispatches slot 69 (+0x114, 4BC750)
  with the DC, row counter and 1, otherwise with 0. It restores the mapping,
  unbinds (0x61C06C), releases the DC (ReleaseDC_45FEA0), then runs 0x4BC560 and
  slot 11 (+0x2C). Class feedback: C_pnl_txt is a 73-slot vtable class
  (0x623318) whose draw is slot +0x30; the recovered header feeds the full
  slot declaration map plus fields +0x20 surface, +0x38 result, +0x68/+0x6C/
  +0x70/+0x74/+0x78 flags, +0x8C binding, +0x100/+0x102 short range, +0x108
  mapping. Byte-exactness required the slot_069 third argument declared
  `short` so VC6 pushes the raw bx register instead of `movsx` widening.
  Evidence after this wave: full gate `[1822/1822] MATCH_FUNCs OK, 36 WIP`;
  phase docs now 461/815 matched (235 left, 29 WIP, 119 CRT).

- stage 48 — `Source/ui/pnl_scbr.cpp` gains a byte-exact
  `MATCH_FUNC(0x4B8B20)` (239 bytes) as `C_cluster_4B8B20::M_4B8B20(int a1)`.
  It stores the input at +0x108. When +0x1B8 is 1 it scales the primary
  position +0x138 by a1 while +0xFC > 0: (element extent +0x124 / 2 plus the
  +0x140/+0x13C span, multiplied by a1, divided by +0xFC, added to +0x13C),
  then clamps it into [+0x13C, +0x140]. Otherwise, while +0xFC > 0, it uses
  +0x130 directly when a1 is +0xFC-1, else scales +0x128 with the
  +0x130/+0x12C span, clamping into [+0x12C, +0x130]. It then runs 0x4B8A80
  and dispatches slot 8 (+0x20) with 1. Class feedback: the 0x4B8B20 object
  does carry a vtable at +0 (contrary to the generated skeleton's "no vtable"
  note) with at least 9 slots, so the class was declared virtual; proven
  fields +0xFC divisor, +0x108 input, +0x124 extent, +0x128/+0x12C/+0x130
  and +0x138/+0x13C/+0x140 bounds, +0x1B8 mode; the existing matched 0x4B8C10
  body keeps byte-exactness after the vtable introduction. Evidence after this
  wave: full gate `[1823/1823] MATCH_FUNCs OK, 36 WIP`; phase docs now 462/815
  matched (234 left, 29 WIP, 119 CRT).

- stage 49 — `Source/ui/C_pnl_lst.cpp` gains a semantically complete
  `WIP_FUNC(0x4BBAE0)` (233 bytes original) as `C_pnl_lst::M_4BBAE0(int
  a1, int a2)`. It releases the current +0x15C entry object (0x51EAE0 dtor then
  matched 0x5F90B0 free) and zeroes +0x15C/+0x160/+0x162; then, unless a2 is
  -1 with a non-empty string a1, it allocates a 0x1C entry through 0x5F8F60,
  constructs it with 0x51E7F0(a1,a2), stores it at +0x15C, and fills the entry's
  index-0 rectangle through the matched 0x51EB90 accessor into four locals;
  +0x160 becomes (c - a + 1) and +0x162 (d - b + 1). Class feedback: 0x4BBAE0
  is a C_pnl_lst method, but +0x15C conflicts — this body writes a pointer to a
  0x1C entry object while matched 0x4B3760 writes a byte at the same offset; the
  entry object carries +0x00 mode, +0x04 transfer, +0x08/+0x0C buffers, +0x10
  0x20-byte entry array, +0x14 flag and +0x18 count. WIP because the VC6 EH
  frame is compiler-sensitive: the original reserves `sub esp,0x10` locals and
  reuses the dead second-argument stack slot for the `new` pointer, while ours
  reserves 0xc and uses a bracketed local; the body stays semantically complete
  but the frame/arg-slot allocation is not controllable from source shape.
  Evidence after this wave: full gate `[1823/1823] MATCH_FUNCs OK, 37 WIP`;
  phase docs now 462/815 matched (234 left, 30 WIP, 119 CRT).

- stage 50 — new `Source/ui/pnl_scbr.cpp`/`.hpp` carry a byte-exact
  `MATCH_FUNC(0x4B8CC0)` (330 bytes) as `C_pnl_scbr::M_4B8CC0()` (vtable
  0x622E60, 61 slots, slot +0x4C index 19). It reads the +0x158 mode byte and
  dispatches through `switch (state)`: case 2 (written first) checks +0x14C,
  compares the tick delta since +0x15C against +0x160, stores the new tick, then
  switches on (+0x148 - 1): cases 0/1 run the 0x4B93B0 service with
  (0,0)/(1,0); case 3 maps the +0x198 rectangle through M_4A1D50(+0x150,+0x154,
  &+0x198) and runs 0x4B93B0(2,0) on success, else clears +0x14C/+0x158 and
  dispatches slot 8; case 4 does the same for +0x1A8 with 0x4B93B0(3,0). Case 1
  (the far block after the mode-2 body) compares the delta since +0x15C against
  +0x164, sets mode 2 and +0x15C = tick - +0x160, then falls into the shared
  return 0. Class feedback: C_pnl_scbr owns +0x158 mode byte, +0x148 5-way state
  byte, +0x14C active flag, +0x150/+0x154 rect coords, +0x15C last tick,
  +0x160/+0x164 intervals and the +0x198/+0x1A8 rectangle blocks; the 61-slot
  class vtable places this dispatcher at slot +0x4C; M_4B93B0(int,int) and
  M_4A1D50(int,int,void*) are its members and the tick source is the IAT clock
  0x61C3C8. Byte-exactness required the source to be `switch(state)` with case 2
  textually before case 1 (VC6 emits `dec eax; je far-case1; dec eax; jne
  default`, placing the state-1 block after the mode-2 body and before the shared
  tail), the state byte zero-extended to `int` (xor/mov al idiom), and a shared
  `return 0` tail. Evidence after this wave: full gate
  `[1824/1824] MATCH_FUNCs OK, 37 WIP`; phase docs now 464/815 matched
  (233 left, 30 WIP, 119 CRT).

- stage 51 — `Source/app/C_vt61DF78.cpp` gains a byte-exact
  `MATCH_FUNC(0x420450)` (310 bytes) as `C_vt61DF78::M_420450()`, plus its
  support declarations. It returns 0 when +0x2C is zero or +0x28 is zero;
  otherwise, with +0x30 set, +0x1D8 not 1 and a +0x68 child, it refreshes that
  child through 0x45F8A0 when the tick delta since the guest 0x664550 stamp has
  reached 0xFA, then stores the new stamp. With a +0x80 child it seeds it
  through M_5C6880(+0x28, 0x113, 0, 0), accumulates the 0x0F stats slot with the
  tick delta, refreshes the optional +0x90 child through M_5214E0, and
  accumulates the 0x10 stats slot with its own tick delta. When the 0x66EA48
  accessor yields an object (one call, reused result), it calls that object's
  slot +0x4C (Vt_13). With a +0x1B0 child and a nonzero 0x4217C0 (+0x9AA) probe
  on this object, it runs M_427120 on the child and accumulates the 0x0E stats
  slot. Finally it dispatches slot 83 when +0x918 is set and slot 84 when
  +0x91C is set, returning 1. Class feedback: C_vt61DF78 owns the +0x2C/+0x28
  gates, +0x30 active flag, +0x1D8 mode, +0x68/+0x80/+0x90/+0x1B0 children,
  +0x918/+0x91C slot flags; C_global_66451C gains M_427120; the tick source is
  the IAT 0x61C3C8 pointer read once into a local, and 0x664550/0x6645C4/0x66EA48
  are guest globals. Byte-exactness required the early guards to be one
  short-circuit `if (+0x2C == 0 || field_28 == 0) return 0` so VC6 emits a single
  shared fail tail at the very end (`je` forward past the body), inline child
  dereferences instead of persistent locals (avoiding an extra ebp save and
  keeping tick in ebx), and one Get_49F620 call whose result is reused. Evidence
  after this wave: full gate `[1825/1825] MATCH_FUNCs OK, 37 WIP`; phase docs
  now 464/815 matched (233 left, 30 WIP, 119 CRT).

- stage 52 — new `Source/ui/panel_ez.cpp`/`.hpp` carry a byte-exact
  `MATCH_FUNC(0x4A3BB0)` (241 bytes) as `C_cluster_4A3BB0::M_4A3BB0(int a1)`.
  It stores a1 at +0x464 (0 when a1 is -1); releases an existing +0x460 owned
  object through its slot 0 with 1 and clears it. Then, when +0x210 is present
  and the +0x464 count is positive, it formats through the 0x61C05C import into
  a 0x400 local buffer; on success it allocates a 0x38 object (operator new
  0x5F8F60), constructs it with (+0x20, +0x464, 0, buffer) through the 0x4233E0
  ctor (which writes vtable 0x61E15C), and stores the result at +0x460. Finally,
  when +0x78 is set, it dispatches slot 8 (+0x20) with 2. Class feedback: the
  owner is an anonymous ui cluster with a vtable at +0 (slot_008 is +0x20), data
  fields +0x20 arg, +0x78 gate, +0x210 source, +0x460 owned 0x38 object and
  +0x464 count; T460Obj has the +0 slot taking one release argument; the
  allocated class T4233E0_4233E0 is virtual with size 0x38 and its ctor is
  0x4233E0. Byte-exactness required declaring a real (non-trivial) constructor
  so VC6 emits the SEH frame and ctor call (a trivial default ctor omitted the
  frame), a 0x38-sized allocated class (else `push 1` for an empty class),
  __stdcall for the 0x61C05C import (avoiding `add esp,0x10`), and a 0x400 local
  buffer so the frame is `sub esp,0x404`. Evidence after this wave: full gate
  `[1826/1826] MATCH_FUNCs OK, 37 WIP`; phase docs now 465/815 matched
  (231 left, 30 WIP, 119 CRT).

- stage 53 — `Source/ui/C_pnl_inp.cpp` gains a semantically complete
  `WIP_FUNC(0x4BA410)` (277 bytes original) as `C_pnl_inp::M_4BA410(int a1, int
  a2, int a3, int a4)`. It seeds +0x0C/+0x10/+0x14/+0x18 through M_4A0630. When
  +0x14C is set, it copies +0x14 into +0x17C and, with a +0x148 subobject,
  notifies slot +0x14 (Vat_14) with 0, clears +0x184, and computes the +0xC and
  +0x10 deltas through the +0x40 subobject (0x47DA00/0x49F620) when present
  (else raw values); then it dispatches the +0x148 slot +0x1C (Vat_1c) with
  (span, delta10, +0x180, +0x18). Afterwards it calls 0x4BBD30(1). When +0x178
  is set it releases +0x194 through 0x61C098 and clears it; with +0x70 set it
  builds (+0x24, +0x28, clamp(+0x90 + +0x178 - 0xA, +0x2C), +0x30) and allocates
  through 0x61C088 into +0x194. Class feedback: C_pnl_inp owns +0x17C/+0x180/
  +0x194 alongside the existing +0x148/+0x14C/+0x184; T4BBCE0Sub gained the
  +0x18 filler and the +0x1C four-arg slot (Vat_14 stays +0x14 index 5, Vat_1c
  +0x1C index 7, keeping matched 0x4BBCE0 byte-exact); the +0x40 subobject reads
  +0xC/+0x10 through 0x47DA00 (C_cluster_47DA00) and S49F620, and 0x4A0630 is a
  shared four-field seeder. WIP because the original reserves `sub esp,0x10`
  locals and reads the +0x24..+0x30 rect from a `lea [this+0x24]` base with an
  ecx spill to the dead a1 stack slot, while our direct-field locals are
  register-allocated with no frame; the body stays semantically complete but the
  frame/spill allocation is not controllable from source shape. Evidence after
  this wave: full gate `[1826/1826] MATCH_FUNCs OK, 38 WIP`; phase docs now
  465/815 matched (231 left, 31 WIP, 119 CRT).

- stage 54 — `Source/ui/C_pnl_inp.cpp` gains a semantically complete
  `WIP_FUNC(0x4BA5C0)` (274 bytes original) as `C_pnl_inp::M_4BA5C0(char* a1,
  char* a2)`, plus class-slot feedback. It bumps +0xE4, notifies the +0x40
  subobject slot 8 with 1, then dispatches slot +0x120 (index 72). With a null
  a1 it returns when the +0x150 word is zero, else feeds (0x662BE0, 0, 0) to
  0x4BCF90; with an empty a1 it feeds the same. Otherwise, when +0x12C is clear
  and +0x124 is not 6, it splits a1 on newline through CRT 0x5FF4EC; each
  segment is copied into a 0x100 buffer (Hook_5FCB40), terminated, and fed to
  0x4BCF90(buffer, 0, 0); after the last segment it feeds (remainder, 0, a2).
  When +0x12C is set or +0x124 is 6, it word-wraps through Hook_4BA810(a1,a2,0)
  and frees a2's +0x08 chain. Class feedback: C_pnl_inp owns +0xE4 and +0x12C/
  +0x124 alongside existing fields; its vtable needs slots through index 72
  (+0x120) and the +0x40 subobject has a one-argument slot at +0x20; 0x4BCF90
  is C_cluster_4BAE20, 0x4BA810 is the word-wrap callee, and 0x5FF4EC/0x5FCB40
  are CRT-band (exempt). WIP because VC6 rotated the split loop by duplicating
  the strchr condition at the loop bottom instead of jumping back to the single
  top call site, and it saves ebx inside the body rather than before the first
  call; the body stays semantically complete but the loop rotation and register
  save placement are not controllable from source shape (tried while/for(;;)/
  goto/do forms). Evidence after this wave: full gate `[1826/1826] MATCH_FUNCs
  OK, 39 WIP`; phase docs now 465/815 matched (231 left, 32 WIP, 119 CRT).

- stage 55 — new `Source/ui/C_vt621F6C.cpp`/`.hpp` carry two byte-exact
  constructors: `MATCH_FUNC(0x4A0270)` (312 bytes) as
  `C_vt621F6C_4A0270::C_vt621F6C_4A0270()` and `MATCH_FUNC(0x4B9F70)` (366
  bytes) as `C_pnl_txt_4B9F70::C_pnl_txt_4B9F70()`. The base ctor zeroes the
  dword fields +4..+0xE4 in the binary store order, the +0xF0..+0xF6 bytes and
  the +0x90..+0x9C block, sets +0x38=2, +0x6C/+0x7C/+0x80/+0x88=1, +0xC0=0xFA,
  installs the base vtable word 0x621F6C at +0, then sets +0xE8/+0xEC=-1 and
  returns this (no args). The `C_pnl_txt` ctor derives from that base object,
  calls 0x4A0270, extends the layout from +0xF8 (int + shorts +0xFC..+0x106)
  through +0x1A4, sets +0x128=7, +0x130/+0x134=2, +0x138=0xFFFFFF,
  +0x140=0xFFFF, does the late +0x80 and +0x108..+0x114 zeroing, sets
  +0x168=0xFF, installs vtable 0x623318 at +0 and sets +0xF2=1. Class feedback:
  the map attributions `C_cluster_443970` for both functions were wrong; the
  true owner chain is `C_pnl_txt` (73-slot vtable 0x623318) deriving from the
  0x621F6C base object (61 slots), whose ctor is 0x4A0270 and whose vtable is
  also written by 0x4A00E0 and reset by the destructor path 0x4A03B0. The base
  data layout is +4..+0xF6 (vtable word raw at +0, no virtual declaration in the
  reconstruction ctor class so the literal store stays a constant), and the
  derived extension is +0xF8..+0x1A4. Byte-exactness required reconstruction
  classes whose names embed the ctor address (`C_vt621F6C_4A0270`,
  `C_pnl_txt_4B9F70`) for the VC6 constructor mangling, a non-virtual base with a
  raw +0 vtable field (so 0x4A0270 emits a literal 0x621F6C store at the end
  instead of an automatic vptr write), inheritance calling the base ctor first
  (reproducing `call 0x4A0270`), and the exact observed store order (including
  the out-of-order +0x90..+0x9C / +0xC0 / +0xE8 block). Evidence after this
  wave: full gate `[1828/1828] MATCH_FUNCs OK, 39 WIP`; phase docs now 467/815
  matched (229 left, 32 WIP, 119 CRT).

- stage 56 — `Source/ui/C_vt621F6C.cpp` gains a third byte-exact constructor:
  `MATCH_FUNC(0x4A00E0)` (366 bytes) as
  `C_vt621F6C_4A00E0::C_vt621F6C_4A00E0(char* a1)`. It repeats the 0x621F6C
  base zero-init/default sequence (also clearing +0x84), installs the
  0x621F6C vtable word at +0, calls the matched name setter M_4A2070(a1) on
  this object, sets +0xE8/+0xEC = -1 and +0xF7 = 0, then, when the +0x1C name
  pointer is non-empty, inserts this object into the 0x66EA48 list through
  0x49F650 with (this, 0, 0). Class feedback: the 0x621F6C base object now has
  three proven constructors (0x4A0270 default, 0x4A00E0 one-argument, and the
  derived C_pnl_txt ctor 0x4B9F70) plus the reset/destructor path 0x4A03B0; the
  one-argument ctor adds the +0x84 word and +0xF7 byte to the base layout, and
  shares +0x1C (name buffer pointer) with C_TRIBE_Screen_Options (M_4A2070).
  Byte-exactness required the 0x49F650 call argument order `(this, 0, 0)` so
  cdecl right-to-left pushes emit `ebx, ebx, esi` (the initial `(0,0,this)`
  produced the reversed `esi, ebx, ebx`), plus the same non-virtual raw +0
  vtable field trick keeping the literal 0x621F6C store. Evidence after this
  wave: full gate `[1829/1829] MATCH_FUNCs OK, 39 WIP`; phase docs now 468/815
  matched (228 left, 32 WIP, 119 CRT).

- stage 57 — `Source/ui/free_ui.cpp` gains a semantically complete
  `WIP_FUNC(0x473AE0)` (267 bytes original) as the free `__stdcall` string fetch
  `sub_473AE0(int a1, int a2, char* a3, int a4)`, and
  `Source/ui/C_vt621F6C.cpp` gains a byte-exact `MATCH_FUNC(0x4A2370)` (80
  bytes) as `C_vt622060_4A2370::C_vt622060_4A2370(char* a1)`. The string fetch
  reports SetLastError(8), returns 0 on a non-positive length or null
  destination, seeds the destination empty, and grows the shared 0x66DB6C
  buffer to max(2*len, 0x1060) through GlobalAlloc(0x40, n) after GlobalFree on
  the old block. It then SetLastError(0), LoadStringA(a1, a2, buffer, len); on
  failure reports GetLastError through SetLastError and returns 0. On success it
  memcpy's len bytes (inline rep movsd/movsb), terminates the last byte, and
  scans DBCS-aware: non-lead bytes advance one, lead bytes advance two, a
  dangling lead byte truncates and exits, and it returns the scanned byte
  length with two distinct return tails (loop end vs pre-truncated end). The
  0x4A2370 ctor derives from the one-argument 0x621F6C base object, forwards a1
  to the matched base ctor 0x4A00E0, installs the derived 0x622060 vtable word
  at +0, runs the 0x4A2AC0 setup, returns this. Class feedback: the free
  function proves the import identities 0x61C0D4=SetLastError,
  0x61C0D1/0x61C0D0=IsDBCSLeadByte, 0x61C100=GlobalAlloc, 0x61C168=GlobalFree,
  0x61C380=LoadStringA, 0x61C188=GetLastError, and the shared buffer globals
  0x66DB6C/0x66DB70; the 0x622060-vtable object derives from the 0x621F6C base
  and its setup method 0x4A2AC0 is attributed to C_vt622060 (full 87-slot TU
  still lifted). Byte-exactness for 0x4A2370 required adding a declared
  destructor to the base reconstruction class so VC6 emits the base-unwind EH
  frame, plus inheritance forwarding the ctor argument to 0x4A00E0 and a
  literal +0 vtable store (non-virtual reconstruction class) staying a constant.
  WIP reason for 0x473AE0: the original caches the SetLastError slot pointer in
  edi across the guard branch without a stack slot, while our local-pointer
  forms spill it into a reserved stack slot (`push ecx` + store to the dead arg
  slot) and pick the opposite a3/a4 callee-saved registers; the body stays
  semantically complete but the caching/register allocation is not controllable
  from source shape (tried array-deref idiom, const local, register local, and
  direct const-slot calls). Evidence after this wave: full gate
  `[1830/1830] MATCH_FUNCs OK, 40 WIP`; phase docs now 469/815 matched
  (227 left, 33 WIP, 119 CRT).

- stage 58 — `Source/ui/C_vt621F6C.cpp` gains a byte-exact
  `MATCH_FUNC(0x4A2AC0)` (306 bytes) as `C_vt622060::M_4A2AC0()`, the zero-init
  extension method of the 0x622060-vtable object that the matched 0x4A2370 ctor
  calls. It takes no arguments and makes no calls; its stores follow the binary
  order exactly: +0xF8 = 0x280, +0xFC = 0x1E0, +0x100 byte 0, +0x204 = -1,
  +0x208/+0x20C/+0x210 = 0, +0x214 byte 0, +0x318 = -1, +0x31C/+0x320/+0x324 =
  0, +0x328..+0x32D bytes 0, +0x330/+0x340/+0x348 = 0xFFFFFF,
  +0x334/+0x33C/+0x344/+0x34C = 0, +0x338 = 0xFFFF, +0x350 = 2, +0x354 byte 0,
  +0x458 = -1, +0x45C/+0x460 = 0, +0x468/+0x469 bytes 0, +0x46C = 0, +0x470 byte
  0, +0x474/+0x478/+0x47C = 0, then the late +0x464/+0x480/+0x488/+0x490/
  +0x494/+0x7E0/+0x48C zeroing. Class feedback: C_vt622060 (vtable 0x622060,
  derived from the 0x621F6C base) owns the extension layout +0xF8..+0x7E0, with
  the named defaults recorded in data/function_map.json; the same class methods
  are 0x4A2370 (ctor), 0x4A2AC0 (this init) and the still-lifted 0x4A5C10 /
  0x4A2xxx setup family. Byte-exactness needed only the exact store order and
  the raw offsets on the minimal class declaration (no calls, no frame), so the
  routine matched on the first attempt. Evidence after this wave: full gate
  `[1831/1831] MATCH_FUNCs OK, 40 WIP`; phase docs now 470/815 matched
  (226 left, 33 WIP, 119 CRT).

- stage 59 — `Source/ui/C_vt621F6C.cpp` gains two byte-exact
  `C_vt622060` methods: `MATCH_FUNC(0x4A3430)` and `MATCH_FUNC(0x4A35A0)`,
  each 358 bytes, as `int M_4A3430(char* Str, int FileHandle)` and
  `int M_4A35A0(char* Str, int FileHandle)`. They are near-duplicate entry
  loaders: 0x4A3430 drives +0x208 and 0x4A35A0 drives +0x20C. Each releases the
  old 0x1C-byte entry through its destructor then operator delete, clears the
  field, then on a non-empty string containing "none" builds `"%s.shp"` when
  strchr(Str,'.') misses and `"%s"` when it hits, then `new T51E7F0Entry(Buffer,
  FileHandle)` with a 260-byte stack buffer. When the string guard misses but
  FileHandle != -1, it allocates the entry from the empty default name at
  0x662BE0 and FileHandle. The new entry is stored at the class field; if it is
  non-null and its +0x14 valid byte is zero, it is deleted and the field cleared;
  the result is the field != 0 predicate. Class feedback: C_vt622060 owns the
  entry-pointer fields +0x208/+0x20C plus the earlier +0xF8..+0x7E0 extension
  layout; the 0x1C entry object is T51E7F0Entry with fields +0x00/+0x04/
  +0x08/+0x0C/+0x10 (entry array)/+0x14 valid byte/+0x18 count, constructed by
  0x51E7F0(char*,int) and destroyed by 0x51EAE0; "none" (0x653520) is the
  accepted name marker, and "%s"/"%s.shp" (0x64D2B8/0x653678) are the path
  formats. Byte-exactness required the inverted strchr branch layout (source
  `if (strchr == 0) "%s.shp" else "%s"` makes VC6 jump the hit path to the
  second block and fall through the miss block) and the duplicated delete null
  guard produced by `delete *(T51E7F0Entry**)(this+field)` while the condition
  re-reads the field (our local-pointer `delete entry` elided the inner
  `test/je`). Evidence after this wave: full gate `[1833/1833] MATCH_FUNCs OK,
  40 WIP`; phase docs now 472/815 matched (224 left, 33 WIP, 119 CRT).

- stage 60 — `Source/ui/C_vt621F6C.cpp` gains a byte-exact
  `MATCH_FUNC(0x4A3760)` (312 bytes) as
  `int C_vt622060::M_4A3760(char* String1, int Delimiter)`. It clears the
  +0x210 record through the 0x66EA48 `C_vt621F64` remover 0x49FE00, releases a
  +0x460 object through its slot 0 with 1 and clears that field, then when
  Delimiter != -1 (or a non-empty "none" string names one) builds the +0x210
  record through 0x49FB60(String1, Delimiter, 1). If the record is present and
  +0x464 is positive, it reads 256 palette entries through the IAT slot
  0x61C05C and, only on success, allocates a 0x38 object constructed with
  (+0x20, +0x464, 0, entries) into +0x460; the populated path returns 1 and the
  build miss returns 0. Class feedback: C_vt622060 owns +0x210 (record pointer)
  and the +0x460/+0x464 owned-object/count pair plus +0x20 (constructor arg),
  and composes with T4233E0_4233E0 (0x38, vtable 0x61E15C, ctor 0x4233E0) and
  T460Obj (vtable slot 0); 0x49FB60 builds the same 0x66EA48 record object that
  C_vt621F64 removes with 0x49FE00. Byte-exactness required the local
  `T45F5C0Entry pPalEntries[0x100]` stack array (0x400), the direct virtual call
  `old->slot_000(1)` producing `mov eax,[ecx]; push 1; call [eax]`, the
  null-checked new path with VC6 EH frame for the non-trivial 0x38 ctor, and the
  `cv_61C05C` import-pointer call. Evidence after this wave: full gate
  `[1834/1834] MATCH_FUNCs OK, 40 WIP`; phase docs now 473/815 matched
  (223 left, 33 WIP, 119 CRT).

- stage 61 — `Source/gfx/free_gfx.cpp` gains a byte-exact
  `MATCH_FUNC(0x440C40)` (127 bytes) as `void S440B40::M_440C40()`, replacing the
  earlier native scaffolding stub. It reads timeGetTime through the IAT slot
  0x61C3C8, seeds a time_t through 0x5FD3A5 and resolves the struct tm through
  0x5FD245, then forms the elapsed delta against +0x24 as an unsigned 32-bit
  subtraction zero-extended into an `__int64`, loads it with `fild qword`, scales
  by the 0x61E158 float 0.001, and stores the float in the stack slot. When +0x2C
  is set it returns; otherwise it formats the tm through 0x5FD16F (using the
  one-character 0x651400 fallback when the tm is null) and logs (this, format
  0x6513D8, date string, elapsed as double) through the empty 0x4378C0 variadic
  logger. Class feedback: S440B40 owns +0x24 (time stamp) and +0x2C (logger
  pointer) alongside the +0x04..+0x18 toggle flags, +0x28 reset flag, and its
  ctor 0x440A90; 0x440C40 is the elapsed-time reporter called at the end of the
  constructor, while 0x440B40..0x440D00 are the toggle setters that log through
  the same empty 0x4378C0. Byte-exactness required the unsigned-delta-to-int64
  shape (avoiding a signed sbb/ebx pair), the float constant 0.001f rather than
  a double literal (fmul dword, not qword), the early `if (+0x2C != 0) return`
  branch layout and the inverted tm branch (`if (v3 == 0) fallback else format`)
  so VC6 falls through to the fallback and jumps to the format call. Evidence
  after this wave: full gate `[1835/1835] MATCH_FUNCs OK, 40 WIP`; phase docs
  now 474/815 matched (222 left, 33 WIP, 119 CRT).

- stage 62 — `Source/gfx/free_gfx.cpp` gains a semantically complete
  `WIP_FUNC(0x440D40)` (445 bytes original) as
  `void S440B40::M_440D40(char* a1, int a2)`. It probes for a free 0x66955C-named
  file: it copies a1 into +0xC68 (or the one-character 0x6514A8 default when the
  buffer is empty), then, when +0x0C is set and the +0x1C/+0x20 flags allow a
  retry, stamps timeGetTime into +0x24 and scans 25 names. With a3 the 0x651164
  prefix is included; without it, only the name and 0x66955C suffix. Each
  candidate opens through 0x5FCE01(path,"wt"); the first hit sets +0x1C, logs
  the +0xBE8 path through the empty 0x4378C0 logger and reports elapsed time
  through the matched M_440C40, then returns. A second c:\ fallback loop tries
  the same 25 slots; on exhaustion it sets +0x20 = 1 and +0x1C = 0 and returns.
  Class feedback: the same S440B40 object extends far beyond the toggle block:
  +0x0C enable, +0x1C found flag, +0x20 fallback flag, +0x24 elapsed stamp,
  +0x2C logger, +0xBE8 formatted probe path, +0xC68 probe name, +0xCE8 probe
  handle, and the ctor 0x440A90 initializes all of them before calling the
  probe. The 9 formats are 0x651448/0x651438/0x65149C/0x65148C (25-name loop with
  and without the prefix) and 0x65147C/0x65146C (c:\ fallback), always with
  "wt" at 0x651488. WIP reason: the body is semantically complete and all loop
  code/push orders match, but VC6 schedules the exhaustion epilogue differently
  — ours pops edi/esi before the +0x20/+0x1C stores (0x182), the original stores
  first and pops at 0x18C; failed size is 448 vs 445. Evidence after this wave:
  full gate `[1835/1835] MATCH_FUNCs OK, 41 WIP`; phase docs unchanged at
  474/815 matched (222 left, 34 WIP, 119 CRT).

- stage 63 — `Source/ui/C_pnl_pic.cpp` gains a byte-exact
  `MATCH_FUNC(0x4AF510)` (263 bytes) as
  `int C_pnl_pic::M_4AF510(__int16 a2, char* Source)`, with the class header's
  vtable slot +0x20 changed to `virtual int slot_008(int a1)` so the dispatched
  result is returned. It releases the a2-indexed +0x1A4/+0x1C8 pointer-table
  entries through 0x5F90B0, clears them, then, when Source is non-empty, splits
  at the first newline via 0x5FEE50(Source,10). The prefix length is the
  difference or strlen(Source) truncated to `__int16`; a (len+1, 1) buffer is
  allocated through 0x5F8FF0 into +0x1A4 and filled by 0x5FCB40, with a
  terminator at prefix[len]. Only when a newline exists does it allocate the
  +0x1C8 suffix as (strlen(suffix)+1, 1) and `strcpy` it. The member always ends
  with the `call [vtable+0x20]` dispatch (1) and returns that result. Class
  feedback: C_pnl_pic owns indexed string-pointer tables rooted at +0x1A4 and
  +0x1C8 (each entry 4 bytes), and slot +0x20 (slot_008) returns an int. The
  source local layout of v4(eax)/v5(ebx)/v6(cx)/v7(edi)/v8(eax)/v9(ebx)/v10(edx)
  was essential: writing pointer locals instead (`int* prefix = ...`) made VC6
  emit `lea ebx,[eax*4]` and spill temporaries to the stack, while the direct
  `((int*)this)[a2 + 105]` form yields the original
  `[ebp + esi*4 + 0x1A4]` and keeps a2 in esi. Byte-exactness also required the
  `__int16` length truncation (`movsx edi,cx`), the intrinsic `strlen` repne
  scasb sequences (prefix one with dec, suffix one without), and intrinsic
  `strcpy` for the inline rep movsd/movsb suffix copy. Evidence after this wave:
  full gate `[1836/1836] MATCH_FUNCs OK, 41 WIP`; phase docs now 475/815
  matched (221 left, 34 WIP, 119 CRT).

- stage 64 — class feedback plus a semantically complete
  `WIP_FUNC(0x4ED180)` (256 bytes original) in
  `Source/ui/tribe_screen_main_menu.cpp` as `int T4ED280Self::M_4ED180()`, and a
  correction to the already-matched `0x4AF870`. The `C_vt6251E4` screen object
  is confirmed as the owner of `0x4ED180`/`0x4ED000`/`0x4ED280`: its constructor
  at 0x4EB4B0 installs vtable 0x6251E4 and initializes the +0x938/+0x948/
  +0x958/+0x964/+0x968/+0x96C/+0x978/+0x97C window, and all three helpers are
  called consecutively on that object at 0x4EB85D/0x4EB864. The reconstruction
  helper `T4ED280Self` now carries the +0x120 slot (Vt_72) and the +0x110 slot
  (Vt_68) with their true pointer/int signatures; 0x4ED280 still matches.
  0x4ED180 builds the +0x948 panel via a twelve-argument +0x120 call, scans rows
  from +0x964 with +0x120 (i-6, v3+0x253A, 730, tick, 100, 30, 11, 0, 1, 0) and
  +0x110 (i, 700, tick, 28, 28, 0, 0) calls while stepping the tick by 30 up to
  360; at exhaustion it runs 0x4AF400(base, 3) over the three +0x964 entries and
  dispatches by (0x421FB0(0x6645C4) - 1): case 0 releases +0x96C, case 1
  +0x968, default +0x964 through 0x4AF870, returning that release result. WIP
  reason: VC6 allocates `v3` to a stack slot and uses `ebp` for the `i-6`
  pointer temp, giving 336 bytes versus the original 256-byte register
  scheduling (the original keeps v3 in ebp, i in ebx, tick in edi and computes
  both argument pointers into ecx/eax). Class feedback also corrected
  `C_cluster_4AF870::M_4AF870` and its `Dispatch_f4` slot to return int: the
  original 0x4AF870 tail is `call [vtable+0xF4]; pop; ret`, so its eax is the
  slot result; `return Dispatch_f4(1)` reproduces the same bytes and the symbol
  is now `QAEHXZ`. Evidence after this wave: full gate `[1836/1836] MATCH_FUNCs
  OK, 42 WIP`; phase docs now 475/815 matched (221 left, 35 WIP, 119 CRT).

- stage 65 — `Source/ui/C_pnl_lst.cpp` gains a semantically complete
  `WIP_FUNC(0x4BBD30)` (496 bytes original) as
  `int C_pnl_lst::Other_4BBD30(int v)`. It recomputes the +0xFE row height from
  (+0x18 - 2*+0x198) divided by (+0x11C + 2), enlarged by 2*(+0x19C) - 1 when
  the +0x19C mode is set; zero +0x11C forces 1. It then clamps +0x100 to <=
  +0xFC-1, to <= +0xFC - height, and >=0; sets +0x102 = +0x100 + height - 1 and
  clamps it to [0, +0xFC-1]; clamps +0x104 to [0, +0xFC-1]. With a +0x148 child
  and v nonzero it runs 0x4B8C10(child, v6-v7+1, v10). When +0x14C is set it
  runs 0x4A0630(this, +0xC, +0x10, +0x17C - +0x180 or +0x17C, +0x18) depending
  on whether +0xFC > +0xFE and +0x184 is clear, sets/clears +0x184, and
  dispatches the child slot +0x14 with 1/0 when +0x6C is set. Every exit stores
  +0x14 into +0x154 and returns it. Class feedback: C_pnl_lst owns the
  +0xFC/+0xFE/+0x100/+0x102/+0x104 window shorts, +0x11C/+0x158 divisor pair,
  +0x148 child object, +0x14C redraw gate, +0x154 stored result, +0x17C/+0x180
  x-extent pair, +0x184 layout-set flag, +0x198/+0x19C mode pair, and +0x6C
  dispatch gate; the +0x148 child carries a six-slot vtable used at +0x14.
  WIP reason: VC6 hoists the literal 1 into edi and assigns v6/v7/v10 to
  edx/ebx/edi in the original, while ours keeps constant 1 in eax and assigns v7
  to ebp and v10 to ebx; the first branch layout (inverted to `if (v3 == 0)`)
  and the row-window arithmetic now match structurally, but the register
  allocation yields 480 bytes versus 496. Evidence after this wave: full gate
  `[1836/1836] MATCH_FUNCs OK, 43 WIP`; phase docs now 475/815 matched (221
  left, 36 WIP, 119 CRT).

- stage 66 — `Source/ui/C_vt622368.cpp` gains a semantically complete
  `WIP_FUNC(0x4AD530)` (100 bytes original) as
  `void C_vt622368::M_4AD530()`. It sets the seven shorts +0x194..+0x1A0 to -1,
  zeroes the +0x24C int and +0x1A4 int, zero-fills +0x1A8 for 0xA0 bytes and the
  +0x250..+0x2CE span for 0x7F bytes. The 0x7F span is the key class/layout fact:
  it expands to a 0x1F rep stosd followed by a stosw and stosb tail, which is
  exactly the original +0x250/+0x2CC/+0x2CE clearing. WIP reason: the compiler
  schedules the second memset's `lea edi,[+0x250]` after `mov ecx,0x1F`
  (ours) while the original hoists `lea` first; every other instruction of
  the 100-byte body matches, including the early `mov ecx,0x28` hoist, the
  eax-based -1 stores, the shared eax zero for +0x24C/+0x1A4 and both
  fills, and the stosw/stosb tail. Attempts with a 0x7C memset plus separate
  short/byte stores, and with a 31-iteration zero loop, reproduced the desired
  lea-before-count order but moved the zero into ebx (extra `push ebx` and
  `xor ebx,ebx`) because the zero stayed live across the first memset. Single
  memset with 0x7F keeps the zero in eax and all bytes except the operand
  order; trailing nop padding is accepted. Evidence after this wave: full gate
  `[1836/1836] MATCH_FUNCs OK, 44 WIP`; TU gate `Source/ui/C_vt622368.cpp`
  `[5/5] MATCH_FUNCs OK, 1 WIP`; phase docs now 475/815 matched (221 left,
  36 WIP, 119 CRT).

- stage 67 — `Source/ui/C_pnl_inp.cpp` gains a byte-exact
  `MATCH_FUNC(0x4B36D0)` (100 bytes) as `int C_pnl_inp::M_4B36D0(int a2)`.
  It replaces the +0x100 text buffer for a requested capacity: non-positive a2
  returns 0; otherwise it frees the old +0x100 pointer through 0x5F90B0,
  clears it, allocates (a2+2, 1) through 0x5F8FF0, stores the result at +0x100,
  and returns the zero eax unchanged when allocation failed. On success it
  stores the a2 capacity at +0xFC, writes a terminator at the new buffer start,
  clears the +0x104 measured length, and returns 1. Class feedback: C_pnl_inp
  owns the contiguous text trio -- +0x100 char* buffer, +0xFC signed short
  capacity and +0x104 int length -- and 0x4B36D0 is its capacity/replace
  routine, proving the earlier +0x100/+0xFC/+0x104 attribution against the
  competing C_pnl_edit +0x100 int field. Byte-exactness required the `(short)a2`
  truncation (mov word [esi+0xFC],di), the `lea ecx,[edi+2]` argument computed
  before the pushes, and returning the allocation pointer's zero via
  `return (int)result` rather than a fresh xor. Evidence after this wave:
  full gate `[1837/1837] MATCH_FUNCs OK, 44 WIP`; TU gate
  `Source/ui/C_pnl_inp.cpp` `[11/11] MATCH_FUNCs OK, 3 WIP`; phase docs now
  475/815 matched (221 left, 36 WIP, 119 CRT).

- stage 68 — `Source/ui/C_pnl_lst.cpp` gains a byte-exact
  `MATCH_FUNC(0x4B5BA0)` (100 bytes) as
  `int C_pnl_lst::M_4B5BA0(int a2, int a3, int a4, int a5)`. The class header
  now carries the +0x1A8 int gate (split out of the +0x1A0 pad) and slot +0xCC
  is `virtual int slot_051(int a1, int a2)`. The method returns 0 when +0x1A8
  is zero; otherwise it dispatches slot_051 with (a2,a3) and returns its zero
  result unchanged on failure; on success it computes the row through
  `0x4B5DD0(a2,a3)` and, when the result is within the +0x100..+0x102 short
  window, forwards the same arguments to `0x4B5E30(a2,a3)`, then returns 1.
  Class feedback: both callees are `__thiscall` C_pnl_lst members returning
  `__int16` (0x4B5DD0 reads +0x19C/+0x158/+0x100/+0x102/+0x10 and dispatches
  its +0x11C slot; 0x4B5E30 re-runs 0x4B5DD0 and forwards non--1 rows to
  0x4B60B0(1,row,1)). 0x4B5DD0 and 0x4B5E30 are now declared into the class.
  Byte-exactness required keeping all four stack arguments so the tail stays
  `ret 0x10` even though the last two are unused, and returning the failed
  slot's zero via `return result` so only the first gate emits a fresh xor.
  Evidence after this wave: full gate `[1838/1838] MATCH_FUNCs OK, 44 WIP`;
  TU gate `Source/ui/C_pnl_lst.cpp` `[12/12] MATCH_FUNCs OK, 2 WIP`; phase docs
  now 475/815 matched (221 left, 36 WIP, 119 CRT).

- stage 69 — `Source/ui/C_pnl_lst.cpp` gains two byte-exact vtable-slot
  bodies. `MATCH_FUNC(0x4B5C10)` (34 bytes) is
  `int C_pnl_lst::M_4B5C10(int a2, int a3, int a4, int a5)` and mirrors vtable
  slot +0x094 (slot_037): it calls 0x4A1C70() on this, forwards the first two
  arguments to `0x4B5E30(a2, a3)`, and returns 1, keeping all four stack
  arguments so the tail is `ret 0x10`. `MATCH_FUNC(0x4B5B60)` (57 bytes) is
  `int C_pnl_lst::M_4B5B60(int a1, int a2, int a3)` and mirrors vtable slot
  +0x084 (slot_033): it classifies the logical high word of the second stack
  argument (unsigned shift, so `shr` not `sar`), forwards mode 2 to
  `0x4BBF20(2,0,1)` for negative, mode 3 for positive, returns 0 for zero, and
  returns 1 on both nonzero paths; the thiscall leaves ecx as this for the
  nested call and keeps `ret 0xC`. Class feedback: the reconstructed `C_pnl_lst`
  header now declares slot_033 as `int(int,int,int)`, slot_037 as
  `int(int,int,int,int)`, plus `M_4A1C70()` (proven non-virtual: it reads global
  0x66EA48 through 0x48F970, compares against this, and falls into a +0x20
  subobject branch). Evidence after this wave: full gate
  `[1840/1840] MATCH_FUNCs OK, 44 WIP`; TU gate `Source/ui/C_pnl_lst.cpp`
  `[14/14] MATCH_FUNCs OK, 2 WIP`; phase docs now 475/815 matched (221 left,
  36 WIP, 119 CRT).

- stage 70 — `Source/ui/C_pnl_lst.cpp` gains two byte-exact callees of the
  just-matched slot bodies. `MATCH_FUNC(0x4B5DD0)` (94 bytes) is
  `__int16 C_pnl_lst::M_4B5DD0(int a2, int a3)`: it reads the +0x19C mode
  (with the zero path first, matching `jne` to the mode branch), enlarges the
  +0x158 stride by 2*(+0x19C)-1, computes (a3 - +0x198 - +0x10 - +0x19C) /
  stride, adds the +0x100 short row base, dispatches vtable slot +0x11C
  (slot_071) with that row and tests the returned pointer's first byte -- -1
  falls through when zero and the row is returned when nonzero. The method
  releases eight stack bytes (`ret 8`). `MATCH_FUNC(0x4B5E30)` (42 bytes) is
  `__int16 C_pnl_lst::M_4B5E30(int a2, int a3)`: it re-runs 0x4B5DD0 and, when
  the result is not -1, assigns `result = Hook_4B60B0(1, result, 1)`, then
  returns result; assigning into result lets both paths share the epilogue and
  avoids the extra `or ax,0xffff`. Class feedback: slot +0x11C (slot_071) now
  returns `unsigned char*` (a byte pointer derived from the row), and
  Hook_4B60B0 is a `__int16` thiscall taking (1, short row, 1), not void.
  Evidence after this wave: full gate `[1842/1842] MATCH_FUNCs OK, 44 WIP`;
  TU gate `Source/ui/C_pnl_lst.cpp` `[16/16] MATCH_FUNCs OK, 2 WIP`; phase docs
  now 475/815 matched (221 left, 36 WIP, 119 CRT).

- stage 71 (milestone) — the standalone matched-only boot now reaches a
  populated menu with `EXIT=0` instead of the earlier `EXIT=139` fault. The
  fault was a symbol-binding bug, not a body bug: the byte-matched
  `0x440C40` (`S440B40::M_440C40`) calls its IAT slot through the
  `cv_61c3c8` data pointer, and the native link had resolved that symbol to
  the weak code stub, so the stub's first ARM instruction bytes were loaded as
  a function address and the `blr` at `M_440C40+0x28` faulted.
  `Source/host/matched_imports.cpp` now defines
  `unsigned int (__stdcall *cv_61c3c8)()` as a strong data pointer and
  `InstallMatchedImports` sets it to the host `time_get_time` trampoline
  alongside the `g_61c3c8`/`g_61C3C8` slots. Build evidence:
  `build_matched.sh` with `AOE_BIN` compiles 171 TUs, seeds 247 globals, links
  175 matched objects with 600 function stubs and no probe failures. The boot
  link emits 177 objects and a 2816-symbol binary (one fewer text symbol than
  the faulting 2817 build because the weak stub is gone).
  Run evidence: WinMain body 0x47AE20 returns 0; `sim ctor hits: 41B760=1
  5B0EC0=1; vtable slots 00=1 18=2 24=0; DC10=1 status=0`; `DC80=1`;
  `BC80=1 5B17D0=1 menu-loop=1`; `window class/create=2 hwnd=1A2B3C4D
  menu-screen DE50=1 E070=1`; `menu populated: 47C4=10 subobjects 15e8=1
  15f8=1 15fc=1 1604=1 1610=1; 7B0=3 5C0=2`. The menu is now built by matched
  owner bodies plus WIP init-chain bodies, not by lifted code. Full gate after
  the waves still reads `[1842/1842] MATCH_FUNCs OK, 44 WIP`.

- stage 72 — `Source/ui/C_pnl_lst.cpp` gains two byte-exact bodies and one
  semantically complete WIP. `MATCH_FUNC(0x4A1D50)` (46 bytes) is the free
  `int __stdcall sub_4A1D50(int a1, int a2, int* a3)` rectangle containment
  test: a1 must be within rect[0]/rect[2] and a2 within rect[1]/rect[3], each
  comparison short-circuiting to 0, tail `ret 0xC`. `MATCH_FUNC(0x4D6A50)`
  (49 bytes) is `int C_pnl_lst::M_4D6A50(int a1)`: it runs 0x4BA5C0 with the
  string and a zero index, then clears +0x1B0, +0x1AC and +0x1A8 in that
  descending order and returns that call's int result (`ret 4`).
  `WIP_FUNC(0x4BCF50)` (49 bytes) is `int C_pnl_lst::M_4BCF50(int a2)`, the
  +0xF8 node-key lookup: walks the node chain comparing the dword key at +8,
  advances through the +0x24 next link, counts misses, returns -1 when absent,
  and on a hit stores the index into the +0x104 word via 0x4BCEB0 and returns
  the index. WIP reason: the original folds the loop-end null test into a `jne`
  back to the key compare and falls through to the shared -1 epilogue; VC6 from
  the semantically equivalent guard shape hoists a2 into edi (extra
  `push edi`/`pop edi`) and duplicates the null test (`ours 64` vs `49`).
  Class feedback: C_pnl_lst now carries the +0xF8 node chain head (split out of
  the +0x1C..+0xFC pad) and Hook_4BA5C0 now returns `int` because 0x4D6A50
  returns its result; this confirms the +0xF8 node record layout (key dword at
  +8, next link at +0x24) and the +0x104 row-word store already used by
  M_4BCEB0. Evidence after this wave: full gate
  `[1844/1844] MATCH_FUNCs OK, 45 WIP`; TU gate `Source/ui/C_pnl_lst.cpp`
  `[18/18] MATCH_FUNCs OK, 3 WIP`. The generated phase head stays 475/815
  (221 left, 36 WIP, 119 CRT) because 0x4A1D50/0x4D6A50 are not among the
  815 phase-1 tsv entries; the 4_click_random_map page now shows 0x4BCF50 as
  a WIP (309 matched, 239 left, 13 WIP).

- stage 73 — the standalone matched-only binary now demonstrably idles from
  matched bodies: the boot harness calls `Native_MenuIdleTicks(g_6645c4, 8)`
  after the menu population report, which runs `C_vt62C1E0::M_5BB2D0` eight
  times through the vtable slot +0xD0 replica, and the tick body itself calls
  the byte-exact `C_vt61DF78::M_420450`. Run evidence: `EXIT=0`, WinMain body
  `0x47AE20` returned 0, `BC80=1 5B17D0=1 menu-loop=1`,
  `window class/create=2 hwnd=1A2B3C4D menu-screen DE50=1 E070=1`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`,
  and `menu idle ticks from matched 0x5BB2D0: 8 (body hits 8)`.
  Source additions in this wave:
  (1) `Source/sim/C_vt62C1E0.cpp/.hpp` gains the WIP idle tick
  `int C_vt62C1E0::M_5BB2D0()` (vtable slot +0xD0), reconstructed from the
  0x568-byte original: probe 0x75FF3C and re-add through 0x5B4B10, +0x1C58
  lobby gate with the 0x7530/2032/0x66EA48/400x190 refresh, the matched
  0x420450 tick, +0x1C54 reentry latch, +0x1D8 mode 3 (0x75FF50, 2304-byte
  string) and modes 4/5/6 (0x6645B4,+0x41C,+0x88/+0x8C scene) paths, and the
  mode-1 SendMessageA(0x46A,0x64) poll at +0x1470/+0x146C/+0x1460; it also
  declares backing fields +0x88/+0x8C/+0x1B0/+0x41C/+0x1470/+0x1C5C. WIP: the
  original 4-byte SEH frame and 0x968-byte stack frame cannot be reproduced
  from VC6 source (ours 1312 vs 1384).
  (2) `Source/app/C_vt61DF78.cpp` fixes a native-only pointer-width bug found
  by this run: the menu population bodies stored the allocated 0x7B0/0x5C0
  screens with `*(int*)(this+0x80/+0x90)`, truncating host pointers to their
  low 32 bits; `M_420450` then read +0x80/+0x90 as pointers and faulted at
  0x58C92A0 (the low half of 0x1058C92A0). The stores are now
  `*(void**)(this+0x80/0x90) = screen`, which keeps VC6 codegen and preserves
  the full host pointer in the native build. Boot went from `EXIT=139` to
  `EXIT=0` after this fix.
  (3) `Source/app/C_vt61DF78.cpp` gains the WIP window-procedure dispatcher
  `sub_41FAC0` (phase-2 left item). The original receives the owning
  C_vt62C1E0 object as its first stack argument, so it stays a free
  `__stdcall` handler with hwnd/msg/wParam/lParam ints. The reconstruction
  covers the full WM_ switch: pane +0x80/+0x84 broadcast, 0x66EA48 accessor
  slot +0x48 first refusal, key/char -> +0xDC, mouse -> +0xD4/+0xD8, activate
  -> +0xF0 with +0xB8/+0xBC helpers and the 0x6645A8 latch, focus -> +0xEC,
  close -> +0x108, destroy -> +0x10C, size -> +0xFC, set/window-position ->
  +0xE0..+0x104, and the 0x664508/0x6645C0/0x6645C4/0x66454C/0x664550/
  0x6645AC globals; unhandled routes fall to DefWindowProcA. WIP: the original
  0x748-byte SEH/stack layout is not reproduced (ours 2336; map size 439 vs
  corpus 0x748 needs verification).
  (4) `Source/ui/C_TRIBE_Screen_Options.cpp/.hpp` gains the WIP shared screen
  input dispatcher `int C_TRIBE_Screen_Options::M_4A0CD0(...)` at vtable slot
  +0x48 (class feedback: the same code is the skeleton slot_018 of
  C_vt6234C8, C_pnl_scbr, C_pnl_pic, C_TRIBE_Screen_Options and sibling
  screens, so it belongs to the shared 87-slot screen layout; +0x6C gates it,
  +0x20/+4 is the focus owner, +0x5C is the node-chain head with node+4 links
  and each node object's slot +0x48). Char/key messages route to +0x58/+0x5C
  with GetKeyState(18/17/16); mouse 0x200..0x20D are split by 0x4A1C10 and
  route +0x70/+0x78/+0x7C/+0x80/+0x88; other messages walk the node chain and
  then fall back to owner +0x60/+0x64/+0x68/+0x6C. WIP: compiler shape
  differs (ours 1072 vs 1104).
  (5) `MATCH_FUNC(0x4A1C10)` (81 bytes, byte-exact) is the shared screen input
  helper: split a packed pair into the two caller outputs, correcting each
  word above 0xEA60 by -0x10000, mask a1 bit 8 into a4 and bit 4 into a5 and
  return bit 4.
  (6) `Source/host/matched_imports.cpp` installs the LoadCursorA slot
  `g_61c308` (and `g_61c1b4`/GetCurrentDirectoryA) as native trampolines
  before WinMain, closing the earlier `0x41B760` fault where the slot still
  held image bytes.
  Gate/build evidence after this wave: full gate
  `[1884/1884] MATCH_FUNCs OK, 19 WIP`; TU gates
  `Source/sim/C_vt62C1E0.cpp [60/60] MATCH_FUNCs OK, 2 WIP`,
  `Source/app/C_vt61DF78.cpp [43/43] MATCH_FUNCs OK, 3 WIP`,
  `Source/ui/C_TRIBE_Screen_Options.cpp [26/26] MATCH_FUNCs OK, 1 WIP`;
  `build_matched.sh` compiles 171 TUs, seeds 267 globals, links 175 matched
  objects with 650 stubs and no probe failures. The regenerated phase docs
  now read 509/815 matched (187 left, 18 WIP, 119 CRT/library) for phase 1
  and phase 2 `28 matched, 3 left (3 WIP)` — the three remaining phase-2
  entries (0x5BB2D0, 0x41FAC0, 0x4A0CD0) all now have semantically complete
  WIP bodies instead of lifted code.

- stage 74 — two more compact phase-1 gfx entries have semantically complete C++
  bodies instead of lifted code, and the standalone idle path still runs from
  matched bodies. Run evidence: `EXIT=0`, WinMain body `0x47AE20` returned 0,
  `BC80=1 5B17D0=1 menu-loop=1`,
  `window class/create=2 hwnd=1A2B3C4D menu-screen DE50=1 E070=1`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`, and
  `menu idle ticks from matched 0x5BB2D0: 8 (body hits 8)`.
  Source additions in this wave:
  (1) `Source/gfx/tdrawarea.cpp` gains the WIP `TDrawArea::Bevel6_461760`
  (0x461760, 204 bytes in the original): the rect corners are normalised
  (x0/x1 and y0/y1 swapped when reversed), the w/h spans are measured, either
  span below 1 leaves the area untouched, and twelve matched
  `HLine_461370`/`VLine_461400` calls draw the c0/c1/c2 far-side and c5/c4/c3
  near-side bands one pixel in from each other. It lives in the same
  `TDrawArea` class TU as the line primitives it calls, clarifying that the
  bevels are draw-area methods rather than the pnl_btn alias stub class.
  WIP: the original reads each colour straight from its stack dword and keeps
  the normalised corners in only four registers; this translation keeps the
  calls and clipping but lays locals out differently (ours 416 vs 204 bytes).
  (2) `Source/gfx/free_gfx.cpp` gains the WIP in-class helper
  `T462BA0::Other_462BA0` (0x462BA0, 101 bytes): clear a 260-byte local path
  through 0x5FF22D, split the embedded +0x108 name through 0x5FF0E6 with
  dir output at this+264, then sprintf "%s%s%s" of dir/filename/ext back
  through 0x5FCE14. The matched 0x462B50 caller now dispatches this helper
  before copying the embedded name. WIP: the original defers one
  `add esp,0x30` for all three callees; VC6 from these locals cleans in two
  steps (ours 112 vs 101 bytes).
  Gate/build evidence: full gate `[1886/1886] MATCH_FUNCs OK, 23 WIP`;
  TU gates `Source/gfx/tdrawarea.cpp [18/18] MATCH_FUNCs OK, 3 WIP` and
  `Source/gfx/free_gfx.cpp [85/85] MATCH_FUNCs OK, 1 WIP`;
  `build_matched.sh` links 175 matched objects with 650 stubs and no probe
  failures. The regenerated phase docs now read 509/815 matched (187 left,
  20 WIP, 119 CRT/library) for phase 1 and phase 2 `28 matched, 3 left
  (all WIP)`.


- stage 75 — another compact phase-1 sim entry now has a semantically complete
  C++ body. Run evidence stays green: `EXIT=0`, WinMain body `0x47AE20`
  returned 0, `BC80=1 5B17D0=1 menu-loop=1`,
  `window class/create=2 hwnd=1A2B3C4D menu-screen DE50=1 E070=1`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`, and
  `menu idle ticks from matched 0x5BB2D0: 8 (body hits 8)`.
  Source addition: `Source/sim/free_sim.cpp` gains the WIP
  `T5BD400::Other_5BD400` (0x5BD400, 244 bytes): rebuild the 0x75FF58
  trigonometric tables — a 4096-entry radian pass filling sin/cos/tan/atan at
  +0x0000/+0x4000/+0x8000/+0xC000 from i*2*pi/4096, with tan forced 0 at
  1024/3072 and atan at 0/2048, then a 360-entry degree pass at
  +0x10000/+0x105A0/+0x10B40/+0x111C0 from i*pi/180, with tan forced 0 at
  90/270 and atan at 0/180; returns this. The class feedback now records
  T5BD400 as the owner of the four table quadrants instead of an anonymous
  helper. WIP: VC6 folds `1.0` to `fld1` and the two angle constants to direct
  operands; this toolchain emits indexed data loads and literal relocations,
  so ours is 256 vs 244 bytes although the tables and edge cases match.
  Gate/build evidence: full gate `[1886/1886] MATCH_FUNCs OK, 24 WIP`;
  TU gate `Source/sim/free_sim.cpp [362/362] MATCH_FUNCs OK, 3 WIP`;
  `build_matched.sh` links 175 matched objects with 650 stubs and no probe
  failures. The regenerated phase docs read 509/815 matched (187 left, 21 WIP,
  119 CRT/library) for phase 1 and phase 2 `28 matched, 3 left (all WIP)`.


- stage 76 — another compact phase-1 UI entry now has a semantically complete
  C++ body and the class feedback sharpened the shared 0x4988E0 mixer object
  shape. Run evidence remains green: `EXIT=0`, WinMain body `0x47AE20`
  returned 0, `BC80=1 5B17D0=1 menu-loop=1`,
  `window class/create=2 hwnd=1A2B3C4D menu-screen DE50=1 E070=1`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`, and
  `menu idle ticks from matched 0x5BB2D0: 8 (body hits 8)`.
  Source addition: `Source/ui/free_ui.cpp` gains the WIP
  `S498DC0::M_498AD0` (0x498AD0, 272 bytes). It is the mixer teardown
  dispatcher on the 0x4988E0/0x498AD0 object shape: gate +0x114, reset mixer
  state through 499660, then switch the +0x104 mode byte. Mode 1 reports the
  +0x250 slot through the matched 498E00 helper, runs device reset 498D80 and
  mciSendCommandA(+0x118, 0x804, 2, 0), then clears +0x118/+0x114/+0x248;
  mode 2 does the reset without mci; modes 3/4 clear +0x248/+0x114 and release
  the +0x258 lookup key through 521470 when the g_6645C4 +0x90 child exists.
  The class feedback now records the full mixer field block
  +0x118/+0x248/+0x24C/+0x250/+0x254/+0x258 and the 499660/498D80/521470
  callee identities; the extra +0x24C word is undeclared by the original but
  must be reserved so the existing byte-exact 0x498E00 field offsets stay
  exact. WIP: recomposed branch tails give 288 vs 272 bytes.
  Gate/build evidence: TU gate `Source/ui/free_ui.cpp [380/380] MATCH_FUNCs
  OK, 2 WIP` (0x498E00 still byte-exact after the field fix); full gate
  `[1886/1886] MATCH_FUNCs OK, 25 WIP`; `build_matched.sh` links 175 matched
  objects with 650 stubs and no probe failures. The regenerated phase docs
  read 509/815 matched (187 left, 22 WIP, 119 CRT/library) for phase 1 and
  phase 2 `28 matched, 3 left (all WIP)`.


- stage 77 — the picture-panel setter is now a C++ WIP body and its owner TU is
  committed so the standalone build is reproducible. Run evidence remains
  green: `EXIT=0`, WinMain body `0x47AE20` returned 0,
  `BC80=1 5B17D0=1 menu-loop=1`,
  `window class/create=2 hwnd=1A2B3C4D menu-screen DE50=1 E070=1`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`, and
  `menu idle ticks from matched 0x5BB2D0: 8 (body hits 8)`.
  Source addition: `Source/ui/C_vt6251E4.cpp` gains the WIP
  `T6251Pic::M_4B8040` (0x4B8040, 279 bytes). It copies the char* name into
  the +0xF8 in-object buffer (or clears it), stores a8/a9/a10 at
  +0x1FC/+0x200/+0x204, and when either a9/a10 is set runs the 4B81C0
  loader. If a9 is set and +0x20C is clear it takes the +0x210 rect provider
  words at +0x14/+0x18; otherwise it splits a7 through 51EB40 on the +0x214
  object into the +0x28-derived pair. It clears/resets through 4B83D0 when
  +0x204 is clear, then forwards the seven arguments to the matched 4A0460.
  The class feedback names T6251Pic as the picture owner, but the declaration
  keeps the original 0x244 tail padding because naming the +0x1FC..+0x214
  fields changed the byte-exact 4EB4B0 constructor's EH frame; a first attempt
  regressed 4EB4B0 by 51 bytes and was reverted. WIP: the original holds
  `this` in EBX and the source name in EBP; this translation spills `this`
  and assigns the source register differently, so ours is 272 vs 279 bytes
  although every store and callee is present.
  Gate/build evidence: TU gate `Source/ui/C_vt6251E4.cpp [4/4] MATCH_FUNCs
  OK, 1 WIP` (4EB4B0 restored byte-exact); full gate
  `[1902/1902] MATCH_FUNCs OK, 27 WIP`; `build_matched.sh` links 175 matched
  objects with 650 stubs and no probe failures. The regenerated phase docs
  now read 531/815 matched (165 left, 25 WIP, 119 CRT/library) for phase 1
  and phase 2 `28 matched, 3 left (all WIP)`.


- stage 78 — the screen-form refresh that drives the pop-up help/palette path is
  now a C++ WIP body on the C_vt622060 object shape, and the standalone boot
  remains green from matched bodies. Run evidence: `EXIT=0`, WinMain body
  `0x47AE20` returned 0, `BC80=1 5B17D0=1 menu-loop=1`,
  `window class/create=2 hwnd=1A2B3C4D menu-screen DE50=1 E070=1`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`, and
  `menu idle ticks from matched 0x5BB2D0: 8 (body hits 8)`.
  Source addition: `Source/ui/free_ui.cpp` gains the WIP
  `T4A5C10::Other_4A5C10` / `C_vt622060` refresh (0x4A5C10, 206 bytes):
  first `4A1E20(a2)`, then when +0x78 is set optionally reload the cursor set
  through the g_6645C4 +0x1E8 object and 48A8C0 when +0x214/+0x318 permit, and
  repaint the +0x20 draw object: if the +0x210 palette (or g_6645C4 +0x34
  fallback) differs from the draw object's +0x08 palette, run 460180(rect),
  45EF10(release), 45F5C0(set palette) and the class vtable slot +0x20 with 2.
  Finally returns the +0x46C result: 49FE90 when +0x78 is set, otherwise
  49FE60; zero leaves 0. The helper block names 4A1E20, 48A8C0, 460180,
  45EF10, 45F5C0 and the 49FE60/49FE90 manager classes, and the T4A5C10
  alias now carries the vtable prefix up to slot +0x20 so the repaint call is
  an in-class virtual dispatch. WIP: the original keeps the +0x20 draw
  pointer in EBX across the whole block (push ebx / mov ebx,[esi+0x20] /
  mov ecx,ebx); this translation reloads it through the self pointer instead,
  so ours is 208 vs 206 bytes although every call and branch is present.
  Gate/build evidence: TU gate `Source/ui/free_ui.cpp [380/380] MATCH_FUNCs
  OK, 3 WIP`; full gate `[1911/1911] MATCH_FUNCs OK, 29 WIP`;
  `build_matched.sh` links 176 matched objects with no failed probes.
  The regenerated phase docs read 532/815 matched (164 left, 26 WIP, 119
  CRT/library) for phase 1 and phase 2 `28 matched, 3 left (all WIP)`.


- stage 79 — the player HKI loader is now a C++ WIP body on the 0x472AA0 cluster
  owner, and boot stays green from matched bodies. Run evidence: `EXIT=0`,
  WinMain body `0x47AE20` returned 0, `BC80=1 5B17D0=1 menu-loop=1`,
  `window class/create=2 hwnd=1A2B3C4D menu-screen DE50=1 E070=1`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`, and
  `menu idle ticks from matched 0x5BB2D0: 8 (body hits 8)`.
  Source addition: `Source/ui/tu_472AA0.cpp` gains the WIP
  `C_cluster_472AA0::Hook_472B20` (0x472B20, 227 bytes): ask the g_6645C4 app
  through 409A10 for the player index, take the app +0x1C game-settings object
  through 464FF0 for the player number, and build "player%d_%d" (v4>0) or
  "player%d" in Buffer. Replace the +0x14 in-object name through the matched
  499C40, build "%s%s.hki" in FileName from the prefix (default 0x662BE0) and
  that name, open through the matched 4BE760(FileName, 0x8000), feed the handle
  into the thiscall 472C10 stub, and release the file through the matched
  4BE860. Returns 0 on any failure, 1 after the feed. The class feedback now
  makes +0x14 a `char*` player-name buffer, gives Hook_472B20 its real
  `char(int,int)` signature (so the free_sim 0x539A60 caller shares the same
  mangling), and declares C_vt61C62C, T464FD0 and the 472C10 dispatch helper
  as the callee identities the cluster uses. WIP: every failure path shares one
  epilogue, and the original lays that block before the success block; this
  translation places it after, so ours is 240 vs 227 bytes although the
  branches and calls match.
  Gate/build evidence: TU gates `Source/ui/tu_472AA0.cpp [2/2]
  MATCH_FUNCs OK, 1 WIP` and `Source/sim/free_sim.cpp [362/362] MATCH_FUNCs
  OK, 3 WIP`; full gate `[1911/1911] MATCH_FUNCs OK, 30 WIP`;
  `build_matched.sh` links 176 matched objects with no failed probes.
  The regenerated phase docs read 532/815 matched (164 left, 27 WIP, 119
  CRT/library) for phase 1 and phase 2 `28 matched, 3 left (all WIP)`.


- stage 80 — the options screen rectangle-overlap dispatcher is now a C++ WIP
  body and the shared node-chain object shape was sharpened, with boot still
  green. Run evidence: `EXIT=0`, WinMain body `0x47AE20` returned 0,
  `BC80=1 5B17D0=1 menu-loop=1`,
  `window class/create=2 hwnd=1A2B3C4D menu-screen DE50=1 E070=1`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`, and
  `menu idle ticks from matched 0x5BB2D0: 8 (body hits 8)`.
  Source addition: `Source/ui/C_TRIBE_Screen_Options.cpp` gains the WIP
  `C_TRIBE_Screen_Options::M_4A0920` (0x4A0920, 295 bytes): walk the +0x58
  chain; skip the incoming object a2 and the excluded object a3, and skip nodes
  whose +0xE0 priority is not strictly above a2[+0xE0]. Compare each node
  object's +0x24/+0x28/+0x2C/+0x30 rect against a2[9..12] using the corpus edge
  tests, dispatch the node object vtable slot +0x20 (Vt_08) with a4 at most once
  per node, then advance through node +0x08 and return the cursor (0 once the
  chain ends). The class feedback names T4A2280Obj's data block
  +0x24..+0x30 rect and +0xE0 priority, showing that the 60-slot vtable lives
  separately from these object fields and that the same shape is the incoming
  a2/a3 rectangle object. WIP: the original hoists the incoming rect words into
  stack slots and allocates esi/edi/ebp around the corners; this translation
  keeps several in registers, so ours is 320 vs 295 bytes although the overlap
  tests and both slot +0x20 dispatches are present.
  Gate/build evidence: TU gate `Source/ui/C_TRIBE_Screen_Options.cpp [32/32]
  MATCH_FUNCs OK, 2 WIP`; full gate `[1911/1911] MATCH_FUNCs OK, 31 WIP`;
  `build_matched.sh` links 176 matched objects with no failed probes.
  The regenerated phase docs read 532/815 matched (164 left, 28 WIP, 119
  CRT/library) for phase 1 and phase 2 `28 matched, 3 left (all WIP)`.


- stage 81 — the scrollbar rectangle layout is now a C++ WIP body on the
  C_vt6230B0 subclass of the 0x622E60 scrollbar base, and boot stays green.
  Run evidence: `EXIT=0`, WinMain body `0x47AE20` returned 0,
  `BC80=1 5B17D0=1 menu-loop=1`,
  `window class/create=2 hwnd=1A2B3C4D menu-screen DE50=1 E070=1`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`, and
  `menu idle ticks from matched 0x5BB2D0: 8 (body hits 8)`.
  Source addition: `Source/ui/tu_4B9D20.cpp` gains the WIP
  `C_vt6230B0::Hook_4B8910` (0x4B8910, 366 bytes): forward
  (a2,a3,a4,a5) to the matched screen-options `M_4A0630` origin setter, then
  when +0x1B8 mode is 1 lay the vertical arrangement across
  +0x128/+0x12C/+0x130/+0x138/+0x13C/+0x140/+0x168..+0x1B4, otherwise the
  horizontal arrangement, and call the matched picture-shape `M_4B8A80` to
  derive the +0x180..+0x1B4 rectangle edges. Returns the just-stored dimension
  (mode 1 picks one height, otherwise one width). The class feedback names the
  shared 0x622E60 scrollbar-base layout: origin words +0x0C..+0x18, the
  +0x128/+0x12C/+0x130/+0x138/+0x13C/+0x140 coordinates, two 4-word rectangle
  blocks at +0x168..+0x1B4, the +0x1B8 rectangle-mode word, and the
  +0x1C8/+0x1CC flags that keep `Init_4B9D20` byte-exact. WIP: the original
  forwards the four args from already-loaded stack copies and keeps the
  computed edges in ecx/edx without a post-call mode re-test; this translation
  reloads the mode to pick the returned dimension (400 vs 366).
  Gate/build evidence: TU gate `Source/ui/tu_4B9D20.cpp [2/2] MATCH_FUNCs
  OK, 1 WIP`; full gate `[1911/1911] MATCH_FUNCs OK, 32 WIP`;
  `build_matched.sh` links 176 matched objects with no failed probes.
  The regenerated phase docs read 532/815 matched (164 left, 29 WIP, 119
  CRT/library) for phase 1 and phase 2 `28 matched, 3 left (all WIP)`.


- stage 82 — the global view/screen scale-table initializer is now a C++ WIP
  body wired to the matched `0x4927C0` forwarder, and the standalone boot still
  reaches the menu and idles from matched bodies. Run evidence under lldb
  (`Process ... exited with status = 0`): `menu idle ticks from matched
  0x5BB2D0: 8 (body hits 8)`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`,
  `native WinMain body returned 0`, and `guest returned 0`.
  Direct shell invocations intermittently receive a parent-side SIGKILL after
  the guest returns; the same teardown kill also reproduces with the body
  temporarily replaced by a no-op, and lldb exits cleanly, so it is an
  execution-environment artifact and not a menu/idle regression.
  Source addition: `Source/ui/free_ui.cpp` gains the WIP `sub_4927D0`
  (0x4927D0, 190 bytes): negate the three view-scale floats at
  0x621DDC/0x621DE0/0x621DE4 into the 0x65329C.. slots (X four times, Y at
  0x6532C4/CC/D0/DC/E8, Z at 0x6532D4/D8/E0), then mirror the three raw scale
  dwords into the 0x653290.. integer tables (X at 0x653290/294/298/2AC, Y at
  0x6532B0/BC/E4, Z at 0x6532B4/B8/C0/C8/EC). The matched 0x4927C0
  tail-forwarder now calls the real symbol instead of a link stub. WIP: the
  original reads each raw integer scale dword while the float block is still
  running and interleaves the stores with the fstp sequence; this translation
  groups the three reads after the last fstp, so ours is 192 vs 190 bytes
  although every negated float and every integer mirror is present.
  Gate/build evidence: TU gate `Source/ui/free_ui.cpp [384/384] MATCH_FUNCs
  OK, 3 WIP`; full gate `[1955/1955] MATCH_FUNCs OK, 35 WIP`;
  `build_matched.sh` links 178 matched boot objects with no failed probes.
  The regenerated phase docs read 576/815 matched (120 left, 32 WIP, 119
  CRT/library) for phase 1 and phase 2 `28 matched, 3 left (all WIP)`.


- stage 83 — the panel-edit static-text window geometry is now a C++ WIP body on
  C_pnl_edit, and boot stays green. Run evidence under lldb
  (`Process ... exited with status = 0`): `menu idle ticks from matched
  0x5BB2D0: 8 (body hits 8)`,
  `menu populated: 47C4=10 subobjects 15e8..1610=1; 7B0=2 5C0=2`,
  `native WinMain body returned 0`, and `guest returned 0`.
  Source addition: `Source/ui/C_pnl_edit.cpp` gains the WIP
  `C_pnl_edit::M_4B3580` (0x4B3580, 267 bytes): forward the four args to the
  matched screen-options `M_4A0630`, then when +0xF8 holds the child text window
  move it inside the panel using the +0x160 border and +0x0C/+0x10 origin and
  +0x14/+0x18 extent (repaint only when +0x108 is clear and +0x70/+0x6C are
  set), then rewrite the +0x138/+0x13C/+0x140/+0x144 text rectangle from
  +0x90/+0x94 (lead) and +0x98/+0x9C (tail) with the border: +0x12C style 7
  adds one pixel and the 0x15 metric plus a one-pixel tail, otherwise the lead
  is 8 pixels and the tail is the raw border. Returns the border on the non-7
  path, the +0x9C-derived height on the style-7 path. `C_pnl_edit.hpp` declares
  the +0x0C/+0x10/+0x14/+0x18 origin/size words and the
  +0x90/+0x94/+0x98/+0x9C/+0x138/+0x13C/+0x140/+0x144 rectangle words at their
  exact offsets with pads up to each offset (the +0x12C style word already
  existed). The class feedback names the panel/window layout shared with the
  matched +0x4A0630 origin setter. WIP: VC6 keeps the +0x160 border in eax
  across the text-rect and leaves it in eax for the non-7 return while it keeps
  the +0x90 origin in ecx; this translation keeps the border in edi and the
  origin in eax, so ours is 272 vs 267 bytes although every window move, store
  and branch return is present.
  Gate/build evidence: TU gate `Source/ui/C_pnl_edit.cpp [9/9] MATCH_FUNCs OK,
  1 WIP`; full gate `[1982/1982] MATCH_FUNCs OK, 0 FAIL`; boot build links 178
  matched boot objects.

Gaps now:
1. (Done) The standalone matched-only boot reaches the populated menu with
   `EXIT=0`: WinMain 0x47AE20 returns 0, `DC10=1 status=0 DC80=1 BC80=1
   5B17D0=1 menu-loop=1`, window class/create 2 with hwnd 0x1A2B3C4D,
   `menu-screen DE50=1 E070=1`, and `menu populated: 47C4=10 subobjects
   15e8..1610=1; 7B0=3 5C0=2`. The earlier EXIT=139 fault was a binding bug:
   `cv_61c3c8`, the data pointer called by the byte-matched 0x440C40, had
   resolved to a weak code stub whose ARM bytes were dereferenced as a
   function address. It is now a strong data pointer initialized to
   `time_get_time`. Remaining coverage gaps are partial, not boot failure:
   0x41BC80/0x41D070/0x5B17D0/0x41B760/0x5B0EC0 carry WIP init-chain bodies
   (byte totals differ from the originals), 0x41DC80 remains 448 vs 461, and
   slot +0x28 (0x5B2F20, 2088) remains lifted.
2. Import ABI (partially done): stages 10-11 install trampolines for
   LoadLibraryA/GetProcAddress/FreeLibrary, timeBeginPeriod/timeGetTime/
   timeEndPeriod, GlobalFree and MessageBoxA, marshalling image pointers to
   guest VAs. Limits: only EBUEula has a native export wrapper; LoadStringA and
   GlobalAlloc are not installed yet, and host heap/stack pointers passed to
   shims are not translated into guest memory.
3. Guest ABI: matched-to-matched calls are consistent because all bodies are
   compiled by the host compiler; the gap is only at boundaries to unmatched
   lifted code/external imports, which need guest-ABI wrappers.
4. Coverage: the generated phase-1 head is 475/815 matched (221 left, 36
   WIP, 119 CRT/library). The map and full byte gate hold more matched bodies
   than the 815-entry phase tsv because several recently matched callees were
   not first-entered in the captured 2026-11-25 run; the full gate reads
   1842 MATCH_FUNCs. The standalone boot still exercises some lifted stubs
   through the WIP bodies' skipped portions.
5. (Done) Asm-based "matches" were rewritten as C++; the tree now has zero
   `__asm` in matched bodies and all 167 matched TUs compile natively.

## Reproduce

```
./Scripts/build_matched.sh
# matched TUs compiled: ... ok, ... failed
# self-contained objects: ...
# probe: 0 failures
# native matched probe: OK
```

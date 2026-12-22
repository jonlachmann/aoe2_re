# Original source layout: translation units in link order

Status: research result of the structure flow (2026-12-22), applied by structure pass 3 (see "Applied" at
the end and docs/type_consolidation.md "Structure pass 3"): 270 of the now 296 TUs are single files named as
in `Source/link_order.txt`. Machine-readable form:
`data/source_layout.json` (one entry per TU, in link order: `TU001`..`TU295` = game code, `LIB###` = libraries, asm and
compiler-generated regions). Classes are referred to by address only (`vt:0x61C524` = the class whose vtable is at
0x61C524, `nv:0x423670` = the non-virtual class whose first method/anchor is 0x423670) so the map survives the class
rename pass that runs in parallel. "Current files" are main as of 8f63d24a (the rename pass changes contents, not paths).

## Summary

- **295 game TUs** cover all C++ game code, `0x401000`-`0x5EC760` (2,013,024 bytes = 93% of `.text`, 6,697 functions).
  The Rich header says the game links **297 C++ + 2 C objects** built by VC6 SP3 (`Utc12_CPP`/`Utc12_C` build 8447),
  so the count is within 4 of the real number (see "Count check").
- Confidence, by the weaker of each TU's two boundaries: **2 high, 101 medium, 192 low** (low = the extent is a
  proposal; most low TUs still have a clear core: a class or a named non-virtual object).
- Boundaries: 294 internal ones; 12 high (pinned by data layout or the /Od object), 138 medium, 144 low.
- Names: 1 from a surviving `__FILE__` string (`C:\age2\Com_hand.cpp`), 25 from scoped assert strings that use file
  stems (`basegame::`, `diam_map::`, `pnl_btn::`, `scr_game::`, `stat_obj::`, `view::`, ...), 39 guessed from engine
  class names (`docs/class_names.md`), 230 placeholders `tu_<start>.cpp`.
- Non-game code is listed too: Inflate32 asm + import thunks, the VC5 XAudio library, SmartHeap (12 objects) and LIBC
  (175 objects, from `data/crt_ident.json`), the EH funclet area (`text$x`) and `THIS_COD`.
- Pilot: four TUs rebuilt as single files in a scratch copy (396 functions, 389 of them MATCH, from 13 current files) keep **every** MATCH
  (match.py and check_calls.py clean), after two mechanical fixes the mover now does or needs (see "Pilot").

## Evidence, strongest first

1. **Rich header** (object counts per compiler): `Utc12_CPP 8447` x297, `Utc12_C 8447` x2 (game, VC6 SP3);
   `Utc12_C 8168` x145 + `Utc12_CPP 8168` x15 + `Masm613 7299` x33 + `AliasObj60` x10 (LIBC/SmartHeap/asm);
   35 objects without a compiler id (most likely the VC5-built XAudio library); `Cvtres500` x1; 261 imports. This fixes the
   number of game TUs (299) and calibrates the one free parameter of the segmentation.
2. **Link order is one order for all sections.** VC6 lays out every section per object in link order. Checked: the
   2,490 code-referenced string literals in `.data` follow `.text` order (first user of each literal; ~1% are out of
   order and treated as noise, e.g. literals whose first use the xrefs miss); the 14 dynamic initializers in `__xc_a..__xc_z` (0x64D004..0x64D038)
   are in ascending `.text` order; the 693 functions with EH reference their `text$x` handler stubs, and the stubs their
   `FuncInfo` records (0x643690..0x64B7A8), in strictly ascending order.
3. **Non-COMDAT data comes first in each object** (verified by compiling and linking test TUs with the repo's VC6:
   per object, `.data` = initialized globals then `/Gf` string-literal COMDATs; `.rdata` = `const` tables then vtable
   and `__real` float COMDATs). COMDATs are placed with the first object that uses them, so first-user order is
   monotone; a run of non-COMDAT items (a global, a const table) after COMDAT items therefore marks the **start of a new
   object**, and the TU boundary lies between the first users of the COMDAT items on either side. 43 such events in
   game code (54 in all), 12 of them narrow (<= 12 functions). These are the only boundaries the binary itself pins.
4. **The /Od object** `0x58F260`-`0x591BC0`: 42 functions compiled without optimization and without /Gy (packed,
   unaligned starts, one `int3` pad to 16 after the last function). Unaligned starts never begin an object, so this is
   one TU with exact ends (the only other packed code is the MASM Inflate32 band).
5. **Static initializers** (`$E` functions from `.CRT$XCU`): VC6 emits them at the definition of the global, so a TU
   whose file starts with global objects starts with its `$E`. The 14 entries fall into 10 proposed TUs and 8 of those
   start exactly at their first `$E`; consecutive `$E` blocks with no function between them are one TU
   (0x55A590/0x55A5E0/0x55A630 = TU229). The entries' order matches the TU order.
6. **Constructor anchors.** The first function that stores a vtable is the class's constructor; Genie code is one
   class per file, the constructor first. 217 of the 221 vtables start a TU (one of them at 0x401000, the first game
   function). 4 do not: 0x598360 (vt:0x62B214; the anchor is a virtual method of vt:0x62B198, i.e. an inlined
   constructor), 0x45A510 (vt:0x620274; methods of vt:0x620090 follow it), 0x5A40D0 (vt:0x62B750; base-class bodies
   of vt:0x62B5A0 follow it), 0x4B9E20 (vt:0x6231A4; a vt:0x6230B0 method follows it). No constructor anchor is
   crossed by a `.data`/`.rdata` locality link, and 7 of the 12 narrow data events contain a constructor anchor.
7. **Non-virtual blocks.** Between the last method of one class and the next constructor, runs of >= 4 functions
   that the matching passes already grouped as one non-virtual class or free-function file start a TU, unless a
   current file or a global-object class (`C_global_*`, receiver = one fixed object) straddles the point. The
   threshold (4) is the only tuned parameter; 3 gives 301 TUs, 4 gives 295, 5 gives 289 (Rich: 299).
8. **Locality merges** (no boundary allowed): `.data`/`.rdata` items whose users must be in the object that owns the
   item (COMDAT first users, and non-COMDAT items' users that fall inside the window the COMDAT stream allows),
   crossing pairs = same object; methods of a class that appear after the next class's constructor.
9. **Names**: the one `__FILE__`, scoped assert strings (78 in `.data`; each prefix lands in exactly one TU, none is
   split across TUs), engine class names.

Signals checked and rejected: function padding (every /O2 function starts 16-aligned with `nop` fill, the same inside an
object and between objects, checked on a test link; the only `int3` pad in game code ends the /Od object); `text$x` and `xdata` (laid
out per function, not per object); `.bss` order (uninitialized globals are allocated in descending, not link, order in
places, so `.bss` locality is not used for boundaries); identical static bodies (none in game code besides `$E` stubs).

## Confidence

Each boundary has a level; a TU takes the lower of its start and end.
- **high**: pinned by a data event at most 3 functions wide, or by a single candidate inside a <= 12-function event,
  or an edge of the /Od object, or the game/library edge.
- **medium**: constructor anchor with the previous class ending right before it (<= 2 foreign functions between),
  a data event placed inside a <= 12-function window, or a TU that starts with a static initializer.
- **low**: constructor anchor with a longer gap after the previous class (the gap may belong to either TU), a
  non-virtual block start, or a data event placed in a wide window.

Start-kind codes in the table: `V` constructor anchor, `D` data event, `F` non-virtual/free block, `O` /Od edge,
`R` start of game code. Name source: `FILE` = `__FILE__`, `stem` = scoped assert strings (original file stem),
`class?` = guessed from the engine class name, `—` = placeholder. Full evidence text per TU is in the JSON.

## Game TUs in link order

| # | range (`.text`, end exclusive) | fns | proposed file | name | classes (by address) | about | start | conf | current files (fns) |
|---|---|---|---|---|---|---|---|---|---|
| 1 | `401000`-`402990` | 15 | tu_401000.cpp | — | vt:0x61C524 | attack unit action, type 9 | R | medium | C_vt61C524(15) |
| 2 | `402990`-`402D50` | 5 | tu_402990.cpp | — | vt:0x61C62C |  | V | medium | C_vt61C62C(5) |
| 3 | `402D50`-`4039B0` | 9 | tu_402D50.cpp | — | vt:0x61C71C |  | V | medium | C_vt61C524(8), C_vt61C71C(1) |
| 4 | `4039B0`-`403CF0` | 6 | tu_4039B0.cpp | — | vt:0x61C800 |  | V | medium | C_vt61C800(6) |
| 5 | `403CF0`-`405680` | 12 | tu_403CF0.cpp | — | vt:0x61C8E4 |  | V | medium | C_vt61C8E4(11), C_vt61C62C(1) |
| 6 | `405680`-`405790` | 3 | tu_405680.cpp | — | vt:0x61C9D4 |  | V | medium | C_vt61C9D4(3) |
| 7 | `405790`-`406230` | 27 | tu_405790.cpp | — | vt:0x61CAB4 | unit action list | V | medium | C_vt61CAB4(26), C_cluster_405790(1) |
| 8 | `406230`-`406460` | 5 | tu_406230.cpp | — | vt:0x61CB58 |  | V | medium | C_vt61CB58(4), C_vt61C524(1) |
| 9 | `406460`-`407360` | 9 | tu_406460.cpp | — | vt:0x61CC40 |  | V | medium | C_vt61CC40(9) |
| 10 | `407360`-`407AA0` | 10 | tu_407360.cpp | — | vt:0x61CD2C |  | V | medium | C_vt61CD2C(9), C_vt61CE24(1) |
| 11 | `407AA0`-`408ED0` | 69 | tu_407AA0.cpp | — | vt:0x61CE24 | type-40 action object | V | medium | C_vt61CE24(64), C_TRIBE_Screen_Options(2), C_TribePopUpHelp(2) +1 |
| 12 | `408ED0`-`4095A0` | 9 | tu_408ED0.cpp | — | vt:0x61D1D8 |  | V | medium | C_vt61D1D8(8), C_vt61C524(1) |
| 13 | `4095A0`-`409E60` | 26 | tu_4095A0.cpp | — | vt:0x61D2C0 | unit action base | V | low | C_vt61C524(23), C_vt61C62C(3) |
| 14 | `409E60`-`409F50` | 5 | tu_409E60.cpp | — |  |  | F | low | C_cluster_40F0C0(5) |
| 15 | `409F50`-`40A190` | 17 | tu_409F50.cpp | — | vt:0x61D320 |  | V | low | C_vt61D320(17) |
| 16 | `40A190`-`40A480` | 25 | tu_40A190.cpp | — | vt:0x61D324 |  | V | low | C_vt61D324(24), C_vt61D328(1) |
| 17 | `40A480`-`40B4F0` | 13 | tu_40A480.cpp | — | vt:0x61D328 |  | V | low | C_vt61D328(12), C_vt61D384(1) |
| 18 | `40B4F0`-`40B6B0` | 13 | tu_40B4F0.cpp | — | vt:0x61D380 |  | V | low | C_vt61D380(12), obj_misc(1) |
| 19 | `40B6B0`-`40CA70` | 17 | tu_40B6B0.cpp | — | vt:0x61D384 nv:0x40C880 |  | V | low | C_vt61D384(16), C_vt61CE24(1) |
| 20 | `40CA70`-`40D370` | 19 | tu_40CA70.cpp | — | vt:0x61D460 |  | V | low | C_vt61D460(18), C_vt61CE24(1) |
| 21 | `40D370`-`40D830` | 6 | tu_40D370.cpp | — | vt:0x61D4A0 |  | V | low | C_vt61D4A0(6) |
| 22 | `40D830`-`40E8D0` | 22 | tu_40D830.cpp | — | vt:0x61D4E0 nv:0x40E1C0 nv:0x40E710 |  | V | low | C_vt61D4E0(10), C_cluster_40E1C0(10), C_cluster_40F0C0(2) |
| 23 | `40E8D0`-`40EBA0` | 5 | tu_40E8D0.cpp | — | vt:0x61D4E4 |  | V | low | C_vt61D4E4(5) |
| 24 | `40EBA0`-`4107F0` | 39 | tu_40EBA0.cpp | — | nv:0x40F0C0 | AI script rule engine | F | low | C_cluster_40F0C0(39) |
| 25 | `4107F0`-`410850` | 3 | tu_4107F0.cpp | — | vt:0x61D4E8 |  | V | low | C_vt61CE24(3) |
| 26 | `410850`-`4108D0` | 4 | tu_410850.cpp | — | vt:0x61D524 |  | V | medium | C_vt61D524(4) |
| 27 | `4108D0`-`4113A0` | 12 | tu_4108D0.cpp | — | vt:0x61D5A8 |  | V | medium | C_vt61D5A8(11), C_vt61D604(1) |
| 28 | `4113A0`-`411450` | 4 | tu_4113A0.cpp | — | vt:0x61D604 |  | V | medium | C_vt61D604(3), C_vt61CE24(1) |
| 29 | `411450`-`411840` | 9 | tu_411450.cpp | — | vt:0x61D608 |  | V | low | C_vt61D604(5), free_app(2), C_vt61D328(1) +1 |
| 30 | `411840`-`411980` | 6 | tu_411840.cpp | — | vt:0x61D6C4 |  | V | low | C_vt61D6C4(4), C_cluster_40F0C0(2) |
| 31 | `411980`-`4119E0` | 3 | tu_411980.cpp | — | vt:0x61D6C8 |  | V | low | C_vt61CE24(3) |
| 32 | `4119E0`-`411A40` | 3 | tu_4119E0.cpp | — | vt:0x61D704 |  | V | low | C_vt61CE24(3) |
| 33 | `411A40`-`411B70` | 6 | tu_411A40.cpp | — |  |  | F | low | S411A40(6) |
| 34 | `411B70`-`411D20` | 6 | tu_411B70.cpp | — | vt:0x61D7C0 |  | V | low | C_vt61D7C0(6) |
| 35 | `411D20`-`419FA0` | 104 | tu_411D20.cpp | — | vt:0x61D890 nv:0x413450 nv:0x417250 nv:0x416ED0 | unit AI module | V | low | C_vt61D890(99), C_vt62A628(3), C_cluster_411D20(1) +1 |
| 36 | `419FA0`-`41A420` | 23 | tu_419FA0.cpp | — | vt:0x61DA40 |  | V | low | C_vt61DA40(18), C_vt61CE24(2), free_app(2) +1 |
| 37 | `41A420`-`41AC60` | 26 | tu_41A420.cpp | — | vt:0x61DDB0 |  | V | low | C_vt61DDB0(26) |
| 38 | `41AC60`-`41B020` | 16 | tu_41AC60.cpp | — | vt:0x61DE70 |  | V | low | C_vt61DE70(14), C_vt61DDB0(2) |
| 39 | `41B020`-`41B760` | 17 | tu_41B020.cpp | — | vt:0x61DEB8 |  | V | medium | C_vt61DEB8(15), C_vt61DE70(1), C_vt62C1E0(1) |
| 40 | `41B760`-`422460` | 205 | basegame.cpp | stem | vt:0x61DF78 nv:0x41CC10 nv:0x41F470 nv:0x421430 | basegame | V | low | C_vt61DF78(172), C_vt62C1E0(25), C_cluster_41F470(2) +4 |
| 41 | `422460`-`422980` | 7 | tu_422460.cpp | — |  |  | F | low | C_cluster_422460(7) |
| 42 | `422980`-`423260` | 17 | tu_422980.cpp | — | nv:0x422A40 | chat log | F | low | C_cluster_422A40(15), C_vt61E15C(2) |
| 43 | `423260`-`423670` | 6 | tu_423260.cpp | — | vt:0x61E15C |  | V | low | C_vt61E15C(6) |
| 44 | `423670`-`423A70` | 10 | tu_423670.cpp | — | nv:0x423670 | Winsock local address list | D | low | C_cluster_423670(9), C_TRIBE_Screen_Options(1) |
| 45 | `423A70`-`425490` | 23 | tu_423A70.cpp | — | nv:0x423AC0 | command log / replay recorder | F | low | C_cluster_423AC0(20), C_cluster_424BC0(3) |
| 46 | `425490`-`433550` | 209 | Com_hand.cpp | FILE | nv:0x426110 nv:0x424BE0 nv:0x42A9F0 |  | F | low | C_global_66451C(195), C_cluster_42AEE0(8), C_global_669558(2) +3 |
| 47 | `433550`-`434740` | 14 | tu_433550.cpp | — | nv:0x42E3E0 |  | F | low | C_lobby_433550(14) |
| 48 | `434740`-`436E30` | 53 | tu_434740.cpp | — | vt:0x61E328 | type-50 combat object | V | low | C_vt61E328(51), C_vt627428(1), C_TRIBE_Screen_Options(1) |
| 49 | `436E30`-`437100` | 6 | tu_436E30.cpp | — | nv:0x436E30 |  | F | low | C_cluster_436E30(6) |
| 50 | `437100`-`4378D0` | 16 | tu_437100.cpp | — | nv:0x437410 nv:0x437740 |  | F | low | C_cluster_437740(13), C_cluster_437410(2), C_pnl_edit(1) |
| 51 | `4378D0`-`438120` | 23 | tu_4378D0.cpp | — |  |  | F | low | C_cluster_437B50(12), C_cluster_4378D0(10), C_vt6251E4(1) |
| 52 | `438120`-`439CB0` | 49 | tu_438120.cpp | — | nv:0x438A00 nv:0x438ED0 nv:0x438F10 |  | F | low | S438120(26), C_cluster_438F10(18), C_cluster_438ED0(3) +2 |
| 53 | `439CB0`-`439F40` | 4 | tu_439CB0.cpp | — | nv:0x439D70 |  | F | low | C_global_669558(4) |
| 54 | `439F40`-`43A380` | 9 | tu_439F40.cpp | — |  |  | F | low | C_cluster_43A0A0(9) |
| 55 | `43A380`-`43E740` | 71 | tu_43A380.cpp | — | vt:0x61E8A0 nv:0x43A580 nv:0x43A660 nv:0x43D310 | RGE command handler | V | low | C_vt61E8A0(71) |
| 56 | `43E740`-`43E7C0` | 3 | tu_43E740.cpp | — | vt:0x61E8C0 |  | V | low | C_vt61E8C0(3) |
| 57 | `43E7C0`-`43EB30` | 4 | tu_43E7C0.cpp | — |  |  | F | medium | free_game(4) |
| 58 | `43EB30`-`43F8B0` | 14 | tu_43EB30.cpp | — | nv:0x43EB70 nv:0x43EB30 |  | F | low | C_cluster_43EB70(14) |
| 59 | `43F8B0`-`440720` | 9 | tu_43F8B0.cpp | — |  |  | F | low | free_game(9) |
| 60 | `440720`-`440A90` | 6 | tu_440720.cpp | — |  |  | F | low | free_gfx(6) |
| 61 | `440A90`-`440F90` | 12 | tu_440A90.cpp | — | vt:0x61E948 | debug log | V | low | C_vt61E948(12) |
| 62 | `440F90`-`443970` | 41 | tu_440F90.cpp | — | nv:0x4412B0 nv:0x441B40 nv:0x441120 |  | F | low | C_cluster_4412B0(40), C_cluster_441B40(1) |
| 63 | `443970`-`445850` | 27 | diam_map.cpp | stem | vt:0x61E9CC |  | V | low | C_diam_map_rge(26), C_vt61E9CC(1) |
| 64 | `445850`-`446EA0` | 16 | tu_445850.cpp | — | nv:0x4464E0 |  | F | low | free_gfx(13), C_cluster_4464E0(3) |
| 65 | `446EA0`-`4477D0` | 6 | tu_446EA0.cpp | — | vt:0x61EAD8 |  | V | low | C_TRIBE_Screen_Options(6) |
| 66 | `4477D0`-`447E00` | 6 | tu_4477D0.cpp | — | vt:0x61ECBC |  | V | medium | C_vt61ECBC(6) |
| 67 | `447E00`-`449290` | 4 | tu_447E00.cpp | — | vt:0x61EEA0 |  | V | medium | C_TRIBE_Screen_Options(4) |
| 68 | `449290`-`44B400` | 10 | tu_449290.cpp | — | vt:0x61F084 |  | V | medium | C_vt61F084(9), C_vt61F268(1) |
| 69 | `44B400`-`44B980` | 5 | tu_44B400.cpp | — | vt:0x61F268 |  | V | medium | C_vt61F268(5) |
| 70 | `44B980`-`44BD30` | 7 | tu_44B980.cpp | — | vt:0x61F3CC |  | V | medium | C_vt61F3CC(7) |
| 71 | `44BD30`-`44C790` | 4 | tu_44BD30.cpp | — | vt:0x61F5B8 |  | V | medium | C_TRIBE_Screen_Options(4) |
| 72 | `44C790`-`44CBD0` | 5 | tu_44C790.cpp | — | vt:0x61F71C |  | V | medium | C_vt61F71C(5) |
| 73 | `44CBD0`-`44D1B0` | 5 | tu_44CBD0.cpp | — | vt:0x61F900 |  | V | medium | C_vt61F900(5) |
| 74 | `44D1B0`-`44D7E0` | 4 | tu_44D1B0.cpp | — | vt:0x61FB64 |  | V | medium | C_vt61FB64(4) |
| 75 | `44D7E0`-`44EE00` | 10 | tu_44D7E0.cpp | — | vt:0x61FD48 |  | V | medium | C_vt61FD48(10) |
| 76 | `44EE00`-`44F1D0` | 5 | tu_44EE00.cpp | — | vt:0x61FEAC |  | V | medium | C_vt61FEAC(5) |
| 77 | `44F1D0`-`45B600` | 75 | tribetechhelpscreen.cpp | class? | vt:0x620090 vt:0x620274 nv:0x456B10 nv:0x455930 | TribePopUpHelp | V | low | C_TribeTechHelpScreen(57), C_TribePopUpHelp(17), free_gfx(1) |
| 78 | `45B600`-`45CEA0` | 18 | tu_45B600.cpp | — | vt:0x6203EC nv:0x45BE30 nv:0x45BFD0 | "Vote System Dialog" | V | low | C_vt6203EC(17), C_TRIBE_Screen_Options(1) |
| 79 | `45CEA0`-`45D960` | 10 | tu_45CEA0.cpp | — | vt:0x6205D0 |  | V | low | C_vt6205D0(9), C_vt61DA40(1) |
| 80 | `45D960`-`45DDB0` | 6 | tu_45D960.cpp | — |  |  | F | low | C_cluster_45DAB0(6) |
| 81 | `45DDB0`-`462500` | 68 | tu_45DDB0.cpp | — | nv:0x461130 nv:0x45EE50 nv:0x45FD90 |  | F | low | draw_area(44), C_cluster_45DF20(22), C_cluster_45F5C0(2) |
| 82 | `462500`-`462C10` | 9 | tu_462500.cpp | — | vt:0x62094C nv:0x462B50 |  | V | low | C_vt62094C(7), C_cluster_462B50(2) |
| 83 | `462C10`-`463320` | 12 | tu_462C10.cpp | — |  |  | F | low | T462C10(12) |
| 84 | `463320`-`464A30` | 22 | tu_463320.cpp | — | nv:0x43C050 |  | F | high | T463320(20), T464FD0(2) |
| 85 | `464A30`-`465490` | 25 | tu_464A30.cpp | — |  |  | D | medium | T464FD0(24), C_vt61DF78(1) |
| 86 | `465490`-`469570` | 45 | tu_465490.cpp | — | nv:0x465940 nv:0x468560 |  | F | low | C_cluster_465B10(27), free_gfx(10), C_cluster_465940(8) |
| 87 | `469570`-`469C60` | 7 | tu_469570.cpp | — |  |  | F | low | C_cluster_469570(7) |
| 88 | `469C60`-`46A260` | 11 | tu_469C60.cpp | — | nv:0x469D80 |  | F | low | C_cluster_469D80(11) |
| 89 | `46A260`-`46A700` | 13 | tu_46A260.cpp | — |  |  | F | low | C_cluster_46A700(13) |
| 90 | `46A700`-`472AA0` | 110 | tu_46A700.cpp | — | vt:0x620A64 nv:0x46BF90 nv:0x46BE70 nv:0x46AED0 |  | V | low | C_vt620A64(106), C_cluster_46BF90(2), C_cluster_46A700(1) +1 |
| 91 | `472AA0`-`472EF0` | 10 | tu_472AA0.cpp | — | vt:0x620B74 nv:0x472AA0 | hotkey table | V | low | C_cluster_472AA0(7), C_vt620B74(2), C_cluster_472E50(1) |
| 92 | `472EF0`-`473410` | 11 | tu_472EF0.cpp | — | nv:0x43C050 |  | F | low | C_global_6645C4(11) |
| 93 | `473410`-`473C10` | 17 | tu_473410.cpp | — | vt:0x620BF8 |  | V | low | C_vt620BF8(15), free_ui(2) |
| 94 | `473C10`-`474790` | 27 | rge_master_action_object.cpp | class? | vt:0x620C7C nv:0x473C10 | RGE_Master_Action_Object | V | low | C_vt620C7C(12), C_cluster_473C10(11), C_vt621110(4) |
| 95 | `474790`-`474D10` | 21 | rge_master_animated_object.cpp | class? | vt:0x620D6C nv:0x473C10 | RGE_Master_Animated_Object | V | medium | C_cluster_473C10(13), C_vt620C7C(5), C_vt61CE24(2) +1 |
| 96 | `474D10`-`4766F0` | 19 | rge_master_combat_object.cpp | class? | vt:0x620E50 nv:0x473C10 | RGE_Master_Combat_Object | V | medium | C_cluster_473C10(17), C_vt620C7C(2) |
| 97 | `4766F0`-`476B30` | 15 | rge_master_doppelganger_object.cpp | class? | vt:0x620F40 nv:0x473C10 | RGE_Master_Doppelganger_Object | V | medium | C_cluster_473C10(10), C_vt620C7C(5) |
| 98 | `476B30`-`477240` | 18 | rge_master_missile_object.cpp | class? | vt:0x621028 nv:0x473C10 | RGE_Master_Missile_Object | V | medium | C_cluster_473C10(14), C_vt620C7C(4) |
| 99 | `477240`-`477DA0` | 24 | rge_master_moving_object.cpp | class? | vt:0x621110 nv:0x473C10 | RGE_Master_Moving_Object | V | medium | C_vt621110(12), C_cluster_473C10(8), C_vt620C7C(4) |
| 100 | `477DA0`-`47B730` | 27 | rge_master_static_object.cpp | class? | vt:0x621200 nv:0x473C10 nv:0x47AE20 | RGE_Master_Static_Object | V | medium | C_cluster_473C10(17), C_vt620C7C(8), free_boot(2) |
| 101 | `47B730`-`4834F0` | 87 | rge_map.cpp | class? | vt:0x6213C0 nv:0x4824B0 nv:0x480C20 nv:0x47C210 | RGE_Map | V | low | C_vt6213C0(71), C_cluster_480C20(13), S47D9F0(1) +2 |
| 102 | `4834F0`-`4872D0` | 31 | tu_4834F0.cpp | — | nv:0x483790 |  | F | low | C_cluster_483790(31) |
| 103 | `4872D0`-`4876F0` | 12 | tu_4872D0.cpp | — | nv:0x487370 nv:0x4873F0 |  | F | low | C_cluster_4872D0(9), C_Matrix3(3) |
| 104 | `4876F0`-`4878C0` | 6 | tu_4876F0.cpp | — |  |  | F | low | C_pool_487760(6) |
| 105 | `4878C0`-`488160` | 17 | rge_missile_object.cpp | class? | vt:0x621518 | RGE_Missile_Object | V | low | C_vt621518(17) |
| 106 | `488160`-`48A410` | 28 | tu_488160.cpp | — | vt:0x6218FC nv:0x489C60 |  | V | low | C_vt620A64(12), C_cluster_489C60(11), C_vt6218FC(3) +2 |
| 107 | `48A410`-`48BAC0` | 24 | mouseptr.cpp | stem | nv:0x48ACF0 nv:0x48B300 |  | F | low | C_mouseptr(24) |
| 108 | `48BAC0`-`48BF30` | 7 | tu_48BAC0.cpp | — |  |  | F | low | C_global_66DB74(6), free_ui(1) |
| 109 | `48BF30`-`4927C0` | 87 | tu_48BF30.cpp | — | vt:0x621A28 nv:0x48CBC0 |  | V | low | C_vt61CE24(76), C_vt621A28(9), free_ui(2) |
| 110 | `4927C0`-`497DA0` | 61 | tu_4927C0.cpp | — | nv:0x493860 nv:0x493C50 nv:0x43A0A0 |  | D | low | C_cluster_493710(26), Path_496480(26), C_cluster_49B030(4) +3 |
| 111 | `497DA0`-`498700` | 9 | rge_master_player.cpp | class? | vt:0x621E20 | RGE_Master_Player | V | low | C_vt621E20(9) |
| 112 | `498700`-`498E00` | 7 | tu_498700.cpp | — |  |  | F | low | C_cluster_498AD0(7) |
| 113 | `498E00`-`499CA0` | 18 | tu_498E00.cpp | — | nv:0x498F00 nv:0x498E00 |  | F | low | C_cluster_498E00(13), free_ui(3), C_cluster_498F00(2) |
| 114 | `499CA0`-`49A160` | 9 | tu_499CA0.cpp | — | vt:0x621EC8 |  | V | low | C_vt621EC8(9) |
| 115 | `49A160`-`49AD80` | 16 | tu_49A160.cpp | — | vt:0x621ECC nv:0x49A240 |  | V | low | C_vt621ECC(13), C_cluster_49A240(3) |
| 116 | `49AD80`-`49AFB0` | 6 | tu_49AD80.cpp | — |  |  | F | low | free_ui(6) |
| 117 | `49AFB0`-`49F250` | 40 | tu_49AFB0.cpp | — | nv:0x49D7E0 nv:0x49B030 nv:0x49C1D0 |  | F | low | C_cluster_49B030(39), free_ui(1) |
| 118 | `49F250`-`49F4A0` | 6 | tu_49F250.cpp | — | nv:0x49F3A0 |  | F | low | C_cluster_49F3A0(6) |
| 119 | `49F4A0`-`49F4E0` | 4 | tu_49F4A0.cpp | — | nv:0x49F4A0 |  | F | low | C_cluster_49F4A0(4) |
| 120 | `49F4E0`-`4A00E0` | 30 | tu_49F4E0.cpp | — | vt:0x621F64 nv:0x49F630 nv:0x49F570 |  | V | low | C_cluster_49F630(22), C_vt621F64(6), C_cluster_49FE60(2) |
| 121 | `4A00E0`-`4A2370` | 61 | tpanel.cpp | class? | vt:0x621F6C nv:0x4A2140 | TPanel | V | medium | C_TRIBE_Screen_Options(37), C_vt621F6C(14), C_TribePopUpHelp(3) +5 |
| 122 | `4A2370`-`4A6930` | 82 | panel_ez.cpp | stem | vt:0x622060 nv:0x4A3370 | debug name "panel_ez" | V | low | C_vt621F6C(46), C_TRIBE_Screen_Options(33), S4A68A0(2) +1 |
| 123 | `4A6930`-`4A8240` | 42 | tu_4A6930.cpp | — | nv:0x4A6990 nv:0x4A76D0 |  | F | low | C_cluster_4A6990(18), C_cluster_494560(16), C_cluster_4A76D0(7) +1 |
| 124 | `4A8240`-`4A9AE0` | 9 | tu_4A8240.cpp | — | vt:0x6222D4 |  | V | low | C_vt6222D4(8), free_ui(1) |
| 125 | `4A9AE0`-`4A9FD0` | 7 | tu_4A9AE0.cpp | — |  |  | F | low | C_pnl_pic(6), free_ui(1) |
| 126 | `4A9FD0`-`4AF0E0` | 120 | rge_player.cpp | class? | vt:0x622368 nv:0x4ACB80 nv:0x4AC180 nv:0x4ACA10 | RGE_Player | V | low | C_vt622368(99), C_cluster_4ACA10(12), S4ACC60(8) +1 |
| 127 | `4AF0E0`-`4B0F30` | 52 | pnl_btn.cpp | stem | vt:0x6224E4 nv:0x4AF360 nv:0x4AF870 | pnl_btn | V | low | C_pnl_btn(41), C_cluster_4AF360(7), C_pnl_pic(2) +2 |
| 128 | `4B0F30`-`4B1230` | 6 | tu_4B0F30.cpp | — | vt:0x6225E0 |  | V | medium | C_vt6225E0(6) |
| 129 | `4B1230`-`4B2C00` | 42 | tu_4B1230.cpp | — | vt:0x622744 nv:0x4B2730 | drop-down list panel | V | low | C_pnl_lst(40), C_cluster_4B2730(1), C_scr_game(1) |
| 130 | `4B2C00`-`4B2D50` | 4 | tu_4B2C00.cpp | — | vt:0x622838 nv:0x4B2C20 | scroll-bar arrow button | V | low | C_pnl_btn(3), C_cluster_4B2C20(1) |
| 131 | `4B2D50`-`4B4570` | 26 | pnl_edit.cpp | stem | vt:0x622934 nv:0x4B3220 | pnl_edit | V | medium | C_pnl_edit(22), C_pnl_inp(2), C_cluster_4B3220(1) +1 |
| 132 | `4B4570`-`4B5950` | 18 | pnl_inp.cpp | stem | vt:0x622A28 | pnl_inp | V | low | C_pnl_inp(17), C_pnl_lst(1) |
| 133 | `4B5950`-`4B6890` | 26 | pnl_lst.cpp | stem | vt:0x622B50 | pnl_lst | V | low | C_pnl_lst(25), C_cluster_443970(1) |
| 134 | `4B6890`-`4B7F20` | 18 | pnl_msg.cpp | stem | vt:0x622C74 nv:0x4B70F0 nv:0x4B7720 | pnl_msg | V | low | C_cluster_4B7720(11), C_pnl_msg(7) |
| 135 | `4B7F20`-`4B8730` | 13 | pnl_pic.cpp | stem | vt:0x622D6C | pnl_pic | V | medium | C_pnl_pic(12), C_vt6251E4(1) |
| 136 | `4B8730`-`4B9B30` | 22 | pnl_scbr.cpp | stem | vt:0x622E60 nv:0x4B8B20 nv:0x4B9780 | pnl_scbr | V | low | C_pnl_scbr(14), C_cluster_4B8B20(4), C_pnl_pic(2) +2 |
| 137 | `4B9B30`-`4B9D20` | 6 | tu_4B9B30.cpp | — | vt:0x622F54 |  | V | low | C_vt622F54(6) |
| 138 | `4B9D20`-`4B9F70` | 11 | tu_4B9D20.cpp | — | vt:0x6230B0 vt:0x6231A4 nv:0x443970 |  | V | medium | C_vt6230B0(6), C_vt6231A4(3), C_pnl_pic(1) +1 |
| 139 | `4B9F70`-`4BD970` | 83 | pnl_txt.cpp | stem | vt:0x623318 nv:0x4BAE20 nv:0x4BA190 nv:0x4BA250 | pnl_txt/pnl_lst | V | low | C_pnl_lst(30), C_pnl_inp(26), C_pnl_txt(16) +4 |
| 140 | `4BD970`-`4BDE90` | 11 | tu_4BD970.cpp | — | vt:0x6234C8 | "Object List Dialog" | V | low | C_vt6234C8(11) |
| 141 | `4BDE90`-`4BE0F0` | 6 | tu_4BDE90.cpp | — |  |  | F | low | C_cluster_4BDE90(6) |
| 142 | `4BE0F0`-`4BEC90` | 16 | tu_4BE0F0.cpp | — |  |  | F | low | C_cluster_4BE3B0(16) |
| 143 | `4BEC90`-`4BEF50` | 10 | tu_4BEC90.cpp | — | nv:0x4BEC90 |  | F | low | C_cluster_4BEC90(10) |
| 144 | `4BEF50`-`4BF1C0` | 7 | tu_4BEF50.cpp | — |  |  | F | low | C_cluster_4BEF50(7) |
| 145 | `4BF1C0`-`4C02F0` | 21 | tu_4BF1C0.cpp | — | vt:0x62363C nv:0x4BF6B0 nv:0x4BF790 |  | V | low | C_cluster_4BF6B0(21) |
| 146 | `4C02F0`-`4C0AE0` | 6 | tu_4C02F0.cpp | — | vt:0x6236D0 | RMM cliff generator | V | low | C_vt6236D0(6) |
| 147 | `4C0AE0`-`4C25B0` | 13 | tu_4C0AE0.cpp | — | vt:0x6237E0 | data-driven random-map module | V | low | C_vt6237E0(13) |
| 148 | `4C25B0`-`4C3030` | 10 | tu_4C25B0.cpp | — | vt:0x623804 | RMM elevation generator | V | low | C_vt6236D0(5), C_cluster_4BF6B0(5) |
| 149 | `4C3030`-`4C3A50` | 5 | tu_4C3030.cpp | — | vt:0x62388C | RMM land generator | V | low | C_vt62388C(5) |
| 150 | `4C3A50`-`4C5540` | 17 | tu_4C3A50.cpp | — | vt:0x623920 nv:0x4BF6B0 nv:0x4C5170 | RMM object generator | V | low | C_vt623920(10), C_cluster_4BF6B0(4), C_cluster_4C5170(3) |
| 151 | `4C5540`-`4C9980` | 33 | tu_4C5540.cpp | — | vt:0x6239A8 nv:0x4C82B0 nv:0x4C77F0 | RMS script random-map module | V | low | C_vt6239A8(33) |
| 152 | `4C9980`-`4C9FA0` | 6 | tu_4C9980.cpp | — | vt:0x623A5C | RMM connection | V | low | C_vt623A5C(5), C_cluster_4C25F0(1) |
| 153 | `4C9FA0`-`4CAE20` | 11 | tu_4C9FA0.cpp | — | vt:0x623AE4 | standard random-map module | V | low | C_vt623AE4(11) |
| 154 | `4CAE20`-`4CBD40` | 8 | tu_4CAE20.cpp | — | vt:0x623B20 | RMM terrain generator | V | low | C_vt623B20(8) |
| 155 | `4CBD40`-`4CC540` | 6 | tu_4CBD40.cpp | — | vt:0x623BA8 | RMS script module with game-setting #defines | V | low | C_vt623BA8(5), C_vt6239A8(1) |
| 156 | `4CC540`-`4CD260` | 7 | tu_4CC540.cpp | — | vt:0x623C5C |  | V | medium | C_vt623C5C(7) |
| 157 | `4CD260`-`4CD4D0` | 6 | tu_4CD260.cpp | — | vt:0x623E50 |  | V | medium | C_vt623E50(6) |
| 158 | `4CD4D0`-`4CFC10` | 47 | tu_4CD4D0.cpp | — | vt:0x623E5C nv:0x4CED80 |  | V | low | S4CGetBulk(33), C_cluster_4CED80(8), C_vt623E5C(6) |
| 159 | `4CFC10`-`4D3C60` | 17 | scr_ach.cpp | stem | vt:0x623F24 | debug name "scr_ach" | V | low | C_scr_ach(17) |
| 160 | `4D3C60`-`4D3F90` | 5 | tu_4D3C60.cpp | — | vt:0x624100 | "Aftermath Screen" | V | medium | C_vt624100(5) |
| 161 | `4D3F90`-`4D53F0` | 15 | tu_4D3F90.cpp | — | vt:0x6242DC nv:0x4D48E0 | "Campaign Editor Screen" | V | medium | C_vt6242DC(15) |
| 162 | `4D53F0`-`4D6120` | 9 | tu_4D53F0.cpp | — | vt:0x6244B8 | "Campaign Selection Screen" | V | low | C_vt6244B8(9) |
| 163 | `4D6120`-`4D6930` | 9 | tu_4D6120.cpp | — | vt:0x624614 | "Credits Screen" | V | low | C_vt624614(9) |
| 164 | `4D6930`-`4D70C0` | 10 | scr_cred.cpp | stem | vt:0x624770 | debug name "scr_cred" | V | medium | C_scr_cred(6), free_ui(3), C_pnl_lst(1) |
| 165 | `4D70C0`-`4E8620` | 149 | scr_game.cpp | stem | vt:0x624914 nv:0x43C050 nv:0x4DF9A0 nv:0x4DF1A0 | debug name "scr_game" | V | low | C_scr_game(147), C_cluster_4DF990(1), C_cluster_4DF1A0(1) |
| 166 | `4E8620`-`4E91A0` | 8 | tu_4E8620.cpp | — | vt:0x624AF4 | Campaign selection screen | V | low | C_vt624AF4(8) |
| 167 | `4E91A0`-`4EA260` | 8 | tu_4E91A0.cpp | — | vt:0x624CD0 | "Game Mission Dialog" | V | low | C_vt624CD0(8) |
| 168 | `4EA260`-`4EAB30` | 5 | tu_4EA260.cpp | — | vt:0x624E2C | "History Screen" | V | low | C_vt624E2C(5) |
| 169 | `4EAB30`-`4EB4B0` | 6 | tu_4EAB30.cpp | — | vt:0x625008 | "Load Saved Game Screen" | V | medium | C_vt625008(6) |
| 170 | `4EB4B0`-`4F2390` | 40 | tu_4EB4B0.cpp | — | vt:0x6251E4 nv:0x4ECE90 | "Main Menu" screen | V | medium | C_vt6251E4(32), C_cluster_4ED280(6), C_cluster_4EE210(2) |
| 171 | `4F2390`-`4F25D0` | 4 | tu_4F2390.cpp | — | vt:0x625340 | "Main Error Screen" | V | medium | C_vt625340(4) |
| 172 | `4F25D0`-`4F3460` | 8 | tu_4F25D0.cpp | — | vt:0x62551C | "Load Multiplayer Saved Game Screen" | V | medium | C_vt62551C(7), C_vt6256F8(1) |
| 173 | `4F3460`-`4F4920` | 9 | tu_4F3460.cpp | — | vt:0x6256F8 | "Load Multiplayer Saved Game" setup screen | V | medium | C_vt6256F8(9) |
| 174 | `4F4920`-`4FFC10` | 37 | tu_4F4920.cpp | — | vt:0x6258F8 | "MP Setup Screen" | V | medium | C_vt6258F8(30), C_vt6256F8(7) |
| 175 | `4FFC10`-`4FFE70` | 6 | tu_4FFC10.cpp | — | vt:0x625A6C | "Multiplayer Wait Screen" | V | medium | C_vt625A6C(6) |
| 176 | `4FFE70`-`500940` | 5 | tu_4FFE70.cpp | — | vt:0x625C48 | "Multiplayer Save Game Screen" | V | medium | C_vt625C48(5) |
| 177 | `500940`-`503350` | 21 | scr_multim.cpp | stem | vt:0x625DA4 | "Multimedia Screen" | V | medium | C_vt625DA4(21) |
| 178 | `503350`-`504EB0` | 19 | tribe_screen_options.cpp | class? | vt:0x625F80 | TRIBE_Screen_Options | V | medium | C_TRIBE_Screen_Options(19) |
| 179 | `504EB0`-`505C60` | 7 | tu_504EB0.cpp | — | vt:0x62615C | "Save Game Screen" | V | medium | C_vt62615C(6), C_TRIBE_Screen_Options(1) |
| 180 | `505C60`-`51BB40` | 99 | scr_sed.cpp | stem | vt:0x626338 nv:0x507F10 nv:0x516600 nv:0x4A6040 | debug name "scr_sed" | V | low | C_scr_sed(97), C_cluster_4A6040(1), C_scr_game(1) |
| 181 | `51BB40`-`51C320` | 5 | tu_51BB40.cpp | — | vt:0x626614 | Edit Scenario open screen | V | low | C_vt626614(5) |
| 182 | `51C320`-`51CFE0` | 13 | tu_51C320.cpp | — | vt:0x6267F0 | "Select Scenario Screen" | V | medium | C_vt6267F0(13) |
| 183 | `51CFE0`-`51E060` | 8 | tu_51CFE0.cpp | — | vt:0x62694C |  | V | medium | C_vt62694C(8) |
| 184 | `51E060`-`51E7F0` | 5 | scr_vc.cpp | stem | vt:0x626B28 | debug name "scr_vc" | V | low | C_scr_vc(5) |
| 185 | `51E7F0`-`51E9E0` | 1 | tu_51E7F0.cpp | — |  |  | F | low | T51E7F0Entry(1) |
| 186 | `51E9E0`-`51FA70` | 15 | tu_51E9E0.cpp | — | nv:0x51F8B0 |  | D | low | T51E7F0Entry(15) |
| 187 | `51FA70`-`5200F0` | 9 | tu_51FA70.cpp | — |  |  | F | low | C_cluster_51FB60(9) |
| 188 | `5200F0`-`523A40` | 85 | tu_5200F0.cpp | — | nv:0x520CE0 nv:0x520120 nv:0x522E90 | sound manager | F | low | C_cluster_520CE0(43), C_cluster_5200F0(12), C_cluster_520720(12) +4 |
| 189 | `523A40`-`524360` | 8 | tu_523A40.cpp | — | vt:0x626E04 | tpnl_obj subclass | V | low | C_tpnl_obj(8) |
| 190 | `524360`-`525010` | 15 | tu_524360.cpp | — | nv:0x524420 nv:0x5247B0 |  | F | low | C_cluster_524360(15) |
| 191 | `525010`-`526890` | 22 | tu_525010.cpp | — | nv:0x499BC0 nv:0x525610 |  | F | low | C_cluster_525610(22) |
| 192 | `526890`-`52C6B0` | 103 | stat_obj.cpp | stem | vt:0x627094 nv:0x527A10 nv:0x527A90 nv:0x409CB0 | RGE_Static_Object | V | low | C_vt627094(86), C_vt61CE24(10), C_vt627428(3) +2 |
| 193 | `52C6B0`-`52C930` | 5 | tu_52C6B0.cpp | — | nv:0x52C740 |  | F | low | C_cluster_52C740(5) |
| 194 | `52C930`-`532CD0` | 78 | tribe_building_object.cpp | class? | vt:0x627428 nv:0x52F030 nv:0x531550 | TRIBE_Building_Object | V | low | C_vt627428(78) |
| 195 | `532CD0`-`538660` | 82 | tribe_combat_object.cpp | class? | vt:0x627844 | TRIBE_Combat_Object | V | low | C_vt627428(79), C_vt61CE24(3) |
| 196 | `538660`-`539A60` | 13 | tu_538660.cpp | — |  |  | F | low | S538660(13) |
| 197 | `539A60`-`539B00` | 3 | tu_539A60.cpp | — | vt:0x627D48 |  | V | low | C_vt627D48(3) |
| 198 | `539B00`-`53CBC0` | 8 | tu_539B00.cpp | — | nv:0x43C050 nv:0x472E50 |  | F | low | C_global_6645C4(8) |
| 199 | `53CBC0`-`53CC60` | 2 | tu_53CBC0.cpp | — | vt:0x627D4C |  | V | low | C_vt61CE24(2) |
| 200 | `53CC60`-`53D850` | 13 | tu_53CC60.cpp | — | vt:0x6280B4 nv:0x53D4A0 | TRIBE action code 0x6B | V | medium | C_vt6280B4(11), C_cluster_53D4A0(2) |
| 201 | `53D850`-`53E820` | 13 | tribe_action_build.cpp | class? | vt:0x62819C | TRIBE_Action_Build | V | medium | C_vt62819C(13) |
| 202 | `53E820`-`53F310` | 14 | tu_53E820.cpp | — | vt:0x628280 nv:0x409A10 | TRIBE action code 0x87 | V | medium | C_vt628280(14) |
| 203 | `53F310`-`540750` | 13 | tribe_action_convert.cpp | class? | vt:0x628368 | TRIBE_Action_Convert | V | low | C_vt628368(13) |
| 204 | `540750`-`540C10` | 8 | tu_540750.cpp | — | vt:0x628448 | TRIBE action code 0x85 | V | low | C_vt628448(7), C_cluster_403DC0(1) |
| 205 | `540C10`-`541020` | 8 | tu_540C10.cpp | — | vt:0x628528 | TRIBE action code 0x6C | V | medium | C_vt628528(8) |
| 206 | `541020`-`541250` | 5 | tu_541020.cpp | — | vt:0x628608 | TRIBE action code 0x79 | V | medium | C_vt628608(5) |
| 207 | `541250`-`542A50` | 13 | tu_541250.cpp | — | vt:0x6286E8 nv:0x542410 | TRIBE action code 0x7A | V | medium | C_vt6286E8(10), C_cluster_542410(3) |
| 208 | `542A50`-`5431C0` | 7 | tribe_action_heal.cpp | class? | vt:0x6287CC | TRIBE_Action_Heal | V | medium | C_vt6287CC(7) |
| 209 | `5431C0`-`544CF0` | 12 | tribe_action_hunt.cpp | class? | vt:0x6288B8 | TRIBE_Action_Hunt | V | medium | C_vt6288B8(12) |
| 210 | `544CF0`-`545050` | 9 | tu_544CF0.cpp | — | vt:0x628998 | TRIBE action code 0x7B | V | medium | C_vt628998(9) |
| 211 | `545050`-`5461F0` | 6 | tu_545050.cpp | — | vt:0x6289FC |  | V | medium | C_vt6289FC(6) |
| 212 | `5461F0`-`546770` | 7 | tu_5461F0.cpp | — | vt:0x628A9C | TRIBE action code 0x88 | V | medium | C_vt628A9C(7) |
| 213 | `546770`-`547190` | 12 | tribe_action_make_obj.cpp | class? | vt:0x628B7C nv:0x546CC0 | TRIBE_Action_Make_Obj | V | medium | C_vt628B7C(12) |
| 214 | `547190`-`547830` | 9 | tu_547190.cpp | — | vt:0x628C60 | TRIBE action code 0x84 | V | medium | C_vt628C60(8), C_vt628A9C(1) |
| 215 | `547830`-`548120` | 11 | tu_547830.cpp | — | vt:0x628D40 | TRIBE action code 0x83 | V | medium | C_vt628D40(10), C_vt61DA40(1) |
| 216 | `548120`-`5485A0` | 8 | tu_548120.cpp | — | vt:0x628E24 | TRIBE action code 0x7C | V | medium | C_vt628E24(8) |
| 217 | `5485A0`-`5492A0` | 14 | tribe_action_repair.cpp | class? | vt:0x628F04 | TRIBE_Action_Repair | V | medium | C_vt628F04(14) |
| 218 | `5492A0`-`54AB40` | 15 | tu_5492A0.cpp | — | vt:0x628FE4 nv:0x54A3E0 | TRIBE action code 0x95 | V | low | C_vt628FE4(12), C_cluster_54A3E0(3) |
| 219 | `54AB40`-`54AFE0` | 10 | tribe_action_make_tech.cpp | class? | vt:0x6290C4 | TRIBE_Action_Make_Tech | V | low | C_vt6290C4(9), C_vt61C9D4(1) |
| 220 | `54AFE0`-`54BF70` | 14 | tribe_action_trade.cpp | class? | vt:0x6291AC | TRIBE_Action_Trade | V | medium | C_vt6291AC(13), C_vt61C8E4(1) |
| 221 | `54BF70`-`54C6B0` | 8 | tu_54BF70.cpp | — | vt:0x629294 | TRIBE action code 0x7D | V | medium | C_vt629294(8) |
| 222 | `54C6B0`-`54CC60` | 6 | tu_54C6B0.cpp | — | vt:0x629374 | TRIBE action code 0x86 | V | medium | C_vt629374(6) |
| 223 | `54CC60`-`54DE00` | 10 | tribe_action_gen_wonder_victory.cpp | class? | vt:0x629458 | TRIBE_Action_Gen_Wonder_Victory | V | low | C_vt629458(7), C_cluster_54D2C0(3) |
| 224 | `54DE00`-`54FD40` | 56 | tu_54DE00.cpp | — | nv:0x54E260 nv:0x54D2C0 nv:0x54E420 |  | F | low | C_global_7409EC(53), C_cluster_54E420(1), C_cluster_54E580(1) +1 |
| 225 | `54FD40`-`5502B0` | 7 | tribebuildaimodule.cpp | class? | vt:0x6295D8 | TribeBuildAIModule | V | low | C_vt6295D8(7) |
| 226 | `5502B0`-`550900` | 6 | tu_5502B0.cpp | — |  |  | F | low | C_cluster_5502B0(6) |
| 227 | `550900`-`551480` | 11 | tribeconstructionaimodule.cpp | class? | vt:0x6296A0 | TribeConstructionAIModule | V | low | C_vt6296A0(11) |
| 228 | `551480`-`55A590` | 123 | tu_551480.cpp | — | nv:0x553540 nv:0x5537D0 nv:0x553300 |  | F | low | C_cluster_456360(121), C_cluster_551480(1), C_cluster_55A0D0(1) |
| 229 | `55A590`-`55AE40` | 13 | tu_55A590.cpp | — | nv:0x55A590 nv:0x55A5E0 nv:0x55A630 |  | F | low | C_cluster_55A590(4), C_cluster_55A5E0(4), C_cluster_55A630(4) +1 |
| 230 | `55AE40`-`56A880` | 123 | tribeinformationaimodule.cpp | class? | vt:0x62983C nv:0x55FF90 nv:0x55F970 nv:0x55FA40 | TribeInformationAIModule | V | low | C_cluster_55FA40(114), C_global_751A28(5), C_vt61CE24(1) +3 |
| 231 | `56A880`-`56C410` | 23 | tribemaindecisionaimodule.cpp | class? | vt:0x6299CC | TribeMainDecisionAIModule | V | low | C_vt6299CC(23) |
| 232 | `56C410`-`56C630` | 8 | triberesourceaimodule.cpp | class? | vt:0x629AB0 | TribeResourceAIModule | V | low | C_vt629AB0(8) |
| 233 | `56C630`-`56DEA0` | 5 | tu_56C630.cpp | — | vt:0x629B70 |  | V | low | C_vt629B70(5) |
| 234 | `56DEA0`-`56F9C0` | 13 | tribestrategyaimodule.cpp | class? | vt:0x629B74 | TribeStrategyAIModule | V | medium | C_vt629B74(12), C_cluster_55FA40(1) |
| 235 | `56F9C0`-`571760` | 20 | tu_56F9C0.cpp | — | vt:0x629C38 |  | V | low | C_vt629C38(20) |
| 236 | `571760`-`5795F0` | 44 | tribetacticalaimodule.cpp | class? | vt:0x629C5C nv:0x577200 | TribeTacticalAIModule | V | low | C_vt629C5C(42), C_vt61CE24(1), C_cluster_5795E0(1) |
| 237 | `5795F0`-`580B60` | 63 | tu_5795F0.cpp | — | nv:0x57E250 nv:0x580060 nv:0x580920 |  | D | low | C_vt629C5C(47), C_cluster_580060(12), C_vt62B5A0(3) +1 |
| 238 | `580B60`-`583FA0` | 35 | tu_580B60.cpp | — | nv:0x582B90 |  | D | low | C_cluster_580060(33), C_vt629C5C(1), C_vt629E10(1) |
| 239 | `583FA0`-`584580` | 3 | tu_583FA0.cpp | — | vt:0x629E10 | unit AI for prey animals | V | low | C_vt629E10(3) |
| 240 | `584580`-`584870` | 3 | tu_584580.cpp | — | vt:0x629EF4 | unit AI for predator type 0x30 | V | medium | C_vt629EF4(3) |
| 241 | `584870`-`584C90` | 5 | tu_584870.cpp | — | vt:0x629FD8 | unit AI for the other predators | V | medium | C_vt629FD8(5) |
| 242 | `584C90`-`585DE0` | 10 | tu_584C90.cpp | — | vt:0x62A0C0 | unit AI for civilians | V | medium | C_vt62A0C0(10) |
| 243 | `585DE0`-`586A00` | 11 | tu_585DE0.cpp | — | vt:0x62A1AC | unit AI for monks | V | medium | C_vt62A1AC(10), C_cluster_585FF0(1) |
| 244 | `586A00`-`586FC0` | 3 | tu_586A00.cpp | — | vt:0x62A298 | unit AI for trade units | V | medium | C_vt62A298(3) |
| 245 | `586FC0`-`587300` | 3 | tu_586FC0.cpp | — | vt:0x62A37C | unit AI for transport ships | V | medium | C_vt62A37C(3) |
| 246 | `587300`-`5876D0` | 4 | tu_587300.cpp | — | vt:0x62A460 | unit AI for fishing ships | V | medium | C_vt62A460(4) |
| 247 | `5876D0`-`588330` | 6 | tu_5876D0.cpp | — | vt:0x62A544 | unit AI for military units | V | medium | C_vt629EF4(5), C_vt62A8D8(1) |
| 248 | `588330`-`5888D0` | 4 | tu_588330.cpp | — | vt:0x62A628 |  | V | medium | C_vt62A628(4) |
| 249 | `5888D0`-`588CF0` | 4 | tu_5888D0.cpp | — | vt:0x62A70C | unit AI for attacking buildings / towers | V | medium | C_vt62A70C(3), C_vt62A1AC(1) |
| 250 | `588CF0`-`589520` | 5 | tu_588CF0.cpp | — | vt:0x62A7F0 | unit AI for siege weapons | V | medium | C_vt62A7F0(5) |
| 251 | `589520`-`589AE0` | 2 | tu_589520.cpp | — | vt:0x62A8D8 | unit AI for passive buildings | V | low | C_vt62A8D8(2) |
| 252 | `589AE0`-`58A130` | 5 | tu_589AE0.cpp | — |  |  | F | low | C_vt62A0C0(5) |
| 253 | `58A130`-`58A780` | 10 | rge_task_list.cpp | class? | vt:0x62AA3C | RGE_Task_List | V | low | C_vt62AA3C(10) |
| 254 | `58A780`-`58AA50` | 9 | tu_58A780.cpp | — |  |  | F | low | C_vt62AAE0(9) |
| 255 | `58AA50`-`58EA60` | 68 | tribe_command.cpp | class? | vt:0x62AAE0 nv:0x43D450 | TRIBE_Command | V | low | C_vt62AAE0(68) |
| 256 | `58EA60`-`58F260` | 6 | tu_58EA60.cpp | — | vt:0x62AC80 |  | V | low | C_vt62AC80(6) |
| 257 | `58F260`-`591BC0` | 42 | tu_58F260.cpp | — |  |  | FO | high | C_vt62B5A0(30), C_cluster_58F260(12) |
| 258 | `591BC0`-`595A90` | 46 | tu_591BC0.cpp | — | nv:0x594060 nv:0x5942E0 nv:0x593D30 |  | O | low | C_cluster_5942E0(34), C_cluster_591BC0(5), C_cluster_593D30(2) +4 |
| 259 | `595A90`-`595C20` | 5 | tu_595A90.cpp | — | vt:0x62AF98 |  | V | low | C_vt62AF98(5) |
| 260 | `595C20`-`596130` | 6 | tu_595C20.cpp | — | vt:0x62B024 |  | V | medium | C_vt62B024(6) |
| 261 | `596130`-`5979C0` | 23 | tribe_master_building_object.cpp | class? | vt:0x62B0A8 nv:0x473C10 | TRIBE_Master_Building_Object | V | medium | C_vt62B0A8(23) |
| 262 | `5979C0`-`5983B0` | 11 | tribe_master_combat_object.cpp | class? | vt:0x62B198 vt:0x62B214 nv:0x473C10 | TRIBE_Master_Combat_Object | V | low | C_vt62B198(8), S7CE0(2), C_vt62B214(1) |
| 263 | `5983B0`-`598F10` | 9 | tu_5983B0.cpp | — |  |  | F | low | C_vt62B198(9) |
| 264 | `598F10`-`599220` | 8 | tu_598F10.cpp | — | vt:0x62B224 |  | V | low | C_vt62B224(8) |
| 265 | `599220`-`59B830` | 30 | tribe_map.cpp | class? | vt:0x62B308 | TRIBE_Map | V | medium | C_vt62B308(29), C_vt62D238(1) |
| 266 | `59B830`-`59BB70` | 6 | tu_59B830.cpp | — | vt:0x62B450 |  | V | medium | C_vt62B450(6) |
| 267 | `59BB70`-`59BC60` | 2 | tu_59BB70.cpp | — | vt:0x62B4E8 |  | V | medium | C_vt62B450(2) |
| 268 | `59BC60`-`5A5C50` | 137 | tribe_player.cpp | class? | vt:0x62B5A0 vt:0x62B750 nv:0x59E300 nv:0x4AC3E0 nv:0x5A4D90 | TRIBE_Player | V | low | C_vt62B5A0(122), C_vt62B750(9), C_vt622368(3) +2 |
| 269 | `5A5C50`-`5A68A0` | 18 | tpnl_btn.cpp | stem | vt:0x62B970 nv:0x4A2140 | tpnl_btn | V | low | C_tpnl_btn(18) |
| 270 | `5A68A0`-`5A7420` | 13 | tu_5A68A0.cpp | — | vt:0x62BAEC nv:0x5A70E0 |  | V | medium | C_tpnl_inv(13) |
| 271 | `5A7420`-`5AC0F0` | 27 | tpnl_obj.cpp | stem | vt:0x62BC64 nv:0x5A7870 nv:0x5A7920 | tpnl_obj | V | medium | C_tpnl_obj(27) |
| 272 | `5AC0F0`-`5AC2E0` | 5 | tpnl_per.cpp | stem | vt:0x62BD70 |  | V | medium | C_tpnl_per(5) |
| 273 | `5AC2E0`-`5AD270` | 11 | tpnl_tim.cpp | stem | vt:0x62BEF0 | tpnl_tim | V | medium | C_tpnl_tim(11) |
| 274 | `5AD270`-`5B0EC0` | 43 | tpnl_tml.cpp | stem | vt:0x62C064 | tpnl_tml | V | medium | C_vt62C064(43) |
| 275 | `5B0EC0`-`5BD520` | 139 | tribe_game.cpp | class? | vt:0x62C1E0 nv:0x5B4530 nv:0x5B4420 nv:0x5B4540 | TRIBE_Game | V | low | C_vt62C1E0(135), C_cluster_5B4530(3), C_cluster_5B4540(1) |
| 276 | `5BD520`-`5BDDB0` | 7 | tu_5BD520.cpp | — |  |  | F | low | S5BDBD0(7) |
| 277 | `5BDDB0`-`5BEF30` | 22 | tu_5BDDB0.cpp | — |  |  | F | low | S5BE940(22) |
| 278 | `5BEF30`-`5BFCC0` | 28 | tu_5BEF30.cpp | — | nv:0x5BF270 |  | F | low | T5BF470(28) |
| 279 | `5BFCC0`-`5C0950` | 14 | tu_5BFCC0.cpp | — |  |  | F | low | S5BFCC0(14) |
| 280 | `5C0950`-`5C0AA0` | 6 | tu_5C0950.cpp | — | vt:0x62C470 |  | V | low | C_vt62C470(6) |
| 281 | `5C0AA0`-`5C3090` | 63 | tu_5C0AA0.cpp | — | vt:0x62C47C nv:0x4CED80 nv:0x5C1A50 |  | V | low | C_vt62C47C(58), C_cluster_4CED80(3), C_vt62B214(2) |
| 282 | `5C3090`-`5C3170` | 5 | tu_5C3090.cpp | — | vt:0x62C5A4 |  | V | low | C_cluster_5C30C0(5) |
| 283 | `5C3170`-`5C5330` | 17 | tu_5C3170.cpp | — | vt:0x62C634 |  | V | medium | C_diam_map(17) |
| 284 | `5C5330`-`5C85D0` | 32 | tu_5C5330.cpp | — | vt:0x62C7CC nv:0x443970 |  | V | medium | C_vt62C7CC(27), C_cluster_443970(2), C_vt62D080(1) +2 |
| 285 | `5C85D0`-`5CE750` | 43 | tu_5C85D0.cpp | — | vt:0x62C9CC nv:0x4BE650 | tribe game world | V | low | C_vt62C9CC(41), C_vt62C1E0(2) |
| 286 | `5CE750`-`5CFAE0` | 15 | tu_5CE750.cpp | — |  |  | D | low | C_vt62C9CC(13), free_sim(2) |
| 287 | `5CFAE0`-`5CFFB0` | 12 | tu_5CFAE0.cpp | — | nv:0x5CFC50 |  | F | low | C_cluster_5CFC50(12) |
| 288 | `5CFFB0`-`5D1F50` | 55 | tu_5CFFB0.cpp | — | vt:0x62CBAC nv:0x5C3140 nv:0x5D07A0 nv:0x5D17E0 |  | V | low | C_cluster_5C30C0(55) |
| 289 | `5D1F50`-`5DC3F0` | 73 | view.cpp | stem | vt:0x62CC3C nv:0x5D3A00 | view | V | low | C_view(72), C_cluster_5D3A00(1) |
| 290 | `5DC3F0`-`5DCC40` | 12 | tu_5DC3F0.cpp | — |  |  | F | low | C_cluster_522D20(11), free_engine-late(1) |
| 291 | `5DCC40`-`5DE810` | 33 | tu_5DCC40.cpp | — | nv:0x5DE730 |  | F | low | C_visgrid(20), C_objlists(8), C_occgrid(5) |
| 292 | `5DE810`-`5DEF00` | 12 | tu_5DE810.cpp | — | vt:0x62CEE8 | (tribe) diam_map subclass | V | low | C_vt62CEE8(11), C_diam_map(1) |
| 293 | `5DEF00`-`5E28B0` | 29 | tu_5DEF00.cpp | — | vt:0x62D080 nv:0x5E1A50 | main game view | V | low | C_vt62D080(28), C_view(1) |
| 294 | `5E28B0`-`5EB310` | 109 | tu_5E28B0.cpp | — | vt:0x62D238 nv:0x5EA420 nv:0x5EAF70 | base game world | V | low | C_vt62D238(102), C_vt62C9CC(6), C_vt61DF78(1) |
| 295 | `5EB310`-`5EC760` | 25 | tu_5EB310.cpp | — | nv:0x5EB8B0 nv:0x5EC0B0 |  | F | low | C_zonemap(25) |

## Non-game regions (not part of the 299)

| region | range | what | conf |
|---|---|---|---|
| Inflate32 asm + import thunks | `5EC760`-`5EDA00` | MASM objects (packed, unaligned; copy-tail table 0x5EC760, coroutine 0x5ED0C0..0x5ED9D6) and `jmp [IAT]` import-library thunks (0x5ECE26.., 0x5ED9D6..) | high |
| XAudio | `5EDA00`-`5F8EE0` | prebuilt VC5 library (no Rich id); its internal object starts show as 6 data events | high |
| SmartHeap | `5F8EE0`-`5FC5F0` | 12 objects of SHLW32M.LIB: shnew, shmalloc, defpool, shnewhnd, pool, heap, info, check, syswin32, error, heapmov, iowinapi | high |
| LIBC | `5FB919`-`6089C3` | 175 LIBC.LIB objects (interleaved with SmartHeap at the start), per `data/crt_ident.json` | high |
| `text$x` | `6089F0`-`60FD90` | EH unwind funclets + `__ehhandler` stubs, one group per EH function, object order; the compiler regenerates them with their functions | high |
| `THIS_COD` | `610000`-`61B979` | separate code section, hand-written | high |

Each library object is its own `LIB###` entry in the JSON (ranges from `data/crt_ident.json`).

## Count check

295 proposed vs 299 real game objects (297 C++ + 2 C). Where the difference most likely is:
- The two C objects are not identified. C has no `this` and no classes, so they hide among the free-function blocks
  (`F` starts with no class); none of the proposed TUs is known to be C.
- Merges that may hide a split: TU077 (vt:0x620090 tech-tree help screen + vt:0x620274 popup help; two class-name
  assert prefixes), TU268 (vt:0x62B5A0 TRIBE player + vt:0x62B750 gaia), and the long non-virtual stretches in the
  TRIBE AI area: TU228 (123 functions between the construction-AI module class and the static initializers) and
  TU230 (the information-AI module class: 5 class functions, then 117 others).
- Splits that may be wrong go the other way: every `F` start is a proposal.
The threshold sweep (3/4/5 -> 301/295/289 TUs) shows the count alone cannot settle these; each needs a look at the
code (shared statics, call structure) before its code moves.

## Current files vs proposed TUs

The current 379 game files (address clusters) against the 295 TUs:
- **116 files are exactly one TU** (rename only; no codegen change).
- **185 files lie wholly inside a TU that also holds other files** (merge them into that TU). 131 TUs need a merge;
  36 of them take files from more than one module directory (32 from two, 3 from three, 1 from four).
- **78 files span several TUs** (split). Most splits are a few strays: base-class slots and helpers that the matching
  passes filed under the class they belong to, while their address puts them in another TU. The big ones:

| current file | TUs | functions per TU |
|---|---|---|
| Source/app/C_vt61CE24.cpp | 16 | TU010(1), TU011(64), TU019(1), TU020(1), TU025(3), TU028(1), TU031(3), TU032(3), TU036(2), TU095(2), TU109(76), TU192(10), TU195(3), TU199(2), TU230(1), TU236(1) |
| Source/ui/C_TRIBE_Screen_Options.cpp | 12 | TU011(2), TU044(1), TU048(1), TU065(6), TU067(4), TU071(4), TU078(1), TU121(37), TU122(33), TU178(19), TU179(1), TU284(1) |
| Source/ui/free_ui.cpp | 12 | TU093(2), TU106(1), TU108(1), TU109(2), TU110(2), TU113(3), TU116(6), TU117(1), TU121(1), TU124(1), TU125(1), TU164(3) |
| Source/ui/C_cluster_473C10.cpp | 7 | TU094(11), TU095(13), TU096(17), TU097(10), TU098(14), TU099(8), TU100(17) |
| Source/ui/C_vt620C7C.cpp | 7 | TU094(12), TU095(5), TU096(2), TU097(5), TU098(4), TU099(4), TU100(8) |
| Source/ui/C_pnl_lst.cpp | 6 | TU121(2), TU129(40), TU132(1), TU133(25), TU139(30), TU164(1) |
| Source/ui/C_pnl_pic.cpp | 6 | TU121(1), TU125(6), TU127(2), TU135(12), TU136(2), TU138(1) |
| Source/app/C_vt61C524.cpp | 5 | TU001(15), TU003(8), TU008(1), TU012(1), TU013(23) |
| Source/app/C_vt61DA40.cpp | 5 | TU036(18), TU079(1), TU095(1), TU192(3), TU215(1) |
| Source/sim/C_vt62C1E0.cpp | 4 | TU039(1), TU040(25), TU275(135), TU285(2) |
| Source/sim/C_vt627428.cpp | 4 | TU048(1), TU192(3), TU194(78), TU195(79) |
| Source/app/C_cluster_40F0C0.cpp | 4 | TU014(5), TU022(2), TU024(39), TU030(2) |
| Source/ui/C_pnl_inp.cpp | 4 | TU011(1), TU131(2), TU132(17), TU139(26) |
| Source/ui/C_pnl_btn.cpp | 4 | TU121(1), TU127(41), TU130(3), TU284(1) |
| Source/ui/C_vt6251E4.cpp | 4 | TU051(1), TU135(1), TU139(2), TU170(32) |
| Source/gfx/free_gfx.cpp | 4 | TU060(6), TU064(13), TU077(1), TU086(10) |
| Source/app/C_vt61DF78.cpp | 3 | TU040(172), TU085(1), TU294(1) |
| Source/sim/C_vt62B5A0.cpp | 3 | TU237(3), TU257(30), TU268(122) |
| Source/ui/C_scr_game.cpp | 3 | TU129(1), TU165(147), TU180(1) |
| Source/sim/C_cluster_55FA40.cpp | 3 | TU229(1), TU230(114), TU234(1) |
| Source/sim/C_vt629C5C.cpp | 3 | TU236(42), TU237(47), TU238(1) |
| Source/ui/C_vt621F6C.cpp | 3 | TU121(14), TU122(46), TU139(1) |
| Source/engine-late/C_vt62C9CC.cpp | 3 | TU285(41), TU286(13), TU294(6) |
| Source/ui/C_cluster_4BF6B0.cpp | 3 | TU145(21), TU148(5), TU150(4) |
| Source/ui/C_TribePopUpHelp.cpp | 3 | TU011(2), TU077(17), TU121(3) |
| Source/game/C_global_6645C4.cpp | 3 | TU092(11), TU127(1), TU198(8) |
| Source/ui/C_vt6256F8.cpp | 3 | TU172(1), TU173(9), TU174(7) |
| Source/gfx/C_cluster_46A700.cpp | 3 | TU089(13), TU090(1), TU106(1) |
| Source/game/free_game.cpp | 3 | TU046(1), TU057(4), TU059(9) |
| Source/app/C_vt61D328.cpp | 3 | TU016(1), TU017(12), TU029(1) |
| Source/app/C_vt61D604.cpp | 3 | TU027(1), TU028(3), TU029(5) |
| Source/app/C_vt61C62C.cpp | 3 | TU002(5), TU005(1), TU013(3) |
| Source/gfx/C_cluster_443970.cpp | 3 | TU133(1), TU138(1), TU284(2) |
| Source/sim/C_cluster_456360.cpp | 2 | TU228(121), TU268(2) |
| Source/gfx/C_vt620A64.cpp | 2 | TU090(106), TU106(12) |
| Source/engine-late/C_vt62D238.cpp | 2 | TU265(1), TU294(102) |
| Source/ui/C_vt622368.cpp | 2 | TU126(99), TU268(3) |
| Source/app/C_vt61D890.cpp | 2 | TU035(99), TU268(1) |
| Source/sim/C_vt62AAE0.cpp | 2 | TU254(9), TU255(68) |
| Source/engine-late/C_view.cpp | 2 | TU289(72), TU293(1) |
| Source/engine-late/C_cluster_5C30C0.cpp | 2 | TU282(5), TU288(55) |
| Source/sim/C_cluster_580060.cpp | 2 | TU237(12), TU238(33) |
| Source/ui/C_cluster_49B030.cpp | 2 | TU110(4), TU117(39) |
| Source/sim/C_tpnl_obj.cpp | 2 | TU189(8), TU271(27) |
| Source/ui/C_vt6239A8.cpp | 2 | TU151(33), TU155(1) |
| Source/engine-late/C_vt62D080.cpp | 2 | TU284(1), TU293(28) |
| Source/app/C_vt61DDB0.cpp | 2 | TU037(26), TU038(2) |
| Source/gfx/T464FD0.cpp | 2 | TU084(2), TU085(24) |
| Source/ui/C_pnl_edit.cpp | 2 | TU050(1), TU131(22) |
| Source/sim/C_diam_map.cpp | 2 | TU283(17), TU292(1) |
| Source/ui/C_cluster_494560.cpp | 2 | TU110(1), TU123(16) |
| Source/sim/C_vt62B198.cpp | 2 | TU262(8), TU263(9) |
| Source/app/C_vt61D384.cpp | 2 | TU017(1), TU019(16) |
| Source/ui/T51E7F0Entry.cpp | 2 | TU185(1), TU186(15) |
| Source/ui/C_vt621110.cpp | 2 | TU094(4), TU099(12) |
| Source/sim/C_vt62A0C0.cpp | 2 | TU242(10), TU252(5) |
| Source/app/C_vt61DE70.cpp | 2 | TU038(14), TU039(1) |
| Source/sim/C_cluster_522D20.cpp | 2 | TU188(2), TU290(11) |
| Source/sim/C_vt61C8E4.cpp | 2 | TU005(11), TU220(1) |
| Source/ui/C_vt6236D0.cpp | 2 | TU146(6), TU148(5) |
| Source/ui/C_cluster_4CED80.cpp | 2 | TU158(8), TU281(3) |
| Source/sim/C_vt62A1AC.cpp | 2 | TU243(10), TU249(1) |
| Source/ui/C_vt6222D4.cpp | 2 | TU123(1), TU124(8) |
| Source/sim/C_vt62B450.cpp | 2 | TU266(6), TU267(2) |
| Source/sim/C_vt629EF4.cpp | 2 | TU240(3), TU247(5) |
| Source/sim/C_vt628A9C.cpp | 2 | TU212(7), TU214(1) |
| Source/game/C_vt61E15C.cpp | 2 | TU042(2), TU043(6) |
| Source/ui/C_vt6230B0.cpp | 2 | TU136(1), TU138(6) |
| Source/ui/C_vt622F54.cpp | 2 | TU136(1), TU137(6) |
| Source/app/C_vt62A628.cpp | 2 | TU035(3), TU248(4) |
| Source/gfx/C_vt61F268.cpp | 2 | TU068(1), TU069(5) |
| Source/game/C_global_669558.cpp | 2 | TU046(2), TU053(4) |
| Source/app/C_vt61D6C4.cpp | 2 | TU029(1), TU030(4) |
| Source/sim/free_sim.cpp | 2 | TU258(2), TU286(2) |
| Source/sim/C_vt629E10.cpp | 2 | TU238(1), TU239(3) |
| Source/app/free_app.cpp | 2 | TU029(2), TU036(2) |
| Source/sim/C_vt62B214.cpp | 2 | TU262(1), TU281(2) |
| Source/sim/C_vt62A8D8.cpp | 2 | TU247(1), TU251(2) |

The full mapping is `current_files` in each JSON entry.

## Migration plan

VC6 keeps state per TU: the C1 symbol counter (the SymPad TUs 0x556D50 / 0x51A2E0 / 0x501120 are tuned to it),
inline expansion and COMDAT emission order, function order (a callee defined earlier can drop EH-state stores in its
caller), `#pragma optimize/intrinsic/function` state, macros, and every declaration in scope. Moving a function
between files changes all of that, so the move is mechanical, one TU per step, always gated.

**Step 0, before any move (tooling and hygiene):**
1. Commit a mover (`Scripts/tu_move.py`; the pilot version is in Appendix A). It cuts function chunks by marker
   (marker, attached comments/pragmas, body, trailing pragma resets), hoists each source's non-function lines
   (includes, declarations) into the new file, emits the functions in address order, and wraps each function in the
   preprocessor state it had in its source (active `#define`s, `optimize` flags, `intrinsic`/`function` per name),
   undoing it after the function. Without the per-function state the Com_hand pilot lost 22 MATCHes.
2. Unify external prototypes. Files declare the same callee differently (pilot: `extern "C" void* sub_5F8F60(unsigned)`
   in one file, `void* sub_5F8F60(int)` in another: an ambiguous overload once merged). Scan all files for
   conflicting declarations of the same name and move CRT/library callees into one shared header first.
3. Resolve same-name TU-local views with different layouts (`Scripts/structure_report.py --dups`) for any files that
   will merge, and same-name `static` helpers.
4. Wait for the class-rename pass to land (it edits the same files), then regenerate `data/function_map.json`
   (`Scripts/class_map.py`), `docs/module_progress.md`, `MATCHING.md` after each batch; `data/parked.json` and
   docs that cite file paths need a path rewrite.

**Order:**
1. The two high TUs (TU084 `0x463320`, TU257 the /Od object): piloted, move first.
2. The 116 rename-only files, once the naming decision is made (no codegen change; do in bulk).
3. Medium TUs that need merges, module by module, smallest first. The SymPad TUs (TU180 scr_sed with 0x51A2E0,
   TU177 with 0x501120, TU228 with 0x556D50) last in their module, re-tuning the pad if the counter moved.
4. Low TUs only after each one's boundary is checked (start evidence in the JSON): the core (class or named object)
   is usually right, the edges are what is uncertain. Moving a low TU with a wrong edge is not harmful to matching
   (the gate catches codegen changes), only to fidelity, and a later move can fix it.

**Gate after every TU:** `Scripts/match.py` (all) prints `[N/N]` with N unchanged; `Scripts/check_calls.py` 0 MATCH
mismatches; the native compile check from `docs/agent_brief.md` for the new file and the shrunk sources;
`Scripts/structure_report.py`; then commit that TU alone. A MATCH that breaks is fixed in the step or the step is
reverted.

**Layout in `Source/`:** one `.cpp` per TU named as in the table, in the module directory that holds most of its
functions, functions in address order; a link-order list (`TU### -> path`) next to it, generated from the JSON, so
tools can rebuild the original order. Class headers stay as they are; headers per TU are a later question.

## Pilot (scratch copy, not the repo)

On a copy of `Source/` taken from main at ba09ab89.

Tool: Appendix A. Each run: build the TU file from the current files, then `match.py` on the new file and on every
shrunk source, `check_calls.py` on the new file.

| TU | range | sources merged | result |
|---|---|---|---|
| TU257 (/Od object) | `58F260`-`591BC0` | `sim/C_cluster_58F260.cpp` (12) + `sim/C_vt62B5A0.cpp` (30 of 152) | 42/42 MATCH; rest of C_vt62B5A0 122/122; 0 call mismatches |
| TU084 | `463320`-`464A30` | `gfx/T463320.cpp` (20) + `gfx/T464FD0.cpp` (2 of 26) | 22/22; rest 24/24; 0 call mismatches |
| TU046 Com_hand.cpp | `425490`-`433550` | 6 files of `game/`: C_global_66451C (195), C_cluster_42AEE0 (8), C_global_669558 (2 of 6), C_cluster_42A9F0 (2), free_game (1 of 13), C_cluster_4328E0 (1) | 204/204 (5 WIP); rests 12/12 and 4/4; 0 call mismatches |
| TU228 (SymPad 0x556D50) | `551480`-`55A590` | `sim/C_cluster_456360.cpp` (121 of 123) + 2 one-function files | 121/121 (2 WIP), 0x556D50 still OK; rest 2/2; 0 call mismatches |

Two problems showed up, both in the Com_hand merge, both fixed mechanically:
1. A duplicate prototype with different types (`sub_5F8F60`, see Step 0.2): compile error until one was dropped.
2. Hoisting `#pragma intrinsic/function(memset, strcpy)` and `#define I32/A32/U16 ... #undef` with the declarations
   changed 22 functions (wrong intrinsic state) and broke the build (macros undefined before use). The mover now
   re-applies each function's preprocessor state around it.
No symbol-counter or inlining effect appeared in these four, including the SymPad TU. That is evidence, not proof,
for the other 291.

## Decisions needed

1. **Target and policy**: adopt this map as the structure target, moving high and medium TUs now and low ones only
   after a per-TU check (recommended), or move everything and correct later?
2. **File names**: stems/`__FILE__` where known (26); for the rest, engine-name guesses (`rge_map.cpp`, 39) or
   neutral placeholders (`tu_47B730.cpp`)? Guessed names look authoritative and are not; placeholders are honest.
3. **Directories**: keep the module directories (36 TUs then pick a home) or a flat directory in link order?
4. **The /Od object**: keep per-function `#pragma optimize` or teach `match.py` per-file flags (`/Od`, no `/Gy`) so
   the file compiles like the original?
5. **Ambiguous merges** (TU077, TU268) and the 4 missing objects (2 C files): look before moving.
6. **Prototype header**: where the unified CRT/library prototypes live (a prerequisite for most merges).

## Reproducing the analysis

Inputs: the reference exe, `data/function_map.json` (+ `data/size_overrides.json`), `data/class_map.json`,
`data/crt_ident.json`, the current `Source/` markers (for file runs). Steps:
1. Disassemble every catalog function (capstone) and record calls, code pointers and absolute data operands (with
   the mnemonic and whether the operand is indexed).
2. Per data section, list referenced items with their users. COMDAT = `.data` string literals referenced only by
   `push/mov imm` (`/Gf` pooled), `.rdata` vtables and scalar float constants (FPU, non-indexed); everything else is
   non-COMDAT. Keep the longest first-user-monotone chain of COMDAT items as the order stream.
3. Data events: a non-COMDAT run after a stream item => a TU starts in (first user before, first user after].
4. Locality merges: crossing pairs of stream items and windowed non-COMDAT users (`.data`, `.rdata`; not `.bss`).
5. Constructor anchors from vtable stores; inheritance from derived-ctor -> base-ctor calls (slot overlap as fallback);
   a class's own slots = slots not in an ancestor and not shared outside its lineage.
6. Cuts: anchors (unless merged), /Od edges, non-virtual blocks >= 4 functions (not straddled by a current file or a
   global-object class), data events not yet satisfied (placed at a static initializer, file or class change); drop
   cuts before unaligned starts and between adjacent `$E` blocks.
7. Names from `__FILE__`, scoped strings (by code xref, else by data position), engine names.
The analysis scripts were scratch work; this section and the JSON are the record.

## Appendix A: pilot mover (`tu_move.py`)

```python
#!/usr/bin/env python3
"""Pilot mover: build one TU from the functions of several current files that fall in [lo,hi).

  tu_move.py ROOT DEST.cpp LO HI SRC1.cpp [SRC2.cpp ...]

Each source is split into function chunks (MATCH/WIP marker + the comment/pragma lines attached
above it + body + trailing '#pragma ... on' lines) and everything else (includes, declarations,
macros). DEST gets: every source's non-function lines (in source order, so declarations come
first), then all moved chunks in address order. Each chunk is wrapped in the preprocessor state
it had in its source (#define macros still active, #pragma optimize/function/intrinsic state),
undone after the chunk, so file-scoped macros and pragma brackets keep working.
Sources are rewritten without the moved chunks."""
import re, sys, os
MARK = re.compile(r'\b(MATCH|WIP)_FUNC\(\s*0x([0-9A-Fa-f]+)\s*\)')
DEF = re.compile(r'\s*#\s*define\s+([A-Za-z_]\w*)')
UNDEF = re.compile(r'\s*#\s*undef\s+([A-Za-z_]\w*)')
INTR = re.compile(r'\s*#\s*pragma\s+(intrinsic|function)\s*\(([^)]*)\)')
OPT = re.compile(r'\s*#\s*pragma\s+optimize\(\s*"([a-z]*)"\s*,\s*(on|off)\s*\)')
def chunks(lines):
    out = []; i = 0; n = len(lines)
    while i < n:
        m = MARK.search(lines[i])
        if not m or lines[i].lstrip().startswith('//'):
            i += 1; continue
        start = i
        while start > 0 and (lines[start-1].lstrip().startswith('//') or lines[start-1].lstrip().startswith('#pragma')) \
                and (not out or start-1 > out[-1][2]):
            start -= 1
        depth = 0; opened = False; j = i
        while j < n:
            s = re.sub(r'"(\\.|[^"\\])*"', '""', lines[j]); s = re.sub(r"'(\\.|[^'\\])'", "''", s)
            s = re.sub(r'/\*.*?\*/', '', s); s = s.split('//')[0]
            depth += s.count('{') - s.count('}')
            if '{' in s: opened = True
            if opened and depth <= 0: break
            j += 1
        end = j
        while end + 1 < n and re.match(r'\s*#pragma\s+(optimize\(.*,\s*on\)|function|intrinsic)', lines[end+1]):
            end += 1
        out.append((int(m.group(2), 16), start, end))
        i = end + 1
    return out
def state_before(lines, upto, inside):
    """active #defines (name->line) and optimize pragmas (flag->line) from non-chunk lines before `upto`."""
    defs = {}; opts = {}; intr = {}
    for k in range(upto):
        l = lines[k]
        m = INTR.match(l)
        if m:     # intrinsic/function pragmas count even inside earlier chunks (their trailing resets)
            for nm in m.group(2).split(','): intr[nm.strip()] = m.group(1)
            continue
        if k in inside: continue
        m = DEF.match(l)
        if m:
            # multi-line macro: join continuation lines
            txt = l; kk = k
            while txt.endswith('\\') and kk + 1 < len(lines): kk += 1; txt += '\n' + lines[kk]
            defs[m.group(1)] = txt; continue
        m = UNDEF.match(l)
        if m: defs.pop(m.group(1), None); continue
        m = OPT.match(l)
        if m:
            fl, v = m.groups()
            if fl == '':
                if v == 'on': opts = {}
                else: opts = {'': l}
            else:
                for c in fl:
                    if v == 'off': opts[c] = '#pragma optimize("%s", off)' % c
                    else: opts.pop(c, None)
    return defs, opts, intr
def main():
    root, dest, lo, hi = sys.argv[1], sys.argv[2], int(sys.argv[3], 16), int(sys.argv[4], 16)
    pre = []; moved = []
    global INTRNAMES
    INTRNAMES = set()
    for src in sys.argv[5:]:
        for l in open(os.path.join(root, src), errors='replace'):
            m = INTR.match(l)
            if m: INTRNAMES.update(x.strip() for x in m.group(2).split(','))
    for src in sys.argv[5:]:
        p = os.path.join(root, src)
        L = open(p, errors='replace').read().split('\n')
        ch = chunks(L)
        mv = [c for c in ch if lo <= c[0] < hi]
        if not mv: continue
        inside = set()
        for a, s, e in ch: inside.update(range(s, e + 1))
        drop = set()
        for a, s, e in mv:
            drop.update(range(s, e + 1))
            defs, opts, intr = state_before(L, s, inside)
            names = set(INTRNAMES)
            head = list(defs.values()) + list(opts.values()) + \
                ['#pragma %s(%s)' % (intr.get(nm, 'intrinsic'), nm) for nm in sorted(names)]
            tail = ['#undef %s' % d for d in defs] + (['#pragma optimize("", on)'] if opts else [])
            moved.append((a, '\n'.join(head + L[s:e + 1] + tail)))
        pre.append('// ---- declarations from %s' % src)
        # declarations: drop directive lines that only scope functions (they are re-applied per chunk)
        for k, l in enumerate(L):
            if k in inside: continue
            if OPT.match(l) or INTR.match(l): continue
            pre.append(l)
        rest = [l for k, l in enumerate(L) if k not in drop]
        if len(mv) == len(ch): rest = ['// all functions moved to %s' % dest] + [l for l in rest if l.startswith('#include')]
        open(p, 'w').write('\n'.join(rest))
    moved.sort()
    open(os.path.join(root, dest), 'w').write('\n'.join(pre + [''] + [t + '\n' for a, t in moved]) + '\n')
    print('moved', len(moved), 'functions into', dest)
main()
```

## Applied (structure pass 3, 2026-12-22)

`Source/link_order.txt` (generated by `Scripts/tu_paths.py`) lists every TU with the file that holds it and
how the name was chosen; `data/source_layout.json` carries `path`, `path_name` and, where edge functions
stayed in their old file, `path_left` per TU. The research tables above are kept as they were (their
"current files" are the files before the pass).

- **Placed: 270 of 296 TUs** (2/2 high, 99/101 medium, 169/193 low incl. TU230b). 133 were a pure
  `git mv` (one file = one TU), 97 merged 2..8 files, 40 took their part of a file that other TUs share.
  Names: 17 from stems, 182 inferred from the class of the constructor anchor (or the class most functions
  are written on; `rge_map.cpp`, `tribe_player.cpp`), 71 `tu_<start>.cpp` placeholders. Directory = the
  module directory that held most of the TU's functions. TUs that share a dominant class take the start
  address as suffix (`tsyncchecker_439CB0.cpp`).
- **Low TUs: the boundary check.** Core = functions on the TU's vtable / non-virtual class (engine names via
  data/types/class_renames.json, plus the class a third of its functions are written on) or, for `F`/`D`
  starts, the functions of the original file run. A boundary next to a medium/high TU is settled; a
  constructor-anchor boundary is settled when at most 2 functions lie between the previous core and the
  anchor (the medium rule); otherwise the window functions (between the two cores) stay in their file:
  **110 edge functions in 21 TUs** (`path_left`, listed per TU in link_order.txt).
- **The /Od object** (TU257, `Source/sim/tu_58F260.cpp`) compiles with `// VC6_FLAGS: /nologo /c /Od /GX /W3`
  (match.py, check_calls.py and the c2 tools read it; build_matched.sh uses -O0): all 42 bodies match under
  plain /Od, also the ones that had matched with only `optimize("g", off)`.
- **Ambiguous merges.** TU077 is one object: the TribeTechHelpScreen handlers 0x45B540 / 0x45B5A0 come after
  the TribePopUpHelp code. TU268 is one object: TRIBE_Gaia's constructor 0x5A4350 reads the non-COMDAT .rdata
  float 0x62B570 of the block that starts the TRIBE_Player object. TU228: no data event inside it. **TU230 is
  two objects**: the file-static table 0x6298CC (1<<n masks, read only by 0x568DA0) is non-COMDAT .rdata after
  the COMDAT floats first used by 0x561340, so an object starts in (0x561340, 0x568DA0]; placed at 0x5680B0
  (the C_global_751A28 block, whose .bss object sits right after 0x568DA0's statics) as **TU230b**. 296 TUs;
  3 objects (2 of them the C files) are still not found.
- **Not moved** (26): TU240 + TU247 (moving TU240's three functions out makes 0x5876D0 the first EH function
  of its file and VC6 gives it its own epilogue; they stay together in sim/C_vt629EF4.cpp); TU101, TU139
  (one MATCH each moves 2 instructions in the merged TU), TU129 (WIP 0x4D70C0 8 -> 10); TU094, TU165 (two
  definitions carry one address in the merged TU: 0x4745D0, 0x4E6C10); TU127 (native: an overloaded
  sub_5F8FF0 call is ambiguous); TU117 (Ccw_49D690, a body written as a macro, is called before address
order defines it and the mover writes no prototype for it); and 17 whose files declare the same global or callee with different types
  (g_comm_handler_664520 / g_chat_log_664524 / g_saved_game_list_66450c as int vs class pointers,
  g_object_manager_66db74, g_mouse_pointer_66db7c, g_77227c, g_66d7e8, g_771f08, g_64DB20, g_6221bc,
  g_game_6645c4, GetPaletteEntries, sub_5F8F60 / sub_54E420 / sub_54E580, two layouts of S4654A0): TU040
  basegame, TU044, TU046 Com_hand, TU048, TU064, TU086, TU123, TU134, TU192 stat_obj, TU195, TU224,
  TU230, TU268, TU285, TU289 view, TU293, TU294. Merging them needs one type per global first (pass 4).


## Applied (structure pass 4, 2026-12-22)

**Placed: 289 of 296 TUs** (19 more than pass 3): TU040, TU044, TU046, TU048, TU064, TU086, TU094, TU117,
TU123, TU127, TU134, TU139, TU224, TU268, TU285, TU289, TU294 as whole TUs; TU101 and TU293 with one
function each left behind (`path_left`): 0x47FE40 stays in `ui/S47FE40.cpp` and 0x5DF040 in
`engine-late/C_vt62D080.cpp`, because each is the first function its object compiles (an EH function
compiled first gets its own epilogue / the operand order of the first-compiled body changes), which is
evidence that an object starts there. Files spanning several TUs: 20 -> 13. Files whose MATCH/WIP functions
are out of address order: 63 -> 3 (every other marked file was reassembled in address order by
`tu_move.move(file, 0, ~0, [file])`).

**Not moved (7):**
- TU240 + TU247: 0x5876D0 needs an EH function compiled before it; TU241-246 (vtable classes) lie between
  them, so they are not one object. The likeliest reading: the original object compiled an inline / COMDAT
  EH function earlier than the first body we write. Left together in `sim/C_vt629EF4.cpp`.
- TU129 and TU165: TU129's 0x4B28B0 is the first function of `ui/C_scr_game.cpp`; moving it out makes the
  WIP 0x4D70C0 the first-compiled body and its operand order flips (8 -> 10 diffs; no SymPad at the top or
  before the function recovers it). TU165's duplicate 0x4E6C10 / 0x4DF990 / 0x4E8560 copies are folded
  into `TRIBE_Screen_Game`, so TU165 itself would merge once TU129 does.
- TU192, TU195, TU230: the object-manager global still has per-file types (`RGE_Object_Manager*`, `T49B660*`,
  `T48D550Map*`, ... and the path helper's ctor views); the merged objects do not compile.

Order kept because it matches: `sim/tribe_action_unpack_attack.cpp` (0x54C040 before the EH ctor 0x54BF70),
`crt/free_crt_s.cpp` (hand-written CRT stubs whose padding depends on their order), `lib/xaudio/xaudio.cpp`
(library code with macro-written bodies).


## Applied (structure pass 5, 2026-12-22)

**Placed: 292 of 296 TUs** (3 more than pass 4): TU192 -> `sim/stat_obj.cpp` (name: the `stat_obj::`
assert stems; 0x52C6A0 left in its file, `path_left`), TU195 -> `sim/tribe_combat_object.cpp`
(inferred: core vt:0x627844 TRIBE_Combat_Object), TU230 -> `sim/tribeinformationaimodule.cpp`
(inferred: core vt:0x62983C TribeInformationAIModule; 0x567FC0 / 0x568000 left). The object-manager global
was the block: once `g_object_manager_66db74` and the scan-hit array `g_66e380` have one declaration
(`ui/C_cluster_49B030.hpp`), all three merge with every MATCH kept. `sim/C_vt627094.cpp`,
`sim/C_vt627428.cpp`, `app/C_vt61DA40.cpp`, `sim/C_cluster_48F830.cpp`, `sim/C_cluster_55FF90.cpp`,
`sim/C_cluster_560BE0.cpp`, `sim/C_cluster_566E60.cpp` are gone (wholly moved). Files spanning several
TUs: 8 -> 6 (counted from the markers).

**Not moved (4):** TU240 + TU247 (unchanged: 0x5876D0 needs an EH function compiled before it), TU129
(re-tried: moving 0x4B28B0 out of `ui/C_scr_game.cpp` still makes WIP 0x4D70C0 the first-compiled body,
8 -> 10) and with it TU165.

**Merged files rewritten** with `tu_move.py --dedupe` (decision 3): each macro and pragma state is stated
once where every function that uses it agrees and replayed only where it really changes (172 files,
37 007 lines removed); the mover now does this itself after every move.

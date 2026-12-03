# Agent progress log

One line per commit: date, hash, +matched, WIP parked, structuring done, facts found.
Baseline at start of this session: `[2730/2730] MATCH_FUNCs OK, 90 WIP`.

| date | commit | matched | notes |
|---|---|---|---|
| 2026-12-03 | (this commit) | +8 → 2738 | Cycle 1: C_vt627428 slots 5306F0/531B50/531F30/532C60/537B30/52DB00/52F840/52EA20/52EA90; matched 531B50, 531F30, 532C60, 537B30, 52F840, 52DB00 (+6). C_vt620C7C slots 474550/474590/4779C0/477AA0; matched 474550, 474590, 4779C0 (+3; net +8 because one marker reclassified). WIP parked: 5306F0 (register phase), 52EA20/52EA90 (arg preloads), 477AA0 (store scheduling). Ownership facts: C_vt627428 is a 0x61CE24-derived unit-family class (slots reuse 41A3F0/408200/48CE80 bodies); C_vt620C7C fields +0xC8/+0xD0/+0xE0..+0x104 belong to the master type and also appear in C_vt62B198/C_vt62B0A8 vtables. Native build: 281 TUs ok / 0 failed, 0 probe failures; boot printed `menu populated: 47C4=10`. |
| 2026-12-03 | (this commit) | +6 → 2744 | Cycle 2: C_vt627428 slots 52EFF0, 52F7F0, 52F850, 531860, 5318E0, 527A10 matched. Fixed 52EFF0 to `char id` + inverted early-out (raw `mov eax,[esp+8]; cmp al`), 52F7F0 by rebuilding the Vt627428 local vtable (16 slots -> Vt_40=+0x40, 8 slots -> Vt_64=+0x64), 52F850 by `short GetNext/Set` + re-reading field_10/field_18. 531860/5318E0 reuse 5317D0's `if (field_48 || field_218 != g_61C584 || (Vt1&&Vt2))` OR-chain with 5278A0/527940 tails. 527A10 is a 0x627428 slot +0x18 game-screen gate (switch by `(unsigned char)g_6645c4->field_70`, cases 0/-20/1/-528BB0/2,3/-528570). WIP parked: 52DBA0 (x87 clamp temp spill), 527A90 (gate matches structurally but 5283B0/5287F0 arg-preload sites swap eax/edx), 52E420 (slot +0x24 deferred: catalog size 1535 bytes, the +0x249==0 path resumes at 0x52E47B past the early ret, so >1 KB). Full gate [2744/2744], 97 WIP; build 281 ok/0 failed, 0 probe failures; boot `menu populated: 47C4=10`. |
| 2026-12-03 | (this commit) | +4 → 2748 | Cycle 3: C_vt621110 (vtable 0x621110) slots 477C00, 477C30, 4778C0, 477AE0 matched in ui/C_vt620C7C.cpp. 477C00/477C30 are thiscall vtable slots (ecx stays `this`), so the old `extern __stdcall sub_477C00/477C30` free-function shortcut in the two 474550/474590 dispatchers was replaced with real methods (dispatchers still match). 4778C0/477AE0 are EH-frame bodies from a `new` expression: placeholder classes had to be padded to the real allocation sizes 0x12C/0xF8 for `operator new` to emit the right push. Ownership fact: C_vt620C7C.cpp's local class is actually vtable 0x621110 (C_vt621110); vtable 0x620C7C view still needs merging. 401500 left WIP (same eax/edx vtable-load swap in its last two SetState blocks; intrinsic). Full gate [2748/2748], 97 WIP; build 281 ok/0 failed, 0 probe failures; boot `menu populated: 47C4=10`. |

## Not functions
- 16–18 byte catalog entries with 0 calls (e.g. 0x40E7A3, 0x555DE7 family) are fragments/thunks; do not force matches.

## Open ownership questions for the next session
- C_vt620C7C vs C_vt62B198/C_vt62B0A8: same prefix layout/vtable slots (474550/474590, 4779C0/477AA0, 47A930). One of these should become the authoritative base header; currently three local views.
- C_vt627428 vs C_vt627094 vs C_vt61CE24: evidence says the 0x627428/0x627094 vtables derive from 0x61CE24; headers still keep independent field views.

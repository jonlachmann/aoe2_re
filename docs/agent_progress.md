# Agent progress log

One line per commit: date, hash, +matched, WIP parked, structuring done, facts found.
Baseline at start of this session: `[2730/2730] MATCH_FUNCs OK, 90 WIP`.

| date | commit | matched | notes |
|---|---|---|---|
| 2026-12-03 | (this commit) | +8 → 2738 | Cycle 1: C_vt627428 slots 5306F0/531B50/531F30/532C60/537B30/52DB00/52F840/52EA20/52EA90; matched 531B50, 531F30, 532C60, 537B30, 52F840, 52DB00 (+6). C_vt620C7C slots 474550/474590/4779C0/477AA0; matched 474550, 474590, 4779C0 (+3; net +8 because one marker reclassified). WIP parked: 5306F0 (register phase), 52EA20/52EA90 (arg preloads), 477AA0 (store scheduling). Ownership facts: C_vt627428 is a 0x61CE24-derived unit-family class (slots reuse 41A3F0/408200/48CE80 bodies); C_vt620C7C fields +0xC8/+0xD0/+0xE0..+0x104 belong to the master type and also appear in C_vt62B198/C_vt62B0A8 vtables. Native build: 281 TUs ok / 0 failed, 0 probe failures; boot printed `menu populated: 47C4=10`. |

## Not functions
- 16–18 byte catalog entries with 0 calls (e.g. 0x40E7A3, 0x555DE7 family) are fragments/thunks; do not force matches.

## Open ownership questions for the next session
- C_vt620C7C vs C_vt62B198/C_vt62B0A8: same prefix layout/vtable slots (474550/474590, 4779C0/477AA0, 47A930). One of these should become the authoritative base header; currently three local views.
- C_vt627428 vs C_vt627094 vs C_vt61CE24: evidence says the 0x627428/0x627094 vtables derive from 0x61CE24; headers still keep independent field views.

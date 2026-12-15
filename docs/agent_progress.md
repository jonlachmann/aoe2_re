# Agent progress log

Read only the **Current state** block (it is short on purpose). Update it at the end of
a round; don't grow it. Append log lines without reading the file first:
`cat >> docs/agent_progress.md <<'EOF'` … `EOF`. History before 15 Dec 2026:
docs/agent_progress_archive.md (frozen; grep it, don't read it).

## Current state (2026-12-15)
- Gate: `[6646/6646] MATCH_FUNCs OK, 373 WIP` (incl. 104 generated asm-band functions).
- Every game function outside the CRT carries a marker. Unmarked left: 10
  XAudio bodies (VC5 toolchain, `Source/lib/xaudio/`) and the CRT band (>= 0x5F8EE0, last).
- The work queue is the open WIPs: `./venv/bin/python Scripts/match.py --next 30` lists them
  closest first (instructions differing, from the last full run). Many differ by 1–5
  instructions.
- Parked (do not reopen without a new lever): 207 WIPs in data/parked.json (`Scripts/lookup.py
  0xADDR` shows the reason). ~40% are register-allocation ties, ~15% cross-jump/block layout.
- New levers since the old log (docs/matching.md): SIB base/index order (named field pointer
  or dead locals), the C1 symbol counter (`SymPad_<ADDR>` enum), x87 parenthesised
  operands, and the C2 logs (`Scripts/c2/*.sh`, docs/c2_tools.md) for register/block diffs.
- Hierarchies settled (docs/class_names.md): unit chain C_vt627094 (0xA4) <- C_vt61CE24
  (0x138) <- C_vt627844 (0x1AC) <- C_vt627428 (0x258); record chain S4781E0 <- C_vt620D6C
  <- C_vt621110 <- C_vt620C7C <- C_vt620E50 <- C_vt621028 / C_vt62B198 <- C_vt62B0A8.
- Structure numbers (`Scripts/structure_report.py`): 320 view-class MATCH bodies, 2
  duplicate class names (deliberate native shims), 2,759 weak native stubs, placeholders
  field_XX 805 / M_xxxxxx 836 / unnamed slots 525.

## Log (one line per batch commit, newest last)
| date | commit | total | what |
|---|---|---|---|
| 2026-12-15 | 37e9349b | 6471 | Tools: --next / dashboard use real functions only; log restarted, old log archived |
| 2026-12-15 | 9abb07e8 | 6602 | Matching: sim/xaudio +3 MATCH (0x525F50, 0x5F1ED0, 0x5F4280) |
| 2026-12-15 | (waves 8-11) | 6646 | 4 Claude agent waves: +~70 MATCH, 13 logic bugs fixed in WIP bodies, 207 parked; lessons in docs/matching.md |

# Agent progress log

Read only the **Current state** block (it is short on purpose). Update it at the end of
a round; don't grow it. Append log lines without reading the file first:
`cat >> docs/agent_progress.md <<'EOF'` … `EOF`. History before 15 Dec 2026:
docs/agent_progress_archive.md (frozen; grep it, don't read it).

## Current state (2026-12-15, night)
- Gate: `[6653/6653] MATCH_FUNCs OK, 366 WIP`. 6,650 of 7,527 functions (88.3%), 72.2% of code.
  Every game function outside the CRT has a marker; unmarked: 10 XAudio bodies and the CRT band.
- Work queue, in order (docs/agent_instructions.md "Priority order"):
  1. data/reopened.json: 14 WIPs the colour-order study proved are (mostly) register-priority
     order, each with its target. Use the what-if workflow and Rules 1-2.
  2. `./venv/bin/python Scripts/match.py --next 30`: open WIPs closest first (accurate counts now).
- Parked: 186 in data/parked.json (`Scripts/lookup.py 0xADDR` shows why). Don't reopen without a
  new lever. ~40% register ties, ~15% cross-jump/layout, the rest CSE/loop vars, frame slots, x87.
- Newest levers (docs/matching.md, read the sections after "Wave 8 lessons"): logic-bug checks,
  block-structure rewrites, symbol-id operand order (field pointer + pads), Rule 1 (duplicate
  bodies raise priority) and Rule 2 (split a hot redefinition), what-if allocator.
- Waves 8-11 (Claude agents, 15 Dec) used all files; nobody else is editing the tree now.
- Hierarchies (docs/class_names.md): unit chain C_vt627094 (0xA4) <- C_vt61CE24 (0x138) <-
  C_vt627844 (0x1AC) <- C_vt627428 (0x258); record chain S4781E0 <- C_vt620D6C <- C_vt621110 <-
  C_vt620C7C <- C_vt620E50 <- C_vt621028 / C_vt62B198 <- C_vt62B0A8.

## Log (one line per batch commit, newest last)
| date | commit | total | what |
|---|---|---|---|
| 2026-12-15 | 37e9349b | 6471 | Tools: --next / dashboard use real functions only; log restarted, old log archived |
| 2026-12-15 | 9abb07e8 | 6602 | Matching: sim/xaudio +3 MATCH (0x525F50, 0x5F1ED0, 0x5F4280) |
| 2026-12-15 | (waves 8-11) | 6646 | 4 Claude agent waves: +~70 MATCH, 13 logic bugs fixed in WIP bodies, 207 parked; lessons in docs/matching.md |
| 2026-12-15 | (this commit) | 6653 | Colour-order study: Rules 1-2 (+7), what-if tools in Scripts/c2/whatif, 14 WIPs reopened (data/reopened.json) |
| 2026-12-15 | (this commit) | 6656 | Matching: gfx/app +3 MATCH (0x467310, 0x470EA0, 0x4153F0); parked 0x447E00, 0x4C3110, 0x4B1E60, 0x577200, 0x52B110, 0x440A20, 0x48D580, 0x48D680; fact: inline tx/ty casts keep the tx spill across the ty ftol in 0x4153F0 |
| 2026-12-16 | (this commit) | 6658 | Matching: sim +2 MATCH (0x530770, 0x59F7F0); parked 0x57D850 (GrowT ternary diff 2 scheduling) + prior parked WIPs; fact: direct world-field re-read for t fixes Make_1c CSE in 0x530770; split guard raw masters read before local fixes type re-read in 0x59F7F0 |
| 2026-12-16 | (this commit) | 6658 | Tools: Scripts/permute/permute.py VC6 tree-sitter permuter (19 weighted mutations, batch/resumable, --report); match.py compile_tus out_dir/quiet/tempfile refactor verified full-run output identical [6658/6658]; rediscovery 4/4 0 diff (0x467310 3.2s, 0x470EA0 10.6s, 0x455590 9.5s, 0x541440 1.9s), all mutations parse+compile; compiles/min 193-939 per job with --jobs 4; docs/permuter.md |
| 2026-12-16 | (this commit) | 6659 | Matching: batch permuter +1 MATCH 0x5F4100 (XaRingUsed, VC5 xaudio; removed wr local, ordered r->wr_8 + (r->end_4 - r->base_0) - rd; dead pad pad0 keeps TU symbol counter for 0x5F6D60); unparked 0x5F4100; batch diff<=2 run found 0 in 15.7s |
| 2026-12-16 | (this commit) | 6660 | Matching: batch permuter +1 MATCH 0x4447D0 (DrawTile, C_diam_map_rge; added 3 dead pad locals pad1..pad3 in direct-branch block); unparked 0x4447D0; batch diff<=4 run found 0 in 2.8s |
| 2026-12-16 | (this commit) | 6661 | Matching: batch permuter +1 MATCH 0x48C330 (Init, C_vt61CE24; inlined temp n, re-read ((T48C330Gfx*)sprite_10)->field_60 twice); unparked 0x48C330; batch diff<=8 run found 0 in 5.7s |
| 2026-12-16 | (this commit) | 6662 | Matching: batch permuter +1 MATCH 0x55D920 (Save, C_cluster_55FA40; Rule 2 split first list_2c0 loop counter into i2, i = i2 after); unparked 0x55D920; batch diff<=10 run found 0 in 12.7s |
| 2026-12-16 | (this commit) | 6663 | Matching: batch permuter +1 MATCH 0x4B3580 (SetPosition, C_pnl_edit; inlined temps b=border_160 and v8=rect_l_90, re-read fields); unparked 0x4B3580; full parked <=20 batch run found 0 in 1.8s |
| 2026-12-16 | (this commit) | 6663 | Tools: permute batch --all + --min-diff/--max-diff, source_hash requeue on changed bodies, --report start/best/committed columns |
| 2026-12-16 | (this commit) | 6663 | Permute: 10 WIPs closer (sum -98 instr): 0x43E480 14->5, 0x4C1240 14->9, 0x52A460 17->13, 0x586820 16->14, 0x50A060 35->20, 0x49D7E0 36->31, 0x47C270 40->38, 0x595FC0 42->13, 0x5ABEA0 42->23, 0x47CDF0 42->24; rejected 0x5049E0 permute candidate (moved hrow after ClearKey, logic changed); updated parked diffs |
| 2026-12-16 | (this commit) | 6663 | Tools: permute --stall-rounds early stop (default 15 no-new-best rounds) to avoid long plateau budgets |
| 2026-12-16 | (this commit) | 6685 | Permute pass <=40: +3 MATCH (0x4E7A80, 0x430170, 0x407650), 6 WIPs closer (sum -54 instr): 0x47AC40 22->20, 0x5685F0 31->29, 0x46FA60 34->32, 0x419850 37->21, 0x55CD10 39->16, 0x5E7330 40->31; rejected invalid 0x5049E0 candidate again; parked diffs updated |
| 2026-12-16 | (this commit) | 6685 | Matching: manual bigger-diff +0 MATCH, 1 WIP closer (0x55D580 45 -> 22): made 0x567C80 a C_cluster_55FA40 method so the call passes this in ecx (was missing mov ecx,ebp) and wrote the j-loop condition through recs_114c[0][j] directly so b_d loads before the row address lea; left x/x*0x1C temp swap esi/edi (ralog temp 266 > x 260) and loop-end tiles/i load order |
| 2026-12-16 | (this commit) | 6685 | Permute pass2 <=150 partial: 2 WIPs closer (sum -17 instr): 0x456840 43->28 (reordered sum/y declarations), 0x58D4E0 42->40 (field pointer typePtr = &o->type_8); skipped 0x563200 46->45 (-1, below integration threshold); parked diffs updated |
| 2026-12-16 | (this commit) | 6685 | Permute test phase under address-independent scoring: 0x47CDF0 10->8 (swapped ny = 2 before cnt = nx * 2); rejected candidate's `w + 1 >> 1` precedence bug; no gains on 8 other closest WIPs |
| 2026-12-16 | (this commit) | 6687 | Permute pass2 live integration: +2 MATCH (0x416360 44->0 via parens/dup case bodies/comm swap; 0x439F40 45->0 via moving u declaration after guard/nextCheck update, rejecting candidate that moved nextCheck above early returns); parked entries removed |</EOF
| 2026-12-16 | (this commit) | 6687 | Permute pass2 live integration 2: 2 WIPs closer (sum -17 instr): 0x5DE120 48->46 (swapped c=1 before *v |= or_2c), 0x446090 49->34 (decl reorder, field pointer fp1, comm operands, swapped first/last stores); skipped 0x456470 45->44 (-1 below threshold); 0x446090 parked entry removed |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 3: +1 MATCH (0x537330 50->0 via parens and duplicated merged switch cases), 2 WIPs closer (sum -22 instr): 0x518C20 48->30, 0x462250 51->47; 0x537330 parked entry removed |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 4: 2 WIPs closer (sum -18 instr): 0x5774F0 50->37 (field pointer fp1, parens cleanup; rejected tmp1 before null guard), 0x53ECA0 52->47 (parens around negation, return->break in case 6 guard); skipped 0x441330 52->51 (-1 below threshold) |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 5: 3 WIPs closer (sum -53 instr): 0x455930 53->51 (split loop counters i/k), 0x4C94B0 55->51 (swapped independent field stores), 0x5AF320 55->8 (inlined cols_1d8, decl reorder, swapped hi++/acc update); parked entries 0x455930 and 0x4C94B0 removed |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 6: 3 WIPs closer (sum -42 instr): 0x4858E0 57->47 (comm equality operands + parens, bit decl order; cleaned pad/temp/parens), 0x46C980 57->38 (type decl moved above guards; cleaned pad), 0x53FE60 59->46 (duplicated merged case 1); parked entry 0x46C980 removed |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 7: 2 WIPs closer (sum -36 instr): 0x514980 59->27 (field pointer fp1, civ/name temps, return->break; cleaned pad/tmp1), 0x415160 60->56 (field pointer fp1 for state_48, do-while->while(1)+break, ternary->if, ++n; cleaned formatting/parens); parked entry 0x415160 removed |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 8: 3 WIPs closer (sum -70 instr): 0x433890 60->4 (while(1)->for(;;)), 0x5F8DC0 61->53 (reordered shift/j,k and n declarations), 0x45ABD0 63->49 (swapped declaration order; cleaned pad) |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 9: 3 WIPs closer (sum -68 instr): 0x460FC0 64->7 (for(;;)->while(1)), 0x5C4880 63->55 (inlined allvis, comm !=, if->ternary, dup case bodies; cleaned blank), 0x5DE450 68->60 (swapped pointer decl order, comm != ally) |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 10: 2 WIPs closer (sum -13 instr): 0x4712D0 74->70 (parenthesised dist subtraction; rejected inline_temp reading range_360 after Reset cleared it), 0x4FFE70 77->68 (moved field_7f8 init, inlined drawArea read, swapped field stores; cleaned blank); parked entry 0x4FFE70 removed |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 11: 1 WIP closer: 0x4688C0 79->76 (inlined nrows=field_24 reads, parens around k; cleaned blank line); skipped 0x468CF0 78->77 (-1 below threshold) |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 12: 3 WIPs closer (sum -49 instr): 0x5207B0 81->37 (decl/field-read reorder, comm swap; cleaned temps/parens), 0x5F5A20 81->78 (split loop counters i/k, comm swap), 0x4F6610 82->80 (soundManager cache in same-civ arm, paren p; cleaned pad/tmp1/parens); parked entries 0x5207B0 and 0x4F6610 removed |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 13: 3 WIPs closer (sum -112 instr): 0x4F8000 82->78 (split second loop i, negated/swap state arms, swapped teams++/used store; cleaned parens), 0x431960 83->22 (inlined st reads; cleaned blank), 0x44BD30 83->36 (moved M_4A0890 call after y computation) |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 14: 1 WIP closer: 0x5F4D70 84->72 (swapped p += 32 before sub_5F1ED0(l) call in granule loop) |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 15: 1 WIP closer: 0x5F3AB0 89->81 (valid variant moving XaSynth* R = r before switch; rejected candidate moving out->f14 = rate past shift branch) |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 16: 1 WIP closer: 0x445270 90->87 (comm swap, reordered right/left declarations, field pointer fp1, ++y); parked entry removed |
| 2026-12-16 | (this commit) | 6688 | Permute pass2 live integration 17: 3 WIPs closer (sum -54 instr): 0x44A440 94->64 (split reassigned fee into fee_s1 in loop, expanded time += fee, restore fee after loop), 0x593D50 96->89 (reordered i/k declarations, field pointers fp1/fp2; cleaned tmp1), 0x5AA870 98->56 (removed redundant t=o->master_08 re-read after AddCell; cleaned dead tail read) |
| 2026-12-16 | (this commit) | 6689 | Permute pass2 live integration 18: +1 MATCH (0x465BE0 107->0 via split reassigned r loops, ternary->if, paren removal); 6 WIPs closer (sum -165 instr): 0x53D0E0 99->82, 0x480C20 99->96, 0x5AFE40 103->89 (valid variant moving bc/x declarations; rejected candidate moving acc update after rounding test), 0x459090 107->57, 0x4E7930 108->42, 0x483080 110->95; parked entries 480C20/5AFE40/459090/4E7930 removed |
| 2026-12-16 | (this commit) | 6689 | Permute pass2 live integration 19: 7 WIPs closer (sum -180 instr): 0x47E630 114->109 (decl/init reorder; cleaned parens), 0x4C33C0 112->110 (swapped independent terrain/pool stores), 0x5064B0 115->107 (comm swap), 0x51A2E0 115->99 (negated/swap Wallace_scn1 strcmp arms, decl reorder; formatted pads), 0x588560 115->111 (break->return 2), 0x5AB8B0 116->72 (if->ternary, cleaned inner parens preserving outer OR), 0x466430 118->17 (pre/post toggles, parens around spacing_118) |
| 2026-12-16 | (this commit) | 6689 | Permute pass2 live integration 20: 4 WIPs closer (sum -132 instr): 0x534940 131->111 (comm swaps, inlined field reads, decl reorder, parens; rejected invalid tb assignment after check, valid variant moves k=t before tb read; cleaned blank/outer parens), 0x55E710 125->117 (decl reorder, swapped bx/by computation), 0x5A6B60 119->66 (split xoff loop counter, comm swaps, dup case body; cleaned tmp1), 0x5AA4C0 122->71 (comm swap, if->ternary, removed redundant t re-read; cleaned dead tail read); parked entry 0x55E710 removed |

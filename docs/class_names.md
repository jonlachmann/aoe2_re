# Class names: engine names for the address-named classes

Generated from the S8 naming pass (2026-12-15); applied by structure pass 1 (2026-12-22,
branch struct1): the class definitions in Source/ now carry the "applied name" column
(`rename.py class`, tokens only; files keep their address names until the file-layout pass).
Each renamed definition has a trace comment above it (`// vtable 0x622368 (was C_vt622368)`),
and `data/types/class_renames.json` maps every old name to the new one. "(inferred)" marks a
descriptive name chosen in the engine's style where no engine string spells the class; the
rest come from binary strings (pnl_btn::draw -> TButtonPanel, TRIBE_Screen_Options, ...) or
the Genie naming (RGE_ / TRIBE_). Views (rows marked "view") keep their names until pass 2
folds them. Classes named from the call graph beyond this table: docs/type_consolidation.md,
"Structure pass 1: engine class names".
Sources: refs/aoe2-decomp, binary assert/debug strings (docs/symbol_map.md,
data/engine_strings.json), language.dll string ids, text-dump formats, openage/genieutils
DAT layouts, and body behaviour. "Group" is the naming-pass group that recorded it.

| class | vtable | engine name | applied name | evidence | group |
|---|---|---|---|---|---|
| C_cluster_40F0C0 | none (global 0x7409F0 object) | AI script rule engine (parser + rule sets) | `TAIRuleEngine` (inferred) | parses .per files: #load-if / #else / #end-if (loadFlag_1E0, cond stack), defrule, defconst; actions/facts registered by 0x54Fxxx glue with strings like "enable-timer", "disable-timer", "timer-triggered" | N1 |
| C_cluster_422460 | none | campaign file (.cpn) | `TCampaignFile` (inferred) | header "1.00", directory entries + concatenated scenarios | N2 |
| C_cluster_422A40 | none (g_664524) | chat log | `TChatLog` (inferred) | 51-line ring, "%s%s: %s" in AddLine_422A80; chat-to flags read by ChatToSelected_42A630 | N2 |
| C_cluster_423670 | none | Winsock local address list | `TLocalAddressList` (inferred) | WSAStartup + gethostname in ctor 0x423670 | N2 |
| C_cluster_423AC0 | none (comm +0x1610) | command log / replay recorder | `TCommandLog` (inferred) | strings "LC_SEQUENCE", "IGNORE_SYNC", "FORCEREPLAYLOAD", "Replaying Started\n"; typed records 0/1/2/3 written while recording, read back on playback | N2 |
| C_cluster_437740 | none (comm +0x15E8/+0x15EC) | comm command queue | `TCommandQueue` (inferred) | records (player*1000+seq order key, exec turn, data, size); 0x437710 feeds "Highest commands per sec> %3d | Executed by player> %2d" | N2 |
| C_cluster_4378D0 | none | DirectPlay service-provider list | `TServiceProviderList` (inferred) | ctor enumerates through DirectPlayEnumerateA with callback 0x437AD0 (DirectPlayCreate probe) | N2 |
| C_cluster_437B50 | none | DirectPlay session list | `TSessionList` (inferred) | EnumSessions callback 0x438080 -> Add_437D90 | N2 |
| C_cluster_438F10 | none | multiplayer saved-game (*.mgs) list | `TSavedGameList` (inferred) | Scan_439030 uses "*.mgs" | N2 |
| C_cluster_45DF20 | (none) | draw system (DirectDraw/GDI display manager) | `TDrawSystem` | owns the draw-area list (+0x14), IDirectDraw (+0x18), "Primary Surface"/"Back Buffer" areas (0x45EAE0), "DISPLAY" mode enumeration (0x45DF20); engine type name not in the binary | N3 |
| C_cluster_45F5C0 | (none) | view of the draw system (C_cluster_45DF20) | - (view; pass 2 folds it) | same object: +0x08 GDI palette, +0x24 IDirectDrawPalette, +0x3C draw type, +0xB8 palette entries | N3 |
| C_cluster_472AA0, C_cluster_472E50 | (none) | hotkey table (same object as C_global_6645C4 +0x10A4) | - (view; pass 2 folds it) | shared 0x473200/0x4732B0/0x4732E0 bodies; field names follow game/C_global_6645C4.hpp | N4 |
| C_cluster_4AF360 / S4AF400 / C_cluster_4AF870 | 0x6224E4 | pnl_btn (views) | - (view; pass 2 folds it) | 0x4AF400/0x4AF490/0x4AF4D0/0x4AF870 write pnl_btn's +0x148/+0x158/+0x17C/+0x200/+0x204/+0x208 fields | N4 |
| C_cluster_4B7720 | 0x622C74 | pnl_msg (view) | - (view; pass 2 folds it) | "pnl_msg::render_to_image_buffer" (0x653790) in its 0x4B7850; same +0x2FC..+0x394 layout as C_pnl_msg | N4 |
| C_cluster_4B8B20 | 0x622E60 | pnl_scbr (view) | - (view; pass 2 folds it) | 0x4B8B20 places the thumb (+0x128..+0x140, +0x1B8 orientation) and is called from pnl_scbr::Scroll 0x4B93B0 | N4 |
| C_cluster_4BAE20, C_cluster_4BD5A0 | (0x623318/0x622B50 slots) | pnl_txt/pnl_lst (views) | - (view; pass 2 folds it) | 0x4BCF90/0x4BD000/0x4BD260/0x4BD5B0 walk the +0xF8 line chain / call slot +0x118 of the text panel | N4 |
| C_cluster_51FB60 | (none) | DAT Sound (genieutils "Sound") | `RGE_Sound` (inferred) | 0x51FB60 reads ID, PlayDelay, item count, CacheTime then 13-byte name/resource/probability/civ/player items, as genieutils Sound/SoundItem | N4 |
| C_cluster_5200F0 | - | DirectSound/winmm mixer front end (no engine name string found) | `TSoundMixer` (inferred) | IDirectSound at +0x0C, primary buffer at +0x10, HMIXER at +0x128 (winmm mixer* imports) | N7 |
| C_cluster_520CE0 | - (no vptr) | sound manager (no engine name string found) | `TSound_Driver` | g_6645c4+0x90; DirectSound IDirectSound at +0x70, IDirectSoundBuffer vtable calls (+0x24 GetStatus, +0x30 Play, +0x34 SetCurrentPosition, +0x3C SetVolume) | N7 |
| C_cluster_5C30C0 | (score, base of C_vt62C5A4) | victory-condition / score object | `RGE_Victory_Conditions` (inferred) | node kinds destroy/count/area/lost/none-left/defeated/near/attr/explored/score; C_vt62C5A4 (0x62C5A4) adds "research a tech" | N3 |
| C_diam_map | (panel) | diam_map | - (kept: merged layout of both diamond maps; the vtables are `RGE_Diamond_Map` / `TRIBE_Diamond_Map`; pass 2 folds it) | "diam_map::draw", "::clear_image", "::draw_all_tiles", "::draw_explored_tiles", "::draw_selected_area", "::draw_objects" asserts in 0x444370..0x444D30 and 0x5C3730 | N7 |
| C_diam_map_rge | (panel, slots 61..66) | diam_map | `RGE_Diamond_Map` | assert strings `diam_map::draw/clear_image/draw_all_tiles/draw_explored_tiles/draw_selected_area/draw_objects` in 0x444370/0x444540/0x4446D0/0x444740/0x444C90/0x444D30; "Diamond map (restored)" in 0x444260 | N3 |
| C_global_66451C | none (object at g_664520 = app+0x1B0) | Com_hand.cpp communications handler (AoE source: TCommunications_Handler; that class name itself is not in the binary) | `TCommunications_Handler` | ctor 0x425750 references "C:\age2\Com_hand.cpp"; methods log "DropDeadPlayer() called from KillAnyMissingPlayers()", "EvaluatePlayerMessage", "SaveMultiplayerGameHeader()", "CheckPlayerStopTurn", "SendChecksum", "TXChat()" | N2 |
| C_global_6645C4 | none | hotkey table (.hki) | `THotkeyTable` (inferred) | Hook_472B20 builds "player%d_%d" / "%s%s.hki"; SetDefaultHotkey_53BD10 fills VK codes | N2 |
| C_lobby_433550 | none (comm +0x15F0) | DirectPlayLobby / Zone lobby handler | `TLobbyHandler` (inferred) | strings "satisfyLobbyLaunchCriteria: ...", "RX Lobby Messages", "Sent zone preset data request." | N2 |
| C_mouseptr | (none) | mouseptr | `TMousePointer` | "mouseptr::LoadCursors"/"mouseptr::draw"/"mouseptr::poll" (0x65320C/0x653248/0x653258) in 0x48A8C0/0x48B000/0x48B5B0 | N4 |
| C_pnl_btn | 0x6224E4 | pnl_btn (TButtonPanel) | `TButtonPanel` | assert strings "pnl_btn::draw"/"pnl_btn::draw2" (0x6536E8/0x6536D8) used by 0x4AFAC0, the vtable's slot 12 | N4 |
| C_pnl_btn_views (S4AF4B0/S4AF3E0/S4AF3A0/S4AF2E0/S4AF7D0) | 0x6224E4 | pnl_btn (views) | - (view; pass 2 folds it) | bodies 0x4AF2E0..0x4AF7D0 sit between the pnl_btn ctor 0x4AF0E0 and draw 0x4AFAC0 and write pnl_btn fields | N4 |
| C_pnl_edit | 0x622934 | pnl_edit (TEditPanel) | `TEditPanel` | "pnl_edit::draw" (0x653704) in 0x4B4030 | N4 |
| C_pnl_inp | 0x622A28 | pnl_inp (TInputPanel) | `TInputPanel` | "pnl_inp::draw" (0x653714) in 0x4B5040 | N4 |
| C_pnl_lst | 0x622B50 | pnl_lst (TListPanel) | `TListPanel` | "pnl_lst::draw" (0x653724) in 0x4B6330, "pnl_lst::draw_highlight_bar" (0x653734) in 0x4B6560 | N4 |
| C_pnl_msg | 0x622C74 | pnl_msg (TMessagePanel) | `TMessagePanel` | "pnl_msg::draw" (0x653780) in 0x4B7170 | N4 |
| C_pnl_pic | 0x622D6C | pnl_pic (TPicturePanel) | `TPicturePanel` | "pnl_pic::draw" (0x6537C0) in 0x4B8580 | N4 |
| C_pnl_scbr | 0x622E60 | pnl_scbr (TScrollBarPanel) | `TScrollBarPanel` | "pnl_scbr::draw" (0x6537D0) in 0x4B9470/0x4B9600 | N4 |
| C_pnl_txt | 0x623318 | pnl_txt (TTextPanel) | `TTextPanel` | "pnl_txt::draw"/"force_draw"/"draw_background"/"draw_border"/"get_text_rect"/"word_wrap_append" (0x653874.., docs/symbol_map.md) | N4 |
| C_scr_ach | 0x623F24 | debug name "scr_ach" (achievements screen) | `TRIBE_Screen_Achievements` | scoped string scr_ach::draw in 0x4D2900 | N5 |
| C_scr_cred | 0x624770 | debug name "scr_cred" (credits list) | `TRIBE_Panel_Credits` | scoped string scr_cred::draw in 0x4D6B20 | N5 |
| C_scr_game | 0x624914 | debug name "scr_game" (game screen; TRIBE_Screen_Game by analogy with the TRIBE_Screen_Options::draw string, unconfirmed) | `TRIBE_Screen_Game` | scoped strings scr_game::draw..draw4 in 0x4E1AC0 | N5 |
| C_scr_sed | 0x626338 | debug name "scr_sed" (scenario editor screen) | `TRIBE_Screen_Sed` | scoped string scr_sed::draw in 0x50D4C0 | N5 |
| C_scr_vc | 0x626B28 | debug name "scr_vc" (victory-conditions "Mission Dialog") | `TRIBE_Dialog_Mission` | scoped string scr_vc::draw in 0x51E5D0 | N5 |
| C_tpnl_btn | 0x62B970 | tpnl_btn (pnl_btn subclass) | `TRIBE_Panel_Button` | "tpnl_btn::draw/draw2/draw3" asserts in 0x5A6030/0x5A633F; fields to +0x2D4 match ui/C_pnl_btn.hpp (pnl_btn, 0x2D4 bytes) | N7 |
| C_tpnl_inv | - | tpnl_inv | `TRIBE_Panel_Inven` | "tpnl_inv::draw/draw2" asserts in 0x5A6B60 | N7 |
| C_tpnl_obj | 0x62BC64 | tpnl_obj | `TRIBE_Panel_Object` | "tpnl_obj::draw", "::draw_score" (0x5A9040), "::draw_item" (0x5A92C0/0x5A9580), "::draw_research*" (0x5A9C40..), "::draw_group" (0x5AA4C0), "::draw_garrison" (0x5AA870); ctor 0x5A7420 loads health.shp/itemicon.shp/sundial.shp/unithalo.shp | N7 |
| C_tpnl_per | - | tpnl_per | `TRIBE_Panel_Percent` | "tpnl_per::draw" assert in 0x5AC230 (Draw_5AC230) | N7 |
| C_tpnl_tim | 0x62BEF0 | tpnl_tim | `TRIBE_Panel_Time` | "tpnl_tim::draw" (0x5AC770), "tpnl_tim::render_to_image_buffer" (0x5ACDD0) | N7 |
| C_TRIBE_Screen_Options | 0x625F80 | TRIBE_Screen_Options (the hotkey screen) | `TRIBE_Screen_Options` | recovered name already in the header; the body edits the hotkey table (group list +0x81C, key list +0x828) | N4 |
| C_TribePopUpHelp | 0x620274 | TribePopUpHelp | `TribePopUpHelp` | "TribePopUpHelp::draw"/"draw_node"/"draw_border" strings (data/engine_strings.json), draw_node in 0x45AFE0 (slot 12) | N4 |
| C_TribeTechHelpScreen | (screen) | TribeTechHelpScreen | `TribeTechHelpScreen` | assert strings `TribeTechHelpScreen::draw_background_art/draw_lines/draw_highlight/draw_node_pic/draw_node_text` referenced by its methods 0x457760/0x457EC0/0x458120/0x458960 | N3 |
| C_TribeWorld (in C_vt62C9CC.hpp) | 0x62C9CC | tribe game world (derived world) | `TRIBE_World` | overrides C_vt62D238 slots; "send_zone_score_info" (0x5CD6B0) | N3 |
| C_view | 0x62CC3C | view (RGE view) | `RGE_View` | assert strings `view::draw`, `view::draw2`, `view::draw3` (0x5D46C0), `view::draw_view` (0x5D5050), `view::view_function_terrain` (0x5D6B70) | N3 |
| C_vt61C524 | 0x61C524 (base model 0x61D2C0) | attack unit action, type 9 (struct1 correction: was recorded as move-to; it reads the master's attack graphic +0x11C and 0x401930 is its attack update; type 1 = 0x61CD2C is move-to), on the RGE_Action base (0x61D2C0, ctors 0x4095A0/0x409600) | `RGE_Action_Attack` | base fields: type +0x04, actor +0x08, state +0x0C, target/target2 +0x10/+0x14 with ids +0x18/+0x1C (Relink_409880 re-resolves both), target point +0x20..+0x28 (TargetX/Y/Z_409DE0..409E00), timer +0x2C, task +0x30 (from the master's task list), sub-action list +0x34 | N1 |
| C_vt61CAB4 | 0x61CAB4 | unit action list (RGE_Action_List) | `RGE_Action_List` | linked list of actions at +0x08 with Load_4057F0 / Save_405880 / Prepend_405F00 / Append_405F50 / PopFront_405FD0; slot +0x04 builds one action per saved type; owned by the unit at +0x130 and by every action at +0x34 (sub-actions) | N1 |
| C_vt61CE24 | 0x61CE24 | type-40 action object (RGE_Action_Object in Genie naming; not in the binary) | `RGE_Action_Object` | built by the master-object factories 0x499E70/0x49A3A0 for unit type 40 (T_407D50 load ctor, `new` 0x138); sets the type byte +0x4E = 0x28; adds the action list at +0x130 on top of the folded moving object (0x621A28, +0xA4..+0x12B: trail remainder, facing angle, waypoints, position/forward/side vectors, path/mover records) | N1 |
| C_vt61D2C0 | 0x61D2C0 | unit action base (RGE_Action) | `RGE_Action` | vptr installed by the base action ctors 0x4095A0 / 0x409600 / dtor 0x409630 (modelled on C_vt61C524) | N1 |
| C_vt61D890 | 0x61D890 | unit AI module (UnitAIModule in AoK naming; not in the binary) | `UnitAIModule` | object at unit +0x6C (getter 0x52BDA0); order/notify vectors, target memory ring, call-for-help (0x417250), stance byte +0x169 (0x4174A0, AI script "set-stance"); subclasses 0x62A298..0x62A8D8 per unit class | N1 |
| C_vt61DF78 | 0x61DF78 | basegame (RGE_Base_Game in Genie naming; the binary only has the scope "basegame") | `RGE_Base_Game` | assert string "basegame::setup_fonts" (0x64D8C0) is used by slot +0xA4 = 0x41E760; global app object 0x6645C4; refs/aoe2-decomp src/app/tribe_app.cpp calls the same event-pump object RGE_App / TRIBE_App; derived TRIBE game C_vt62C1E0 | N1 |
| C_vt61E328 | 0x61E328 | type-50 combat object (RGE_Combat_Object in Genie naming; not in the binary) | `RGE_Combat_Object` | built by the master-object factories 0x499E70/0x49A3A0 for unit type 50; has the damage (slot +0x78) / armor / attack-task methods; slots shared with the static-object base C_vt627094 | N2 |
| C_vt61E8A0 | 0x61E8A0 | RGE command handler (RGE_Command in Genie naming; the class name is not in the binary) | `RGE_Command` | world +0x68 object; DoCommand_43A750 switches on the command byte exactly as the AoK/AoC recorded-game command set (0x00 order, 0x01 stop, 0x03 move, 0x05 add attribute, 0x0B resign, 0x10 waypoint, 0x12 stance, 0x13 guard, 0x14 follow, 0x15 patrol, 0x17 formation, 0x1B save with name+checksum); bodies confirm (stance setter, guard/follow actions 0x2BD/0x2C8, resign flags) | N2 |
| C_vt61E948 | 0x61E948 | debug log ("aoelog") | `TDebugLog` (inferred) | strings "===Logging===", "Logging to File %s", "Log file %s is opened", "Closing debug log file '%s'." in its methods | N3 |
| C_vt6203EC | 0x6203EC | "Vote System Dialog" (panel_ez screen) | `TRIBE_Dialog_Vote` (inferred) | header evidence (drop/resign voting); no class-name string | N3 |
| C_vt620C7C | 0x620C7C | RGE_Master_Action_Object | `RGE_Master_Action_Object` | type byte 40; format 0x652d88 + DAT type-40 order (default task, search radius = attr 23, work rate = attr 13, drop sites, swap group, attack/move sounds, run pattern, task list < 11.24) | N5 |
| C_vt620D6C | 0x620D6C | RGE_Master_Animated_Object | `RGE_Master_Animated_Object` | type byte 20; one float (+0xC4) = attribute 5 (movement speed); DAT type-20 layout (openage/genieutils) | N5 |
| C_vt620E50 | 0x620E50 | RGE_Master_Combat_Object | `RGE_Master_Combat_Object` | type byte 50; format 0x652db4 + DAT type-50 order; attribute ids 8-22 in Set_475D00 (armour, attack, reload, accuracy, range, base armour, projectile, terrain bonus, min range, blast width) | N5 |
| C_vt620F40 | 0x620F40 | RGE_Master_Doppelganger_Object | `RGE_Master_Doppelganger_Object` | type byte 25, no own fields; DAT type-25 | N5 |
| C_vt621028 | 0x621028 | RGE_Master_Missile_Object | `RGE_Master_Missile_Object` | type byte 60; format 0x652df4 (5 bytes + projectile arc float); attribute 19 (projectile smart mode) sets +0x16D | N5 |
| C_vt621110 | 0x621110 | RGE_Master_Moving_Object | `RGE_Master_Moving_Object` | type byte 30; load/text-read order (format 0x652e0c `%hd %hd %f %hd %hd %hd %f %hd`) = DAT type-30 fields (walk/run graphic, turn speed = attribute 6, trail unit, 5 turn floats >= 10.28) | N5 |
| C_vt6213C0 | 0x6213C0 | RGE_Map | `RGE_Map` | owns tiles, width/height, the 32 terrain + 16 border records whose layout is the DAT terrain/border struct (blend priority/type, map colours, animation, 19 elevation graphics, replacement, dimensions, borders[32], terrain units[30]) | N5 |
| C_vt621518 | 0x621518 | RGE_Missile_Object (runtime projectile) | `RGE_Missile_Object` | ctor 0x4878C0 is what the type-60 master's make slot 0x476F70 constructs; target/move/line-hit methods | N5 |
| C_vt621E20 | 0x621E20 | RGE_Master_Player (DAT civilization) | `RGE_Master_Player` | load order 0x498630/0x497E90 = DAT civ struct: player type byte, name[20], resource count, tech tree id, team bonus id (>= 10.38), resources float[], icon set, unit count + unit pointers + units built by type (0x498060 makes type 10..80 master records) | N5 |
| C_vt621F6C | 0x621F6C | TPanel | `TPanel` | panel base of every pnl_* (btn/edit/inp/lst/msg/pic/scbr/txt, scoped strings "pnl_btn::draw" ...) and panel_ez; field roles confirmed by bodies (clip rect, parent/child chain, tab prev/next + tab_stop in 0x4A2040, mouse capture 0x4A1C70, focus 0x4A1DD0/0x4A1E20, hold interval 250) | N5 |
| C_vt622060 | 0x622060 | debug name "panel_ez" (TEasy_Panel in the Genie naming, unconfirmed) | `TEasy_Panel` | scoped strings panel_ez::setup_shadow_area / draw_background / draw_background2 resolve to its methods 0x4A2D50 / 0x4A2F90 | N5 |
| C_vt622368 | 0x622368 | RGE_Player | `RGE_Player` | vtable 0x622368 holds only base-region (0x4AA5E0..0x4AE9A0) bodies, the TRIBE override (0x5C4C00 etc.) lives in sim C_vt62B750; per-player attributes (+0xA4/+0xA8), master-object table (+0x70/+0x74), object lists, diplomacy, 40-entry selection (+0x1A4/+0x1A8/+0x24C), command relays to the command manager 0x43Dxxx | N5 |
| C_vt622744 | 0x622744 | drop-down list panel (no engine string found) | `TDropDownPanel` (inferred) | ctor 0x4B1230, created by panel_ez slot +0x134 (CreateDropDown_134) | N6 |
| C_vt622838 | 0x622838 | scroll-bar arrow button (pnl_btn derived) | `TScrollButtonPanel` (inferred) | ctor 0x4B2C00 | N6 |
| C_vt6234C8 | 0x6234C8 | "Object List Dialog" (scenario-editor unit type picker) | `TRIBE_Dialog_Object_List` (inferred) | C_vt623C5C::Notify_4CCBB0 `new C_vt6234C8("Object List Dialog")`, title 0x232A "Select Object"; lists the player's master objects (name/lang id/hide_in_editor) | N6 |
| C_vt6236D0 | 0x6236D0 | RMM cliff generator | `RGE_RMM_Cliff_Generator` (inferred) | created for RMS frame 0x22 = "<CLIFF_GENERATION>" by 0x4C56B0; 0x4C8E20 maps commands 0x23..0x29 = min/max_number_of_cliffs, min/max_length_of_cliff, cliff_curliness, min_distance_cliffs, min_terrain_distance | N6 |
| C_vt6237E0 | 0x6237E0 | data-driven random-map module (map types loaded from empires2.dat) | `RGE_RMM_Database_Module` (inferred) | load ctor 0x4C0F90 reads the 0x48-byte map type list; 0x4C1560 logs "Random Map calc land start/end" | N6 |
| C_vt623804 | 0x623804 | RMM elevation generator | `RGE_RMM_Elevation_Generator` (inferred) | created for RMS frame 0x4F = "<ELEVATION_GENERATION>" by 0x4C56B0 with the +0x15C elevation block; raises hills | N6 |
| C_vt62388C | 0x62388C | RMM land generator | `RGE_RMM_Land_Generator` (inferred) | created for RMS frame 0x11 = language.dll 0x2145 "<LAND_GENERATION>" (command names are string 0x2134+id, registered by 0x4C65B0) by 0x4C56B0 with the 0x34-byte land records | N6 |
| C_vt623920 | 0x623920 | RMM object generator | `RGE_RMM_Object_Generator` (inferred) | created for RMS frame 0x2F = "<OBJECTS_GENERATION>" by 0x4C56B0; places object types per row | N6 |
| C_vt6239A8 | 0x6239A8 | RMS script random-map module (RGE_RANDOM_MAP_MODULE subclass; script parser) | `RGE_RMM_Script_Module` (inferred) | derives C_cluster_4BF6B0 whose 0x4BF310 logs "RGE_RANDOM_MAP_MODULE::map startped/module completed"; 0x4C56B0 logs "Initiating random map Script generation." to "aoe_rmap"; parser errors 0x653C04..0x653EB4 | N6 |
| C_vt623A5C | 0x623A5C | RMM connection (shallows) generator | `RGE_RMM_Connection_Generator` (inferred) | created for RMS frame 0x3E = "<CONNECTION_GENERATION>" by 0x4C56B0 and by 0x4CACC0 ("shallows initilization"); routes between lands, replace_terrain/cost/size tables | N6 |
| C_vt623AE4 | 0x623AE4 | standard random-map module (derived from C_vt6237E0) | `RGE_RMM_Standard_Module` (inferred) | slots 0x08/0x0C/0x10/0x14 and 0x4CACC0 log "Random Map land/terrain/object/elevation/shallows initilization" | N6 |
| C_vt623B20 | 0x623B20 | RMM terrain generator | `RGE_RMM_Terrain_Generator` (inferred) | created for RMS frame 0x2A = "<TERRAIN_GENERATION>" by 0x4C56B0 with the 0x2C-byte terrain records | N6 |
| C_vt623BA8 | 0x623BA8 | RMS script module with game-setting #defines (derived from C_vt6239A8) | `TRIBE_RMM_Script_Module` (inferred) | ctor 0x4CBD40 runs 0x4C5540; 0x4CBD90 overrides 0x4C65B0 and defines map-size/victory labels | N6 |
| C_vt624100 | 0x624100 | "Aftermath Screen" | `TRIBE_Screen_Aftermath` (inferred) | 0x4D3F30 continue -> "Achievements Screen", drops "Aftermath Screen" | N6 |
| C_vt6242DC | 0x6242DC | "Campaign Editor Screen" | `TRIBE_Screen_Campaign_Editor` (inferred) | screen string 0x65420C | N6 |
| C_vt6244B8 | 0x6244B8 | "Campaign Selection Screen" | `TRIBE_Screen_Campaign_Selection` (inferred) | screen string 0x654254; player/campaign lists | N6 |
| C_vt624614 | 0x624614 | "Credits Screen" | `TRIBE_Screen_Credits` (inferred) | data\list.cr, C_scr_cred list | N6 |
| C_vt624AF4 | 0x624AF4 | Campaign selection screen | `TRIBE_Screen_Campaign_Game` (inferred) | title 0x2BEA "Campaigns"; button 0x2BE9 "Main Menu" | N6 |
| C_vt624CD0 | 0x624CD0 | "Game Mission Dialog" | `TRIBE_Dialog_Game_Mission` (inferred) | ctor 0x4E91A0 / Notify_4E96A0 use "Game Mission Dialog" | N6 |
| C_vt624E2C | 0x624E2C | "History Screen" | `TRIBE_Screen_History` (inferred) | ctor 0x4EA260 ("scr_hist") | N6 |
| C_vt625008 | 0x625008 | "Load Saved Game Screen" | `TRIBE_Screen_Load_Saved_Game` (inferred) | ctor | N6 |
| C_vt6251E4 | 0x6251E4 | "Main Menu" screen (TRIBE main menu) | `TRIBE_Screen_Main_Menu` (inferred) | ctor 0x4EB4B0 `TScreen6251("Main Menu")`; menu strings 0x251C..0x2525 | N6 |
| C_vt625340 | 0x625340 | "Main Error Screen" | `TRIBE_Screen_Main_Error` (inferred) | ctor 0x4F2390 | N6 |
| C_vt62551C | 0x62551C | "Load Multiplayer Saved Game Screen" | `TRIBE_Screen_Load_MP_Saved_Game` (inferred) | strings 0x24FF "Saved Game", 0x2502 "Select Saved Game" | N6 |
| C_vt6256F8 | 0x6256F8 | "Load Multiplayer Saved Game" setup screen (derived from the MP setup screen) | `TRIBE_Screen_MP_Setup_Load` (inferred) | ctor 0x4F3460 runs 0x4F4920, loads the saved-game header 0x4F3560 | N6 |
| C_vt6258F8 | 0x6258F8 | "MP Setup Screen" (multiplayer chat/game-setup screen) | `TRIBE_Screen_MP_Setup` (inferred) | ctor 0x4F4920 logs "$$$ CHAT SCREEN: CONSTRUCTOR BEGIN"; screen name string 0x6504E8 "MP Setup Screen"; option labels 0x34C6.. "Game Type".."Record Game" | N6 |
| C_vt625A6C | 0x625A6C | "Multiplayer Wait Screen" | `TRIBE_Screen_MP_Wait` (inferred) | ctor 0x4FFC10 | N6 |
| C_vt625C48 | 0x625C48 | "Multiplayer Save Game Screen" | `TRIBE_Screen_MP_Save_Game` (inferred) | ctor 0x4FFE70 | N6 |
| C_vt625DA4 | 0x625DA4 | "Multimedia Screen" (campaign intro/outro sequence player) | `TRIBE_Screen_Multimedia` (inferred) | ctor 0x500940 "Multimedia Screen"; "scr_mm-bak/pic/bln" draw areas | N6 |
| C_vt62615C | 0x62615C | "Save Game Screen" | `TRIBE_Screen_Save_Game` (inferred) | ctor 0x504EB0 `B504EB0("Save Game Screen")`; title 0x24C3 "Save Game" | N6 |
| C_vt626614 | 0x626614 | Edit Scenario open screen | `TRIBE_Screen_Edit_Scenario` (inferred) | title string 0x24CD "Edit Scenario", 0x24D0 "Select Scenario" | N6 |
| C_vt6267F0 | 0x6267F0 | "Select Scenario Screen" | `TRIBE_Screen_Select_Scenario` (inferred) | ctor; strings 0x25FA "Custom Scenario", 0x25FE "Select Scenario" | N6 |
| C_vt626E04 | 0x626E04 | tpnl_obj subclass (unit-info panel) | `TRIBE_Panel_Unit_Info` (inferred) | derives C_tpnl_obj, ctor 0x523A40 calls the 0x5A7420 tpnl_obj ctor | N7 |
| C_vt627094 | 0x627094 | RGE_Static_Object (source stat_obj) | `RGE_Static_Object` | "stat_obj::draw_frame_3d_square_back/front" asserts referenced only from 0x5283B0/0x528570 (its methods); root of the unit chain (size 0xA4); save 0x529B90 writes type, owner id, master id, sprite id, inside-obj id, hp, state, sleep/dopple/goto-sleep flags, id, facet, world x/y/z, screen/shadow offsets, attribute type/amount, worker count, damage percent: the RGE_Static_Object save order | N7 |
| C_vt627428 | 0x627428 | TRIBE_Building_Object | `TRIBE_Building_Object` | type-80 object: made by the type-80 master record's Make slots 0x596E50/0x596ED0 -> ctors 0x52C930/0x52CB90; its 0x52F480 body logs "TribeBuildingObj ROO 1." | N8 |
| C_vt627844 | 0x627844 | TRIBE_Combat_Object | `TRIBE_Combat_Object` | type-70 (creatable) unit object: made by the type-70 master record's Make slot 0x598A20 -> ctor 0x532CD0; derived from the RGE combat object 0x61E328 | N8 |
| C_vt6280B4 | 0x6280B4 | TRIBE action code 0x6B (107; attack-style: finds and engages the next target) | `TRIBE_Action_Auto_Convert` (DAT action type, pass 2) | action type word +0x04 = 0x6B stored by ctors 0x53CC60/0x53CD00 | N8 |
| C_vt62819C | 0x62819C | TRIBE_Action_Build (code 0x65 = 101 build) | `TRIBE_Action_Build` | type 0x65 in ctors 0x53D850..0x53D9F0; works a foundation's +0x194 worker count | N8 |
| C_vt628280 | 0x628280 | TRIBE action code 0x87 (135) | `TRIBE_Action_Kidnap` (DAT action type, pass 2) | type 0x87 in ctors 0x53E820/0x53E870 | N8 |
| C_vt628368 | 0x628368 | TRIBE_Action_Convert (code 0x68 = 104 convert) | `TRIBE_Action_Convert` | type 0x68 in ctor 0x53F310; target + range from master +0x2C | N8 |
| C_vt628448 | 0x628448 | TRIBE action code 0x85 (133) | - (view; pass 2 folds it) | type 0x85 in ctor 0x540750 | N8 |
| C_vt628528 | 0x628528 | TRIBE action code 0x6C (108) | `TRIBE_Action_Discovery` (DAT action type, pass 2) | type 0x6C in ctors 0x540C10..0x540D30 | N8 |
| C_vt628608 | 0x628608 | TRIBE action code 0x79 (121) | `TRIBE_Action_Deselect_When_Tasked` (DAT action type, pass 2) | type 0x79 in ctor 0x541020 | N8 |
| C_vt6286E8 | 0x6286E8 | TRIBE action code 0x7A (122) | `TRIBE_Action_Loot` (DAT action type, pass 2) | type 0x7A in ctors 0x541250..0x5413B0 | N8 |
| C_vt6287CC | 0x6287CC | TRIBE_Action_Heal (code 0x69 = 105 heal) | `TRIBE_Action_Heal` | type 0x69 in ctors 0x542A50..0x542B00 | N8 |
| C_vt6288B8 | 0x6288B8 | TRIBE_Action_Hunt (code 0x6E = 110 hunt) | `TRIBE_Action_Hunt` | type 0x6E in ctors 0x5431C0..0x5433C0 | N8 |
| C_vt628998 | 0x628998 | TRIBE action code 0x7B (123) | `TRIBE_Action_Housing` (DAT action type, pass 2) | type 0x7B in ctors 0x544CF0..0x544DB0 | N8 |
| C_vt628A9C | 0x628A9C | TRIBE action code 0x88 (136) | `TRIBE_Action_Deposit` (DAT action type, pass 2) | type 0x88 in ctors 0x5461F0..0x546350 | N8 |
| C_vt628B7C | 0x628B7C | TRIBE_Action_Make_Obj (code 0x66 = 102 make/train) | `TRIBE_Action_Make_Obj` | type 0x66 in ctors 0x546770..0x546900; trains type +0x40 against its +0x17E build time | N8 |
| C_vt628C60 | 0x628C60 | TRIBE action code 0x84 (132) | `TRIBE_Action_Pickup` (DAT action type, pass 2) | type 0x84 in ctors 0x547190..0x5472F0 | N8 |
| C_vt628D40 | 0x628D40 | TRIBE action code 0x83 (131) | `TRIBE_Action_Off_Map_Trade` (DAT action type, pass 2) | type 0x83 in ctors 0x547830/0x5478B0 | N8 |
| C_vt628E24 | 0x628E24 | TRIBE action code 0x7C (124) | `TRIBE_Action_Pack` (DAT action type, pass 2) | type 0x7C in ctors 0x548120..0x5482B0 | N8 |
| C_vt628F04 | 0x628F04 | TRIBE_Action_Repair (code 0x6A = 106 repair) | `TRIBE_Action_Repair` | type 0x6A in ctors 0x5485A0..0x548720 | N8 |
| C_vt628FE4 | 0x628FE4 | TRIBE action code 0x95 (149) | `TRIBE_Action_Shear` (DAT action type, pass 2) | type 0x95 in ctors 0x5492A0..0x549400 | N8 |
| C_vt6290C4 | 0x6290C4 | TRIBE_Action_Make_Tech (code 0x67 = 103 research) | `TRIBE_Action_Make_Tech` | type 0x67 in ctors 0x54AB40..0x54AC20; researches tech +0x40 | N8 |
| C_vt6291AC | 0x6291AC | TRIBE_Action_Trade (code 0x6F = 111 trade) | `TRIBE_Action_Trade` | type 0x6F in ctors 0x54AFE0..0x54B1F0; pickup point +0x40, last delivered amount +0x50 | N8 |
| C_vt629294 | 0x629294 | TRIBE action code 0x7D (125) | `TRIBE_Action_Unpack_Attack` (DAT action type, pass 2) | type 0x7D in ctors 0x54BF70..0x54C110 | N8 |
| C_vt629374 | 0x629374 | TRIBE action code 0x86 (134) | `TRIBE_Action_Transform` (DAT action type, pass 2) | type 0x86 in ctors 0x54C6B0..0x54C7D0 | N8 |
| C_vt629458 | 0x629458 | TRIBE_Action_Gen_Wonder_Victory (code 0x78 = 120) | `TRIBE_Action_Gen_Wonder_Victory` | type 0x78 in ctors 0x54CC60..0x54CDE0; monument hold countdown (+0x40, default 2000) | N8 |
| C_vt6295D8 | 0x6295D8 | TribeBuildAIModule | `TribeBuildAIModule` | ctor 0x54FD40 calls the "Build AI" module base 0x40A480 (pushes string 0x64D108 "Build AI") | N8 |
| C_vt6296A0 | 0x6296A0 | TribeConstructionAIModule | `TribeConstructionAIModule` | ctor 0x550900 calls base 0x40B6B0 (module name "ConAI" 0x64D250) | N8 |
| C_vt62983C | 0x62983C | TribeInformationAIModule | `TribeInformationAIModule` | ctor 0x55AE40 calls base 0x4107F0 (module name "InfAI" 0x64D3BC) | N8 |
| C_vt6299CC | 0x6299CC | TribeMainDecisionAIModule (the AI player) | `TribeMainDecisionAIModule` | ctor 0x56A880 calls base 0x4108D0 ("Main Decision AI" 0x64D3C4) and builds the Diplomacy (0x40CA70), Emotional (0x40D370) and Trade (0x411B70) modules | N8 |
| C_vt629AB0 | 0x629AB0 | TribeResourceAIModule | `TribeResourceAIModule` | ctor 0x56C410 pushes "Resource AI" (0x64D460), module id 0x3EF | N8 |
| C_vt629B74 | 0x629B74 | TribeStrategyAIModule | `TribeStrategyAIModule` | ctor 0x56DEA0 calls base 0x411980 ("Strategy AI" 0x64D46C), module id 0x3F0 | N8 |
| C_vt629C5C | 0x629C5C | TribeTacticalAIModule | `TribeTacticalAIModule` | ctor 0x571760 calls base 0x4119E0 (module name "TacAI" 0x64D478) | N8 |
| C_vt629E10 | 0x629E10 | unit AI for prey animals (role) | `TribePreyUnitAIModule` (inferred) | MakeAI_535EE0: classes 9 and 0x3B | N8 |
| C_vt629EF4 | 0x629EF4 | unit AI for predator type 0x30 (role) | `TribeBoarUnitAIModule` (inferred) | MakeAI_535EE0: class 0xA with type id 0x30 | N8 |
| C_vt629FD8 | 0x629FD8 | unit AI for the other predators (role) | `TribePredatorUnitAIModule` (inferred) | MakeAI_535EE0: class 0xA, type id != 0x30 | N8 |
| C_vt62A0C0 | 0x62A0C0 | unit AI for civilians (role; base unit AI 0x411D20) | `TribeCivilianUnitAIModule` (inferred) | TRIBE_Building_Object::MakeAI_535EE0 builds it for master class 4 (civilian) | N8 |
| C_vt62A1AC | 0x62A1AC | unit AI for monks (role) | `TribeMonkUnitAIModule` (inferred) | MakeAI_535EE0: classes 0x12 (monk), 0x2B (monk with relic), 0x35 | N8 |
| C_vt62A298 | 0x62A298 | unit AI for trade units (role) | `TribeTradeUnitAIModule` (inferred) | MakeAI_535EE0: classes 2 (trade boat) and 0x13 (trade cart) | N8 |
| C_vt62A37C | 0x62A37C | unit AI for transport ships (role) | `TribeTransportShipUnitAIModule` (inferred) | MakeAI_535EE0: class 0x14 | N8 |
| C_vt62A460 | 0x62A460 | unit AI for fishing ships (role) | `TribeFishingShipUnitAIModule` (inferred) | MakeAI_535EE0: class 0x15 | N8 |
| C_vt62A544 | 0x62A544 | unit AI for military units (role; the default) | `TribeSoldierUnitAIModule` (inferred) | MakeAI_535EE0: every class not listed (resource/scenery classes get none) | N8 |
| C_vt62A70C | 0x62A70C | unit AI for attacking buildings / towers (role) | `TribeTowerUnitAIModule` (inferred) | MakeAI_535EE0: building classes 3/0x1B/0x27/0x31/0x33/0x34 when class 0x34 (tower) or the master's +0x1A8 >= 0 | N8 |
| C_vt62A7F0 | 0x62A7F0 | unit AI for siege weapons (role) | `TribeSiegeWeaponUnitAIModule` (inferred) | MakeAI_535EE0: classes 0x33/0x36 (packed/unpacked siege) and type ids 0x23/0x1A6/0x224/0x118/0x226/0x24C/0x24/0x117/0x21E | N8 |
| C_vt62A8D8 | 0x62A8D8 | unit AI for passive buildings (role) | `TribeBuildingUnitAIModule` (inferred) | MakeAI_535EE0: the same building classes otherwise | N8 |
| C_vt62AA3C | 0x62AA3C | RGE_Task_List | `RGE_Task_List` | holds the S589AF0 task records (+0x04 array, +0x08 count), made by the type-40 master's slot +0x64 0x474260; C_vt62B214 derives from it | N8 |
| C_vt62AAE0 | 0x62AAE0 | TRIBE_Command | `TRIBE_Command` | derived from the base command object 0x43Dxxx (RGE_Command); world +0x68; builds and executes the tribe command packets (kinds 100..128, dispatch 0x58AAA0) | N8 |
| C_vt62B0A8 | 0x62B0A8 | TRIBE_Master_Building_Object | `TRIBE_Master_Building_Object` | type-80 master record derived from the type-70 one; slot +0x1C 0x596ED0 / +0x68 0x596E50 make C_vt627428 | N8 |
| C_vt62B198 | 0x62B198 | TRIBE_Master_Combat_Object | `TRIBE_Master_Combat_Object` | type-70 master record (N5: type-50 = RGE_Master_Combat_Object); slot +0x1C 0x598A20 makes C_vt627844 | N8 |
| C_vt62B308 | 0x62B308 | TRIBE_Map | `TRIBE_Map` | derived from the RGE map C_vt6213C0 (0x5995B0 stores vtable 0x62B308 and tail-jumps into the base dtor 0x47BC70); adds the tribe map generator Generate_5995D0(w, h, name, players), roads/shores | N8 |
| C_vt62B5A0 | 0x62B5A0 | TRIBE_Player | `TRIBE_Player` | the tribe player (derived from the RGE player C_vt622368; AI player view at +0x1068, tech tree +0x102C); aoe2-decomp's PS2 code calls it TribePlayer | N8 |
| C_vt62B750 | 0x62B750 | TRIBE_Gaia (gaia player) | `TRIBE_Gaia` | derived from TRIBE_Player C_vt62B5A0; the world (0x5C9620) builds player type 2 = GAIA through its load ctor 0x5A40D0 (engine-late/C_vt62C9CC.cpp TGaiaPlayer); tracks the type-0x7E animals in +0x1C5C | N8 |
| C_vt62C064 | 0x62C064 | tpnl_tml (timeline panel) | `TRIBE_Panel_Timeline` | its methods own the scoped assert strings "tpnl_tml::draw_border" (0x5AE520), "::draw_axis" (0x5AE770), "::draw_background/2" (0x5AEAA0), "::new_draw_timeline" (0x5AFE40), "::new_draw_special_event" (0x5B0220) | N8 |
| C_vt62C1E0 | 0x62C1E0 | TRIBE_Game | `TRIBE_Game` | the game/application object g_6645C4, derived from the basegame object C_vt61DF78 ("basegame::setup_fonts"); creates the tribe world (0x5B2C60), runs videos, lobby launch, save/load | N8 |
| C_vt62C9CC | 0x62C9CC | view of the world (C_vt62D238) | `TRIBE_World` | +0x29 game state, +0x34 map: same offsets as C_vt62D238 | N3 |
| C_vt62CEE8 | 0x62CEE8 | (tribe) diam_map subclass (minimap) | `TRIBE_Diamond_Map` (inferred) | same slots 61..66 as diam_map; Press/Drag/Release 0x4456A0/0x445750/0x4457F0 are diam_map methods; no own name string | N3 |
| C_vt62D080 | 0x62D080 | main game view (derives from view) | `TRIBE_Main_View` (inferred) | vtable extends view 0x62CC3C; Init 0x5DEF00 / EdgeScroll / Click / Order; no own name string | N3 |
| C_vt62D238 | 0x62D238 | base game world (RGE world) | `RGE_Game_World` | "VER 5.7" world file, "Auto-save %2d-%2d-%2d %d.gam", "%s - worldtime: %ld", "GAME OVER!" in its slots; the RGE_ prefix is not in this binary for the world | N3 |
| S411A40 | none (global 0x741F58) | AI script timer table | `TAIScriptTimers` (inferred) | 8 players x 10 timers; DisableTimer_411AF0 / EnableTimer_411B10 / TimerTriggered_411B40 back the script commands "disable-timer" (0x656140), "enable-timer" (0x656118), "timer-triggered" (0x65694C) | N1 |
| S424BC0 | none (comm +0x1604, lobby +0x1C) | DirectPlay error reporter | `TDPlayErrorReporter` (inferred) | 0x424C20 logs "+++COMM______DP CALL FAILED_(Code %u)_____ %s____" and the DPERR texts | N2 |
| S438120 | none (comm +0x15F8) | comm turn-timing / speed controller | `TCommSpeedControl` (inferred) | strings "MeOptimal: Buf=%3d Gran=%3d  Target FPS=%3d  My expect turn=%4dms", "Buf=%3d / %3d * Gran=%3dms = turn %4dms", "Latency> ", "PlrSpeed> " | N2 |
| S4781E0 | 0x621200 | RGE_Master_Static_Object (type 10) | `RGE_Master_Static_Object` | base of the DAT unit-type chain 10..80 (N5: C_vt620D6C = RGE_Master_Animated_Object); 0x4781E0 load order = genieutils unit common fields | N6 |
| S498DC0 | - | music player (CD audio / MIDI / streamed music; MCI + mixer volume) | `TMusic_System` (inferred) | 0x4988E0/0x4990E0 "%smusic%d.mid", "stream\music%d.mp3/.wav", mciSendCommandA, mixer APIs; no engine class string | N6 |
| S589AF0 | (none) | RGE_Task (DAT unit task / command record) | `RGE_Task` | 0x4C-byte record of the C_vt62AA3C task list; load 0x589B70 / text load 0x589D90 field order = genieutils Task (ID, IsDefault, ActionType, ClassID, UnitID, TerrainID, ResourceIn/Multiplier/Out/Unused, WorkValue1/2, WorkRange, AutoSearchTargets, SearchWaitTime, ..., 4 graphics, 2 sounds) | N8 |
| S_45FB60 / S45EDE0 (in C_cluster_45DF20.hpp) | (none) | views of TDrawArea / the draw system | `TDrawSystem` | S_45FB60 is the 0x208 TDrawArea (ctor 0x45F8E0, 0x45FB60 attach); S45EDE0 is the draw system (0x45EDE0 resizes both areas to GetClientRect) | N3 |
| Sc439CB0 | none (comm +0x15FC) | out-of-sync checker | `TSyncChecker` (inferred) | Tick_439F40 gathers world time / player totals / state bits and calls the comm SendChecksum_42AB80 ("SendChecksum"); Compare_43A0C0 votes records of the same turn | N2 |
| T462C10 | (none) | campaign progress record (of a player profile) | `TCampaignProgress` (inferred) | items_10c of T463320; scenario state bytes 0/1/2 (0x462FD0..0x463300) | N3 |
| T463320 | (none) | player profile record (item of RGE_Game_Info) | `TPlayerProfile` (inferred) | 0x140-byte records in the T464FD0 (RGE_Game_Info) items table; loaded by the 0x4647C0 ctor body | N3 |
| T464FD0 | (none) | RGE_Game_Info (player profile list) | `RGE_Game_Info` | "RGE_GAME_INFO: Read version correctly" in its ctor body 0x4647C0; "Creating new RGE_Game_Info" at 0x41BC80 (the app creates it at +0x1C) | N3 |
| T4BE3B0Record/Entry/Sub (C_cluster_4BE3B0) | (none) | DRS archive header / table / file entry (openage/genieutils DRS) | - (view; pass 2 folds it) | +0x28 version "1.00", +0x2C file type, +0x38 table count, 0x0C-byte tables (type, offset, count) and file entries (id, offset, size) | N4 |
| T51E7F0Entry | - | SLP shape (RGE "TShape") | `TShape` | 0x51E7F0 loads "%s.slp"/resource shapes; frame rows, draw/hit-test | N6 |
| T627094Unit (view, sim/C_vt627094.hpp) | - | RGE_Master_Static_Object | - (view; pass 2 folds it) | the +0x08 master of every object; +0x10 id indexes the owner's +0x74 master table and is saved as the master id; +0x04 type 0x19 = doppelganger | N7 |
| TActionView | 0x61D2C0 (base) | RGE_Action | - (view; pass 2 folds it) | shared base of all unit actions: base vtable 0x61D2C0, ctor 0x409600, state names "None/Done/Wait/Search/Goto/.../MoveNoSearch" at 0x409CC0; slot layout identical in every 0x6280B4..0x629458 vtable | N8 |
| Tc5E3100 / Tc5E3120 | (none) | views of the world (C_vt62D238) | - (view; pass 2 folds it) | 0x5E3100/0x5E3120 forward to the +0x34 map | N3 |
| TDrawArea | (none) | TDrawArea (draw area) | TDrawArea (kept: already the engine name) | 0x208-byte surface object; names "Primary Surface"/"Back Buffer" given by the draw system 0x45EAE0; `pnl_msg::render_to_image_buffer` passes its name to GetDC_45FE50; snapshot "C:\\AOE_%03d.BMP"/"take_snapshot" in 0x461CE0 | N3 |
| V5D_DrawArea | (none) | TDrawArea | - (view; pass 2 folds it) | +0x08 bits, +0xBC row pointers, +0xCC/+0xD0 clip spans, Lock_45FD90/Unlock_45FE10 | N3 |
| V5D_List | (none) | view draw list (ViewOverlay in C_view.hpp) | - (view; pass 2 folds it) | the 0x7C-byte draw list at view +0x348; 0x5DC6D0 queues a shape | N3 |
| V5D_Map | (map) | map (T5E5CF0Map / ViewMap) | - (view; pass 2 folds it) | +0x08/+0x0C size, +0x8C terrains, +0x8E8C tile rows | N3 |
| V5D_View | (view) | view (C_view) | - (view; pass 2 folds it) | field view of C_view (0x62CC3C) used by 0x5D6B70 (view::view_function_terrain); offsets agree with C_view | N3 |

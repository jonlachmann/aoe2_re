// T504560Hk.hpp: TU-local records the files game/rge_combat_object.cpp, game/tlocaladdresslist.cpp, gfx/tribe_dialog_vote.cpp, ui/panel_ez.cpp, ui/tpanel.cpp, ui/tribe_dialog_about.cpp, ui/tribe_screen_options.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// 0x504560 — fill the selected-line list (+0x828) with the hotkeys of a
// group: one line per named entry, value (group << 16) + index, text the key
// name (with the ctrl/alt/shift bits cleared) or "???" when unbound; keep the
// selection.
class T504560Hk {
public:
    int Count_4731E0(int group);
    int Key_472E50(int row, int col, unsigned char* a, unsigned char* b,
                   unsigned char* c);
};

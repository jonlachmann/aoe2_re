// TRIBE_Panel_Time — in-game timer/clock panel (tpnl_tim, vtable 0x62BEF0). This is
// the authoritative class view for the timer panel TU. The field offsets below
// are the proven panel-relative offsets used by the matched bodies (panel base
// width/height at +0x14/+0x18, the draw area at +0x20, timer fields from
// +0x104). Derives from the panel base TPanel (fields below +0xF8).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"   // panel base (sizeof 0xF8)

struct C_tpnl_tim_Player;          // defined below
class TDrawArea;                   // gfx/TDrawArea.hpp
struct T5AC660Color {
    char pad_00[4];
    int field_4;                   // +0x04 color selector
};
struct C_tpnl_tim_Clock {
    char pad_00[0x10];
    unsigned long field_10;        // +0x10 elapsed game time (ms)
    char pad_14[0x4c - 0x14];
    C_tpnl_tim_Player** field_4c;  // +0x4C player array
    char pad_50[0x210 - 0x50];
    float field_210;               // +0x210
};

struct C_tpnl_tim_Player {
    char pad_00[0x9c];
    int field_9c;                  // +0x9C
    char pad_a0[0x158 - 0xa0];
    T5AC660Color* field_158;       // +0x158 color record
    char pad_15c[0x166c - 0x15c];
    float field_166c;              // +0x166C
    float field_1670;              // +0x1670
};

#include "sim/C_vt62C1E0.hpp"   // the game object g_game_6645c4 (was the view C_tpnl_tim_App)

// engine: tpnl_tim ("tpnl_tim::draw" in 0x5AC770, "tpnl_tim::render_to_image_buffer" in 0x5ACDD0)
// vtable 0x62BEF0 (was C_tpnl_tim)
class TRIBE_Panel_Time : public TPanel {
public:
    struct C_tpnl_tim_Rect { int x, y, w, h; };   // the base +0x90 rect / +0x15C copy
    PTRINT font_f8;                   // +0xF8 font
    int color_fc;                  // +0xFC color
    int shade_100;                 // +0x100 shade
    int display_mode_104;                 // +0x104 display mode
    int shown_mode_108;            // +0x108 mode last rendered (0x5ACDD0)
    int icon_state_10c;                 // +0x10C icon state (1/2)
    int shown_icon_110;            // +0x110 icon state last rendered
    char pad_114[0x118 - 0x114];
    C_tpnl_tim_Clock* clock_118;   // +0x118
    C_tpnl_tim_Player* player_11c;  // +0x11C
    unsigned long start_time_120;       // +0x120 start time
    int cur_value_124;                 // +0x124 current value
    int shown_value_128;                 // +0x128 shown value
    unsigned draw_value_12c;       // +0x12C value to draw (rounded to 5 unless icon state 1)
    unsigned shown_draw_130;       // +0x130 value last rendered (default -1)
    PTRINT old_draw_134;                 // +0x134 old draw handle (released via 0x61C098)
    TDrawArea* draw_area_138;      // +0x138 owned 0x208 draw area
    int rect_x_13c;                 // +0x13C rect x
    int rect_y_140;                 // +0x140 rect y
    int rect_w_144;                 // +0x144 rect w
    int rect_h_148;                 // +0x148 rect h
    int rect_14c[4];               // +0x14C copied rect
    C_tpnl_tim_Rect rect_15c;      // +0x15C (0x5ACC00)
    int cached_16c;                // +0x16C image buffer holds the current text
    int edge_x_170;                 // +0x170 run edge x (default -1)
    int edge_y_174;                 // +0x174 run edge y (default -1)
    void SetPosSize_5AC4A0(int a1, int a2, int a3, int a4);
    int HandleIdle_5ACC70();
    void Refresh_5AC630();
    void SetPlayer_5AC660(int mode, int index);
    void GetRect_5ACC00(C_tpnl_tim_Rect* out);
    void Draw_5AC770();                // 0x5AC770 vtable +0x30 draw
    int Render_5ACDD0();               // 0x5ACDD0 render the text into the image buffer
    TRIBE_Panel_Time* D_5AC3F0(int flags);   // 0x5AC3F0 scalar deleting dtor
};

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
    char pad_00[PAD(4, 8)];
    int field_4;                   // +0x04 color selector
};
struct C_tpnl_tim_Clock {
    char pad_00[PAD(0x10, 24)];
    unsigned long field_10;        // +0x10 elapsed game time (ms)
    char pad_14[PAD(0x4c - 0x14, 80)];
    C_tpnl_tim_Player** field_4c;  // +0x4C player array
    char pad_50[PAD(0x210 - 0x50, 592)];
    float field_210;               // +0x210
};

struct C_tpnl_tim_Player {
    char pad_00[PAD(0x9c, 200)];
    int field_9c;                  // +0x9C
    char pad_a0[PAD(0x158 - 0xa0, 196)];
    T5AC660Color* field_158;       // +0x158 color record
    char pad_15c[PAD(0x166c - 0x15c, 5584)];
    float field_166c;              // +0x166C
    float field_1670;              // +0x1670
};

#include "sim/C_vt62C1E0.hpp"   // the game object g_game_6645c4 (was the view C_tpnl_tim_App)

struct C_tpnl_tim_Rect { PTRINT x;
 PTRINT y;
 PTRINT w;
 int h; };   // the base +0x90 rect / +0x15C copy

// engine: tpnl_tim ("tpnl_tim::draw" in 0x5AC770, "tpnl_tim::render_to_image_buffer" in 0x5ACDD0)
// vtable 0x62BEF0 (was C_tpnl_tim)
class TRIBE_Panel_Time : public TPanel {
public:
#include "sim/tribe_panel_time_fields.inc"
    void SetPosSize_5AC4A0(int a1, int a2, int a3, int a4);
    int HandleIdle_5ACC70();
    void Refresh_5AC630();
    void SetPlayer_5AC660(int mode, int index);
    void GetRect_5ACC00(C_tpnl_tim_Rect* out);
    void Draw_5AC770();                // 0x5AC770 vtable +0x30 draw
    int Render_5ACDD0();               // 0x5ACDD0 render the text into the image buffer
    TRIBE_Panel_Time* D_5AC3F0(int flags);   // 0x5AC3F0 scalar deleting dtor
};

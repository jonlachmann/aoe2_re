// C_vt61F084 — vtable class 0x61F084: a panel_ez game screen that lists the
// players (one 0x1E-pixel row each) with their civ icon drawn by the +0x9A8
// shape (0x51EFF0).
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_btn.hpp"

class T44B330Shape {
public:
    void M_51EFF0(void* area, int x, int y, int a4, int a5);
};

class C_vt61F084 : public C_vt622060 {
public:
    char pad_484[0x8b0 - 0x484];
    C_pnl_btn* buttons_8b0[8];    // +0x8B0 (attribute 3 vs +0x9B4)
    C_pnl_btn* buttons_8d0[8];    // +0x8D0 (attribute 1 vs +0x9B0)
    C_pnl_btn* buttons_8f0[8];    // +0x8F0 (attribute 0 vs +0x9AC)
    C_pnl_btn* buttons_910[8];    // +0x910
    char pad_930[0x9a8 - 0x930];
    T44B330Shape* shape_9a8;      // +0x9A8 civ icon shape
    float time_9ac;               // +0x9AC
    float time_9b0;               // +0x9B0
    float time_9b4;               // +0x9B4
    float time_9b8;               // +0x9B8
    char pad_9bc[0xa4c - 0x9bc];
    int selected_a4c;             // +0xA4C button kept enabled
    int field_a50;                // +0xA50

    void M_4A2F40();              // panel_ez draw
    int M_44B2A0();               // 0x44B2A0 refresh the 8 buttons' enable state
    int M_44B0F0();               // 0x44B0F0 same for buttons_8b0 (attribute 3)
    int M_44B180();               // 0x44B180 same for buttons_8d0 (attribute 1)
    int M_44B210();               // 0x44B210 same for buttons_8f0 (attribute 0)
    void Draw_44B330();
    C_vt61F084* D_44A240(int flags);   // 0x44A240 scalar deleting dtor (slot 0)
};

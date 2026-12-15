// C_vt61F084 — vtable class 0x61F084: a panel_ez game screen that lists the
// players (one 0x1E-pixel row each) with their civ icon drawn by the +0x9A8
// shape (0x51EFF0).
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_txt.hpp"

class T44B330Shape {
public:
    void M_51EFF0(void* area, int x, int y, int a4, int a5);
};

class C_vt61F084 : public C_vt622060 {
public:
    char pad_484[0x800 - 0x484];
    C_pnl_txt* text_800[11];      // +0x800 title and column labels
    C_pnl_txt* name_82c[8];       // +0x82C per-player name (player i+1)
    C_pnl_txt* text_84c[8];       // +0x84C
    C_pnl_txt* civ_86c[8];        // +0x86C per-player civ name
    C_pnl_txt* stance_88c[8];     // +0x88C per-player stance text
    C_pnl_txt* text_8ac;          // +0x8AC
    C_pnl_btn* buttons_8b0[8];    // +0x8B0 (attribute 3 vs +0x9B4)
    C_pnl_btn* buttons_8d0[8];    // +0x8D0 (attribute 1 vs +0x9B0)
    C_pnl_btn* buttons_8f0[8];    // +0x8F0 (attribute 0 vs +0x9AC)
    C_pnl_btn* buttons_910[8];    // +0x910
    C_pnl_btn* stance_930[24];    // +0x930 ally / neutral / enemy radio buttons, 3 per player
    C_pnl_btn* btn_990;           // +0x990
    C_pnl_btn* btn_994;           // +0x994
    C_pnl_btn* btn_998;           // +0x998
    C_pnl_btn* btn_99c;           // +0x99C
    C_pnl_btn* btn_9a0;           // +0x9A0
    T51E7F0Entry* shape_9a4;      // +0x9A4 "tradicon.shp"
    T44B330Shape* shape_9a8;      // +0x9A8 civ icon shape ("dlg_plbn.shp")
    float time_9ac;               // +0x9AC
    float time_9b0;               // +0x9B0
    float time_9b4;               // +0x9B4
    float time_9b8;               // +0x9B8
    C_pnl_txt* text_9bc;          // +0x9BC
    C_pnl_txt* text_9c0;          // +0x9C0
    C_pnl_txt* text_9c4;          // +0x9C4
    C_pnl_txt* text_9c8;          // +0x9C8
    float arr_9cc[8];             // +0x9CC tribute queued per player, attribute 3
    float arr_9ec[8];             // +0x9EC attribute 0
    float arr_a0c[8];             // +0xA0C attribute 2
    float arr_a2c[8];             // +0xA2C attribute 1
    int selected_a4c;             // +0xA4C button kept enabled
    int field_a50;                // +0xA50

    void M_4A2F40();              // panel_ez draw
    int Text_4A4570(C_vt621F6C* parent, C_pnl_txt** out, int text, int x, int y, int w, int h,
                    int font, int a9, int a10, int a11);   // panel_ez 0x4A4570
    int Text_4A4830(C_vt621F6C* parent, C_pnl_txt** out, char* text, int x, int y, int w, int h,
                    int font, int a9, int a10, int a11);   // panel_ez 0x4A4830
    int Button_4A3D40(C_vt621F6C* parent, C_pnl_btn** out, int text, int text2, int x, int y,
                      int w, int h, int a9, int a10, int a11);   // panel_ez 0x4A3D40
    int Button_4A4270(C_vt621F6C* parent, C_pnl_btn** out, int x, int y, int w, int h,
                      int font, int id);                     // panel_ez 0x4A4270
    int Button_4A4010(C_vt621F6C* parent, C_pnl_btn** out, int x, int y, int w, int h,
                      int font, int id);                     // panel_ez 0x4A4010
    int EnableButtons_44B2A0();               // 0x44B2A0 refresh the 8 buttons' enable state
    int EnableAttr3_44B0F0();               // 0x44B0F0 same for buttons_8b0 (attribute 3)
    int EnableAttr1_44B180();               // 0x44B180 same for buttons_8d0 (attribute 1)
    int EnableAttr0_44B210();               // 0x44B210 same for buttons_8f0 (attribute 0)
    int Notify_44A440(C_vt621F6C* who, int code, int id1, int id2);   // 0x44A440 slot +0xC4
    void Draw_44B330();
    C_vt61F084* D_44A240(int flags);   // 0x44A240 scalar deleting dtor (slot 0)
};

// TRIBE_Panel_Button: the game's own button (vtable 0x62B970, 63 slots, 0x624 bytes), a TButtonPanel with
// a background shape, a count and two texts ("tpnl_btn::draw" asserts in 0x5A6030).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_pnl_btn.hpp"

// vtable 0x62B970 (was C_tpnl_btn)
class TRIBE_Panel_Button : public TButtonPanel {
public:
#include "ui/tribe_panel_button_fields.inc"

    TRIBE_Panel_Button(PTRINT area, PTRINT parent, PTRINT pal, int f0, int f1, int f2, PTRINT shape); // 0x5A5C50
    int Type_4AFA00();
    int Id_4AFA10();
    int HelpId_4A21A0();
    void Set_48A850(int v);
    void SetHelp_4A21B0(int a, int b);
    void SetText_5A5DD0(char* text);
    void SetTextId_5A5D90(int id);
    void SetName_5A5E10(char* name);
    int MouseHit_5A5E50(int x, int y);
    int HoverHit_5A5EF0(int x, int y);
    void draw_5A6030();
    int Tick_5A6680();
    void ToggleFocus_5A6810(int a1);
    void SetDragFrame_5A67D0(int a1);
    void SetFrame_5A6870(int frame);
    void SetCountMode_5A6700(int v);
    void SetCount_5A6720(int count, int total);
    void Set_5A6780();            // +0x2D4 = 0
    void Set_5A6790();            // +0x2D4 = 1
    void M_5A67A0();
    void M_5A67B0(int frame);
    void M_5A6830(int frame);
};

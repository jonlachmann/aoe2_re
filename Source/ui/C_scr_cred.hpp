// TRIBE_Panel_Credits — the credits scroll list (scr_cred, vtable 0x624770, 73 slots, 0x1C4 bytes,
// pnl_txt-derived: ctor 0x4D6930 calls the pnl_txt ctor 0x4B9F70; dtor 0x4D6A40, deleting dtor 0x4D6A20 in ui/free_ui.cpp,
// draw 0x4D6B20 "scr_cred::draw"). It scrolls the 0x4D6120 credits screen's
// lines; 0x4D6C00 draws one line with a drop shadow.
#pragma once
#include "ptrint.h"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_txt.hpp"

// vtable 0x624770 (was C_scr_cred)
class TRIBE_Panel_Credits : public TTextPanel {
public:
    int timerGate_1a8;   // +0x1A8 (own field; was read through the TListPanel view)
    int lastTick_1ac;   // +0x1AC (own field; was read through the TListPanel view)
    int tickInterval_1b0;   // +0x1B0 (own field; was read through the TListPanel view)
    int autoScrollUp_1b4;   // +0x1B4 (own field; was read through the TListPanel view)
    int autoScrollDown_1b8;   // +0x1B8 (own field; was read through the TListPanel view)
    int drawHighlight_1bc;   // +0x1BC (own field; was read through the TListPanel view)
    int time_1c0;   // +0x1C0 (own field; was read through the TListPanel view)
    int Idle_4D6A90();            // slot +0x4C scroll tick
    void Draw_4D6B20();           // slot +0x30 "scr_cred::draw"
    void DrawLine_4D6C00(PTRINT dc, short line, short row, int color, int shadow);
    TRIBE_Panel_Credits* D_4D6A20(int flags);   // 0x4D6A20 scalar deleting dtor
    void Dtor_4D6A40();
};

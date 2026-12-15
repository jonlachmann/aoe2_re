// C_scr_cred — the credits scroll list (scr_cred, vtable 0x624770, 73 slots,
// pnl_lst-derived; dtor 0x4D6A40, deleting dtor 0x4D6A20 in ui/free_ui.cpp,
// draw 0x4D6B20 "scr_cred::draw"). It scrolls the 0x4D6120 credits screen's
// lines; 0x4D6C00 draws one line with a drop shadow.
#pragma once
#include "ui/C_pnl_lst.hpp"

class C_scr_cred : public C_pnl_lst {
public:
    int Idle_4D6A90();            // slot +0x4C scroll tick
    void Draw_4D6B20();           // slot +0x30 "scr_cred::draw"
    void DrawLine_4D6C00(int dc, short line, short row, int color, int shadow);
    C_scr_cred* D_4D6A20(int flags);   // 0x4D6A20 scalar deleting dtor
    void Dtor_4D6A40();
};

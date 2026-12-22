// TScrollButtonPanel — the scroll-bar arrow button (vtable 0x622838): a pnl_btn with the
// owning scroll bar at +0x2D4. Ctor 0x4B2C00 (address-named ctor class in
// ui/C_pnl_btn.cpp), deleting dtor 0x4B2C20 (TButtonPanel::D_4B2C20), mouse move
// 0x4B2C50. Bodies in ui/C_pnl_btn.cpp.
#pragma once

#include "ui/C_pnl_btn.hpp"

class C_pnl_btn_4B2C50Owner;   // the owning scroll bar: +0x100/+0x104 panels

// vtable 0x622838 (was C_vt622838)
class TScrollButtonPanel : public TButtonPanel {
public:
    C_pnl_btn_4B2C50Owner* owner_2d4;   // +0x2D4 owner
    int MouseMove_4B2C50(int x, int y, int ctrl, int shift);   // mouse move
};

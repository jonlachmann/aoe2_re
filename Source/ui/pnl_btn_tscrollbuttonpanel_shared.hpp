// pnl_btn_tscrollbuttonpanel_shared.hpp: TU-local records the files ui/pnl_btn.cpp, ui/tscrollbuttonpanel.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ui/C_pnl_btn.hpp"

// C_pnl_btn_4AF0E0 — the pnl_btn constructor at 0x4AF0E0. Derives from the
// 0x621F6C base object (base ctor 0x4A0270), extends the layout from +0xF8 to
// +0x2D4, installs the pnl_btn vtable 0x6224E4 at +0 and sets +0xF2 = 3. The
// class carries the ctor address in its name so the ctor symbol is comparable.
class C_pnl_btn_4AF0E0 : public C_vt621F6C_4A0270 {
public:
#include "ui/tbutton_panel_fields.inc"

    C_pnl_btn_4AF0E0();
};

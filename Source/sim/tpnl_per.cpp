#include "C_tpnl_per.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// 0x5AC0F0 — tpnl_per constructor: panel-base ctor 0x4A0270, install the
// 0x62BD70 vtable, store a5 at +0xFC and run the 0x4A0460 panel setup with all
// seven arguments; on failure flag +0xDC, else clear +0xF8. The local base
// carries the panel-base ctor/dtor (0x4A0270/0x4A03B0) for the EH frame.
class B5AC0F0 {
public:
    B5AC0F0();                     // 0x4A0270
    ~B5AC0F0();                    // 0x4A03B0
    int M_4A0460(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
};
class C_tpnl_per_5AC0F0 : public B5AC0F0 {
public:
    C_tpnl_per_5AC0F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    int vptr_00;                   // +0x00 (written as a literal)
    char pad_04[0xdc - 4];
    int field_dc;                  // +0xDC
    char pad_e0[0xf8 - 0xe0];
    int field_f8;                  // +0xF8
    int field_fc;                  // +0xFC
};
MATCH_FUNC(0x5AC0F0)
C_tpnl_per_5AC0F0::C_tpnl_per_5AC0F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    vptr_00 = 0x62BD70;
    field_fc = a5;
    if (M_4A0460(a1, a2, a3, a4, a5, a6, a7) == 0)
        field_dc = 1;
    else
        field_f8 = 0;
}

MATCH_FUNC(0x5AC190)
TRIBE_Panel_Percent* TRIBE_Panel_Percent::D_5AC190(int flags)
{
    Dtor_5AC1B0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5AC1B0)
void TRIBE_Panel_Percent::Dtor_5AC1B0()
{
    ((T4A03B0*)this)->Init_4A03B0();
}

// 0x5AC1C0 — set the percentage (clamped to 0..100) and resize the bar to
// that share of the full width (0 keeps the full width), then redraw.
MATCH_FUNC(0x5AC1C0)
void TRIBE_Panel_Percent::SetPct_5AC1C0(int pct)
{
    if (pct < 0)
        pct = 0;
    else if (pct > 100)
        pct = 100;
    pct_f8 = pct;
    int w;
    if (pct == 0)
        w = full_width_fc;
    else
        w = (int)((float)full_width_fc * pct * 0.01);
    SetPosSize_0C(x_0c, y_10, w, height_18);
    SetRedraw_20(2);
}

// 0x5AC230 — draw: with a draw area, visible and active, pre-draw; when the
// percentage is set and the area locks, a shadow bar then the bar in the
// background colour; post-draw.
MATCH_FUNC(0x5AC230)
void TRIBE_Panel_Percent::Draw_5AC230()
{
    if (!render_area_20 || !visible_70 || !active_6c)
        return;
    BeginDraw_28(0);
    if (pct_f8 && render_area_20->Lock_45FD90("tpnl_per::draw", 1)) {
        render_area_20->FillRect_461490(x_0c + 2, y_10 + 2, full_width_fc + x_0c - 1,
                                  height_18 + y_10 - 1, 0);
        render_area_20->FillRect_461490(x_0c, y_10, width_14 + x_0c - 3,
                                  height_18 + y_10 - 3, color_f3);
        render_area_20->Unlock_45FE10("tpnl_per::draw");
    }
    EndDraw_2C();
}

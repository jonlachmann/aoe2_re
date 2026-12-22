#include "C_tpnl_btn.hpp"
#include "crt/crt_callees.hpp"
#include "crt/win32_imports.hpp"
#include "ui/C_TribePopUpHelp.hpp"
#include <string.h>

extern char* __stdcall sub_4A2180(int id);           // string-table lookup (0x66E848)

#if !defined(MATCHED_NATIVE)
// draw_5A6030 dereferences 32-bit guest pointers and calls GDI directly; it is
// compiled only for VC6 matching. The native matched build keeps its previous
// behaviour (no definition; the slot stays with the guest image).
// Draw surface: +0x38 (field_38) is the cached GDI DC.
#include "gfx/TDrawArea.hpp"

// Parent panel: slot 13 (+0x34) redraws a rect.
class C_tpnl_btn_parent {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13(int* rect);
    char pad_04[0x1068 - 0x04];
    TRIBE_Panel_Button* field_1068;   // +0x1068 sub-panel hit-tested first
};

// Shape (SLP) drawer: 0x51EFF0 draws frame `frame` at (x, y) with a color.
class C_tpnl_btn_shape {
public:
    char pad_00[0x0c];
    int field_c;              // +0x0C color table
    int Draw_51EFF0(TDrawArea* area, int x, int y, int frame, int color);
    char HitTest_51EC30(int x, int y, int frame, int a4, int a5, int a6);
};

// Base-class draw (pnl_btn::draw), called non-virtually.
#include "ui/C_pnl_btn.hpp"

// Game object g_game_6645c4: +0x149C focus panel; 0x41F840 returns the current
// player record (+0x158 its color shape).
#include "sim/C_vt62C1E0.hpp"
struct S5A6030Player {
    char pad_00[0x158];
    C_tpnl_btn_shape* field_158;
};

extern int g_74079c;
// GDI calls are real dllimports: VC6 caches the IAT slots of SelectObject and
// TextOutA in ebx/ebp (function-pointer variables are reloaded per call).
extern "C" __declspec(dllimport) int __stdcall SelectObject(void* dc, int obj);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long color);
#define SelectObject_61C06C SelectObject
#define SetBkMode_61C074 SetBkMode
#define TextOutA_61C078 TextOutA
#define SetTextColor_61C07C SetTextColor
void __cdecl sub_619780(int a1, int a2, int a3, int a4);
void __cdecl sub_619860(int a1);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

class C_pnl_btn_5A5C50base {
public:
    int field_00;                  // +0x00 vtable
    char pad_04[0xdc - 0x04];
    int field_dc;                  // +0xDC
    char pad_e0[0x19c - 0xe0];
    int field_19c;                 // +0x19C
    char pad_1a0[0x2d4 - 0x1a0];
    C_pnl_btn_5A5C50base();        // 0x4AF0E0
    ~C_pnl_btn_5A5C50base();
    int M_4AF2E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
    void SetFont_4AF7D0(int a, int b, int c);
};

class C_tpnl_btn_5A5C50 : public C_pnl_btn_5A5C50base {
public:
    unsigned char field_2d4;       // +0x2D4
    char pad_2d5[3];
    int field_2d8;                 // +0x2D8
    int field_2dc;                 // +0x2DC
    char pad_2e0[4];
    unsigned char field_2e4;       // +0x2E4
    char pad_2e5[3];
    int field_2e8;                 // +0x2E8
    int field_2ec;                 // +0x2EC
    int field_2f0;                 // +0x2F0
    unsigned char field_2f4;       // +0x2F4
    char pad_2f5[0x3f4 - 0x2f5];
    int field_3f4;                 // +0x3F4
    int field_3f8;                 // +0x3F8
    unsigned char field_3fc;       // +0x3FC
    char pad_3fd[0x5fc - 0x3fd];
    unsigned char field_5fc;       // +0x5FC
    unsigned char field_5fd;       // +0x5FD
    unsigned char field_5fe;       // +0x5FE
    char pad_5ff;
    int field_600;                 // +0x600
    int field_604;                 // +0x604
    int field_608;                 // +0x608
    int field_60c;                 // +0x60C
    int field_610;                 // +0x610
    int field_614;                 // +0x614
    int field_618;                 // +0x618
    int field_61c;                 // +0x61C
    int field_620;                 // +0x620
    C_tpnl_btn_5A5C50(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
};

#endif // !MATCHED_NATIVE

#include "sim/S5AGetBulk.hpp"

// 0x5A6830 — state setter on the object with a vtable at +0: update the two
// +0x600/+0x2F0 targets together, reset +0x38, then notify slot +0x20.

#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
#if (!defined(MATCHED_NATIVE))
// 0x5A5C50 — tpnl_btn constructor: pnl_btn base ctor 0x4AF0E0, zero the
// tpnl fields, a7 -> background shape +0x2E8, vtable 0x62B970, then the
// 0x4AF2E0 init (failure sets +0xDC) and the 0x4AF7D0 triple a4..a6. The
// layout here is ctor-local (unique class names keep the base ctor/dtor
// symbols apart from TRIBE_Panel_Button's guest-slot view).
MATCH_FUNC(0x5A5C50)
C_tpnl_btn_5A5C50::C_tpnl_btn_5A5C50(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    field_2e4 = 0;
    field_2ec = 0;
    field_2f0 = 0;
    field_2f4 = 0;
    field_3fc = 0;
    field_3f4 = 0;
    field_19c = 0;
    field_2d4 = 0;
    field_2d8 = 0;
    field_2dc = 0;
    field_3f8 = 0;
    field_614 = 0;
    field_5fc = 0;
    field_604 = 0;
    field_5fe = 0;
    field_5fd = 0;
    field_608 = 0;
    field_600 = 0;
    field_610 = 0;
    field_618 = 0;
    field_61c = 0;
    field_2e8 = a7;
    field_00 = 0x62b970;
    field_60c = 100;
    field_620 = -1;
    if (!M_4AF2E0(a1, a2, 0, 0, 0, 0, 1, a3, 1, -1))
    {
        field_dc = 1;
        return;
    }
    SetFont_4AF7D0(a4, a5, a6);
}
#endif
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
#if (!defined(MATCHED_NATIVE))
// 0x5A5D90 — set the button text from a string-table id: null or -1 uses the
// 0x662BE0 global, otherwise the +0x2F97C-style lookup 0x4A2180(id).
MATCH_FUNC(0x5A5D90)
void TRIBE_Panel_Button::SetTextId_5A5D90(int id)
{
    if (id != 0 && id != -1)
        SetText_5A5DD0(sub_4A2180(id));
    else
        SetText_5A5DD0((char*)0x662be0);
}
#endif
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
#if (!defined(MATCHED_NATIVE))
// 0x5A5DD0 — set the +0x2F4 text buffer: null clears its first byte; else
// copy 0x100 bytes through strncpy and force the last byte (+0x3F3) to zero.
MATCH_FUNC(0x5A5DD0)
void TRIBE_Panel_Button::SetText_5A5DD0(char* text)
{
    if (!text)
    {
        text_2f4[0] = 0;
        return;
    }
    strncpy_5FCB40(text_2f4, text, 0x100);
    text_2f4[0xff] = 0;
}
#endif
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
#if (!defined(MATCHED_NATIVE))
// 0x5A5E10 — set the +0x3FC name buffer: null clears its first byte; else
// copy 0x200 bytes through strncpy and force the last byte (+0x5FB) to zero.
MATCH_FUNC(0x5A5E10)
void TRIBE_Panel_Button::SetName_5A5E10(char* name)
{
    if (!name)
    {
        name_3fc[0] = 0;
        return;
    }
    strncpy_5FCB40(name_3fc, name, 0x200);
    zero_5fb = 0;
}
#endif
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
#if (!defined(MATCHED_NATIVE))
// 0x5A5E50 — mouse-down hit test. Mode 100 defers to pnl_btn 0x4B0BA0; else
// the +0xCC test, then (unless +0x19C) the background-shape pixel test, which
// arms the +0x5FE animation on a hit.
MATCH_FUNC(0x5A5E50)
int TRIBE_Panel_Button::MouseHit_5A5E50(int x, int y)
{
    if (field_2e4 == 100)
        return ((TButtonPanel*)this)->HitTest_4B0BA0(x, y);
    if (!HitTest_CC(x, y))
        return 0;
    if (field_19c == 0 && bg_shape_2e8 != 0 && running_total_2f0 != -1)
    {
        if (bg_shape_2e8->HitTest_51EC30(x - x_0c, y - y_10, running_total_2f0, 0, 0, 1))
            reset_5fe = 1;
        else
            return 0;
    }
    return 1;
}
#endif
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
#if (!defined(MATCHED_NATIVE))
// 0x5A5EF0 — hover test: on a hit (rect and background-shape pixel) step the
// frame to base+1 (unless the +0x1068 sub-panel of the parent claims it);
// otherwise restore the base frame.
MATCH_FUNC(0x5A5EF0)
int TRIBE_Panel_Button::HoverHit_5A5EF0(int x, int y)
{
    if (Contains_4A1D10(x, y))
    {
        if (bg_shape_2e8 == 0 || running_total_2f0 == -1 || !Contains_4A1D10(x, y)
            || bg_shape_2e8->HitTest_51EC30(x - x_0c, y - y_10, running_total_2f0, 0, 0, 1))
        {
            if (field_2d4 && parent_40->field_1068 && parent_40->field_1068->HitTest_CC(x, y))
                return 0;
            if (enabled_5fc && !reset_5fe)
                SetFrame_5A6870(base_frame_600 + 1);
            if (field_61c)
                SetFrame_5A6870(field_620 + 1);
            return 1;
        }
    }
    if (enabled_5fc && !reset_5fe)
        SetFrame_5A6870(base_frame_600);
    if (field_61c)
    {
        if (field_618)
        {
            SetFrame_5A6870(field_620);
            return 0;
        }
        SetFrame_5A6870(base_frame_600);
    }
    return 0;
}
#endif
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
#if (!defined(MATCHED_NATIVE))
// 0x5A6030 — slot 12 (tpnl_btn::draw). Mode 100 defers to pnl_btn::draw.
// Otherwise (surface/+0x70/+0x6C gates) draw the background shape +0x2E8
// (with a drop-shadow pass when this is the focus panel), the state picture
// +0x158 (player-colored when +0x2C8/+0x3F8), else the text lines
// +0x1A4/+0x1C8, then the outlined +0x2DC count.
// WIP: all but one call match (remaining '!' lines are masked relocs). The 2nd
// Draw_51EFF0 in the focus branch (+0xF3..+0x10F) schedules differently: the
// original loads [204]->edx, [2F0]->ecx, pushes the 0 early and reuses edx for
// field_c; ours picks edi for [204] and preloads field_10. Tried: operand
// order / ?: / !! / inline-helper forms of the frame, else-first branch,
// reversed focus compare, idx declaration placement, Draw param types.
// Found: x/y must be assigned inside the field_204 branches (not += on a
// preloaded copy), and the GDI calls must be dllimports (IAT caching in
// ebx/ebp also fixes the text block's out-of-line layout).
// W8: ralog -l: the 2nd Draw's [204] read lands in edi because eax/ecx/edx are all taken by the
// preloaded args (scheduling, not colouring); not retried. Park candidate.
// Parked 2026-12-16: 12 diff, 2nd Draw [204] read lands in edi not edx; operand/ternary/helper/focus/param forms tried.
// 2026-12-21 (wave 5) MATCH: the Unlock that ended both arms of the focus if/else written once after it
// (agent A's tails.py: hoist the identical last statement of two brace arms). VC6 then schedules the
// second Draw's argument loads as the original (the old "[204] lands in edi" diff).
MATCH_FUNC(0x5A6030)
void TRIBE_Panel_Button::draw_5A6030()
{
    if (field_2e4 == 100)
    {
        ((TButtonPanel*)this)->draw_4AFAC0();
        return;
    }
    if (render_area_20 == 0 || visible_70 == 0 || active_6c == 0)
    {
        need_redraw_38 = 0;
        return;
    }
    if (drawMode_14c != 7 && parent_40 != 0)
        parent_40->slot_13(&rect_left_24);
    slot_010(0);
    if (bg_shape_2e8 != 0 && running_total_2f0 != -1 && render_area_20->Lock_45FD90("tpnl_btn::draw", 1))
    {
        if (parent_40 == (C_tpnl_btn_parent*)g_game_6645c4->screen_game_149c)
        {
            bg_shape_2e8->Draw_51EFF0(render_area_20, x_0c - 14, y_10 - 14, running_total_2f0 + (isDown_204 != 0), 0);
            render_area_20->SetClipBounds_460740(x_0c, y_10, x_0c + 0x25, y_10 + 0x25);
            bg_shape_2e8->Draw_51EFF0(render_area_20, x_0c, y_10, running_total_2f0 + (isDown_204 != 0), 0);
            render_area_20->SetClipRect_460660(&rect_left_24);
        }
        else
        {
            bg_shape_2e8->Draw_51EFF0(render_area_20, x_0c, y_10, running_total_2f0 + (isDown_204 != 0), 0);
        }
        render_area_20->Unlock_45FE10("tpnl_btn::draw");
    }
    else
    {
        parent_40->slot_13(&rect_left_24);
    }
    int idx = 0;
    if (curState_202 > 0 && shapeFrames_17c[curState_202] >= 0)
        idx = curState_202;
    if (shapes_158 != 0 && shapeFrames_17c[idx] >= 0)
    {
        if (render_area_20->Lock_45FD90("tpnl_btn::draw3", 1))
        {
            short frame = shapeFrames_17c[idx];
            int x;
            int y;
            if (isDown_204 == 0)
            {
                x = x_0c + 2;
                y = y_10 + 2;
                render_area_20->SetClipBounds_460740(rect_left_24 + 2, rect_top_28 + 2, rect_right_2c - 2, rect_bottom_30 - 2);
            }
            else
            {
                x = x_0c + 3;
                y = y_10 + 3;
                render_area_20->SetClipBounds_460740(rect_left_24 + 3, rect_top_28 + 3, rect_right_2c - 2, rect_bottom_30 - 3);
            }
            if (disabled_2c8 != 0 || field_3f8 != 0)
            {
                g_74079c = 1;
                sub_619780(0xff00ff, 0, 0xff00ff00, 0);
            }
            if (((S5A6030Player*)g_game_6645c4->CurrentPlayer_41F840())->field_158 != 0)
            {
                sub_619860(((S5A6030Player*)g_game_6645c4->CurrentPlayer_41F840())->field_158->field_c);
                shapes_158->Draw_51EFF0(render_area_20, x, y, frame, player_color_2ec);
            }
            else
            {
                shapes_158->Draw_51EFF0(render_area_20, x, y, frame, 0);
            }
            if (disabled_2c8 != 0 || field_3f8 != 0)
                g_74079c = 0;
            render_area_20->Unlock_45FE10("tpnl_btn::draw3");
        }
    }
    else if (text1_1a4[0] != 0 && *text1_1a4[0] != 0 && render_area_20->GetDC_45FE50("tpnl_btn::draw"))
    {
        SelectObject_61C06C(render_area_20->DC_38, field_8c);
        SetBkMode_61C074(render_area_20->DC_38, 1);
        SetTextColor_61C07C(render_area_20->DC_38, 0xffffff);
        if (text2_1c8[0] != 0 && *text2_1c8[0] != 0)
        {
            TextOutA_61C078(render_area_20->DC_38, x_0c + (isDown_204 != 0) + 4, y_10 + (isDown_204 != 0) + 3, text1_1a4[0], strlen(text1_1a4[0]));
            TextOutA_61C078(render_area_20->DC_38, x_0c + (isDown_204 != 0) + 4, y_10 + (isDown_204 != 0) + 0x13, text2_1c8[0], strlen(text2_1c8[0]));
        }
        else
        {
            TextOutA_61C078(render_area_20->DC_38, x_0c + (isDown_204 != 0) + 4, y_10 + (isDown_204 != 0) + 0xc, text1_1a4[0], strlen(text1_1a4[0]));
        }
        SelectObject_61C06C(render_area_20->DC_38, 0);
        render_area_20->ReleaseDC_45FEA0("tpnl_inv::draw");
    }
    if (count_mode_2d8 != 0 && (count_2dc > 0 || count_mode_2d8 != 2) && render_area_20->GetDC_45FE50("tpnl_btn::draw2"))
    {
        char buf[12];
        SelectObject_61C06C(render_area_20->DC_38, field_8c);
        SetBkMode_61C074(render_area_20->DC_38, 1);
        sub_5FCE14(buf, "%d", count_2dc);
        SetTextColor_61C07C(render_area_20->DC_38, 0);
        TextOutA_61C078(render_area_20->DC_38, x_0c + (isDown_204 != 0) + 2, y_10 + (isDown_204 != 0) + 1, buf, strlen(buf));
        TextOutA_61C078(render_area_20->DC_38, x_0c + (isDown_204 != 0) + 2, y_10 + (isDown_204 != 0) + 3, buf, strlen(buf));
        TextOutA_61C078(render_area_20->DC_38, x_0c + (isDown_204 != 0) + 4, y_10 + (isDown_204 != 0) + 1, buf, strlen(buf));
        TextOutA_61C078(render_area_20->DC_38, x_0c + (isDown_204 != 0) + 4, y_10 + (isDown_204 != 0) + 3, buf, strlen(buf));
        SetTextColor_61C07C(render_area_20->DC_38, 0xffffff);
        TextOutA_61C078(render_area_20->DC_38, x_0c + (isDown_204 != 0) + 3, y_10 + (isDown_204 != 0) + 2, buf, strlen(buf));
        SelectObject_61C06C(render_area_20->DC_38, 0);
        render_area_20->ReleaseDC_45FEA0("tpnl_inv::draw2");
    }
    slot_011();
}
#endif
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
// 0x5A6680 — periodic button update: bail unless both +0x5FC and +0x5FE are
// set, compare the elapsed timestamp against +0x60C, roll the +0x608 counter
// into +0x2F0 (resetting everything once it reaches 20), notify the button
// through slot +0x20 with 2, then store the new timestamp in +0x610.
MATCH_FUNC(0x5A6680)
int TRIBE_Panel_Button::Tick_5A6680()
{
    if (enabled_5fc == 0)
        return 0;
    if (reset_5fe == 0)
        return 0;
    int (__stdcall *now)() = g_61C3C8;
    if ((unsigned int)(now() - last_time_610) <= elapsed_threshold_60c)
        return 0;
    running_total_2f0 = base_frame_600 + tick_count_608;
    tick_count_608++;
    if (tick_count_608 >= 0x14)
    {
        tick_count_608 = 0;
        reset_5fe = 0;
        running_total_2f0 = base_frame_600;
    }
    SetRedraw_20(2);
    last_time_610 = now();
    return 0;
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
// 0x5A6700 — set the count mode; redraw (slot +0x20) on a change.
MATCH_FUNC(0x5A6700)
void TRIBE_Panel_Button::SetCountMode_5A6700(int v)
{
    if (count_mode_2d8 != v) {
        count_mode_2d8 = v;
        SetRedraw_20(1);
    }
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
// 0x5A6720 — set the shown count / total; redraw when the count changes in a
// counting mode, or the total in mode 3.
MATCH_FUNC(0x5A6720)
void TRIBE_Panel_Button::SetCount_5A6720(int count, int total)
{
    if (count_2dc != count) {
        count_2dc = count;
        if (count_mode_2d8)
            SetRedraw_20(1);
    }
    if (total_2e0 != total) {
        total_2e0 = total;
        if (count_mode_2d8 == 3)
            SetRedraw_20(1);
    }
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
MATCH_FUNC(0x5A6780)
void TRIBE_Panel_Button::Set_5A6780()
{
    field_2d4 = 0x0;
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
MATCH_FUNC(0x5A6790)
void TRIBE_Panel_Button::Set_5A6790()
{
    field_2d4 = 0x1;
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
MATCH_FUNC(0x5A67A0)
void TRIBE_Panel_Button::M_5A67A0()
{
    field_61c = 0x1;
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
MATCH_FUNC(0x5A67B0)
void TRIBE_Panel_Button::M_5A67B0(int v)
{
    if (v < 0)
        v = base_frame_600;
    field_620 = v;
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
// 0x5A67D0 — switch the background frame between the +0x600 base and the
// +0x620 dragged frame, tracking the choice in +0x618.
MATCH_FUNC(0x5A67D0)
void TRIBE_Panel_Button::SetDragFrame_5A67D0(int a1)
{
    if (a1)
    {
        field_618 = 1;
        running_total_2f0 = field_620;
    }
    else
    {
        field_618 = 0;
        running_total_2f0 = base_frame_600;
    }
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
// 0x5A6810 — toggle focus (4A1E20 stores +0x78 and notifies +0x3C), then
// re-frame from the stored +0x78 value.
MATCH_FUNC(0x5A6810)
void TRIBE_Panel_Button::ToggleFocus_5A6810(int a1)
{
#ifndef MATCHED_NATIVE
    ((TribePopUpHelp*)this)->SetFocus_4A1E20(a1);
    SetDragFrame_5A67D0(have_focus_78);
#endif
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
MATCH_FUNC(0x5A6830)
void TRIBE_Panel_Button::M_5A6830(int a1)
{
    if (base_frame_600 != a1 || running_total_2f0 != a1)
    {
        base_frame_600 = a1;
        running_total_2f0 = a1;
        need_redraw_38 = 0;
        this->SetRedraw_20(1);
    }
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

#if (!defined(MATCHED_NATIVE))
#define SelectObject_61C06C SelectObject
#endif
#if (!defined(MATCHED_NATIVE))
#define SetBkMode_61C074 SetBkMode
#endif
#if (!defined(MATCHED_NATIVE))
#define TextOutA_61C078 TextOutA
#endif
#if (!defined(MATCHED_NATIVE))
#define SetTextColor_61C07C SetTextColor
#endif
// 0x5A6870 — set the background frame +0x2F0; on change clear +0x38 and
// redraw through slot +0x20.
MATCH_FUNC(0x5A6870)
void TRIBE_Panel_Button::SetFrame_5A6870(int frame)
{
    if (running_total_2f0 != frame)
    {
        running_total_2f0 = frame;
        need_redraw_38 = 0;
        SetRedraw_20(1);
    }
}
#undef SelectObject_61C06C
#undef SetBkMode_61C074
#undef TextOutA_61C078
#undef SetTextColor_61C07C

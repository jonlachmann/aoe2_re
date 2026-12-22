#include "C_pnl_txt.hpp"



extern void (__stdcall *cv_61c06c)(int a1, int a2);
extern int (__stdcall *cv_61C038)(void* a1, int a2);
extern void (__stdcall *cv_61C074)(int a1, int a2);


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4ba100 {
public:
    void Other_4ba100();
};
MATCH_FUNC(0x4BA0E0)
TTextPanel* TTextPanel::D_4BA0E0(int flags)
{
    ((Td4ba100*)this)->Other_4ba100();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4BA100 — pnl_txt destructor: reinstall the 0x623318 vtable, tear down the
// +0xF8 node chain (0x4BD5F0), delete the +0x15C background shape, release the
// +0x194 GDI object (DeleteObject), then the panel-base destructor 0x4A03B0.
// As in 0x4A2C00, the vtable store must be compiler-emitted ahead of the EH
// state store, so under VC6 a local vptr-carrying base (dtor = 0x4A03B0) is used.
extern int (__stdcall *g_61C098)(void* a1);
#include "ui/C_pnl_inp.hpp"
#ifndef MATCHED_NATIVE
class B4BA100 {
public:
    virtual void vslot_00(int a1);
    ~B4BA100();                    // 0x4A03B0
};
class C_pnl_txt_4BA100 : public B4BA100 {
public:
    virtual void vslot_00(int a1);
    ~C_pnl_txt_4BA100();
    char pad_04[0x15c - 4];
    TShape* field_15c;       // +0x15C
    char pad_160[0x194 - 0x160];
    void* field_194;               // +0x194
};
#else
class C_pnl_txt_4BA100 {
public:
    ~C_pnl_txt_4BA100();
    char pad_00[0x15c];
    int field_15c;                 // +0x15C (guest pointer)
    char pad_160[0x194 - 0x160];
    int field_194;                 // +0x194 (guest handle)
};
#endif
MATCH_FUNC(0x4BA100)
C_pnl_txt_4BA100::~C_pnl_txt_4BA100()
{
#ifdef MATCHED_NATIVE
    *(int*)((char*)this + 0) = 0x623318;
#endif
    ((TInputPanel*)this)->ClearLines_4BD5F0();
    if (field_15c != 0)
    {
        delete (TShape*)(long)field_15c;
        field_15c = 0;
    }
    if (field_194 != 0)
    {
        g_61C098((void*)(long)field_194);
        field_194 = 0;
    }
}

// 0x4BB930 — look up the 12-byte app colour record a1 (10 when negative;
// 0x41F6A0) and apply its first word to all four +0x108 colours and the
// other two as the +0x118/+0x11C pair (0x4BB990); zeros when absent.
struct T4BB930Rec {
    int c0, c1, c2;
};
#ifndef MATCHED_NATIVE   // g_game_6645c4 is declared guest-only in this TU
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
MATCH_FUNC(0x4BB930)
void TTextPanel::SetFontId_4BB930(int index)
{
    int v[4];
    T4BB930Rec* r;
    if (index >= 0)
        r = (T4BB930Rec*)g_game_6645c4->Font_41F6A0(index);
    else
        r = (T4BB930Rec*)g_game_6645c4->Font_41F6A0(10);
    int a = 0, b = 0, c = 0;
    if (r)
    {
        a = r->c0;
        b = r->c1;
        c = r->c2;
    }
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
    SetFont_4BB990(v, b, c);
}
#endif

// 0x4BB990 — copy four dwords into +0x108, store the +0x118/+0x11C pair,
// then drive 0x4BBD30 and vtable slot 0x20 with the constant one.
MATCH_FUNC(0x4BB990)
void TTextPanel::SetFont_4BB990(int* a1, int a2, int a3)
{
    int i;
    for (i = 0; i < 4; i++)
        (&font_108)[i] = a1[i];   // +0x108..+0x114
    field_118 = a2;
    lineHeight_11c = a3;
    UpdateScroll_4BBD30(1);
    SetRedraw_20(1);
}

// 0x4BB9E0 — store two arguments then vtable call with constant one.
struct VT4BB9E0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
// S4BB9E0: ui/C_pnl_txt.hpp
MATCH_FUNC(0x4BB9E0)
void S4BB9E0::SetAlign_4BB9E0(int a1, int a2)
{
    this->field_120 = a1;
    this->field_124 = a2;
    ((VT4BB9E0*)*(void**)this)->slot_20(1);
}

// Family at 0x4BBA00: two setters that store adjacent fields +0x128/+0x12c and
// then call virtual slot 0x20 with 1.
// S4BBA00: ui/C_pnl_txt.hpp

MATCH_FUNC(0x4BBA00)
void S4BBA00::M_4BBA00(int v)
{
    field_128 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA20)
void S4BBA00::M_4BBA20(int v)
{
    field_12c = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA40)
void S4BBA00::M_4BBA40(int v)
{
    field_130 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA60)
void S4BBA00::M_4BBA60(int v)
{
    field_134 = v;
    Vat_20(1);
}

// 0x4BBA80 — store two arguments then vtable call with constant one.
struct VT4BBA80 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
MATCH_FUNC(0x4BBA80)
void S4BBA00::SetTextColors_4BBA80(int a1, int a2)
{
    textColor_138 = a1;
    shadowColor_13c = a2;
    ((VT4BBA80*)*(void**)this)->slot_20(1);
}

// 0x4BBAA0 — store two arguments then vtable call with constant one.
struct VT4BBAA0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
MATCH_FUNC(0x4BBAA0)
void TTextPanel::M_4BBAA0(int a1, int a2)
{
    this->field_140 = a1;
    this->field_144 = a2;
    ((VT4BBAA0*)*(void**)this)->slot_20(1);
}

MATCH_FUNC(0x4BBAC0)
void S4BBA00::SetBackground_4BBAC0(int a, unsigned char b)
{
    bgMode_164 = a;
    fillColor_168 = b;
}

// 0x4BC170 — the rows-only draw (called directly from 0x457760): like
// 0x4BC260 without the +0x6C gate, background and 0x4BC560 passes; DC marker
// 0x653860.
MATCH_FUNC(0x4BC170)
void TTextPanel::ForceDraw_4BC170()
{
    int i = 0;
    need_redraw_38 = 0;
    if (render_area_20 == 0)
        return;
    if (visible_70 == 0)
        return;
    BeginDraw_28(i);
    int dc = render_area_20->GetDC_45FE50("pnl_txt::force_draw");
    if (dc != 0)
    {
        cv_61c06c(dc, clip_rgn_8c);
        int saved = cv_61C038((void*)dc, font_108);
        cv_61C074(dc, 1);
        short bx = topLine_100;
        while (bx <= bottomLine_102)
        {
            if ((tab_stop_74 != 0 && have_focus_78 != 0) || mouse_captured_68 != 0)
                DrawRow_114(dc, i, bx, 1);
            else
                DrawRow_114(dc, i, bx, 0);
            bx++;
            i++;
        }
        cv_61C038((void*)dc, saved);
        cv_61c06c(dc, 0);
        render_area_20->ReleaseDC_45FEA0("pnl_txt::force_draw");
    }
    EndDraw_2C();
}

// 0x4BC260 — slot 12 (pnl_txt::draw). Zero the +0x38 result; return when the
// +0x20 surface, +0x70 or +0x6C gates are clear. Otherwise run slot 10 and the
// +0x4BC360 background, take the surface DC (0x653874 marker), and when the DC
// is valid bind it (+0x8C), save the +0x108 mapping, then iterate the
// +0x100..+0x102 index range: when (+0x74 and +0x78) or +0x68 is set, dispatch
// slot 69 (4BC750) with the DC, row counter and 1, otherwise with 0. Restore the
// DC mapping, unbind, release the DC, then run +0x4BC560 and slot 11.
MATCH_FUNC(0x4BC260)
void TTextPanel::draw_4BC260()
{
    int i = 0;
    need_redraw_38 = 0;
    if (render_area_20 == 0)
        return;
    if (visible_70 == 0)
        return;
    if (active_6c == 0)
        return;
    BeginDraw_28(i);
    DrawBackground_4BC360();
    int dc = render_area_20->GetDC_45FE50("pnl_txt::draw");
    if (dc != 0)
    {
        cv_61c06c(dc, clip_rgn_8c);
        int saved = cv_61C038((void*)dc, font_108);
        cv_61C074(dc, 1);
        short bx = topLine_100;
        while (bx <= bottomLine_102)
        {
            if ((tab_stop_74 != 0 && have_focus_78 != 0) || mouse_captured_68 != 0)
                DrawRow_114(dc, i, bx, 1);
            else
                DrawRow_114(dc, i, bx, 0);
            bx++;
            i++;
        }
        cv_61C038((void*)dc, saved);
        cv_61c06c(dc, 0);
        render_area_20->ReleaseDC_45FEA0("pnl_txt::draw");
    }
    DrawBorder_4BC560();
    EndDraw_2C();
}

// 0x4BC360 — draw the panel background. With a +0x15C shape: save the draw
// area clip rect, clip to the panel, tile the shape (+0x160/+0x162 tile size)
// across it, restore the clip. Mode +0x164 == 1 fills with +0x168; modes 2/3
// draw nothing; otherwise the parent draws it (bevel types 2..7 via +0x3C, else
// +0x34 when parent +0x84 is clear).
MATCH_FUNC(0x4BC360)
void TTextPanel::DrawBackground_4BC360()
{
    if (bgShape_15c != 0)
    {
        int c0 = render_area_20->ClipLeft;
        int c1 = render_area_20->ClipTop;
        int c2 = render_area_20->ClipRight;
        int c3 = render_area_20->ClipBottom;
        render_area_20->SetClipBounds_460740(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1);
        if (render_area_20->Lock_45FD90("pnl_txt::draw_background", 1))
        {
            short cols;
            short rows;
            if (bgTileW_160 >= width_14)
                cols = 1;
            else
            {
                cols = width_14 / bgTileW_160;
                if (cols * bgTileW_160 < width_14)
                    cols++;
            }
            if (bgTileH_162 >= height_18)
                rows = 1;
            else
            {
                rows = height_18 / bgTileH_162;
                if (rows * bgTileH_162 < height_18)
                    rows++;
            }
            for (short r = 0; r < rows; r++)
                for (short c = 0; c < cols; c++)
                    bgShape_15c->Draw_51EFF0(render_area_20, x_0c + bgTileW_160 * c, y_10 + bgTileH_162 * r, 0, 0);
            render_area_20->Unlock_45FE10("pnl_txt::draw_background");
        }
        render_area_20->ClipLeft = c0;
        render_area_20->ClipTop = c1;
        render_area_20->ClipRight = c2;
        render_area_20->ClipBottom = c3;
    }
    else if (bgMode_164 == 1)
    {
        if (render_area_20->Lock_45FD90("pnl_txt::draw_background2", 1))
        {
            render_area_20->FillRect_461490(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, fillColor_168);
            render_area_20->Unlock_45FE10("pnl_txt::draw_background2");
        }
    }
    else if (bgMode_164 != 2 && bgMode_164 != 3)
    {
        TPanel* p = parent_40;
        if (p != 0)
        {
            if (bevelType_188 >= 2 && bevelType_188 <= 7)
                p->DrawBackground_3C(clip_rect_24);
            else if (p->just_drawn_84 == 0)
                p->DrawBackground_34(clip_rect_24);
        }
    }
}

// 0x4BC560 — draw the panel border. Bevel type +0x188 (0 = none) picks the
// draw-area primitive: 1 frame (+0x170), 2/5 two-colour, 3/6 four-colour and
// 4/7 six-colour bevels from +0x18C..+0x191 (raised = reversed colour order).
// Unlock runs even when Lock fails.
MATCH_FUNC(0x4BC560)
void TTextPanel::DrawBorder_4BC560()
{
    if (bevelType_188 == 0)
        return;
    if (render_area_20->Lock_45FD90("pnl_txt::draw_border", 1))
    {
        switch (bevelType_188)
        {
        case 1:
            render_area_20->FrameRect_461130(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, frameColor_170);
            render_area_20->Unlock_45FE10("pnl_txt::draw_border");
            return;
        case 2:
            render_area_20->Bevel2_461590(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor5_191, bevelColor0_18c);
            render_area_20->Unlock_45FE10("pnl_txt::draw_border");
            return;
        case 3:
            render_area_20->Bevel4_461640(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor5_191, bevelColor4_190, bevelColor1_18d, bevelColor0_18c);
            render_area_20->Unlock_45FE10("pnl_txt::draw_border");
            return;
        case 4:
            render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor5_191, bevelColor4_190, bevelColor3_18f, bevelColor2_18e, bevelColor1_18d, bevelColor0_18c);
            break;
        case 5:
            render_area_20->Bevel2_461590(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor0_18c, bevelColor5_191);
            render_area_20->Unlock_45FE10("pnl_txt::draw_border");
            return;
        case 6:
            render_area_20->Bevel4_461640(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor0_18c, bevelColor1_18d, bevelColor4_190, bevelColor5_191);
            render_area_20->Unlock_45FE10("pnl_txt::draw_border");
            return;
        case 7:
            render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor0_18c, bevelColor1_18d, bevelColor2_18e, bevelColor3_18f, bevelColor4_190, bevelColor5_191);
            break;
        }
    }
    render_area_20->Unlock_45FE10("pnl_txt::draw_border");
}

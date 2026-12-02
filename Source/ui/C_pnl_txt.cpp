#include "C_pnl_txt.hpp"

// Draw-surface hooks (the TDrawArea methods 0x45FE50/0x45FEA0 are matched in
// Source/gfx/draw_area.cpp but that class has no shared header yet).
class TDrawAreaHooks {
public:
    char pad_00[0x28];
    int clip_28;                  // +0x28..+0x34 clip rect
    int clip_2c;
    int clip_30;
    int clip_34;
    int Lock_45FD90(int unused, int flags);
    void Unlock_45FE10(int unused);
    int GetDC_45FE50(int unused);
    void ReleaseDC_45FEA0(int unused);
    void SetClipBounds_460740(int left, int top, int right, int bottom);
    void FrameRect_461130(int x0, int y0, int x1, int y1, unsigned char color);
    void FillRect_461490(int x0, int y0, int x1, int y1, unsigned char color);
    void Bevel2_461590(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1);
    void Bevel3_461640(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1,
                       unsigned char c2, unsigned char c3);
    void Bevel6_461760(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1,
                       unsigned char c2, unsigned char c3, unsigned char c4, unsigned char c5);
};

class TShapeTxt {
public:
    int Draw_51EFF0(TDrawAreaHooks* area, int x, int y, int frame, int color);
};

class C_pnl_txt_parent {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12();
    virtual void DrawBackground_34(void* rect);     // +0x34
    virtual void s14();
    virtual void DrawBackground_3C(void* rect);     // +0x3C
    char pad_04[0x84 - 4];
    int field_84;                 // +0x84
};

extern void (__stdcall *cv_61c06c)(int a1, int a2);
extern int (__stdcall *cv_61C038)(void* a1, int a2);
extern void (__stdcall *cv_61C074)(int a1, int a2);


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td4ba100 {
public:
    void Other_4ba100();
};
class Sd4BA0E0 {
public:
    Sd4BA0E0* D_4BA0E0(int flags);
};
MATCH_FUNC(0x4BA0E0)
Sd4BA0E0* Sd4BA0E0::D_4BA0E0(int flags)
{
    ((Td4ba100*)this)->Other_4ba100();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x4BC260 — slot 12 (pnl_txt::draw). Zero the +0x38 result; return when the
// +0x20 surface, +0x70 or +0x6C gates are clear. Otherwise run slot 10 and the
// +0x4BC360 background, take the surface DC (0x653874 marker), and when the DC
// is valid bind it (+0x8C), save the +0x108 mapping, then iterate the
// +0x100..+0x102 index range: when (+0x74 and +0x78) or +0x68 is set, dispatch
// slot 69 (4BC750) with the DC, row counter and 1, otherwise with 0. Restore the
// DC mapping, unbind, release the DC, then run +0x4BC560 and slot 11.
MATCH_FUNC(0x4BC260)
void C_pnl_txt::draw_4BC260()
{
    int i = 0;
    field_38 = 0;
    if (field_20 == 0)
        return;
    if (field_70 == 0)
        return;
    if (field_6c == 0)
        return;
    slot_010(i);
    M_4BC360();
    int dc = ((TDrawAreaHooks*)field_20)->GetDC_45FE50(0x653874);
    if (dc != 0)
    {
        cv_61c06c(dc, field_8c);
        int saved = cv_61C038((void*)dc, field_108);
        cv_61C074(dc, 1);
        short bx = field_100;
        while (bx <= field_102)
        {
            if ((field_74 != 0 && field_78 != 0) || field_68 != 0)
                slot_069(dc, i, bx, 1);
            else
                slot_069(dc, i, bx, 0);
            bx++;
            i++;
        }
        cv_61C038((void*)dc, saved);
        cv_61c06c(dc, 0);
        ((TDrawAreaHooks*)field_20)->ReleaseDC_45FEA0(0x653874);
    }
    M_4BC560();
    slot_011();
}

// 0x4BC360 — draw the panel background. With a +0x15C shape: save the draw
// area clip rect, clip to the panel, tile the shape (+0x160/+0x162 tile size)
// across it, restore the clip. Mode +0x164 == 1 fills with +0x168; modes 2/3
// draw nothing; otherwise the parent draws it (bevel types 2..7 via +0x3C, else
// +0x34 when parent +0x84 is clear).
MATCH_FUNC(0x4BC360)
void C_pnl_txt::M_4BC360()
{
    if (field_15c != 0)
    {
        int c0 = field_20->clip_28;
        int c1 = field_20->clip_2c;
        int c2 = field_20->clip_30;
        int c3 = field_20->clip_34;
        field_20->SetClipBounds_460740(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1);
        if (field_20->Lock_45FD90(0x6538a0, 1))
        {
            short cols;
            short rows;
            if (field_160 >= field_14)
                cols = 1;
            else
            {
                cols = field_14 / field_160;
                if (cols * field_160 < field_14)
                    cols++;
            }
            if (field_162 >= field_18)
                rows = 1;
            else
            {
                rows = field_18 / field_162;
                if (rows * field_162 < field_18)
                    rows++;
            }
            for (short r = 0; r < rows; r++)
                for (short c = 0; c < cols; c++)
                    field_15c->Draw_51EFF0(field_20, field_0c + field_160 * c, field_10 + field_162 * r, 0, 0);
            field_20->Unlock_45FE10(0x6538a0);
        }
        field_20->clip_28 = c0;
        field_20->clip_2c = c1;
        field_20->clip_30 = c2;
        field_20->clip_34 = c3;
    }
    else if (field_164 == 1)
    {
        if (field_20->Lock_45FD90(0x653884, 1))
        {
            field_20->FillRect_461490(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_168);
            field_20->Unlock_45FE10(0x653884);
        }
    }
    else if (field_164 != 2 && field_164 != 3)
    {
        C_pnl_txt_parent* p = field_40;
        if (p != 0)
        {
            if (field_188 >= 2 && field_188 <= 7)
                p->DrawBackground_3C(field_24);
            else if (p->field_84 == 0)
                p->DrawBackground_34(field_24);
        }
    }
}

// 0x4BC560 — draw the panel border. Bevel type +0x188 (0 = none) picks the
// draw-area primitive: 1 frame (+0x170), 2/5 two-colour, 3/6 four-colour and
// 4/7 six-colour bevels from +0x18C..+0x191 (raised = reversed colour order).
// Unlock runs even when Lock fails.
MATCH_FUNC(0x4BC560)
void C_pnl_txt::M_4BC560()
{
    if (field_188 == 0)
        return;
    if (field_20->Lock_45FD90(0x6538bc, 1))
    {
        switch (field_188)
        {
        case 1:
            field_20->FrameRect_461130(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_170);
            field_20->Unlock_45FE10(0x6538bc);
            return;
        case 2:
            field_20->Bevel2_461590(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_191, field_18c);
            field_20->Unlock_45FE10(0x6538bc);
            return;
        case 3:
            field_20->Bevel3_461640(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_191, field_190, field_18d, field_18c);
            field_20->Unlock_45FE10(0x6538bc);
            return;
        case 4:
            field_20->Bevel6_461760(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_191, field_190, field_18f, field_18e, field_18d, field_18c);
            break;
        case 5:
            field_20->Bevel2_461590(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_18c, field_191);
            field_20->Unlock_45FE10(0x6538bc);
            return;
        case 6:
            field_20->Bevel3_461640(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_18c, field_18d, field_190, field_191);
            field_20->Unlock_45FE10(0x6538bc);
            return;
        case 7:
            field_20->Bevel6_461760(field_0c, field_10, field_0c + field_14 - 1, field_10 + field_18 - 1, field_18c, field_18d, field_18e, field_18f, field_190, field_191);
            break;
        }
    }
    field_20->Unlock_45FE10(0x6538bc);
}

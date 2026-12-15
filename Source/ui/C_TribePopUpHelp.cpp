#include "C_TribePopUpHelp.hpp"
#include "matched_mem.h"
#include "ui/C_pnl_txt.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern int (__stdcall *g_61C2A0)(int a1);

MATCH_FUNC(0x407C20)
int C_TribePopUpHelp::M_407C20(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    return 0;
}

MATCH_FUNC(0x407C40)
int C_TribePopUpHelp::M_407C40(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    return 0;
}

// 0x4A0C10 — release the +0x20 subtree's +0x38 buffer through its +0x8C size,
// append the +0x24 node, then optionally replay it with the +0xF3 byte.
extern void (__stdcall *g_61c06c)(int a1, int a2);
class T4A0C20 {
public:
    void M_460660(void* a1);
    void M_460180(void* a1, int a2);
};
#include "ui/S4A0C10.hpp"   // S4A0C10 / T4A0C10

extern void __cdecl sub_5F90B0(void* p);
class Td45a5e0 {
public:
    void Other_45a5e0();
};
MATCH_FUNC(0x45A5C0)
C_TribePopUpHelp* C_TribePopUpHelp::D_45A5C0(int flags)
{
    ((Td45a5e0*)this)->Other_45a5e0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45A510)
C_TribePopUpHelp* C_TribePopUpHelp::Init_45A510()
{
    ((C_vt621F6C*)this)->Hook_4A0270();
    field_180 = 0xc;
    field_f8 = 0;
    field_fc = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    field_160[0] = 0;
    field_160[1] = 0;
    field_160[2] = 0;
    field_160[3] = 0;
    field_160[4] = 0;
    field_160[5] = 0;
    width_184 = 0;
    txt_188 = 0;
    style_18c = 0;
    field_196 = 0;
    border_198 = 3;
    *(void**)this = (void*)0x620274;
    for (int i = 0; i < 4; i++) {
        spot_100[i].a = -1;
        spot_100[i].b = 0;
        spot_100[i].c = 0;
        spot_100[i].d = -1;
        spot_100[i].e = -1;
    }
    return this;
}
#endif

#ifndef MATCHED_NATIVE
// 0x45A510 — init: panel base 0x4A0270, clear the help state, border style 3
// and the four (-1, 0, 0, -1, -1) hot-spot records at +0x100.
// 0x45A5E0 — destructor body: drop the text panel (0x4A2120), clear the
// layout fields, then the panel base dtor 0x4A03B0.
// local view kept: an EH dtor needs a real base class with the 0x4A03B0 dtor.
class B45A5E0_4A03B0 {
public:
    virtual void vslot_00();
    ~B45A5E0_4A03B0();            // 0x4A03B0
    void Destroy_4A2120(void* slot);
    char pad_04[0x150 - 4];
};
class C_TribePopUpHelp_45A5E0 : public B45A5E0_4A03B0 {
public:
    int f_150, f_154, f_158, f_15c;
    char pad_160[0x178 - 0x160];
    int f_178, f_17c, f_180, f_184;
    void* txt_188;
    virtual void vslot_00();
    ~C_TribePopUpHelp_45A5E0();
};
MATCH_FUNC(0x45A5E0)
C_TribePopUpHelp_45A5E0::~C_TribePopUpHelp_45A5E0()
{
    Destroy_4A2120(&txt_188);
    f_150 = 0;
    f_154 = 0;
    f_158 = 0;
    f_15c = 0;
    f_180 = 0xc;
    f_178 = 0;
    f_17c = 0;
}
#endif

// 0x45AB50 — slot +0x1C: lay out the panel, then place the text panel
// inside the border (x = border + 25, y = border + 10, or 0 when too small).
// WIP: register roles only (orig border in eax, y base in ebx kept for the
// final lea; ours edx/eax). ralog: yb (prio 46) is coloured before y (prio 28)
// and takes eax; the original needs y first (edx) so yb lands in ebx. Tried
// 9 local/expression forms and permute.py --climb 10: no change.
// W5-02: h-(b+10)*2 / 2*(..) / -yb-yb CSE forms, th local, h -= yb*2, a lim
// local, compare on yb: same 22-line miss (orig `lea esi,[ebx+ebx]` keeps yb).
#ifndef MATCHED_NATIVE
WIP_FUNC(0x45AB50)
void C_TribePopUpHelp::SetRect_45AB50(int a1, int a2, int w, int h)
{
    ((C_vt621F6C*)this)->M_4A0890(a1, a2, w, h);
    field_f8 = 0;
    if (txt_188)
    {
        int b = border_198;
        int x = b + 0x19;
        if (x > w - b - 0x19)
            x = 0;
        int tw = width_184;
        int yb = b + 10;
        int y = yb;
        if (y > h - b - 10)
            y = 0;
        ((C_vt621F6C*)txt_188)->slot_07(x, y, tw, h - (yb + yb));
    }
}
#endif

// 0x45ABD0 — lay out up to four help icons (rows of 64 px cells) above the
// text, store them as hot spots, then place the text panel; no icons ->
// plain slot +0x1C layout.
#ifndef MATCHED_NATIVE
// WIP: register roles. Original: this esi, w ebx, per ebp, cx edi, rows in
// ecx/[esp+0x10] (not enregistered), top in the dead y slot; ours gives rows
// ebp and cx ecx. Spot anchors (&spot.c / icons->c) and the frame match.
// Tried n local, if(count>0) around the loop, store orders; permute.py
// --climb 8: 178 -> 169 (cnt++/col moves only).
WIP_FUNC(0x45ABD0)
void C_TribePopUpHelp::SetIcons_45ABD0(int x, int y, int w, int h, HelpIcons_45ABD0* icons)
{
    field_f8 = 0;
    if (icons && icons->count > 0)
    {
        ((C_vt621F6C*)this)->slot_06(0, x, y, 0, 0, w, w, h, h, 0, 0, 0, 0);
        int cx = border_198 + 0x1e;
        int per = (w - cx * 2) / 64;
        int rows = icons->count / per;
        if (rows <= 0)
            rows = 1;
        else if (icons->count % per > 0)
            rows++;
        int cnt = 0;
        int i = 0;
        int top = h - rows * 0x44 - border_198 + y;
        int col = 1;
        for (; i < icons->count; i++)
        {
            if (i >= 4)
                break;
            spot_100[i].a = icons->a[i];
            spot_100[i].c = icons->c[i];
            spot_100[i].b = icons->b[i];
            spot_100[i].d = x + cx;
            spot_100[i].e = top;
            cnt++;
            if (++col > per)
            {
                cx = border_198 + 0x1e;
                top += 0x44;
            }
            else
                cx += 0x5e;
        }
        field_fc = cnt;
        field_f8 = 1;
        int tx = border_198 + 0x19;
        if (tx > w - border_198 - 0x19)
            tx = 0;
        int ty = border_198 + 10;
        int th = h - rows * 40 - border_198;
        if (th < ty)
            th = h;
        ((C_vt621F6C*)txt_188)->M_4A0890(tx, ty, width_184, th);
        return;
    }
    field_fc = 0;
    ((C_vt621F6C*)this)->slot_07(x, y, w, h);
}
#endif

// 0x45ADD0 / 0x45AF70 — border style (and colours): styles 1/2/5 draw a
// 1-pixel border, 3/6 two pixels, 4/7 three; anything else none.
MATCH_FUNC(0x45ADD0)
void C_TribePopUpHelp::SetStyle_45ADD0(int style, unsigned char c0, unsigned char c1, unsigned char c2,
                                       unsigned char c3, unsigned char c4, unsigned char c5)
{
    style_18c = style;
    col_190[0] = c0;
    col_190[1] = c1;
    col_190[2] = c2;
    col_190[3] = c3;
    col_190[4] = c4;
    col_190[5] = c5;
    switch (style)
    {
    case 1:
    case 2:
    case 5:
        border_198 = 1;
        return;
    case 3:
    case 6:
        border_198 = 2;
        return;
    case 4:
    case 7:
        border_198 = 3;
        return;
    default:
        border_198 = 0;
        return;
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45AF20)
int C_TribePopUpHelp::Lines_45AF20()
{
    int r = 0;
    if (txt_188)
        r = txt_188->M_4BCE40();
    return r;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45AF40)
void C_TribePopUpHelp::SetColor_45AF40(int color, int shadow)
{
    if (txt_188)
        txt_188->M_4BBA80(color, shadow);
}
#endif

MATCH_FUNC(0x45AF70)
void C_TribePopUpHelp::SetStyle_45AF70(int style)
{
    style_18c = style;
    switch (style)
    {
    case 1:
    case 2:
    case 5:
        border_198 = 1;
        return;
    case 3:
    case 6:
        border_198 = 2;
        return;
    case 4:
    case 7:
        border_198 = 3;
        return;
    default:
        border_198 = 0;
        return;
    }
}

MATCH_FUNC(0x4A0C10)
void S4A0C10::M_4A0C10(int a1)
{
    int* p = (int*)field_20;
    int v = *(int*)((char*)p + 0x38);
    if (v)
        g_61c06c(v, field_8c);
    ((T4A0C20*)field_20)->M_460660(node_24);
    if (a1)
        ((T4A0C20*)field_20)->M_460180(node_24, field_f3);
}

MATCH_FUNC(0x4A1E20)
void C_TribePopUpHelp::M_4A1E20(int v)
{
    if (v == field_78)
        return;
    field_78 = v;
    slot_08(1);
    if (field_3c) {
        T4A1E20Sub* sub = field_3c;
        sub->Vat_d0(field_78);
    }
}

// 0x4A1440 — reject when any of the +0x20/+0x70/+0x6C gates, the 0x6645C4 +0x30
// gate or the +0x20 object's +0x04 word is missing; then when +0x38 is set,
// walk the +0x58 chain dispatching slot +0x20, invoke the +0x40 object's
// +0x24 three-argument slot when its +0x7C gate is set, call own slot +0x30,
// clear +0x38 and mark +0x84 = 1; finally walk the chain again dispatching
// slot +0x54 and clear +0x84. Returns 0.
MATCH_FUNC(0x4A1440)
int C_TribePopUpHelp::M_4A1440()
{
    if (field_20 == 0 || field_70 == 0 || field_6c == 0)
        return 0;
    if (*(int*)(((char*)ADDR(g_6645c4)) + 0x30) == 0)
        return 0;
    if (g_61C2A0(((T4A1440Field20*)field_20)->field_4) != 0)
        return 0;
    if (field_38 != 0)
    {
        for (T4A1440Node* n = field_58; n; n = n->field_8)
            ((T4A1440Obj*)n->obj_0)->Vt_08(field_38);
        if (field_40 != 0 && ((T4A1440Field40*)field_40)->field_7c != 0)
            ((T4A1440Field40*)field_40)->Vt_09((int)this, (int)this, field_38);
        this->slot_12();
        field_38 = 0;
        field_84 = 1;
    }
    for (T4A1440Node* n = field_58; n; n = n->field_8)
        ((T4A1440Obj*)n->obj_0)->Vt_21();
    field_84 = 0;
    return 0;
}

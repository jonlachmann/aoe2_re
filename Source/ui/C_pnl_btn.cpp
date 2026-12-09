#include "C_pnl_btn.hpp"
#include "C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_47DA00.hpp"

extern void (__stdcall *g_61C2F4)(int a1, int a2, int a3, int a4);
extern short (__stdcall *g_61C2C0)(int a1);
extern void __cdecl sub_5F90B0(void* p);
#include "ui/T4A03B0.hpp"


class S4AF930 {
public:
    char pad_00[0x2b8];
    void Set_4AF930(int a, unsigned char b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f,
                    unsigned char g);
};
class S4AF9F0 {
public:
    char pad_00[0x202];
    int Get_4AF9F0();
};

class S4AFA00 {
public:
    char pad_00[0x202];
    int Get_4AFA00();
};

class S4AFA10 {
public:
    char pad_00[0x202];
    int Get_4AFA10();
};

class Td4af270 {
public:
    void Other_4af270();
};
class Sd4AF250 {
public:
    Sd4AF250* D_4AF250(int flags);
};

class Td4b2c40 {
public:
    void Other_4b2c40();
};
class Sd4B2C20 {
public:
    Sd4B2C20* D_4B2C20(int flags);
};
MATCH_FUNC(0x4AF250)
Sd4AF250* Sd4AF250::D_4AF250(int flags)
{
    ((Td4af270*)this)->Other_4af270();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4AF930)
void S4AF930::Set_4AF930(int a, unsigned char b, unsigned char c,
                          unsigned char d, unsigned char e, unsigned char f,
                          unsigned char g)
{
    *(int*)((char*)this + 0x2b8) = a;
    *(unsigned char*)((char*)this + 0x2bc) = b;
    *(unsigned char*)((char*)this + 0x2bd) = c;
    *(unsigned char*)((char*)this + 0x2be) = d;
    *(unsigned char*)((char*)this + 0x2bf) = e;
    *(unsigned char*)((char*)this + 0x2c0) = f;
    *(unsigned char*)((char*)this + 0x2c1) = g;
}

MATCH_FUNC(0x4AF9F0)
int S4AF9F0::Get_4AF9F0()
{
    return *(short*)((char*)this + 0x202);
}
MATCH_FUNC(0x4AFA00)
int S4AFA00::Get_4AFA00()
{
    int index = *(short*)((char*)this + 0x202);
    return *(int*)((char*)this + 0xf8 + index * 4);
}
MATCH_FUNC(0x4AFA10)
int S4AFA10::Get_4AFA10()
{
    int index = *(short*)((char*)this + 0x202);
    return *(int*)((char*)this + 0x11c + index * 4);
}
MATCH_FUNC(0x4B2C20)
Sd4B2C20* Sd4B2C20::D_4B2C20(int flags)
{
    ((Td4b2c40*)this)->Other_4b2c40();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4AF270 — release the 9 per-state text-line 1 and 2 pointers at +0x1A4/
// +0x1C8, then the +0x208 owned block, reinstalling the 0x6224E4 vtable and
// forwarding to the 0x4A03B0 base destructor.
MATCH_FUNC(0x4AF270)
void C_pnl_btn::M_4AF270()
{
    *(int*)this = 0x6224E4;
    for (int i = 0; i < 9; i++)
    {
        if (field_1a4[i] != 0)
        {
            sub_5F90B0(field_1a4[i]);
            field_1a4[i] = 0;
        }
        if (field_1c8[i] != 0)
        {
            sub_5F90B0(field_1c8[i]);
            field_1c8[i] = 0;
        }
    }
    if (field_208 != 0)
    {
        sub_5F90B0(field_208);
        field_208 = 0;
    }
    ((T4A03B0*)this)->Other_4A03B0();
}

MATCH_FUNC(0x4A0750)
void C_vt621F6C::slot02_4A0750(TPanelRect r)
{
    this->slot_03(r.left, r.top, r.right - r.left + 1, r.bottom - r.top + 1);
}

// C_pnl_btn_4AF0E0 — the pnl_btn constructor at 0x4AF0E0. Derives from the
// 0x621F6C base object (base ctor 0x4A0270), extends the layout from +0xF8 to
// +0x2D4, installs the pnl_btn vtable 0x6224E4 at +0 and sets +0xF2 = 3. The
// class carries the ctor address in its name so the ctor symbol is comparable.
class C_pnl_btn_4AF0E0 : public C_vt621F6C_4A0270 {
public:
    int field_f8[9];              // +0xF8
    int field_11c[9];             // +0x11C
    int field_140;                // +0x140
    int field_144;                // +0x144
    int field_148;                // +0x148 state
    int field_14c;                // +0x14C display mode
    int field_150;                // +0x150
    int field_154;                // +0x154
    void* field_158[9];           // +0x158 per-state shapes
    short field_17c[9];           // +0x17C per-state shape frame
    short pad_18e;
    int field_190;                // +0x190
    int field_194;                // +0x194
    int field_198;                // +0x198
    int field_19c;                // +0x19C
    int field_1a0;                // +0x1A0
    char* field_1a4[9];           // +0x1A4 per-state text line 1
    char* field_1c8[9];           // +0x1C8 per-state text line 2
    int field_1ec;                // +0x1EC
    int field_1f0;                // +0x1F0
    int field_1f4;                // +0x1F4
    int field_1f8;                // +0x1F8
    int field_1fc;                // +0x1FC
    short field_200;              // +0x200
    short field_202;              // +0x202
    int field_204;                // +0x204
    int field_208;                // +0x208
    short field_20c;              // +0x20C
    short pad_20e;
    int field_210;                // +0x210
    int field_214[9];             // +0x214 text colour
    int field_238[9];             // +0x238 shadow colour
    int field_25c[9];             // +0x25C highlight text colour
    int field_280[9];             // +0x280 highlight shadow colour
    int field_2a4;                // +0x2A4
    int field_2a8;                // +0x2A8
    int field_2ac;                // +0x2AC
    int field_2b0;                // +0x2B0
    int field_2b4;                // +0x2B4
    int field_2b8;                // +0x2B8 bevel style
    unsigned char field_2bc[6];   // +0x2BC bevel colours
    short pad_2c2;
    int field_2c4;                // +0x2C4
    int field_2c8;                // +0x2C8
    int field_2cc;                // +0x2CC
    unsigned char field_2d0;      // +0x2D0

    C_pnl_btn_4AF0E0();
};

// Scalars in declaration order (VC6's scheduler sinks the zero stores below
// the non-zero ones), the vtable word, +0xF2, then the nine per-state slots.
MATCH_FUNC(0x4AF0E0)
C_pnl_btn_4AF0E0::C_pnl_btn_4AF0E0()
{
    field_140 = 0;
    field_144 = 0;
    field_148 = 1;
    field_14c = 1;
    field_150 = 1;
    field_154 = 0;
    field_190 = 1;
    field_194 = 0;
    field_198 = 0;
    field_19c = 1;
    field_1a0 = 0;
    field_1ec = -1;
    field_1f0 = -1;
    field_1f4 = 0;
    field_1f8 = 0;
    field_1fc = 0;
    field_200 = 1;
    field_202 = 0;
    field_204 = 0;
    field_208 = 0;
    field_20c = 0;
    field_210 = 0;
    field_2a8 = 0;
    field_2ac = 0;
    field_2b0 = 0;
    field_2b4 = 0;
    field_2b8 = 1;
    field_2bc[0] = 0;
    field_2bc[1] = 0;
    field_2bc[2] = 0;
    field_2bc[3] = 0;
    field_2bc[4] = 0;
    field_2bc[5] = 0;
    field_2c4 = 0;
    field_2c8 = 0;
    field_2cc = -1;
    field_2d0 = 0;
    field_00 = 0x6224e4;
    field_f2 = 3;
    for (int i = 0; i < 9; i++) {
        field_f8[i] = 0;
        field_11c[i] = 0;
        field_158[i] = 0;
        field_17c[i] = -1;
        field_1a4[i] = 0;
        field_1c8[i] = 0;
        field_214[i] = 0xffffff;
        field_238[i] = 0;
        field_25c[i] = 0xffff;
        field_280[i] = 0;
    }
    field_2a4 = 2;
}

// C_pnl_btn_4B2C00 — the 0x622838-vtable button constructor at 0x4B2C00. It
// runs the 0x4AF0E0 pnl_btn ctor, installs the derived vtable and stores its
// argument at the extra +0x2D4 slot. The class carries the ctor address so
// the VC6 constructor symbol is byte-comparable.
class C_pnl_btn_4B2C00 : public C_pnl_btn_4AF0E0 {
public:
    int field_2d4;                // +0x2D4
    C_pnl_btn_4B2C00(int a1);
};
MATCH_FUNC(0x4B2C00)
C_pnl_btn_4B2C00::C_pnl_btn_4B2C00(int a1)
{
    int v = a1;
    field_00 = 0x622838;
    field_2d4 = v;
}

// 0x4B2C50 — mouse move of the 0x622838 button (the scrollbar arrow): while
// held (+0x68), dragging onto the +0x2D4 owner's +0x100 panel releases this
// button and presses that panel; onto the +0x104 panel, it presses the +0x100
// panel at its right edge. Otherwise the base mouse-move 0x4A1830.
class C_pnl_btn_4B2C50Owner {
public:
    char pad_00[0x100];
    C_vt621F6C* field_100;        // +0x100
    C_vt621F6C* field_104;        // +0x104
};
class C_pnl_btn_4B2C50 : public C_pnl_btn {
public:
    C_pnl_btn_4B2C50Owner* field_2d4; // +0x2D4
    int M_4B2C50(int x, int y, int ctrl, int shift);
};
MATCH_FUNC(0x4B2C50)
int C_pnl_btn_4B2C50::M_4B2C50(int x, int y, int ctrl, int shift)
{
    if (field_68 != 0)
    {
        if (field_2d4->field_100->slot_51(x, y))
        {
            slot_30(1, x, y, ctrl, shift);
            return field_2d4->field_100->slot_28(1, x, y, ctrl, shift);
        }
        if (field_2d4->field_104->slot_51(x, y))
        {
            slot_30(1, x, y, ctrl, shift);
            x = field_2d4->field_100->M_5C07A0();
            x = x + ((C_cluster_47DA00*)field_2d4->field_100)->Get_47DA00() - 1;
            return field_2d4->field_100->slot_28(1, x, y, ctrl, shift);
        }
    }
    return MouseMove_4A1830(x, y, ctrl, shift);
}

MATCH_FUNC(0x4AF9D0)
void C_pnl_btn::slot03_4AF9D0(int a, int b, int c, int d)
{
    this->M_4A0630(a, b, c, d);
}

// 0x4AF2E0 — ten-argument initialiser: dispatch the seven-argument base setup
// 0x4A0460, store the +0x150/+0x14C pair from a9/a7, run 0x4AF860 with a8, and
// fill nine entries through 0x4AF4B0 with a10 and zero.
#include "ui/C_pnl_btn_views.hpp"   // S4AF4B0 / S4AF3E0 / S4AF3A0 / S4AF2E0 / S4AF7D0

MATCH_FUNC(0x4AF2E0)
int S4AF2E0::M_4AF2E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                      int a8, int a9, int a10)
{
    M_4A0460(a1, a2, a3, a4, a5, a6, 0);
    field_14c = a7;
    field_150 = a9;
    M_4AF860(a8);
    for (int i = 0; i < 9; i++)
        M_4AF4B0(i, a10, 0);
    return 1;
}

MATCH_FUNC(0x4AF350)
void C_pnl_btn::SetInt_4AF350(int v)
{
    field_2b8 = v;
}

// sub_4AF7D0 (VA 0x4AF7D0) - member: stores three args at +0x1f4/+0x1f44/+0x1f48 then calls
// virtual slot 0x20 with 1.

MATCH_FUNC(0x4AF7D0)
void S4AF7D0::M_4AF7D0(int a, int b, int c)
{
    f0 = a;
    f1 = b;
    f2 = c;
    Vat_20(1);
}

// 0x4AF800/0x4AF830 — bounded two-table setters on the +0x20 refresh slot.
class S4AF830 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_20(int v);

    char pad_04[0x214 - 4];
    int array_214[9];             // +0x214
    int array_238[9];             // +0x238
    int array_25c[9];             // +0x25C
    int array_280[9];             // +0x280

    void Set_4AF800(int index, int a, int b);
    void Set_4AF830(int index, int a, int b);
};
MATCH_FUNC(0x4AF800)
void S4AF830::Set_4AF800(int index, int a, int b)
{
    if (index < 0 || index > 8)
        return;
    array_214[index] = a;
    array_238[index] = b;
    Vt_20(1);
}

MATCH_FUNC(0x4AF830)
void S4AF830::Set_4AF830(int index, int a, int b)
{
    if (index < 0 || index > 8)
        return;
    array_25c[index] = a;
    array_280[index] = b;
    Vt_20(1);
}

MATCH_FUNC(0x4AF860)
void C_pnl_btn::SetInt_4AF860(int v)
{
    field_154 = v;
}

MATCH_FUNC(0x4AF8D0)
void C_pnl_btn::M_4AF8D0(short v)
{
    field_202 = v;
    slot_08(1);
}

// 0x4AF8F0 — find the per-state notification id in the +0xF8 table (up to
// the +0x200 state count), select its index into +0x202 and redraw; 0 when
// no entry matches.
MATCH_FUNC(0x4AF8F0)
int C_pnl_btn::M_4AF8F0(int v)
{
    int i;
    int count = field_200;
    for (i = 0; i < count; i++)
    {
        if (field_f8[i] == v)
        {
            field_202 = i;
            return slot_08(1);
        }
    }
    return i;
}

// 0x4AFA60 — read the per-state text colour (+0x214) and shadow colour
// (+0x238); index -1 means the selected +0x202 state.
MATCH_FUNC(0x4AFA60)
void C_pnl_btn::GetColors_4AFA60(short index, int* color, int* shadow)
{
    if (index == -1)
        index = field_202;
    *color = field_214[index];
    *shadow = field_238[index];
}

// 0x4AFA20 — report the two per-state text lines and return whether line 1
// is present; index -1 means the selected +0x202 state.
MATCH_FUNC(0x4AFA20)
int C_pnl_btn::GetText_4AFA20(short index, char** line1, char** line2)
{
    if (index == -1)
        index = field_202;
    *line1 = field_1a4[index];
    *line2 = field_1c8[index];
    return *line1 != 0;
}

// 0x4AF980 — set the +0x2C8 disabled flag. On a change redraw (slot +0x20);
// disabling cancels any press (0x4B0E30) and clears +0x80 (accepts input),
// enabling sets +0x80 back to 1.
MATCH_FUNC(0x4AF980)
void C_pnl_btn::M_4AF980(int disabled)
{
    if (field_2c8 == disabled)
        return;
    field_2c8 = disabled;
    slot_08(1);
    if (field_2c8) {
        M_4B0E30();
        *(int*)((char*)this + 0x80) = 0;
    } else {
        *(int*)((char*)this + 0x80) = 1;
    }
}

// Callees of pnl_btn::draw. The draw-area methods are matched in
// Source/gfx/draw_area.cpp (Lock/Unlock/FrameRect/HLine/VLine) and
// Source/ui/C_pnl_txt.cpp (GetDC/ReleaseDC); the bevel colours are pushed as
// bytes, so the colour parameters here are unsigned char.



extern void (__stdcall *cv_61c06c)(int a1, int a2);
extern int (__stdcall *cv_61C038)(void* a1, int a2);
extern void (__stdcall *cv_61C074)(int a1, int a2);
extern void (__stdcall *cv_61C07C)(int a1, int a2);
extern void (__stdcall *cv_61C078)(int hdc, int x, int y, char* text, int len);
extern void (__stdcall *cv_61C080)(int hdc, char* text, int len, int* size);

// 0x4AF620 — replace the two per-state text-line pointers for one index:
// release the old +0x1A4/+0x1C8 entries, allocate and copy each non-empty new
// string through 0x5F8FF0(count,1), then redraw through slot 8.
extern void* __cdecl sub_5F8FF0(int a1, int a2);
#include <string.h>
#pragma intrinsic(strlen)
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4AF620)
void C_pnl_btn::M_4AF620(short index, char* a2, char* a3)
{
    if (field_1a4[index] != 0)
    {
        sub_5F90B0(field_1a4[index]);
        field_1a4[index] = 0;
    }
    if (field_1c8[index] != 0)
    {
        sub_5F90B0(field_1c8[index]);
        field_1c8[index] = 0;
    }
    if (a2 != 0 && *a2 != 0)
    {
        int len = strlen(a2) + 1;
        char* p = (char*)sub_5F8FF0(len, 1);
        field_1a4[index] = p;
        if (p != 0)
        {
            strcpy(p, a2);
            if (a3 != 0 && *a3 != 0)
            {
                int len2 = strlen(a3) + 1;
                char* p2 = (char*)sub_5F8FF0(len2, 1);
                field_1c8[index] = p2;
                if (p2 != 0)
                    strcpy(p2, a3);
            }
        }
    }
    slot_08(1);
}
#pragma function(strcpy)
#pragma function(strlen)

// 0x4AF760 — build two 0x100-byte strings through 0x4A2140 for a2/a3, then hand
// them with a1 to 0x4AF620.
class T4A2140Call {
public:
    void M_4A2140(int a1, char* a2, int a3);
};
MATCH_FUNC(0x4AF760)
void C_pnl_btn::M_4AF760(int a1, int a2, int a3)
{
    char bufA[0x100];
    char bufB[0x100];
    ((T4A2140Call*)this)->M_4A2140(a2, bufA, 0x100);
    ((T4A2140Call*)this)->M_4A2140(a3, bufB, 0x100);
    M_4AF620((short)a1, bufA, bufB);
}

// 0x4AFAA0 — redraw with the parent temporarily cleared: save +0x40, clear it,
// set the +0x38 redraw state to 1, call the vtable draw slot (+0x30), restore
// +0x40.
MATCH_FUNC(0x4AFAA0)
void C_pnl_btn::M_4AFAA0()
{
    C_vt621F6C* saved = field_40;
    field_40 = 0;
    field_38 = 1;
    slot_12();
    field_40 = saved;
}

// 0x4AFAC0 — pnl_btn::draw (slot 12). Clear +0x38 and return when the +0x20
// draw area, +0x70/+0x6C gates are clear or mode +0x14C is 1. Otherwise draw
// the background (mode 5: fill +0x24 with +0xF3; else ask the parent), run
// slot 10, blit the per-state shape (modes 2,4,6,7,8,9,10), draw the one/two
// text lines with optional shadow (modes 3,4,5,10), then the bevel (modes
// 3,4,5,6,9,10; sunken when exactly one of +0x1A0/+0x204 is set) and slot 11.
// WIP (2208/2209 bytes, ~280 diff lines, all register allocation): the split
// early-out (two `field_38 = 0` exits) is what makes VC6 keep 0 in ebp.
// Remaining: (1) the original keeps that zero in ebp through the line-1 text
// null checks; ours hands ebp to cx, so cx is held in a register instead of being
// reloaded from [esp+0x1C]. (2) For line 2 the original keeps x/y in edi/ebp and
// text in [esp+0x10]; ours puts text2 in ebp, which also changes how the colour
// arms tail-merge. (3) The not-sunken case-1 VLine/HLine load f14/f18 before
// f0c/f10 (operand order). Batch 12: `cx = f1ec; if (cx == -1) cx = f14/2`
// instead of the ternaries is worse (292 vs 282 diff lines).
WIP_FUNC(0x4AFAC0)
void C_pnl_btn::draw_4AFAC0()
{
    int len;
    char* text;
    int cy;
    int cx;
    int x1;
    int x0;
    int y1;
    int y0;
    int oldFont;
    char* text2;
    int len2;
    int size[2];

    if (field_20 == 0 || field_70 == 0)
    {
        field_38 = 0;
        return;
    }
    if (field_6c == 0 || field_14c == 1)
    {
        field_38 = 0;
        return;
    }
    if (field_14c == 5)
        field_20->Fill_460180(field_24, field_f3);
    else if (field_14c != 7 && field_40 != 0)
    {
        if (field_2b8 >= 2 && field_2b8 <= 4)
            field_40->DrawBackground_3C(field_24);
        else if (field_40->field_84 == 0)
            field_40->DrawBackground_34(field_24);
    }
    slot_10(0);

    if (field_14c == 2 || field_14c == 7 || field_14c == 4 || field_14c == 6 ||
        field_14c == 9 || field_14c == 8 || field_14c == 10)
    {
        if (field_20->Lock_45FD90(0x6536e8, 1))
        {
            if (field_158[field_202] != 0)
            {
                if (field_190 != 0)
                {
                    field_158[field_202]->M_51EB90(&x0, &y0, &x1, &y1, field_17c[field_202]);
                    field_194 = (short)(field_14 / 2 - (x1 - x0 + 1) / 2 - x0);
                    field_198 = (short)(field_18 / 2 - (y1 - y0 + 1) / 2 - y0);
                }
                int x = field_194 + field_0c;
                int y = field_198 + field_10;
                if (field_14c != 7 &&
                    ((field_1a0 == 0 && field_204 != 0) || (field_1a0 != 0 && field_204 == 0)))
                {
                    x++;
                    y--;
                }
                if (((field_1a0 == 0 && field_204 != 0) || (field_1a0 != 0 && field_204 == 0)) &&
                    field_14c != 8 && field_14c != 9 && field_14c != 10)
                    field_158[field_202]->Draw_51EFF0(field_20, x, y, field_17c[field_202] + 1, 0);
                else
                    field_158[field_202]->Draw_51EFF0(field_20, x, y, field_17c[field_202], 0);
            }
            field_20->Unlock_45FE10(0x6536e8);
        }
    }

    if (field_14c == 3 || field_14c == 4 || field_14c == 5 || field_14c == 10)
    {
        int dc = field_20->GetDC_45FE50(0x6536e8);
        if (dc != 0)
        {
            cv_61c06c(dc, field_8c);
            oldFont = cv_61C038((void*)dc, field_1f4);
            cv_61C074(dc, 1);
            cx = field_1ec == -1 ? field_14 / 2 : field_1ec;
            cy = field_1f0 == -1 ? field_18 / 2 : field_1f0;
            text = field_1a4[field_202];
            if (text == 0)
                text = field_1a4[0];
            if (text != 0)
            {
                len = (short)strlen(text);
                cv_61C080(dc, text, len, size);
                int x = field_0c - size[0] / 2 + cx;
                int y;
                if (field_1c8[field_202] != 0)
                    y = field_10 - field_1fc + cy;
                else
                    y = field_10 - field_1fc / 2 + cy;
                if ((field_1a0 == 0 && field_204 != 0) || (field_1a0 != 0 && field_204 == 0))
                {
                    x++;
                    y--;
                }
                if (field_2c8 != 0)
                {
                    cv_61C07C(dc, field_214[field_202]);
                    cv_61C078(dc, x, y, text, len);
                }
                else if (field_78 != 0)
                {
                    cv_61C07C(dc, field_280[field_202]);
                    cv_61C078(dc, x - 1, y + 1, text, len);
                    cv_61C07C(dc, field_25c[field_202]);
                    cv_61C078(dc, x, y, text, len);
                }
                else
                {
                    if (field_2a4 == 2)
                    {
                        cv_61C07C(dc, field_238[field_202]);
                        cv_61C078(dc, x - 1, y + 1, text, len);
                    }
                    cv_61C07C(dc, field_214[field_202]);
                    cv_61C078(dc, x, y, text, len);
                }

                text2 = field_1c8[field_202];
                if (text2 == 0)
                    text2 = field_1c8[0];
                if (text2 != 0)
                {
                    len2 = (short)strlen(text2);
                    cv_61C080(dc, text2, len2, size);
                    x = field_0c - size[0] / 2 + cx;
                    y = field_10 + cy;
                    if ((field_1a0 == 0 && field_204 != 0) || (field_1a0 != 0 && field_204 == 0))
                    {
                        x++;
                        y--;
                    }
                    if (field_2c8 != 0)
                    {
                        cv_61C07C(dc, field_214[field_202]);
                        cv_61C078(dc, x, y, text2, len2);
                    }
                    else if (field_78 != 0)
                    {
                        cv_61C07C(dc, field_280[field_202]);
                        cv_61C078(dc, x - 1, y + 1, text2, len2);
                        cv_61C07C(dc, field_25c[field_202]);
                        cv_61C078(dc, x, y, text2, len2);
                    }
                    else
                    {
                        if (field_2a4 == 2)
                        {
                            cv_61C07C(dc, field_238[field_202]);
                            cv_61C078(dc, x - 1, y + 1, text2, len2);
                        }
                        cv_61C07C(dc, field_214[field_202]);
                        cv_61C078(dc, x, y, text2, len2);
                    }
                }
            }
            cv_61C038((void*)dc, oldFont);
            cv_61c06c(dc, 0);
            field_20->ReleaseDC_45FEA0(0x6536e8);
        }
    }

    if (field_14c == 3 || field_14c == 4 || field_14c == 5 || field_14c == 6 ||
        field_14c == 9 || field_14c == 10)
    {
        if (field_20->Lock_45FD90(0x6536d8, 1))
        {
            if (field_2c8 != 0)
            {
                field_20->FrameRect_461130(field_0c, field_10,
                    field_14 + field_0c - 1, field_18 + field_10 - 1, field_2bc[5]);
                field_20->FrameRect_461130(field_0c + 1, field_10 + 1,
                    field_14 + field_0c - 2, field_18 + field_10 - 2, field_2bc[0]);
            }
            else if ((field_1a0 == 0 && field_204 != 0) || (field_1a0 != 0 && field_204 == 0))
            {
                switch (field_2b8)
                {
                case 1:
                    field_20->FrameRect_461130(field_0c + 1, field_10 + 1,
                        field_14 + field_0c - 2, field_18 + field_10 - 2, 0xff);
                    break;
                case 2:
                    field_20->Bevel2_461590(field_0c, field_10,
                        field_14 + field_0c - 1, field_18 + field_10 - 1,
                        field_2bc[5], field_2bc[0]);
                    break;
                case 3:
                    field_20->Bevel3_461900(field_0c, field_10,
                        field_14 + field_0c - 1, field_18 + field_10 - 1,
                        field_2bc[5], field_2bc[4], field_2bc[1], field_2bc[0]);
                    break;
                case 4:
                    field_20->Bevel6_4619E0(field_0c, field_10,
                        field_14 + field_0c - 1, field_18 + field_10 - 1,
                        field_2bc[5], field_2bc[4], field_2bc[3], field_2bc[2],
                        field_2bc[1], field_2bc[0]);
                    break;
                }
            }
            else
            {
                switch (field_2b8)
                {
                case 1:
                    field_20->VLine_461400(field_0c + field_14 - 1, field_10 + 1,
                        field_18 - 1, 0);
                    field_20->HLine_461370(field_0c + 1, field_10 + field_18 - 1,
                        field_14 - 1, 0);
                    field_20->FrameRect_461130(field_0c, field_10,
                        field_14 + field_0c - 2, field_18 + field_10 - 2, 0xff);
                    break;
                case 2:
                    field_20->Bevel2_461590(field_0c, field_10,
                        field_14 + field_0c - 1, field_18 + field_10 - 1,
                        field_2bc[0], field_2bc[5]);
                    break;
                case 3:
                    field_20->Bevel3_461640(field_0c, field_10,
                        field_14 + field_0c - 1, field_18 + field_10 - 1,
                        field_2bc[0], field_2bc[1], field_2bc[4], field_2bc[5]);
                    break;
                case 4:
                    field_20->Bevel6_461760(field_0c, field_10,
                        field_14 + field_0c - 1, field_18 + field_10 - 1,
                        field_2bc[0], field_2bc[1], field_2bc[2], field_2bc[3],
                        field_2bc[4], field_2bc[5]);
                    break;
                }
            }
            field_20->Unlock_45FE10(0x6536d8);
        }
    }
    slot_11();
}

// 0x4B0390 — mouse-down style handler: ignored when hidden (+0x6C clear) or
// disabled (+0x68 set) or when the hit test (slot +0xF8) misses; otherwise the
// base-panel handler 0x4A16C0.
MATCH_FUNC(0x4B0390)
int C_pnl_btn::M_4B0390(int a1, int a2, int a3, int a4, int a5)
{
    if (field_6c == 0)
        return 0;
    if (field_68 != 0)
        return 0;
    if (!HitTest_F8(a2, a3))
        return 0;
    return MouseDown_4A16C0(a1, a2, a3, a4, a5);
}

// 0x4B03F0 — tell the parent (code 7) with the current state's notify ids.
MATCH_FUNC(0x4B03F0)
int C_pnl_btn::M_4B03F0(int a1, int a2, int a3, int a4)
{
    if (field_40 != 0)
        return field_40->slot_49(this, 7, field_f8[field_202], field_11c[field_202]);
    return 0;
}

struct S520A80 {
    int M_520C40();
    void M_520BA0();
    void M_520A80(int a1);
};

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

// 0x4B0430 — press: unless +0x2C8, restart the +0x154 sound, capture (0x4A1C70),
// mark pressed with the time, redraw, notify the parent with code 2.
MATCH_FUNC(0x4B0430)
int C_pnl_btn::M_4B0430(int a1, int a2, int a3, int a4)
{
    if (field_2c8 != 0)
        return 0;
    if (field_154 != 0)
    {
        if (((S520A80*)field_154)->M_520C40())
            ((S520A80*)field_154)->M_520BA0();
        ((S520A80*)field_154)->M_520A80(1);
    }
    CaptureMouse_4A1C70();
    field_204 = 1;
    field_210 = timeGetTime();
    slot_08(1);
    if (field_40 != 0)
        field_40->slot_49(this, 2, field_f8[field_202], field_11c[field_202]);
    return 1;
}

// 0x4B04D0 — drag over a pressed button: track whether the point is inside
// (slot +0xCC), redraw on change and notify the parent (2 in, 3 out).
MATCH_FUNC(0x4B04D0)
int C_pnl_btn::M_4B04D0(int x, int y, int a3, int a4)
{
    int in = slot_51(x, y) != 0;
    if (field_204 != in)
    {
        field_204 = in;
        if (in)
            field_210 = timeGetTime();
        slot_08(1);
        if (field_204 != 0)
        {
            if (field_40 != 0)
                field_40->slot_49(this, 2, field_f8[field_202], field_11c[field_202]);
        }
        else if (field_40 != 0)
            field_40->slot_49(this, 3, field_f8[field_202], field_11c[field_202]);
    }
    return 1;
}

// 0x4B0590 — release: drop capture; when pressed, unpress (unless sticky
// state 2), redraw, poke the window and fire 0x4B0C30; a sticky button in
// sub-state 1 re-presses.
MATCH_FUNC(0x4B0590)
int C_pnl_btn::M_4B0590(int a1, int a2, int a3, int a4)
{
    Hook_4A1CD0();
    if (field_204 != 0)
    {
        if (field_148 != 2)
            field_204 = 0;
        slot_08(1);
        int* sub = (int*)field_20;
        g_61C2F4(sub[1], 0xF, 0, 0);
        Hook_4B0C30(a4);
        return 1;
    }
    if (field_148 == 2 && field_202 == 1)
    {
        field_204 = 1;
        slot_08(1);
    }
    return 1;
}

// 0x4B0620 — right-press: like 0x4B0430 but gated on +0x2D0, notify code 5.
MATCH_FUNC(0x4B0620)
int C_pnl_btn::M_4B0620(int a1, int a2, int a3, int a4)
{
    if (field_2c8 == 0 && field_2d0 != 0)
    {
        if (field_154 != 0)
        {
            if (((S520A80*)field_154)->M_520C40())
                ((S520A80*)field_154)->M_520BA0();
            ((S520A80*)field_154)->M_520A80(1);
        }
        CaptureMouse_4A1C70();
        field_204 = 1;
        field_210 = timeGetTime();
        slot_08(1);
        if (field_40 != 0)
            field_40->slot_49(this, 5, field_f8[field_202], field_11c[field_202]);
        return 1;
    }
    return 0;
}

// 0x4B06D0 — right-drag: 0x4B04D0 with notify codes 5 (in) / 6 (out).
MATCH_FUNC(0x4B06D0)
int C_pnl_btn::M_4B06D0(int x, int y, int a3, int a4)
{
    int in = slot_51(x, y) != 0;
    if (field_204 != in)
    {
        field_204 = in;
        if (in)
            field_210 = timeGetTime();
        slot_08(1);
        if (field_204 != 0)
        {
            if (field_40 != 0)
                field_40->slot_49(this, 5, field_f8[field_202], field_11c[field_202]);
        }
        else if (field_40 != 0)
            field_40->slot_49(this, 6, field_f8[field_202], field_11c[field_202]);
    }
    return 1;
}

// 0x4B0790 — right-release: 0x4B0590 firing 0x4B0D30.
MATCH_FUNC(0x4B0790)
int C_pnl_btn::M_4B0790(int a1, int a2, int a3, int a4)
{
    Hook_4A1CD0();
    if (field_204 != 0)
    {
        if (field_148 != 2)
            field_204 = 0;
        slot_08(1);
        int* sub = (int*)field_20;
        g_61C2F4(sub[1], 0xF, 0, 0);
        Hook_4B0D30(a4);
        return 1;
    }
    if (field_148 == 2 && field_202 == 1)
    {
        field_204 = 1;
        slot_08(1);
    }
    return 1;
}

// 0x4B0820 — hotkey: a key matching +0x2A8 with the +0x2B4/+0x2B0/+0x2AC
// modifiers presses the button (focus to it, sound, notify 2); else 0x4A1500.
MATCH_FUNC(0x4B0820)
int C_pnl_btn::M_4B0820(int a1, int a2, int a3, int a4, int a5)
{
    if (field_6c != 0 && field_2c8 == 0 && a3 == field_2b4 && a4 == field_2b0
        && field_2a8 != 0 && a1 == field_2a8 && field_2c4 == 0
        && (a5 == field_2ac || (a5 != 0 && (field_140 != 0 || field_144 != 0))))
    {
        if (field_74 != 0 && field_40 != 0 && field_78 == 0)
            field_40->SetCurrChild_4A1DD0(this);
        if (field_154 != 0)
        {
            if (((S520A80*)field_154)->M_520C40())
                ((S520A80*)field_154)->M_520BA0();
            ((S520A80*)field_154)->M_520A80(1);
        }
        field_2c4 = a1;
        field_204 = 1;
        field_210 = timeGetTime();
        slot_08(1);
        if (field_40 != 0)
            field_40->slot_49(this, 2, field_f8[field_202], field_11c[field_202]);
        return 1;
    }
    return Key_4A1500(a1, a2, a3, a4, a5);
}

// 0x4B0970 — own key handler: Down/Up move focus to the +0x64/+0x60 tab
// neighbour; Enter/Space press the button.
MATCH_FUNC(0x4B0970)
int C_pnl_btn::Key_4B0970(unsigned key, int a2, int alt, int ctrl, int shift)
{
    C_vt621F6C* next;
    if (field_2c4 != 0)
        return 0;
    switch (key)
    {
    case 0x28:
        if (alt == 0 && ctrl == 0 && field_74 != 0 && field_40 != 0)
        {
            next = (C_vt621F6C*)field_64;
            if (next != 0)
                field_40->SetCurrChild_4A1DD0(next);
        }
        return 1;
    case 0x26:
        if (alt == 0 && ctrl == 0 && field_74 != 0 && field_40 != 0)
        {
            next = (C_vt621F6C*)field_60;
            if (next != 0)
                field_40->SetCurrChild_4A1DD0(next);
        }
        return 1;
    case 0xD:
    case 0x20:
        if (field_2c8 != 0)
            return 0;
        if (alt != 0 || ctrl != 0)
            return 0;
        if (field_154 != 0)
        {
            if (((S520A80*)field_154)->M_520C40())
                ((S520A80*)field_154)->M_520BA0();
            ((S520A80*)field_154)->M_520A80(1);
        }
        field_2c4 = key;
        field_204 = 1;
        field_210 = timeGetTime();
        slot_08(1);
        if (field_40 != 0)
            field_40->slot_49(this, 2, field_f8[field_202], field_11c[field_202]);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x4B0EE0)
void C_pnl_btn::M_4B0EE0()
{
    if (field_154 != 0)
        field_154 = 0;
}

MATCH_FUNC(0x5C6880)
int C_pnl_btn::M_5C6880(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return 0;
}

// 0x4B0AE0 — for message ids 0x101/0x105 with a live +0x2C4 object matching
// the third argument (and either equal/zero +0x2A8, 0xD or 0x20), clear +0x2C4,
// reset +0x204 unless +0x148 is 2, notify slot +0x20, poll the +0x20 subobject's
// second word through the 0x61C2F4 callback, read 0x61C2C0(0x10) into the signed
// comparison and forward that to 0x4B0C30, returning 1. Otherwise forward all
// four arguments to 0x4A0CD0 and return its result.
MATCH_FUNC(0x4B0AE0)
int C_pnl_btn::M_4B0AE0(int a1, int a2, int a3, int a4)
{
    if (a2 == 0x101 || a2 == 0x105)
    {
        int cur = field_2c4;
        if (cur != 0 && a3 == cur)
        {
            int other = field_2a8;
            if (cur == other || other == 0 || cur == 0xD || cur == 0x20)
            {
                int state = field_148;
                field_2c4 = 0;
                if (state != 2)
                    field_204 = 0;
                slot_08(1);
                int* sub = (int*)field_20;
                g_61C2F4(sub[1], 0xF, 0, 0);
                int less = g_61C2C0(0x10) < 0;
                Hook_4B0C30(less);
                return 1;
            }
        }
    }
    return C_vt621F6C::M_4A0CD0(a1, a2, a3, a4);
}

// 0x4B0C30 — fire: advance a multi-state (3) button or toggle (2), pick the
// notify ids (override pair, state-0 pair for toggles, else per-state), tell
// the parent (code 3, plus code 1 when +0x150 is 1) or post WM_COMMAND.
MATCH_FUNC(0x4B0C30)
void C_pnl_btn::Hook_4B0C30(int a1)
{
    int id1;
    int id2;
    if (field_148 == 3)
    {
        short s = field_202;
        if (s == field_200 - 1)
            SetState_F4(0);
        else
            SetState_F4(s + 1);
    }
    else if (field_148 == 2)
        M_4AF870();
    if (a1 != 0 && (field_140 != 0 || field_144 != 0))
    {
        id1 = field_140;
        id2 = field_144;
    }
    else if (field_148 == 2)
    {
        id1 = field_f8[0];
        id2 = field_11c[0];
    }
    else
    {
        id1 = field_f8[field_202];
        id2 = field_11c[field_202];
    }
    if (field_40 != 0)
        field_40->slot_49(this, 3, id1, id2);
    if (field_150 == 1)
    {
        if (field_40 != 0)
            field_40->slot_49(this, 1, id1, id2);
        return;
    }
    if (id1 != 0 || id2 != 0)
    {
        int* sub = (int*)field_20;
        g_61C2F4(sub[1], 0x111, id1, id2);
    }
}

// 0x4B0D30 — right-fire: step a multi-state button back (wrapping), toggle a
// two-state one, notify the parent (6, plus 4 when +0x150 is 1) or post
// WM_COMMAND when the current state has ids.
MATCH_FUNC(0x4B0D30)
void C_pnl_btn::Hook_4B0D30(int a1)
{
    int id1;
    int id2;
    if (field_148 == 3)
    {
        short s = field_202;
        if (s <= 0)
            SetState_F4(field_200 - 1);
        else
            SetState_F4(s - 1);
    }
    else if (field_148 == 2)
        M_4AF870();
    if (a1 != 0 && ((id1 = field_140) != 0 || field_144 != 0))
        id2 = field_144;
    else
    {
        id1 = field_f8[field_202];
        id2 = field_11c[field_202];
    }
    if (field_40 != 0)
        field_40->slot_49(this, 6, id1, id2);
    if (field_150 == 1)
    {
        if (field_40 != 0)
            field_40->slot_49(this, 4, id1, id2);
        return;
    }
    if (field_f8[field_202] != 0 || field_11c[field_202] != 0)
    {
        int* sub = (int*)field_20;
        g_61C2F4(sub[1], 0x111, id1, id2);
    }
}

// 0x4B0E30 — cancel: drop capture, clear +0x2C4, unpress and redraw.
MATCH_FUNC(0x4B0E30)
void C_pnl_btn::M_4B0E30()
{
    Hook_4A1CD0();
    field_2c4 = 0;
    if (field_204 != 0)
    {
        if (field_148 != 2)
            field_204 = 0;
        slot_08(1);
    }
}

// 0x4B0E70 — force-cancel: like 0x4B0E30 but always unpresses (no +0x148
// latched-state check) before the redraw.
MATCH_FUNC(0x4B0E70)
void C_pnl_btn::M_4B0E70()
{
    Hook_4A1CD0();
    field_2c4 = 0;
    if (field_204 != 0)
    {
        field_204 = 0;
        slot_08(1);
    }
}

// 0x4B0F00 — resolve the +0x2CC sound id into the +0x154 sound object.
MATCH_FUNC(0x4B0F00)
int C_pnl_btn::M_4B0F00()
{
    if (field_2cc != -1)
        field_154 = g_6645c4->Hook_41F6E0(field_2cc);
    return 1;
}

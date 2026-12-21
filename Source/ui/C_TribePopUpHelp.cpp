#include "C_TribePopUpHelp.hpp"
#include "matched_mem.h"
#include "ui/C_pnl_txt.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern int (__stdcall *g_61C2A0)(int a1);

MATCH_FUNC(0x407C20)
int C_TribePopUpHelp::Nop_407C20(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    return 0;
}

MATCH_FUNC(0x407C40)
int C_TribePopUpHelp::Nop_407C40(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    return 0;
}

// 0x4A0C10 — release the +0x20 subtree's +0x38 buffer through its +0x8C size,
// append the +0x24 node, then optionally replay it with the +0xF3 byte.
extern void (__stdcall *g_61c06c)(int a1, int a2);
class T4A0C20 {
public:
    void SetClipRect_460660(void* a1);
    void Fill_460180(void* a1, int a2);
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
    this->Hook_4A0270();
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

// 0x45A670 — setup: panel base setup (0x4A0460), no border, then new the
// text panel inside a (28, 13) margin (8 px on the right, 13 at the bottom;
// the full size when too small) with fonts 10/0x11/0x12/0x13.
#ifndef MATCHED_NATIVE
#include "gfx/S45SetBulk.hpp"
MATCH_FUNC(0x45A670)
int C_TribePopUpHelp::Setup_45A670(int a1, int a2, int a3, int a4, int w, int h, int a7,
                                    int a8, int a9, int a10, int a11, int a12, int a13,
                                    int a14)
{
    int fonts[4];
    this->Setup_4A0460(a1, a2, a3, a4, w, h, 0);
    SetStyle_F4(0, 0, 0, 0, 0, 0, 0);
    ((S45SetBulk*)this)->SetByte_45AF60(0);
    txt_188 = (C_pnl_txt*)new C_pnl_txt_4B9F70;
    if (!txt_188)
        return 0;
    int x = 0x1c;
    if (w - 0x1c < x)
        x = 0;
    int r = w - 8;
    if (r < x)
        r = w;
    int y = 0xd;
    if (h - 0xd < y)
        y = 0;
    int b = h - 0xd;
    if (b < y)
        b = h;
    fonts[0] = *(int*)g_6645c4->Font_41F6A0(10);
    fonts[1] = *(int*)g_6645c4->Font_41F6A0(0x11);
    fonts[2] = *(int*)g_6645c4->Font_41F6A0(0x12);
    fonts[3] = *(int*)g_6645c4->Font_41F6A0(0x13);
    if (!txt_188->Setup16_4BA190((void*)a1, (int)this, x, y, r, b, fonts, a8, a9, 0, 0, 0, 0, 0, 0, a14))
        return 0;
    width_184 = r - x;
    txt_188->SetAlign_4BB9E0(3, 1);
    txt_188->M_4BBA20(1);
    txt_188->M_4BBA40(0);
    return 1;
}
#endif

// 0x45A820 — panel_ez-style creator: new a popup (0x19C, ctor 0x45A510) into
// *out, read string 0x65 (atoi, result unused), take the font record (font,
// else 10) and its line height (GetTextMetrics: height + external leading,
// at least 1), set it up (0x45A670) with the font, the icon geometry
// (64x64, 36x36, 14, 3) and a8..a11. Failure sets this +0xDC and returns 0.
// Note: the original calls it with ecx = the (still empty) out slot.
// The first branch's `ext + h` add: C2 orders a commutative add by symbol id
// (larger first); a named h defined before ext makes ext the first operand
// (`add eax,edx` into ext), which also lines up every later scratch register.
#ifndef MATCHED_NATIVE
extern "C" int __cdecl sub_5FD067(const char* s);   // atoi
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(void* dc, void* tm);
struct T45A820Metrics {           // TEXTMETRICA (0x38 bytes)
    int tmHeight;
    int tmAscent;
    int tmDescent;
    int tmInternalLeading;
    int tmExternalLeading;
    int rest[9];
};
class T45A820Pop : public C_TribePopUpHelp {   // ctor 0x45A510
public:
    T45A820Pop();
};
struct T45A820Err { char pad_00[0xdc]; int err_dc; };   // panel_ez +0xDC error flag
MATCH_FUNC(0x45A820)
int C_TribePopUpHelp::Create_45A820(int parent, int out, int a3, int a4, int w, int h, int font,
                                    int a8, int a9, int a10, int a11, int a12, int a13)
{
    C_TribePopUpHelp** o = (C_TribePopUpHelp**)out;
    char buf[12];
    T45A820Metrics tm;
    *o = new T45A820Pop;
    if (!*o || (*o)->error_dc) {
        this->error_dc = 1;
        return 0;
    }
    buf[0] = 0;
    g_6645c4->GetString_41C920(0x65, buf, 10);
    if (buf[0])
        sub_5FD067(buf);
    for (int i = 0; i < 14; i++)
        ((int*)&tm)[i] = 0;
    int* f = (int*)g_6645c4->Font_41F6A0(font);
    if (f) {
        (*o)->field_180 = font;
        (*o)->field_178 = f[1];
        (*o)->field_17c = f[2];
        void* dc = (void*)((TDrawArea*)((C_vt621F6C*)parent)->GetRenderArea_460650())->GetDC_45FE50((const char*)0x652724);
        if (dc) {
            SelectObject(dc, (void*)f[0]);
            if (GetTextMetricsA(dc, &tm) == 1) {
                int h = tm.tmHeight;      // named first: ext gets the larger C2 id
                int ext = tm.tmExternalLeading;
                if (!ext)
                    ext = 1;
                (*o)->field_17c = ext + h;
            }
            ((TDrawArea*)((C_vt621F6C*)parent)->GetRenderArea_460650())->ReleaseDC_45FEA0((const char*)0x652724);
        }
    } else {
        f = (int*)g_6645c4->Font_41F6A0(10);
        (*o)->field_180 = 10;
        (*o)->field_178 = f[1];
        (*o)->field_17c = f[2];
        void* dc = (void*)((TDrawArea*)((C_vt621F6C*)parent)->GetRenderArea_460650())->GetDC_45FE50((const char*)0x652724);
        if (dc) {
            SelectObject(dc, (void*)f[0]);
            if (GetTextMetricsA(dc, &tm) == 1) {
                int ext = tm.tmExternalLeading;
                if (!ext)
                    ext = 1;
                (*o)->field_17c = ext + tm.tmHeight;
            }
            ((TDrawArea*)((C_vt621F6C*)parent)->GetRenderArea_460650())->ReleaseDC_45FEA0((const char*)0);
        }
    }
    if (!(*o)->Setup_45A670((int)((C_vt621F6C*)parent)->GetRenderArea_460650(), parent, a3, a4, w, h, f[0], f[1], f[2],
                            0, 0, 0, 0, 0)) {
        this->error_dc = 1;
        return 0;
    }
    (*o)->field_150 = a8;
    (*o)->field_154 = a11;
    (*o)->field_158 = a9;
    (*o)->field_15c = a10;
    (*o)->field_160[0] = 0x40;
    (*o)->field_160[1] = 0x40;
    (*o)->field_160[2] = 0x24;
    (*o)->field_160[3] = 0x24;
    (*o)->field_160[4] = 0xe;
    (*o)->field_160[5] = 3;
    return 1;
}
#endif

// 0x45AB10 — outer size for a w x h text area: *a5 = a4 * (a2 + 30) plus
// both borders + 30, *a6 = a3 plus both borders + 8.
MATCH_FUNC(0x45AB10)
int* C_TribePopUpHelp::Compute_45AB10(int a2, int a3, int a4, int* a5, int* a6)
{
    *a5 = a4 * (a2 + 30) + 2 * this->border_198 + 30;
    int* result = a6;
    *a6 = a3 + 2 * this->border_198 + 8;
    return result;
}

// 0x45AB50 — slot +0x1C: lay out the panel, then place the text panel
// inside the border (x = border + 25, y = border + 10, or 0 when too small).
// WIP: register roles only (orig border in eax, y base in ebx kept for the
// final lea; ours edx/eax). ralog: yb (prio 46) is coloured before y (prio 28)
// and takes eax; the original needs y first (edx) so yb lands in ebx. Tried
// 9 local/expression forms and permute.py --climb 10: no change.
// W5-02: h-(b+10)*2 / 2*(..) / -yb-yb CSE forms, th local, h -= yb*2, a lim
// local, compare on yb: same 22-line miss (orig `lea esi,[ebx+ebx]` keeps yb).
// W8-7: y-first copy, `h-b-10 < y`, compare on yb: 19..20.
// W9-9: inline helpers (y as copied param, clamp in helper, whole body in
// helper), ternary arg: 19..59, never better. Recommend park.
// Parked 2026-12-16: 19 diff, yb(prio46)->eax before y(prio28) need y first; 9 local/expr forms + permute climb 10 tried.
#ifndef MATCHED_NATIVE
// 2026-12-20: scripted 6 y/yb forms x 4 tw positions x 3 arg spellings, with and without a `b` local
// (border_198 re-read): all 18.
// 2026-12-21 wave 5: no `yb` local: `y = b + 10` and the height written as h - ((b + 10) + (b + 10))
// (the original CSEs the three b + 10 itself; scripted unname.py): MATCH.
MATCH_FUNC(0x45AB50)
void C_TribePopUpHelp::SetRect_45AB50(int a1, int a2, int w, int h)
{
    this->M_4A0890(a1, a2, w, h);
    field_f8 = 0;
    if (txt_188)
    {
        int b = border_198;
        int x = b + 0x19;
        if (x > w - b - 0x19)
            x = 0;
        int tw = width_184;
        int y = b + 10;
        if (y > h - b - 10)
            y = 0;
        txt_188->slot_07(x, y, tw, h - ((b + 10) + (b + 10)));
    }
}
#endif

// 0x45ABD0 — lay out up to four help icons (rows of 64 px cells) above the
// text, store them as hot spots, then place the text panel; no icons ->
// plain slot +0x1C layout.
#ifndef MATCHED_NATIVE
// Left: register roles. Original: this esi, w ebx, per ebp, cx edi, rows in
// ecx/[esp+0x10] (not enregistered), top in the dead y slot; ours gives rows
// ebp and cx ecx. Spot anchors (&spot.c / icons->c) and the frame match.
// Tried n local, if(count>0) around the loop, store orders; permute.py
// --climb 8: 178 -> 169 (cnt++/col moves only).
// W9-9: 174 -> 77. `y +=` as the row top (lands in y's slot like the
// original), per computed from border before cx (icons walk now ecx). Left:
// per edi / cx ebp swapped (cx prio 88 < per 96; cx-first gives cx ecx),
// cnt=i=0 via a zero register (orig immediates), y add not sunk past the
// count>0 guard.
// WIP: 49 instructions differ (was 63; permute: swapped cx/col and y +=/col/i declaration order; cleaned pad).
// blk-near 2026-12-18: 2 tries + guided_search (no improvement), best blk 49 (baseline), no drop.
// Tried swap i/cx declaration order (49), move y += before i/cx declarations (54); guided_search 49 -> 49.
WIP_FUNC(0x45ABD0)
void C_TribePopUpHelp::SetIcons_45ABD0(int x, int y, int w, int h, HelpIcons_45ABD0* icons)
{
    field_f8 = 0;
    if (icons && icons->count > 0)
    {
        this->SetPositioning_18(0, x, y, 0, 0, w, w, h, h, 0, 0, 0, 0);
        int per = (w - (border_198 + 0x1e) * 2) / 64;
        int col = 1;
        int rows = icons->count / per;
        if (rows <= 0)
            rows = 1;
        else if (icons->count % per > 0)
            rows++;
        int i = 0;
        int cx = border_198 + 0x1e;
        y += h - rows * 0x44 - border_198;
        int cnt = 0;
        for (; i < icons->count; i++)
        {
            if (i >= 4)
                break;
            spot_100[i].a = icons->a[i];
            spot_100[i].c = icons->c[i];
            spot_100[i].b = icons->b[i];
            spot_100[i].d = x + cx;
            spot_100[i].e = y;
            cnt++;
            if (++col > per)
            {
                cx = border_198 + 0x1e;
                y += 0x44;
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
        txt_188->M_4A0890(tx, ty, width_184, th);
        return;
    }
    field_fc = 0;
    this->slot_07(x, y, w, h);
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

MATCH_FUNC(0x45AE80)
void C_TribePopUpHelp::Set_45AE80(int a, int b, int c, int d, int unused1, int unused2)
{
    field_150 = a;
    field_154 = c;
    field_158 = b;
    field_160[0] = 0x40;
    field_160[1] = 0x40;
    field_15c = d;
    field_160[2] = 0x24;
    field_160[3] = 0x24;
    field_160[4] = 0xe;
    field_160[5] = 3;
}

// 0x45AEF0 — forward to the text panel's slot +0x108 when there is one.
MATCH_FUNC(0x45AEF0)
void C_TribePopUpHelp::SetMarkupText_45AEF0(int a, int b, int c)
{
    if (txt_188 != 0)
        txt_188->SetMarkupText_108((char*)a, b, c);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45AF20)
int C_TribePopUpHelp::Lines_45AF20()
{
    int r = 0;
    if (txt_188)
        r = txt_188->GetLineCount_4BCE40();
    return r;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45AF40)
void C_TribePopUpHelp::SetColor_45AF40(int color, int shadow)
{
    if (txt_188)
        txt_188->SetTextColors_4BBA80(color, shadow);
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


// 0x45AFE0 — TribePopUpHelp::draw (slot +0x30): the panel base draw, then
// for each hot spot holding a tree item: its "technode" frame (state and
// colour steps like 0x459090) and its icon (picture +0x150/+0x154/+0x158 by
// kind 1/3/4, offset +0x170/+0x174) when it fits inside the border, then
// (DC pass) its two label lines in white, and finally the border (0x45B330).
// Matched (W9-9): every colour case written out (raises step's ref count so
// its frame slot sorts first, which also fixed the 0/1 constant registers),
// and a `DrawSpot& sp` reference in the DC loop (moves the y-address temp id
// so ty sorts before sp.y in both text-y sums).
#ifndef MATCHED_NATIVE
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long color);
extern "C" __declspec(dllimport) int __stdcall TextOutA(void* dc, int x, int y, const char* s, int n);
struct TPopCell_45AFE0 {          // tree cell shown in a hot spot (TechHelp TTechCell)
    char pad_00[0x10];
    int frame_10;                 // +0x10 icon frame
    char pad_14[0x104 - 0x14];
    char line1_104[120];          // +0x104
    char line2_17c[120];          // +0x17C
    char pad_1f4[0x1fc - 0x1f4];
    int state_1fc;                // +0x1FC
    int colour_200;               // +0x200
};
class TPopDraw_45AFE0 {           // local view: panel base fields + the popup's hot spots
public:
    char pad_00[0xc];
    int field_0c;                 // +0x0C x
    int field_10;                 // +0x10 y
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    char pad_1c[4];
    TDrawArea* field_20;        // +0x20 draw area
    char pad_24[0x6c - 0x24];
    int field_6c;                 // +0x6C
    int field_70;                 // +0x70
    char pad_74[0xf8 - 0x74];
    int field_f8;                 // +0xF8 hot spots valid
    int field_fc;                 // +0xFC hot spot count
    struct DrawSpot { int a; int kind; TPopCell_45AFE0* cell; int x; int y; } spot_100[4];   // +0x100 = Spot, typed
    T51E7F0Entry* pic_150;        // +0x150 kind 1 picture
    T51E7F0Entry* pic_154;        // +0x154 kind 3
    T51E7F0Entry* pic_158;        // +0x158 kind 4
    T51E7F0Entry* node_15c;       // +0x15C node frames
    int h_160;                    // +0x160
    int w_164;                    // +0x164
    int f168;
    int f16c;
    int ox_170;                   // +0x170 icon offset
    int oy_174;                   // +0x174
    int f178;
    int lineh_17c;                // +0x17C line height
    int font_180;                 // +0x180
    char pad_184[0x198 - 0x184];
    int border_198;               // +0x198
    void Draw_45AFE0();
};
MATCH_FUNC(0x45AFE0)
void TPopDraw_45AFE0::Draw_45AFE0()
{
    int ty = 0;
    if (!field_20 || !field_70 || !field_6c)
        return;
    ((C_vt621F6C*)this)->Draw_4A0A50();
    int ox = ox_170;
    int oy = oy_174;
    int i;
    if (field_20->Lock_45FD90("TribePopUpHelp::draw", 1)) {
        if (field_f8 == 1) {
            for (i = 0; i < field_fc; i++) {
                if (!spot_100[i].cell)
                    continue;
                int sel;
                switch (spot_100[i].cell->state_1fc) {
                case 2:
                    sel = 1;
                    break;
                case 3:
                    sel = 1;
                    break;
                case 4:
                    sel = 1;
                    break;
                case 5:
                    sel = 0;
                    break;
                default:
                    sel = 0;
                    break;
                }
                int step;
                switch (spot_100[i].cell->colour_200) {
                case 2:
                    step = 1;
                    break;
                case 3:
                    step = 1;
                    break;
                case 4:
                    step = 2;
                    break;
                case 5:
                    step = 0;
                    break;
                case 6:
                    step = 0;
                    break;
                default:
                    step = 0;
                    break;
                }
                T51E7F0Entry* pic;
                switch (spot_100[i].kind) {
                case 1:
                    ty = oy_174;
                    pic = pic_150;
                    break;
                case 3:
                    ty = oy_174;
                    pic = pic_154;
                    break;
                case 4:
                    ty = oy_174;
                    pic = pic_158;
                    break;
                default:
                    ty = oy_174;
                    continue;
                }
                if (pic && node_15c && w_164 + spot_100[i].x < field_14 + field_0c - border_198
                    && h_160 + spot_100[i].y < field_18 + field_10 - border_198) {
                    node_15c->Draw_51EFF0(field_20, spot_100[i].x, spot_100[i].y, sel + step * 2, 0);
                    pic->Draw_51EFF0(field_20, spot_100[i].x + ox, spot_100[i].y + oy, spot_100[i].cell->frame_10, 0);
                }
            }
        }
        field_20->Unlock_45FE10("TribePopUpHelp::draw");
    }
    if (field_20->GetDC_45FE50("TribePopUpHelp::draw_node")) {
        if (field_f8 == 1) {
            for (i = 0; i < field_fc; i++) {
                DrawSpot& sp = spot_100[i];
                if (!sp.cell)
                    continue;
                int* font = (int*)g_6645c4->Font_41F6A0(font_180);
                SetBkMode(field_20->DC_38, 1);
                void* old = SelectObject(field_20->DC_38, (void*)*font);
                SetTextColor(field_20->DC_38, 0xffffff);
                TextOutA(field_20->DC_38, sp.x + 2, ty + sp.y + 0x21,
                         sp.cell->line1_104, strlen(sp.cell->line1_104));
                TextOutA(field_20->DC_38, sp.x + 2, lineh_17c + ty + sp.y + 0x1d,
                         sp.cell->line2_17c, strlen(sp.cell->line2_17c));
                SelectObject(field_20->DC_38, old);
            }
        }
        field_20->ReleaseDC_45FEA0("TribePopUpHelp::draw_node");
    }
    ((C_TribePopUpHelp*)this)->DrawBorder_45B330();
}
#endif

// 0x45B330 — TribePopUpHelp::draw_border: style +0x18C (0 = none) picks the
// draw-area primitive like pnl_txt's 0x4BC560: 1 frame (+0x196), 2/5
// two-colour, 3/6 four-colour, 4/7 six-colour bevels from +0x190..+0x195.
// Unlock runs even when Lock fails.
MATCH_FUNC(0x45B330)
void C_TribePopUpHelp::DrawBorder_45B330()
{
    if (style_18c == 0)
        return;
    if (render_area_20->Lock_45FD90("TribePopUpHelp::draw_border", 1))
    {
        switch (style_18c)
        {
        case 1:
            render_area_20->FrameRect_461130(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, field_196);
            render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
            return;
        case 2:
            render_area_20->Bevel2_461590(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[5], col_190[0]);
            render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
            return;
        case 3:
            render_area_20->Bevel4_461640(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[5], col_190[4], col_190[1], col_190[0]);
            render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
            return;
        case 4:
            render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[5], col_190[4], col_190[3], col_190[2], col_190[1], col_190[0]);
            break;
        case 5:
            render_area_20->Bevel2_461590(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[0], col_190[5]);
            render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
            return;
        case 6:
            render_area_20->Bevel4_461640(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[0], col_190[1], col_190[4], col_190[5]);
            render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
            return;
        case 7:
            render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[0], col_190[1], col_190[2], col_190[3], col_190[4], col_190[5]);
            break;
        }
    }
    render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
}

// 0x45B520 — forward a1 to the +0x188 panel's 0x4BD7A0 (list-panel view).
#include "ui/Tc4BD7A0.hpp"
MATCH_FUNC(0x45B520)
void C_TribePopUpHelp::M_45B520(int a1)
{
    if (this->txt_188)
        ((Tc4BD7A0*)this->txt_188)->Other_4BD7A0(a1);
}

MATCH_FUNC(0x4A0C10)
void S4A0C10::M_4A0C10(int a1)
{
    int* p = (int*)field_20;
    int v = *(int*)((char*)p + 0x38);
    if (v)
        g_61c06c(v, field_8c);
    ((T4A0C20*)field_20)->SetClipRect_460660(node_24);
    if (a1)
        ((T4A0C20*)field_20)->Fill_460180(node_24, field_f3);
}

MATCH_FUNC(0x4A1E20)
void C_TribePopUpHelp::SetFocus_4A1E20(int v)
{
    if (v == have_focus_78)
        return;
    have_focus_78 = v;
    SetRedraw_20(1);
    if (curr_child_3c) {
        T4A1E20Sub* sub = ((T4A1E20Sub*)curr_child_3c);
        sub->Vat_d0(have_focus_78);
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
    if (render_area_20 == 0 || visible_70 == 0 || active_6c == 0)
        return 0;
    if (*(int*)(((char*)ADDR(g_6645c4)) + 0x30) == 0)
        return 0;
    if (g_61C2A0(((T4A1440Field20*)render_area_20)->field_4) != 0)
        return 0;
    if (need_redraw_38 != 0)
    {
        for (T4A2280Node* n = first_child_58; n; n = n->field_8)
            ((T4A1440Obj*)n->field_0)->Vt_08(need_redraw_38);
        if (((int)parent_40) != 0 && parent_40->overlap_children_7c != 0)
            ((T4A1440Field40*)parent_40)->Vt_09((int)this, (int)this, need_redraw_38);
        this->Draw_30();
        need_redraw_38 = 0;
        just_drawn_84 = 1;
    }
    for (T4A2280Node* n = first_child_58; n; n = n->field_8)
        n->field_0->slot_21();
    just_drawn_84 = 0;
    return 0;
}

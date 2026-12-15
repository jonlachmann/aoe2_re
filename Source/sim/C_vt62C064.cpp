// C_vt62C064 — the 0x62C064 screen: its small methods 0x5AD410..0x5AED60 and
// the record helpers 0x5B0800..0x5B08F0, moved out of free_sim.cpp. Layout and
// notes: sim/C_vt62C064.hpp.
#include "Function.hpp"
#include "C_vt62C064.hpp"
#include "sim/C_vt62C064.hpp"
#include "ui/T51E7F0Entry.hpp"

// ---- 0x5AD410-0x5AED60: methods of the screen itself (formerly sim/free_sim.cpp).
extern void __cdecl sub_5F90B0(void* p);
class Td5ad430 {
public:
    void Other_5ad430();
};
MATCH_FUNC(0x5AD410)
C_vt62C064* C_vt62C064::D_5AD410(int flags)
{
    ((Td5ad430*)this)->Other_5ad430();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5ADE20)
void C_vt62C064::Set_5ADE20(int a, unsigned char b, unsigned char c,
                          unsigned char d, unsigned char e, unsigned char f,
                          unsigned char g)
{
    *(int*)((char*)this + 0x180) = a;
    *(unsigned char*)((char*)this + 0x184) = b;
    *(unsigned char*)((char*)this + 0x185) = c;
    *(unsigned char*)((char*)this + 0x186) = d;
    *(unsigned char*)((char*)this + 0x187) = e;
    *(unsigned char*)((char*)this + 0x188) = f;
    *(unsigned char*)((char*)this + 0x189) = g;
}

// 0x5ADE70 — load/replace the background shape: release the +0x154 entry,
// zero its width/height (+0x158/+0x15A), then, when `name` is non-empty,
// allocate a new T51E7F0Entry(name, -1), get its frame corners through
// 0x51EB90 and store the +1 sizes; false when the name is empty.
MATCH_FUNC(0x5ADE70)
int C_vt62C064::SetShape_5ADE70(char* name)
{
    T51E7F0Entry* old = shape_154;
    if (old != 0) {
        old->~T51E7F0Entry();
        sub_5F90B0(old);
        shape_154 = 0;
        w_158 = 0;
        h_15a = 0;
    }
    if (name == 0 || *name == 0)
        return 0;
    shape_154 = new T51E7F0Entry(name, -1);
    int y0, y1, x0, x1;
    shape_154->M_51EB90(&x0, &y0, &x1, &y1, 0);
    w_158 = (unsigned short)(x1 - x0 + 1);
    h_15a = (unsigned short)(y1 - y0 + 1);
    return 1;
}

extern char* __cdecl sub_5FF460(const char* s, const char* set);   // strstr
extern char* __cdecl sub_5FEE50(const char* s, int c);              // strchr
extern int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);     // sprintf
extern void* __cdecl sub_5F8F60(int size);                          // operator new

// 0x5ADF80 — load/replace the background shape with a name transform: same
// release as 0x5ADE70 but on the +0x154 entry (zero +0x158/+0x15A), then when
// `name` holds a suffix marker it sprintf's a buffer (two formats for
// dotted/plain names) and allocates T51E7F0Entry(buf, a2); a plain or missing
// name allocates the default string with a2 (no allocation at a2 == -1). The
// new entry is dropped when valid_14 is 0; then it reads the frame corners
// (0x51EB90) into +0x158/+0x15A. No marker draw loop here.
MATCH_FUNC(0x5ADF80)
int C_vt62C064::M_5ADF80(char* name, int a2)
{
    int y0, y1, x0, x1;
    T51E7F0Entry* old = shape_154;
    if (old != 0) {
        old->~T51E7F0Entry();
        sub_5F90B0(old);
        shape_154 = 0;
        w_158 = 0;
        h_15a = 0;
    }
    if (name != 0 && *name != 0 && sub_5FF460(name, ".") != 0) {
        char buf[0x104];
        if (sub_5FEE50(name, '.') == 0)
            sub_5FCE14(buf, "%s", name);
        else
            sub_5FCE14(buf, "%s.%s", name);
        shape_154 = new T51E7F0Entry(buf, a2);
    } else if (a2 != -1) {
        shape_154 = new T51E7F0Entry("", a2);
    }
    if (shape_154 != 0 && shape_154->valid_14 == 0) {
        delete shape_154;
        shape_154 = 0;
    }
    if (shape_154 != 0) {
        shape_154->M_51EB90(&x0, &y0, &x1, &y1, 0);
        w_158 = (unsigned short)(x1 - x0 + 1);
        h_15a = (unsigned short)(y1 - y0 + 1);
        return 1;
    }
    return 0;
}

// 0x5AE130 — load/replace the marker icon shape: release the cached +0x15C
// entry (zero +0x160/+0x162), then, when `name` is non-empty, allocate a new
// T51E7F0Entry(name, -1), read its frame corners through 0x51EB90 and store
// the +1 sizes; then draw every legend marker (0x5AF760). Empty name returns 0.
MATCH_FUNC(0x5AE130)
int C_vt62C064::M_5AE130(char* name)
{
    T51E7F0Entry* old = shape_15c;
    if (old != 0) {
        old->~T51E7F0Entry();
        sub_5F90B0(old);
        shape_15c = 0;
        w_160 = 0;
        h_162 = 0;
    }
    if (name == 0 || *name == 0)
        return 0;
    shape_15c = new T51E7F0Entry(name, -1);
    int y0, y1, x0, x1;
    shape_15c->M_51EB90(&x0, &y0, &x1, &y1, 0);
    w_160 = (unsigned short)(x1 - x0 + 1);
    h_162 = (unsigned short)(y1 - y0 + 1);
    for (int i = 0; i < count_1e4; i++) {
        S5B0870* m = items_1e8[i];
        if (m != 0)
            M_5AF760(m);
    }
    return 1;
}

// 0x5AE260 — load the marker shape with a name transform: same release as
// 0x5AE130 but on the +0x15C entry, then when `name` holds a suffix marker it
// sprintf's a buffer (two formats for dotted/plain names) and allocates
// T51E7F0Entry(buf, a2); a plain or missing name allocates the default string
// with a2 (no allocation at a2 == -1). The new entry is dropped when valid_14
// is 0; then it reads the frame corners (0x51EB90) into +0x160/+0x162 and draws
// every legend marker (0x5AF760).
MATCH_FUNC(0x5AE260)
int C_vt62C064::M_5AE260(char* name, int a2)
{
    int y0, y1, x0, x1;
    T51E7F0Entry* old = shape_15c;
    if (old != 0) {
        old->~T51E7F0Entry();
        sub_5F90B0(old);
        shape_15c = 0;
        w_160 = 0;
        h_162 = 0;
    }
    if (name != 0 && *name != 0 && sub_5FF460(name, ".") != 0) {
        char buf[0x104];
        if (sub_5FEE50(name, '.') == 0)
            sub_5FCE14(buf, "%s", name);
        else
            sub_5FCE14(buf, "%s.%s", name);
        shape_15c = new T51E7F0Entry(buf, a2);
    } else if (a2 != -1) {
        shape_15c = new T51E7F0Entry("", a2);
    }
    if (shape_15c != 0 && shape_15c->valid_14 == 0) {
        delete shape_15c;
        shape_15c = 0;
    }
    if (shape_15c != 0) {
        shape_15c->M_51EB90(&x0, &y0, &x1, &y1, 0);
        w_160 = (unsigned short)(x1 - x0 + 1);
        h_162 = (unsigned short)(y1 - y0 + 1);
        for (int i = 0; i < count_1e4; i++) {
            S5B0870* m = items_1e8[i];
            if (m != 0)
                M_5AF760(m);
        }
        return 1;
    }
    return 0;
}

// Family 0x5AE440/70/A0/D0: four setters writing three consecutive dwords in the
// block at +0x100 (+0x10c, +0x118, +0x124), each then calling virtual slot 0x20
// with 1.
class S5AE440 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vat_20(int v);
    char pad_04[0x100 - 0x04];
    int f100;
    int f104;
    int f108;
    int f10c;
    int f110;
    int f114;
    int f118;
    int f11c;
    int f120;
    int f124;
    int f128;
    int f12c;

    void M_5AE440(int a, int b, int c);
    void M_5AE470(int a, int b, int c);
    void M_5AE4A0(int a, int b, int c);
    void M_5AE4D0(int a, int b, int c);
};

MATCH_FUNC(0x5AE440)
void S5AE440::M_5AE440(int a, int b, int c)
{
    f100 = a;
    f104 = b;
    f108 = c;
    Vat_20(1);
}

MATCH_FUNC(0x5AE470)
void S5AE440::M_5AE470(int a, int b, int c)
{
    f10c = a;
    f110 = b;
    f114 = c;
    Vat_20(1);
}

MATCH_FUNC(0x5AE4A0)
void S5AE440::M_5AE4A0(int a, int b, int c)
{
    f118 = a;
    f11c = b;
    f120 = c;
    Vat_20(1);
}

MATCH_FUNC(0x5AE4D0)
void S5AE440::M_5AE4D0(int a, int b, int c)
{
    f124 = a;
    f128 = b;
    f12c = c;
    Vat_20(1);
}


MATCH_FUNC(0x5AE500)
void C_vt62C064::Set_5AE500(int a, unsigned char b)
{
    field_16c = a;
    field_170 = b;
}

// 0x5AE520 — draw the background frame by +0x180 mode: 1 = FrameRect with
// +0x178, 2 = Bevel2(189,184), 3 = Bevel3(189,188,185,184), 4 = Bevel6
// (189..184), 5 = Bevel2(184,189), 6 = Bevel3(184,185,188,189), 7 = Bevel6
// (184..189); any other mode just unlocks. The whole rect is +0x0C/+0x10/
// +0x14/+0x18. Mode 0 and a failed lock return directly.
MATCH_FUNC(0x5AE520)
void C_vt62C064::M_5AE520()
{
    C_vt621F6C* b = (C_vt621F6C*)this;
    if (field_180 == 0)
        return;
    if (!b->field_20->Lock_45FD90("tpnl_tml::new_draw_frame", 1))
        return;
    switch (field_180) {
    case 1:
        b->field_20->FrameRect_461130(b->field_0c, b->field_10, b->field_0c + b->field_14 - 1, b->field_10 + b->field_18 - 1, field_178);
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 2:
        b->field_20->Bevel2_461590(b->field_0c, b->field_10, b->field_0c + b->field_14 - 1, b->field_10 + b->field_18 - 1, field_189, field_184);
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 3:
        b->field_20->Bevel3_461640(b->field_0c, b->field_10, b->field_0c + b->field_14 - 1, b->field_10 + b->field_18 - 1, field_189, field_188, field_185, field_184);
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 4:
        b->field_20->Bevel6_461760(b->field_0c, b->field_10, b->field_0c + b->field_14 - 1, b->field_10 + b->field_18 - 1, field_189, field_188, field_187,
                                   field_186, field_185, field_184);
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 5:
        b->field_20->Bevel2_461590(b->field_0c, b->field_10, b->field_0c + b->field_14 - 1, b->field_10 + b->field_18 - 1, field_184, field_189);
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 6:
        b->field_20->Bevel3_461640(b->field_0c, b->field_10, b->field_0c + b->field_14 - 1, b->field_10 + b->field_18 - 1, field_184, field_185, field_188, field_189);
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 7:
        b->field_20->Bevel6_461760(b->field_0c, b->field_10, b->field_0c + b->field_14 - 1, b->field_10 + b->field_18 - 1, field_184, field_185, field_186,
                                   field_187, field_188, field_189);
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    default:
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    }
}

#include "sim/S5AGetBulk.hpp"


// 0x5AE710 — slot +0x30 draw: base draw, clear the redraw state; when
// drawable, pre-draw, the six graph/legend passes, post-draw.
#include "ui/C_vt621F6C.hpp"
MATCH_FUNC(0x5AE710)
void C_vt62C064::Draw_5AE710()
{
    C_vt621F6C* b = (C_vt621F6C*)this;
    b->Draw_4A0A50();
    b->field_38 = 0;
    if (!b->field_20 || !b->field_70 || !b->field_6c)
        return;
    b->slot_10(0);
    M_5AEAA0();
    M_5AE520();
    M_5AE770();
    M_5AFE40();
    M_5B0220();
    M_5AEC30();
    b->slot_11();
}

// 0x5AEAA0 — paint the graph background: the +0x154 shape tiles the rect in
// ceil(width/w) x ceil(height/h) cells through 0x51EFF0; the +0x16C fill colour
// paints the whole rect; otherwise the parent panel (+0x40) draws its own
// background rect. A failed draw-area lock returns immediately.
WIP_FUNC(0x5AEAA0)   // 400 vs 393: the rows=1 else arm is relocated past the body by /O2 value-range (original keeps it inline at 0x7b before the guard test) and the two draw temporaries rotate (original y->ecx/x->edx, ours y->eax/x->ecx); cols/prepare blocks are byte-exact, do-while guard/dec tails match
void C_vt62C064::M_5AEAA0()
{
    C_vt621F6C* b = (C_vt621F6C*)this;
    if (shape_154 != 0) {
        if (!b->field_20->Lock_45FD90("tpnl_tml::new_draw_background_shape", 1))
            return;
        int cols;
        if ((short)w_158 >= b->field_14)
            cols = 1;
        else {
            cols = b->field_14 / (short)w_158;
            if ((short)cols * (short)w_158 < b->field_14)
                cols++;
        }
        int rows;
        if ((short)h_15a < b->field_18) {
            rows = b->field_18 / (short)h_15a;
            if ((short)rows * (short)h_15a < b->field_18)
                rows++;
        } else
            rows = 1;
        if ((short)rows > 0) {
            int row = 0;
            int left = rows;
            do {
                if ((short)cols > 0) {
                    int col = 0;
                    int n = (short)cols;
                    do {
                        shape_154->Draw_51EFF0(b->field_20,
                                               b->field_0c + col * (short)w_158,
                                               b->field_10 + row * (short)h_15a, 0, 0);
                        col++;
                        n--;
                    } while (n);
                }
                row++;
                left--;
            } while (left);
        }
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_background_shape");
        return;
    }
    if (field_16c != 0) {
        if (!b->field_20->Lock_45FD90("tpnl_tml::new_draw_background_fill", 1))
            return;
        b->field_20->FillRect_461490(b->field_0c, b->field_10,
                                     b->field_0c + b->field_14 - 1,
                                     b->field_10 + b->field_18 - 1, field_170);
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_background_fill");
        return;
    }
    if (field_40 != 0) {
        if (field_180 >= 2 && field_180 <= 7) {
            field_40->DrawBackground_3C(&field_24[0]);
        } else if (field_40->field_84 == 0) {
            field_40->DrawBackground_34(&field_24[0]);
        }
    }
}

MATCH_FUNC(0x5AED50)
void C_vt62C064::SetInt_5AED50(int v)
{
    *(int*)((char*)this + 0x14c) = v;
}

MATCH_FUNC(0x5AED60)
void C_vt62C064::SetInt_5AED60(int v)
{
    *(int*)((char*)this + 0x150) = v;
}

// 0x5AED70 — palette index for player's graph colour (which 1 = edge, else
// fill); white when the player is out of range or missing.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
extern "C" __declspec(dllimport) unsigned int __stdcall GetNearestPaletteIndex(void* pal, unsigned long color);
struct T5AED70Player { char pad_00[0x158]; struct { int pad_0; int color_4; }* civ_158; };   // local view kept: player +0x158 record only
#endif
MATCH_FUNC(0x5AED70)
unsigned int C_vt62C064::PalColor_5AED70(int player, int which, int a3)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    C_vt621F6C* b = (C_vt621F6C*)this;
    int fill;
    int edge;
    unsigned int r = GetNearestPaletteIndex(*(void**)(b->field_20->field_00 + 8), 0xffffff);
    if (player >= 0 && player <= field_1c8) {
        T5AED70Player* p = (T5AED70Player*)g_6645c4->field_41c->players_4c[player];
        if (p) {
            Colors_5B0DB0(p->civ_158->color_4, &fill, &edge);
            int c;
            switch (which) {
            case 0:
                c = fill;
                break;
            case 1:
                c = edge;
                break;
            default:
                c = fill;
                break;
            }
            r = GetNearestPaletteIndex(*(void**)(b->field_20->field_00 + 8), c);
        }
    }
    return r;
#endif
}

// 0x5AFDB0 — bar height between two counts (clamped to >= 2), interpolated by
// step/total; called by the graph draw 0x5AFE40.
MATCH_FUNC(0x5AFDB0)
float C_vt62C064::Lerp_5AFDB0(int a, int b, int step, int total)
{
    if (a < 1)
        return 0.0f;
    if (b < 1)
        b = 1;
    if (a < 2)
        a = 2;
    if (b >= 1 && b < 2)
        b = 2;
    float fa = (float)a;
    float fb = (float)b;
    if (step <= 1)
        return fa;
    if (total >= step)
        return fb;
    float ft = (float)total;
    float fs = (float)step;
    float r = fa + ft / fs * (fb - fa);
    if (r < 1.0)
        r += 1.0f;
    return r;
}

// 0x5AFE40 — draw the timeline: for every column pixel of every history
// column, stack each player's band (fill + edge colour); when the column is
// wider than one step the band heights are interpolated (0x5AFDB0) and the
// rounding error is carried down the stack.
WIP_FUNC(0x5AFE40)   // regalloc only: original keeps rb in ebp and y in a stack slot (cached in ebp per region), ours y in ebp / rb on the stack; w/k slots swapped (permute: no change)
void C_vt62C064::M_5AFE40()
{
    C_vt621F6C* b = (C_vt621F6C*)this;
    if (!enabled_1c0)
        return;
    if (!b->field_20->Lock_45FD90("tpnl_tml::new_draw_timeline", 1))
        return;
    for (int c = 0; c < cols_1d8; c++) {
        int start;
        int end;
        if (c >= cols_1d8 - 1) {
            start = items_1e0[c]->rec_20->field_0;
            end = left_18c + right_194;
        } else {
            start = items_1e0[c]->rec_20->field_0;
            end = items_1e0[c + 1]->rec_20->field_0;
        }
        int w = end - start;
        if (w <= 0)
            w = c >= cols_1d8 - 1;
        for (int k = 0; k < w; k++) {
            int y = top_190;
            float acc = 0.0f;
            for (int p = 1; p < field_1c8; p++) {
                S5B0910* ra;
                S5B0910* rb;
                if (c >= cols_1d8 - 1) {
                    ra = items_1e0[(p - 1) * cols_1d8 + c];
                    rb = ra;
                } else {
                    ra = items_1e0[(p - 1) * cols_1d8 + c];
                    rb = items_1e0[(p - 1) * cols_1d8 + c + 1];
                }
                unsigned char fill;
                unsigned char edge;
                if (mode_1c4 == 1) {
                    fill = (unsigned char)PalColor_5AED70(p, 0, 0);
                    edge = (unsigned char)PalColor_5AED70(p, 1, 0);
                } else {
                    fill = (unsigned char)PalColor_5AED70(p, 2, 0);
                    edge = (unsigned char)PalColor_5AED70(p, 2, 0);
                }
                if (scale_1a4 <= 1.0) {
                    if (mode_1c4 == 1) {
                        b->field_20->VLine_461400(ra->rec_20->field_0, ra->rec_20->field_4,
                                                  ra->rec_20->field_c, fill);
                        b->field_20->VLine_461400(ra->rec_20->field_0,
                                                  ra->rec_20->field_4 + ra->rec_20->field_c,
                                                  ra->rec_20->field_10, edge);
                    } else
                        b->field_20->VLine_461400(ra->rec_20->field_0, ra->rec_20->field_0,
                                                  ra->rec_20->field_8, fill);
                } else if (mode_1c4 == 1) {
                    float h = Lerp_5AFDB0(ra->rec_20->field_8, rb->rec_20->field_8, w, k);
                    int hi = (int)h;
                    acc += h - hi;
                    if (acc >= 1.0) {
                        acc -= 1.0f;
                        hi++;
                    }
                    int lim = bottom_198 + top_190;
                    if (y + hi > lim)
                        hi = lim - y;
                    if (p >= field_1c8 - 1 && y + hi < lim)
                        hi = lim - y;
                    int bc = rb->rec_20->field_c;
                    int e = (int)Lerp_5AFDB0(ra->rec_20->field_c, bc, w, k);
                    if (e < 1 && bc > 0)
                        e = 1;
                    int x = start + k;
                    b->field_20->VLine_461400(x, y, e, fill);
                    b->field_20->VLine_461400(x, e + y, hi - e, edge);
                    y += hi;
                } else {
                    float h = Lerp_5AFDB0(ra->rec_20->field_8, rb->rec_20->field_8, w, k);
                    int hi = (int)h;
                    acc += h - hi;
                    if (acc >= 1.0) {
                        acc -= 1.0f;
                        hi++;
                    }
                    int lim = bottom_198 + top_190;
                    if (y + hi > lim)
                        hi = lim - y;
                    if (p >= field_1c8 - 1 && y + hi < lim)
                        hi = lim - y;
                    b->field_20->VLine_461400(start + k, y, hi, fill);
                    y += hi;
                }
            }
        }
    }
    b->field_20->Unlock_45FE10("tpnl_tml::new_draw_timeline");
}

// 0x5B0220 — draw the special-event markers: per event kind a marker line
// and an icon frame (shape +0x15C), then the two-line labels of kind-3
// events (Win32 GDI on the locked surface DC, font +0x10C).
#ifndef MATCHED_NATIVE
#include "ui/T51E7F0Entry.hpp"
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long c);
extern "C" __declspec(dllimport) int __stdcall TextOutA(void* dc, int x, int y, const char* s, int n);
MATCH_FUNC(0x5B0220)
void C_vt62C064::M_5B0220()
{
    C_vt621F6C* b = (C_vt621F6C*)this;
    if (!enabled_1c0)
        return;
    if (b->field_20->Lock_45FD90("tpnl_tml::new_draw_special_event", 1)) {
        for (int i = 0; i < count_1e4; i++) {
            S5B0870* m = items_1e8[i];
            if (m) {
                short frame;
                switch (m->rec_00->key_00) {
                case 0:
                    b->field_20->VLine_461400(m->x_08, m->y_0c, m->len_10, line_140);
                    frame = 0;
                    break;
                case 1:
                    b->field_20->VLine_461400(m->x_08, m->y_0c, m->len_10, line_140);
                    frame = 1;
                    break;
                case 10:
                    frame = 1;
                    break;
                case 2:
                    b->field_20->VLine_461400(m->x_08, m->y_0c, m->len_10, line_140);
                    frame = 2;
                    break;
                case 4:
                    frame = 7;
                    break;
                case 5:
                    frame = 8;
                    break;
                case 8:
                    frame = 0xd;
                    break;
                case 11:
                    frame = 3;
                    break;
                case 3:
                    frame = -1;
                    break;
                case 14:
                    frame = 0xa;
                    break;
                case 15:
                    frame = 0xb;
                    break;
                case 19:
                    frame = 0xc;
                    break;
                case 20:
                    frame = 9;
                    break;
                default:
                    frame = 0;
                    break;
                }
                if (m->icon_ac == 1)
                    shape_15c->Draw_51EFF0(b->field_20, m->icon_x_24, m->icon_y_28, frame, 0);
            }
        }
        b->field_20->Unlock_45FE10("tpnl_tml::new_draw_special_event");
    }
    if (b->field_20->GetDC_45FE50("tpnl_tml::new_draw_special_event")) {
        SetBkMode(b->field_20->field_38, 1);
        void* old = SelectObject(b->field_20->field_38, font_10c);
        for (int j = 0; j < count_1e4; j++) {
            S5B0870* m = items_1e8[j];
            if (m && m->rec_00->key_00 == 3) {
                int dy = m->rec_00->f08 ? -2 : 5;
                SetTextColor(b->field_20->field_38, text_color_144);
                int x = m->x_08 - strlen(m->text_40) / 2 * line_h_104 + dy;
                int y = b->M_49F620() + field_1a0 + 0x1d;
                if (x > 0xb0) {
                    TextOutA(b->field_20->field_38, x, y, m->text_40, strlen(m->text_40));
                    int y2 = b->M_49F620() + field_1a0 + 0x2c;
                    TextOutA(b->field_20->field_38, x, y2, m->text_78, strlen(m->text_78));
                }
            }
        }
        SelectObject(b->field_20->field_38, old);
        b->field_20->ReleaseDC_45FEA0("tpnl_tml::new_draw_special_event");
    }
}
#endif

// 0x5B0530 — (re)build the graph: free the per-player column records and the
// legend markers, lay out the graph area from the panel rect, find the longest
// player history (player +0x1674 count), derive the column scale, allocate
// (players - 1) * columns 0x5B0910 records, then fill them (0x5AEE00) and
// place the name texts (0x5B0C30).
#ifndef MATCHED_NATIVE
#include "sim/S538660.hpp"
extern void* __cdecl sub_5F8F60(int size);        // operator new
struct T5B0530Player { char pad_00[0x1674]; S538660* res_1674; };   // local view kept: TRIBE player +0x1674 only
WIP_FUNC(0x5B0530)   // scratch-register rotation from the first free loop on (eax/edx), 1cc store scheduled before the 1dc store (tried: inline helpers, delete, new[], store orders, world getter)
void C_vt62C064::M_5B0530()
{
    C_vt621F6C* b = (C_vt621F6C*)this;
    if (items_1e0) {
        for (int i = 0; i < count_1dc; i++) {
            S5B0910* p = items_1e0[i];
            if (p) {
                p->Free_5B0970();
                sub_5F90B0(p);
            }
            items_1e0[i] = 0;
        }
        sub_5F90B0(items_1e0);
        items_1e0 = 0;
    }
    if (items_1e8) {
        for (int j = 0; j < count_1e4; j++) {
            S5B08C0* p = (S5B08C0*)items_1e8[j];
            if (p) {
                p->Free_5B08C0();
                sub_5F90B0(p);
                items_1e8 = 0;
            }
        }
        sub_5F90B0(items_1e8);
        items_1e8 = 0;
    }
    field_1c8 = g_6645c4->field_41c->player_count_48;
    field_1b4 = 0;
    field_1b8 = 0;
    int w = b->M_5C07A0() - 0x3d;
    left_18c = b->M_47DA00() + 0x28;
    top_190 = b->M_49F620() + 0x1a;
    field_19c = b->M_5C07A0() - 0x37;
    field_1a0 = b->M_5C05A0() - 0x62;
    bottom_198 = field_1a0 - 5;
    right_194 = field_19c - 6;
    max_1b0 = 0;
    for (int k = 1; k < field_1c8; k++) {
        int n = ((C_vt621F6C*)((T5B0530Player*)g_6645c4->field_41c->players_4c[k])->res_1674)->M_49F620();
        if (max_1b0 < n)
            max_1b0 = n;
    }
    if (max_1b0 == 0) {
        max_1b0 = 1;
        enabled_1c0 = 0;
    }
    scale_1a4 = (float)w / (float)max_1b0;
    if (scale_1a4 < 1.0f) {
        scale_1a4 = 1.0f;
        steps_1ac = w;
        skip_1d0 = max_1b0 - w;
        skip_1d4 = (float)max_1b0 / (float)skip_1d0;
    } else {
        steps_1ac = max_1b0;
        skip_1d0 = 0;
        skip_1d4 = 0;
    }
    cols_1d8 = steps_1ac;
    count_1dc = (field_1c8 - 1) * steps_1ac;
    field_1cc = cols_1d8;
    items_1e0 = (S5B0910**)sub_5F8F60(count_1dc * 4);
    for (int m = 0; m < count_1dc; m++)
        items_1e0[m] = new S5B0910;
    M_5AEE00();
    M_5B0C30();
}
#endif

MATCH_FUNC(0x5B0800)
S5B0800* S5B0800::Init_5B0800()
{
    int negative = -1;
    *(int*)((char*)this + 4) = negative;
    *(int*)((char*)this + 8) = negative;
    *(int*)((char*)this + 0xc) = negative;
    *(unsigned char*)((char*)this) = 0xff;
    *(int*)((char*)this + 0x10) = 0xbf800000;
    *(int*)((char*)this + 0x14) = 0xbf800000;
    *(int*)((char*)this + 0x18) = 0xbf800000;
    return this;
}

MATCH_FUNC(0x5B0820)
S5B0800* S5B0800::Init_5B0820(char* src)
{
    int negative = -1;
    *(int*)((char*)this + 4) = negative;
    *(int*)((char*)this + 8) = negative;
    *(int*)((char*)this + 0xc) = negative;
    *(int*)((char*)this + 0x10) = 0xbf800000;
    *(int*)((char*)this + 0x14) = 0xbf800000;
    *(int*)((char*)this + 0x18) = 0xbf800000;
    *(unsigned char*)((char*)this) = 0xff;
    *(unsigned char*)((char*)this) = *(unsigned char*)src;
    *(int*)((char*)this + 4) = *(int*)(src + 4);
    *(int*)((char*)this + 0xc) = *(int*)(src + 0xc);
    *(int*)((char*)this + 0x10) = *(int*)(src + 0x10);
    *(int*)((char*)this + 0x14) = *(int*)(src + 0x14);
    *(int*)((char*)this + 0x18) = *(int*)(src + 0x18);
    return this;
}

MATCH_FUNC(0x5B0870)
S5B0870* S5B0870::Init_5B0870()
{
    int zero = 0;
    *(int*)((char*)this) = zero;
    *(int*)((char*)this + 4) = -1;
    *(int*)((char*)this + 8) = zero;
    *(int*)((char*)this + 0xc) = zero;
    *(int*)((char*)this + 0x10) = zero;
    *(unsigned char*)((char*)this + 0x14) = zero;
    *(unsigned char*)((char*)this + 0x15) = zero;
    *(int*)((char*)this + 0x18) = zero;
    *(int*)((char*)this + 0x1c) = zero;
    *(int*)((char*)this + 0x20) = zero;
    *(int*)((char*)this + 0x24) = zero;
    *(int*)((char*)this + 0x28) = zero;
    *(int*)((char*)this + 0x2c) = zero;
    *(int*)((char*)this + 0x30) = zero;
    *(int*)((char*)this + 0x34) = zero;
    *(int*)((char*)this + 0x38) = zero;
    *(int*)((char*)this + 0x3c) = zero;
    *(int*)((char*)this + 0x74) = zero;
    *(int*)((char*)this + 0xac) = zero;
    *(unsigned char*)((char*)this + 0x40) = zero;
    *(unsigned char*)((char*)this + 0x78) = zero;
    return this;
}

MATCH_FUNC(0x5B08F0)
S5B08F0* S5B08F0::Fill_5B08F0()
{
    field_0 = -1;
    field_4 = -1;
    field_8 = -1;
    field_c = -1;
    field_10 = -1;
    return this;
}

// 0x5B08C0..0x5B09E0 — the 0x5B0910 container (two -1 key pairs, a 0x14
// S5B08F0 at +0x20 and a growable S5B0800* list +0x24 cap / +0x28 count /
// +0x2C items) and the holder slot that owns one. Allocation goes through
// operator new (0x5F8F60) + the record init methods (no EH frame).
extern void* __cdecl sub_5F8F60(int size);        // operator new
class S4378C0 { public: void D_4378C0(); };       // folded empty destructor

// Guest-only bodies (folded 0x4378C0 dtor, guest heap).
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B08C0)
void S5B08C0::Free_5B08C0()
{
    S4378C0* p = obj_00;
    if (p) {
        p->D_4378C0();
        sub_5F90B0(p);
        obj_00 = 0;
    }
}

MATCH_FUNC(0x5B0910)
S5B0910* S5B0910::Init_5B0910()
{
    key_00 = -1;
    key_04 = -1;
    field_08 = 0;
    key_0c = -1;
    key_10 = -1;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    rec_20 = 0;
    cap_24 = 0;
    count_28 = 0;
    items_2c = 0;
    S5B08F0* r = (S5B08F0*)sub_5F8F60(0x14);
    if (r)
        rec_20 = r->Fill_5B08F0();
    else
        rec_20 = 0;
    return this;
}

MATCH_FUNC(0x5B0970)
void S5B0910::Free_5B0970()
{
    S4378C0* r = (S4378C0*)rec_20;
    if (r) {
        r->D_4378C0();
        sub_5F90B0(r);
        rec_20 = 0;
    }
    for (int i = 0; i < count_28; i++) {
        S4378C0* p = (S4378C0*)items_2c[i];
        if (p) {
            p->D_4378C0();
            sub_5F90B0(p);
            items_2c[i] = 0;
        }
    }
    if (count_28 > 0)
        sub_5F90B0(items_2c);
}

MATCH_FUNC(0x5B09E0)
int S5B0910::Add_5B09E0(S5B0800* src)
{
    if (src == 0)
        return 0;
    S5B0800* r = (S5B0800*)sub_5F8F60(0x1c);
    if (r)
        r = r->Init_5B0820((char*)src);
    else
        r = 0;
    if (count_28 >= cap_24) {
        S5B0800** n = (S5B0800**)sub_5F8F60((cap_24 + 10) * 4);
        memcpy(n, items_2c, cap_24 * 4);
        sub_5F90B0(items_2c);
        items_2c = n;
        cap_24 += 10;
    }
    items_2c[count_28] = r;
    count_28++;
    return 1;
}
#endif // !MATCHED_NATIVE

// 0x5B0A90 — slot +0xF4: create a text panel at the unscaled rect with the
// font slot `font` (10 when negative) for all four states, the a9/a10
// alignment, a11, and the +0x134..+0x13C colours.
#ifndef MATCHED_NATIVE
#include "ui/C_pnl_txt.hpp"
#include "ui/C_vt622368.hpp"
WIP_FUNC(0x5B0A90)   // regalloc: original keeps `this` in esi outside the font loop and shares the zero register with m8 (ebp); ours spills this and zero = esi (tried: decl orders, permute)
int C_vt62C064::M_5B0A90(int a1, C_pnl_txt** out, int a3, int x, int y, int w, int h,
                         int font, int a9, int a10, int a11)
{
    int m4 = 0;
    int m8 = 0;
    int fonts[4];
    int ids[4];
    *out = (C_pnl_txt*)new C_pnl_txt_4B9F70;
    if (*out != 0 && (*out)->field_dc == 0) {
        ids[0] = font;
        ids[1] = font;
        ids[2] = font;
        ids[3] = font;
        for (int i = 0; i < 4; i++) {
            int* f;
            if (ids[i] >= 0)
                f = (int*)g_6645c4->Entry_41F6A0(ids[i]);
            else
                f = (int*)g_6645c4->Entry_41F6A0(10);
            if (f) {
                fonts[i] = f[0];
                if (m4 <= f[1])
                    m4 = f[1];
                if (m8 <= f[2])
                    m8 = f[2];
            } else
                fonts[i] = 0;
        }
        if ((*out)->M_4BA190(((C_vt621F6C*)this)->field_20, a1, x, y, w, h, fonts, m4, m8,
                             0, 0, 0, 0, 0, 0, 0)) {
            if (a9) {
                if (a10)
                    (*out)->M_4BB9E0(0, 0);
                else
                    (*out)->M_4BB9E0(3, 0);
            } else if (a10)
                (*out)->M_4BB9E0(0, 1);
            else
                (*out)->M_4BB9E0(3, 1);
            (*out)->M_4BBA20(a11);
            (*out)->M_4BBA80(color_134, color_138);
            (*out)->M_4BBA40(0);
            (*out)->M_4BBAA0(color_13c, color_138);
            return 1;
        }
    }
    field_dc = 1;
    return 0;
}

// 0x5B0C30 — place the per-player civ / name texts at the left of each
// player's first graph row (vertically centred on it), filled from the
// civ string (id 0x69, player +0x155) and the player name.
MATCH_FUNC(0x5B0C30)
void C_vt62C064::M_5B0C30()
{
    C_vt621F6C* b = (C_vt621F6C*)this;
    int x = b->M_47DA00() + 6;
    for (int i = 1; i < field_1c8; i++) {
        char civ[128];
        char name[128];
        civ[0] = 0;
        name[0] = 0;
        C_vt622368* p = (C_vt622368*)g_6645c4->field_41c->players_4c[i];
        if (p) {
            g_6645c4->slot_010(0x69, p->b155, 0, (int)civ, 0x80);
            strcpy(name, p->str_98);
            S5B0910* r = items_1e0[cols_1d8 * (i - 1)];
            int h = r->rec_20->field_8;
            int y = r->rec_20->field_4 - b->M_49F620();
            if (h > 0) {
                name_25c[i - 1]->slot_63(name, 0);
                name_25c[i - 1]->slot_05(1);
                civ_23c[i - 1]->slot_63(civ, 0);
                civ_23c[i - 1]->slot_05(1);
                y += (h - 0x20) / 2;
                name_25c[i - 1]->slot_07(x, y, 0xaa, 0x10);
                civ_23c[i - 1]->slot_07(x, y + 0x10, 0xaa, 0x10);
            }
        }
    }
}
#endif

// 0x5B0DB0 — the two RGB colours of graph line <index> (0..7, else white).
MATCH_FUNC(0x5B0DB0)
void C_vt62C064::Colors_5B0DB0(int index, int* fill, int* edge)
{
    switch (index) {
    case 0: *fill = 0xcb9467; *edge = 0x771f0d; return;
    case 1: *fill = 0x5055f5; *edge = 0x1318a9; return;
    case 2: *fill = 0x85aa7c; *edge = 0x205011; return;
    case 3: *fill = 0x94edfc; *edge = 0x2cd5ff; return;
    case 4: *fill = 0xaaa88c; *edge = 0x848439; return;
    case 5: *fill = 0x986678; *edge = 0x511c25; return;
    case 6: *fill = 0xcfd0d0; *edge = 0x808080; return;
    case 7: *fill = 0x81b6e8; *edge = 0x1f9ffb; return;
    default: *fill = 0xffffff; *edge = 0xffffff; return;
    }
}

#ifdef MATCHED_NATIVE
// Native stub for the not-yet-matched marker draw body 0x5AF760.
void C_vt62C064::M_5AF760(S5B0870* m) { (void)m; }
#endif

#include "C_pnl_scbr.hpp"
#include "ui/T51E7F0Entry.hpp"

extern int (__cdecl *g_61C3C8)();

// 0x4B8730 — scrollbar constructor: run the base 0x4A0270 init, clear the
// +0xF8..+0x15C state (intervals +0x160 = 100, +0x164 = 250 ms), set mode
// +0x1BC = 1, install vtable 0x622E60 with panel kind 5 at +0xF2, and empty the
// five rectangles at +0x168..+0x1A8 through SetRect.
extern "C" __declspec(dllimport) int __stdcall SetRect(void* rc, int l, int t, int r, int b);
MATCH_FUNC(0x4B8730)
C_pnl_scbr* C_pnl_scbr::Init_4B8730()
{
    this->Hook_4A0270();
    field_f8 = 0;
    field_fc = 0;
    field_100 = 0;
    field_104 = 0;
    field_108 = 0;
    field_10c = 0;
    field_110 = 0;
    field_114 = 0;
    field_118 = 0;
    field_11c = 0;
    field_120 = 0;
    field_124 = 0;
    field_128 = 0;
    field_12c = 0;
    field_130 = 0;
    field_134 = 0;
    field_138 = 0;
    field_13c = 0;
    field_140 = 0;
    field_144 = 0;
    field_148 = 0;
    field_14c = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    field_15c = 0;
    field_160 = 100;
    field_164 = 250;
    field_1b8 = 0;
    field_1bc = 1;
    field_1c0 = 0;
    field_1c1 = 0;
    field_1c2 = 0;
    field_1c3 = 0;
    field_1c4 = 0;
    field_1c5 = 0;
    *(int*)this = 0x622E60;
    field_f2 = 5;
    field_c4 = 0;
    SetRect(obj_168, 0, 0, 0, 0);
    SetRect(obj_178, 0, 0, 0, 0);
    SetRect(obj_188, 0, 0, 0, 0);
    SetRect(obj_198, 0, 0, 0, 0);
    SetRect(obj_1a8, 0, 0, 0, 0);
    return this;
}


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
#include "ui/T4A03B0.hpp"
#include "ui/S4B88A0.hpp"   // S4B88A0 / T4B88A0 / S4B9D70 / T4B9D70

class Td4b88a0 {
public:
    void Other_4b88a0();
};
class Sd4B8880 {
public:
    Sd4B8880* D_4B8880(int flags);
};
MATCH_FUNC(0x4B8880)
Sd4B8880* Sd4B8880::D_4B8880(int flags)
{
    ((Td4b88a0*)this)->Other_4b88a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4B88A0)
void S4B88A0::M_4B88A0()
{
    *(void**)this = (void*)0x622E60;
    ((T4A03B0*)this)->Other_4A03B0();
}

// 0x4B8CC0 — slot +0x4C scrollbar tick dispatcher. Read the +0x158 mode:
// mode 1 jumps to the one-shot handler at the end; any other mode but 2
// returns 0. In mode 2, bail when +0x14C is clear, then compare the tick delta
// since +0x15C against +0x160 (unsigned) and store the new tick. Switch on
// (+0x148 - 1): case 0 and 1 run the 0x4B93B0 service with (0,0)/(1,0); case 3
// maps the +0x198 rectangle (M_4A1D50(+0x150,+0x154,&+0x198)) and runs
// 0x4B93B0(2,0) on success, else clears +0x14C/+0x158 and dispatches slot 8;
// case 4 does the same for +0x1A8 with 0x4B93B0(3,0). All cases return 0; the
// mode-1 handler compares the delta since +0x15C against +0x164, sets mode 2
// and +0x15C = tick - +0x160, then falls into the shared return.
MATCH_FUNC(0x4B8CC0)
int C_pnl_scbr::M_4B8CC0()
{
    int state = field_158;
    switch (state)
    {
    case 2:
        {
            int z = 0;
            if (field_14c == 0)
                break;
            int t = g_61C3C8();
            if ((unsigned int)(t - field_15c) < (unsigned int)field_160)
                break;
            field_15c = t;
            switch (field_148 - 1)
            {
            case 0:
                M_4B93B0(z, z);
                return 0;
            case 1:
                M_4B93B0(1, z);
                return 0;
            case 3:
                if (M_4A1D50(field_150, field_154, obj_198) == 0)
                {
                    field_14c = z;
                    field_158 = (unsigned char)z;
                    slot_08(1);
                }
                else
                    M_4B93B0(2, z);
                return 0;
            case 4:
                if (M_4A1D50(field_150, field_154, obj_1a8) == 0)
                {
                    field_14c = z;
                    field_158 = (unsigned char)z;
                    slot_08(1);
                }
                else
                    M_4B93B0(3, z);
                return 0;
            }
        }
        break;
    case 1:
        {
            int t = g_61C3C8();
            if ((unsigned int)(t - field_15c) < (unsigned int)field_164)
                break;
            int span = field_160;
            field_158 = 2;
            field_15c = t - span;
        }
        break;
    }
    return 0;
}

#define R168 ((int*)obj_168)
#define R178 ((int*)obj_178)
#define R188 ((int*)obj_188)
// 0x4B9470 — draw the scrollbar: clear +0x38; when it has a draw area and is
// visible and active, pre-draw (slot +0x28), lock the area, draw the
// background frame (0x4B99C0) and the +0x90 bevel, then the two arrow
// rectangles (+0x168 / +0x178, pressed when +0x148 names them and +0x14C is
// set) and the thumb (+0x188) with their frames +0x114/+0x118/+0x11C and
// bevels (0x4B9780); unlock and post-draw (slot +0x2C).
MATCH_FUNC(0x4B9470)
void C_pnl_scbr::M_4B9470()
{
    field_38 = 0;
    if (field_20 && field_70 && field_6c)
    {
        slot_10(0);
        if (field_20->Lock_45FD90(0x6537d0, 1))
        {
            M_4B99C0();
            M_4B9780(0, 1, &field_90);
            if (R168[1] != R168[3] && R168[0] != R168[2])
            {
                M_4B9A20(field_114, (field_148 == 1 && field_14c) ? 1 : 0, R168);
                M_4B9780(1, (field_148 == 1 && field_14c) ? 1 : 0, R168);
            }
            if (R178[1] != R178[3] && R178[0] != R178[2])
            {
                M_4B9A20(field_118, (field_148 == 2 && field_14c) ? 1 : 0, R178);
                M_4B9780(1, (field_148 == 2 && field_14c) ? 1 : 0, R178);
            }
            M_4B9A20(field_11c, 0, R188);
            M_4B9780(1, 0, R188);
            field_20->Unlock_45FE10(0x6537d0);
        }
        slot_11();
    }
}

// 0x4B99C0 — draw frame +0x110 of the +0x10C shape at the panel origin.
#undef R168
#undef R178
#undef R188

MATCH_FUNC(0x4B99C0)
void C_pnl_scbr::M_4B99C0()
{
    int x0, y0, x1, y1;
    if (field_10c && field_110 != -1)
    {
        field_10c->M_51EB90(&x0, &y0, &x1, &y1, field_110);
        field_10c->Draw_51EFF0(field_20, field_0c, field_10, field_110, 0);
    }
}

// 0x4B9A20 — draw frame id (id + 1 when pressed, nudged one pixel right/up)
// of the +0x10C shape centred in rect; with no shape or id -1 let the parent
// redraw the background of rect (slot +0x3C).
MATCH_FUNC(0x4B9A20)
void C_pnl_scbr::M_4B9A20(int id, int pressed, int* rect)
{
    int x0, y0, x1, y1;
    if (field_10c == 0 || id == -1)
    {
        field_40->DrawBackground_3C(rect);
        return;
    }
    field_20->Hook_460660((int)rect);
    field_10c->M_51EB90(&x0, &y0, &x1, &y1, id);
    int x = (rect[2] - rect[0] + 1) / 2 - (x1 - x0 + 1) / 2 - x0 + rect[0];
    int y = (rect[3] - rect[1] + 1) / 2 - (y1 - y0 + 1) / 2 - y0 + rect[1];
    if (pressed)
    {
        x++;
        y--;
    }
    field_10c->Draw_51EFF0(field_20, x, y, id + (pressed != 0), 0);
}

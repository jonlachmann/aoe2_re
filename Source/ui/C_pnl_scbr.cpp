#include "C_pnl_scbr.hpp"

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
extern int __cdecl sub_5F90B0(int a1);
#include "ui/T4A03B0.hpp"
class S4B88A0 {
public:
    void M_4B88A0();
};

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
        sub_5F90B0((int)this);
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
    int state = *(unsigned char*)((char*)this + 0x158);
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
            switch (*(unsigned char*)((char*)this + 0x148) - 1)
            {
            case 0:
                M_4B93B0(z, z);
                return 0;
            case 1:
                M_4B93B0(1, z);
                return 0;
            case 3:
                if (M_4A1D50(field_150, field_154, (char*)this + 0x198) == 0)
                {
                    field_14c = z;
                    *(unsigned char*)((char*)this + 0x158) = (unsigned char)z;
                    slot_008(1);
                }
                else
                    M_4B93B0(2, z);
                return 0;
            case 4:
                if (M_4A1D50(field_150, field_154, (char*)this + 0x1a8) == 0)
                {
                    field_14c = z;
                    *(unsigned char*)((char*)this + 0x158) = (unsigned char)z;
                    slot_008(1);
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
            *(unsigned char*)((char*)this + 0x158) = 2;
            field_15c = t - span;
        }
        break;
    }
    return 0;
}

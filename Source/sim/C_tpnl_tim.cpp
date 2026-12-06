// C_tpnl_tim — in-game timer/clock panel (tpnl_tim). Idle tick at 0x5ACC70.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

#include "sim/C_tpnl_tim.hpp"
#include "sim/S5AGetBulk.hpp"

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);
// 0x4D6FC0 — choose the timer text color pair for a color selector value.
extern "C" void __cdecl sub_4D6FC0(int v, int* color, int* shade);
extern unsigned long (__stdcall *g_61C3C8)();

// Helpers for 0x5AC4A0 (same panel draw-device shapes as 0x4B6AA0).
struct S5AC4Area20 {
    int field_00;                  // +0x00
    char pad_04[0x14];
    int field_18;                  // +0x18 width
};
class S5AC4Draw {
public:
    void Destroy_45FA20();
};
class S5AC4Area208 {
public:
    S5AC4Area208(char* name, int a2);
    char pad_00[0x208];
};
class S5AC4Effect {
public:
    int M_45FB60(int a1, int a2, int a3, int a4, int a5);
};
struct S5AC4Rect {
    int x_0, y_4, w_8, h_c;
};
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);
extern void* __cdecl sub_5F8F60(int n);

class Td5ac410 {
public:
    void Other_5ac410();
};
class Sd5AC3F0 {
public:
    Sd5AC3F0* D_5AC3F0(int flags);
};
MATCH_FUNC(0x5AC3F0)
Sd5AC3F0* Sd5AC3F0::D_5AC3F0(int flags)
{
    ((Td5ac410*)this)->Other_5ac410();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x5AC4A0 — vtable +0x0C: configure the timer panel's rect, cull the old draw
// area and create the 0x208 one, then copy the rect or clear the two sentinels
// and notify slot +0x20. Same panel body shape as 0x4B6AA0 on C_pnl_msg.
MATCH_FUNC(0x5AC4A0)
void C_tpnl_tim::M_5AC4A0(int a1, int a2, int a3, int a4)
{
    M_4A0630(a1, a2, a3, a4);
    int old;
    S5AC4Area208* p;
    if (field_14 <= field_170 && field_18 <= field_174 &&
        field_170 + a1 < field_20->field_18)
        goto tail;
    if (field_134 != 0) {
        g_61C098((void*)field_134);
        field_134 = 0;
    }
    old = field_138;
    if (old != 0) {
        ((S5AC4Draw*)old)->Destroy_45FA20();
        sub_5F90B0((void*)old);
        field_138 = 0;
    }
    p = new S5AC4Area208((char*)0x65D2B0, 0);
    field_138 = (int)p;
    ((S5AC4Effect*)p)->M_45FB60(field_20->field_00, field_14, field_18, 0, 0);
    field_170 = field_14;
    field_174 = field_18;
    field_13c = 0;
    field_140 = 0;
    field_144 = field_14 - 1;
    field_148 = field_18 - 1;
    field_134 = g_61C088(0, 0, field_144, field_148);
tail:
    if (field_138 != 0) {
        *(S5AC4Rect*)&rect_14c = *(S5AC4Rect*)&field_13c;
    } else {
        field_170 = -1;
        field_174 = -1;
    }
    field_f7 = 1;
    v_020(1);
}

// 0x5AC630 — refresh the player array pointer and the start timestamp.
MATCH_FUNC(0x5AC630)
void C_tpnl_tim::Refresh_5AC630()
{
    field_118 = (C_tpnl_tim_Clock*)(*(void**)((char*)g_tpnl_tim_6645C4 + 0x41c));
    field_120 = g_61C3C8();
}

// 0x5AC660 — select the display mode and player index: refresh +0x104/+0x11C,
// derive the color pair, set the icon state, notify slots and redraw.
MATCH_FUNC(0x5AC660)
void C_tpnl_tim::SetPlayer_5AC660(int mode, int index)
{
#ifndef MATCHED_NATIVE
    if (field_104 == mode && (field_11c == 0 || field_11c->field_9c == index))
        return;
    field_104 = mode;
    if (index > 0)
        field_11c = field_118->field_4c[index];
    else
        field_11c = 0;
    if (field_11c != 0)
        sub_4D6FC0(field_11c->field_158->field_4, &field_fc, &field_100);
    else
    {
        field_fc = 0xffffff;
        field_100 = 0;
    }
    if (field_104 == 1 || field_104 == 2)
        field_10c = 1;
    else
        field_10c = 2;
    if (field_104 == 0)
        v_014(0);
    else
        v_014(1);
    v_020(1);
    field_40->v_020(1);
    v_04c();
#endif
}

MATCH_FUNC(0x5AC760)
int S5AGetBulk::Get_5AC760()
{
    return *(int*)((char*)this + 0x104);
}

// 0x5ACC70 — tpnl_tim idle tick: base idle, compute the value for the mode
// (+0x104) into +0x124, and redraw self and +0x40 when it changed.
MATCH_FUNC(0x5ACC70)
int C_tpnl_tim::HandleIdle_5ACC70()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    Base_4A1160();
    switch (field_104)
    {
    case 0:
        return 0;
    case 1:
        field_124 = (timeGetTime() - field_120) / 1000;
        break;
    case 2:
        field_124 = field_118->field_10 / 1000;
        break;
    case 3:
        field_124 = (int)field_118->field_210;
        break;
    case 4:
        if (field_11c)
        {
            int v;
            g_tpnl_tim_6645C4->M_422290(field_11c->field_9c, &v);
            field_124 = v;
        }
        else
            field_124 = 0;
        break;
    case 5:
        if (field_11c && field_11c->field_1670 != -1.0f)
            field_124 = (int)field_11c->field_1670;
        else
            field_124 = 0;
        break;
    case 6:
        if (field_11c && field_11c->field_166c != -1.0f)
            field_124 = (int)field_11c->field_166c;
        else
            field_124 = 0;
        break;
    }
    if (field_124 != field_128)
    {
        v_020(1);
        field_40->v_020(1);
        field_128 = field_124;
    }
    return 0;
#endif
}

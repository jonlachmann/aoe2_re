// C_global_669558 — bodies moved out of free_game.cpp by the class map's
// "0x669558" cluster. That attribution is wrong for 0x428460/0x428470: they are
// C_global_66451C (comm object) methods (0x4316A0 calls 0x428470 with
// ecx = this; the app calls 0x428460 on its +0x1B0 comm object). 0x669558 is the
// logger handle passed to 0x4378C0.
#include "Function.hpp"
#include "matched_mem.h"
#include "globals.hpp"
#include "game/C_global_66451C.hpp"
#include "game/Sc439CB0.hpp"

extern void __cdecl sub_4378C0(int a1, ...);

// The +0x130C window handle is reported through PostMessageA and the 0x4378C0
// logger by the two wrappers below.
extern int (__stdcall *g_61C32C)(int a1, int a2, int a3, int a4);

MATCH_FUNC(0x428460)
void C_global_66451C::M_428460(int a1)
{
    M_428470(a1, 0);
}

// 0x428470 — post a 0x400 (WM_USER) message to the +0x130C window with the
// two arguments, then log the same pair through 0x4378C0.
MATCH_FUNC(0x428470)
void C_global_66451C::M_428470(int a1, int a2)
{
    int hwnd = field_130c;
    g_61C32C(hwnd, 0x400, a1, a2);
    sub_4378C0(g_669558, 0x64db80, a1, a2);
}

// 0x439CB0 — constructor seeding the 0x37 0x24-stride records.
extern void __cdecl Hook_439CB0_log(int a1, int a2, int a3);
MATCH_FUNC(0x439CB0)
Sc439CB0* Sc439CB0::Init_439CB0(int a1)
{
    field_0 = a1;
    field_4 = 0x3e8;
    field_8 = 0xa;
    Hook_439CB0_log(g_669558, 0x651134, 0xa);
    int v = 1;
    field_c = v;
    field_24 = v;
    field_1c = v;
    field_18 = 0;
    field_20 = 0;
    field_28 = 0;
    field_2c = 0;
    field_14 = 0;
    field_10 = 0;
    int* rec = &recs_38[0].field_8;
    for (int i = 0; i < 0x37; i++) {
        rec[-1] = 0;
        rec[0] = 0;
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = 0;
        rec[5] = 0;
        rec[6] = 0;
        rec[-2] = 0;
        rec += 0x24 / 4;
    }
    field_34 = 0x28;
    return this;
}

// 0x439D40 — clear the 55 0x24-byte records (+0x38..+0x7F4); returns the end
// pointer (written against raw dword offsets: records at self[14..]).
MATCH_FUNC(0x439D40)
int* Sc439CB0::Clear_439D40()
{
    int* result = ((int*)this) + 16;
    int v2 = 55;
    do {
        *(result - 1) = 0;
        *result = 0;
        result[1] = 0;
        result[2] = 0;
        result[3] = 0;
        result[4] = 0;
        result[5] = 0;
        result[6] = 0;
        *(result - 2) = 0;
        result += 9;
        --v2;
    } while (v2);
    return result;
}

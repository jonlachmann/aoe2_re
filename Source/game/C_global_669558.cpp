// C_global_669558 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


extern int g_669558;
extern void __cdecl sub_4378C0(int a1, ...);

// 0x437BF0 — call a two-argument app helper with the global and a constant.
extern int g_669558;
extern void __cdecl sub_4378C0(int a1, ...);

// Global game/app object at 0x669558: the +0x130C window handle is reported
// through PostMessageA and the 0x4378C0 logger by the two wrappers below.
extern int (__stdcall *g_61C32C)(int a1, int a2, int a3, int a4);
class T669558 {
public:
    char pad_00[0x130c];
    int field_130c;               // +0x130C window handle
    void M_428460(int a1);
    void M_428470(int a1, int a2);
};

// 0x439CB0 — constructor seeding the 0x37 0x24-stride records.
extern void __cdecl Hook_439CB0_log(int a1, int a2, int a3);
class Sc439CB0 {
public:
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    int field_2c;                 // +0x2C
    int field_30;                 // +0x30
    int field_34;                 // +0x34
    Sc439CB0* Init_439CB0(int a1);
};
MATCH_FUNC(0x428460)
void T669558::M_428460(int a1)
{
    M_428470(a1, 0);
}

// 0x428470 — post a 0x400 (WM_USER) message to the +0x130C window with the
// two arguments, then log the same pair through 0x4378C0.
MATCH_FUNC(0x428470)
void T669558::M_428470(int a1, int a2)
{
    int hwnd = field_130c;
    g_61C32C(hwnd, 0x400, a1, a2);
    sub_4378C0(g_669558, 0x64db80, a1, a2);
}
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
    int* rec = (int*)((char*)this + 0x40);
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

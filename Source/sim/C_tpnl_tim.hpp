// C_tpnl_tim — in-game timer/clock panel (tpnl_tim, vtable 0x62BEF0). This is
// the authoritative class view for the timer panel TU. The field offsets below
// are the proven panel-relative offsets used by the matched bodies (panel base
// width/height at +0x14/+0x18, the draw area at +0x20, timer fields from
// +0x104). The vtable slots stay flat here until the base C_vt621F6C view is
// reconciled.
#pragma once

#include "Function.hpp"

class C_tpnl_tim_Child {
public:
    virtual void v_000();
    virtual void v_004();
    virtual void v_008();
    virtual void v_00c();
    virtual void v_010();
    virtual void v_014();
    virtual void v_018();
    virtual void v_01c();
    virtual void v_020(int a);
};

struct C_tpnl_tim_Player;          // defined below
struct T5AC660Color {
    char pad_00[4];
    int field_4;                   // +0x04 color selector
};
struct C_tpnl_tim_Clock {
    char pad_00[0x10];
    unsigned long field_10;        // +0x10 elapsed game time (ms)
    char pad_14[0x4c - 0x14];
    C_tpnl_tim_Player** field_4c;  // +0x4C player array
    char pad_50[0x210 - 0x50];
    float field_210;               // +0x210
};

struct C_tpnl_tim_Player {
    char pad_00[0x9c];
    int field_9c;                  // +0x9C
    char pad_a0[0x158 - 0xa0];
    T5AC660Color* field_158;       // +0x158 color record
    char pad_15c[0x166c - 0x15c];
    float field_166c;              // +0x166C
    float field_1670;              // +0x1670
};

class C_tpnl_tim_App {
public:
    int M_422290(int a, int* out);
};
extern C_tpnl_tim_App* g_tpnl_tim_6645C4;

class C_tpnl_tim {
public:
    virtual void v_000();
    virtual void v_004();
    virtual void v_008();
    virtual void v_00c();
    virtual void v_010();
    virtual void v_014(int a);
    virtual void v_018();
    virtual void v_01c();
    virtual void v_020(int a);
    virtual void v_024();
    virtual void v_028();
    virtual void v_02c();
    virtual void v_030();
    virtual void v_034();
    virtual void v_038();
    virtual void v_03c();
    virtual void v_040();
    virtual void v_044();
    virtual void v_048();
    virtual void v_04c();
    char pad_04[0x14 - 0x04];
    int field_14;                  // +0x14 width (panel base)
    int field_18;                  // +0x18 height (panel base)
    int field_1c;                  // +0x1C name pointer (panel base)
    struct S5AC4Area20* field_20;  // +0x20 draw area (panel base)
    char pad_24[0x40 - 0x24];
    C_tpnl_tim_Child* field_40;    // +0x40
    char pad_44[0x6c - 0x44];
    int field_6c;                  // +0x6C active (panel base)
    int field_70;                  // +0x70 visible (panel base)
    char pad_74[0x90 - 0x74];
    struct C_tpnl_tim_Rect { int x, y, w, h; } rect_90;   // +0x90 (panel base)
    char pad_a0[0xf7 - 0xa0];
    unsigned char field_f7;        // +0xF7 (panel base flag)
    char pad_f8[0xfc - 0xf8];
    int field_fc;                  // +0xFC color
    int field_100;                 // +0x100 shade
    int field_104;                 // +0x104 display mode
    char pad_108[0x10c - 0x108];
    int field_10c;                 // +0x10C icon state (1/2)
    char pad_110[0x118 - 0x110];
    C_tpnl_tim_Clock* field_118;   // +0x118
    C_tpnl_tim_Player* field_11c;  // +0x11C
    unsigned long field_120;       // +0x120 start time
    int field_124;                 // +0x124 current value
    int field_128;                 // +0x128 shown value
    char pad_12c[0x134 - 0x12c];
    int field_134;                 // +0x134 old draw handle (released via 0x61C098)
    int field_138;                 // +0x138 owned 0x208 draw area
    int field_13c;                 // +0x13C rect x
    int field_140;                 // +0x140 rect y
    int field_144;                 // +0x144 rect w
    int field_148;                 // +0x148 rect h
    int rect_14c[4];               // +0x14C copied rect
    C_tpnl_tim_Rect rect_15c;      // +0x15C (0x5ACC00)
    char pad_16c[0x170 - 0x16c];
    int field_170;                 // +0x170 run edge x (default -1)
    int field_174;                 // +0x174 run edge y (default -1)
    void M_4A0630(int a1, int a2, int a3, int a4);
    void M_5AC4A0(int a1, int a2, int a3, int a4);
    void Base_4A1160();
    int HandleIdle_5ACC70();
    void Refresh_5AC630();
    void SetPlayer_5AC660(int mode, int index);
    void GetRect_5ACC00(C_tpnl_tim_Rect* out);
    C_tpnl_tim* D_5AC3F0(int flags);   // 0x5AC3F0 scalar deleting dtor
};

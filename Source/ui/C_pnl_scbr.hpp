// C_pnl_scbr — pnl_scbr, vtable 0x622E60 (61 slots: no slots of its own).
// The ctor 0x4B8730 calls the panel-base ctor 0x4A0270: derives from
// C_vt621F6C. 0x4B8CC0 overrides slot 19 (+0x4C).
#pragma once

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

class T51E7F0Entry;

class C_pnl_scbr : public C_vt621F6C {
public:
    int field_f8;      // +0xF8
    int field_fc;      // +0xFC
    int field_100;     // +0x100
    int field_104;     // +0x104
    int field_108;     // +0x108
    T51E7F0Entry* field_10c;  // +0x10C arrow/thumb shape
    int field_110;     // +0x110 background frame (-1 = none)
    int field_114;     // +0x114
    int field_118;     // +0x118
    int field_11c;     // +0x11C
    int field_120;     // +0x120
    int field_124;     // +0x124
    int field_128;     // +0x128
    int field_12c;     // +0x12C
    int field_130;     // +0x130
    int field_134;     // +0x134
    int field_138;     // +0x138
    int field_13c;     // +0x13C
    int field_140;     // +0x140
    int field_144;     // +0x144
    unsigned char field_148;      // +0x148 switch state
    char pad_149[0x14c - 0x149];
    int field_14c;               // +0x14C active flag
    int field_150;               // +0x150
    int field_154;               // +0x154
    unsigned char field_158;      // +0x158 mode byte
    char pad_159[0x15c - 0x159];
    int field_15c;               // +0x15C last tick
    int field_160;               // +0x160 first interval
    int field_164;               // +0x164 second interval
    char obj_168[0x10];          // +0x168 rectangle block
    char obj_178[0x10];          // +0x178 rectangle block
    char obj_188[0x10];          // +0x188 rectangle block
    char obj_198[0x10];          // +0x198 rectangle block
    char obj_1a8[0x10];          // +0x1A8 rectangle block
    int field_1b8;               // +0x1B8 orientation mode
    int field_1bc;               // +0x1BC
    unsigned char field_1c0, field_1c1, field_1c2, field_1c3, field_1c4, field_1c5;  // +0x1C0..+0x1C5

    C_pnl_scbr* Init_4B8730();
    void M_4B93B0(int a1, int a2);       // unresolved callee at 0x4B93B0
    int M_4B8CC0();                      // slot 19 override
    void M_4B9470();                     // draw
    void M_4B9780(int a, int b, int* rect);  // unresolved callee (bevel)
    void M_4B99C0();                     // background frame
    void M_4B9A20(int id, int pressed, int* rect);  // arrow/thumb frame
    int MouseDown_4B8E20(int x, int y, int ctrl, int shift);
    int MouseMove_4B8FA0(int x, int y, int ctrl, int shift);
    int MouseUp_4B9360(int x, int y, int ctrl, int shift);
    void M_4B8B20(int pos);              // 0x4B8B20 set position, place the thumb
    void DrawAll_4B9600();
    void M_4B97B0(int a, int pressed, int x0, int y0, int x1, int y1);
    C_pnl_scbr* D_4B8880(int flags);   // 0x4B8880 scalar deleting dtor
};

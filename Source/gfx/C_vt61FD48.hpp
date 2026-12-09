// C_vt61FD48 — vtable class 0x61FD48: a panel_ez game screen with eight
// player rows (+0x8D0 player ids, +0x844/+0x864 per-row check boxes) and the
// civ icon shape at +0x8C8; ok button +0x8A4.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

class T44EBB0Shape {
public:
    void M_51EFF0(void* area, int x, int y, int a4, int a5);
};
class T44EB40Check {
public:
    int Get_4AF9F0();
};

class C_vt61FD48 : public C_vt622060 {
public:
    char pad_484[0x844 - 0x484];
    T44EB40Check* checkA_844[8];  // +0x844
    T44EB40Check* checkB_864[8];  // +0x864
    char pad_884[0x89c - 0x884];
    int field_89c;                // +0x89C (no icons when set)
    char pad_8a0[0x8a4 - 0x8a0];
    C_vt621F6C* ok_8a4;           // +0x8A4 ok button
    char pad_8a8[0x8c8 - 0x8a8];
    T44EBB0Shape* shape_8c8;      // +0x8C8 civ icon shape
    char pad_8cc[0x8d0 - 0x8cc];
    int players_8d0[8];           // +0x8D0 player id per row (0 = empty)
    int field_8f0;                // +0x8F0 row y offset

    void M_4A2F40();              // panel_ez draw
    void Apply_44EB40();
    void Draw_44EBB0();
    int M_44ECF0(int a1, int x, int y, int a4, int a5);
    C_vt61FD48* D_44E2D0(int flags);   // 0x44E2D0 scalar deleting dtor (slot 0)
};

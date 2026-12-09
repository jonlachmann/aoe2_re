// C_vt61F084 — vtable class 0x61F084: a panel_ez game screen that lists the
// players (one 0x1E-pixel row each) with their civ icon drawn by the +0x9A8
// shape (0x51EFF0).
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

class T44B330Shape {
public:
    void M_51EFF0(void* area, int x, int y, int a4, int a5);
};

class C_vt61F084 : public C_vt622060 {
public:
    char pad_484[0x9a8 - 0x484];
    T44B330Shape* shape_9a8;      // +0x9A8 civ icon shape

    void M_4A2F40();              // panel_ez draw
    void Draw_44B330();
    C_vt61F084* D_44A240(int flags);   // 0x44A240 scalar deleting dtor (slot 0)
};

// C_vt61FEAC — vtable class 0x61FEAC: a panel_ez game dialog (base dtor
// 0x4B11A0) with an ok button at +0x800 and a second child at +0x804.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

class C_vt61FEAC : public C_vt622060 {
public:
    char pad_484[0x800 - 0x484];
    C_vt621F6C* ok_800;           // +0x800 ok button
    C_vt621F6C* field_804;        // +0x804

    int M_44F170(int a1, int x, int y, int a4, int a5);
    C_vt61FEAC* D_44EF00(int flags);   // 0x44EF00 scalar deleting dtor (slot 0)
};

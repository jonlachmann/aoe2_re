// C_vt61F71C — vtable class 0x61F71C: a panel_ez game screen (base ctor
// 0x4B0F30 / dtor 0x4B11A0) with a child at +0x804 and three buttons at
// +0x808..+0x810 that report 0/1/2 to the parent (+0x40).
#pragma once

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

class C_vt61F71C {
public:
    char pad_00[0x40];
    C_vt621F6C* field_40;         // +0x40 parent panel
    char pad_44[0x800 - 0x44];
    char field_800;               // +0x800
    char pad_801[3];
    C_vt621F6C* field_804;        // +0x804
    C_vt621F6C* buttons_808[3];   // +0x808 buttons (parent code 0/1/2)

    int M_44CB40(void* who, int code, int a3, int a4);
    int M_4A6360(void* who, int code, int a3, int a4);
    C_vt61F71C* D_44C7D0(int flags);   // 0x44C7D0 scalar deleting dtor (slot 0)
};

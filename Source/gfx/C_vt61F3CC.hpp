// C_vt61F3CC — vtable class 0x61F3CC (skeleton: Source/skeleton/gfx/
// C_vt61F3CC_61F3CC.h holds all slots and lifted methods). A panel_ez game
// screen (base ctor 0x4B0F30 / dtor 0x4B11A0) with one list (+0x804) and
// four more child panels; picking a list entry stores its +0x814/+0x818
// values and notifies the parent (+0x40).
#pragma once

#include "Function.hpp"
#include "ui/C_pnl_lst.hpp"

class C_vt61F3CC {
public:
    char pad_00[0x40];
    C_vt621F6C* field_40;         // +0x40 parent panel
    char pad_44[0x800 - 0x44];
    C_vt621F6C* field_800;        // +0x800
    C_pnl_lst* field_804;         // +0x804 list
    C_vt621F6C* field_808;        // +0x808
    C_vt621F6C* field_80c;        // +0x80C ok button
    C_vt621F6C* field_810;        // +0x810 cancel button
    unsigned short field_814;     // +0x814 picked entry (0x4BCE60)
    int field_818;                // +0x818 picked entry data (0x4BCE80)

    unsigned short Get_44B9D0();
    int Get_44B9E0();
    int M_44BC70(void* who, int code, int a3, int a4);
    int M_4A6360(void* who, int code, int a3, int a4);
    C_vt61F3CC* D_44B9F0(int flags);   // 0x44B9F0 scalar deleting dtor
};

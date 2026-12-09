// C_vt61D6C4 — vtable class 0x61D6C4 (skeleton: Source/skeleton/app/
// C_vt61D6C4_61D6C4.h holds all slots and lifted methods).
// This TU carries the single byte-verified three-word initializer (0x4118B0).
#pragma once

#include "Function.hpp"

class C_vt61D6C4 {
public:
    void* vtbl_00;                // +0x00
    int field_04;                 // +0x04
    int field_08;                 // +0x08
    int value_0c[8];              // +0x0C
    int field_2c[8];              // +0x2C
    int field_4c[8];              // +0x4C
    int count_6c;                 // +0x6C

    void Init_4118B0();
    C_vt61D6C4* Init_411840(int n);
    int Get_4118C0(int index);
    void Add_4118E0(int index, int v);
    C_vt61D6C4* D_411820(int flags);   // 0x411820 scalar deleting dtor
};

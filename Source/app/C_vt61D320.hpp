// C_vt61D320 — vtable class 0x61D320 (skeleton: Source/skeleton/app/
// C_vt61D320_61D320.h holds all slots and lifted methods).
// This TU carries the single byte-verified vtable-pointer store (0x40A0C0).
#pragma once

#include "Function.hpp"

// Build-plan item base (ctor 0x409FD0): ids, a 64-byte name, a point and
// three trailing ints.
class C_vt61D320 {
public:
    void* vtbl_00;                // +0x00
    int field_04;                 // +0x04
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C
    char name_10[0x40];           // +0x10
    float field_50;               // +0x50
    float field_54;               // +0x54
    float field_58;               // +0x58
    int field_5c;                 // +0x5C
    int field_60;                 // +0x60
    int field_64;                 // +0x64
    int field_68;                 // +0x68

    void SetVt_40A0C0();
    C_vt61D320* Init_409F50();      // 0x409F50 default ctor
    C_vt61D320* Init_409FD0(int a1, int a2, int a3, char* name, float x, float y,
                            float z, int a8, int a9, int a10);
};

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
    float field_5c;                // +0x5C
    float field_60;                // +0x60
    float field_64;                // +0x64
    int field_68;                 // +0x68

    void SetVt_40A0C0();
    C_vt61D320* Init_409F50();      // 0x409F50 default ctor
    C_vt61D320* Init_409FD0(int a1, int a2, int a3, char* name, float x, float y,
                            float z, float a8, float a9, float a10);
    C_vt61D320* Copy_40A040(C_vt61D320* src);   // 0x40A040 copy ctor
    char* Name_40A0D0();            // +0x10
    float Get_40A0E0();             // +0x50
    float Get_40A0F0();             // +0x54
    float Get_40A100();             // +0x58
    float Get_40A110();             // +0x5C
    float Get_40A120();             // +0x60
    float Get_40A130();             // +0x64
    int Get_40A140();               // +0x68
    void SetInt_40A150(int v);      // +0x50
    void SetInt_40A160(int v);      // +0x54
    void SetInt_40A170(int v);      // +0x58
    void SetInt_40A180(int v);      // +0x68
    C_vt61D320* D_409FB0(int flags);   // 0x409FB0 scalar deleting dtor
};

// C_vt6291AC — vtable class 0x6291AC (skeleton: Source/skeleton/sim/
// C_vt6291AC_6291AC.h). This TU carries the 30-byte initializer 0x54B1F0: it
// zeroes +0x44 and writes -1 to +0x4C of the subobject at +0x08, stores the
// vtable, then tail-jumps into 0x409630. That target is a placeholder until its
// own class TU carries the body.
#pragma once

#include "Function.hpp"
#include "sim/T409630.hpp"

class C_vt6291AC {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_6[0x2];
    int* object;                  // self[2]
    char pad_c[0x14];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[0x4];
    int field_30;                 // +0x30
    char pad_34[0xc];
    float field_40;               // +0x40
    float field_44;               // +0x44
    void Init_54B1F0();
    C_vt6291AC* D_54B0D0(int flags);   // 0x54B0D0 scalar deleting dtor
    C_vt6291AC* Init_54B1A0(int a1, int a2, int a3, int a4, int a5);
    int Get_54BDB0();
    int Get_54BDE0();
};

// C_vt628608 — vtable class 0x628608 (skeleton: Source/skeleton/app/
// C_vt628608_628608.h holds all slots and lifted methods).
// This TU carries the single byte-verified byte store plus pointer-chain dword
// pull (0x5410B0).
#pragma once

#include "Function.hpp"

class C_vt628608 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void SetCode_5C(int code);                        // +0x5C
    short type_04;                // +4
    char pad_6[0x2];
    void* field_8;                // +0x08, generic pointer
    unsigned char field_C;        // +0x0C
    char pad_0D[0x2C - 0x0D];
    int field_2C;                 // +0x2C

    void M_5410B0(unsigned char v);
    C_vt628608* Init_541020(int a1, int a2);
    void M_541080(char a);
};

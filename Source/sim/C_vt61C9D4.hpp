// C_vt61C9D4 — unit action class 0x61C9D4 (action type 0xD; skeleton:
// Source/skeleton/app/C_vt61C9D4_61C9D4.h holds all slots and lifted methods).
// Derives from the base action C_vt61C524 (0x4095A0 / 0x409600): type word
// +0x04, actor +0x08, state byte +0x0C, target +0x10.
// Bodies: 0x405680 / 0x405710 in app/C_vt61C9D4.cpp, 0x54ADD0 in sim/C_vt61C9D4.cpp.
#pragma once

#include "Function.hpp"
#include "app/C_vt61C524.hpp"

class C_vt61C9D4 : public C_vt61D2C0 {
public:
    void SetByte_54ADD0(unsigned char v);   // 0x54ADD0 state byte +0x0C
    C_vt61C9D4* Init_405680(int a1, int a2);   // 0x405680 load ctor wrapper
    void M_405710(char a1);       // 0x405710 slot +0x1C
};

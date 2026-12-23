// RGE_Action_Guard — unit action class 0x61C9D4 (action type 0xD; skeleton:
// Source/skeleton/app/C_vt61C9D4_61C9D4.h holds all slots and lifted methods).
// Derives from the base action RGE_Action_Attack (0x4095A0 / 0x409600): type word
// +0x04, actor +0x08, state byte +0x0C, target +0x10.
// Bodies: 0x405680 / 0x405710 in app/C_vt61C9D4.cpp, 0x54ADD0 in sim/C_vt61C9D4.cpp.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "app/C_vt61C524.hpp"

// vtable 0x61C9D4 (was C_vt61C9D4)
class RGE_Action_Guard : public RGE_Action {
public:
    void SetByte_54ADD0(unsigned char v);   // 0x54ADD0 state byte +0x0C
    RGE_Action_Guard* Init_405680(int a1, PTRINT a2);   // 0x405680 load ctor wrapper
    void M_405710(char a1);       // 0x405710 slot +0x1C
};

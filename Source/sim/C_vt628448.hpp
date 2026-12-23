// C_vt628448 — vtable class 0x628448 (skeleton: Source/skeleton/app/
// C_vt628448_628448.h holds all slots and lifted methods).
// Unit action (code 0x85) on the action base (sim/TActionView.hpp).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/TActionView.hpp"

class C_vt628448 : public RGE_Action {
public:
    C_vt628448* Init_540750(int a1, PTRINT a2);
    void Activate_540800(unsigned char unused);         // slot +0x1C
    void SetState_540820(unsigned char s);       // slot +0x5C
    char Update_5409A0();                        // slot +0x28
    PTRINT Get_540BD0();
    PTRINT Get_540BE0();
    void Save_53CD40(PTRINT a1);        // 0x53CD40 (body in sim/C_vt6280B4.cpp)
};

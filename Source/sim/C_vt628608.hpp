// C_vt628608 — vtable class 0x628608 (skeleton: Source/skeleton/app/
// C_vt628608_628608.h holds all slots and lifted methods).
// Unit action (code 0x79) on the action base (sim/TActionView.hpp).
#pragma once

#include "Function.hpp"
#include "sim/TActionView.hpp"

class C_vt628608 : public RGE_Action {
public:
    C_vt628608* Init_541020(int a1, int a2);
    C_vt628608* Init_541050(int a1, int a2);
    void Activate_541080(char a);                       // slot +0x1C
    void SetState_5410B0(unsigned char v);              // slot +0x5C
    char Update_5410E0();                        // slot +0x28
};

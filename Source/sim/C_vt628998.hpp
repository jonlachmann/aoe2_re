// C_vt628998 — vtable class 0x628998 (skeleton: Source/skeleton/sim/
// C_vt628998_628998.h holds all slots and lifted methods).
// Unit action (code 0x7B) on the action base (sim/TActionView.hpp). The unit
// pointer at +8 is read through raw per-body chains.
#pragma once

#include "Function.hpp"
#include "sim/TActionView.hpp"

struct C544FD0 {
    int field_0;
    float field_4;
};

struct B544FD0 {
    char pad_00[0xa8];
    C544FD0* field_a8;
};

struct A544FD0 {
    char pad_00[0xc];
    B544FD0* field_c;
};

class U544EA0Unit;   // the worked unit view (sim/C_vt628998.cpp)
class C_vt628998 : public C_vt61D2C0 {
public:
    // +0x08 unit_08: the unit (chains through +0x0C player -> +0xA8 attributes)
    // +0x2C timer_2c: job time left (from attribute +0xF8)
    int field_40;                 // +0x40

    C_vt628998* D_544D60(int flags);   // 0x544D60 scalar deleting dtor
    C_vt628998* Init_544D80(int a1, int a2);
    void Activate_544E20(char a);                       // slot +0x1C
    void SetState_544E70(unsigned char v);              // slot +0x5C
    char Update_544EA0();                        // slot +0x28
    int Stop_544FD0();
    void Progress_545000(short* pct);   // 0x545000
};

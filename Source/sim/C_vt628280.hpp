// C_vt628280 — vtable class 0x628280 (skeleton: Source/skeleton/sim/
// C_vt628280_628280.h). This TU carries the 11-byte vtable store plus thiscall
// tail-jump into 0x409630 (method 0x53E8D0). The target is a placeholder until
// its class TU carries the body.
#pragma once

#include "Function.hpp"
#include "sim/T409630.hpp"

class C_vt628280 {
public:
    char pad_0[0x4];
    short type_04;                // +4
    char pad_6[0x2];
    int* field_8;   // +0x8
    void Init_53E8D0();
    C_vt628280* D_53E850(int flags);   // 0x53E850 scalar deleting dtor
    int Get_53F060();
    int M_53F020();
    int M_53F040();
    C_vt628280* Init_53E820(int a1, int a2);
};

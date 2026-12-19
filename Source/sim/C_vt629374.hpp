// C_vt629374 — vtable class 0x629374. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

#include "sim/TActionView.hpp"

// Unit action 0x629374: the generic action layout (TActView) plus +0x40.
class C_vt629374 : public C_vt61D2C0 {
public:
    int f40;                           // +0x40 owner +0x74 table index
    void SetState_54C850(unsigned char s);   // 0x54C850 slot +0x5C set state
    C_vt629374* D_54C720(int flags);   // 0x54C720 scalar deleting dtor (slot 0)
    char Update_54CAB0();              // 0x54CAB0 vtable slot +0x28 state update
};

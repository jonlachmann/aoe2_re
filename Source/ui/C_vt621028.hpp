// C_vt621028 — vtable class 0x621028. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

struct S4778C0Arg;

class C_vt621028 {
public:
    char pad_00[4];               // +0x00 guest vptr
    char type_04;                 // +0x04 master type
    char pad_05[0xB0 - 0x05];
    char field_B0;                // +0xB0 reuse pooled objects

    void* Vt_476F70(S4778C0Arg* arg, int a2, int a3, int a4);   // +0x1C make
    void M_476F60();
    void M_4771A0(int a1);
    C_vt621028* D_476B90(int flags);
};

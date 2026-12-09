// C_vt620E50 — vtable class 0x620E50. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

struct S4778C0Arg;

class C_vt620E50 {
public:
    char pad_00[4];               // +0x00 guest vptr
    char type_04;                 // +0x04 master type
    char pad_05[0xB0 - 0x05];
    char field_B0;                // +0xB0 reuse pooled objects

    C_vt620E50* D_474D70(int flags);
    void* Vt_4759D0(S4778C0Arg* arg, int a2, int a3, int a4);   // +0x1C make
};

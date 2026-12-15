// C_vt61D524 — vtable class 0x61D524. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

class C_vt61D524 {
public:
    C_vt61D524* Init_410850();         // 0x410850 ctor body: base 0x440A90, vptr, empty +0xCEC log buffer
    C_vt61D524* D_410870(int flags);   // 0x410870 scalar deleting dtor (slot 0)
    static void __cdecl Log_4108A0(C_vt61D524* self, char* fmt, ...);   // 0x4108A0 format into +0xCEC, debug sink
};

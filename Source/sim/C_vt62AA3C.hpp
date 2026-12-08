// C_vt62AA3C — vtable class 0x62AA3C (skeleton: Source/skeleton/sim/
// C_vt62AA3C_62AA3C.h holds all slots and lifted methods).
// This TU carries the single byte-verified word comparison. The original is a
// plain __stdcall entry point, so it stays static.
#pragma once

#include "Function.hpp"

// 0x58A130 — the base init (vptr 0x62AA3C, clear +4 / +8) as a view; also run
// by the 0x62B214 factory 0x598360 (sim/C_vt62B214.cpp). Guest layout (int vptr).
class S58A130 {
public:
    int vtbl_0;
    int field_4;
    unsigned short field_8;
    S58A130* Init_58A130();
};

class C_vt62AA3C {
public:
    static bool __stdcall M_58A5C0(char* p);
    void* Vt_58A350(short mode, int arg);
};

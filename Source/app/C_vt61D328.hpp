// C_vt61D328 — vtable class 0x61D328 (skeleton: Source/skeleton/app/
// C_vt61D328_61D328.h holds all slots and lifted methods).
// This TU carries the 2 byte-verified getters.
#pragma once

#include "Function.hpp"

class N40B1A0;   // TU-local view in app/C_vt61D328.cpp
class T40B1A0Owner;   // TU-local view in app/C_vt61D328.cpp
class C_vt61D328 {
public:
    char pad_00[0x98];
    int field_98;                 // +0x98
    int field_9C;                 // +0x9C
    char pad_a0[0xc0];
    N40B1A0* tail_160;            // +0x160 (+0xF0 sentinel's prev)
    char pad_164[0x40];
    int count_1a4;                // +0x1A4

    int Get_411590();
    int Get_40A390();
    C_vt61D328* D_40A5C0(int flags);   // 0x40A5C0 scalar deleting dtor
    int Add_40B1A0(T40B1A0Owner* owner, int type, int kind, int a4, int a5, int a6);
};

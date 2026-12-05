// C_vt62B308 — vtable class 0x62B308 (skeleton: Source/skeleton/sim/
// C_vt62B308_62B308.h). This TU carries two thunks: the 5-byte tail-jump into
// 0x47BED0 (0x5995C0), and the 11-byte vtable store plus tail-jump into
// 0x47BC70 (0x5995B0). Targets are placeholders until their class TUs carry
// the bodies.
#pragma once

#include "Function.hpp"

struct S599FD0Item;

class T47BED0 {
public:
    void Init_47BED0();
};

class T47BC70 {
public:
    void Init_47BC70();
};

class C_vt62B308 {
public:
    void M_5995C0();
    void Init_5995B0();
    void Vt_599820(int a1);
    void Vt_599880(int p1, int p2, int p3, int p4);
    bool M_5999F0(int a1, int a2, int a3, int a4, int a5, int a6);
    bool M_5998F0(int a1, int a2, int a3, int a4);
    bool M_59A080(int a1, int a2, int a3, int a4);
    void M_599DD0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, float a9, int a10);
    void M_599FD0(int* out, S599FD0Item* item);
    bool M_59AB70(int a1, int a2, int a3, int a4, int a5, int a6);
};

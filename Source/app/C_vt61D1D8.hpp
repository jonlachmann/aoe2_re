// C_vt61D1D8 — vtable class 0x61D1D8. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

class U4093F0;   // TU-local view in app/C_vt61D1D8.cpp
struct T4093F0;   // TU-local view in app/C_vt61D1D8.cpp
class C_vt61D1D8 {
public:
    char pad_0[0x4];
    short type_04;                // +4
    char pad_6[0x2];
    U4093F0* unit_08;             // +0x08
    char pad_c[0x14];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    char pad_28[0x8];
    T4093F0* obj_30;              // +0x30
    C_vt61D1D8* Init_408ED0(int a1, int a2);
    int M_409560();
    int Reached_4093F0();
};

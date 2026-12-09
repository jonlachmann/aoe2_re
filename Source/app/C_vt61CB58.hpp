// C_vt61CB58 — vtable class 0x61CB58. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

class T406330Data;   // TU-local view in app/C_vt61C524.cpp
class T406330Node;   // TU-local view in app/C_vt61C524.cpp
class C_vt61CB58 {
public:
    char pad_0[0x8];
    T406330Data* field_08;        // +0x08
    char field_0c;                // +0x0C
    char pad_d[0x1f];
    int field_2c;                 // +0x2C
    T406330Node* field_30;        // +0x30
    char pad_34[0xc];
    int field_40;                 // +0x40
    void M_406330(char a1);
    char Update_406380();
};

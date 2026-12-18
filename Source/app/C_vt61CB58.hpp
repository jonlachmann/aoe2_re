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
    virtual void Vt_0(); virtual void Vt_1(); virtual void Vt_2(); virtual void Vt_3();
    virtual void Vt_4(); virtual void Vt_5(); virtual void Vt_6();
    virtual void Start_406300(char a1);   // +0x1C (0x406300)
    virtual void Vt_8(); virtual void Vt_9();
    virtual char Update_406380();         // +0x28 (0x406380)
    virtual void Vt_11(); virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14();
    virtual void Vt_15(); virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18();
    virtual void Vt_19(); virtual void Vt_20(); virtual void Vt_21(); virtual void Vt_22();
    virtual void M_406330(char a1);       // +0x5C set state (0x406330)

    short type_04;                // +0x04 action type (0x15)
    char pad_6[0x2];
    T406330Data* field_08;        // +0x08
    char field_0c;                // +0x0C
    char pad_d[0x1f];
    float field_2c;               // +0x2C timer (x87: 0x406380 fld/fsubr/fstp)
    T406330Node* field_30;        // +0x30
    char pad_34[0xc];
    float field_40;               // +0x40 (0x406380 fld; 120.0f in 0x4062D0)
    C_vt61CB58* Init_4062D0(int a1, int a2);   // 0x4062D0 ctor body (unit, target)
};

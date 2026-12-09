// C_vt628D40 — unit action, vtable 0x628D40 (dtor 0x403DC0 shared), code 0x83.
// +0x30 = target record; 0x547EF0 / 0x547F20 pick the record's alternate
// value while the unit carries the matching resource.
#pragma once

#include "Function.hpp"

class T628D40Master {
public:
    char pad_00[0x18];
    int f18;                      // +0x18
};
class T628D40Unit {
public:
    char pad_00[0x08];
    T628D40Master* master_08;     // +0x08
    char pad_0c[0x44 - 0x0c];
    float amount_44;              // +0x44 carried amount
    char pad_48[4];
    short kind_4c;                // +0x4C carried resource kind
};
class T628D40Target {
public:
    char pad_00[0x14];
    short kind_14;                // +0x14
    char pad_16[0x34 - 0x16];
    int f34;                      // +0x34
    char pad_38[0x40 - 0x38];
    int f40;                      // +0x40
};

class C_vt628D40 {
public:
    virtual void V0();
    int pad_04;
    T628D40Unit* unit_08;         // +0x08
    char pad_0c[0x30 - 0x0c];
    T628D40Target* target_30;     // +0x30

    int Value_547EF0();
    int Value_547F20();
    void SetInt_548110(int v);    // +0x40
    void M_547900(int a1);
};

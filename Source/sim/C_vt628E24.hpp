// C_vt628E24 — unit action, vtable 0x628E24 (dtor 0x548200), code 0x7C.
// +0x2C = progress against the unit type's +0x17E time, +0x40 = target.
#pragma once

#include "Function.hpp"

class T628E24Master { public: char pad_00[0x17e]; short time_17e; };
class T628E24Unit {
public:
    char pad_00[0x08];
    T628E24Master* master_08;     // +0x08
};

class C_vt628E24 {
public:
    virtual void V0();
    int pad_04;
    T628E24Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x2c - 0x0d];
    float progress_2c;            // +0x2C

    void Percent_548550(short* pct);
};

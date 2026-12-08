// C_vt6290C4 — unit action, vtable 0x6290C4 (dtor 0x54ABC0), code 0x67:
// researches technology +0x40 through the owner's tech tree (+0x102C).
#pragma once

#include "Function.hpp"

class T6290C4Tech { public: short Progress_59167D(short id); };
class T6290C4Player { public: char pad_00[0x102c]; T6290C4Tech* tech_102c; };
class T6290C4Unit { public: char pad_00[0xc]; T6290C4Player* owner_0c; };

class C_vt6290C4 {
public:
    virtual void V0();
    int pad_04;
    T6290C4Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x40 - 0x0d];
    short type_40;                // +0x40 technology id

    void Progress_54AFA0(short* type, short* pct, int a3, int a4);
};

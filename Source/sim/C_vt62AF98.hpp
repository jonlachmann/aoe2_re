// C_vt62AF98 — vtable class 0x62AF98, the tech table shared with the body at
// 0x4629C0 (C_vt62094C): +0x04 tech array (0x2C stride), +0x08 count. This TU
// carries the 5-byte tail-jump thunk into 0x462850 and the per-tech effect applier.
#pragma once

#include "Function.hpp"

class C_vt62B5A0;

class T462850 {
public:
    void Init_462850();
};

struct T595AE0Effect {           // 0xC bytes
    unsigned char type_00;       // +0x00
    char pad_01;
    short a_02;                  // +0x02
    short b_04;                  // +0x04
    char c_06;                   // +0x06
    char pad_07;
    float v_08;                  // +0x08
};

struct T595AE0Tech {             // 0x2C bytes
    char pad_00[0x24];
    short effect_count_24;       // +0x24
    T595AE0Effect* effects_28;   // +0x28
};

class C_vt62AF98 {
public:
    char pad_00[4];
    T595AE0Tech* techs_04;       // +0x04
    int count_08;                // +0x08
    C_vt62AF98* Init_595A90(int a1);   // 0x595A90 ctor body (base 0x462500, vptr 0x62AF98)
    void M_595AD0();
    void ApplyTech_595AE0(short id, C_vt62B5A0* p);
    void M_595B60(short id, C_vt62B5A0* p);
    C_vt62AF98* D_595AB0(int flags);   // 0x595AB0 scalar deleting dtor
};

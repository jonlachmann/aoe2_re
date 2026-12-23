// TRIBE_Tech — vtable class 0x62AF98, the tech table shared with the body at
// 0x4629C0 (RGE_Tech): +0x04 tech array (0x2C stride), +0x08 count. This TU
// carries the 5-byte tail-jump thunk into 0x462850 and the per-tech effect applier.
#pragma once

#include "ptrint.h"
#include "Function.hpp"

class TRIBE_Player;

#include "gfx/C_vt62094C.hpp"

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
    char pad_00[PAD(0x24, 56)];
    short effect_count_24;       // +0x24
    T595AE0Effect* effects_28;   // +0x28
};

// vtable 0x62AF98 (was C_vt62AF98)
class TRIBE_Tech {
public:
    char pad_00[sizeof(void*)];
    T595AE0Tech* techs_04;       // +0x04
    int count_08;                // +0x08
    TRIBE_Tech* Init_595A90(int a1);   // 0x595A90 ctor body (base 0x462500, vptr 0x62AF98)
    void Dtor_595AD0();
    void ApplyTech_595AE0(short id, TRIBE_Player* p);
    void M_595B60(short id, TRIBE_Player* p);
    TRIBE_Tech* D_595AB0(int flags);   // 0x595AB0 scalar deleting dtor
};

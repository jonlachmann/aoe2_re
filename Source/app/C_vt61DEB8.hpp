// C_vt61DEB8 — vtable class 0x61DEB8 (skeleton: Source/skeleton/app/
// C_vt61DEB8_61DEB8.h holds all slots and lifted methods).
// This TU carries the 5 byte-verified methods; all offsets they touch are
// reconstructed below.
#pragma once

#include "Function.hpp"

// Graphic/animation descriptor reached through field_04 (Update_41B2C0).
struct C_vt61DEB8_Gfx {
    char pad_00[0x5e];
    short frames;                 // +0x5e
    char pad_60[4];
    float f64;                    // +0x64
    float frame_time;             // +0x68
    float f6c;                    // +0x6c
    unsigned char flags;          // +0x70 (1 animated, 8 stop at end)
};

class C_vt61DEB8 {
public:
    char pad_00[4];
    int field_04;                 // +0x04, base pointer stored as int
    char pad_08[0x14 - 0x08];
    short field_14;               // +0x14 current frame
    char pad_16[2];
    float rate_18;                // +0x18 seconds per frame
    float accum_1c;               // +0x1c
    short field_20;               // +0x20 previous frame
    unsigned char field_22;       // +0x22 frame changed
    char field_23;                // +0x23 wrapped
    unsigned char field_24;       // +0x24 play mode
    char pad_25[3];
    float speed_28;               // +0x28

    void Init_41B240();
    void Update_41B2C0(float dt, float speed);
    void M_41B600(short v);
    bool Check_41B610();
    char Get_41B660();
    void Move_41B6E0();
};

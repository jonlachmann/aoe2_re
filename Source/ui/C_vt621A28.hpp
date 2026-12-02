// C_vt621A28 — vtable class 0x621A28 (ui; skeleton:
// Source/skeleton/ui/C_vt621A28_621A28.h). Its slot +0x24 update calls the
// C_vt61DA40 update 0x41A2C0 directly, so it derives from that class.
// Partial layout from 0x48D490.
#pragma once

#include "Function.hpp"
#include <math.h>

struct C_vt621A28_Vec3 {
    float x, y, z;
    float Magnitude() const { return (float)sqrt(x * x + y * y + z * z); }
};

class C_vt621A28_Clock {
public:
    float Get_5EB2F0();
};
struct C_vt621A28_Outer {
    char pad_00[0x8c];
    C_vt621A28_Clock* clock_8c;  // +0x8C
};

class C_vt621A28;
class C_vt621A28_Mover {
public:
    C_vt621A28_Vec3 vel;  // +0x00
    void Step_4A68C0(C_vt621A28* owner, float dt);
};

class C_vt621A28 {
public:
    virtual void V_000();
    // slot +0x284: virtual void Notify_284(void* p) — declared via helper.

    int pad_04[2];
    C_vt621A28_Outer* outer_0c;     // +0x0C
    char pad_10[0xa4 - 0x10];
    float speed_a4;                 // +0xA4
    char pad_a8[0x110 - 0xa8];
    C_vt621A28_Mover* mover_110;    // +0x110
    int pad_114;
    int arrived_118;                // +0x118
    char block_11c[0x128 - 0x11c];  // +0x11C
    int count_128;                  // +0x128

    unsigned char Update_41A2C0();
    unsigned char Update_48D490();
};

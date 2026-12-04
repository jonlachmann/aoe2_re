// C_vt62388C — vtable class 0x62388C (anchor 0x4C25F0): constructor copies a
// 0x50E-dword block into +0x38, or clears the +0x1454/+0x1458 tail.
#pragma once

#include "Function.hpp"

class C_vt62388C {
public:
    char pad_00[0xC];
    void* obj_0c;                 // +0x0C target object (callers set ecx to it)
    char pad_10[0x14 - 0x10];
    int width_14;                 // +0x14 (4C3090 passes it as short args)
    int height_18;                // +0x18
    char pad_1c[0x24 - 0x1c];
    float f24;                    // +0x24
    int* buf_28;                  // +0x28
    char pad_2c[0x38 - 0x2c];
    int arr_38[0x507];            // +0x38 (through +0x1454)
    int f1454;                    // +0x1454
    unsigned char f1458;          // +0x1458
    char pad_1459[0x1470 - 0x1459];

    C_vt62388C* Init_4C3030(int a1, int a2, void* a3);
    char M_4C3090();
    void M_4C33C0();
};

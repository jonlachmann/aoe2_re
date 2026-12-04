// C_vt62388C — vtable class 0x62388C (anchor 0x4C25F0): constructor copies a
// 0x50E-dword block into +0x38, or clears the +0x1454/+0x1458 tail.
#pragma once

#include "Function.hpp"

class C_vt62388C {
public:
    char pad_00[0x24];
    float f24;                    // +0x24
    char pad_28[0x38 - 0x28];
    int arr_38[0x50e];            // +0x38
    int f1454;                    // +0x1454
    unsigned char f1458;          // +0x1458

    C_vt62388C* Init_4C3030(int a1, int a2, void* a3);
};

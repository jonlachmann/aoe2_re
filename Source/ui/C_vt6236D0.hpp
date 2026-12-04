// C_vt6236D0 — vtable-0x6236D0 raster object. The +0x38 block is the
// 0x131-dword argument snapshot copied by the constructor.
#pragma once

#include "Function.hpp"

// 0x4C02F0 ctor argument block: 0x131 dwords copied into the object.
struct T4C02F0Data {
    int d[0x131];
};

class C_vt6236D0 {
public:
    char pad_00[0x24];
    float f24;                    // +0x24
    char pad_28[0x38 - 0x28];
    int f38;                      // +0x38
    int f3c;                      // +0x3C
    int arr_40[0x12f];            // +0x40 (rest of the 0x131-dword block)

    C_vt6236D0* Init_4C02F0(int a1, int a2, T4C02F0Data data);
    void M_4C0380();
    void M_4C0630();
    char M_4C0330();
};

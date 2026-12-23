// RGE_RMM_Land_Generator — vtable class 0x62388C (anchor 0x4C25F0): constructor copies a
// 0x50E-dword block into +0x38, or clears the +0x1454/+0x1458 tail.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// One RMS land zone (0x34 bytes; the parser's RmsLand6239A8 record, copied
// in by the 0x4C3030 ctor).
struct RmZone_62388C {
    int target_00;                // +0x00 tile target
    unsigned char terrain_04;     // +0x04
    char pad_05[3];
    int x_08;                     // +0x08 seed centre
    int y_0c;                     // +0x0C
    int base_size_10;                  // +0x10 seed half-size
    int zone_avoid_14;                // +0x14
    unsigned char zone_18;          // +0x18
    char pad_19[3];
    int clumping_1c;                // +0x1C growth weight (0x4C33C0)
    int x0_20;                    // +0x20 border box
    int y0_24;                    // +0x24
    int x1_28;                    // +0x28
    int y1_2c;                    // +0x2C
    unsigned char fuzziness_30;      // +0x30 distance-penalty weight (0x4C32F0)
    char pad_31[3];
};

class T4C3090World;
// vtable 0x62388C (was C_vt62388C)
class RGE_RMM_Land_Generator {
public:
    char pad_00[PAD(0xC, 24)];
    T4C3090World* obj_0c;                 // +0x0C target object (callers set ecx to it)
    char pad_10[PAD(0x14 - 0x10, 8)];
    int width_14;                 // +0x14 (4C3090 passes it as short args)
    int height_18;                // +0x18
    char pad_1c[0x24 - 0x1c];
    float f24;                    // +0x24
    int* buf_28;                  // +0x28
    char pad_2c[PAD(0x38 - 0x2c, 24)];
    RmZone_62388C zones_38[99];   // +0x38 (through +0x1454)
    int zone_count_1454;                    // +0x1454 zone count
    unsigned char terrain_1458;          // +0x1458
    char pad_1459[0x1470 - 0x1459];

    RGE_RMM_Land_Generator* Init_4C3030(PTRINT a1, PTRINT a2, void* a3);
    char Generate_4C3090();
    unsigned char DistPenalty_4C32F0(int x, int y, int idx);
    char GrowLands_4C33C0();
};

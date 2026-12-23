// C_cluster_4C5170 — cluster anchored at 0x4C5170 (ui region, random-map
// generator area). Holds a byte grid (+0x1C40) with clamp bounds +0x1C/+0x20.
#pragma once

#include "Function.hpp"

// Byte grid; Get_5EC090 is matched in Source/engine-late/free_engine-late.cpp.
class S5EC090 {
public:
    unsigned char Get_5EC090(int byte_index, int row_index);
};

class C_cluster_4C5170 {
public:
    char pad_00[PAD(0x1c, 48)];
    int max_x;                 // +0x1C
    int max_y;                 // +0x20
    char pad_24[PAD(0x1c40 - 0x24, 7224)];
    S5EC090* grid;             // +0x1C40

    unsigned char Uniform_4C5170(int x, int y, int r, int d);
    unsigned char GetClamped_4C5280(int x, int y);
};

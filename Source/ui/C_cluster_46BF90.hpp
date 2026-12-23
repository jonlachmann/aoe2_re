// C_cluster_46BF90 — this-edge cluster; small float array fill.
#pragma once

#include "Function.hpp"

class C_cluster_46BF90 {
public:
    char pad_00[PAD(52 * 4, 236)];
    int count;                    // 0x0D0
    char pad_D4[PAD(232 * 4 - 52 * 4 - 4, 808)];
    float* values;                // 0x3A0

    int FillPositiveInf_472A70();
    void SaveValues_472930();
};

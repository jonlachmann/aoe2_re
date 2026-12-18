// C_cluster_4AC3E0 — this-edge cluster; bounded record lookup.
#pragma once

#include "Function.hpp"

class C_cluster_5EA420;
class C_cluster_4AC3E0 {
public:
    char pad_0[0x8C];
    C_cluster_5EA420 *world_8c;  // +0x8C
    char pad_90[0xC];
    int id_9c;  // +0x9C aka f9c
    char pad_A0[0x4];
    int count;                    // 0x0A4
    int* records;                 // 0x0A8, dword stride

    int GetRecord_4AC3E0(__int16 index, int* out);
};

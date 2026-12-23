// C_cluster_4AC3E0 — this-edge cluster; bounded record lookup.
#pragma once

#include "Function.hpp"

class RGE_Game_World;
class C_cluster_4AC3E0 {
public:
    char pad_0[PAD(0x8C, 168)];
    RGE_Game_World *world_8c;  // +0x8C
    char pad_90[PAD(0xC, 24)];
    int id_9c;  // +0x9C aka f9c
    char pad_A0[0x4];
    int count;                    // 0x0A4
    NPAD(a8, 4)
    int* records;                 // 0x0A8, dword stride

    int GetRecord_4AC3E0(__int16 index, int* out);
};

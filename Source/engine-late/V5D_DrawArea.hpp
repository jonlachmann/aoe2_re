// V5D_DrawArea — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "engine-late/V5D_Clip.hpp"

class V5D_DrawArea {
public:
    char pad_00[8];
    int f8;                       // +0x08
    char pad_0c[0xbc - 0xc];
    int* rows;                    // +0xbc row addresses
    char pad_c0[0xcc - 0xc0];
    V5D_Clip* fcc;                // +0xcc
    V5D_Clip* fd0;                // +0xd0
    int Lock_45FD90(const char* name, int flags);
    void Unlock_45FE10(const char* name);
};

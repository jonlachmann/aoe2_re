// V5D_Pic — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "engine-late/V5D_Frame.hpp"

struct V5D_Pic {
    char pad_00[0xc];
    char* data;                   // +0x0c
    V5D_Frame* frames;            // +0x10
    char Hit_51EC30(int x, int y, int frame, int a4, int a5, int a6);
};

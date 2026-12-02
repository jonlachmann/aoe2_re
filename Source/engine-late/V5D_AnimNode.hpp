// V5D_AnimNode — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "engine-late/V5D_Gfx.hpp"

struct V5D_AnimNode {
    V5D_AnimNode* next;           // +0x00
    V5D_Gfx* gfx;                 // +0x04
    int frame;                    // +0x08
    int x;                        // +0x0c
    int y;                        // +0x10
    int f14;                      // +0x14
    int mode;                     // +0x18
    unsigned int last;            // +0x1c
    unsigned int rate;            // +0x20
    int f24;                      // +0x24
};

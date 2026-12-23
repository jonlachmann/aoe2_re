// V5D_Terrain — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "engine-late/V5D_FrameSet.hpp"
#include "engine-late/V5D_Pic.hpp"

struct V5D_Terrain {
    unsigned char loaded;         // +0x00
    char pad_01[0x1f];
    struct V5D_Pic* pic;          // +0x20 (map +0xac)
    char pad_24[PAD(4, 8)];
    int prio;                     // +0x28 (map +0xb4) blend priority
    int btype;                    // +0x2c (map +0xb8) blend type
    char pad_30[0x4d - 0x30];
    unsigned char used;           // +0x4d (map +0xd9)
    V5D_FrameSet frames[19];      // +0x4e by tile-size index
    short f14c;                   // +0xc0 (map +0x14c)
    unsigned char rep_r;          // +0xc2 row repeat
    char pad_c3;
    unsigned char rep_c;          // +0xc4 column repeat
    char pad_c5[0x1a0 - 0xc5];
};

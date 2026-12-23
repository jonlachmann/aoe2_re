// V5D_Tile — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "engine-late/V5D_Pic.hpp"

struct V5D_Tile {
    short sx;                     // +0x00
    short sy;                     // +0x02
    unsigned char height;         // +0x04
    unsigned char terrain;        // +0x05
    unsigned char b6;             // +0x06
    unsigned char last_vis;       // +0x07
    unsigned char b8;             // +0x08
    unsigned char b9;             // +0x09
    unsigned char ba;             // +0x0a
    unsigned char bb;             // +0x0b
    char pad_0c[2];
    unsigned char be;             // +0x0e
    char pad_0f;
    struct V5D_Pic* pic;          // +0x10 cached blended tile image
    char pad_14[PAD(4, 8)];
    PTRINT objs;                    // +0x18
};

// V5D_Game — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "engine-late/V5D_Objs.hpp"

class V5D_Game {
public:
    char pad_00[PAD(0x70, 184)];
    V5D_Objs* f70;                // +0x70
    char pad_74[PAD(8, 16)];
    struct { void* pad[10]; struct { char pad[PAD(8, 16)]; PTRINT f8; }* f28; }* f7c;  // +0x7c
};

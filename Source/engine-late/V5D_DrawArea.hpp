// V5D_DrawArea — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "ptrint.h"
#include "engine-late/V5D_Clip.hpp"

class V5D_DrawArea {
public:
    char pad_00[PAD(8, 16)];
    PTRINT bits_8;                       // +0x08
    char pad_0c[PAD(0xbc - 0xc, 224)];
    PTRINT* rows;                    // +0xbc row addresses
    char pad_c0[PAD(0xcc - 0xc0, 24)];
    V5D_Clip* clip_spans_cc;                // +0xcc
    V5D_Clip* cur_clip_spans_d0;                // +0xd0
    PTRINT Lock_45FD90(const char* name, int flags);
    void Unlock_45FE10(const char* name);
};

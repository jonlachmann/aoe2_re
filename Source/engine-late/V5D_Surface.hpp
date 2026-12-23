// V5D_Surface — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "ptrint.h"
#include "engine-late/V5D_DrawArea.hpp"
#include "engine-late/V5D_Rect.hpp"

class V5D_Surface {
public:
    char pad_00[PAD(0x18, 48)];
    int f18;                      // +0x18
    int f1c;                      // +0x1c
    char pad_20[8];
    TRect f28;                 // +0x28
    char pad_38[PAD(0x88, 176)];
    PTRINT fc0;                      // +0xc0
    void Blit_460BF0(V5D_DrawArea* da, int x, int y, TRect* r, PTRINT a5);
    void Fill_460180(TRect* r, int color);
};

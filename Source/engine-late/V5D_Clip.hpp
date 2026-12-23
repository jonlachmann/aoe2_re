// V5D_Clip — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "ptrint.h"

// Span/clip object (T522E90).
class V5D_Clip {
public:
    char pad_00[PAD(0x3c, 72)];
    PTRINT f3c;                      // +0x3c
    PTRINT f40;                      // +0x40
    char pad_44[PAD(0x14, 32)];
    int f58;                      // +0x58
    int f5c;                      // +0x5c
    int f60;                      // +0x60
    int f64;                      // +0x64
    void SetRect_522FF0(int l, PTRINT t, int r, PTRINT b);
    void ClipSpan_5230F0(int l, int r, PTRINT y);
    void Line_5235A0(int x0, int y0, int x1, int y1);
    void Span_5234B0(PTRINT a1, PTRINT a2, int a3, int a4, int a5);
    void Line_523700(PTRINT a1, int x, int y);
    void Over_523750(PTRINT a1, int x, int y);
    void Merge_5239A0(V5D_Clip* a, V5D_Clip* b);
};

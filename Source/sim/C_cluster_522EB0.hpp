// TClipSpan — the 0x68-byte clip-span builder, allocated by
// TDrawArea::SetClipBounds_460740 into TDrawArea+0xCC and by the view at
// +0x18C/+0x190/+0x194. Ctor 0x522EB0, dtor 0x522F90, SetRect 0x522FF0,
// Begin 0x523060, ClipSpan 0x5230F0, 0x5237A0, Merge 0x5239A0.
// Former views merged here: TClipSpan (gfx/draw_area.cpp, sim/C_cluster_522C70
// .cpp, sim/C_cluster_522E90.cpp), C_cluster_522E90 and the derived half of
// C_cluster_522CD0. (engine-late V5D_Clip / RGE_View ViewList remain views.)
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/C_cluster_522D20.hpp"

struct T5234B0Shape;          // shape outline view (0x5234B0)

// Span node of a row list (0x10 bytes, from the 0x522D90 record pool).
struct T5230F0Span {
    T5230F0Span* next_0;          // +0x00
    T5230F0Span* prev_4;          // +0x04
    int x0_8;                     // +0x08 first column
    int x1_c;                     // +0x0C last column
};

// was C_cluster_522EB0
class TClipSpan : public C_cluster_522D20 {
public:
    T5230F0Span** row_heads_3c;       // +0x3C per-row span list head
    T5230F0Span** row_tails_40;       // +0x40 per-row span list tail
    int* row_min_44;                // +0x44 per-row min column
    int* row_max_48;                // +0x48 per-row max column
    int* row_counts_4c;                // +0x4C per-row span count
    int height_50;                 // +0x50 row count (height, >= 16)
    int width_54;                 // +0x54 width (>= 16)
    int clip_x0_58;                 // +0x58 clip x min
    int clip_x1_5c;                 // +0x5C clip x max
    int clip_y0_60;                 // +0x60 clip y min
    int clip_y1_64;                 // +0x64 clip y max
    // sizeof == 0x68 (`new` size in 0x460740)

    TClipSpan(int w, int h);                     // 0x522EB0
    ~TClipSpan();                                // 0x522F90
    void Free_522F90();                                    // 0x522F90 same body, named
    int FreeSpans_522E30(T5230F0Span* first, T5230F0Span* last); // 0x522E30 free a chain to the pool
    void SetRect_522FF0(int l, PTRINT t, int r, PTRINT b);    // 0x522FF0
    void Begin_523060();                                // 0x523060
    void ClipSpan_5230F0(int x0, int x1, PTRINT y);        // 0x5230F0
    void AddShape_5234B0(PTRINT data, T5234B0Shape* s, int dx, int dy, int mirror); // 0x5234B0
    void AddLine_5235A0(int x0, int y0, int x1, int y1); // 0x5235A0
    void AddRuns_523700(unsigned char* p, int dx, int dy);   // 0x523700
    void EraseRuns_523750(unsigned char* p, int dx, int dy); // 0x523750
    void EraseRun_5237A0(int x0, int x1, int y);               // 0x5237A0
    void Union_5239A0(TClipSpan* a, TClipSpan* b); // 0x5239A0
};

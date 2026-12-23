// TShape — the 0x1C-byte SLP shape object (RGE "TShape"): built by
// 0x51E7F0 (here both as the ctor and as the matched Init_51E7F0 body in
// ui/T51E7F0Entry.cpp), released by 0x51EAE0; 0x51EB90 frame rect,
// 0x51EC30 hit test and 0x51EFF0 draw (ui/T51E7F0Entry.cpp). One shared
// declaration for the panel picture/background/button-state/list shapes, the
// mouse pointer and the sim-side users.
#pragma once

#include "Function.hpp"
#include "ptrint.h"

class TDrawArea;
struct TShapeSrc51E9E0;   // 0x51E9E0 source image (ui/T51E7F0Entry.cpp)

// One 0x20-byte shape frame row of the +0x10 table (row 0 is the file header).
struct TShapeRow {
    int malloced_00;
    int size_04;
    int frame_buf_08;
    int slp_0c;
    int width_10;                 // +0x10
    int height_14;                // +0x14
    int hotspot_x_18;             // +0x18
    int hotspot_y_1c;             // +0x1C
};

struct TFrameCache51FA10;
// was T51E7F0Entry
class TShape {
public:
    int malloced_00;                 // +0x00 release mode (1 = malloc'd, 0 = resource)
    int size_04;                 // +0x04 transfer argument (resource size)
    TFrameCache51FA10** frame_buf_08;               // +0x08 owned per-frame buffer
    char* slp_0c;               // +0x0C SLP data
    TShapeRow* rows_10;           // +0x10 frame rows (+0x0C + 0x20)
    unsigned char valid_14;       // +0x14 loaded
    char pad_15[0x18 - 0x15];
    int count_18;                 // +0x18 frame count
    // sizeof == 0x1C

    TShape(char* name, int id);   // 0x51E7F0
    ~TShape();                    // 0x51EAE0
    TShape* Init_51E7F0(char* name, int id);
    TShape* Build_51E9E0(TShapeSrc51E9E0* src);
    void Dtor_51EAE0();
    bool Size_51EB40(int frame, int* w, int* h);
    bool FrameRect_51EB90(int* x0, int* y0, int* x1, int* y1, int index);
    char Hit_51EC30(int x, int y, int frame, char flip, char a5, char rel);
    char Draw_51EFF0(TDrawArea* area, int x, PTRINT y, int frame, PTRINT color);
    char Draw_51F1A0(TDrawArea* area, int x, int y, int frame, PTRINT color);  // mirrored variant
    void* Cache_51F360(int index);           // frame span cache (built on demand)
    char BuildCache_51F3D0(int index);       // decode frame index's SLP rows into spans
    // Dirty-span recorder (0x51F850..0x51F9B0): thiscall members that keep
    // their state in the g_7407B4.. globals and never use `this`.
    void Span_51F850(char opaque, int* pos, int n);
    void FlushSpan_51F8B0(int* pos, int n);
    void AddSpan_51F910(int start, int end);
    void TrimSpans_51F9B0();
    char FreeCache_51FA10(int index);      // free frame index's cached buffers
};

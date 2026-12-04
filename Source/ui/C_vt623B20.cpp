// C_vt623B20 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); authoritative header now
// derives from the C_cluster_4BF6B0 grid base (vtable 0x623B20).
#include "ui/C_vt623B20.hpp"
#include "matched_mem.h"


// 0x4CB0E0 — RMS placement score at (x,y): 0 unless the elevation byte is in
// [lo,hi] and (radius > 0) every tile of the clamped square is terrain terr or
// terr2 (and object-free when noObj); else 1 + count of terr tiles in the 5x5.
// WIP: register allocation — loop shape matches, but the original keeps j in
// ecx with a 0x18 frame (x1/y1/row-pointer in fresh locals); ours spills j and
// reuses the lo/hi/radius arg slots (0xc frame).
// b12: a cached rows local, rows[j][i] indexing, unsigned char e and
// function-scope x0..y1/i/j all stay ~150 lines off. Same family as 0x4C2790.
// Bucket RA-SPILL. w3 sweep: permute.py's y0-before-x0 / x0-last definition
// order (applied) takes it 186 -> 148 diff lines; the original keeps `this` in
// ebp (+ spill) and rows cached at [esp+0x20], ours keeps this in ecx.
// 0x4CAE20 — vtable-0x623B20 copy constructor: base grid init 4BF1C0(a1,a2,1),
// literal vtable store, copy the 0x5CF-dword block from src into +0x38, +0x24
// = 2.0f, return this. Caller allocates 0x1778 (class size).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4CAE20)
C_vt623B20* C_vt623B20::Init_4CAE20(int a1, int a2, void* src)
{
    Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x623b20;
    memcpy((char*)this + 0x38, src, 0x5cf * 4);
    *(float*)((char*)this + 0x24) = 2.0f;
    return this;
}
#pragma function(memcpy)

WIP_FUNC(0x4CB0E0)
unsigned char C_vt623B20::Check_4CB0E0(int x, int y, int a2, int a3, int terr, int a5, int radius,
    int terr2, int a8, int a9, int lo, int hi, int noObj)
{
    int count = 1;
    int e = tiles[y][x].elevation;
    if (e < lo || e > hi)
        return 0;
    if (radius > 0) {
        int y0 = y - radius;
        int x0 = x - radius;
        int x1 = x + radius;
        int y1 = y + radius;
        if (x0 < 0) x0 = 0;
        if (y0 < 0) y0 = 0;
        if (x1 >= width) x1 = width - 1;
        if (y1 >= height) y1 = height - 1;
        for (int j = y0; j <= y1; j++) {
            MapTile4BF6B0* p = &tiles[j][x0];
            for (int i = x0; i <= x1; i++, p++) {
                if (p->terrain != terr2 && p->terrain != terr)
                    return 0;
                if (noObj && p->occupied)
                    return 0;
            }
        }
    }
    int y0 = y - 2;
    int x1 = x + 2;
    int y1 = y + 2;
    int x0 = x - 2;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= width) x1 = width - 1;
    if (y1 >= height) y1 = height - 1;
    for (int j = y0; j <= y1; j++) {
        MapTile4BF6B0* p = &tiles[j][x0];
        for (int i = x0; i <= x1; i++, p++) {
            if (p->terrain == terr)
                count++;
        }
    }
    return count;
}

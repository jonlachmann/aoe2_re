// C_vt623B20 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x4CB0E0 — RMS placement score at (x,y): 0 unless the elevation byte is in
// [lo,hi] and (radius > 0) every tile of the clamped square is terrain terr or
// terr2 (and object-free when noObj); else 1 + count of terr tiles in the 5x5.
// WIP: register allocation — loop shape matches, but the original keeps j in
// ecx with a 0x18 frame (x1/y1/row-pointer in fresh locals); ours spills j and
// reuses the lo/hi/radius arg slots (0xc frame).
// b12: a cached rows local, rows[j][i] indexing, unsigned char e and
// function-scope x0..y1/i/j all stay ~150 lines off. Same family as 0x4C2790.
struct RmTile_4CB0E0 {
    char pad0[4];
    unsigned char b4;   // +4
    unsigned char b5;   // +5 terrain
    unsigned char b6;   // +6 elevation
    char pad7[0x1c - 7];
};
class RmMap_4CB0E0 {
public:
    char pad0[0x10];
    RmTile_4CB0E0** rows; // +0x10
    int w;                // +0x14
    int h;                // +0x18
    unsigned char Check_4CB0E0(int x, int y, int a2, int a3, int terr, int a5, int radius,
        int terr2, int a8, int a9, int lo, int hi, int noObj);
};
WIP_FUNC(0x4CB0E0)
unsigned char RmMap_4CB0E0::Check_4CB0E0(int x, int y, int a2, int a3, int terr, int a5, int radius,
    int terr2, int a8, int a9, int lo, int hi, int noObj)
{
    int count = 1;
    int e = rows[y][x].b6;
    if (e < lo || e > hi)
        return 0;
    if (radius > 0) {
        int x0 = x - radius;
        int y0 = y - radius;
        int x1 = x + radius;
        int y1 = y + radius;
        if (x0 < 0) x0 = 0;
        if (y0 < 0) y0 = 0;
        if (x1 >= w) x1 = w - 1;
        if (y1 >= h) y1 = h - 1;
        for (int j = y0; j <= y1; j++) {
            RmTile_4CB0E0* p = &rows[j][x0];
            for (int i = x0; i <= x1; i++, p++) {
                if (p->b5 != terr2 && p->b5 != terr)
                    return 0;
                if (noObj && p->b4)
                    return 0;
            }
        }
    }
    int x0 = x - 2;
    int y0 = y - 2;
    int x1 = x + 2;
    int y1 = y + 2;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= w) x1 = w - 1;
    if (y1 >= h) y1 = h - 1;
    for (int j = y0; j <= y1; j++) {
        RmTile_4CB0E0* p = &rows[j][x0];
        for (int i = x0; i <= x1; i++, p++) {
            if (p->b5 == terr)
                count++;
        }
    }
    return count;
}

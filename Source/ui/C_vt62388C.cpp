#include "C_vt62388C.hpp"
#include "C_cluster_4BF6B0.hpp"
#include "matched_mem.h"

extern void __cdecl sub_5F90B0(void* p);

class T4BF1C0_62388C {
public:
    void Init_4BF1C0(int a1, int a2, int a3);
};

// The +0x0C target object's 481BA0/47E630 drawing methods (thiscall, ecx set
// by the caller).
class T4C3090World {
public:
    void M_481BA0(int a1, int a2, int a3, int a4, unsigned short a5,
                  unsigned short a6, char a7, int a8, int a9);
    void M_47E630(int a1, int a2, int a3, int a4, char a5);
};

// 0x4C3030 — vtable-0x62388C constructor: base init 4BF1C0(a1,a2,1), then
// copy the 0x50E-dword block a3 into +0x38 (a null a3 clears the +0x1454 int
// and +0x1458 byte instead), +0x24 = 1.0f, literal vtable store.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4C3030)
C_vt62388C* C_vt62388C::Init_4C3030(int a1, int a2, void* a3)
{
    ((T4BF1C0_62388C*)this)->Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x62388c;
    *(float*)((char*)this + 0x24) = 1.0f;
    if (a3 != 0)
        memcpy((char*)this + 0x38, a3, 0x1438);
    else
    {
        *(int*)((char*)this + 0x1454) = 0;
        *(unsigned char*)((char*)this + 0x1458) = 0;
    }
    return this;
}
#pragma function(memcpy)

// 0x4C3090 — reset the +0x38 raster block (4BF840), clear the +0x28 surface to
// 0xFEFEFEFE using width*height, draw it through the +0x0C object's 481BA0
// (9 args, thistle-ish) and 47E630 (5 args) passes, run 4C33C0, return 1.
#pragma intrinsic(memset)
MATCH_FUNC(0x4C3090)
char C_vt62388C::M_4C3090()
{
    ((C_cluster_4BF6B0*)this)->ClearLinks_4BF840();
    int n = width_14 * height_18;
    memset(buf_28, 0xfefefefe, n);
    ((T4C3090World*)obj_0c)->M_481BA0(0, 0, 0, 0, width_14 - 1, height_18 - 1,
                                      f1458, 1, 0);
    M_4C33C0();
    ((T4C3090World*)obj_0c)->M_47E630(0, 0, width_14, height_18, f1458);
    return 1;
}
#pragma function(memset)

// 0x4C3110 — RMS land placement score for zone `idx` at (x,y): 0 unless the
// cell is still unassigned (0xFE) and no other zone's cell (< 0xFE) lies
// within the zone radius; otherwise counts own cells in the 5x5 around (x,y)
// (+1, +3 per off-map row) while scanning a diamond of half-width 2/3 radius.
// WIP: one instruction short — the j<0 branch computes `ya + 1` as
// `inc ecx` where the original does `lea eax, [ecx + 1]` (cmp ebp,eax).
// b12: `j - 1 > ya` / `ya < j - 1` / `j >= ya + 2` fix the knock-on
// `[ecx+eax]` row index and alignment (4 lines left) but emit `lea ecx,[ebp-1]`
// or `add ecx,2`; operand order, temps, const, block forms all keep `inc ecx`.
// W5-06: body now uses `j - 1 > ya` (40 -> 11 lines: only the ya load in eax
// and `lea ecx,[ebp-1]` vs orig `mov ecx,ya; lea eax,[ecx+1]`). ralog -l: the
// `j > ya + 1` temp takes the load's ecx through a copy hint (`inc ecx`); the
// orig had no hint. Tried 1 + ya, ya + 1 < j, (int)(ya + 1u), else-continue.
struct RmZone_4C3110 {
    int radius;                 // +0x00 (+0x4C in the owner)
    unsigned char id;           // +0x04
    char pad05[0x34 - 5];
};
class RmLand_4C3110 {
public:
    char pad0[0x14];
    int w;                      // +0x14
    int h;                      // +0x18
    char pad1c[0x2c - 0x1c];
    unsigned char** grid;       // +0x2C, grid[y][x] zone ids
    char pad30[0x4c - 0x30];
    RmZone_4C3110 zones[1];     // +0x4C, stride 0x34
    unsigned char Check_4C3110(unsigned char a0, unsigned char idx, int x, int y);
};

WIP_FUNC(0x4C3110)
unsigned char RmLand_4C3110::Check_4C3110(unsigned char a0, unsigned char idx, int x, int y)
{
    int count = 0;
    int r = zones[idx].radius;
    int xlo = x - r;
    int ylo = y - r;
    int xhi = x + r;
    int yhi = y + r;
    int d = (int)(r * 0.666666);
    int ya = y - 2;
    int xa = x - 2;
    int xb = x + 2;
    int yb = y + 2;
    int j0 = (ylo < ya) ? ylo : ya;
    int j1 = (yhi > yb) ? yhi : yb;
    unsigned char id = zones[idx].id;
    if (grid[y][x] != 0xfe)
        return 0;
    if (d < 2)
        d = 2;
    int jlo = y - d;
    int jhi = y + d;
    int i0 = x - d;
    int i1 = x + d;
    for (int j = j0; j <= j1; j++) {
        if (j < 0) {
            if (j - 1 > ya)
                count += 3;
        } else if (j >= h) {
            if (j < yb - 1)
                count += 3;
        } else {
            for (int i = i0; i <= i1; i++) {
                if (i < 0) {
                    if (i > xa + 1)
                        count++;
                } else if (i >= w) {
                    if (i < xb - 1)
                        count++;
                } else {
                    unsigned char c = grid[j][i];
                    if (c == id) {
                        if (j >= ya && j <= yb && i >= xa && i <= xb)
                            count++;
                    } else if (c < 0xfe) {
                        if (i >= xlo && i <= xhi && j >= ylo && j <= yhi)
                            return 0;
                    }
                }
            }
        }
        if (j < jlo) { i0--; i1++; }
        if (j > jhi) { i0--; i1++; }
    }
    return count;
}

// 0x4C32F0 — RMS land distance penalty of (x,y) against zone idx's box
// (+0x0C..+0x18), scaled by the zone's weight byte (+0x1C), capped at 101.
// The weight is re-read for the multiply (a cached k swaps ebx/ebp).
struct RmZone_4C32F0 {
    int radius;                 // +0x00
    unsigned char id;           // +0x04
    char pad05[0x0c - 5];
    int x0;                     // +0x0C
    int y0;                     // +0x10
    int x1;                     // +0x14
    int y1;                     // +0x18
    unsigned char weight;       // +0x1C
    char pad1d[0x34 - 0x1d];
};
class RmLand_4C32F0 {
public:
    char pad0[0x14];
    int w;                      // +0x14
    int h;                      // +0x18
    char pad1c[0x4c - 0x1c];
    RmZone_4C32F0 zones[1];     // +0x4C, stride 0x34
    unsigned char Score_4C32F0(int x, int y, int idx);
};

MATCH_FUNC(0x4C32F0)
unsigned char RmLand_4C32F0::Score_4C32F0(int x, int y, int idx)
{
    unsigned char k = zones[idx].weight;
    if (k > 0) {
        int a = zones[idx].x0 - x;
        int b = x - zones[idx].x1;
        int dx = (a > b) ? a : b;
        a += zones[idx].x0;
        b += w - zones[idx].x1;
        int m = (a > b) ? a : b;
        int lo, hi;
        if (m > 0) {
            int q = (zones[idx].y1 - zones[idx].y0) / 3;
            if (m > q)
                m = q;
            lo = zones[idx].y0 - y + m;
            hi = m - zones[idx].y1 + y;
        } else {
            lo = zones[idx].y0 - y;
            hi = y - zones[idx].y1;
        }
        int dy = (lo > hi) ? lo : hi;
        if (dx < 0)
            dx = 0;
        if (dy < 0)
            dy = 0;
        int s = (dy + dx) * zones[idx].weight;
        if (s >= 100)
            return 101;
        return s;
    }
    return 0;
}



// 0x4C33C0 — RMS land growth: seed every zone's square (paint terrain via
// 481BA0, mark the +0x2C grid with the zone id, queue the four border strips),
// then grow the zones round-robin (4C32F0 distance penalty vs rand, 4C3110
// placement score, neighbours keyed rand - weight*score + 250) until each has
// its tile target, then repaint cells whose two opposite neighbours share
// the zone id. Returns 1.
extern int __cdecl sub_5FCA45();   // rand
struct RmZone_4C33C0 {
    int target;                 // +0x00 tile target
    unsigned char terrain;      // +0x04
    char pad05[3];
    int x;                      // +0x08
    int y;                      // +0x0C
    int size;                   // +0x10 seed half-size
    int radius;                 // +0x14
    unsigned char id;           // +0x18
    char pad19[3];
    int weight;                 // +0x1C
    char pad20[0x34 - 0x20];
};
class RmLand_4C33C0 {
public:
    char pad_00[0x38];
    RmZone_4C33C0 zones[99];    // +0x38
    int count;                  // +0x1454
};
// W5-06: the diff is frame slots only (x,y,c at 0x10.. in the orig, done byte
// at 0x2f); declaration order is ignored, reusing x/y as the seed loop
// counters is far worse (331).
WIP_FUNC(0x4C33C0)
char C_vt62388C::M_4C33C0()
{
    RmZone_4C33C0* zones = ((RmLand_4C33C0*)this)->zones;
    int counts[99];
    GridNode4BF6B0 heads[99];
    int x, y, c;
    int i;
    C_cluster_4BF6B0* g = (C_cluster_4BF6B0*)this;
    int wm1 = g->width - 1;
    int hm1 = g->height - 1;
    for (i = 0; i < f1454; i++)
    {
        g->Set_4BF6B0((int*)&heads[i]);
        counts[i] = 0;
        int x0 = zones[i].x - zones[i].size;
        int y0 = zones[i].y - zones[i].size;
        int x1 = zones[i].x + zones[i].size;
        int y1 = zones[i].y + zones[i].size;
        if (x0 < 0)
            x0 = 0;
        if (y0 < 0)
            y0 = 0;
        if (x1 >= g->width)
            x1 = g->width - 1;
        if (y1 >= g->height)
            y1 = g->height - 1;
        ((T4C3090World*)obj_0c)->M_481BA0(0, 0, x0, y0, x1, y1, zones[i].terrain, 1, 0);
        unsigned char id = zones[i].id;
        counts[id] = (y1 - y0 + 1) * (x1 - x0 + 1);
        int yy, xx;
        for (yy = y0; yy <= y1; yy++)
            for (xx = x0; xx <= x1; xx++)
                ((unsigned char**)g->pool_2c)[yy][xx] = id;
        if (x0 > 0)
            for (yy = y0; yy <= y1; yy++)
                g->Push_4BF700_alias(&heads[i], x0 - 1, yy, (float)i, 0);
        if (y0 > 0)
            for (xx = x0; xx <= x1; xx++)
                g->Push_4BF700_alias(&heads[i], xx, y0 - 1, (float)i, 0);
        if (x1 < g->width - 1)
            for (yy = y0; yy <= y1; yy++)
                g->Push_4BF700_alias(&heads[i], x1 + 1, yy, (float)i, 0);
        if (y1 < g->height - 1)
            for (xx = x0; xx <= x1; xx++)
                g->Push_4BF700_alias(&heads[i], xx, y1 + 1, (float)i, 0);
    }
    char done;
    do
    {
        done = 1;
        for (i = 0; i < f1454; i++)
        {
            if (counts[i] >= zones[i].target)
                continue;
            if (!g->Pop_4BF790(&heads[i], &x, &y, &c))
                continue;
            done = 0;
            int pen = ((RmLand_4C32F0*)this)->Score_4C32F0(x, y, i);
            if (pen <= sub_5FCA45() * 100 / 32767)
            {
                MapTile4BF6B0* t = &g->tiles[y][x];
                unsigned char terr = zones[i].terrain;
                int s = ((RmLand_4C3110*)this)->Check_4C3110(terr, i, x, y);
                if (((unsigned char**)g->pool_2c)[y][x] == 0xfe && s > 0)
                {
                    t->terrain = terr;
                    ((unsigned char**)g->pool_2c)[y][x] = zones[i].id;
                    if (x > 0 && ((unsigned char**)g->pool_2c)[y][x - 1] == 0xfe)
                        g->Push_4BF700(&heads[i], x - 1, y, 0,
                            (float)(sub_5FCA45() * 100 / 32767 - zones[i].weight * s + 250));
                    if (x < wm1 && ((unsigned char**)g->pool_2c)[y][x + 1] == 0xfe)
                        g->Push_4BF700(&heads[i], x + 1, y, 0,
                            (float)(sub_5FCA45() * 100 / 32767 - zones[i].weight * s + 250));
                    if (y > 0 && ((unsigned char**)g->pool_2c)[y - 1][x] == 0xfe)
                        g->Push_4BF700(&heads[i], x, y - 1, 0,
                            (float)(sub_5FCA45() * 100 / 32767 - zones[i].weight * s + 250));
                    if (y < hm1 && ((unsigned char**)g->pool_2c)[y + 1][x] == 0xfe)
                        g->Push_4BF700(&heads[i], x, y + 1, 0,
                            (float)(sub_5FCA45() * 100 / 32767 - zones[i].weight * s + 250));
                    counts[i]++;
                }
            }
            else
                ((unsigned char**)g->pool_2c)[y][x] = 0xff;
        }
    } while (!done);
    for (i = 0; i < f1454; i++)
    {
        unsigned char terr = zones[i].terrain;
        unsigned char id = zones[i].id;
        while (g->Pop_4BF790(&heads[i], &x, &y, &c))
        {
            MapTile4BF6B0* t = &g->tiles[y][x];
            if ((x >= 1 && ((unsigned char**)g->pool_2c)[y][x - 1] == id
                    && x < wm1 && ((unsigned char**)g->pool_2c)[y][x + 1] == id)
                || (y >= 1 && ((unsigned char**)g->pool_2c)[y - 1][x] == id
                    && y < hm1 && ((unsigned char**)g->pool_2c)[y + 1][x] == id))
                t->terrain = terr;
        }
    }
    for (i = 0; i < f1454; i++)
        g->M_4BF6E0(&heads[i]);
    return 1;
}

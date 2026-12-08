// C_vt623B20 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); authoritative header now
// derives from the C_cluster_4BF6B0 grid base (vtable 0x623B20).
#include "ui/C_vt623B20.hpp"
#include "matched_mem.h"

class S5ECB623B20 {
public:
    int M_5EC4B0(int* a1, int a2);
    int M_5EC6E0(int a1);
};
class S47E630 {
public:
    void M_47E630(int a1, int a2, int a3, int a4, int a5);
};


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

// 0x4CAE60 — vtable slot 1 build: reset the base grid, fill a 99-float table
// with 0..98, map the table through the map's +0x8EEC object (5EC4B0 then
// 5EC6E0) storing the result at +0x1774, run the +0x38 0x2C-entry list through
// 4CB4A0 by value, clear terrain 0x10 in every tile, refresh the whole map
// through 47E630, then run 4CAF60 and return 1.
MATCH_FUNC(0x4CAE60)
char C_vt623B20::Build_4CAE60()
{
    M_4CB2A0();
    float arr[99];
    for (int i = 0; i < 99; i++)
        arr[i] = (float)i;
    int r = ((S5ECB623B20*)*(void**)((char*)map + 0x8eec))->M_5EC4B0((int*)arr, 99);
    field_1774 = ((S5ECB623B20*)*(void**)((char*)map + 0x8eec))->M_5EC6E0(r);
    for (int k = 0; k < count_113c; k++)
        M_4CB4A0(((S4CB4A0Rec*)((char*)this + 0x38))[k]);
    for (int x = 0; x < width; x++)
        for (int y = 0; y < height; y++)
            if (tiles[y][x].terrain == 0x10)
                tiles[y][x].terrain = 0;
    ((S47E630*)map)->M_47E630(0, 0, width, height, 1);
    M_4CAF60();
    return 1;
}

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
#pragma intrinsic(memset)

// 0x4CB2A0 — vtable-0x623B20 slot 2 scoring field: clear the width*height
// byte grid at +0x28, then for every (y,x) sum, over the +0x1140 0x10-byte
// entries (x,y,limit,weight), weight*(limit - (int)sqrt(dx*dx+dy*dy)) when
// the limit is positive, and store the total (0x65 when it exceeds 100) into
// pool_2c[y][x].
// WIP: only register allocation differs (240 vs 244). Original keeps this in
// ebp, y in ebx, x in edi, record pointer in esi and count on [esp+0x14];
// ours chooses this in esi (spilled), y in edx, x in ebp, count in edi.
// Tried: direct pool_2c[y][x] indexing (256), early y=0 (224), explicit
// C_vt623B20* t = this (240). Pointer midpoint +0x1144 vs base also differs.
WIP_FUNC(0x4CB2A0)
void C_vt623B20::M_4CB2A0()
{
    memset(pool_28, 0, width * height);
    if (height <= 0)
        return;
    for (int y = 0; y < height; y++)
    {
        if (width <= 0)
            continue;
        for (int x = 0; x < width; x++)
        {
            int total = 0;
            int n = count_1770;
            if (n > 0)
            {
                S4CB2A0Rec* r = records_1140;
                do
                {
                    int dx = x - r->x;
                    if (dx < 0)
                        dx = -dx;
                    int dy = y - r->y;
                    if (dy < 0)
                        dy = -dy;
                    int sq = dy * dy + dx * dx;
                    int lim = r->limit - (int)sqrt((float)sq);
                    if (lim > 0)
                        total += r->weight * lim;
                    ++r;
                } while (--n != 0);
            }
            char* row = ((char**)pool_2c)[y];
            if (total > 100)
                row[x] = 0x65;
            else
                row[x] = (char)total;
        }
    }
}
#pragma function(memset)
#pragma function(sqrt)

// 0x4CAF60 — vtable slot 3 terrain refinement: for every tile whose terrain
// 4C9A70() reports as zero, mark it terrain 2 when a neighbour (above/below,
// left and its diagonals, or right and its diagonals) is reported nonzero.
// 0x4CAF60 — vtable slot 3 terrain refinement: for every tile whose terrain
// 4C9A70() reports as zero, mark it terrain 2 when a neighbour (above/below,
// left and its diagonals, or right and its diagonals) is reported nonzero.
MATCH_FUNC(0x4CAF60)
void C_vt623B20::M_4CAF60()
{
    int y = 0;
    int hm1 = height - 1;
    int wm1 = width - 1;
    if (height <= 0)
        return;
    for (; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (M_4C9A70(tiles[y][x].terrain) != 0)
                continue;
            char bl = 0;
            if ((y > 0 && M_4C9A70(tiles[y - 1][x].terrain) != 0)
                || (y < hm1 && M_4C9A70(tiles[y + 1][x].terrain) != 0))
                bl = 1;
            if (x > 0)
            {
                if (M_4C9A70(tiles[y][x - 1].terrain) != 0
                    || (y > 0 && M_4C9A70(tiles[y - 1][x - 1].terrain) != 0)
                    || (y < hm1 && M_4C9A70(tiles[y + 1][x - 1].terrain) != 0))
                    bl = 1;
            }
            if (x < wm1)
            {
                if (M_4C9A70(tiles[y][x + 1].terrain) != 0
                    || (y > 0 && M_4C9A70(tiles[y - 1][x + 1].terrain) != 0)
                    || (y < hm1 && M_4C9A70(tiles[y + 1][x + 1].terrain) != 0))
                    goto mark;
            }
            if (bl == 1)
            {
mark:
                tiles[y][x].terrain = 2;
            }
        }
    }
}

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

extern int __cdecl rand_5FCA45();

// 0x4CB3A0 — scale helper: float(250 - a1*a4) over four __stdcall args.
MATCH_FUNC(0x4CB3A0)
float __stdcall Scale4_4CB3A0(int a1, int a2, int a3, int a4)
{
    int r = 0xfa - a1 * a4;
    return (float)r;
}

// 0x4CB3C0 — rebuild the doubly linked 0x18-byte node chain over the +0x30
// cell array: first->prev = head, first->next = first+1, head->next = first,
// last->prev = last-1, last->next = 0, interior nodes link neighbours; then
// insert width*height/8 random nodes (x/y = rand()*(dim-1)/32767) after head.
// WIP (224 vs 215): logic exact; original keeps rows in eax / sign-fix in ecx /
// x*3 in ecx / node in eax, stores last->next/prev after the `< last` compare,
// and hoists count*3 after wm1; ours rotates eax/ecx and schedules those first.
// Tried: wm1-before-hm1, countdown for-loop, named node, x-before-y.
WIP_FUNC(0x4CB3C0)
void C_vt623B20::M_4CB3C0(GridNode4BF6B0* head, int a2)
{
    int wm1 = width - 1;
    int hm1 = height - 1;
    int count = height * width;
    GridNode4BF6B0* first = (GridNode4BF6B0*)cells_30;
    GridNode4BF6B0* last = first + count - 1;
    first->prev = head;
    first->next = first + 1;
    head->next = first;
    last->next = 0;
    last->prev = last - 1;
    for (GridNode4BF6B0* p = first + 1; p < last; p++)
    {
        p->next = p + 1;
        p->prev = p - 1;
    }
    int n = width * height / 8;
    for (int i = n; i > 0; i--)
    {
        int x = rand_5FCA45() * wm1 / 32767;
        int y = rand_5FCA45() * hm1 / 32767;
        GridNode4BF6B0* node = rows[y] + x;
        Insert_4BF7D0(head, node);
    }
}

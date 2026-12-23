// rge_rmm_cliff_generator.cpp: TU146 of the original link order (0x4C02F0-0x4C0AE0), low confidence; name: inferred: core vt:0x6236D0 RGE_RMM_Cliff_Generator.
// Classes: vt:0x6236D0; RMM cliff generator
// Assembled by Scripts/tu_move.py from Source/ui/C_vt6236D0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt6236D0.cpp
// RGE_RMM_Cliff_Generator — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "C_vt6236D0.hpp"
#include "crt/crt_callees.hpp"
#include "matched_mem.h"
#include <math.h>

#include "ui/T4BF1C0.hpp"
#include "ui/C_vt623804.hpp"   // the elevation generator (0x4C25B0..0x4C2B50)
#include "ui/RmMap_4C2790.hpp"

// 0x4C09F0 — clear and unlink the occupied cells inside the square around
// (a1,a2) with radius a3, on the 3x3-band coordinate scale: lower bounds clamp
// 0x4C0630 — one random walk: pop occupied start cells off the +0x4FC list,
// then step up to a random length in [+0x40,+0x44) along a turning direction
// (4C0910 tries dir, dir+1, dir-1 and, on the first step only, dir-2),
// collecting cells in a local list; finally draw each segment through the
// +0x0C map's slots 0x10/0x20 and clear the cells around it (4C09F0).
class T4C0630Map {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Line_10(int x0, int y0, int x1, int y1, int a5, int a6);
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void Line_20(int x0, int y0, int x1, int y1, int a5, int a6);
};

#include "types/ui/C_cluster_4C25F0.h"

// 0x4C02F0 — vtable-0x6236D0 constructor: base init 4BF1C0(a1,a2,1), copy
// the 0x4C4-byte block arg3 to +0x38, literal vtable store, +0x24 = 1.75f.
MATCH_FUNC(0x4C02F0)
RGE_RMM_Cliff_Generator* RGE_RMM_Cliff_Generator::Init_4C02F0(int a1, int a2, T4C02F0Data data)
{
    this->Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x6236d0;
    memcpy((char*)this + 0x38, &data, 0x4c4);
    this->field_24 = 1.75f;
    return this;
}

#pragma function(memcpy)
// 0x4C0330 — run the 4C0380 reset, then repeat 4C0630 a random-scaled count
// based on the +0x38 start and +0x3C range; returns 1.
//
// The random-scale math needs rand in the *left* operand of the multiply, so
// VC6 emits `call rand; mov ecx,eax` then derives (f3c - start) into eax; the
// inlined `/32767` one-operand imul and sign fixup then land byte-exact.
MATCH_FUNC(0x4C0330)
char RGE_RMM_Cliff_Generator::Generate_4C0330()
{
    BuildGrid_4C0380();
    int start = min_cliffs_38;
    int d = (rand_5FCA45() * (max_cliffs_3c - start)) / 32767;
    int count = start + d;
    for (int i = count; i > 0; i--)
        PlaceCliff_4C0630();
    return 1;
}

#pragma intrinsic(memset)
// 0x4C0380 — rebuild the grid occupancy/list from the map terrain. Divides
// width/height into 3x3 bands; a band whose nine tiles share one elevation and
// contain no special terrain increments the +0x2C row cell and pushes it into
// the +0x4FC head list, otherwise it merges through 4C09F0 (when a special
// terrain was seen) and clears the cell. The +0x54 99-entry source-triple table
// is merged next, then isolated occupied cells are cleared/unlinked.
//
// WIP (688 vs 687, same layout): rewritten with plain indexed loops; fixed
// two logic bugs (a qualifying cell is set to elevation+1, not incremented;
// the isolation pass indexes the byte grid by x, not 4*x). Left: register
// roles only — orig this in ebx, h3/rx-counter in ebp, ok in dl, band ptr
// edi, tile ptr esi; ours this ebp, h3/ok ebx, tile ptr edx. Tried bool ok,
// def orders of elev/ok/special, a row pointer local, permute x5.
// W5-06: ralog: ok (char, prio -72) is forced into bl because the rx tile IV
// (prio 112) takes edx first; a tile pointer local, bool/int ok and SIB-order
// index spellings change nothing (or worse).
// wave 5 2026-12-21 (parked, blk 60 -> 23): the isolation pass calls Unlink_4BF810 BEFORE clearing the
// cell (independent: Unlink only touches the node list). NOT the original's order (it stores
// `mov byte [ecx],0` first through the cell pointer CSE'd from the first test), but the reload of
// pool_2c after the call adds a `this` use in the inner loop and the whole first half (this ebx, h3/rx
// ebp, ok dl, band edi, tile esi) then matches. Left: the tail store order, x2/y2 in esi/edi swapped
// and `lea eax,[edx-1]` for w3 - 1 (ours `dec edx`). Store-first with a cell pointer, an inline
// clear helper, self/this-> spellings, accessor on pool_2c, x2/y2 declaration positions: 60 or 23.
// `RGE_RMM_Cliff_Generator* self = this;` with the first tiles read through self (accx MODE=self) fixes the band
// SIB order (`lea esi,[esi+eax+6]`): 23 -> 22, the first half is exact; the store-first order with
// self is still 60.
// wave 6 2026-12-21 (blk 22 -> 60): back to the original's order (clear the cell, then Unlink). The
// isolation loop is then exact apart from roles (cell CSE in ecx, x neighbours as [ecx-1]/[ecx+1]); left:
// `this` (prio 90 here, 130 with the reversed order) loses ebx to h3, so ok goes to bl and the band/tile/rx
// registers rotate, plus `lea eax,[edx-1]` for w3 - 1. Store-first with a cell or row pointer, cell[-1]/[1],
// self-> at every this read, namesub2/unname/argloc/accx/swapadj/swapcmp sweeps: 60..80.
// 2026-12-23 wave 11, 60: `||`/`&&` splits, loop-guard flips: no gain. Left: this/h3 priority.
// 2026-12-23 wave 11 (60 -> 32): joint grid, 1175 compiles: ty/tx locals, x/y declared once, elevation read into an
// int, ok/special unsigned char with `ok == 1`. Left: the original strength-reduces the row pointer (edi = rows + y*4),
// keeps rx in ebp and ok in dl; ours rx and ok in memory, the row base in ebp.
// 2026-12-23 wave 11 (32 -> 28): elevation read at each use instead of the e local, the terrain chain negated. Joint grid
// (2303 compiles). Left: the original steps one tile pointer (tiles row + 0x1c per rx) and keeps ok in dl, rx in ebp;
// the row-pointer forms give that loop but put this in ebp, ok in bl (60).
WIP_FUNC(0x4C0380)
void RGE_RMM_Cliff_Generator::BuildGrid_4C0380()
{
    int w3, h3;
    w3 = width / 3;
    h3 = height / 3;
    ClearLinks_4BF840();
    InitNode_4BF6B0((int*)&head_4fc);
    memset(pool_28, 1, width * height);
    int x, y;
    for (y = 0; y < h3; y++)
    {
        for (x = 0; x < w3; x++)
        {
            int elev = -1;
            char ok = 1;
            char special = 0;
            for (int ry = 0; ry < 3; ry++)
            {
                for (int rx = 0; rx < 3; rx++)
                {
                    int ty = y * 3 + ry;
                    int tx = x * 3 + rx;
                    unsigned char tr = tiles[ty][tx].terrain;
                    if (tr != 1 && tr != 0x16 && tr != 0x17 && tr != 4)
                    {
                        if (elev < 0)
                            elev = tiles[ty][tx].elevation;
                        else if (elev != tiles[ty][tx].elevation)
                            ok = 0;
                    }
                    else
                    {
                        ok = 0;
                        special = 1;
                    }
                }
            }
            if (ok == 1)
            {
                if (((char**)pool_2c)[y][x] != 0)
                {
                    ((char**)pool_2c)[y][x] = elev + 1;
                    Push_4BF700(&head_4fc, x, y, 0, 0);
                }
            }
            else
            {
                if (special)
                    ClearArea_4C09F0(x, y, terrain_dist_4c);
                ((char**)pool_2c)[y][x] = 0;
            }
        }
    }
    for (int i = 0; i < avoid_count_4f8; i++)
        ClearArea_4C09F0(avoid_54[i].a / 3, avoid_54[i].b / 3, avoid_54[i].c / 3 + 2);
    for (int y2 = 0; y2 < h3; y2++)
    {
        for (int x2 = 0; x2 < w3; x2++)
        {
            if (((char**)pool_2c)[y2][x2] == 0)
                continue;
            if (y2 > 0 && ((char**)pool_2c)[y2 - 1][x2] != 0)
                continue;
            if (x2 > 0 && ((char**)pool_2c)[y2][x2 - 1] != 0)
                continue;
            if (y2 < h3 - 1 && ((char**)pool_2c)[y2 + 1][x2] != 0)
                continue;
            if (x2 < w3 - 1 && ((char**)pool_2c)[y2][x2 + 1] != 0)
                continue;
            ((char**)pool_2c)[y2][x2] = 0;
            Unlink_4BF810(&rows[y2][x2]);
        }
    }
    TestShuffle_4BF890(&head_4fc);
}

#pragma function(memset)
MATCH_FUNC(0x4C0630)
void RGE_RMM_Cliff_Generator::PlaceCliff_4C0630()
{
    int lo = min_length_40;
    int x = 0;
    int y = 0;
    int px = -1;
    int py = -1;
    int len = rand_5FCA45() * (max_length_44 - lo) / 32767 + lo;
    char first = 1;
    if (head_4fc.next == 0 || len < 3)
        return;
    GridNode4BF6B0 node;
    InitNode_4BF6B0((int*)&node);
    int c;
    GridNode4BF6B0* head = &head_4fc;
    while (1)
    {
        Pop_4BF790(head, &x, &y, &c);
        if (pool_2c[y][x] != 0)
            break;
        if (head_4fc.next == 0)
            return;
    }
    int terr = pool_2c[y][x];
    Push_4BF700(&node, x, y, 0, 0);
    pool_2c[y][x] = 0;
    int dir = rand_5FCA45() * 4 / 32767;
    for (int i = 0; i < len; i++)
    {
        char stuck = 0;
        int r = rand_5FCA45() * 100 / 32767;
        if (r < curliness_48 >> 1)
        {
            if (dir <= 0)
                dir = 3;
            else
                dir--;
        }
        else if (r < curliness_48)
        {
            if (dir >= 3)
                dir = 0;
            else
                dir++;
        }
        if (!Step_4C0910(dir, &x, &y, terr))
            if (!Step_4C0910(dir + 1, &x, &y, terr))
                if (!Step_4C0910(dir - 1, &x, &y, terr))
                {
                    if (first)
                    {
                        if (!Step_4C0910(dir - 2, &x, &y, terr))
                            stuck = 1;
                    }
                    else
                        stuck = 1;
                }
        first = 0;
        if (stuck)
            break;
        Push_4BF700(&node, x, y, 0, 0);
        pool_2c[y][x] = 0;
    }
    while (node.next != 0)
    {
        Pop_4BF790(&node, &x, &y, &c);
        if (px == -1)
        {
            px = x;
            py = y;
        }
        ((T4C0630Map*)map)->Line_10(px * 3 + 1, py * 3 + 1, x * 3 + 1, y * 3 + 1, 1, 0x10);
        ((T4C0630Map*)map)->Line_20(px * 3 + 1, py * 3 + 1, x * 3 + 1, y * 3 + 1, 0, 0);
        px = x;
        py = y;
        ClearArea_4C09F0(x, y, spacing_50);
    }
}

// 0x4C0910 — step one tile along direction dir%3 (0:-y, 1:+x, 2:+y, 3:-x)
// inside the width/3 x height/3 band; return 1 when the stepped cell's byte at
// pool_2c[y][x] equals terr, storing the new x/y, else 0.
// The wrap is two `while` loops: VC6 turns them into the closed-form
// (d-1)/3 / (2-d)/3 steps with the original's `q*4 - q; neg; add`.
MATCH_FUNC(0x4C0910)
char RGE_RMM_Cliff_Generator::Step_4C0910(int dir, int* px, int* py, int terr)
{
    int x = *px;
    int y = *py;
    while (dir > 3)
        dir -= 3;
    while (dir < 0)
        dir += 3;
    switch (dir)
    {
    case 0:
        if (y <= 0)
            return 0;
        y--;
        break;
    case 1:
        if (x >= width / 3 - 1)
            return 0;
        x++;
        break;
    case 2:
        if (y >= height / 3 - 1)
            return 0;
        y++;
        break;
    case 3:
        if (x <= 0)
            return 0;
        x--;
        break;
    }
    if ((unsigned char)(*(char**)((char*)pool_2c + y * 4))[x] == terr)
    {
        *px = x;
        *py = y;
        return 1;
    }
    return 0;
}

// to 0, upper bounds to width/3-1 and height/3-1, then walk the bands row by
// row (countdown) and clear/unlink each occupied cell inside.
// Original bug kept: the y1 clamp tests x1 against height/3-1
// (`cmp ebp,[esp+0x14]` with x1 in ebp), so y1 is only clamped when x1 is.
MATCH_FUNC(0x4C09F0)
void RGE_RMM_Cliff_Generator::ClearArea_4C09F0(int a1, int a2, int a3)
{
    int w3 = width / 3 - 1;
    int h3 = height / 3 - 1;
    int x0 = a1 - a3;
    int y0 = a2 - a3;
    int x1 = a1 + a3;
    int y1 = a2 + a3;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 > w3)
        x1 = w3;
    if (x1 > h3)
        y1 = h3;
    for (int y = y0; y <= y1; y++)
    {
        for (int x = x0; x <= x1; x++)
        {
            if (((char**)pool_2c)[y][x] != 0)
            {
                ((char**)pool_2c)[y][x] = 0;
                Unlink_4BF810(&rows[y][x]);
            }
        }
    }
}

// RGE_RMM_Cliff_Generator — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "C_vt6236D0.hpp"
#include "matched_mem.h"
#include <math.h>


#include "ui/T4BF1C0.hpp"
#include "ui/C_vt623804.hpp"   // the elevation generator (0x4C25B0..0x4C2B50)
struct S4C2610Map { void Settle_47E0D0(int x0, int y0, int x1, int y1, unsigned char h); };
#include "ui/RmMap_4C2790.hpp"

extern int __cdecl sub_5FCA45();   // rand


// 0x4C02F0 — vtable-0x6236D0 constructor: base init 4BF1C0(a1,a2,1), copy
// the 0x4C4-byte block arg3 to +0x38, literal vtable store, +0x24 = 1.75f.
#pragma intrinsic(memcpy)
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
    int d = (sub_5FCA45() * (max_cliffs_3c - start)) / 32767;
    int count = start + d;
    for (int i = count; i > 0; i--)
        PlaceCliff_4C0630();
    return 1;
}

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
#pragma intrinsic(memset)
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
WIP_FUNC(0x4C0380)
void RGE_RMM_Cliff_Generator::BuildGrid_4C0380()
{
    RGE_RMM_Cliff_Generator* self = this;
    int w3 = width / 3;
    int h3 = height / 3;
    ClearLinks_4BF840();
    InitNode_4BF6B0((int*)&head_4fc);
    memset(pool_28, 1, width * height);
    for (int y = 0; y < h3; y++)
    {
        for (int x = 0; x < w3; x++)
        {
            int elev = -1;
            char ok = 1;
            char special = 0;
            for (int ry = 0; ry < 3; ry++)
            {
                for (int rx = 0; rx < 3; rx++)
                {
                    unsigned char tr = self->tiles[y * 3 + ry][x * 3 + rx].terrain;
                    if (tr == 1 || tr == 0x16 || tr == 0x17 || tr == 4)
                    {
                        ok = 0;
                        special = 1;
                    }
                    else
                    {
                        unsigned char e = tiles[y * 3 + ry][x * 3 + rx].elevation;
                        if (elev < 0)
                            elev = e;
                        else if (elev != e)
                            ok = 0;
                    }
                }
            }
            if (ok)
            {
                if (((char**)pool_2c)[y][x] != 0)
                {
                    ((char**)pool_2c)[y][x] = (char)(elev + 1);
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
MATCH_FUNC(0x4C0630)
void RGE_RMM_Cliff_Generator::PlaceCliff_4C0630()
{
    int lo = min_length_40;
    int x = 0;
    int y = 0;
    int px = -1;
    int py = -1;
    int len = sub_5FCA45() * (max_length_44 - lo) / 32767 + lo;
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
    int dir = sub_5FCA45() * 4 / 32767;
    for (int i = 0; i < len; i++)
    {
        char stuck = 0;
        int r = sub_5FCA45() * 100 / 32767;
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

// 0x4C25B0 — vtable-0x623804 constructor: base init 4BF1C0(a1,a2,1), copy the
// 0x3E0-dword block from a3 to +0x38, literal vtable store, +0x24 = 1.5f.
// (Caller 0x4C1487 passes a1=ecx_value, a2=esi, a3=esi+0x4798; the post-call
// reload at [esp+0x18] is a3.)
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4C25B0)
RGE_RMM_Elevation_Generator* RGE_RMM_Elevation_Generator::Init_4C25B0(int a1, int a2, int a3)
{
    this->Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x623804;
    memcpy((char*)this + 0x38, (void*)a3, 0x3e0 * 4);
    this->field_24 = 1.5f;
    return this;
}
#pragma function(memcpy)

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

#include "types/ui/C_cluster_4C25F0.h"
MATCH_FUNC(0x4C25F0)
RGE_RMM_Cliff_Generator* RGE_RMM_Cliff_Generator::D_4C25F0(int flags)
{
    ((C_cluster_4C25F0*)this)->Other_4c99c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4C2610 — generate: reset the node links; with records, clear the
// elevation byte of every map tile, grade the occupancy grid (0x4C2900), then
// place each of the +0x38 records (0x4C2B50, by value) and settle the whole
// map's heights (0x47E0D0 with step 8). Returns 1.
MATCH_FUNC(0x4C2610)
char RGE_RMM_Elevation_Generator::Generate_4C2610()
{
    ClearLinks_4BF840();
    if (hill_count_980 > 0)
    {
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++)
                tiles[y][x].elevation = 0;
    }
    GradeGrid_4C2900();
    for (int i = 0; i < hill_count_980; i++)
    {
        PlaceHill_4C2B50(hills_38[i]);
        ((S4C2610Map*)map)->Settle_47E0D0(0, 0, width - 1, height - 1, 8);
    }
    return 1;
}

// 0x4C2900 — clear the occupancy grid, then grade each cell from the 99
// {x,y,radius,weight} records at +0x984: distance = sqrt(dx^2+dy^2), and for
// records whose radius exceeds it add weight*(radius-distance) to the sum;
// a sum above 0x64 becomes 0x65, otherwise the low byte is stored.
#pragma intrinsic(memset)
MATCH_FUNC(0x4C2900)
void RGE_RMM_Elevation_Generator::GradeGrid_4C2900()
{
    memset(pool_28, 0, width * height);
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int sum = 0;
            for (int i = 0; i < avoid_count_fb4; i++)
            {
                int dx = x - avoid_984[i].x;
                int dy = y - avoid_984[i].y;
                if (dx < 0)
                    dx = -dx;
                if (dy < 0)
                    dy = -dy;
                int d = (int)sqrt((double)(dx * dx + dy * dy));
                int rem = avoid_984[i].radius - d;
                if (rem > 0)
                    sum += avoid_984[i].weight * rem;
            }
            if (sum > 0x64)
                pool_2c[y][x] = 0x65;
            else
                pool_2c[y][x] = (unsigned char)sum;
        }
    }
}
#pragma function(memset)

// 0x4C2B50 — raise one hill record: r.v[2] (<= 999) seeds from the cells
// matching terrain v[5] / elevation v[4] (4C2A20) that pass 4C26C0, each
// marked with height v[1] and given its own node list; then grow every seed
// list round-robin (keys rand%100 + 4C2A00 score) until v[0] tiles are raised.
// WIP (1248 vs 1245, 42 lines): control flow/calls exact. Left: stack slots
// (orig hm1 [esp+0x2c], c [0x30], wm1 [0x34]; ours wm1/hm1/c), the grow loop
// entry puts `lea ebx,nodes` before its jle, and the cell setup keeps y*4 in
// edi / cell in ebp (ours swapped, x loaded earlier). Tried declaration
// orders, index vs pointer list loop, row+x cell form; permute 6x60 flat.
// W5-06: declaration order of c/wm1/hm1 is ignored; a block-scoped `int c` in
// both loops gives hm1 the orig slot (40 lines) but moves c/wm1 elsewhere.
// W8 slotlog: c, wm1, hm1 all refs 2 (key 500, tie). A list+K&R-qsort sim
// gives the original order only if the slot list is wm1, hm1, c, i.e. c's
// second memory ref must come after wm1's/hm1's in IL order (ours: the grow
// loop's Pop(&c) precedes `x < wm1`). Block-scoped c's don't share a slot
// (the first-loop c joins a grow-loop temp's slot). Park.
WIP_FUNC(0x4C2B50)
char RGE_RMM_Elevation_Generator::PlaceHill_4C2B50(S4C2610Rec r)
{
    GridNode4BF6B0 nodes[1000];
    GridNode4BF6B0 head;
    int x, y, c;
    int placed = 0;
    int wm1 = width - 1;
    int hm1 = height - 1;
    if (r.v[2] > 999)
        r.v[2] = 999;
    for (int k = 0; k < r.v[2]; k++)
        InitNode_4BF6B0((int*)&nodes[k]);
    InitNode_4BF6B0((int*)&head);
    CollectCells_4C2A20(&head, (unsigned char)r.v[5], (unsigned char)r.v[4]);
    int radius = (int)sqrt((float)r.v[0] / r.v[2]) / 2;
    if (radius < 2)
        radius = 2;
    for (int i = 0; i < r.v[2];)
    {
        if (!Pop_4BF790(&head, &x, &y, &c))
            break;
        if (pool_2c[y][x] == 0
            && CheckBox_4C26C0(x, y, (unsigned char)r.v[5], (unsigned char)r.v[4], r.v[3]))
        {
            UnlinkSquare_4C2AD0(x, y, radius);
            tiles[y][x].elevation = (unsigned char)r.v[1];
            if (x > 0)
                Push_4BF700(&nodes[i], x - 1, y, 0, 0);
            if (y > 0)
                Push_4BF700(&nodes[i], x, y - 1, 0, 0);
            if (x < width - 1)
                Push_4BF700(&nodes[i], x + 1, y, 0, 0);
            if (y < height - 1)
                Push_4BF700(&nodes[i], x, y + 1, 0, 0);
            placed++;
            i++;
        }
    }
    char done;
    do
    {
        done = 1;
        GridNode4BF6B0* list = nodes;
        for (int k = r.v[2]; k > 0; k--, list++)
        {
            if (placed >= r.v[0])
                continue;
            if (!Pop_4BF790(list, &x, &y, &c))
                continue;
            done = 0;
            int yy = y;
            unsigned char* cell = &pool_2c[yy][x];
            if (*cell <= sub_5FCA45() * 100 / 32767)
            {
                MapTile4BF6B0* t = &tiles[yy][x];
                int t2 = ((RmMap_4C2790*)this)->Check_4C2790((unsigned char)r.v[1], x, y,
                    r.v[3], (unsigned char)r.v[5], (unsigned char)r.v[4]);
                if (t->elevation == r.v[4] && t2 > 0)
                {
                    float f = Score_4C2A00(t2, x, y);
                    t->elevation = (unsigned char)r.v[1];
                    int rr;
                    if (x > 0 && t[-1].elevation == r.v[4])
                    {
                        rr = sub_5FCA45() * 100 / 32767;
                        Push_4BF700_alias(list, x - 1, y, 0, (float)rr + f);
                    }
                    if (x < wm1 && t[1].elevation == r.v[4])
                    {
                        rr = sub_5FCA45() * 100 / 32767;
                        Push_4BF700_alias(list, x + 1, y, 0, (float)rr + f);
                    }
                    if (y > 0 && (t - width)->elevation == r.v[4])
                    {
                        rr = sub_5FCA45() * 100 / 32767;
                        Push_4BF700_alias(list, x, y - 1, 0, (float)rr + f);
                    }
                    if (y < hm1 && t[width].elevation == r.v[4])
                    {
                        rr = sub_5FCA45() * 100 / 32767;
                        Push_4BF700_alias(list, x, y + 1, 0, (float)rr + f);
                    }
                    placed++;
                }
            }
            else
                *cell = 0x65;
        }
    } while (!done);
    for (int m = 0; m < r.v[2]; m++)
        Detach_4BF6E0(&nodes[m]);
    return 1;
}

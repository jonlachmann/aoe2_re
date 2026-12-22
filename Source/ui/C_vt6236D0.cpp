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

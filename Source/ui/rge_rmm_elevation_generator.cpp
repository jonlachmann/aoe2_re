// rge_rmm_elevation_generator.cpp: TU148 of the original link order (0x4C25B0-0x4C3030), low confidence; name: inferred: core vt:0x623804 RGE_RMM_Elevation_Generator.
// Classes: vt:0x623804; RMM elevation generator
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4BF6B0.cpp, Source/ui/C_vt6236D0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt6236D0.cpp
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

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

#include "types/ui/C_cluster_4C25F0.h"

// ---- from Source/ui/C_cluster_4BF6B0.cpp
#include "C_cluster_4BF6B0.hpp"
#include <math.h>
#include "ui/S47GetBulk.hpp"
#include "ui/S47D9F0.hpp"
#include "ui/C_cluster_47DA00.hpp"

// The child payload destroys through virtual slot +0 with argument 1.
class TVt4BF2A0 {
public:
    virtual void slot_00(int a1);
};

// 0x4BF310 — run the child generators: insertion-sort the +0x08 child links
// by each child's +0x24 priority (0x409DF0, ascending), log, then run every
// child through its virtual slot +4 (pumping the comm object first); 0 as
// soon as one fails.
#include "game/C_global_66451C.hpp"   // g_comm_handler_664520
class T4BF310Obj {
public:
    virtual void slot_00(int a1);
    virtual char slot_04();
    float Get_409DF0();
};
struct T4BF310Link { T4BF310Obj* obj; T4BF310Link* next; };
extern int g_669558;
typedef void (__cdecl* Log3_4BF310)(int, char*, int);

// 0x4BF9D0 — A* search on the byte state grid (+0x2C rows) from (a1,a2) to
// (*a3,*a4) with per-terrain costs a5: 4 straight steps (states 7/6/4/5),
// 4 diagonals (8/9/0xA/0xB, cost x1.36) allowed only when both adjacent
// straight steps are open; reaching the goal cell (state 2) stores the step
// cell in *a3/*a4.
// WIP (2336 bytes, distance 18; was 599). The terrain byte is one
// function-scope `t` read twice per step (`if (BF_COST[t] > 0) ng = g +
// BF_COST[t]`): a twice-used variable is spilled like the original's
// `mov [esp+18],dl; mov eax,[esp+18]; and eax,ff`, where `float* c` or a single
// use kept it in a register; the W step indexes through a tile pointer (the
// original's dead `lea eax,[ecx+eax*4]`). One function-scope `ng` (24 refs)
// and `h` shared by all four straight steps, and a separate okE for the east
// step (okW/okE share one byte slot) give the original's frame (0x24) and
// slots. Left: hm1 [esp+2c] and the slot shared by the west-diagonal p spills
// and the sqrt temp [esp+28] are swapped (hm1 has 4 refs, the temps 3, so
// hm1 sorts first; the original needs the temp slot first); the east-south
// diagonal schedules `fadd [ng]` before the two loads; the final n->next
// test loads n into ecx instead of edx.
// 2026-12-17: slotlog lists the 3-ref slots as `?` spill pieces of the
// register-allocated diagonal pointers, so one shared `p`/`pd` (W block or
// function scope) or a named sqrt operand (int/double d2) leaves the list
// unchanged (18).
// blk-near 2026-12-18: 3 tries + cached guided_search (no improvement), best blk 18 (baseline), no drop.
// Tried split float dist declaration/assignment (18), swap hm1/wm1 declaration order (23), swap sqrt sum dx*dx+dy*dy (18);
// guided_search 18 -> 18.
#define BF_POOL ((unsigned char**)pool_2c)
#define BF_PX ((int*)a3)
#define BF_PY ((int*)a4)
#define BF_COST ((float*)a5)
#undef BF_POOL
#undef BF_PX
#undef BF_PY
#undef BF_COST

// 0x4C2790 — RMS tile test at (x,y): with radius > 0 every tile within the
// clamped square must have terrain `need` (never 0xFF) and elevation >=
// minElev, else 0; then return the count of tiles in the clamped 5x5 whose
// elevation byte equals `terr`.
// The row pointer lives in the outer for: `p = &rows[y0][x0], j = y0` init and
// `j++, p = &rows[j][x0]` step (VC6 then loads the next row before the test,
// as orig); the box bounds are shared function-scope locals.
#include "ui/RmMap_4C2790.hpp"

extern float g_61c584;   // 0.0f
extern float g_61c588;   // 0.5f

// 0x4C4C00 — walk the node list built by 0x4C3DB0: pop nodes, check the map
// terrain against a1's +0x04, round the tile record's two float offsets
// (adding 0.5 when fractional), call the tile's vtable slot 0x24, and on a
// false result call a4's slot 0xA4 then decrement the budget.
struct S4C4C00Target {
    int index_00;                 // +0x00
    int terrain_04;               // +0x04 signed desired terrain
    char pad_08[4];
    int count_0c;                 // +0x0C
    int scale_10;                 // +0x10
    char pad_14[4];
    int size_18;                  // +0x18
};

class S4C4C00Tile {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual char V24(void* a1, float fa, float fb, int a4, int a5,
        int a6, int a7, int a8, int a9, int a10, int a11, int a12);
    virtual void V28(float* fx, float* fy, void* map, int a4);
    char pad_04[0x34 - 4];
    float f34;                    // +0x34
    float f38;                    // +0x38
};

class S4C4C00Obj {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual char VA4(int idx, float fa, float fb, int a3, int a4);
    char pad_04[0x74 - 4];
    S4C4C00Tile** tiles_74;       // +0x74 array indexed by a1->index_00
};

#undef BF_POOL
#undef BF_PX
#undef BF_PY
#undef BF_COST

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
#pragma intrinsic(memcpy)

#pragma function(memcpy)
MATCH_FUNC(0x4C25F0)
RGE_RMM_Cliff_Generator* RGE_RMM_Cliff_Generator::D_4C25F0(int flags)
{
    ((C_cluster_4C25F0*)this)->Other_4c99c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#pragma intrinsic(memcpy)

#pragma function(memcpy)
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
#pragma intrinsic(memcpy)

// 0x4C26C0 — validate a radius-r box of tiles around (x,y): every tile must
// have terrain byte == arg3, elevation byte >= arg4 (unsigned), and arg3 must
// not be 0xFF. Returns 1 when the whole box passes, 0 on the first miss. The
// radius arg5 is masked with 0xFF before the bounds are computed.
//
// Row pointer in the outer for (init `p = &tiles[y0][x0], yy = y0`, step
// `yy++, p = &tiles[yy][x0]`) as in 0x4C2790, three separate early returns.
MATCH_FUNC(0x4C26C0)
char RGE_RANDOM_MAP_MODULE::CheckBox_4C26C0(int x, int y, unsigned char terrain, unsigned char elevation, int radius)
{
    MapTile4BF6B0* p;
    int xi;
    int yy;
    int r = radius & 0xff;
    int x0 = x - r;
    int y0 = y - r;
    int y1 = y + r;
    int x1 = x + r;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    for (p = &tiles[y0][x0], yy = y0; yy <= y1; yy++, p = &tiles[yy][x0])
    {
        for (xi = x0; xi <= x1; xi++, p++)
        {
            if (terrain == 0xff)
                return 0;
            if (p->terrain != terrain)
                return 0;
            if (p->elevation < elevation)
                return 0;
        }
    }
    return 1;
}

MATCH_FUNC(0x4C2790)
unsigned char RmMap_4C2790::Check_4C2790(unsigned char terr, int x, int y, int radius, unsigned char need, unsigned char minElev)
{
    int count = 0;
    RmTile_4C2790* p;
    int i;
    int j;
    int x0;
    int y0;
    int x1;
    int y1;
    if (radius > 0) {
        x0 = x - radius;
        y0 = y - radius;
        x1 = x + radius;
        y1 = y + radius;
        if (x0 < 0) x0 = 0;
        if (y0 < 0) y0 = 0;
        if (x1 >= w) x1 = w - 1;
        if (y1 >= h) y1 = h - 1;
        for (p = &rows[y0][x0], j = y0; j <= y1; j++, p = &rows[j][x0]) {
            for (i = x0; i <= x1; i++, p++) {
                if (need == 0xff || p->terrain_5 != need || p->elevation_6 < minElev)
                    return 0;
            }
        }
    }
    x0 = x - 2;
    y0 = y - 2;
    x1 = x + 2;
    y1 = y + 2;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= w) x1 = w - 1;
    if (y1 >= h) y1 = h - 1;
    for (p = &rows[y0][x0], j = y0; j <= y1; j++, p = &rows[j][x0]) {
        for (i = x0; i <= x1; i++, p++) {
            if (p->elevation_6 == terr)
                count++;
        }
    }
    return count;
}

#pragma function(memcpy)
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
#pragma intrinsic(memcpy)
#pragma function(memset)

// 0x4C2A00 — scale helper: float(250 - a1*15) over three __stdcall args.
MATCH_FUNC(0x4C2A00)
float __stdcall Scale3_4C2A00(int a1, int a2, int a3)
{
    int v = a1 * 3;
    v *= 5;
    int r = 0xfa - v;
    return (float)r;
}

// 0x4C2A20 — scan the whole grid for cells whose terrain and elevation bytes
// equal the two arguments while the occupancy byte is zero, appending each
// cell node to head; then propagate the head list through 4BF890.
MATCH_FUNC(0x4C2A20)
void RGE_RANDOM_MAP_MODULE::CollectCells_4C2A20(GridNode4BF6B0* head, unsigned char terrain, unsigned char elevation)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (tiles[y][x].terrain == terrain && tiles[y][x].elevation == elevation
                && pool_2c[y][x] == 0)
                Insert_4BF7D0(head, &rows[y][x]);
        }
    }
    TestShuffle_4BF890(head);
}

// 0x4C2AD0 — unlink every node in the square around (x,y) with radius r:
// clamp x0/y0 to 0, x1 to width-1, then walk y0..x1 rows and x0..x1 columns
// (the original reuses x1 as the row bound) and call Unlink_4BF810.
MATCH_FUNC(0x4C2AD0)
void RGE_RANDOM_MAP_MODULE::UnlinkSquare_4C2AD0(int x, int y, int r)
{
    int x0 = x - r;
    int y0 = y - r;
    int x1 = x + r;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    int yy = y0;
    if (y0 > x1)
        return;
    for (; yy <= x1; yy++)
    {
        if (x0 > x1)
            continue;
        for (int xx = x0; xx <= x1; xx++)
            Unlink_4BF810(&rows[yy][xx]);
    }
}

#pragma function(memcpy)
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
#pragma intrinsic(memcpy)

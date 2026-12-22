// rge_rmm_connection_generator.cpp: TU152 of the original link order (0x4C9980-0x4C9FA0), low confidence; name: inferred: core vt:0x623A5C RGE_RMM_Connection_Generator.
// Classes: vt:0x623A5C; RMM connection (shallows) generator
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4C25F0.cpp, Source/ui/C_vt623A5C.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt623A5C.cpp
#include "C_vt623A5C.hpp"

#include "ui/S47E630.hpp"

#include "ui/T4BF1C0.hpp"

extern int __cdecl rand_5FCA45();

// ---- from Source/ui/C_cluster_4C25F0.cpp
// C_cluster_4C25F0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"

// 0x4C99C0 — tail-call forwarder to 0x4BF2A0.
extern void sub_4BF2A0();


// 0x4C9980 — vtable-0x623A5C copy constructor: base init 4BF1C0(a1,a2,1),
// literal vtable store, +0x24 = 2.1f, copy the 0x8AD6-dword block from src
// into +0x38 (memcpy intrinsic -> rep movsd), return this. Caller 0x4C585A
// allocates 0x22B90 and passes (owner+0xC, owner, owner+0x10DC).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4C9980)
RGE_RMM_Connection_Generator* RGE_RMM_Connection_Generator::Ctor_4C9980(int a1, int a2, void* src)
{
    this->Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x623A5C;
    this->field_24 = 2.1f;
    memcpy((char*)this + 0x38, src, 0x8ad6 * 4);
    return this;
}
#pragma function(memcpy)
#pragma intrinsic(memcpy)

MATCH_FUNC(0x4C99C0)
void __cdecl sub_4C99C0()
{
    sub_4BF2A0();
}

#pragma function(memcpy)
// 0x4C99D0 - slot 1: clear the node links, link every pair of members in
// each group (0x4C9C30), refresh the whole map (0x47E630), mark the shore.
MATCH_FUNC(0x4C99D0)
char RGE_RMM_Connection_Generator::Build_4C99D0()
{
#ifndef MATCHED_NATIVE
    ClearLinks_4BF840();
    for (int g = 0; g < group_count; g++)
        for (int i = 0; i < recs[g].count; i++)
            for (int j = i + 1; j < recs[g].count; j++)
                Connect_4C9C30(g, i, j);
    ((S47E630*)map)->GrowTerrain_47E630(0, 0, width, height, 1);
    MarkShore_4C9AA0();
#endif
    return 1;
}
#pragma intrinsic(memcpy)

#pragma function(memcpy)
// 0x4C9A70 - water terrains 1, 4, 0x16, 0x17.
MATCH_FUNC(0x4C9A70)
bool RGE_RMM_Connection_Generator::IsWater_4C9A70(unsigned char terrain)
{
    if (terrain == 1)
        return true;
    if (terrain == 4)
        return true;
    if (terrain == 0x16)
        return true;
    if (terrain == 0x17)
        return true;
    return false;
}
#pragma intrinsic(memcpy)

#pragma function(memcpy)
// 0x4C9AA0 - every land tile with water among its 8 neighbours becomes
// terrain 2 (beach); a beach tile without water nearby becomes 6.
MATCH_FUNC(0x4C9AA0)
void RGE_RMM_Connection_Generator::MarkShore_4C9AA0()
{
    int hm1 = height - 1;
    int wm1 = width - 1;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (IsWater_4C9A70(tiles[y][x].terrain))
                continue;
            char near_water = 0;
            if ((y > 0 && IsWater_4C9A70(tiles[y - 1][x].terrain))
                || (y < hm1 && IsWater_4C9A70(tiles[y + 1][x].terrain)))
                near_water = 1;
            if (x > 0) {
                if (IsWater_4C9A70(tiles[y][x - 1].terrain)
                    || (y > 0 && IsWater_4C9A70(tiles[y - 1][x - 1].terrain))
                    || (y < hm1 && IsWater_4C9A70(tiles[y + 1][x - 1].terrain)))
                    near_water = 1;
            }
            if (x < wm1) {
                if (IsWater_4C9A70(tiles[y][x + 1].terrain)
                    || (y > 0 && IsWater_4C9A70(tiles[y - 1][x + 1].terrain))
                    || (y < hm1 && IsWater_4C9A70(tiles[y + 1][x + 1].terrain)))
                    near_water = 1;
            }
            if (near_water == 1)
                tiles[y][x].terrain = 2;
            else if (tiles[y][x].terrain == 2)
                tiles[y][x].terrain = 6;
        }
    }
}
#pragma intrinsic(memcpy)

#pragma function(memcpy)
// 0x4C9C30 - link members a and b of group g: route from a to b (0x4BF980,
// per-terrain costs f_1e4); if the route reaches b, walk it back along the
// direction bytes in pool_2c, queueing a random-radius box of tiles around
// every step, then retag every queued tile's terrain through f_144.
// WIP: only the final retag loop differs. Re-reading the table entry gives
// the original's `mov cl,<v>` byte copy; left: the original keeps -1 in edi
// (`or edi,-1` before the loop) and v in ebx (`cmp ebx,edi`); ours compares
// with an immediate. Tried a named -1 local (folded), `-1 < v`, `v != -1 &&`,
// function-scope v, terrain-byte temps. gb = this + g*0x59C is the original's
// CSE base (&recs[g] folds +0x38 into the pointer and moves everything).
// W5-06: `int v = tbl[*p]; if (v > -1) *p = v;` (49) and an `int* tb` table
// local (176) are worse; the -1 register still needs a source for its 2nd use.
// W8-7: v local with `-1 < v`, a `none = -1` local, `v = -1` at function scope,
// `v != -1 && v > -1`, recs[g].replace_144: 40..168 (the 16 trailing `add
// [eax],al` lines are the jump table: the real miss is ~7 lines).
// W9-5: ralog: with an `int v` local, v gets ecx (prio 56) and no #-1 constant
// candidate exists at all; the original's edi=-1 needs >=3 weighted -1 uses. Park.
// Parked 2026-12-16: 7 diff (jump-table noise ~16 lines), edi=-1 needs >=3 weighted -1 uses; named -1/local/table forms tried.
// wave 6 2026-12-21: `v = (t > -1) ? t : -1; if (v != -1)`, `-1 < t`, an `int v = -1` bound, a dummy
// else: 5..22; hoistdecl (every block local at function scope): 5.
WIP_FUNC(0x4C9C30)
void RGE_RMM_Connection_Generator::Connect_4C9C30(int g, int a, int b)
{
    int ax = recs[g].pos[a].x;
    int ay = recs[g].pos[a].y;
    int bx = recs[g].pos[b].x;
    int by = recs[g].pos[b].y;
    int cx = bx;
    int cy = by;
    char* gb = (char*)this + g * 0x59c;
    GridNode4BF6B0 node;
    InitNode_4BF6B0((int*)&node);
    FindPathOnce_4BF980(ax, ay, (int)&cx, (int)&cy, (int)(gb + 0x534));
    if (cx != bx || cy != by)
        return;
    int y = cy;
    int x = cx;
    if (x < 0 || x >= width || y < 0 || y >= height)
        return;
    node.next = 0;
    node.prev = 0;
    int done = 0;
    for (;;) {
        switch (pool_2c[y][x]) {
        case 7: y--; break;
        case 6: y++; break;
        case 11: y--; x--; break;
        case 9: y--; x++; break;
        case 10: y++; x--; break;
        case 5: x--; break;
        case 8: y++; x++; break;
        case 4: x++; break;
        default: done = 1; break;
        }
        if (x < 0 || x >= width || y < 0 || y >= height || done)
            break;
        unsigned int t = tiles[y][x].terrain;
        int var = recs[g].size_var_a4[t];
        int base = recs[g].size_04[t] - var;
        int twice = var * 2;
        int x0 = x - rand_5FCA45() * twice / 32767 - base;
        if (x0 < 0)
            x0 = 0;
        int y0 = y - rand_5FCA45() * twice / 32767 - base;
        if (y0 < 0)
            y0 = 0;
        int x1 = rand_5FCA45() * twice / 32767 + base + x;
        if (x1 >= width)
            x1 = width - 1;
        int y1 = rand_5FCA45() * twice / 32767 + base + y;
        if (y1 >= height)
            y1 = height - 1;
        for (int j = y0; j <= y1; j++)
            for (int i = x0; i <= x1; i++)
                Push_4BF700(&node, i, j, 0, 0.0f);
        pool_2c[cy][cx] = 0xff;
        cx = x;
        cy = y;
    }
    int c;
    while (Pop_4BF790(&node, &x, &y, &c)) {
        unsigned char* p = &tiles[y][x].terrain;
        if (((int*)(gb + 0x494))[*p] > -1)
            *p = (unsigned char)((int*)(gb + 0x494))[*p];
    }
    Detach_4BF6E0(&node);
}
#pragma intrinsic(memcpy)

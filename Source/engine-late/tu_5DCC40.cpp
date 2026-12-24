// C_visgrid — fog-of-war visibility: the per-player tile counter grid VisGrid
// (ctor 0x5DD890, free 0x5DDA80, explore/unsee 0x5DDD40..0x5DE450, explored
// ratio 0x5DDCF0), the tile visibility query 0x5DDB50 and the global
// visibility bit words VisBits (0x5DE630, flag setter 0x5DE800). Moved out of
// free_engine-late.cpp.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"

#include "engine-late/VisSpan.hpp"
#include "engine-late/C_visgrid.hpp"
extern int g_vis_off_77267c;

#include "globals.hpp"
struct VisTile { char pad_00[9]; unsigned char b9; char pad_0a[PAD(0x1c - 0xa, 30)]; };  // 28 bytes
class VisExplore {
public:
    char pad_00[0xc];
    int dirty_c;                  // +0x0C (0x5DDC60)
    void Mark_4AEF90(int x, int y);
};
class VisWorld {
public:
    char pad_00[PAD(0x34, 64)];
    class VisMap* map_34;         // +0x34
    char pad_38[PAD(0x4c - 0x38, 40)];
    VisPlayer** players_4c;       // +0x4C
    char pad_50[PAD(0x94 - 0x50, 116)];
    short ally_94;                // +0x94 current player
};
class VisPlayer {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void TileSeen_50(int x, int y);
    char pad_04[PAD(0x8c - 4, 160)];
    VisWorld* world_8c;           // +0x8C
    char pad_90[PAD(0x9c - 0x90, 24)];
    int id_9c;                    // +0x9C
    char pad_a0[PAD(0xac - 0xa0, 20)];
    VisExplore explore_ac;        // +0xAC
    char pad_ac2[PAD(0xfc - 0xac - sizeof(VisExplore), 76)];
    int shared_fc[9];             // +0xFC
    int seen_120;                 // +0x120 explored mask (0x5DDB50)
    int visible_124;              // +0x124 visible mask
    int Get_48F970();
};
class VisMap {
public:
    char pad_00[PAD(8, 16)];
    int w_8;                      // +0x08
    int h_c;                      // +0x0C
    char pad_10[PAD(0x8e8c - 0x10, 36864)];
    VisTile** rows_8e8c;          // +0x8E8C
    char Sub_47CC40(int x, int y, int* col, int* row);
    char Sub_47CCF0(int x, int y, int* a, int* b, int* c, int* d);
};

// Visibility map (fog of war) helpers 0x5DDD40..0x5DE320.

// 0x5DD960 — load ctor: grid size, explored count (save version >= 6.7),
// player id (2 bytes) and the counter grid; then the player's bit masks.
extern float g_save_version_6611fc;
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read

extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write

// 0x5DE690 — load: width, height and the bit words (reallocated when the
// size changed); an empty size clears the block.
extern void __cdecl sub_4BE980(int fd, void* p, int n);    // read

extern void __cdecl sub_4BEBD0(int fd, void* p, int n);

#pragma intrinsic(memset)
// 0x5DD890 — per-player counter grid (0xFF = never seen) and the player's
// visible / explored bit masks.
MATCH_FUNC(0x5DD890)
VisGrid* VisGrid::Init_5DD890(VisMap* map, VisPlayer* player)
{
    player_04 = player->world_8c;
    player_08 = player;
    map_0c = map;
    w_14 = map->w_8;
    h_18 = map->h_c;
    explored_1c = 0;
    size_20 = w_14 * h_18;
    if (w_14 > 0 && h_18 > 0) {
        grid_10 = (unsigned char*)calloc_5F8FF0(size_20, 1);
        rows_00 = (unsigned char**)calloc_5F8FF0(h_18, sizeof(void*));
        for (int i = 0; i < h_18; i++)
            rows_00[i] = grid_10 + w_14 * i;
        memset(grid_10, 0xff, h_18 * w_14);
    } else {
        grid_10 = 0;
        rows_00 = 0;
    }
    or_24 = 1 << player->id_9c;
    and_28 = ~or_24;
    or_2c = or_24 << 16;
    and_30 = ~or_2c;
    return this;
}

#pragma function(memset)
MATCH_FUNC(0x5DD960)
VisGrid* VisGrid::Load_5DD960(int fd, VisWorld* world)
{
    short id;
    player_04 = world;
    map_0c = world->map_34;
    explored_1c = 0;
    sub_4BE980(fd, &w_14, 4);
    sub_4BE980(fd, &h_18, 4);
    if (g_save_version_6611fc >= 6.7f)
        sub_4BE980(fd, &explored_1c, 4);
    sub_4BE980(fd, &id, 2);
    size_20 = w_14 * h_18;
    player_08 = world->players_4c[id];
    if (w_14 > 0 && h_18 > 0) {
        grid_10 = (unsigned char*)calloc_5F8FF0(size_20, 1);
        rows_00 = (unsigned char**)calloc_5F8FF0(h_18, sizeof(void*));
        for (int i = 0; i < h_18; i++)
            rows_00[i] = grid_10 + w_14 * i;
        sub_4BE980(fd, grid_10, h_18 * w_14);
    } else {
        grid_10 = 0;
        rows_00 = 0;
    }
    or_24 = 1 << id;
    and_28 = ~or_24;
    or_2c = or_24 << 16;
    and_30 = ~or_2c;
    return this;
}

MATCH_FUNC(0x5DDA80)
void VisGrid::Free_5DDA80()
{
    if (grid_10) {
        free_5F90B0(grid_10);
        grid_10 = 0;
    }
    if (rows_00) {
        free_5F90B0(rows_00);
        rows_00 = 0;
    }
    player_08 = 0;
    map_0c = 0;
}

MATCH_FUNC(0x5DDAC0)
void VisGrid::Save_5DDAC0(int fd)
{
    sub_4BEBD0(fd, &w_14, 4);
    sub_4BEBD0(fd, &h_18, 4);
    if (g_save_version_6611fc >= 6.7f)
        sub_4BEBD0(fd, &explored_1c, 4);
    sub_4BEBD0(fd, &player_08->id_9c, 2);
    if (w_14 > 0 && h_18 > 0)
        sub_4BEBD0(fd, grid_10, h_18 * w_14);
}

// 0x5DDB50 — visibility of tile (x, y) for the +0x08 player masks: 0x0F
// when the explored-now mask (+0x124) hits, 0x80 for the seen mask (+0x120).
MATCH_FUNC(0x5DDB50)
unsigned char VisGrid::Get_5DDB50(int x, int y)
{
    int v = g_vis_rows_77227c[y][x];
    VisPlayer* m = player_08;
    if (v & m->visible_124)
        return 0xf;
    unsigned char r = (m->seen_120 & v) ? 0x80 : 0;
    return r;
}

// 0x5DDB90 — set every counter to v; 0xFF (never seen) / 0 clear the
// player's visible (and for 0xFF explored) bits, anything else sets both.
MATCH_FUNC(0x5DDB90)
void VisGrid::Fill_5DDB90(unsigned char v)
{
    int x, y;
    for (y = 0; y < h_18; y++)
        for (x = 0; x < w_14; x++)
            rows_00[y][x] = v;
    if (v != 0xff && v != 0) {
        int m = or_2c | or_24;
        for (y = 0; y < h_18; y++)
            for (x = 0; x < w_14; x++)
                g_vis_rows_77227c[y][x] |= m;
    } else {
        int m = and_28;
        if (v == 0xff)
            m &= and_30;
        for (y = 0; y < h_18; y++)
            for (x = 0; x < w_14; x++)
                g_vis_rows_77227c[y][x] &= m;
    }
    if (v == 0xff)
        explored_1c = 0;
    else
        explored_1c = size_20;
}

// 0x5DDC60 — explore every never-seen tile (0xFF counter): reset it, count
// it, set the explored bit and notify the player's explore tracker.
MATCH_FUNC(0x5DDC60)
void VisGrid::ExploreAll_5DDC60()
{
    for (int y = 0; y < h_18; y++)
        for (int x = 0; x < w_14; x++)
            if (rows_00[y][x] == 0xff) {
                rows_00[y][x] = 0;
                explored_1c++;
                g_vis_rows_77227c[y][x] |= or_2c;
                player_08->explore_ac.Mark_4AEF90(x, y);
            }
    player_08->explore_ac.dirty_c = 1;
}

// 0x5DDCF0 — explored ratio: explored tiles / grid size, as a float.
MATCH_FUNC(0x5DDCF0)
float VisGrid::Ratio_5DDCF0()
{
    return (REGFLOAT)this->explored_1c / this->size_20;
}

// 0x5DDD00 — span table for radius r (clamped 0..20): square or circle.
MATCH_FUNC(0x5DDD00)
VisSpan* VisGrid::Spans_5DDD00(int r, int square)
{
    if (r > 20)
        r = 20;
    else if (r < 0)
        r = 0;
    if (square)
        return g_square_spans_6611a8[r];
    return g_circle_spans_661154[r];
}

// 0x5DDD40 — explore/see the tiles of span table r (circle or square) around
// (x, y): first sight counts as explored (player +0xAC, shared ally +0xC0).
// The pointer bumps live in the for header as `p++, v++, tx++, t++` (that
// order): body bumps loaded t into edx before the `*p = c` store.
MATCH_FUNC(0x5DDD40)
int VisGrid::Explore_5DDD40(int x, int y, int r, int square, int flag, int a6, PTRINT a7)
{
    int col, row;
    int count = 0;
    if (g_vis_off_77267c != 0)
        return 0;
    int shared;
    short ally = player_04->ally_94;
    if (ally != -1 && player_04->players_4c[ally] != 0)
        shared = player_04->players_4c[ally]->shared_fc[player_08->id_9c] == 1;
    else
        shared = 0;
    VisPlayer* other = 0;
    int c3, d3;
    if (shared)
        other = player_04->players_4c[ally];
    if (r > 20)
        r = 20;
    VisSpan* sp;
    if (square)
        sp = g_square_spans_6611a8[r];
    else
        sp = g_circle_spans_661154[r];
    for (; sp->dy != 999; sp++) {
        int ty = sp->dy + y;
        if (ty < 0 || ty >= h_18)
            continue;
        int tx = sp->x0 + x;
        if (tx < 0)
            tx = 0;
        int x1 = sp->x1 + x;
        if (x1 >= w_14)
            x1 = w_14 - 1;
        unsigned char* p = rows_00[ty] + tx;
        unsigned int* v = &g_vis_rows_77227c[ty][tx];
        VisTile* t = &map_0c->rows_8e8c[ty][tx];
        for (; tx <= x1; p++, v++, tx++, t++) {
            unsigned char c = *p + 1;
            if (c == 0) {
                count++;
                explored_1c++;
                player_08->explore_ac.Mark_4AEF90(tx, ty);
                if (player_08->Get_48F970())
                    player_08->TileSeen_50(tx, ty);
                if (shared)
                    ((VisExplore*)((char*)other + OFF(RGE_Player, 0xc0, 248)))->Mark_4AEF90(tx, ty);
                if (((unsigned char*)t)[0xb] & 0x60) {
                    if (map_0c->Sub_47CC40(tx, ty, &col, &row) && rows_00[row][col] == 0xff
                        && map_0c->Sub_47CCF0(tx, ty, &col, &row, &c3, &d3)) {
                        *p = 1;
                        ExploreNew_5DE450(col, row, c3, d3, flag, a6);
                    }
                }
                *v |= or_2c;
                c = 1;
                goto seen;
            } else if (c == 1) {
            seen:
                if (flag)
                    t->b9 = 0xf;
                *v |= or_24;
                if (player_08->Get_48F970())
                    player_08->TileSeen_50(tx, ty);
            } else if (c == 0xfa)
                c = 0xf9;
            *p = c;
        }
    }
    return count;
}

// 0x5DE000 — undo 0x5DDD40's sight for span table r: decrement each counter,
// clearing the visible bits (+0x28 mask) and marking the tile 0x80 at zero.
MATCH_FUNC(0x5DE000)
void VisGrid::Unsee_5DE000(int x, int y, int r, int square, int flag, int a6, PTRINT a7)
{
    VisTile* t = 0;
    if (g_vis_off_77267c != 0)
        return;
    if (r > 20)
        r = 20;
    VisSpan* sp;
    if (square)
        sp = g_square_spans_6611a8[r];
    else
        sp = g_circle_spans_661154[r];
    for (; sp->dy != 999; sp++) {
        int ty = sp->dy + y;
        if (ty < 0 || ty >= h_18)
            continue;
        int tx = sp->x0 + x;
        if (tx < 0)
            tx = 0;
        int x1 = sp->x1 + x;
        if (x1 >= w_14)
            x1 = w_14 - 1;
        unsigned char* p = rows_00[ty] + tx;
        unsigned int* v = &g_vis_rows_77227c[ty][tx];
        if (flag)
            t = &map_0c->rows_8e8c[ty][tx];
        for (; tx <= x1; tx++) {
            unsigned char c = *p - 1;
            if (c == 0xff)
                c = 0;
            if (c == 0) {
                if (flag)
                    t->b9 = 0x80;
                *v &= and_28;
            }
            *p = c;
            p++;
            v++;
            t++;
        }
    }
}

// 0x5DE120 — 0x5DDD40 for a clamped tile rectangle (no Get_48F970 / 0x5DE450).
// Remaining diff: register allocation. The original keeps x0 in ecx and the
// row in edx (ours swapped), reloading x0 after the explore calls. Tried:
// loop on y0 directly, function-scope tx/ty, shared/else form, tile/other order.
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// w11: separate `ty` loop var 70 -> 68. ralog: the ty split piece (prio 62,
// Mark calls in the inner loop) is coloured before x0 (58) and takes ecx; the
// original colours x0 first (x0 ecx, ty edx). permute 8x60: nothing.
// WIP: 46 instructions differ (was 48; permute: swapped c = 1 before *v |= or_2c). Left: register allocation (original x0 ecx, row edx; ours swapped).
// blk-near 2026-12-18: 1 try + guided_search (no improvement), best blk 46 (baseline), no drop.
// Tried prefix increments for ty/tx loops (46); guided_search 46 -> 46.
// 2026-12-21 (wave 2): MATCH. `int tx = x0;` defined at the top of the row loop and used for
// p/v/t (a scripted cross product: any tx use there gives 4, x0 everywhere 46), then the
// permuter's `c = 1` swap undone (`*v |= or_2c; c = 1;` as the binary stores before mov al,1).
MATCH_FUNC(0x5DE120)
int VisGrid::ExploreRect_5DE120(int x0, int y0, int x1, int y1, int flag, int a6, PTRINT a7)
{
    int count = 0;
    if (g_vis_off_77267c != 0)
        return 0;
    int shared = 0;
    short ally = player_04->ally_94;
    if (ally != -1)
        shared = player_04->players_4c[ally]->shared_fc[player_08->id_9c] == 1;
    VisTile* t = 0;
    VisPlayer* other = 0;
    if (shared)
        other = player_04->players_4c[ally];
    if (x0 >= w_14 || x1 < 0 || y0 >= h_18 || y1 < 0)
        return 0;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= w_14)
        x1 = w_14 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= h_18)
        y1 = h_18 - 1;
    for (int ty = y0; ty <= y1; ty++) {
        int tx = x0;
        unsigned char* p = rows_00[ty] + tx;
        unsigned int* v = &g_vis_rows_77227c[ty][tx];
        if (flag)
            t = &map_0c->rows_8e8c[ty][tx];
        for (; tx <= x1; tx++) {
            unsigned char c = *p + 1;
            if (c == 0) {
                count++;
                explored_1c++;
                player_08->explore_ac.Mark_4AEF90(tx, ty);
                if (shared)
                    ((VisExplore*)((char*)other + OFF(RGE_Player, 0xc0, 248)))->Mark_4AEF90(tx, ty);
                *v |= or_2c;
                c = 1;
                goto seen;
            } else if (c == 1) {
            seen:
                if (flag)
                    t->b9 = 0xf;
                *v |= or_24;
            } else if (c == 0xfa)
                c = 0xf9;
            *p = c;
            p++;
            v++;
            t++;
        }
    }
    return count;
}

// 0x5DE320 — 0x5DE000 for a clamped tile rectangle.
MATCH_FUNC(0x5DE320)
void VisGrid::UnseeRect_5DE320(int x0, int y0, int x1, int y1, int flag, int a6, PTRINT a7)
{
    VisTile* t = 0;
    if (g_vis_off_77267c != 0)
        return;
    if (x0 >= w_14 || x1 < 0 || y0 >= h_18 || y1 < 0)
        return;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= w_14)
        x1 = w_14 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= h_18)
        y1 = h_18 - 1;
    for (int ty = y0; ty <= y1; ty++) {
        unsigned char* p = rows_00[ty] + x0;
        unsigned int* v = &g_vis_rows_77227c[ty][x0];
        if (flag)
            t = &map_0c->rows_8e8c[ty][x0];
        for (int tx = x0; tx <= x1; tx++) {
            unsigned char c = *p - 1;
            if (c == 0xff)
                c = 0;
            if (c == 0) {
                if (flag)
                    t->b9 = 0x80;
                *v &= and_28;
            }
            *p = c;
            p++;
            v++;
            t++;
        }
    }
}

// 0x5DE450 — explore the never-seen tiles (counter 0xFF) of a clamped tile
// rectangle: counter -> 0, explored marks (player +0xAC, shared ally +0xC0),
// optional fog byte 0x80, explored bit word. Returns the count.
// Left: register allocation from the prologue on: the original zeroes with
// edi (ours ebx), keeps x1 in ebp / w in edx for the clamps (ours edx/edi)
// and keeps x0 in ecx through the row loop. Tried: looping on y0, count
// declared late, t as a byte pointer to +9, pointer bump order.
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// WIP: 60 instructions differ (was 68; permute: swapped pointer/address declarations order, comm != ally).
// 2026-12-21 (wave 2): MATCH. As in 0x5DE120: `int tx = x0;` first in the row loop and used for the
// row pointers, which are computed in the binary's order p, v, t (the permuter's t, v, p order: 78).
MATCH_FUNC(0x5DE450)
int VisGrid::ExploreNew_5DE450(int x0, int y0, int x1, int y1, int flag, int a6)
{
    int count = 0;
    if (g_vis_off_77267c != 0)
        return 0;
    int shared;
    short ally = player_04->ally_94;
    if (-1 != ally && player_04->players_4c[ally]->shared_fc[player_08->id_9c] == 1)
        shared = 1;
    else
        shared = 0;
    VisPlayer* other = 0;
    if (shared)
        other = player_04->players_4c[ally];
    if (x0 >= w_14 || x1 < 0 || y0 >= h_18 || y1 < 0)
        return 0;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= w_14)
        x1 = w_14 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= h_18)
        y1 = h_18 - 1;
    for (int ty = y0; ty <= y1; ty++) {
        int tx = x0;
        unsigned char* p = rows_00[ty] + tx;
        unsigned int* v = &g_vis_rows_77227c[ty][tx];
        VisTile* t = &map_0c->rows_8e8c[ty][tx];
        for (; tx <= x1; tx++) {
            if (*p == 0xff) {
                count++;
                explored_1c++;
                player_08->explore_ac.Mark_4AEF90(tx, ty);
                if (shared)
                    ((VisExplore*)((char*)other + OFF(RGE_Player, 0xc0, 248)))->Mark_4AEF90(tx, ty);
                if (flag)
                    t->b9 = 0x80;
                *v |= or_2c;
                *p = 0;
            }
            p++;
            t++;
            v++;
        }
    }
    return count;
}

// 0x5DE630 — the global w x h visibility bit words (g_vis_off_77267c cleared).
MATCH_FUNC(0x5DE630)
VisBits* VisBits::Init_5DE630(int w, int h)
{
    w_0 = w;
    h_4 = h;
    g_vis_off_77267c = 0;
    if (h_4 > 0 && w_0 > 0) {
        bits_8 = (unsigned int*)calloc_5F8FF0(w_0 * h_4, 4);
        Clear_5DE7B0();
        return this;
    }
    bits_8 = 0;
    w_0 = 0;
    h_4 = 0;
    Clear_5DE7B0();
    return this;
}

MATCH_FUNC(0x5DE690)
void VisBits::Load_5DE690(int fd)
{
    int ow = w_0;
    int oh = h_4;
    sub_4BE980(fd, &w_0, 4);
    sub_4BE980(fd, &h_4, 4);
    if (h_4 > 0 && w_0 > 0) {
        if (ow != w_0 || oh != h_4) {
            if (bits_8)
                free_5F90B0(bits_8);
            bits_8 = (unsigned int*)calloc_5F8FF0(h_4 * w_0, 4);
        }
        sub_4BE980(fd, bits_8, h_4 * w_0 * 4);
        return;
    }
    h_4 = 0;
    bits_8 = 0;
    w_0 = 0;
}

// 0x5DE730 — teardown: no rows, rebuild (clear) the row table, free the bits.
MATCH_FUNC(0x5DE730)
void VisBits::Free_5DE730()
{
    h_4 = 0;
    Clear_5DE7B0();
    if (bits_8)
        free_5F90B0(bits_8);
}

// 0x5DE760 — write width, height and (when non-empty) the bit words to fd.
MATCH_FUNC(0x5DE760)
void VisBits::Save_5DE760(int fd)
{
    sub_4BEBD0(fd, &w_0, 4);
    sub_4BEBD0(fd, &h_4, 4);
    if (h_4 > 0 && w_0 > 0)
        sub_4BEBD0(fd, bits_8, w_0 * h_4 * 4);
}

// 0x5DE7B0 — point g_vis_rows_77227c[y] at row y of the bits; zero the rest of the
// 256-entry row table.
MATCH_FUNC(0x5DE7B0)
void VisBits::Clear_5DE7B0()
{
    int i;
    for (i = 0; i < h_4; i++)
        g_vis_rows_77227c[i] = bits_8 + w_0 * i;
    for (i = h_4; i < 256; i++)
        g_vis_rows_77227c[i] = 0;
}

// 0x5DE800 — set the visibility flag g_vis_off_77267c.
MATCH_FUNC(0x5DE800)
void VisBits::Set_5DE800(int v)
{
    g_vis_off_77267c = v;
}

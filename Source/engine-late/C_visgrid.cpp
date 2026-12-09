// C_visgrid — fog-of-war visibility: the per-player tile counter grid VisGrid
// (ctor 0x5DD890, free 0x5DDA80, explore/unsee 0x5DDD40..0x5DE450, explored
// ratio 0x5DDCF0), the tile visibility query 0x5DDB50 and the global
// visibility bit words VisBits (0x5DE630, flag setter 0x5DE800). Moved out of
// free_engine-late.cpp.
#include "Function.hpp"

extern int __cdecl sub_5F90B0(int a1);
extern void __cdecl sub_5F90B0(void* p);   // overload: pointer callers
extern void* __cdecl sub_5F8F80(int size);
extern void* __cdecl sub_5F8FF0(unsigned n, unsigned size);   // calloc
#include "engine-late/VisSpan.hpp"
extern int g_77267c;

// 0x5DDB50 — visibility of tile (x, y) for the +0x08 player masks: 0x0F
// when the explored-now mask (+0x124) hits, 0x80 for the seen mask (+0x120).
extern int* g_77227c[];
struct V5DD_Masks {
    char pad_00[0x120];
    int seen_120;                 // +0x120
    int visible_124;              // +0x124
};
class V5DD_VisMap {
public:
    int pad_0[2];
    V5DD_Masks* masks_8;          // +0x08
    unsigned char Get_5DDB50(int x, int y);
};
MATCH_FUNC(0x5DDB50)
unsigned char V5DD_VisMap::Get_5DDB50(int x, int y)
{
    int v = g_77227c[y][x];
    V5DD_Masks* m = masks_8;
    if (v & m->visible_124)
        return 0xf;
    unsigned char r = (m->seen_120 & v) ? 0x80 : 0;
    return r;
}

// 0x5DDCF0 — integer ratio converted to float.
class S5DDCF0 {
public:
    char pad_00[0x1c];
    int field_1c;                 // +0x1c
    int field_20;                 // +0x20
    float M_5DDCF0();
};
MATCH_FUNC(0x5DDCF0)
float S5DDCF0::M_5DDCF0()
{
    return (float)this->field_1c / this->field_20;
}

// Visibility map (fog of war) helpers 0x5DDD40..0x5DE320.
extern int* g_77227c[];           // 0x77227C per-row visibility bit words
struct VisTile { char pad_00[9]; unsigned char b9; char pad_0a[0x1c - 0xa]; };  // 28 bytes
class VisExplore {
public:
    char pad_00[0xc];
    int dirty_c;                  // +0x0C (0x5DDC60)
    void Mark_4AEF90(int x, int y);
};
class VisPlayer {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void TileSeen_50(int x, int y);
    char pad_04[0x34 - 4];
    class VisMap* map_34;         // +0x34 (world)
    char pad_38[0x4c - 0x38];
    VisPlayer** players_4c;       // +0x4C
    char pad_50[0x8c - 0x50];
    VisPlayer* world_8c;          // +0x8C
    char pad_90[0x94 - 0x90];
    short ally_94;                // +0x94
    char pad_96[0x9c - 0x96];
    int id_9c;                    // +0x9C
    char pad_a0[0xac - 0xa0];
    VisExplore explore_ac;        // +0xAC
    char pad_ac2[0xfc - 0xac - sizeof(VisExplore)];
    int shared_fc[9];             // +0xFC
    int Get_48F970();
};
class VisMap {
public:
    char pad_00[8];
    int w_8;                      // +0x08
    int h_c;                      // +0x0C
    char pad_10[0x8e8c - 0x10];
    VisTile** rows_8e8c;          // +0x8E8C
    char Sub_47CC40(int x, int y, int* col, int* row);
    char Sub_47CCF0(int x, int y, int* a, int* b, int* c, int* d);
};
class VisGrid {
public:
    unsigned char** rows_00;      // +0x00 per-tile visibility counters
    VisPlayer* player_04;         // +0x04
    VisPlayer* player_08;         // +0x08
    VisMap* map_0c;               // +0x0C
    unsigned char* grid_10;       // +0x10 w*h counters (rows_00 point into it)
    int w_14;                     // +0x14
    int h_18;                     // +0x18
    int explored_1c;              // +0x1C
    int size_20;                  // +0x20
    int or_24;                    // +0x24
    int and_28;                   // +0x28
    int or_2c;                    // +0x2C
    int and_30;                   // +0x30
    VisGrid* Init_5DD890(VisMap* map, VisPlayer* player);
    VisGrid* Load_5DD960(int fd, VisPlayer* world);
    void Free_5DDA80();
    void Save_5DDAC0(int fd);
    void Fill_5DDB90(unsigned char v);
    void ExploreAll_5DDC60();
    int Explore_5DDD40(int x, int y, int r, int square, int flag, int a6, int a7);
    int ExploreNew_5DE450(int x0, int y0, int x1, int y1, int flag, int a6);
    void Unsee_5DE000(int x, int y, int r, int square, int flag, int a6, int a7);
    int ExploreRect_5DE120(int x0, int y0, int x1, int y1, int flag, int a6, int a7);
    void UnseeRect_5DE320(int x0, int y0, int x1, int y1, int flag, int a6, int a7);
    VisSpan* Spans_5DDD00(int r, int square);
};

// 0x5DD890 — per-player counter grid (0xFF = never seen) and the player's
// visible / explored bit masks.
#pragma intrinsic(memset)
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
        grid_10 = (unsigned char*)sub_5F8FF0(size_20, 1);
        rows_00 = (unsigned char**)sub_5F8FF0(h_18, 4);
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

// 0x5DD960 — load ctor: grid size, explored count (save version >= 6.7),
// player id (2 bytes) and the counter grid; then the player's bit masks.
extern float g_6611fc;
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
MATCH_FUNC(0x5DD960)
VisGrid* VisGrid::Load_5DD960(int fd, VisPlayer* world)
{
    short id;
    player_04 = world;
    map_0c = world->map_34;
    explored_1c = 0;
    sub_4BE980(fd, &w_14, 4);
    sub_4BE980(fd, &h_18, 4);
    if (g_6611fc >= 6.7f)
        sub_4BE980(fd, &explored_1c, 4);
    sub_4BE980(fd, &id, 2);
    size_20 = w_14 * h_18;
    player_08 = world->players_4c[id];
    if (w_14 > 0 && h_18 > 0) {
        grid_10 = (unsigned char*)sub_5F8FF0(size_20, 1);
        rows_00 = (unsigned char**)sub_5F8FF0(h_18, 4);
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
        sub_5F90B0(grid_10);
        grid_10 = 0;
    }
    if (rows_00) {
        sub_5F90B0(rows_00);
        rows_00 = 0;
    }
    player_08 = 0;
    map_0c = 0;
}

// 0x5DDAC0 — save: the grid size, the explored count (save version >= 6.7),
// the player id (2 bytes) and the counter grid.
extern float g_6611fc;
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
MATCH_FUNC(0x5DDAC0)
void VisGrid::Save_5DDAC0(int fd)
{
    sub_4BEBD0(fd, &w_14, 4);
    sub_4BEBD0(fd, &h_18, 4);
    if (g_6611fc >= 6.7f)
        sub_4BEBD0(fd, &explored_1c, 4);
    sub_4BEBD0(fd, &player_08->id_9c, 2);
    if (w_14 > 0 && h_18 > 0)
        sub_4BEBD0(fd, grid_10, h_18 * w_14);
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
                g_77227c[y][x] |= m;
    } else {
        int m = and_28;
        if (v == 0xff)
            m &= and_30;
        for (y = 0; y < h_18; y++)
            for (x = 0; x < w_14; x++)
                g_77227c[y][x] &= m;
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
                g_77227c[y][x] |= or_2c;
                player_08->explore_ac.Mark_4AEF90(x, y);
            }
    player_08->explore_ac.dirty_c = 1;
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
        return g_6611a8[r];
    return g_661154[r];
}

// 0x5DDD40 — explore/see the tiles of span table r (circle or square) around
// (x, y): first sight counts as explored (player +0xAC, shared ally +0xC0).
// Remaining diff: loop tail only. The original reuses ebx (dead after the
// `*p = c` store) for the v and t pointer bumps; ours loads t into edx before
// the store. Tried: all p/v/t init orders, bump orders, `*p++`, while loop,
// t as unsigned char* (+9), local declaration orders.
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x5DDD40)
int VisGrid::Explore_5DDD40(int x, int y, int r, int square, int flag, int a6, int a7)
{
    int col, row;
    int count = 0;
    if (g_77267c != 0)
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
        sp = g_6611a8[r];
    else
        sp = g_661154[r];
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
        int* v = &g_77227c[ty][tx];
        VisTile* t = &map_0c->rows_8e8c[ty][tx];
        for (; tx <= x1; tx++) {
            unsigned char c = *p + 1;
            if (c == 0) {
                count++;
                explored_1c++;
                player_08->explore_ac.Mark_4AEF90(tx, ty);
                if (player_08->Get_48F970())
                    player_08->TileSeen_50(tx, ty);
                if (shared)
                    ((VisExplore*)((char*)other + 0xc0))->Mark_4AEF90(tx, ty);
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
            p++;
            v++;
            t++;
        }
    }
    return count;
}

// 0x5DE000 — undo 0x5DDD40's sight for span table r: decrement each counter,
// clearing the visible bits (+0x28 mask) and marking the tile 0x80 at zero.
MATCH_FUNC(0x5DE000)
void VisGrid::Unsee_5DE000(int x, int y, int r, int square, int flag, int a6, int a7)
{
    VisTile* t = 0;
    if (g_77267c != 0)
        return;
    if (r > 20)
        r = 20;
    VisSpan* sp;
    if (square)
        sp = g_6611a8[r];
    else
        sp = g_661154[r];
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
        int* v = &g_77227c[ty][tx];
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
WIP_FUNC(0x5DE120)
int VisGrid::ExploreRect_5DE120(int x0, int y0, int x1, int y1, int flag, int a6, int a7)
{
    int count = 0;
    if (g_77267c != 0)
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
    for (; y0 <= y1; y0++) {
        int ty = y0;
        unsigned char* p = rows_00[ty] + x0;
        int* v = &g_77227c[ty][x0];
        if (flag)
            t = &map_0c->rows_8e8c[ty][x0];
        for (int tx = x0; tx <= x1; tx++) {
            unsigned char c = *p + 1;
            if (c == 0) {
                count++;
                explored_1c++;
                player_08->explore_ac.Mark_4AEF90(tx, ty);
                if (shared)
                    ((VisExplore*)((char*)other + 0xc0))->Mark_4AEF90(tx, ty);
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
void VisGrid::UnseeRect_5DE320(int x0, int y0, int x1, int y1, int flag, int a6, int a7)
{
    VisTile* t = 0;
    if (g_77267c != 0)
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
        int* v = &g_77227c[ty][x0];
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
// WIP: register allocation from the prologue on: the original zeroes with
// edi (ours ebx), keeps x1 in ebp / w in edx for the clamps (ours edx/edi)
// and keeps x0 in ecx through the row loop. Tried: looping on y0, count
// declared late, t as a byte pointer to +9, pointer bump order.
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x5DE450)
int VisGrid::ExploreNew_5DE450(int x0, int y0, int x1, int y1, int flag, int a6)
{
    int count = 0;
    if (g_77267c != 0)
        return 0;
    int shared;
    short ally = player_04->ally_94;
    if (ally != -1 && player_04->players_4c[ally]->shared_fc[player_08->id_9c] == 1)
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
        unsigned char* p = rows_00[ty] + x0;
        int* v = &g_77227c[ty][x0];
        VisTile* t = &map_0c->rows_8e8c[ty][x0];
        for (int tx = x0; tx <= x1; tx++) {
            if (*p == 0xff) {
                count++;
                explored_1c++;
                player_08->explore_ac.Mark_4AEF90(tx, ty);
                if (shared)
                    ((VisExplore*)((char*)other + 0xc0))->Mark_4AEF90(tx, ty);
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

// 0x5DE630 — the global w x h visibility bit words (g_77267c cleared).
class VisBits {
public:
    int w_0;                      // +0x00
    int h_4;                      // +0x04
    int* bits_8;                  // +0x08
    VisBits* Init_5DE630(int w, int h);
    void Load_5DE690(int fd);
    void Free_5DE730();
    void Clear_5DE7B0();
    void Save_5DE760(int fd);
};
MATCH_FUNC(0x5DE630)
VisBits* VisBits::Init_5DE630(int w, int h)
{
    w_0 = w;
    h_4 = h;
    g_77267c = 0;
    if (h_4 > 0 && w_0 > 0) {
        bits_8 = (int*)sub_5F8FF0(w_0 * h_4, 4);
        Clear_5DE7B0();
        return this;
    }
    bits_8 = 0;
    w_0 = 0;
    h_4 = 0;
    Clear_5DE7B0();
    return this;
}

// 0x5DE690 — load: width, height and the bit words (reallocated when the
// size changed); an empty size clears the block.
extern void __cdecl sub_4BE980(int fd, void* p, int n);    // read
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
                sub_5F90B0((void*)bits_8);
            bits_8 = (int*)sub_5F8FF0(h_4 * w_0, 4);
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
        sub_5F90B0((void*)bits_8);
}

extern void __cdecl sub_4BEBD0(int fd, void* p, int n);

// 0x5DE760 — write width, height and (when non-empty) the bit words to fd.
MATCH_FUNC(0x5DE760)
void VisBits::Save_5DE760(int fd)
{
    sub_4BEBD0(fd, &w_0, 4);
    sub_4BEBD0(fd, &h_4, 4);
    if (h_4 > 0 && w_0 > 0)
        sub_4BEBD0(fd, bits_8, w_0 * h_4 * 4);
}

// 0x5DE7B0 — point g_77227c[y] at row y of the bits; zero the rest of the
// 256-entry row table.
MATCH_FUNC(0x5DE7B0)
void VisBits::Clear_5DE7B0()
{
    int i;
    for (i = 0; i < h_4; i++)
        g_77227c[i] = bits_8 + w_0 * i;
    for (i = h_4; i < 256; i++)
        g_77227c[i] = 0;
}

class S5DE800 {
public:
    void Set_5DE800(int v);
};
MATCH_FUNC(0x5DE800)
void S5DE800::Set_5DE800(int v)
{
    g_77267c = v;
}

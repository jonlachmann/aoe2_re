// C_cluster_49B030 / C_cluster_49C1D0 — the obstruction manager ("ob manager",
// log c:\aoeobmanager.txt gated on the LOGOBMANAGER command-line switch): a
// per-tile occupancy word grid (+0x18/+0x1C) plus a hierarchical cell quadtree
// (+0x8C..+0x1B8) of 12-byte cells. Same object as S49D460 in free_ui.cpp
// (the 0x49C760/0x49CF60/0x49D460/0x49D7E0 pick/collect methods) and the
// S49C100 / S49C2C0 setters there (0x49C1B0/0x49C2C0/0x49C2F0); those keep
// their free_ui views for now. Ctor 0x49AFB0, dtor 0x49B030.
#include "Function.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"            // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"    // game world (world_time_10)
#include <string.h>
#pragma intrinsic(memset)

extern void* __cdecl sub_5F8F60(int n);                     // operator new / malloc
extern void __cdecl sub_5F90B0(void* p);                    // operator delete / free
extern void* __cdecl sub_5FCE01(char* name, char* mode);    // fopen
extern int __cdecl sub_5FCD00(void* f);                     // fclose
extern int __cdecl sub_5FD58E_fprintf(void* f, const char* fmt, ...);   // fprintf

extern char g_66E840;                     // obmanager logging enabled
extern float g_66E810;
extern float g_66E814;
extern float g_66E818;
extern float g_66E81C;
extern float g_66E820;
extern float g_66E824;
extern float g_66E828;
extern float g_66E82C;
extern float g_66E830;
extern float g_66E834;
extern float g_66E838;
extern float g_66E83C;
extern unsigned char g_653360[];          // terrain -> obstruction class

// Node pool (0x28 bytes; ctor 0x49F250, dtor 0x49F2A0, alloc 0x49F410,
// free 0x49F480 matched in free_ui.cpp as S49F480::Insert_49F480).
class S49F480Node;
class S49F480 {
public:
    void Insert_49F480(S49F480Node* p);
};
class TObPool : public S49F480 {
public:
    TObPool(int n, int grow);             // 0x49F250
    void Dtor_49F2A0();
    S49F480Node* Alloc_49F410();
    char pad_00[0x28];
};

// 0xD8-byte helper owned at +0x1B8 (ctor 0x494320(owner), dtor 0x494390).
class TObHelper {
public:
    TObHelper(void* owner);               // 0x494320
    void Dtor_494390();
    char pad_00[0xD8];
};

// free_ui.cpp setter views of the same object.
class S49C2C0 {
public:
    void M_49C2C0(int a, int b, int c);
};
class S49C100 {
public:
    void Set_49C2F0(unsigned char a, int b);
};

struct TObTile {                          // 28-byte map tile record
    char pad_00[5];
    unsigned char terrain_05;             // +0x05
    char pad_06[0x1C - 6];
};
struct TObMap {
    char pad_00[8];
    int width_8;                          // +0x08
    int height_C;                         // +0x0C
    char pad_10[0x8E8C - 0x10];
    TObTile** rows_8E8C;                  // +0x8E8C
};
struct TObWorld {
    char pad_00[0x34];
    TObMap* map_34;                       // +0x34
};

struct TObNode {                          // pooled obstruction node
    char pad_00[7];
    unsigned char kind_07;                // +0x07
    char pad_08[0x10 - 8];
    int cell_10;                          // +0x10 cell index
    int idx_14;                           // +0x14 slot in the cell
    int id_18;                            // +0x18
};
struct TObCell {                          // 12 bytes
    TObNode** items_0;
    int count_4;
    int pad_8;
};
struct TObLevel {                         // 20 bytes, array at +0x118
    int idx_0;
    int shift_4;
    int size_8;
    int base_C;
    TObCell* cells_10;
};

struct TObType {
    char pad_00[0x34];
    float rx_34;                          // +0x34
    float ry_38;                          // +0x38
    char pad_3C[0xA1 - 0x3C];
    unsigned char obClass_A1;             // +0xA1
};
struct TObUnit {
    char pad_00[4];
    int id_4;                             // +0x04
    TObType* type_8;                      // +0x08
    char pad_0C[0x38 - 0xC];
    float x_38;                           // +0x38
    float y_3C;                           // +0x3C
    char pad_40[0x50 - 0x40];
    TObNode* node_50;                     // +0x50
};

typedef void (__cdecl* TObCallback)(int ctx, int x0, int y0, int x1, int y1);

class C_cluster_49B030 {
public:
    unsigned char inited_0;               // +0x00
    char pad_01[3];
    TObWorld* world_4;                    // +0x04
    int width_8;                          // +0x08
    int height_C;                         // +0x0C
    float fwidth_10;                      // +0x10
    float fheight_14;                     // +0x14
    int* tiles_18;                        // +0x18
    int** rows_1C;                        // +0x1C
    int field_20;                         // +0x20
    int field_24;                         // +0x24 count of kind-0xED nodes
    void* bufA_28[8];                     // +0x28
    void* bufB_48[8];                     // +0x48
    int count_68[8];                      // +0x68
    int field_88;                         // +0x88
    int levelCount_8C;                    // +0x8C
    TObCell* cells_90;                    // +0x90
    int cellCount_94;                     // +0x94
    int levelOf_98[32];                   // +0x98
    TObLevel levels_118[8];               // +0x118
    TObHelper* helper_1B8;                // +0x1B8
    int field_1BC;                        // +0x1BC
    void* log_1C0;                        // +0x1C0
    TObPool* pool_1C4;                    // +0x1C4
    void* field_1C8;                      // +0x1C8
    int field_1CC;                        // +0x1CC
    unsigned char useSkip_1D0;            // +0x1D0
    char pad_1D1[3];
    int skipCount_1D4;                    // +0x1D4
    int* skip_1D8;                        // +0x1D8
    int field_1DC;                        // +0x1DC
    int field_1E0;                        // +0x1E0
    int field_1E4;                        // +0x1E4
    char pad_1E8[0x1F0 - 0x1E8];
    TObCallback cb_1F0;                   // +0x1F0
    int cbCtx_1F4;                        // +0x1F4
    int field_1F8;                        // +0x1F8
    int filter_1FC;                       // +0x1FC
    S49F480Node* spare_200[4];            // +0x200

    C_cluster_49B030* Ctor_49AFB0();
    void Dtor_49B030();
    void Reset_49B060();
    char Init_49B1D0(TObWorld* w);
    char Free_49B4D0();
    char Terrain_49B5E0();
    char Remove_49BBB0(TObUnit* u);
    char Fill_49C0B0(int x0, int y0, int x1, int y1, int kind, int owner, int a7);
    char Clear_49C140(int x0, int y0, int x1, int y1, TObUnit* u);
    void Unlink_49C210(TObNode* p);
    void SetSkip_49C270(unsigned char on, int* skip, int count);
};

// 0x49AFB0 — constructor: filter -2, clear the scratch buffer pointers, reset,
// and open c:\aoeobmanager.txt when LOGOBMANAGER is on the command line.
MATCH_FUNC(0x49AFB0)
C_cluster_49B030* C_cluster_49B030::Ctor_49AFB0()
{
    filter_1FC = -2;
    memset(bufA_28, 0, sizeof(bufA_28));
    memset(bufB_48, 0, sizeof(bufB_48));
    Reset_49B060();
    log_1C0 = 0;
    if (g_6645c4->M_422180((int)(size_t)ADDR(0x653394)))   // "LOGOBMANAGER"
        g_66E840 = 1;
    else if (!g_66E840)
        return this;
    log_1C0 = sub_5FCE01((char*)ADDR(0x653380), (char*)ADDR(0x64d5a8));
    return this;
}

// 0x49B030 — destructor: free everything, close the log.
MATCH_FUNC(0x49B030)
void C_cluster_49B030::Dtor_49B030()
{
    Free_49B4D0();
    if (g_66E840 && log_1C0)
        sub_5FCD00(log_1C0);
}

// 0x49B060 — zero all state, (re)allocate the eight scratch buffer pairs and
// clear the global pick rect.
MATCH_FUNC(0x49B060)
void C_cluster_49B030::Reset_49B060()
{
    inited_0 = 0;
    world_4 = 0;
    width_8 = 0;
    height_C = 0;
    fwidth_10 = 0;
    fheight_14 = 0;
    field_20 = 0;
    field_24 = 0;
    tiles_18 = 0;
    rows_1C = 0;
    pool_1C4 = 0;
    levelCount_8C = 0;
    cells_90 = 0;
    cellCount_94 = 0;
    memset(levelOf_98, 0, sizeof(levelOf_98));
    memset(levels_118, 0, sizeof(levels_118));
    field_1C8 = 0;
    field_1CC = 0;
    helper_1B8 = 0;
    SetSkip_49C270(0, 0, 0);
    ((S49C2C0*)this)->M_49C2C0(0, 0, 0);
    ((S49C100*)this)->Set_49C2F0(0, 0);
    for (int i = 0; i < 8; i++) {
        if (bufA_28[i] == 0)
            bufA_28[i] = sub_5F8F60(0x4000);
        if (bufB_48[i] == 0)
            bufB_48[i] = sub_5F8F60(0x1000);
        count_68[i] = 0;
    }
    field_1F8 = 0;
    cb_1F0 = 0;
    cbCtx_1F4 = 0;
    field_1BC = 0;
    log_1C0 = 0;
    field_88 = 0;
    g_66E830 = 0;
    g_66E834 = 0;
    g_66E838 = 0;
    g_66E83C = 0;
    g_66E82C = 0;
    g_66E828 = 0;
    g_66E824 = 0;
    g_66E820 = 0;
    g_66E81C = 0;
    g_66E818 = 0;
    g_66E814 = 0;
    g_66E810 = 0;
}

// 0x49B1D0 — size the tile grid from the world map, build the node pool, the
// quadtree levels (cell size 0x1000 halved to fit 2*max(w,h), down to 8) and
// the xor-to-level table, the helper and four spare nodes.
MATCH_FUNC(0x49B1D0)
char C_cluster_49B030::Init_49B1D0(TObWorld* w)
{
    world_4 = w;
    width_8 = w->map_34->width_8;
    height_C = w->map_34->height_C;
    fwidth_10 = (float)width_8;
    fheight_14 = (float)height_C;
    tiles_18 = (int*)sub_5F8F60(height_C * width_8 * 4);
    rows_1C = (int**)sub_5F8F60(height_C * 4);
    int i;
    for (i = 0; i < height_C; i++)
        rows_1C[i] = &tiles_18[width_8 * i];
    memset(tiles_18, 0, height_C * width_8 * 4);
    int n = (int)((float)(height_C * width_8) * 0.25f);
    pool_1C4 = new TObPool(n, n / 2);
    int m = width_8;
    if (m < height_C)
        m = height_C;
    int size = 0x1000;
    while (size > m + m)
        size >>= 1;
    int full = size;
    levelCount_8C = 0;
    int k = 1;
    cellCount_94 = 0;
    while (size >= 8) {
        cellCount_94 = cellCount_94 + k;
        levelCount_8C = levelCount_8C + 1;
        size >>= 1;
        k *= 4;
    }
    cells_90 = (TObCell*)sub_5F8F60(cellCount_94 * 12);
    memset(cells_90, 0, cellCount_94 * 12);
    int base = 0;
    k = 1;
    for (i = 0; i < levelCount_8C; i++) {
        levels_118[i].idx_0 = i;
        levels_118[i].shift_4 = levelCount_8C - i + 2;
        levels_118[i].size_8 = full >> i;
        levels_118[i].base_C = base;
        levels_118[i].cells_10 = &cells_90[base];
        base += k;
        k <<= 2;
    }
    for (i = levelCount_8C; i < 8; i++) {
        levels_118[i].idx_0 = -1;
        levels_118[i].shift_4 = -1;
        levels_118[i].size_8 = 0;
        levels_118[i].base_C = -1;
        levels_118[i].cells_10 = 0;
    }
    for (i = 0; i < 32; i++) {
        int lv = levelCount_8C - 1;
        for (int t = i; t > 0; t >>= 1)
            lv--;
        if (lv < 0)
            lv = -1;
        levelOf_98[i] = lv;
    }
    field_1CC = 16;
    field_1C8 = sub_5F8F60(field_1CC * 16);
    memset(field_1C8, 0, field_1CC * 16);
    helper_1B8 = new TObHelper(this);
    inited_0 = 1;
    for (i = 0; i < 4; i++)
        spare_200[i] = pool_1C4->Alloc_49F410();
    return 1;
}

// 0x49B4D0 — release spare nodes, grids, pool, helper and cells; reset; free
// the scratch buffers.
// WIP: only the cell loop's SIB order differs (original [cells + off], ours
// [off + cells] in both the load and the store). Tried &c[i]->, i[cells],
// int* i*3, explicit char* offset (both operand orders), a cached TObCell*,
// separate/short/unsigned counters, a named temp for the free arg.
WIP_FUNC(0x49B4D0)
char C_cluster_49B030::Free_49B4D0()
{
    int i;
    for (i = 0; i < 4; i++)
        pool_1C4->Insert_49F480(spare_200[i]);
    if (tiles_18)
        sub_5F90B0(tiles_18);
    if (rows_1C)
        sub_5F90B0(rows_1C);
    TObPool* pool = pool_1C4;
    if (pool) {
        pool->Dtor_49F2A0();
        sub_5F90B0(pool);
    }
    if (field_1C8)
        sub_5F90B0(field_1C8);
    TObHelper* h = helper_1B8;
    if (h) {
        h->Dtor_494390();
        sub_5F90B0(h);
    }
    for (i = 0; i < cellCount_94; i++) {
        sub_5F90B0(cells_90[i].items_0);
        cells_90[i].items_0 = 0;
    }
    if (cells_90)
        sub_5F90B0(cells_90);
    Reset_49B060();
    for (i = 0; i < 8; i++) {
        sub_5F90B0(bufA_28[i]);
        bufA_28[i] = 0;
        sub_5F90B0(bufB_48[i]);
        bufB_48[i] = 0;
        count_68[i] = 0;
    }
    return 1;
}

// 0x49B5E0 — refresh the low byte of every tile word from the map terrain's
// obstruction class (0x653360 table).
MATCH_FUNC(0x49B5E0)
char C_cluster_49B030::Terrain_49B5E0()
{
    TObMap* map = world_4->map_34;
    for (int y = 0; y < height_C; y++) {
        TObTile* t = map->rows_8E8C[y];
        int* row = rows_1C[y];
        for (int x = 0; x < width_8; x++)
            row[x] = (row[x] & 0xFFFFFF00) | g_653360[t[x].terrain_05];
    }
    return 1;
}

// 0x49BBB0 — remove a unit's obstruction: class 1/2 clear its footprint tiles,
// class >= 2 unlink its quadtree node (logging when enabled).
MATCH_FUNC(0x49BBB0)
char C_cluster_49B030::Remove_49BBB0(TObUnit* u)
{
    int cls = u->type_8->obClass_A1;
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x6534e8));   // "ROO "
    if (cls <= 0)
        return 0;
    if (cls <= 2) {
        TObType* t = u->type_8;
        int y1 = (int)(t->ry_38 + u->y_3C) - 1;
        int x1 = (int)(t->rx_34 + u->x_38) - 1;
        int y0 = (int)(u->y_3C - t->ry_38);
        int x0 = (int)(u->x_38 - t->rx_34);
        Clear_49C140(x0, y0, x1, y1, u);
        if (cls == 1)
            return 1;
    }
    TObNode* node = u->node_50;
    if (node == 0)
        return 0;
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x6534c4), node->id_18, u->id_4, cls,
                           g_6645c4->field_41c->world_time_10);
    Unlink_49C210(node);
    u->node_50 = 0;
    return 1;
}

// 0x49C0B0 — stamp (kind & 0x3F | owner << 8 | 0x40) << 8 (+0x8000 for kind
// 5) over the tile rect, keeping each low byte; notify the callback.
MATCH_FUNC(0x49C0B0)
char C_cluster_49B030::Fill_49C0B0(int x0, int y0, int x1, int y1, int kind, int owner, int a7)
{
    int v = ((kind & 0x3F) | (owner << 8) | 0x40) << 8;
    if (kind == 5)
        v |= 0x8000;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            rows_1C[y][x] = (rows_1C[y][x] & 0xFF) | v;
    if (cb_1F0)
        cb_1F0(cbCtx_1F4, x0, y0, x1, y1);
    return 1;
}

// 0x49C140 — clear the high bytes of every tile word in the rect; notify.
MATCH_FUNC(0x49C140)
char C_cluster_49B030::Clear_49C140(int x0, int y0, int x1, int y1, TObUnit* u)
{
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            rows_1C[y][x] &= 0xFF;
    if (cb_1F0)
        cb_1F0(cbCtx_1F4, x0, y0, x1, y1);
    return 1;
}

// 0x49C210 — unlink a node from its cell (swap-with-last), drop the 0xED
// count, and return it to the pool.
MATCH_FUNC(0x49C210)
void C_cluster_49B030::Unlink_49C210(TObNode* p)
{
    if (p == 0)
        return;
    int cell = p->cell_10;
    int idx = p->idx_14;
    TObCell* c = &cells_90[cell];
    if (idx + 1 < c->count_4) {
        c->items_0[idx] = c->items_0[c->count_4 - 1];
        c->items_0[idx]->idx_14 = idx;
    }
    c->count_4--;
    if (p->kind_07 == 0xED)
        field_24--;
    pool_1C4->Insert_49F480((S49F480Node*)p);
}

// 0x49C270 — set the id skip list (enabled only with a list and count > 0).
MATCH_FUNC(0x49C270)
void C_cluster_49B030::SetSkip_49C270(unsigned char on, int* skip, int count)
{
    if (skip == 0)
        on = 0;
    if (count <= 0)
        on = 0;
    useSkip_1D0 = on;
    if (on) {
        skip_1D8 = skip;
        skipCount_1D4 = count;
    } else {
        skip_1D8 = 0;
        skipCount_1D4 = 0;
    }
}

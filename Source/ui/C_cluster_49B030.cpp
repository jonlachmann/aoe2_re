// C_cluster_49B030 / C_cluster_49C1D0 — the obstruction manager ("ob manager",
// log c:\aoeobmanager.txt gated on the LOGOBMANAGER command-line switch): a
// per-tile occupancy word grid (+0x18/+0x1C) plus a hierarchical cell quadtree
// (+0x8C..+0x1B8) of 12-byte cells. Same object as the local S49D460 view
// below (the 0x49C760/0x49CF60/0x49D460/0x49D7E0 pick/collect methods, still
// on that view). Ctor 0x49AFB0, dtor 0x49B030.
#include "Function.hpp"
#include "C_cluster_49B030.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"            // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"    // game world (world_time_10)
#include "C_cluster_49F3A0.hpp"          // authoritative TObPool / TObPoolNode
#include "C_cluster_494560.hpp"          // TPtList_4A6E60 arrays at +0xC0/+0xC4
#include "ui/Obs_496480.hpp"             // authoritative obstacle-polygon class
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

// Node pool: authoritative TObPool / TObPoolNode live in ui/C_cluster_49F3A0.hpp
// and its .cpp (ctor 0x49F250, dtor 0x49F2A0, alloc 0x49F410, free 0x49F480).

// 0xD8-byte helper owned at +0x1B8 (ctor 0x494320(owner), dtor 0x494390).
// 0x494570 clears the obstacle-pointer array and scratch allocations; the
// +0xC0/+0xC4 arrays are TPtList_4A6E60 objects deleted via 0x5FCEE8 (0x34).
// 0x34-byte TPtList array element wrapper: the real destructor lets the
// compiler emit the 0x5FCEE8 delete[] iterator call seen in 0x494570.
class TPtListC0 : public TPtList_4A6E60 { public: ~TPtListC0(); };
class TObHelper {
public:
    TObHelper(void* owner);               // 0x494320
    void Dtor_494390();
    void M_494570();
    void M_494680();
    void* owner_00;                       // +0x00
    void* field_04;                       // +0x04
    int count_08;                         // +0x08
    Obs_496480** array_0c;                // +0x0C
    char pad_10[0x88 - 0x10];
    unsigned char byte_88;                // +0x88
    char pad_89[0x8c - 0x89];
    int field_8c;                         // +0x8C
    int field_90;                         // +0x90
    void* field_94;                       // +0x94
    void* field_98;                       // +0x98
    char pad_9c[0xa4 - 0x9c];
    void* field_a4;                       // +0xA4
    void* field_a8;                       // +0xA8
    void* field_ac;                       // +0xAC
    char pad_b0[0xc0 - 0xb0];
    TPtListC0* array_c0;                  // +0xC0
    TPtListC0* array_c4;                  // +0xC4
    char pad_c8[0xd8 - 0xc8];
};
#ifdef MATCHED_NATIVE
// Under VC6 the dtor must stay undefined in this TU: a local definition made
// the 0x494570 delete[] iterator push a null dtor.
TPtListC0::~TPtListC0() { M_4A6ED0(); }
#endif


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

struct TObUnit;
struct TObNode {                          // pooled obstruction node
    int shape_0;                          // +0x00 2 = box, 3 = ...
    unsigned char cls_4;                  // +0x04 obstruction class
    unsigned char f5;                     // +0x05
    unsigned char f6;                     // +0x06
    unsigned char kind_07;                // +0x07
    TObUnit* unit_8;                      // +0x08
    TObNode* next_C;                      // +0x0C marked-tile list
    int cell_10;                          // +0x10 cell index
    int idx_14;                           // +0x14 slot in the cell
    int id_18;                            // +0x18
    unsigned char c1C;                    // +0x1C index into v_20: min y
    unsigned char c1D;                    // +0x1D max y
    unsigned char c1E;                    // +0x1E max x
    unsigned char c1F;                    // +0x1F min x
    union {
        struct {
            float x0_20;                  // +0x20
            float y0_24;                  // +0x24
            float x1_28;                  // +0x28
            float y1_2C;                  // +0x2C
        };
        float v_20[4];
    };
    float fx0_30;                         // +0x30 footprint
    float fy0_34;                         // +0x34
    float fx1_38;                         // +0x38
    float fy1_3C;                         // +0x3C
};
struct TObCell {                          // 12 bytes
    TObNode** items_0;
    int count_4;
    int cap_8;
};



// The unit's filter hook (vtable slot +0x2E0), seen through a slot-only view.
#define OB_V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class TObFilterVt {
public:
    OB_V4(0) OB_V4(1) OB_V4(2) OB_V4(3) OB_V4(4) OB_V4(5) OB_V4(6) OB_V4(7) OB_V4(8) OB_V4(9)
    OB_V4(10) OB_V4(11) OB_V4(12) OB_V4(13) OB_V4(14) OB_V4(15) OB_V4(16) OB_V4(17) OB_V4(18) OB_V4(19)
    OB_V4(20) OB_V4(21) OB_V4(22) OB_V4(23) OB_V4(24) OB_V4(25) OB_V4(26) OB_V4(27) OB_V4(28) OB_V4(29)
    OB_V4(30) OB_V4(31) OB_V4(32) OB_V4(33) OB_V4(34) OB_V4(35) OB_V4(36) OB_V4(37) OB_V4(38) OB_V4(39)
    OB_V4(40) OB_V4(41) OB_V4(42) OB_V4(43) OB_V4(44) OB_V4(45)
    virtual int Filter_2E0(int filter);   // +0x2E0
};
#undef OB_V4

struct TObPoint {
    float x, y;
};
struct TObHit {                           // 16 bytes
    TObNode* node_0;
    int id_4;
    TObPoint pt_8;
};

struct TObType {
    char pad_00[0x34];
    float rx_34;                          // +0x34
    float ry_38;                          // +0x38
    char pad_3C[0xA1 - 0x3C];
    unsigned char obClass_A1;             // +0xA1
    unsigned char obKind_A2;              // +0xA2
};
struct TObOwner {                         // unit's player
    char pad_00[0x9C];
    int id_9C;                            // +0x9C
};
struct TObUnit {
    char pad_00[4];
    int id_4;                             // +0x04
    TObType* type_8;                      // +0x08
    TObOwner* owner_C;                    // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                           // +0x38
    float y_3C;                           // +0x3C
    char pad_40[0x50 - 0x40];
    TObNode* node_50;                     // +0x50
    TObNode* node_54;                     // +0x54 second node chain (0x49C1D0)
};



#ifndef MATCHED_NATIVE
// 0x494320 / 0x494390 / 0x494400 — the 0xD8-byte path-finder helper
// (TObHelper, = Path_496480_Sys) constructor, destructor and reset. The
// members with ctors/dtors are spelled out so VC6 emits the same EH states:
// the two 0xC-byte S497D80 records at +0x64 (vector iterators 0x5FCE66 /
// 0x5FCEE8) and the inline 0xC-byte node vector at +0x7C. One view class per
// ctor/dtor (suffix naming), sharing TOBHELPER_FIELDS. The reset clears the
// counters, ignore list, hit list and bounds (-1 at +0xB0..+0xBC), the two
// open-list sentinel links, sets the iteration cap through the folded
// +0x10 setter 0x43A0A0 and allocates the two TPtList[4] arrays at
// +0xC0/+0xC4 (default-ctor closure 0x494560, dtor 0x4A6ED0).
class TObRec64 {                  // S497D80: ctor 0x497D80, dtor 0x497D90
public:
    TObRec64();
    ~TObRec64();
    void* p_00;
    int f_04;
    int f_08;
};
class TObVecP7C {                 // inline-constructed 0xC-byte vector at +0x7C
public:
    void* p_00;
    int f_04;
    int f_08;
    TObVecP7C() : p_00(0), f_04(0), f_08(0) {}
    ~TObVecP7C() { if (p_00) sub_5F90B0(p_00); }
};
class TPtListArrC0 : public TPtList_4A6E60 {
public:
    TPtListArrC0(int a1 = -1) : TPtList_4A6E60(a1) {}
    ~TPtListArrC0();
};
#define TOBHELPER_FIELDS \
    void* owner_00; \
    int f_04; \
    int f_08; \
    int f_0c; \
    int f_10; \
    int f_14, f_18; \
    int f_1c, f_20, f_24; \
    char pad_28[0x44 - 0x28]; \
    int f_44, f_48, f_4c; \
    char pad_50[0x64 - 0x50]; \
    TObRec64 closed_64[2]; \
    TObVecP7C pool_7c; \
    unsigned char f_88; \
    char pad_89[3]; \
    int f_8c, f_90, f_94, f_98, f_9c, f_a0, f_a4, f_a8, f_ac; \
    int f_b0, f_b4, f_b8, f_bc; \
    TPtListArrC0* c0; \
    TPtListArrC0* c4; \
    int f_c8, f_cc, f_d0, f_d4;
class TObHelperData {
public:
    TOBHELPER_FIELDS
    void Init_494400();
    void SetInt_43A0A0(int v);
};
class TObHelper_494320 {
public:
    TOBHELPER_FIELDS
    TObHelper_494320(void* owner);
    void Init_494400();
};
class TObHelper_494390 {
public:
    TOBHELPER_FIELDS
    ~TObHelper_494390();
    void Init_494400();
    void M_494570();
};
MATCH_FUNC(0x494320)
TObHelper_494320::TObHelper_494320(void* owner)
{
    Init_494400();
    owner_00 = owner;
}

MATCH_FUNC(0x494390)
TObHelper_494390::~TObHelper_494390()
{
    M_494570();
    Init_494400();
}

MATCH_FUNC(0x494400)
void TObHelperData::Init_494400()
{
    f_04 = 0;
    f_08 = 0;
    f_0c = 0;
    f_a4 = 0;
    f_a8 = 0;
    f_ac = 0;
    f_9c = 0;
    f_a0 = 0;
    f_98 = 0;
    f_88 = 0;
    f_8c = 0;
    f_90 = 0;
    f_94 = 0;
    f_b0 = -1;
    f_b4 = -1;
    f_b8 = -1;
    f_bc = -1;
    f_cc = 0;
    f_c8 = 0;
    f_d4 = 0;
    f_d0 = 0;
    f_1c = 0;
    f_24 = 0;
    f_20 = 0;
    f_44 = 0;
    f_4c = 0;
    f_48 = 0;
    SetInt_43A0A0(0x40);
    c0 = new TPtListArrC0[4];
    c4 = new TPtListArrC0[4];
}
#endif

// 0x49AFB0 — constructor: filter -2, clear the scratch buffer pointers, reset,
// and open c:\aoeobmanager.txt when LOGOBMANAGER is on the command line.
// 0x494570 — release the obstacle polygons and scratch buffers: free every
// +0x0C obstacle, the pointer array, +0xAC/+0x98, delete[] the two TPtList
// arrays (zeroed inside their guards), free +0x94 and clear the ignore list
// inside its guard, then reset through 0x494680. Matched once the zeroing
// stores moved inside the guards and ~TPtListC0 stayed undefined in the TU.
MATCH_FUNC(0x494570)
void TObHelper::M_494570()
{
    int i = 0;
    while (i < count_08) {
        Obs_496480* p = array_0c[i];
        if (p) {
            p->Dtor_492A30();
            sub_5F90B0(p);
        }
        i++;
    }
    field_04 = 0;
    count_08 = 0;
    if (array_0c)
        sub_5F90B0(array_0c);
    array_0c = 0;
    if (field_ac)
        sub_5F90B0(field_ac);
    if (field_98)
        sub_5F90B0(field_98);
    if (array_c0) {
        delete[] array_c0;
        array_c0 = 0;
    }
    if (array_c4) {
        delete[] array_c4;
        array_c4 = 0;
    }
    if (field_94) {
        sub_5F90B0(field_94);
        field_94 = 0;
        byte_88 = 0;
        field_8c = 0;
        field_90 = 0;
    }
    M_494680();
}

// NOTE: 0x494680 is already matched as Path_496480_Sys::Clear_494680 in
// ui/Path_496480.cpp; this 0xD8 helper view is the same object layout, so no
// duplicate body/marker is defined here. It is called from M_494570 below.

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
    SetHits_49C2C0(0, 0, 0);
    Set_49C2F0(0, 0);
    for (int i = 0; i < 8; i++) {
        if (bufA_28[i] == 0)
            bufA_28[i] = sub_5F8F60(0x4000);
        if (bufB_48[i] == 0)
            bufB_48[i] = sub_5F8F60(0x1000);
        count_68[i] = 0;
    }
    marked_1F8 = 0;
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
// W5-05: while loop, (cells+i)->/(i+cells)->, int and char* casts, a cached
// base for the store only: same 2 lines; an inline free helper: 59.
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

// 0x49B660 — add/refresh a unit's obstruction: class 1/2 stamp its footprint
// tiles; class >= 2 (re)files its node in the quadtree cell of its footprint
// and records the shape (2 solid square, 3 square, 5 circle).
MATCH_FUNC(0x49B660)
char C_cluster_49B030::Add_49B660(TObUnit* u)
{
    TObType* t = u->type_8;
    TObNode* n = u->node_50;
    int cls = t->obClass_A1;
    int kind = t->obKind_A2;
    if (cls <= 0)
        return 0;
    if (kind <= 0)
        return 0;
    if (cls <= 2) {
        Fill_49C0B0((int)(u->x_38 - t->rx_34), (int)(u->y_3C - t->ry_38),
                    (int)(u->x_38 + t->rx_34) - 1, (int)(t->ry_38 + u->y_3C) - 1,
                    kind, u->owner_C->id_9C, u);
        if (cls == 1)
            return 1;
    }
    int oldCell;
    int oldIdx;
    if (n == 0) {
        n = (TObNode*)pool_1C4->Alloc_49F410();
        u->node_50 = n;
        oldCell = -1;
        n->f6 = 1;
        n->unit_8 = u;
        n->f5 = 0;
        n->kind_07 = 0;
        n->next_C = 0;
        oldIdx = -1;
        n->id_18 = u->id_4;
        n->cls_4 = 0;
    } else {
        oldCell = n->cell_10;
        oldIdx = n->idx_14;
    }
    t = u->type_8;
    float fx0 = u->x_38 - t->rx_34;
    float fx1 = u->x_38 + t->rx_34;
    float fy0 = u->y_3C - t->ry_38;
    float fy1 = t->ry_38 + u->y_3C;
    int x0 = (int)fx0;
    int y0 = (int)fy0;
    int x1 = (int)(fx1 - 0.000001f);
    int y1 = (int)(fy1 - 0.000001f);
    int cell = CellOf4(x0, y0, x1, y1);
    int idx;
    if (cell != oldCell) {
        if (oldCell >= 0) {
            TObCell* o = &cells_90[oldCell];
            if (oldIdx + 1 < o->count_4) {
                o->items_0[oldIdx] = o->items_0[o->count_4 - 1];
                o->items_0[oldIdx]->idx_14 = oldIdx;
            }
            o->count_4--;
        }
        TObCell* c = &cells_90[cell];
        if (c->count_4 >= c->cap_8) {
            c->cap_8 += 16;
            TObNode** p = (TObNode**)sub_5F8F60(c->cap_8 * 4);
            if (c->items_0) {
                if (c->count_4 > 0)
                    memcpy(p, c->items_0, c->count_4 * 4);
                sub_5F90B0(c->items_0);
            }
            c->items_0 = p;
        }
        idx = c->count_4++;
        c->items_0[idx] = n;
    } else {
        idx = oldIdx;
    }
    if (n->cls_4 != cls) {
        if (cls == 2 || cls == 3) {
            n->c1C = 0;
            n->c1D = 1;
            n->c1E = 2;
            n->c1F = 3;
        } else if (cls == 5) {
            n->c1C = 4;
            n->c1D = 5;
            n->c1E = 6;
            n->c1F = 7;
        }
    }
    n->cls_4 = cls;
    n->cell_10 = cell;
    n->idx_14 = idx;
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x653494), n->id_18, u->id_4, cls, cell, idx,
                           g_6645c4->field_41c->world_time_10);
    switch (cls) {
    case 5:
        n->shape_0 = 2;
        n->x0_20 = u->x_38;
        n->y0_24 = u->y_3C;
        n->x1_28 = u->type_8->rx_34;
        n->y1_2C = n->x1_28 * n->x1_28;
        if (g_66E840 && log_1C0)
            sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x653454), (double)n->x0_20, (double)n->y0_24,
                               (double)n->x1_28, (double)n->y1_2C, (double)u->x_38, (double)u->y_3C);
        n->fx0_30 = fx0;
        n->fy0_34 = fy0;
        n->fx1_38 = fx1;
        n->fy1_3C = fy1;
        if (g_66E840 && log_1C0)
            sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x65342c), (double)fx0, (double)fy0,
                               (double)fx1, (double)fy1);
        return 1;
    case 3:
        n->x0_20 = fx0;
        n->shape_0 = 2;
        n->y0_24 = fy0;
        n->x1_28 = fx1;
        n->y1_2C = fy1;
        if (g_66E840 && log_1C0)
            sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x6533ec), (double)fx0, (double)fy0,
                               (double)fx1, (double)fy1, (double)u->x_38, (double)u->y_3C);
        return 1;
    case 2:
        n->x0_20 = fx0;
        n->shape_0 = 3;
        n->y0_24 = fy0;
        n->x1_28 = fx1;
        n->y1_2C = fy1;
        if (g_66E840 && log_1C0)
            sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x6533a4), (double)fx0, (double)fy0,
                               (double)fx1, (double)fy1, (double)u->x_38, (double)u->y_3C);
        return 1;
    default:
        return 0;
    }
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

// 0x49BCA0 — stdcall: or the high flag bits into the +0x06 byte of the
// object's +0x50 obstruction node (low nibble kept); returns the node.
MATCH_FUNC(0x49BCA0)
int __stdcall sub_49BCA0(int a1, char a2)
{
    int result = *(int*)(a1 + 80);
    if (result)
        *(unsigned char*)(result + 6) =
            (unsigned char)(a2 | (*(unsigned char*)(result + 6) & 0xF));
    return result;
}

// 0x49BCC0 — drop every marked tile node: toggle its tile's 0x80 bit back,
// unlink it from its cell and free it.
MATCH_FUNC(0x49BCC0)
void C_cluster_49B030::ClearMarks_49BCC0()
{
    TObNode* p = marked_1F8;
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x653500));
    while (p) {
        unsigned int id = p->id_18;
        rows_1C[id & 0xFF][(id >> 8) & 0xFF] ^= 0x80;
        TObNode* next = p->next_C;
        if (g_66E840 && log_1C0)
            sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x6534f0), p->id_18);
        Unlink_49C210(p);
        field_20--;
        p = next;
    }
    marked_1F8 = 0;
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x652d84));
}

// 0x49BD80 — mark one tile: toggle its 0x80 bit and add a 1x1 box node to
// the quadtree and the marked list.
MATCH_FUNC(0x49BD80)
void C_cluster_49B030::Mark_49BD80(int x, int y)
{
    if (g_66E840 && log_1C0)
        sub_5FD58E_fprintf(log_1C0, (const char*)ADDR(0x653508), x, y);
    rows_1C[y][x] ^= 0x80;
    TObNode* n = (TObNode*)pool_1C4->Alloc_49F410();
    field_20++;
    n->f6 = 1;
    n->unit_8 = 0;
    n->f5 = 0;
    float fx = (float)x;
    n->kind_07 = 0;
    n->next_C = marked_1F8;
    n->x0_20 = fx;
    float fy = (float)y;
    n->y0_24 = fy;
    n->c1C = 0;
    n->id_18 = ((x | 0xFFFC0000) << 8) | y;
    n->cls_4 = 3;
    n->c1D = 1;
    n->c1E = 2;
    n->x1_28 = fx + 1.0f;
    n->c1F = 3;
    n->shape_0 = 2;
    n->y1_2C = fy + 1.0f;
    TObRect r;
    r.x0 = x;
    r.y0 = y;
    r.x1 = x;
    r.y1 = y;
    int cell = CellOf(r);
    TObCell* c = &cells_90[cell];
    if (c->count_4 >= c->cap_8) {
        c->cap_8 += 16;
        TObNode** p = (TObNode**)sub_5F8F60(c->cap_8 * 4);
        if (c->items_0) {
            if (c->count_4 > 0)
                memcpy(p, c->items_0, c->count_4 * 4);
            sub_5F90B0(c->items_0);
        }
        c->items_0 = p;
    }
    int idx = c->count_4++;
    c->items_0[idx] = n;
    n->cell_10 = cell;
    n->idx_14 = idx;
    marked_1F8 = n;
}

// 0x49BF00 — mark every tile of the (margin-grown) rect whose word has none
// of the mask bits (mask & 0x7F | 0x80).
MATCH_FUNC(0x49BF00)
char C_cluster_49B030::MarkRect_49BF00(float x0, float y0, float x1, float y1, int mask)
{
    mask = (mask & 0x7F) | 0x80;
    float minx = x0 < x1 ? x0 : x1;
    float miny = y0 < y1 ? y0 : y1;
    float maxx = x0 > x1 ? x0 : x1;
    float maxy = y0 > y1 ? y0 : y1;
    if (useMargin_1EA) {
        minx -= margin_1EC;
        miny -= margin_1EC;
        maxx += margin_1EC;
        maxy += margin_1EC;
    }
    int ix0 = (int)minx;
    if (ix0 < 0)
        ix0 = 0;
    int ix1 = (int)maxx;
    if (ix1 >= width_8)
        ix1 = width_8 - 1;
    int iy0 = (int)miny;
    if (iy0 < 0)
        iy0 = 0;
    int iy1 = (int)maxy;
    if (iy1 >= height_C)
        iy1 = height_C - 1;
    for (int y = iy0; y <= iy1; y++)
        for (int x = ix0; x <= ix1; x++)
            if (!(rows_1C[y][x] & mask))
                Mark_49BD80(x, y);
    return 1;
}

// 0x49C070 — OR together the obstruction classes of every terrain whose
// weight is positive.
MATCH_FUNC(0x49C070)
int C_cluster_49B030::Mask_49C070(float* w)
{
    int mask = 0;
    for (int i = 0; i < 32; i++)
        if (w[i] > 0.0f)
            mask |= g_653360[i];
    return mask;
}

// 0x49C0B0 — stamp (kind & 0x3F | owner << 8 | 0x40) << 8 (+0x8000 for kind
// 5) over the tile rect, keeping each low byte; notify the callback.
MATCH_FUNC(0x49C0B0)
char C_cluster_49B030::Fill_49C0B0(int x0, int y0, int x1, int y1, int kind, int owner, TObUnit* u)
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

// 0x49C1B0 — store the obstruction callback pointer and its context.
MATCH_FUNC(0x49C1B0)
void C_cluster_49B030::Set_49C1B0(void* cb, void* ctx)
{
    cb_1F0 = (TObCallback)cb;
    cbCtx_1F4 = (int)ctx;
}

// 0x49C1D0 — unlink every node of the unit's +0x54 chain.
MATCH_FUNC(0x49C1D0)
char C_cluster_49B030::UnlinkAll_49C1D0(TObUnit* u)
{
    TObNode* p = u->node_54;
    if (p) {
        do {
            TObNode* next = p->next_C;
            Unlink_49C210(p);
            p = next;
        } while (p);
        u->node_54 = p;
        return 1;
    }
    u->node_54 = 0;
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
    pool_1C4->Insert_49F480((TObPoolNode*)p);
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

// 0x49C2C0 — store the hit-list pointer, its count slot and its capacity.
MATCH_FUNC(0x49C2C0)
void C_cluster_49B030::SetHits_49C2C0(TObHit* hits, int* count, int max)
{
    hits_1DC = hits;
    hitCount_1E0 = count;
    hitMax_1E4 = max;
}

// 0x49C2F0 — store the margin flag byte and the margin value.
MATCH_FUNC(0x49C2F0)
void C_cluster_49B030::Set_49C2F0(unsigned char a, float b)
{
    useMargin_1EA = a;
    margin_1EC = b;
}

// 0x49C310 — any-hit query (sibling of S49D460::Scan_49CF60):
// set the global pick rect, report blocked (1) when the margin-grown rect
// leaves the map, else walk the containing cell up the levels and then
// every overlapping cell of the finer levels; 1 at the first hit.
MATCH_FUNC(0x49C310)
char C_cluster_49B030::Blocked_49C310(float x0, float y0, float x1, float y1, unsigned int flags, int filter, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    filter_1FC = filter;
    flag_1E8 = ((flags & 0x10) && hits_1DC != 0 && hitMax_1E4 > 0) ? 1 : 0;
    unsigned char point = (flags >> 5) & 1;
    useIds_1E9 = (flags >> 6) & 1;
    if (flag_1E8)
        *hitCount_1E0 = 0;
    g_66E830 = x0;
    g_66E834 = y0;
    if (point) {
        g_66E838 = x0;
        g_66E83C = y0;
        g_66E824 = x0;
        g_66E820 = x0;
        g_66E82C = y0;
        g_66E828 = y0;
    } else {
        g_66E838 = x1;
        g_66E83C = y1;
        g_66E824 = (x0 < x1) ? x0 : x1;
        g_66E820 = (x0 > x1) ? x0 : x1;
        g_66E82C = (y0 < y1) ? y0 : y1;
        g_66E828 = (y0 > y1) ? y0 : y1;
    }
    float lx, ly, hx, hy;
    if (useMargin_1EA) {
        lx = g_66E824 - margin_1EC;
        ly = g_66E82C - margin_1EC;
        hx = g_66E820 + margin_1EC;
        hy = g_66E828 + margin_1EC;
    } else {
        lx = g_66E824;
        ly = g_66E82C;
        hx = g_66E820;
        hy = g_66E828;
    }
    int ix0 = (int)lx;
    int iy0 = (int)ly;
    int ix1 = (int)hx;
    int iy1 = (int)hy;
    if (lx < 0.0f || ly < 0.0f || (float)width_8 < hx || (float)height_C < hy)
        return 1;
    if (ix0 < 0)
        ix0 = 0;
    if (iy0 < 0)
        iy0 = 0;
    if (ix1 > width_8)
        ix1 = width_8;
    if (iy1 > height_C)
        iy1 = height_C;
    int* ly_ = &levelOf_98[(iy1 ^ iy0) >> 3];
    int* lx_ = &levelOf_98[(ix1 ^ ix0) >> 3];
    int lv = ObMin(*lx_, *ly_);
    int sx = ix0 >> levels_118[lv].shift_4;
    int sy = iy0 >> levels_118[lv].shift_4;
    for (; lv >= 0; lv--) {
        int cell = (sy << levels_118[lv].idx_0) + sx + levels_118[lv].base_C;
        if (cells_90[cell].count_4 != 0) {
            char hit;
            if (!point)
                hit = Any_49C760(cell, flags, ids, nids);
            else
                hit = AnyPoint_49C960(cell, flags, ids, nids);
            if (hit)
                return 1;
        }
        sx >>= 1;
        sy >>= 1;
    }
    if (*lx_ < *ly_)
        lv = *lx_;
    else
        lv = *ly_;
    for (lv++; lv < levelCount_8C; lv++) {
        TObLevel* l = &levels_118[lv];
        int x0s = ix0 >> l->shift_4;
        int x1s = ix1 >> l->shift_4;
        int y1s = iy1 >> l->shift_4;
        for (int y = iy0 >> l->shift_4; y <= y1s; y++) {
            for (int x = x0s; x <= x1s; x++) {
                int cell = (y << l->idx_0) + x + l->base_C;
                if (cells_90[cell].count_4 != 0) {
                    char hit;
                    if (!point)
                        hit = Any_49C760(cell, flags, ids, nids);
                    else
                        hit = AnyPoint_49C960(cell, flags, ids, nids);
                    if (hit)
                        return 1;
                }
            }
        }
    }
    return 0;
#else
    (void)x0; (void)y0; (void)x1; (void)y1; (void)flags; (void)filter; (void)ids; (void)nids;
    return 0;
#endif
}

class S49D460Owner {
public:
    int vt_0;
};

struct S49D460Item {
    int type_00;                  // +0x00
    unsigned char kind_04;        // +0x04
    unsigned char b_05;           // +0x05
    unsigned char flags_06;       // +0x06
    unsigned char b_07;           // +0x07
    S49D460Owner* owner_08;       // +0x08
    int field_0C;                 // +0x0C
    char pad_10[0x18 - 0x10];
    int id_18;                    // +0x18
    unsigned char ix_1C;          // +0x1C
    unsigned char ix_1D;          // +0x1D
    unsigned char ix_1E;          // +0x1E
    unsigned char ix_1F;          // +0x1F
    float v_20[4];                // +0x20
    float box_30[4];              // +0x30 bounding box x0, y0, x1, y1
};

struct S49D460Cell {              // 12 bytes
    S49D460Item** items_0;
    int count_4;
    int pad_8;
};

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

struct S49D460Level {             // 20 bytes, array at S49D460+0x114
    int pad_0;
    int rowShift_4;               // +0x04
    int shift_8;                  // +0x08
    int pad_C;
    int base_10;                  // +0x10 first cell index of this level
};

class S49D460 {
public:
    char pad_00[0x8];
    int width_8;                  // +0x08
    int height_C;                 // +0x0C
    float fwidth_10;              // +0x10
    float fheight_14;             // +0x14
    char pad_18[0x8C - 0x18];
    int levelCount_8C;            // +0x8C
    S49D460Cell* cells_90;        // +0x90
    char pad_94[0x98 - 0x94];
    int levelOf_98[0x1F];         // +0x98 level for (a ^ b) >> 3
    S49D460Level levels_114[7];   // +0x114
    char pad_1A0[0x1D0 - 0x1A0];
    unsigned char useSkip_1D0;    // +0x1D0
    char pad_1D1[3];
    int skipCount_1D4;            // +0x1D4
    int* skip_1D8;                // +0x1D8
    int field_1DC;                // +0x1DC
    int* field_1E0;               // +0x1E0
    int field_1E4;                // +0x1E4
    unsigned char flag_1E8;       // +0x1E8
    unsigned char useIds_1E9;     // +0x1E9
    unsigned char useMargin_1EA;  // +0x1EA
    char pad_1EB;
    float margin_1EC;             // +0x1EC
    char pad_1F0[0x1FC - 0x1F0];
    int filter_1FC;               // +0x1FC
    S49D460Item* spare_200[4];    // +0x200 map-edge items (Edge_49CB40)
    char M_49DB10(S49D460Item* it);
    char M_49E290(S49D460Item* it);
    char M_49DEC0(S49D460Item* it);
    char M_49E5A0(S49D460Item* it);
    void Edge_49CB40(float x0, float y0, float x1, float y1, int* n, S49D460Item** out, int max);
    char Any_49C760(int row, int a2, int* ids, int nids);
    char AnyPoint_49C960(int row, int a2, int* ids, int nids);
    char Scan_49CF60(float x0, float y0, float x1, float y1, unsigned int flags, int* n, S49D460Item** out, int max, int filter, int* ids, int nids);
    char Collect_49E8D0(int row, int a2, int* n, S49D460Item** out, int max, int* ids, int nids);
    char Collect_49D460(int row, int a2, int* n, S49D460Item** out, int max, int* ids, int nids);
    char AddHit_49D770(S49D460Item* it, struct S49D460Pt* p);
    char Hit_49D7E0(float x1, float y1, float x2, float y2, S49D460Item* it);
};

class S49D460Vt {
public:
    // slots +0x000..+0x2DC
    virtual void V000(); virtual void V004(); virtual void V008(); virtual void V00C(); virtual void V010(); virtual void V014();
    virtual void V018(); virtual void V01C(); virtual void V020(); virtual void V024(); virtual void V028(); virtual void V02C();
    virtual void V030(); virtual void V034(); virtual void V038(); virtual void V03C(); virtual void V040(); virtual void V044();
    virtual void V048(); virtual void V04C(); virtual void V050(); virtual void V054(); virtual void V058(); virtual void V05C();
    virtual void V060(); virtual void V064(); virtual void V068(); virtual void V06C(); virtual void V070(); virtual void V074();
    virtual void V078(); virtual void V07C(); virtual void V080(); virtual void V084(); virtual void V088(); virtual void V08C();
    virtual void V090(); virtual void V094(); virtual void V098(); virtual void V09C(); virtual void V0A0(); virtual void V0A4();
    virtual void V0A8(); virtual void V0AC(); virtual void V0B0(); virtual void V0B4(); virtual void V0B8(); virtual void V0BC();
    virtual void V0C0(); virtual void V0C4(); virtual void V0C8(); virtual void V0CC(); virtual void V0D0(); virtual void V0D4();
    virtual void V0D8(); virtual void V0DC(); virtual void V0E0(); virtual void V0E4(); virtual void V0E8(); virtual void V0EC();
    virtual void V0F0(); virtual void V0F4(); virtual void V0F8(); virtual void V0FC(); virtual void V100(); virtual void V104();
    virtual void V108(); virtual void V10C(); virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124(); virtual void V128(); virtual void V12C(); virtual void V130(); virtual void V134();
    virtual void V138(); virtual void V13C(); virtual void V140(); virtual void V144(); virtual void V148(); virtual void V14C();
    virtual void V150(); virtual void V154(); virtual void V158(); virtual void V15C(); virtual void V160(); virtual void V164();
    virtual void V168(); virtual void V16C(); virtual void V170(); virtual void V174(); virtual void V178(); virtual void V17C();
    virtual void V180(); virtual void V184(); virtual void V188(); virtual void V18C(); virtual void V190(); virtual void V194();
    virtual void V198(); virtual void V19C(); virtual void V1A0(); virtual void V1A4(); virtual void V1A8(); virtual void V1AC();
    virtual void V1B0(); virtual void V1B4(); virtual void V1B8(); virtual void V1BC(); virtual void V1C0(); virtual void V1C4();
    virtual void V1C8(); virtual void V1CC(); virtual void V1D0(); virtual void V1D4(); virtual void V1D8(); virtual void V1DC();
    virtual void V1E0(); virtual void V1E4(); virtual void V1E8(); virtual void V1EC(); virtual void V1F0(); virtual void V1F4();
    virtual void V1F8(); virtual void V1FC(); virtual void V200(); virtual void V204(); virtual void V208(); virtual void V20C();
    virtual void V210(); virtual void V214(); virtual void V218(); virtual void V21C(); virtual void V220(); virtual void V224();
    virtual void V228(); virtual void V22C(); virtual void V230(); virtual void V234(); virtual void V238(); virtual void V23C();
    virtual void V240(); virtual void V244(); virtual void V248(); virtual void V24C(); virtual void V250(); virtual void V254();
    virtual void V258(); virtual void V25C(); virtual void V260(); virtual void V264(); virtual void V268(); virtual void V26C();
    virtual void V270(); virtual void V274(); virtual void V278(); virtual void V27C(); virtual void V280(); virtual void V284();
    virtual void V288(); virtual void V28C(); virtual void V290(); virtual void V294(); virtual void V298(); virtual void V29C();
    virtual void V2A0(); virtual void V2A4(); virtual void V2A8(); virtual void V2AC(); virtual void V2B0(); virtual void V2B4();
    virtual void V2B8(); virtual void V2BC(); virtual void V2C0(); virtual void V2C4(); virtual void V2C8(); virtual void V2CC();
    virtual void V2D0(); virtual void V2D4(); virtual void V2D8(); virtual void V2DC();
    virtual int Vt_2E0(int a);
};

// 0x49C760 — any-hit sibling of Collect_49D460: returns 1 at the first
// selectable item of grid row `row` that overlaps the global pick rect.
MATCH_FUNC(0x49C760)
char S49D460::Any_49C760(int row, int a2, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    S49D460Cell* cell = &this->cells_90[row];
    for (int i = 0; i < cell->count_4; i++) {
        S49D460Item* it = cell->items_0[i];
        if (!(it->flags_06 & 1))
            continue;
        if (this->useIds_1E9 && (it->flags_06 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        g_66E810 = it->v_20[it->ix_1E];
        g_66E814 = it->v_20[it->ix_1C];
        g_66E818 = it->v_20[it->ix_1F];
        g_66E81C = it->v_20[it->ix_1D];
        if (this->useMargin_1EA) {
            g_66E810 += this->margin_1EC;
            g_66E814 -= this->margin_1EC;
            g_66E818 += this->margin_1EC;
            g_66E81C -= this->margin_1EC;
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (this->useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < this->skipCount_1D4; k++)
                if (this->skip_1D8[k] == id)
                    break;
            if (k < this->skipCount_1D4)
                continue;
        }
        if (this->filter_1FC != -2 && it->owner_08 != 0 &&
            ((S49D460Vt*)it->owner_08)->Vt_2E0(this->filter_1FC))
            continue;
        char ok;
        unsigned char kind = it->kind_04;
        if (kind == 2 || kind == 3)
            ok = this->M_49DEC0(it);
        else if (kind == 5)
            ok = this->M_49E5A0(it);
        else
            continue;
        if (ok)
            return 1;
    }
    return 0;
#else
    (void)row; (void)a2; (void)ids; (void)nids;
    return 0;
#endif
}

// 0x49C960 — point-query sibling of Any_49C760: 1 at the first selectable
// item of grid row `row` whose (margin-grown) box contains the global pick
// point; no shape test.
MATCH_FUNC(0x49C960)
char S49D460::AnyPoint_49C960(int row, int a2, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    S49D460Cell* cell = &this->cells_90[row];
    for (int i = 0; i < cell->count_4; i++) {
        S49D460Item* it = cell->items_0[i];
        if (!(it->flags_06 & 1))
            continue;
        if (this->useIds_1E9 && (it->flags_06 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        if (this->useMargin_1EA) {
            g_66E810 = it->v_20[it->ix_1E] + this->margin_1EC;
            g_66E814 = it->v_20[it->ix_1C] - this->margin_1EC;
            g_66E818 = it->v_20[it->ix_1F] + this->margin_1EC;
            g_66E81C = it->v_20[it->ix_1D] - this->margin_1EC;
        } else {
            g_66E810 = it->v_20[it->ix_1E];
            g_66E814 = it->v_20[it->ix_1C];
            g_66E818 = it->v_20[it->ix_1F];
            g_66E81C = it->v_20[it->ix_1D];
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (this->useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < this->skipCount_1D4; k++)
                if (this->skip_1D8[k] == id)
                    break;
            if (k < this->skipCount_1D4)
                continue;
        }
        if (this->filter_1FC != -2 && it->owner_08 != 0 &&
            ((S49D460Vt*)it->owner_08)->Vt_2E0(this->filter_1FC))
            continue;
        return 1;
    }
    return 0;
#else
    (void)row; (void)a2; (void)ids; (void)nids;
    return 0;
#endif
}

void __cdecl Intersect_49CEE0(float x1, float y1, float x2, float y2,
                              float x3, float y3, float x4, float y4, float* ox, float* oy);

// 0x49CB40 — map-edge hits for a pick rect that leaves the map: for each
// crossed edge (x0 < 0, y0 < 0, x1 > width, y1 > height) intersect the segment
// with that edge line (0x49CEE0), fill the edge's spare item (+0x200..+0x20C:
// kind 3, 1x1 box at the integer crossing, id (x|0xFFFCFF00)<<8|y) and
// append it to out[*n], stopping once *n reaches max.
MATCH_FUNC(0x49CB40)
void S49D460::Edge_49CB40(float x0, float y0, float x1, float y1, int* n, S49D460Item** out, int max)
{
    float ox, oy;
    int ix, iy;
    if (x0 < 0.0f) {
        Intersect_49CEE0(x0, y0, x1, y1, 0.0f, 0.0f, 0.0f, fheight_14, &ox, &oy);
        ix = (int)ox;
        iy = (int)oy;
        S49D460Item* it = spare_200[0];
        it->v_20[0] = (float)ix;
        it->v_20[1] = (float)iy;
        it->flags_06 = 1;
        it->owner_08 = 0;
        it->b_05 = 0;
        it->b_07 = 0xED;
        it->field_0C = 0;
        it->id_18 = ((ix | 0xFFFCFF00) << 8) | iy;
        it->kind_04 = 3;
        it->ix_1C = 0;
        it->v_20[2] = (float)ix + 1.0f;
        it->ix_1D = 1;
        it->ix_1E = 2;
        it->ix_1F = 3;
        it->type_00 = 2;
        it->v_20[3] = (float)iy + 1.0f;
        out[*n] = it;
        (*n)++;
        if (*n >= max)
            return;
    }
    if (y0 < 0.0f) {
        Intersect_49CEE0(x0, y0, x1, y1, 0.0f, 0.0f, fheight_14, 0.0f, &ox, &oy);
        ix = (int)ox;
        iy = (int)oy;
        S49D460Item* it = spare_200[1];
        it->v_20[0] = (float)ix;
        it->v_20[1] = (float)iy;
        it->flags_06 = 1;
        it->owner_08 = 0;
        it->b_05 = 0;
        it->b_07 = 0xED;
        it->field_0C = 0;
        it->id_18 = ((ix | 0xFFFCFF00) << 8) | iy;
        it->kind_04 = 3;
        it->ix_1C = 0;
        it->v_20[2] = (float)ix + 1.0f;
        it->ix_1D = 1;
        it->ix_1E = 2;
        it->ix_1F = 3;
        it->type_00 = 2;
        it->v_20[3] = (float)iy + 1.0f;
        out[*n] = it;
        (*n)++;
        if (*n >= max)
            return;
    }
    if (x1 > fwidth_10) {
        Intersect_49CEE0(x0, y0, x1, y1, fwidth_10, 0.0f, fwidth_10, fheight_14, &ox, &oy);
        ix = (int)ox;
        iy = (int)oy;
        S49D460Item* it = spare_200[2];
        it->v_20[0] = (float)ix;
        it->v_20[1] = (float)iy;
        it->flags_06 = 1;
        it->owner_08 = 0;
        it->b_05 = 0;
        it->b_07 = 0xED;
        it->field_0C = 0;
        it->id_18 = ((ix | 0xFFFCFF00) << 8) | iy;
        it->kind_04 = 3;
        it->ix_1C = 0;
        it->v_20[2] = (float)ix + 1.0f;
        it->ix_1D = 1;
        it->ix_1E = 2;
        it->ix_1F = 3;
        it->type_00 = 2;
        it->v_20[3] = (float)iy + 1.0f;
        out[*n] = it;
        (*n)++;
        if (*n >= max)
            return;
    }
    if (y1 > fheight_14) {
        Intersect_49CEE0(x0, y0, x1, y1, 0.0f, fheight_14, fwidth_10, fheight_14, &ox, &oy);
        ix = (int)ox;
        iy = (int)oy;
        S49D460Item* it = spare_200[3];
        it->v_20[0] = (float)ix;
        it->v_20[1] = (float)iy;
        it->flags_06 = 1;
        it->owner_08 = 0;
        it->b_05 = 0;
        it->b_07 = 0xED;
        it->field_0C = 0;
        it->id_18 = ((ix | 0xFFFCFF00) << 8) | iy;
        it->kind_04 = 3;
        it->ix_1C = 0;
        it->v_20[2] = (float)ix + 1.0f;
        it->ix_1D = 1;
        it->ix_1E = 2;
        it->ix_1F = 3;
        it->type_00 = 2;
        it->v_20[3] = (float)iy + 1.0f;
        out[*n] = it;
        (*n)++;
    }
}

// 0x49CEE0 — intersection of the line (x1,y1)-(x2,y2) with the line
// (x3,y3)-(x4,y4), written to *ox/*oy (no parallel check).
// t is a double: it stays on the x87 stack through both non-destructive uses
// (fld mem; fmul st(1)) and is popped at the end.
MATCH_FUNC(0x49CEE0)
void __cdecl Intersect_49CEE0(float x1, float y1, float x2, float y2,
                              float x3, float y3, float x4, float y4, float* ox, float* oy)
{
    float dx34 = x4 - x3;
    float dy34 = y4 - y3;
    float dx12 = x2 - x1;
    float dy12 = y2 - y1;
    double t = ((y1 - y3) * dx34 - (x1 - x3) * dy34) / (dx12 * dy34 - dy12 * dx34);
    *ox = (float)(dx12 * t + x1);
    *oy = (float)(dy12 * t + y1);
}

// 0x49CF60 — grid pick: sets the global pick rect (0x66E820..0x66E83C) from
// (x0,y0)-(x1,y1) (flags 0x20 = point query), walks the containing cell up
// the levels, then every overlapping cell of the finer levels, collecting
// hits into out[*n] via Collect_49D460 / Collect_49E8D0.
// WIP: logic complete; register/stack-slot allocation differs (original has a
// 0x10 frame with n/max/nids in edi/ebp/ebx, ours 0xc with iy0 enregistered).
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x49CF60)
char S49D460::Scan_49CF60(float x0, float y0, float x1, float y1, unsigned int flags, int* n, S49D460Item** out, int max, int filter, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    this->filter_1FC = filter;
    this->flag_1E8 = ((flags & 0x10) && this->field_1DC != 0 && this->field_1E4 > 0) ? 1 : 0;
    this->useIds_1E9 = (flags >> 6) & 1;
    *n = 0;
    unsigned char point = (flags >> 5) & 1;
    if (this->flag_1E8)
        *this->field_1E0 = 0;
    g_66E830 = x0;
    g_66E834 = y0;
    if (point) {
        g_66E838 = x0;
        g_66E83C = y0;
        g_66E824 = x0;
        g_66E820 = x0;
        g_66E82C = y0;
        g_66E828 = y0;
    } else {
        g_66E838 = x1;
        g_66E83C = y1;
        g_66E824 = (x0 < x1) ? x0 : x1;
        g_66E820 = (x0 > x1) ? x0 : x1;
        g_66E82C = (y0 < y1) ? y0 : y1;
        g_66E828 = (y0 > y1) ? y0 : y1;
    }
    float lx, ly, hx, hy;
    if (this->useMargin_1EA) {
        lx = g_66E824 - this->margin_1EC;
        ly = g_66E82C - this->margin_1EC;
        hx = g_66E820 + this->margin_1EC;
        hy = g_66E828 + this->margin_1EC;
    } else {
        lx = g_66E824;
        ly = g_66E82C;
        hx = g_66E820;
        hy = g_66E828;
    }
    int ix0 = (int)lx;
    int iy0 = (int)ly;
    int ix1 = (int)hx;
    int iy1 = (int)hy;
    if (lx < 0.0f || ly < 0.0f || (float)this->width_8 < hx || (float)this->height_C < hy) {
        this->Edge_49CB40(lx, ly, hx, hy, n, out, max);
        if (*n >= max)
            return 1;
    }
    if (ix0 < 0)
        ix0 = 0;
    if (iy0 < 0)
        iy0 = 0;
    if (ix1 > this->width_8)
        ix1 = this->width_8;
    if (iy1 > this->height_C)
        iy1 = this->height_C;
    int* ly_ = &this->levelOf_98[(iy1 ^ iy0) >> 3];
    int* lx_ = &this->levelOf_98[(ix1 ^ ix0) >> 3];
    int lv;
    if (*lx_ < *ly_)
        lv = *lx_;
    else
        lv = *ly_;
    int sx = ix0 >> this->levels_114[lv].shift_8;
    int sy = iy0 >> this->levels_114[lv].shift_8;
    for (; lv >= 0; lv--) {
        int cell = (sy << this->levels_114[lv].rowShift_4) + sx + this->levels_114[lv].base_10;
        if (this->cells_90[cell].count_4 != 0) {
            if (!point)
                this->Collect_49D460(cell, iy0, n, out, max, ids, nids);
            else
                this->Collect_49E8D0(cell, iy0, n, out, max, ids, nids);
            if (*n >= max)
                return 1;
        }
        sx >>= 1;
        sy >>= 1;
    }
    if (*lx_ < *ly_)
        lv = *lx_;
    else
        lv = *ly_;
    for (lv++; lv < this->levelCount_8C; lv++) {
        S49D460Level* l = &this->levels_114[lv];
        int x0s = ix0 >> l->shift_8;
        int x1s = ix1 >> l->shift_8;
        int y1s = iy1 >> l->shift_8;
        for (int y = iy0 >> l->shift_8; y <= y1s; y++) {
            for (int x = x0s; x <= x1s; x++) {
                int cell = (y << l->rowShift_4) + l->base_10 + x;
                if (this->cells_90[cell].count_4 != 0) {
                    if (!point)
                        this->Collect_49D460(cell, iy0, n, out, max, ids, nids);
                    else
                        this->Collect_49E8D0(cell, iy0, n, out, max, ids, nids);
                    if (*n >= max)
                        return 1;
                }
            }
        }
    }
    return 0;
#else
    (void)x0; (void)y0; (void)x1; (void)y1; (void)flags; (void)n; (void)out;
    (void)max; (void)filter; (void)ids; (void)nids;
    return 0;
#endif
}

// Collects the selectable items of grid row `row` whose rect overlaps the
// global pick rect at 0x66E810..0x66E82C into out[*n] (up to max).
MATCH_FUNC(0x49D460)
char S49D460::Collect_49D460(int row, int a2, int* n, S49D460Item** out, int max, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    if (*n >= max)
        return 0;
    S49D460Cell* cell = &this->cells_90[row];
    for (int i = 0; i < cell->count_4; i++) {
        S49D460Item* it = cell->items_0[i];
        if (!(it->flags_06 & 1))
            continue;
        if (this->useIds_1E9 && (it->flags_06 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        g_66E810 = it->v_20[it->ix_1E];
        g_66E814 = it->v_20[it->ix_1C];
        g_66E818 = it->v_20[it->ix_1F];
        g_66E81C = it->v_20[it->ix_1D];
        if (this->useMargin_1EA) {
            g_66E810 += this->margin_1EC;
            g_66E814 -= this->margin_1EC;
            g_66E818 += this->margin_1EC;
            g_66E81C -= this->margin_1EC;
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (this->useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < this->skipCount_1D4; k++)
                if (this->skip_1D8[k] == id)
                    break;
            if (k < this->skipCount_1D4)
                continue;
        }
        if (this->filter_1FC != -2 && it->owner_08 != 0 &&
            ((S49D460Vt*)it->owner_08)->Vt_2E0(this->filter_1FC))
            continue;
        char ok;
        unsigned char kind = it->kind_04;
        if (kind == 2 || kind == 3)
            ok = this->M_49DB10(it);
        else if (kind == 5)
            ok = this->M_49E290(it);
        else
            continue;
        if (ok) {
            out[*n] = it;
            (*n)++;
            if (*n >= max)
                return 1;
        }
    }
    return 1;
#else
    (void)row; (void)a2; (void)n; (void)out; (void)max; (void)ids; (void)nids;
    return 0;
#endif
}

// 2-D point passed by value to the segment helpers below.
struct S49D460Pt {
    float x, y;
    S49D460Pt() {}
    S49D460Pt(float ax, float ay) { x = ax; y = ay; }
};

// Sedgewick ccw: +1 counter-clockwise, -1 clockwise, collinear cases by
// projection. The same body exists as an inline copy (CcwInline) that VC6
// expanded at the first two sites of Hit_49D7E0.
#define S49D460_CCW_BODY \
{ \
    float dx1 = p1.x - p0.x; \
    float dy1 = p1.y - p0.y; \
    float dx2 = p2.x - p0.x; \
    float dy2 = p2.y - p0.y; \
    if (dx1 * dy2 > dy1 * dx2) \
        return 1; \
    if (dx1 * dy2 < dy1 * dx2) \
        return -1; \
    if (dx1 * dx2 < 0.0f || dy1 * dy2 < 0.0f) \
        return -1; \
    if (dx1 * dx1 + dy1 * dy1 < dx2 * dx2 + dy2 * dy2) \
        return 1; \
    return 0; \
}

MATCH_FUNC(0x49D690)
int Ccw_49D690(S49D460Pt p0, S49D460Pt p1, S49D460Pt p2)
S49D460_CCW_BODY

inline int CcwInline_49D690(S49D460Pt p0, S49D460Pt p1, S49D460Pt p2)
S49D460_CCW_BODY

#undef S49D460_CCW_BODY

// 0x49D770 — append (node, id, point) to the hit list while there is room.
MATCH_FUNC(0x49D770)
char C_cluster_49B030::AddHit_49D770(TObNode* it, TObPoint* p)
{
    int n = *hitCount_1E0;
    if (n >= hitMax_1E4)
        return 0;
    hits_1DC[n].node_0 = it;
    hits_1DC[n].id_4 = it->id_18;
    hits_1DC[n].pt_8 = *p;
    *hitCount_1E0 = n + 1;
    return 1;
}

// Segment a1-a2 crosses segment b1-b2 (Sedgewick intersect).
inline int SegsCross_49D7E0(S49D460Pt a2, S49D460Pt a1, S49D460Pt b2, S49D460Pt b1)
{
    return CcwInline_49D690(a1, a2, b1) * CcwInline_49D690(a1, a2, b2) <= 0.0f &&
           Ccw_49D690(b1, b2, a2) * Ccw_49D690(b1, b2, a1) <= 0.0f;
}

// Does segment (x1,y1)-(x2,y2) cross the pick line 0x66E830..0x66E83C? When
// flag_1E8 is set, also records the crossing point of the item's line
// (v_20[0..3]) with the pick line via AddHit_49D770.
// WIP: everything but the crossing-point block matches; there the original
// keeps ix/iy/dx/gdx/gdy in memory (dead arg slots) and only dy/t on the x87
// stack, VC6 enregisters more of them here. b12: ix/iy are int-mov copies
// (iy first) into the x1/y1 arg slots; a Pt struct copy reproduces the
// memory copy but at new slots (51 lines); num/den temps, decl order, an
// inline float/Pt helper didn't help.
// w2: assigning ix/iy/dx/dy/gdx/gdy to the dead params x1/y1/x2/y2 instead of
// locals compiles byte-identically to the locals version (no change).
// Bucket X87 (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x49D7E0)
char S49D460::Hit_49D7E0(float x1, float y1, float x2, float y2, S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    S49D460Pt p;
    p.x = 0.0f;
    p.y = 0.0f;
    char hit = SegsCross_49D7E0(S49D460Pt(g_66E838, g_66E83C), S49D460Pt(g_66E830, g_66E834),
                                S49D460Pt(x2, y2), S49D460Pt(x1, y1));
    if (hit) {
        if (this->flag_1E8) {
            float iy = it->v_20[1];
            float ix = it->v_20[0];
            float dx = it->v_20[2] - ix;
            float dy = it->v_20[3] - iy;
            float gdx = g_66E838 - g_66E830;
            float gdy = g_66E83C - g_66E834;
            float t = ((g_66E834 - iy) * dx - (g_66E830 - ix) * dy) / (gdx * dy - gdy * dx);
            p.x = gdx * t + g_66E830;
            p.y = gdy * t + g_66E834;
            this->AddHit_49D770(it, &p);
        }
    }
    return hit;
#else
    (void)x1; (void)y1; (void)x2; (void)y2; (void)it;
    return 0;
#endif
}
// 0x49DB10 — does the pick line cross item `it`'s segment box (v_20 end
// points, grown by margin_1EC when useMargin_1EA): the four box edges
// through Hit_49D7E0 (all tested), else either pick end point inside the
// normalised box.
// WIP: only the min/max prologue differs: the original compares the end
// points with both on the x87 stack (fcompp) and moves the picked value
// through the FPU; plain ternaries give fcomp mem + integer moves. A
// (double) cast on the right operand gives the fcompp (slots then shift);
// inline min/max helpers were worse. Rest of the body matches.
// W5-05: `a < (double)b` gives the original's fld/fld/fcompp for min, but the
// picked value still moves as integers (orig: fld arm + fstp); double-valued
// arms, (float)/(double) casts on the ternary, `b > (double)a`, unary plus:
// none moves it through the FPU (75-132 lines vs 106).
WIP_FUNC(0x49DB10)
char S49D460::M_49DB10(S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    char hit = 0;
    float minx = it->v_20[0] < it->v_20[2] ? it->v_20[0] : it->v_20[2];
    float maxx = it->v_20[0] > it->v_20[2] ? it->v_20[0] : it->v_20[2];
    float miny = it->v_20[1] < it->v_20[3] ? it->v_20[1] : it->v_20[3];
    float maxy = it->v_20[1] > it->v_20[3] ? it->v_20[1] : it->v_20[3];
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC, it))
            hit = 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], it->v_20[3] + margin_1EC, it))
            hit = 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], it->v_20[3] + margin_1EC,
                       it->v_20[0] - margin_1EC, it->v_20[3] + margin_1EC, it))
            hit = 1;
        if (!Hit_49D7E0(it->v_20[0] - margin_1EC, it->v_20[3] + margin_1EC,
                        it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC, it)) {
            if (!hit) {
                float x0 = minx - margin_1EC;
                float y0 = miny - margin_1EC;
                float x1 = maxx + margin_1EC;
                float y1 = maxy + margin_1EC;
                if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
                    (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
                    return 1;
            }
        } else
            hit = 1;
    } else {
        if (Hit_49D7E0(it->v_20[0], it->v_20[1], it->v_20[2], it->v_20[1], it))
            hit = 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[1], it->v_20[2], it->v_20[3], it))
            hit = 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[3], it->v_20[0], it->v_20[3], it))
            hit = 1;
        if (!Hit_49D7E0(it->v_20[0], it->v_20[3], it->v_20[0], it->v_20[1], it)) {
            if (!hit) {
                if ((g_66E830 >= minx && g_66E830 <= maxx && g_66E834 >= miny && g_66E834 <= maxy) ||
                    (g_66E838 >= minx && g_66E838 <= maxx && g_66E83C >= miny && g_66E83C <= maxy))
                    return 1;
            }
        } else
            hit = 1;
    }
    return hit;
#else
    (void)it;
    return 0;
#endif
}

// 0x49DEC0 — 0x49DB10 that stops at the first crossing edge.
// WIP: same min/max prologue difference as 0x49DB10; it also makes VC6
// load v_20[2] before margin_1EC in the three `margin + x1` sums.
WIP_FUNC(0x49DEC0)
char S49D460::M_49DEC0(S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    float minx = it->v_20[0] < it->v_20[2] ? it->v_20[0] : it->v_20[2];
    float maxx = it->v_20[0] > it->v_20[2] ? it->v_20[0] : it->v_20[2];
    float miny = it->v_20[1] < it->v_20[3] ? it->v_20[1] : it->v_20[3];
    float maxy = it->v_20[1] > it->v_20[3] ? it->v_20[1] : it->v_20[3];
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC, it))
            return 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], it->v_20[3] + margin_1EC, it))
            return 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], it->v_20[3] + margin_1EC,
                       it->v_20[0] - margin_1EC, it->v_20[3] + margin_1EC, it))
            return 1;
        if (Hit_49D7E0(it->v_20[0] - margin_1EC, it->v_20[3] + margin_1EC,
                       it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC, it))
            return 1;
        float x0 = minx - margin_1EC;
        float y0 = miny - margin_1EC;
        float x1 = maxx + margin_1EC;
        float y1 = maxy + margin_1EC;
        if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
            (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
            return 1;
    } else {
        if (Hit_49D7E0(it->v_20[0], it->v_20[1], it->v_20[2], it->v_20[1], it))
            return 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[1], it->v_20[2], it->v_20[3], it))
            return 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[3], it->v_20[0], it->v_20[3], it))
            return 1;
        if (Hit_49D7E0(it->v_20[0], it->v_20[3], it->v_20[0], it->v_20[1], it))
            return 1;
        if ((g_66E830 >= minx && g_66E830 <= maxx && g_66E834 >= miny && g_66E834 <= maxy) ||
            (g_66E838 >= minx && g_66E838 <= maxx && g_66E83C >= miny && g_66E83C <= maxy))
            return 1;
    }
    return 0;
#else
    (void)it;
    return 0;
#endif
}

// 0x49E290 — does the pick line cross item `it`'s box (+0x30..+0x3C, grown
// by margin_1EC when useMargin_1EA): its four edges through Hit_49D7E0
// (all four tested), else either pick end point inside the box. The
// inverted fourth test keeps the shared `hit = 1` tail at the end; the
// end-point tests are one || (first success jumps past the second).
MATCH_FUNC(0x49E290)
char S49D460::M_49E290(S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    char hit = 0;
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->box_30[0] - margin_1EC, it->box_30[1] - margin_1EC,
                       it->box_30[2] + margin_1EC, it->box_30[1] - margin_1EC, it))
            hit = 1;
        if (Hit_49D7E0(it->box_30[2] + margin_1EC, it->box_30[1] - margin_1EC,
                       it->box_30[2] + margin_1EC, margin_1EC + it->box_30[3], it))
            hit = 1;
        if (Hit_49D7E0(it->box_30[2] + margin_1EC, margin_1EC + it->box_30[3],
                       it->box_30[0] - margin_1EC, margin_1EC + it->box_30[3], it))
            hit = 1;
        if (!Hit_49D7E0(it->box_30[0] - margin_1EC, margin_1EC + it->box_30[3],
                        it->box_30[0] - margin_1EC, it->box_30[1] - margin_1EC, it)) {
            if (!hit) {
                float x0 = it->box_30[0] - margin_1EC;
                float y0 = it->box_30[1] - margin_1EC;
                float x1 = it->box_30[2] + margin_1EC;
                float y1 = margin_1EC + it->box_30[3];
                if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
                    (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
                    return 1;
            }
        } else
            hit = 1;
    } else {
        if (Hit_49D7E0(it->box_30[0], it->box_30[1], it->box_30[2], it->box_30[1], it))
            hit = 1;
        if (Hit_49D7E0(it->box_30[2], it->box_30[1], it->box_30[2], it->box_30[3], it))
            hit = 1;
        if (Hit_49D7E0(it->box_30[2], it->box_30[3], it->box_30[0], it->box_30[3], it))
            hit = 1;
        if (!Hit_49D7E0(it->box_30[0], it->box_30[3], it->box_30[0], it->box_30[1], it)) {
            if (!hit) {
                if ((g_66E830 >= it->box_30[0] && g_66E830 <= it->box_30[2] &&
                     g_66E834 >= it->box_30[1] && g_66E834 <= it->box_30[3]) ||
                    (g_66E838 >= it->box_30[0] && g_66E838 <= it->box_30[2] &&
                     g_66E83C >= it->box_30[1] && g_66E83C <= it->box_30[3]))
                    return 1;
            }
        } else
            hit = 1;
    }
    return hit;
#else
    (void)it;
    return 0;
#endif
}

// 0x49E5A0 — 0x49E290 that stops at the first crossing edge.
MATCH_FUNC(0x49E5A0)
char S49D460::M_49E5A0(S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->box_30[0] - margin_1EC, it->box_30[1] - margin_1EC,
                       it->box_30[2] + margin_1EC, it->box_30[1] - margin_1EC, it))
            return 1;
        if (Hit_49D7E0(it->box_30[2] + margin_1EC, it->box_30[1] - margin_1EC,
                       it->box_30[2] + margin_1EC, margin_1EC + it->box_30[3], it))
            return 1;
        if (Hit_49D7E0(it->box_30[2] + margin_1EC, margin_1EC + it->box_30[3],
                       it->box_30[0] - margin_1EC, margin_1EC + it->box_30[3], it))
            return 1;
        if (Hit_49D7E0(it->box_30[0] - margin_1EC, margin_1EC + it->box_30[3],
                       it->box_30[0] - margin_1EC, it->box_30[1] - margin_1EC, it))
            return 1;
        float x0 = it->box_30[0] - margin_1EC;
        float y0 = it->box_30[1] - margin_1EC;
        float x1 = it->box_30[2] + margin_1EC;
        float y1 = margin_1EC + it->box_30[3];
        if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
            (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
            return 1;
    } else {
        if (Hit_49D7E0(it->box_30[0], it->box_30[1], it->box_30[2], it->box_30[1], it))
            return 1;
        if (Hit_49D7E0(it->box_30[2], it->box_30[1], it->box_30[2], it->box_30[3], it))
            return 1;
        if (Hit_49D7E0(it->box_30[2], it->box_30[3], it->box_30[0], it->box_30[3], it))
            return 1;
        if (Hit_49D7E0(it->box_30[0], it->box_30[3], it->box_30[0], it->box_30[1], it))
            return 1;
        if ((g_66E830 >= it->box_30[0] && g_66E830 <= it->box_30[2] &&
             g_66E834 >= it->box_30[1] && g_66E834 <= it->box_30[3]) ||
            (g_66E838 >= it->box_30[0] && g_66E838 <= it->box_30[2] &&
             g_66E83C >= it->box_30[1] && g_66E83C <= it->box_30[3]))
            return 1;
    }
    return 0;
#else
    (void)it;
    return 0;
#endif
}

// 0x49E8D0 — point-query sibling of S49D460::Collect_49D460: every
// selectable node of the cell whose (margin-grown) box holds the global pick
// rect goes into out[*n] (up to max), no shape test.
MATCH_FUNC(0x49E8D0)
char C_cluster_49B030::CollectPoint_49E8D0(int cell, int a2, int* n, TObNode** out, int max, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    if (*n >= max)
        return 0;
    TObCell* c = &cells_90[cell];
    for (int i = 0; i < c->count_4; i++) {
        TObNode* it = c->items_0[i];
        if (!(it->f6 & 1))
            continue;
        if (useIds_1E9 && (it->f6 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        if (useMargin_1EA) {
            g_66E810 = it->v_20[it->c1E] + margin_1EC;
            g_66E814 = it->v_20[it->c1C] - margin_1EC;
            g_66E818 = it->v_20[it->c1F] + margin_1EC;
            g_66E81C = it->v_20[it->c1D] - margin_1EC;
        } else {
            g_66E810 = it->v_20[it->c1E];
            g_66E814 = it->v_20[it->c1C];
            g_66E818 = it->v_20[it->c1F];
            g_66E81C = it->v_20[it->c1D];
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < skipCount_1D4; k++)
                if (skip_1D8[k] == id)
                    break;
            if (k < skipCount_1D4)
                continue;
        }
        if (filter_1FC != -2 && it->unit_8 != 0 &&
            ((TObFilterVt*)it->unit_8)->Filter_2E0(filter_1FC))
            continue;
        out[*n] = it;
        (*n)++;
        if (*n >= max)
            return 1;
    }
    return 1;
#else
    (void)cell; (void)a2; (void)n; (void)out; (void)max; (void)ids; (void)nids;
    return 0;
#endif
}

// 0x49EAE0 — debug-draw a node's shape: kind 2/3 = box (4 projected corners,
// one kind-1 quad), kind 5 = circle (an 8-point kind-6 octagon below 0.125
// radius, else two 7-point kind-7 half outlines). 0 for other kinds or when
// the draw list is full. Single-exit source (ret = 0; break) keeps ret in bl;
// one shared d (0.7071r, then 0.5r) gives the original's frame slots.
class TObProjMap {
public:
    void Project_47D410(float x, float y, int* sx, int* sy, int a5);
};
struct TObDrawNode {
    char pad_00[0x2D];
    unsigned char n_2D;                   // +0x2D last point index
    char pad_2E[2];
    short px_30[8];                       // +0x30
    short py_40[8];                       // +0x40
};
class TObDrawList {
public:
    TObDrawNode* Add_5DC8F0(int kind, int key, int a3, int a4, int a5, int a6, int a7, int a8,
                            int a9, int a10, int layer, int color, int id);
};
extern TObDrawList* g_7407b0;
class C_cluster_49B030_49EAE0 : public C_cluster_49B030 {
public:
    char DrawShape_49EAE0(TObNode* s, int key, int color, int id);
};
MATCH_FUNC(0x49EAE0)
char C_cluster_49B030_49EAE0::DrawShape_49EAE0(TObNode* s, int key, int color, int id)
{
#ifndef MATCHED_NATIVE
    TObProjMap* map = (TObProjMap*)world_4->map_34;
    char ret = 1;
    int x0, y0, x1, y1, x2, y2, x3, y3;
    switch (s->cls_4) {
    case 0:
    case 1:
    case 4:
        ret = 0;
        break;
    case 2:
    case 3:
        map->Project_47D410(s->x0_20, s->y0_24, &x0, &y0, 1);
        map->Project_47D410(s->x0_20, s->y1_2C, &x1, &y1, 1);
        map->Project_47D410(s->x1_28, s->y1_2C, &x2, &y2, 1);
        map->Project_47D410(s->x1_28, s->y0_24, &x3, &y3, 1);
        g_7407b0->Add_5DC8F0(1, key, x0, y0, x1, y1, x2, y2, x3, y3, 0xb, color, id);
        break;
    case 5: {
        float x = s->x0_20;
        float y = s->y0_24;
        float r = s->x1_28;
        float d = r * 0.7071f;
        TObDrawNode* n;
        if (r < 0.125f) {
            map->Project_47D410(x, y - r, &x0, &y0, 1);
            map->Project_47D410(x + d, y - d, &x1, &y1, 1);
            map->Project_47D410(x + r, y, &x2, &y2, 1);
            map->Project_47D410(x + d, y + d, &x3, &y3, 1);
            n = g_7407b0->Add_5DC8F0(6, key, x0, y0, x1, y1, x2, y2, x3, y3, 0xb, color, id);
            if (!n) {
                ret = 0;
                break;
            }
            map->Project_47D410(x, y + r, &x0, &y0, 1);
            map->Project_47D410(x - d, y + d, &x1, &y1, 1);
            map->Project_47D410(x - r, y, &x2, &y2, 1);
            map->Project_47D410(x - d, y - d, &x3, &y3, 1);
            n->py_40[0] = x0;
            n->py_40[1] = y0;
            n->py_40[2] = x1;
            n->py_40[3] = y1;
            n->py_40[4] = x2;
            n->py_40[5] = y2;
            n->py_40[6] = x3;
            n->py_40[7] = y3;
            break;
        }
        d = r * 0.5f;
        float b = r * 0.866f;
        n = g_7407b0->Add_5DC8F0(7, key, 0, 0, 0, 0, 0, 0, 0, 0, 0xb, color, id);
        if (!n) {
            ret = 0;
            break;
        }
        map->Project_47D410(x, y - r, &x0, &y0, 1);
        map->Project_47D410(x + d, y - b, &x1, &y1, 1);
        map->Project_47D410(x + b, y - d, &x2, &y2, 1);
        map->Project_47D410(x + r, y, &x3, &y3, 1);
        n->px_30[0] = x0;
        n->py_40[0] = y0;
        n->px_30[1] = x1;
        n->py_40[1] = y1;
        n->px_30[2] = x2;
        n->py_40[2] = y2;
        n->px_30[3] = x3;
        n->py_40[3] = y3;
        map->Project_47D410(x + b, y + d, &x1, &y1, 1);
        map->Project_47D410(x + d, y + b, &x2, &y2, 1);
        map->Project_47D410(x, y + r, &x3, &y3, 1);
        n->px_30[4] = x1;
        n->py_40[4] = y1;
        n->px_30[5] = x2;
        n->py_40[5] = y2;
        n->px_30[6] = x3;
        n->py_40[6] = y3;
        n->n_2D = 6;
        n = g_7407b0->Add_5DC8F0(7, key, 0, 0, 0, 0, 0, 0, 0, 0, 0xb, color, id);
        if (!n) {
            ret = 0;
            break;
        }
        n->px_30[0] = x0;
        n->py_40[0] = y0;
        n->px_30[6] = x3;
        n->py_40[6] = y3;
        map->Project_47D410(x - d, y - b, &x1, &y1, 1);
        map->Project_47D410(x - b, y - d, &x2, &y2, 1);
        map->Project_47D410(x - r, y, &x3, &y3, 1);
        n->px_30[1] = x1;
        n->py_40[1] = y1;
        n->px_30[2] = x2;
        n->py_40[2] = y2;
        n->px_30[3] = x3;
        n->py_40[3] = y3;
        map->Project_47D410(x - b, y + d, &x0, &y0, 1);
        map->Project_47D410(x - d, y + b, &x1, &y1, 1);
        n->px_30[4] = x0;
        n->py_40[4] = y0;
        n->px_30[5] = x1;
        n->py_40[5] = y1;
        n->n_2D = 6;
        break;
    }
    default:
        ret = 0;
        break;
    }
    return ret;
#else
    (void)s; (void)key; (void)color; (void)id;
    return 0;
#endif
}

// 0x49F150 — append a screen line (16-byte record) and its colour to debug
// line list `list` (+0x28 / +0x48 / +0x68, 1023 max).
struct TObLine { int x0, y0, x1, y1; };
MATCH_FUNC(0x49F150)
void C_cluster_49B030::AddLine_49F150(int x0, int y0, int x1, int y1, int color, int list)
{
    int n = count_68[list];
    if (n < 0x3ff) {
        ((TObLine*)bufA_28[list])[n].x0 = x0;
        ((TObLine*)bufA_28[list])[n].y0 = y0;
        ((TObLine*)bufA_28[list])[n].x1 = x1;
        ((TObLine*)bufA_28[list])[n].y1 = y1;
        ((int*)bufB_48[list])[n] = color;
        count_68[list]++;
    }
}

// 0x49F1C0 — project a world-space segment through the map (0x47D410) and
// queue it on the global obstruction manager's line list.
#include "ui/C_vt6213C0.hpp"
extern C_cluster_49B030* g_66db74;
// WIP: only the second call's y1 load is scheduled before `push 0` (original: after);
// tried param-home outputs, an inline map getter, a map local, permute.py.
// W4-03: split/joined sx/sy declarations, int s[4], `false` a5: no change.
// W5-05: sched.sh: our `mov edx,y1` waits 2 cycles on the first call (memory dep);
// the original issues it at call+1. Inline Proj helper, int p[2] arrays, TObLine
// local, param-home outputs, a manager local, reversed decls: no change.
WIP_FUNC(0x49F1C0)
void __stdcall DrawLine_49F1C0(float x0, float y0, float x1, float y1, int color, int list)
{
    int sx0, sy0, sx1, sy1;
    ((C_vt6213C0*)g_66db74->world_4->map_34)->Project_47D410(x0, y0, &sx0, &sy0, 0);
    ((C_vt6213C0*)g_66db74->world_4->map_34)->Project_47D410(x1, y1, &sx1, &sy1, 0);
    g_66db74->AddLine_49F150(sx0, sy0, sx1, sy1, color, list);
}

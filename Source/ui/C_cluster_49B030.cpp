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
#include "C_cluster_49F3A0.hpp"          // authoritative TObPool / TObPoolNode
#include "C_cluster_494560.hpp"          // TPtList_4A6E60 arrays at +0xC0/+0xC4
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
class Obs_496480 { public: void Dtor_492A30(); };
// 0x34-byte TPtList array element wrapper: the real destructor lets the
// compiler emit the 0x5FCEE8 delete[] iterator call seen in 0x494570.
class TPtListC0 : public TPtList_4A6E60 { public: ~TPtListC0(); };
class TObHelper {
public:
    TObHelper(void* owner);               // 0x494320
    void Dtor_494390();
    void M_494570();
    void M_494680();
    void M_494750(int group);
    void* owner_00;                       // +0x00
    void* field_04;                       // +0x04
    int count_08;                         // +0x08
    Obs_496480** array_0c;                // +0x0C
    char pad_10[0x7c - 0x10];
    void** array_7c;                       // +0x7C
    int count_80;                          // +0x80
    int field_84;                          // +0x84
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
TPtListC0::~TPtListC0() { M_4A6ED0(); }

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
struct TObLevel {                         // 20 bytes, array at +0x118
    int idx_0;
    int shift_4;
    int size_8;
    int base_C;
    TObCell* cells_10;
};

static inline int ObMin(int a, int b) { return a < b ? a : b; }

struct TObRect {                          // integer tile rect (inclusive)
    int x0, y0, x1, y1;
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
    TObHit* hits_1DC;                     // +0x1DC hit list
    int* hitCount_1E0;                    // +0x1E0
    int hitMax_1E4;                       // +0x1E4
    unsigned char flag_1E8;               // +0x1E8
    unsigned char useIds_1E9;             // +0x1E9
    unsigned char useMargin_1EA;          // +0x1EA
    char pad_1EB;
    float margin_1EC;                     // +0x1EC
    TObCallback cb_1F0;                   // +0x1F0
    int cbCtx_1F4;                        // +0x1F4
    TObNode* marked_1F8;                  // +0x1F8 list of marked tiles
    int filter_1FC;                       // +0x1FC
    TObPoolNode* spare_200[4];            // +0x200

    C_cluster_49B030* Ctor_49AFB0();
    void Dtor_49B030();
    void Reset_49B060();
    char Init_49B1D0(TObWorld* w);
    char Free_49B4D0();
    char Terrain_49B5E0();
    char Add_49B660(TObUnit* u);
    char Remove_49BBB0(TObUnit* u);
    void ClearMarks_49BCC0();
    void Mark_49BD80(int x, int y);
    char MarkRect_49BF00(float x0, float y0, float x1, float y1, int mask);
    int Mask_49C070(float* w);
    int CellOf4(int x0, int y0, int x1, int y1)
    {
        int lv = levelOf_98[(x0 ^ x1) >> 3];
        int lvy = levelOf_98[(y0 ^ y1) >> 3];
        if (lvy < lv)
            lv = lvy;
        return ((y0 >> levels_118[lv].shift_4) << levels_118[lv].idx_0)
             + (x0 >> levels_118[lv].shift_4) + levels_118[lv].base_C;
    }
    // quadtree cell of a tile rect: the deepest level whose cell holds it
    int CellOf(const TObRect& r)
    {
        int lv = levelOf_98[(r.x0 ^ r.x1) >> 3];
        int lvy = levelOf_98[(r.y0 ^ r.y1) >> 3];
        if (lvy < lv)
            lv = lvy;
        return ((r.y0 >> levels_118[lv].shift_4) << levels_118[lv].idx_0)
             + (r.x0 >> levels_118[lv].shift_4) + levels_118[lv].base_C;
    }
    char Fill_49C0B0(int x0, int y0, int x1, int y1, int kind, int owner, TObUnit* u);
    char Clear_49C140(int x0, int y0, int x1, int y1, TObUnit* u);
    void Unlink_49C210(TObNode* p);
    void SetSkip_49C270(unsigned char on, int* skip, int count);
    char Blocked_49C310(float x0, float y0, float x1, float y1, unsigned int flags, int filter, int* ids, int nids);
    char Any_49C760(int cell, unsigned int flags, int* ids, int nids);     // free_ui S49D460
    char AnyPoint_49C960(int cell, unsigned int flags, int* ids, int nids);
    char AddHit_49D770(TObNode* it, TObPoint* p);
    char CollectPoint_49E8D0(int cell, int a2, int* n, TObNode** out, int max, int* ids, int nids);
};

// 0x49AFB0 — constructor: filter -2, clear the scratch buffer pointers, reset,
// and open c:\aoeobmanager.txt when LOGOBMANAGER is on the command line.
// 0x494570 — WIP: ours 272 vs original 259; element loop, frees and zeros align
// exactly; remaining diff is the two delete[] blocks: original pushes the dtor
// pointer (reloc) and stores +0xC0/+0xC4 to zero BEFORE loading the next field,
// ours pushes 0 and schedules the store after the next load (jump target 0x99
// vs 0x9F). Derived TPtListC0 real-dtor wrapper did not change the pushed arg;
// tried local element pointer (fixed the loop/ebp shape) and source reorder.
WIP_FUNC(0x494570)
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
    if (array_c0)
        delete[] array_c0;
    array_c0 = 0;
    if (array_c4)
        delete[] array_c4;
    array_c4 = 0;
    if (field_94)
        sub_5F90B0(field_94);
    field_94 = 0;
    byte_88 = 0;
    field_8c = 0;
    field_90 = 0;
    M_494680();
}

// 0x494680 — WIP: 176 vs 201. Logic matches (the +0x80 elements are freed,
// +0x84 grows to a positive power of two only when negative, that many
// pointers are allocated, an old array is freed and both lists reset); the
// one diff is the doubling loop after `field_84 = 1`: the original reloads
// +0x84, tests, shifts/stores and `js`-loops; ours constant-folds it away
// (alloc becomes a literal `push 4`). Tried a volatile field (VC6 rotates the
// loop into a bottom-tested reload form, 224 bytes), a local cap copy, and a
// pointer to the field; all still fold or rotate.
WIP_FUNC(0x494680)
void TObHelper::M_494680()
{
    M_494750(0);
    M_494750(1);
    for (int i = 0; i < count_80; i++)
        sub_5F90B0(array_7c[i]);
    if (field_84 < 0) {
        field_84 = 1;
        while (field_84 < 0)
            field_84 = field_84 << 1;
        void** p = (void**)sub_5F8F60(field_84 << 2);
        if (!p)
            return;
        int n = count_80 > 0 ? 0 : count_80;
        if (array_7c) {
            for (int i = 0; i < n; i++)
                p[i] = array_7c[i];
            sub_5F90B0(array_7c);
        }
        array_7c = p;
    }
    count_80 = 0;
}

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

// 0x49C310 — any-hit query (sibling of S49D460::Scan_49CF60 in free_ui):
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

// 0x49E8D0 — point-query sibling of S49D460::Collect_49D460 (free_ui): every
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

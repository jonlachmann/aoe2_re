// rge_path_finder.cpp: TU124 of the original link order (0x4A8240-0x4A9AE0), low confidence; name: inferred: core vt:0x6222D4 RGE_Path_Finder.
// Classes: vt:0x6222D4
// Assembled by Scripts/tu_move.py from Source/ui/C_vt6222D4.cpp, Source/ui/free_ui.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt6222D4.cpp
#include "ptrint.h"
#include "C_vt6222D4.hpp"
#include "vtable.h"
#include "crt/win32_imports.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "ui/C_cluster_494560.hpp"

#pragma intrinsic(memset)

#ifndef MATCHED_NATIVE
// 0x4A83B0 — A* tile search on the 255-wide tile grid from (x0, y0) to
// (x1, y1) for unit obj (or to the target object's footprint): open list =
// binary heap at +0x4F61C (1-based, [0] = sentinel), per-tile best cost at
// +0xFE18 and arrival direction (tagged with the +0xCE634 generation) at
// +0x14. Neighbours are visited clockwise from the up-left one; corner steps
// need both orthogonal neighbours free (obstruction mask at 0x66DB74, then the
// 0x4A9680 tile objects); gates of the unit's player count as free. On
// success the path is traced back by 0x4A9710 and *dist gets the cost; when the
// open list runs out (or the iteration budget) the closest tile is traced.
// local view kept: the unit/object slot and field views (the search is the
// only body that uses slots +0x118/+0x14C/+0x28C on the unit).
#define V83(n) virtual void v##n();
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "sim/C_vt627094.hpp"   // folded: TPathUnit_4A83B0
#undef V83
struct TPathTile_4A83B0 {         // 0x1C-byte map tile
    char pad_00[5];
    unsigned char terrain_05;     // +0x05
    char pad_06[0xb - 6];
    unsigned char flags_0b;       // +0x0B
    char pad_0c;
    unsigned char count_0d;       // +0x0D
    char pad_0e[0x14 - 0xe];
    RGE_Static_Object** units_14;  // +0x14
    char pad_18[4];
};
class TPathMap_4A83B0 {
public:
    char pad_00[0x8e8c];
    TPathTile_4A83B0** rows_8e8c; // +0x8E8C
    bool Link_47CC40(int x, int y, int* ox, int* oy);
};
struct TPathGroup_4A83B0 {
    char pad_00[0xd0];
    int count_d0;                 // +0xD0
    char pad_d4[4];
    int* ids_d8;                  // +0xD8
};
#include "engine-late/C_vt62D238.hpp"   // folded: TPathWorld_4A83B0
#include "ui/C_cluster_49B030.hpp"
#include "app/S48F970Get.hpp"
#include <math.h>
extern int g_path_search_budget_64d4c8;              // search budget percentage (-1 = unlimited)
extern unsigned int g_path_skip_dirs_6536b0[9];  // directions to skip per arrival direction
extern "C" int __cdecl sub_4A9630(int x0, int y0, int x1, int y1);   // step cost
#endif

#ifndef MATCHED_NATIVE
// 0x4A9680 — tile occupancy test: walk the object list of map tile (x,y) and
// return true at the first object whose master +0x3C value is positive and
// whose id is not in the ids[0..n) exclusion list.
struct PathTileObj_4A9680 {
    int pad_00;
    int id;                       // +0x04
    char* master;                 // +0x08
};
struct PathTile_4A9680 {
    char pad_00[0xd];
    unsigned char count;          // +0x0D
    char pad_0e[6];
    PathTileObj_4A9680** list;    // +0x14
    char pad_18[4];
};
#endif

#ifndef MATCHED_NATIVE
// 0x4A9710 — trace the tile search result back into a point list: start at
// the goal tile +0x4F624 (x,y bytes), follow the 3-bit direction codes of
// region_14 (valid while the high 5 bits equal the +0xCE634 generation) until
// (x0, y0), pushing a tile centre to the front of `path` only where the
// direction changes (corners; the start tile when its code is valid), and the
// final tile; with a6 != -1 also collect up to 0x80 ids of type a6/player a5
// from the 3x3 window around every step into +0xCE63C. Points are
// (x+.5, obj+0x40, y+.5).
// W9: the old body pushed every tile (tested dir != -1, not dir != prev: the
// cl register holds the previous dir). The orig frame has 4 more bytes above
// the point local: a 16-byte point type reproduces it; `? true : false` gives
// the test/setne return.
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
#include "engine-late/C_vt62D238.hpp"   // folded: DmWorld, PWorld_4A7720, S481AA0World, S574CA0World, World52F510, World5677B0, World569DD0, World_9710, T580BF0World, World_55CD10
struct Obj_9710 { char pad[0x40]; float f40; };
struct Pos_9710 { unsigned char x, y; };
struct P4_9710 { float x, y, z, w; };

class C_vt6222D4_4A9710 {
public:
    PTRINT vtbl_00;
    int field_04;
    int field_08;
    int field_0c;
    RGE_Game_World* field_10;
    unsigned char region_14[0xfe04];
    char region_fe18[0x3f804];
    char pad_4f61c[8];
    Pos_9710 cur_4f624;
    char pad_x[0xce634 - 0x4f626];
    unsigned char field_ce634;
    char pad_ce635[3];
    int field_ce638;
    int list_ce63c[0x80];
    bool Trace_4A9710(Obj_9710* obj, int x0, int y0, TPtList_4A6E60* path, int a5, int a6);
};

#endif

#undef V83
#pragma function(memset)

// ---- from Source/ui/free_ui.cpp
// free_ui — ui-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "ui/C_vt622060.hpp"   // panel base TPanel + panel_ez TEasy_Panel
#include "ui/C_pnl_lst.hpp"
#include "ui/S4ACB60.hpp"      // authoritative player owner-link view (4ACB60)
#include "ui/S497D80.hpp"      // authoritative 0xC helper record (497D80/497D90)
#include "ui/Obs_496480.hpp"   // authoritative obstacle-polygon class

// 0x4927D0 — fill the 24-float 0x653290 view/screen scale table from the
// three 0x621DDC scale floats (x, y, z), some entries negated. Called once by
// the matched 0x4927C0 forwarder. Each entry reads the source directly (no
// locals) so VC6 interleaves the integer copies with the fchs/fst chain.
extern float g_view_scale_621ddc[3];   // view scale x, y, z
extern float g_view_scale_table_653290[24];  // derived scale table

// 0x49F240 — obstruction manager (RGE_Object_Manager): clear +0x68 counter
// [index] (gfx/C_vt620A64.cpp calls it on g_object_manager_66db74).
#include "ui/C_cluster_49B030.hpp"

// Batch 20: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with `self[N]` replaced by
// declared fields at the same byte offsets; arithmetic order preserved.

// 0x4A9630 — line-length helper: sort the two coordinate pairs, derive the
// smaller and larger leg, then table[smaller & 0xff] + (larger-small)*16.
// The original is an inline-asm block (it saves ebx/ecx/edx itself and swaps
// with xchg); the native build keeps the C equivalent.
extern int g_path_cost_table_66f64c[];

// 0x4A9F20 — round a byte field up to a multiple of four.
#include "ui/S4A9F20.hpp"

#include "ui/S488310.hpp"

#include "ui/C_cluster_49F630.hpp"

#include "ui/S4ACC84.hpp"
#include "ui/C_pnl_btn.hpp"

#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4 (was carried by the RMS section)
#endif

// Tail-jump forwarders (address order), unclassed ui-region starts.

#include "ui/T49AD80List.hpp"

// 0x49AEB0 — 0x49AC80 over this list's entries (unit pointers).
#include "ui/C_cluster_49A240.hpp"   // TCollectMaster

// 0x48F980 (tail-call forwarder to 0x48F990) is RGE_Action_Object::Follow_48F980
// in app/C_vt61CE24.cpp.

// 0x497D90 — call the helper on the nonzero field at +0.
// 0x4B27DF is not a function: the catalog entry is the `if (f8) f8->V53(0,0)`
// tail of the matched 0x4B27C0 (C_pnl_lst.cpp), so it has no entry here.

#include "ui/S498DC0.hpp"

// 0x49F730 / 0x49F960 (TPanelSystem) live in ui/C_cluster_49F630.cpp.

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x473BF0 — tear down the singleton at 0x66DB6C: when it is present, hand it
// to the stdcall destructor through the import slot at 0x61C168 and clear the
// global so a second call is a no-op.
extern PTRINT g_galloc_buf_66db6c;

#include "sim/C_cluster_520CE0.hpp"

#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_pic.hpp"

// 0x4D6D40 / 0x4D6E50 — the incremental form of the timed palette fade
// 0x422FF0: 0x4D6D40 latches the arguments in globals and snapshots the start
// palette, 0x4D6E50 blends one frame (returns 1 once it clamped to 100 / 0).
#include "game/PalEntry422FF0.hpp"
#ifndef MATCHED_NATIVE
#include "app/rge_moving_object_shared.hpp"   // S4D6D40Area
extern PaletteEntry g_fade_start_palette_740260[256];  // start palette
extern PaletteEntry g_fade_palette_73fe60[256];  // blended palette
extern char g_fade_in_740660;                 // fade in
extern int g_fade_target_740664;                  // target colour
extern float g_fade_duration_73fe58;                // duration (s)
extern int g_fade_arg5_73fe4c;                  // kept entry 1
extern int g_fade_arg6_73fe48;                  // kept entry 2
extern S4D6D40Area* g_fade_area_740668;         // draw area
extern int g_fade_start_73fe5c;                  // start time
extern float g_fade_duration_sq_73fe54;                // duration squared
extern int g_fade_percent_73fe50;                  // percent

#endif

// ---- functions defined below that earlier ones call
int __cdecl sub_4A9630(int a1, int a2, int a3, int a4);

#pragma intrinsic(memset)
// 0x4A8240 — five-argument constructor. It stores a3 at +0xCE848, writes the
// vtable pointer and the -1/0 field block, runs the 0x4A8320 initializer with
// (a1,a2,a4,a5), seeds the +0xCE83C/-840/-844 sentinels and fills the
// 0x66F64C..0x66FA4C 256-entry table with the scaled float sequence.
// Matched once the table was indexed directly (VC6 strength-reduces the index
// to the edi pointer compare and spills the counter to the dead a3 slot); a
// cached `int* dst` local put the counter in a register instead.
MATCH_FUNC(0x4A8240)
RGE_Path_Finder* RGE_Path_Finder::Hook_4A8240(int a1, int a2, int a3, PTRINT a4, PTRINT a5)
{
    field_ce848 = a3;
    SET_VTABLE(this, 6222D4);
    field_04 = -1;
    field_08 = -1;
    heap_count_ce62c = 0;
    field_ce630 = 0;
    field_0c = 0;
    field_10 = 0;
    this->Init_4A8320(a1, a2, a4, a5);
    field_ce83c = -1;
    field_ce840 = -1;
    field_ce844 = -1;
    for (int i = 0; i < 0x100; i++)
        // written 16 * 1.4142: VC6 emits the 1.4142 (0x6222D0) multiply first, as the original (check_calls)
        g_path_cost_table_66f64c[i] = (int)((float)i * g_flt_16_6201EC
            * g_flt_1_4142_6222D0 + g_flt_0_5_61C588);
    return this;
}

MATCH_FUNC(0x4A82F0)
RGE_Path_Finder* RGE_Path_Finder::D_4A82F0(int flags)
{
    SetVt_4A8310();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4A8310)
void RGE_Path_Finder::SetVt_4A8310()
{
    SET_VTABLE(this, 6222D4);
}

// 0x4A8320 — initializer: store the passed extent/step pair, derive +4/+8 from
// the optional subobject (a3), then clear the three regions and set the tail.
MATCH_FUNC(0x4A8320)
bool RGE_Path_Finder::Init_4A8320(int a1, int a2, PTRINT a3, PTRINT a4)
{
    field_0c = a3;
    field_10 = (RGE_Game_World*)a4;

    int value;
    if (a3)
    {
        field_04 = *(int*)(a3 + 8);
        value = *(int*)(a3 + 0xc);
        field_08 = value;
    }
    else
    {
        int head = a1;
        value = a2;
        field_04 = head;
        field_08 = value;
    }

    memset(region_14, 0xff, 0xfe01);
    memset(region_fe18, 0xff, 0x3f804);
    memset(region_4f61c, 0xff, 0x7f010);

    heap_count_ce62c = 0;
    field_ce630 = 0;
    field_ce634 = 0xf0;
    id_count_ce638 = 0;
    return true;
}

#ifndef MATCHED_NATIVE
// Tile (x, y) of the 255-wide search grids.
static inline int TileIndex_4A83B0(int x, int y) { return x * 255 + y; }
#define DIR_4A83B0(x, y) (((unsigned char (*)[255])dir_14)[x][y])
#define COST_4A83B0(x, y) (((int (*)[255])cost_fe18)[x][y])
// 2026-12-23 wave 12 (322 -> 0): rewritten blind. The neighbour is one pair n[2] (its two dwords give the frame), the grid
// indices are 2-D accesses, and the bad-tile cases set flags (blocked, open, tile_cost) that VC6 threads into jumps.
MATCH_FUNC(0x4A83B0)
unsigned char RGE_Path_Finder::Find_4A83B0(int x0, int y0, int x1, int y1, RGE_Static_Object* obj, float range, PTRINT target_id,
                                           float* dist, int player, int type, TPtList_4A6E60* path, char near_only)
{
    if (!obj) {
        if (path)
            path->count_0c = 0;
        if (dist)
            *dist = 0;
        return 0;
    }
    if (x0 >= 0 && y0 >= 0 && x0 <= field_04 && y0 <= field_04 && x1 >= 0 && y1 >= 0 && x1 <= field_04 && y1 <= field_04) {
        RGE_Static_Object* target = 0;
        if (target_id != -1)
            target = (RGE_Static_Object*)field_10->GetObject_5EA420(target_id);
        int goal_x = x1;
        int goal_y = y1;
        int max_x = x1;
        int min_x = x1;
        int max_y = y1;
        int min_y = y1;
        if (target) {
            if (obj->Dist_52B460(target) <= range) {
                if (dist)
                    *dist = 0;
                if (path)
                    path->count_0c = 0;
                return 1;
            }
            goal_x = (int)target->world_x_38;
            goal_y = (int)target->world_y_3c;
            min_x = (int)(target->world_x_38 - target->master_08->radius_x_34);
            min_y = (int)(target->world_y_3c - target->master_08->radius_y_38);
            max_x = (int)(target->world_x_38 + target->master_08->radius_x_34 - 0.01f);
            max_y = (int)(target->world_y_3c + target->master_08->radius_y_38 - 0.01f);
        }
        if (range > 1.0f && !target) {
            if ((float)sqrt((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0)) < range) {
                if (dist)
                    *dist = 0;
                if (path)
                    path->count_0c = 0;
                return 1;
            }
        }
        if (obj->GetSpeed_48E2D0() == 0.0f && obj->master_08->id_10 != 0x2a) {
            if (dist)
                *dist = 0;
            if (path)
                path->count_0c = 0;
            return 0;
        }
        int hard_mask = g_object_manager_66db74->Mask_49C070((float*)field_10->tbl_60[obj->master_08->terrain_table_6E]) ^ 0xff;
        int soft_mask = (g_object_manager_66db74->Mask_49C070((float*)field_10->tbl_60[obj->master_08->terrain_table_6E]) ^ 0xff) | 0x4000;
        id_count_ce638 = 0;
        int ids[255];
        int id_count = 1;
        ids[0] = obj->id_04;
        if (target) {
            ids[1] = target->id_04;
            id_count = 2;
        }
        if (obj->group_id_78 == -1) {
            for (int k = 0; k < obj->id_list_count_60 && id_count < 255; k++) {
                RGE_Static_Object* o = (RGE_Static_Object*)field_10->GetObject_5EA420(obj->id_list_5c[k]);
                if (o && o->id_04 != obj->id_04 && (o->M_48E300() == 1 || o->Moving_48F7F0() == 1))
                    ids[id_count++] = o->id_04;
            }
        }
        if (obj->group_id_78 != -1) {
            TPathGroup_4A83B0* group = (TPathGroup_4A83B0*)field_10->FindEffect_5EB0F0(obj->group_id_78);
            if (group) {
                int* list = group->ids_d8;
                for (int n = 0; n < group->count_d0 && id_count < 255; n++)
                    if (list[n] != obj->id_04)
                        ids[id_count++] = list[n];
            }
        }
        if ((unsigned char)field_ce634 >= 0xf0) {
            field_ce634 = 0;
            memset(dir_14, 0xff, sizeof(dir_14) - 3);
        } else
            field_ce634 += 8;
        heap_count_ce62c = 1;
        field_ce630 = 0;
        TPathNode_4A83B0 best;
        best.cost = sub_4A9630(x0, y0, x1, y1);
        best.x = (unsigned char)x0;
        best.y = (unsigned char)y0;
        cost_fe18[x0 * 255 + y0] = best.cost;
        heap_4f61c[1].x = (unsigned char)x0;
        heap_4f61c[1].y = (unsigned char)y0;
        heap_4f61c[1].cost = best.cost;
        heap_4f61c[0].cost = -2000000000;
        int iter = 0;
        int d = (int)sqrt((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0));
        int limit = d * g_path_search_budget_64d4c8 / 100;
        if (((S48F970Get*)obj->owner_0c)->Get_48F970() == 1)
            limit = d * 2500 / 100;
        if (heap_count_ce62c > 0) do {
            if (g_path_search_budget_64d4c8 != -1 && iter > limit)
                break;
            if (iter > 20000)
                break;
            int n[2];
            int cur_x = heap_4f61c[1].x;
            n[0] = heap_4f61c[1].x;
            int cur_y = heap_4f61c[1].y;
            n[1] = heap_4f61c[1].y;
            int left = sub_4A9630(n[0], n[1], x1, y1);
            float r = (float)sqrt((x1 - n[0]) * (x1 - n[0]) + (y1 - n[1]) * (y1 - n[1]));
            if (!target) {
                if (near_only) {
                    if (r - range < 0.0000001f)
                        goto found;
                } else if (r < 1.0f)
                    goto found;
            } else {
                if (obj->Dist_52B460(target) - range < 0.0000001f || r < 1.0f)
                    goto found;
            }
            if (cur_x >= min_x && cur_x <= max_x && cur_y >= min_y && cur_y <= max_y) {
found:
                if (path && !Trace_4A9710(obj, x0, y0, path, player, type)) {
                    path->count_0c = 0;
                    return 0;
                }
                if (dist)
                    *dist = (float)cost_fe18[cur_x * 255 + cur_y];
                return 1;
            }
            if (left < best.cost) {
                best.x = heap_4f61c[1].x;
                best.y = heap_4f61c[1].y;
                best.cost = left;
            }
            field_ce630++;
            heap_4f61c[1].x = heap_4f61c[heap_count_ce62c].x;
            heap_4f61c[1].y = heap_4f61c[heap_count_ce62c].y;
            heap_4f61c[1].cost = heap_4f61c[heap_count_ce62c].cost;
            heap_count_ce62c--;
            HeapDown(1);
            for (int i = 0, bit = 1; i < 8; i++, bit <<= 1) {
                switch (i) {
                    case 0: n[0]--; n[1]--; break;
                    case 1: n[0]++; break;
                    case 2: n[0]++; break;
                    case 3: n[1]++; break;
                    case 4: n[1]++; break;
                    case 5: n[0]--; break;
                    case 6: n[0]--; break;
                    case 7: n[1]--; break;
                }
                int from;
                if ((dir_14[TileIndex_4A83B0(cur_x, cur_y)] & 0xf8) == (unsigned char)field_ce634)
                    from = dir_14[TileIndex_4A83B0(cur_x, cur_y)] & 7;
                else
                    from = 8;
                if (g_path_skip_dirs_6536b0[from] & bit)
                    continue;
                if (n[0] < 0 || n[1] < 0 || n[0] >= field_04 || n[1] >= field_08)
                    continue;
                if (n[0] == x0 && n[1] == y0)
                    continue;
                int step = sub_4A9630(cur_x, cur_y, n[0], n[1]);
                int old = cost_fe18[TileIndex_4A83B0(cur_x, cur_y)];
                int from_left = sub_4A9630(cur_x, cur_y, x1, y1);
                int next_left = sub_4A9630(n[0], n[1], x1, y1);
                int total = old - from_left;
                step += next_left;
                total += step;
                unsigned char next_dir;
                if ((DIR_4A83B0(n[0], n[1]) & 0xf8) == (unsigned char)field_ce634)
                    next_dir = DIR_4A83B0(n[0], n[1]) & 7;
                else
                    next_dir = 0xff;
                if (next_dir < 8 && COST_4A83B0(n[0], n[1]) <= total)
                    continue;
                int** rows = g_object_manager_66db74->rows_1C;
                unsigned int cell = rows[n[1]][n[0]];
                int blocked = 0;
                if (cell & hard_mask)
                    blocked = 1;
                else {
                    switch (i) {
                        case 0:
                            if ((rows[n[1]][n[0] + 1] & hard_mask) || (rows[n[1] + 1][n[0]] & hard_mask))
                                blocked = 1;
                            break;
                        case 2:
                            if ((rows[n[1] + 1][n[0]] & hard_mask) || (rows[n[1]][n[0] - 1] & hard_mask))
                                blocked = 1;
                            break;
                        case 4:
                            if ((rows[n[1]][n[0] - 1] & hard_mask) || (rows[n[1] - 1][n[0]] & hard_mask))
                                blocked = 1;
                            break;
                        case 6:
                            if ((rows[n[1] - 1][n[0]] & hard_mask) || (rows[n[1]][n[0] + 1] & hard_mask))
                                blocked = 1;
                            break;
                    }
                }
                if (blocked) {
                    if (field_ce83c == -1 && field_ce840 == -1 && field_ce844 == -1)
                        continue;
                    unsigned char terrain = ((TPathMap_4A83B0*)field_0c)->rows_8e8c[n[1]][n[0]].terrain_05;
                    if (terrain != field_ce83c && terrain != field_ce840 && terrain != field_ce844)
                        continue;
                }
                char at_goal = 0;
                if ((n[0] == goal_x && n[1] == goal_y) || (n[0] >= min_x && n[0] <= max_x && n[1] >= min_y && n[1] <= max_y))
                    at_goal = 1;
                int tile_cost = 1;
                if (cell & soft_mask) {
                    if ((cell & 0x3f00) == 0x500) {
                        int gate_x, gate_y;
                        int open = 0;
                        if (obj->owner_0c->IsSelf_4AAEE0(cell >> 16)
                            && (((TPathMap_4A83B0*)field_0c)->rows_8e8c[n[1]][n[0]].flags_0b & 0x60)
                            && ((TPathMap_4A83B0*)field_0c)->Link_47CC40(n[0], n[1], &gate_x, &gate_y)) {
                            TPathTile_4A83B0* tile = &((TPathMap_4A83B0*)field_0c)->rows_8e8c[gate_y][gate_x];
                            for (int g = 0; g < tile->count_0d; g++) {
                                RGE_Static_Object* o = tile->units_14[g];
                                if (o->master_08->cls_16 == 0x27) {
                                    if (o->IsVisiblePlayer_2E0(obj->owner_0c->player_id) == 1)
                                        open = 1;
                                    break;
                                }
                            }
                        }
                        if (!open)
                            tile_cost = 0xfe;
                    } else {
                        if (!at_goal)
                            tile_cost = 0xfe;
                        if (at_goal == 1 && !target)
                            tile_cost = 0xfe;
                    }
                }
                if (tile_cost != 0xfe) {
                    RGE_Object_Manager* mg = g_object_manager_66db74;
                    switch (i) {
                        case 0:
                            if ((mg->rows_1C[n[1]][n[0] + 1] & soft_mask) || (mg->rows_1C[n[1] + 1][n[0]] & soft_mask))
                                tile_cost = 0xfe;
                            break;
                        case 2:
                            if ((mg->rows_1C[n[1] + 1][n[0]] & soft_mask) || (mg->rows_1C[n[1]][n[0] - 1] & soft_mask))
                                tile_cost = 0xfe;
                            break;
                        case 4:
                            if ((mg->rows_1C[n[1]][n[0] - 1] & soft_mask) || (mg->rows_1C[n[1] - 1][n[0]] & soft_mask))
                                tile_cost = 0xfe;
                            break;
                        case 6:
                            if ((mg->rows_1C[n[1] - 1][n[0]] & soft_mask) || (mg->rows_1C[n[1]][n[0] + 1] & soft_mask))
                                tile_cost = 0xfe;
                            break;
                    }
                }
                if (tile_cost != 0xfe && Blocked_4A9680(n[0], n[1], ids, id_count) == 1)
                    tile_cost = 0xfe;
                if (tile_cost != 0xfe) {
                    switch (i) {
                        case 0:
                            if (Blocked_4A9680(n[0] + 1, n[1], ids, id_count) == 1 || Blocked_4A9680(n[0], n[1] + 1, ids, id_count) == 1)
                                tile_cost = 0xfe;
                            break;
                        case 2:
                            if (Blocked_4A9680(n[0], n[1] + 1, ids, id_count) == 1 || Blocked_4A9680(n[0] - 1, n[1], ids, id_count) == 1)
                                tile_cost = 0xfe;
                            break;
                        case 4:
                            if (Blocked_4A9680(n[0] - 1, n[1], ids, id_count) == 1 || Blocked_4A9680(n[0], n[1] - 1, ids, id_count) == 1)
                                tile_cost = 0xfe;
                            break;
                        case 6:
                            if (Blocked_4A9680(n[0], n[1] - 1, ids, id_count) == 1 || Blocked_4A9680(n[0] + 1, n[1], ids, id_count) == 1)
                                tile_cost = 0xfe;
                            break;
                    }
                }
                if (field_ce83c != -1 ? tile_cost == 0xfe && ((TPathMap_4A83B0*)field_0c)->rows_8e8c[n[1]][n[0]].count_0d : tile_cost == 0xfe) {
                    if (type == -1)
                        continue;
                    int px = n[0] - 1;
                    if (px < 0)
                        px = 0;
                    char hit = 0;
                    for (; px <= n[0] + 1 && px < field_04 && hit == 0; px++) {
                        int py = n[1] - 1;
                        if (py < 0)
                            py = 0;
                        for (; py <= n[1] + 1 && py < field_08 && hit == 0; py++) {
                            int found_count = 0;
                            int id = field_10->FindObj_5EA2C0(player, type, px, py, &found_count, 0);
                            if (found_count > 0 && id == -1)
                                hit = 1;
                        }
                    }
                    if (hit == 1)
                        continue;
                }
                unsigned char cur_dir;
                if ((dir_14[TileIndex_4A83B0(cur_x, cur_y)] & 0xf8) == (unsigned char)field_ce634)
                    cur_dir = dir_14[TileIndex_4A83B0(cur_x, cur_y)] & 7;
                else
                    cur_dir = 0xff;
                if (i != cur_dir)
                    total++;
                if (at_goal == 1)
                    total = 0;
                if (next_dir < 8 && total >= COST_4A83B0(n[0], n[1]))
                    continue;
                COST_4A83B0(n[0], n[1]) = total;
                DIR_4A83B0(n[0], n[1]) = (i & 7) | field_ce634;
                HeapPush(n[0], n[1], total);
                if (at_goal == 1) {
                    if (path && !Trace_4A9710(obj, x0, y0, path, player, type)) {
                        path->count_0c = 0;
                        return 0;
                    }
                    if (dist)
                        *dist = (float)cost_fe18[cur_x * 255 + cur_y];
                    return 1;
                }
            }
            iter++;
        } while (heap_count_ce62c > 0);
        HeapPush(best.x, best.y, 0);
        if (path && !Trace_4A9710(obj, x0, y0, path, player, type)) {
            path->count_0c = 0;
            return 0;
        }
        if (dist)
            *dist = (float)best.cost;
        return 0;
    }
    if (dist)
        *dist = 0;
    if (path)
        path->count_0c = 0;
    return 0;
}
#endif

#pragma function(memset)
MATCH_FUNC(0x4A9630)
int __cdecl sub_4A9630(int a1, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    int result;
    __asm {
        push ebx
        push ecx
        push edx
        mov eax, a3
        mov ebx, a4
        mov ecx, a1
        mov edx, a2
        cmp eax, ecx
        jge l1
        xchg eax, ecx
    l1:
        cmp ebx, edx
        jge l2
        xchg ebx, edx
    l2:
        sub eax, ecx
        sub ebx, edx
        cmp eax, ebx
        jl l3
        sub eax, ebx
        xchg ebx, eax
        jmp l4
    l3:
        sub ebx, eax
    l4:
        and eax, 0xff
        shl ebx, 4
        mov eax, g_path_cost_table_66f64c[eax*4]
        add eax, ebx
        mov result, eax
        pop edx
        pop ecx
        pop ebx
    }
    return result;
#else
    if (a3 < a1) { int t = a1; a1 = a3; a3 = t; }
    if (a4 < a2) { int t = a2; a2 = a4; a4 = t; }
    int dx = a3 - a1;
    int dy = a4 - a2;
    int smaller = dx < dy ? dx : dy;
    int larger = dx < dy ? dy - dx : dx - dy;
    return g_path_cost_table_66f64c[smaller & 0xff] + (larger << 4);
#endif
}

#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A9680)
bool RGE_Path_Finder::Blocked_4A9680(int x, int y, int* ids, int n)
{
    PathTile_4A9680* tile = &(*(PathTile_4A9680***)(field_0c + 0x8e8c))[y][x];
    int count = tile->count;
    for (int i = 0; i < count; i++)
    {
        PathTileObj_4A9680* o = tile->list[i];
        if (*(float*)(o->master + 0x3c) > 0.0f)
        {
            int j;
            for (j = 0; j < n; j++)
                if (o->id == ids[j])
                    break;
            if (j >= n)
                return true;
        }
    }
    return false;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A9710)
bool C_vt6222D4_4A9710::Trace_4A9710(Obj_9710* obj, int x0, int y0, TPtList_4A6E60* path, int a5, int a6)
{
    if (!path)
        return false;
    path->count_0c = 0;
    path->field_1c = field_10->world_time_10;
    Pos_9710 pos;
    pos.x = cur_4f624.x;
    pos.y = cur_4f624.y;
    int x = pos.x;
    int y = pos.y;
    char dir;
    char prev = -1;
    unsigned char v = region_14[x * 255 + y];
    if ((v & 0xf8) == field_ce634)
        dir = v & 7;
    else
        dir = -1;
    P4_9710 p;
    p.x = x + 0.5f;
    p.y = y + 0.5f;
    p.z = obj->f40;
    Vector3 t;
    field_ce638 = 0;
    while (x0 != x || y0 != y)
    {
        if (dir != prev)
        {
            t.x = p.x; t.y = p.z; t.z = p.y;
            if (!path->PushFront_4A6F50((TPt12&)t))
                return false;
        }
        if (a6 != -1)
        {
            int lo = x - 1, hi = x + 1;
            if (lo < 0) { lo = 0; hi++; }
            else if (hi >= field_04) { lo--; hi = field_04 - 1; }
            int ylo = y - 1, yhi = y + 1;
            if (ylo < 0) { ylo = 0; yhi++; }
            else if (yhi >= field_08) { ylo--; yhi = field_08 - 1; }
            for (int i = lo; i <= hi && field_ce638 < 0x80; i++)
                for (int j = ylo; j <= yhi && field_ce638 < 0x80; j++)
                {
                    int cnt = 0;
                    int id = field_10->FindObj_5EA2C0(a5, a6, i, j, &cnt, 0);
                    if (id != -1)
                    {
                        list_ce63c[field_ce638] = id;
                        field_ce638++;
                    }
                }
        }
        switch ((unsigned char)dir)
        {
        case 0: pos.x++; pos.y++; break;
        case 1: pos.y++; break;
        case 2: pos.x--; pos.y++; break;
        case 3: pos.x--; break;
        case 4: pos.x--; pos.y--; break;
        case 5: pos.y--; break;
        case 6: pos.x++; pos.y--; break;
        case 7: pos.x++; break;
        }
        prev = dir;
        x = pos.x;
        y = pos.y;
        v = region_14[x * 255 + y];
        if ((v & 0xf8) == field_ce634)
            dir = v & 7;
        else
            dir = -1;
        p.x = x + 0.5f;
        p.y = y + 0.5f;
    }
    t.x = p.x; t.y = p.z; t.z = p.y;
    return path->PushFront_4A6F50((TPt12&)t) ? true : false;
}
#endif

// 0x4A9A00 — copy the ids collected by 0x4A9710 into `set` (cleared first,
// duplicates skipped). The original walks list[count]..list[0].
// Matched with AddUnique split into inline Contains/Grow(n) helpers shaped
// like T629C5CList's (sim/C_vt629C5C.hpp): the Grow boundary fixes ebx/edi.
MATCH_FUNC(0x4A9A00)
void RGE_Path_Finder::CopyIds_4A9A00(TIdSet_4A9A00* set)
{
    set->count_04 = 0;
    if (id_count_ce638 > 0)
        for (int i = id_count_ce638; i >= 0; i--)
            set->AddUnique(list_ce63c[i]);
}

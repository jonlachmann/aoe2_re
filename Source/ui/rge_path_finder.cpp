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
// 0x4A83B0 — A* tile search on the 255-wide tile grid from (sx, sy) to
// (gx, gy) for unit u (or to the target object's footprint): open list =
// binary heap at +0x4F61C (1-based, [0] = sentinel), per-tile best cost at
// +0xFE18 and arrival direction (tagged with the +0xCE634 generation) at
// +0x14. Neighbours are visited clockwise from the up-left one; corner steps
// need both orthogonal neighbours free (obstruction mask at 0x66DB74, then the
// 0x4A9680 tile objects); gates of the unit's player count as free. On
// success the path is traced back by 0x4A9710 and *len gets the cost; when the
// open list runs out (or the iteration budget) the closest tile is traced.
// WIP (ours 4736 vs 4732 bytes, distance 553; was 914): logic checked
// branch by branch (W9) and the block structure now follows the original:
// - HeapPush's sift-up walks two indices (k and its parent p, both halved per
//   step), not k/2 recomputed (fixed the loop shape).
// - The original keeps 0xFE in eax for the `blk != 0xfe` tests, so every
//   "bad" site is `mov eax,0xfe; mov [blk],eax; jmp checked`; VC6 only
//   registers the constant with enough store sites, so the fall-through sites
//   store per site and the jump sites share `bad`/`bad2` (mix found by a
//   site-by-site climb; all-shared or all-per-site are worse).
// - The gate search breaks out with `goto gateFound` (the loop exit falls
//   into the per-site store, the entry test shares `bad`), and the map is
//   re-read from +0x0C, not cached.
// - The mask2 corner cases load the second neighbour into v and share one
//   `v & mask2` test (the original's `mov edx,[..]; jmp; test ecx,edx`).
// - `if (n > 0) do {...} while (n > 0)` puts the exhausted block after found
//   like the original (`while (n > 0)` lays it out right after the loop).
// - Direction cases written out one per value (Rule 1): VC6 merges them back
//   but ny then gets its eax piece (`mov eax,[ny]; dec eax; mov [ny],eax`).
// - The current cost is read into g before the heuristic call (`g -= ...`);
//   the turn penalty and goal reset update nc itself.
// Remaining: `bad` lands after the Blocked call instead of right after the
// mask2 switch (case 0's first test keeps a per-site store); frame 0x474 vs
// 0x478 (one dword slot fewer) and the register/slot choices that follow:
// iter is ebx in ours (orig memory), cx stays in ebp so HeapDown's count CSE
// gets no register (orig: ebp), c2 shares a slot with nidx in the original,
// nc's last piece is ecx in the original (ours `inc [nc]`).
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
// WIP: 541 instructions differ (was 553; permute: field ptr fp1=&u->master_08, decl reorders, comm swap field_0c+0x8e8c, swapped heap/dx/dy and cx/nx/cy/ny/ex/ey decl order, ++nx, compound bit<<1, comm swap ==; rejected candidate 450 that moved v=dir_14[idx] after use (used outer v=dir_14[nidx]) and cost write before check; restored add block). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0x478 vs 0x474 = codegen: frame size, ours one dword slot fewer
// WIP: 510 instructions differ (was 541; permute: restored original nidx/nc and xlo/xhi order and repaired invalid add-block cost/v swap; kept valid idx-before-heap and g-before-step order; cleaned neutral y decl order, compound expands, parens, fp2/fp3 temps, and mask comm). Left: register/scheduling differences.
// WIP: 500 instructions differ (was 510; permute: kept iter/field increment swap, xlo/xhi decl order, and hc-before-ex order for gain; removed neutral tmp1 temp, restored ii increment and field postincrement). Left: register/scheduling differences.
// slots 2026-12-18 (orig frame 0x478, ours 0x474): the original increments
// field_ce630 right before the heap pop and iter at the end of the outer loop
// (the permuter's swap; restoring it: 446 -> 455) and stores iter = 0 as an
// immediate before the sqrt (iter never in a register; ours gets an ebx piece at
// prio -7, `int iter = 0` before d: 449). The missing dword not found yet.
// 2026-12-21 wave 5 (446 -> 396, scripted namesub2): `int ym = ny - 1;` named at the top of the
// neighbour block and used for the case-4 `v = rows_1C[ny - 1][nx]` read (the other ny - 1 sites: no gain).
// Then no `m = tobj->master_08` local (tobj->master_08 at its three uses, scripted unname.py): 396 -> 394;
// dropping the permuter's fp1 slot pointer costs 2 (kept).
// 2026-12-21 wave 6 (394 -> 385): accgreedy: the FindObj_5EA2C0 world read through an accessor.
static inline RGE_Game_World* W4A83B0(RGE_Path_Finder* p) { return p->field_10; }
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
// 2026-12-22 wave 7 (385 -> 382): the tile-count `cnt` and the FindObj out-count `cnt` as one function-scope
// local (C7/t/scopex.py greedy over declaration hoists/sinks/block wraps; no other edit helped).
// 2026-12-23 wave 11 (382 -> 333): searched moves of independent locals/stores (goalY before xhi, iter before the heap
// stores, step before the cost read) and one `||` for the two found tests.
// 2026-12-23 wave 12 (333 -> 322): rewritten blind from the listing; the step cost is summed from separate locals (step, old,
// hc, hn), and the diagonal switches set blk = 0xfe with one test after them, which VC6 threads away. About 25000 joint
// variants. Rejected: 304 with `gate = 0` and a null test, 305 with units_14[g] read again after the loop (the original
// does neither). Left: the frame is 4 bytes short (139 with stack offsets masked at 328), and the original pushes nx/ny
// (ebx, eax) for the first estimate of an iteration where cx/cy (ebp, edi) are pushed here.
WIP_FUNC(0x4A83B0)
unsigned char RGE_Path_Finder::Find_4A83B0(int sx, int sy, int gx, int gy, RGE_Static_Object* u, float r, PTRINT target,
                                           float* len, int a9, int a10, TPtList_4A6E60* path, char a12)
{
    if (!u) {
        if (path)
            path->count_0c = 0;
        if (len)
            *len = 0;
        return 0;
    }
    if (!(sx >= 0 && sy >= 0 && sx <= field_04 && sy <= field_04 && gx >= 0 && gy >= 0 && gx <= field_04 &&
          gy <= field_04)) {
        if (len)
            *len = 0;
        if (path)
            path->count_0c = 0;
        return 0;
    }
    RGE_Static_Object* tobj = 0;
    if (target != -1)
        tobj = (RGE_Static_Object*)field_10->GetObject_5EA420(target);
    int goalX = gx;
    int goalY = gy;
    int xhi = gx;
    int xlo = gx;
    int yhi = gy;
    int ylo = gy;
    if (tobj) {
        if (u->Dist_52B460(tobj) <= r) {
            if (len)
                *len = 0;
            if (path)
                path->count_0c = 0;
            return 1;
        }
        goalX = (int)tobj->world_x_38;
        goalY = (int)tobj->world_y_3c;
        xlo = (int)(tobj->world_x_38 - tobj->master_08->radius_x_34);
        ylo = (int)(tobj->world_y_3c - tobj->master_08->radius_y_38);
        xhi = (int)(tobj->world_x_38 + tobj->master_08->radius_x_34 - 0.01f);
        yhi = (int)(tobj->master_08->radius_y_38 + tobj->world_y_3c - 0.01f);
    }
    if (r > 1.0f && !tobj) {
        int dx = gx - sx;
        int dy = gy - sy;
        if ((float)sqrt((double)(dx * dx + dy * dy)) < r) {
            if (len)
                *len = 0;
            if (path)
                path->count_0c = 0;
            return 1;
        }
    }
    if (u->GetSpeed_48E2D0() == 0.0f && u->master_08->id_10 != 0x2a) {
        if (len)
            *len = 0;
        if (path)
            path->count_0c = 0;
        return 0;
    }
    unsigned int mask1 =
        g_object_manager_66db74->Mask_49C070((float*)field_10->tbl_60[u->master_08->terrain_table_6E]) ^ 0xff;
    unsigned int mask2 =
        (g_object_manager_66db74->Mask_49C070((float*)field_10->tbl_60[u->master_08->terrain_table_6E]) ^ 0xff) |
        0x4000;
    id_count_ce638 = 0;
    int ids[255];
    int nids = 1;
    ids[0] = u->id_04;
    if (tobj)
        ids[nids++] = tobj->id_04;
    if (u->group_id_78 == -1) {
        for (int ii = 0; ii < u->id_list_count_60 && nids < 255; ii++) {
            RGE_Static_Object* o = (RGE_Static_Object*)field_10->GetObject_5EA420(u->id_list_5c[ii]);
            if (o && o->id_04 != u->id_04 && (o->M_48E300() == 1 || o->Moving_48F7F0() == 1))
                ids[nids++] = o->id_04;
        }
    }
    if (u->group_id_78 != -1) {
        TPathGroup_4A83B0* grp = (TPathGroup_4A83B0*)field_10->FindEffect_5EB0F0(u->group_id_78);
        if (grp) {
            int* q = grp->ids_d8;
            for (int jj = 0; jj < grp->count_d0 && nids < 255; jj++)
                if (q[jj] != u->id_04)
                    ids[nids++] = q[jj];
        }
    }
    if ((unsigned char)field_ce634 >= 0xf0) {
        field_ce634 = 0;
        memset(dir_14, 0xff, 0xfe01);
    } else
        field_ce634 += 8;
    heap_count_ce62c = 1;
    field_ce630 = 0;
    TPathNode_4A83B0 best;
    best.cost = sub_4A9630(sx, sy, gx, gy);
    best.x = sx;
    best.y = sy;
    cost_fe18[sx * 255 + sy] = best.cost;
    heap_4f61c[1].cost = best.cost;
    heap_4f61c[1].x = sx;
    heap_4f61c[1].y = sy;
    heap_4f61c[0].cost = -2000000000;
    int ex = gx - sx;
    int ey = gy - sy;
    int dist = (int)sqrt((double)(ex * ex + ey * ey));
    int iter = 0;
    int budget = dist * g_path_search_budget_64d4c8 / 100;
    if (u->owner_0c->Get_48F970() == 1)
        budget = dist * 2500 / 100;
    int cx, cy, nx, ny;
    int nidx;
    int cnt;
    if (heap_count_ce62c > 0) {
        do {
            if (g_path_search_budget_64d4c8 != -1 && iter > budget)
                break;
            if (iter > 20000)
                break;
            cx = heap_4f61c[1].x;
            cy = heap_4f61c[1].y;
            nx = cx;
            ny = cy;
            int h = sub_4A9630(nx, ny, gx, gy);
            int cdx = nx - gx;
            int cdy = ny - gy;
            float cd = (float)sqrt((double)(cdx * cdx + cdy * cdy));
            if (!tobj) {
                if (a12 ? cd - r < 1e-7f : cd < 1.0f)
                    goto found;
            } else if (u->Dist_52B460(tobj) - r < 1e-7f || cd < 1.0f)
                goto found;
            if ((cx >= xlo && cx <= xhi && cy >= ylo && cy <= yhi))
                goto found;
            if (best.cost > h) {
                best.cost = h;
                best.x = heap_4f61c[1].x;
                best.y = heap_4f61c[1].y;
            }
            field_ce630++;
            heap_4f61c[1].x = heap_4f61c[heap_count_ce62c].x;
            heap_4f61c[1].y = heap_4f61c[heap_count_ce62c].y;
            heap_4f61c[1].cost = heap_4f61c[heap_count_ce62c].cost;
            --heap_count_ce62c;
            HeapDown(1);
            int dir, bit;
            for (dir = 0, bit = 1; dir < 8; dir++, bit <<= 1) {
                switch (dir) {
                case 0:
                    nx--;
                    ny--;
                    break;
                case 1:
                case 2:
                    nx++;
                    break;
                case 3:
                case 4:
                    ny++;
                    break;
                case 5:
                case 6:
                    nx--;
                    break;
                case 7:
                    ny--;
                    break;
                }
                int from;
                {
                    unsigned char v = dir_14[cx * 255 + cy];
                    if ((v & 0xf8) == (unsigned char)field_ce634)
                        from = v & 7;
                    else
                        from = 8;
                }
                if (g_path_skip_dirs_6536b0[from] & bit)
                    continue;
                if (nx < 0 || ny < 0 || nx >= field_04 || ny >= field_08)
                    continue;
                if (nx == sx && ny == sy)
                    continue;
                int step = sub_4A9630(cx, cy, nx, ny);
                int old = cost_fe18[cx * 255 + cy];
                int hc = sub_4A9630(cx, cy, gx, gy);
                int hn = sub_4A9630(nx, ny, gx, gy);
                int nc = old - hc + (step + hn);
                nidx = nx * 255 + ny;
                unsigned char okD = (dir_14[nidx] & 0xf8) == (unsigned char)field_ce634 ? dir_14[nidx] & 7 : 0xff;
                if (okD < 8 && cost_fe18[nidx] <= nc)
                    continue;
                unsigned int m = g_object_manager_66db74->rows_1C[ny][nx];
                if (m & mask1)
                    goto terr;
                switch (dir) {
                case 0:
                    if ((g_object_manager_66db74->rows_1C[ny][nx + 1] & mask1) ||
                        (g_object_manager_66db74->rows_1C[ny + 1][nx] & mask1)) {
                        goto terr;
                    }
                    break;
                case 2:
                    if ((g_object_manager_66db74->rows_1C[ny + 1][nx] & mask1) ||
                        (g_object_manager_66db74->rows_1C[ny][nx - 1] & mask1)) {
                        goto terr;
                    }
                    break;
                case 4:
                    if ((g_object_manager_66db74->rows_1C[ny][nx - 1] & mask1) ||
                        (g_object_manager_66db74->rows_1C[ny - 1][nx] & mask1)) {
                        goto terr;
                    }
                    break;
                case 6:
                    if ((g_object_manager_66db74->rows_1C[ny - 1][nx] & mask1) ||
                        (g_object_manager_66db74->rows_1C[ny][nx + 1] & mask1)) {
                        goto terr;
                    }
                    break;
                }
                goto clear;
            terr: {
                if (field_ce83c == -1 && field_ce840 == -1 && field_ce844 == -1)
                    continue;
                unsigned char tt = ((TPathMap_4A83B0*)field_0c)->rows_8e8c[ny][nx].terrain_05;
                if (tt != field_ce83c && tt != field_ce840 && tt != field_ce844)
                    continue;
            }
            clear:;
                char atGoal = 0;
                if ((nx == goalX && ny == goalY) || (nx >= xlo && nx <= xhi && ny >= ylo && ny <= yhi))
                    atGoal = 1;
                int blk = 1;
                if (m & mask2) {
                    if ((m & 0x3f00) == 0x500) {
                        if (!u->owner_0c->IsSelf_4AAEE0(m >> 16)) {
                            blk = 0xfe;
                            goto checked;
                        }
                        if (!(((TPathMap_4A83B0*)field_0c)->rows_8e8c[ny][nx].flags_0b & 0x60)) {
                            blk = 0xfe;
                            goto checked;
                        }
                        int ox, oy;
                        if (!((TPathMap_4A83B0*)field_0c)->Link_47CC40(nx, ny, &ox, &oy)) {
                            blk = 0xfe;
                            goto checked;
                        }
                        TPathTile_4A83B0* tile = &((TPathMap_4A83B0*)field_0c)->rows_8e8c[oy][ox];
                        int n = tile->count_0d;
                        RGE_Static_Object* gate;
                        int g;
                        for (g = 0; g < n; g++) {
                            gate = tile->units_14[g];
                            if (gate->master_08->cls_16 == 0x27)
                                goto gateFound;
                        }
                        blk = 0xfe;
                        goto checked;
                    gateFound:
                        if (gate->IsVisiblePlayer_2E0(u->owner_0c->player_id) != 1) {
                            blk = 0xfe;
                            goto checked;
                        }
                    } else {
                        if (!atGoal) {
                            blk = 0xfe;
                            goto checked;
                        }
                        if (atGoal == 1 && !tobj) {
                            blk = 0xfe;
                            goto checked;
                        }
                    }
                }
                switch (dir) {
                case 0:
                    if ((g_object_manager_66db74->rows_1C[ny][nx + 1] & mask2) ||
                        (g_object_manager_66db74->rows_1C[ny + 1][nx] & mask2)) {
                        blk = 0xfe;
                    }
                    break;
                case 2:
                    if ((g_object_manager_66db74->rows_1C[ny + 1][nx] & mask2) ||
                        (g_object_manager_66db74->rows_1C[ny][nx - 1] & mask2)) {
                        blk = 0xfe;
                    }
                    break;
                case 4:
                    if ((g_object_manager_66db74->rows_1C[ny][nx - 1] & mask2) ||
                        (g_object_manager_66db74->rows_1C[ny - 1][nx] & mask2)) {
                        blk = 0xfe;
                    }
                    break;
                case 6:
                    if ((g_object_manager_66db74->rows_1C[ny - 1][nx] & mask2) ||
                        (g_object_manager_66db74->rows_1C[ny][nx + 1] & mask2)) {
                        blk = 0xfe;
                    }
                    break;
                }
                if (blk == 0xfe)
                    goto checked;
                if (Blocked_4A9680(nx, ny, ids, nids) == 1) {
                    blk = 0xfe;
                    goto checked;
                }
                switch (dir) {
                case 0:
                    if (Blocked_4A9680(nx + 1, ny, ids, nids) == 1 || Blocked_4A9680(nx, ny + 1, ids, nids) == 1) {
                        blk = 0xfe;
                        goto checked;
                    }
                    break;
                case 2:
                    if (Blocked_4A9680(nx, ny + 1, ids, nids) == 1 || Blocked_4A9680(nx - 1, ny, ids, nids) == 1) {
                        blk = 0xfe;
                        goto checked;
                    }
                    break;
                case 4:
                    if (Blocked_4A9680(nx - 1, ny, ids, nids) == 1 || Blocked_4A9680(nx, ny - 1, ids, nids) == 1) {
                        blk = 0xfe;
                        goto checked;
                    }
                    break;
                case 6:
                    if (Blocked_4A9680(nx, ny - 1, ids, nids) == 1 || Blocked_4A9680(nx + 1, ny, ids, nids) == 1) {
                        blk = 0xfe;
                        goto checked;
                    }
                    break;
                }
            checked:;
                if (field_ce83c != -1 ? (blk == 0xfe && ((TPathMap_4A83B0*)field_0c)->rows_8e8c[ny][nx].count_0d != 0)
                                      : blk == 0xfe) {
                    if (a10 == -1)
                        continue;
                    char found = 0;
                    int ox1;
                    ox1 = nx - 1;
                    if (ox1 < 0)
                        ox1 = 0;
                    for (; ox1 <= nx + 1; ox1++) {
                        if (ox1 < field_04 && !found) {
                            int oy1;
                            oy1 = ny - 1;
                            if (oy1 < 0)
                                oy1 = 0;
                            for (; oy1 <= ny + 1; oy1++) {
                                if (oy1 < field_08 && !found) {
                                    cnt = 0;
                                    int fo = field_10->FindObj_5EA2C0(a9, a10, ox1, oy1, &cnt, 0);
                                    if (cnt > 0 && fo == -1)
                                        found = 1;
                                }
                            }
                        }
                    }
                    if (found == 1)
                        continue;
                }
                unsigned char pd =
                    (dir_14[cx * 255 + cy] & 0xf8) == (unsigned char)field_ce634 ? dir_14[cx * 255 + cy] & 7 : 0xff;
                if (dir != pd)
                    nc++;
                if (atGoal == 1)
                    nc = 0;
                if (okD < 8 && nc >= cost_fe18[nidx])
                    continue;
                cost_fe18[nidx] = nc;
                dir_14[nidx] = (dir & 7) | field_ce634;
                HeapPush(nx, ny, nc);
                if (atGoal == 1) {
                    if (path && !Trace_4A9710(u, sx, sy, path, a9, a10)) {
                        path->count_0c = 0;
                        return 0;
                    }
                    if (len)
                        *len = (float)cost_fe18[cx * 255 + cy];
                    return 1;
                }
            }
            iter++;
        } while (heap_count_ce62c > 0);
    }
    goto fail;
found: {
    if (path && !Trace_4A9710(u, sx, sy, path, a9, a10)) {
        path->count_0c = 0;
        return 0;
    }
    if (len)
        *len = (float)cost_fe18[cx * 255 + cy];
    return 1;
}
fail:;
    HeapPush(best.x, best.y, 0);
    if (path && !Trace_4A9710(u, sx, sy, path, a9, a10)) {
        path->count_0c = 0;
        return 0;
    }
    if (len)
        *len = (float)best.cost;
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

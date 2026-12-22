#include "C_vt6222D4.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "ui/C_cluster_494560.hpp"

#pragma intrinsic(memset)

// The global object at 0x66FA50 is a RGE_Path_Finder instance (0x4A8240 writes its
// vtable pointer 0x6222D4 and its own fields). 0x4A76E0 constructs it with five
// constant arguments.
MATCH_FUNC(0x4A76E0)
void sub_4A76E0()
{
    ((RGE_Path_Finder*)0x66fa50)->Hook_4A8240(0xff, 0xff, 0, 0, 0);
}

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
extern RGE_Object_Manager* g_object_manager_66db74;
extern int g_64d4c8;              // search budget percentage (-1 = unlimited)
extern unsigned int g_6536b0[9];  // directions to skip per arrival direction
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
    int vtbl_00;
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

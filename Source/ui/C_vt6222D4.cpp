#include "C_vt6222D4.hpp"
#include "matched_mem.h"
#include "ui/C_cluster_494560.hpp"

#pragma intrinsic(memset)

// The global object at 0x66FA50 is a C_vt6222D4 instance (0x4A8240 writes its
// vtable pointer 0x6222D4 and its own fields). 0x4A76E0 constructs it with five
// constant arguments.
MATCH_FUNC(0x4A76E0)
void sub_4A76E0()
{
    ((C_vt6222D4*)0x66fa50)->Hook_4A8240(0xff, 0xff, 0, 0, 0);
}

// 0x4A8240 — five-argument constructor. It stores a3 at +0xCE848, writes the
// vtable pointer and the -1/0 field block, runs the 0x4A8320 initializer with
// (a1,a2,a4,a5), seeds the +0xCE83C/-840/-844 sentinels and fills the
// 0x66F64C..0x66FA4C 256-entry table with the scaled float sequence.
// Matched once the table was indexed directly (VC6 strength-reduces the index
// to the edi pointer compare and spills the counter to the dead a3 slot); a
// cached `int* dst` local put the counter in a register instead.
MATCH_FUNC(0x4A8240)
C_vt6222D4* C_vt6222D4::Hook_4A8240(int a1, int a2, int a3, int a4, int a5)
{
    field_ce848 = a3;
    vtbl_00 = 0x6222d4;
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
        ((int*)ADDR(0x66f64c))[i] = (int)((float)i * *(float*)ADDR(0x6222d0)
            * *(float*)ADDR(0x6201ec) + *(float*)ADDR(0x61c588));
    return this;
}



MATCH_FUNC(0x4A82F0)
C_vt6222D4* C_vt6222D4::D_4A82F0(int flags)
{
    SetVt_4A8310();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4A8310)
void C_vt6222D4::SetVt_4A8310()
{
    vtbl_00 = 0x6222d4;
}

// 0x4A8320 — initializer: store the passed extent/step pair, derive +4/+8 from
// the optional subobject (a3), then clear the three regions and set the tail.
MATCH_FUNC(0x4A8320)
bool C_vt6222D4::Init_4A8320(int a1, int a2, int a3, int a4)
{
    field_0c = a3;
    field_10 = a4;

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
class TPathUnit_4A83B0 {
public:
    V83(00) V83(01) V83(02) V83(03) V83(04) V83(05) V83(06) V83(07) V83(08) V83(09) V83(0a) V83(0b)
    V83(0c) V83(0d) V83(0e) V83(0f) V83(10) V83(11) V83(12) V83(13) V83(14) V83(15) V83(16) V83(17)
    V83(18) V83(19) V83(1a) V83(1b) V83(1c) V83(1d) V83(1e) V83(1f) V83(20) V83(21) V83(22) V83(23)
    V83(24) V83(25) V83(26) V83(27) V83(28) V83(29) V83(2a) V83(2b) V83(2c) V83(2d) V83(2e) V83(2f)
    V83(30) V83(31) V83(32) V83(33) V83(34) V83(35) V83(36) V83(37) V83(38) V83(39) V83(3a) V83(3b)
    V83(3c) V83(3d) V83(3e) V83(3f) V83(40) V83(41) V83(42) V83(43) V83(44) V83(45)
    virtual float V_118();        // +0x118 speed
    V83(47) V83(48) V83(49) V83(4a) V83(4b) V83(4c) V83(4d) V83(4e) V83(4f) V83(50) V83(51) V83(52)
    virtual unsigned char V_14c(); // +0x14C
    V83(54) V83(55) V83(56) V83(57) V83(58) V83(59) V83(5a) V83(5b) V83(5c) V83(5d) V83(5e) V83(5f)
    V83(60) V83(61) V83(62) V83(63) V83(64) V83(65) V83(66) V83(67) V83(68) V83(69) V83(6a) V83(6b)
    V83(6c) V83(6d) V83(6e) V83(6f) V83(70) V83(71) V83(72) V83(73) V83(74) V83(75) V83(76) V83(77)
    V83(78) V83(79) V83(7a) V83(7b) V83(7c) V83(7d) V83(7e) V83(7f) V83(80) V83(81) V83(82) V83(83)
    V83(84) V83(85) V83(86) V83(87) V83(88) V83(89) V83(8a) V83(8b) V83(8c) V83(8d) V83(8e) V83(8f)
    V83(90) V83(91) V83(92) V83(93) V83(94) V83(95) V83(96) V83(97) V83(98) V83(99) V83(9a) V83(9b)
    V83(9c) V83(9d) V83(9e) V83(9f) V83(a0) V83(a1) V83(a2)
    virtual int V_28c();          // +0x28C
    V83(a4) V83(a5) V83(a6) V83(a7) V83(a8) V83(a9) V83(aa) V83(ab) V83(ac) V83(ad) V83(ae) V83(af)
    V83(b0) V83(b1) V83(b2) V83(b3) V83(b4) V83(b5) V83(b6) V83(b7)
    virtual int V_2e0(int a);     // +0x2E0
    int id_04;                    // +0x04
    C_vt621200* master_08; // +0x08
    C_vt622368* owner_0c;  // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x5c - 0x40];
    int* list_5c;                 // +0x5C
    int count_60;                 // +0x60
    char pad_64[0x78 - 0x64];
    int group_78;                 // +0x78
    float Dist_52B460(TPathUnit_4A83B0* o);
};
#undef V83
struct TPathTile_4A83B0 {         // 0x1C-byte map tile
    char pad_00[5];
    unsigned char terrain_05;     // +0x05
    char pad_06[0xb - 6];
    unsigned char flags_0b;       // +0x0B
    char pad_0c;
    unsigned char count_0d;       // +0x0D
    char pad_0e[0x14 - 0xe];
    TPathUnit_4A83B0** units_14;  // +0x14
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
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_cluster_49B030.hpp"
#include "app/S48F970Get.hpp"
#include <math.h>
extern C_cluster_49B030* g_66db74;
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
WIP_FUNC(0x4A83B0)
unsigned char C_vt6222D4::Find_4A83B0(int sx, int sy, int gx, int gy, TPathUnit_4A83B0* u, float r,
                                      int target, float* len, int a9, int a10,
                                      TPtList_4A6E60* path, char a12)
{
    if (!u) {
        if (path)
            path->count_0c = 0;
        if (len)
            *(int*)len = 0;
        return 0;
    }
    if (sx < 0 || sy < 0 || sx > field_04 || sy > field_04
        || gx < 0 || gy < 0 || gx > field_04 || gy > field_04)
        goto fail;
    {
    C_vt621200** fp1 = &u->master_08;
    TPathUnit_4A83B0* tobj = 0;
    if (target != -1)
        tobj = ((TPathUnit_4A83B0*)((C_vt62D238*)field_10)->GetObject_5EA420(target));
    int goalX = gx;
    int xhi = gx;
    int goalY = gy;
    int xlo = gx;
    int ylo = gy;
    int yhi = gy;
    if (tobj) {
        if (u->Dist_52B460(tobj) <= r) {
            if (len)
                *len = 0.0f;
            if (path)
                path->count_0c = 0;
            return 1;
        }
        goalX = (int)tobj->x_38;
        goalY = (int)tobj->y_3c;
        C_vt621200* m = tobj->master_08;
        xlo = (int)(tobj->x_38 - m->radius_x_34);
        ylo = (int)(tobj->y_3c - m->radius_y_38);
        xhi = (int)(tobj->x_38 + tobj->master_08->radius_x_34 - 0.01f);
        yhi = (int)(m->radius_y_38 + tobj->y_3c - 0.01f);
    }
    if (r > 1.0f && !tobj) {
        int dx = gx - sx;
        int dy = gy - sy;
        if ((float)sqrt((double)(dy * dy + dx * dx)) < r) {
            if (len)
                *len = 0.0f;
            if (path)
                path->count_0c = 0;
            return 1;
        }
    }
    if (u->V_118() == 0.0f && (*fp1)->id_10 != 0x2a) {
        if (len)
            *(int*)len = 0;
        if (path)
            path->count_0c = 0;
        return 0;
    }
    int mask1 = g_66db74->Mask_49C070(((float**)((C_vt62D238*)field_10)->tbl_60)[(*fp1)->terrain_table_6E]) ^ 0xff;
    int mask2 = (g_66db74->Mask_49C070(((float**)((C_vt62D238*)field_10)->tbl_60)[(*fp1)->terrain_table_6E]) ^ 0xff) | 0x4000;
    id_count_ce638 = 0;
    int ids[255];
    ids[0] = u->id_04;
    int nids = 1;
    if (tobj) {
        ids[1] = tobj->id_04;
        nids = 2;
    }
    int i;
    if (u->group_78 == -1) {
        for (i = 0; i < u->count_60 && nids < 0xff; i++) {
            TPathUnit_4A83B0* o = ((TPathUnit_4A83B0*)((C_vt62D238*)field_10)->GetObject_5EA420(u->list_5c[i]));
            if (o && o->id_04 != u->id_04 && (o->V_14c() == 1 || o->V_28c() == 1)) {
                ids[nids] = o->id_04;
                nids++;
            }
        }
    }
    if (u->group_78 != -1) {
        TPathGroup_4A83B0* grp = ((TPathGroup_4A83B0*)((C_vt62D238*)field_10)->FindEffect_5EB0F0(u->group_78));
        if (grp) {
            int* gids = grp->ids_d8;
            for (i = 0; i < grp->count_d0 && nids < 0xff; i++, gids++) {
                if (*gids != u->id_04) {
                    ids[nids] = *gids;
                    nids++;
                }
            }
        }
    }
    if ((unsigned char)field_ce634 >= 0xf0) {
        field_ce634 = 0;
        memset(dir_14, 0xff, 0xfe01);
    } else {
        field_ce634 += 8;
    }
    heap_count_ce62c = 1;
    field_ce630 = 0;
    int h = sub_4A9630(sx, sy, gx, gy);
    TPathNode_4A83B0 best;
    best.cost = h;
    best.y = (unsigned char)sy;
    best.x = (unsigned char)sx;
    cost_fe18[sx * 255 + sy] = h;
    heap_4f61c[1].cost = h;
    heap_4f61c[1].y = (unsigned char)sy;
    int dx = gx - sx;
    heap_4f61c[1].x = (unsigned char)sx;
    int dy = gy - sy;
    heap_4f61c[0].cost = -2000000000;
    int d = (int)sqrt((double)(dy * dy + dx * dx));
    int iter = 0;
    int budget = d * g_64d4c8 / 100;
    if (((S48F970Get*)u->owner_0c)->Get_48F970() == 1)
        budget = d * 2500 / 100;
    int cx, cy;
    if (heap_count_ce62c > 0) do {
        if (g_64d4c8 != -1 && iter > budget)
            break;
        if (iter > 20000)
            break;
        cx = heap_4f61c[1].x;
        int nx = cx;
        cy = heap_4f61c[1].y;
        int ny = cy;
        int ey = gy - cy;
        int hc = sub_4A9630(cx, cy, gx, gy);
        int ex = gx - cx;
        float dist = (float)sqrt((double)(ex * ex + ey * ey));
        if (!tobj) {
            if (a12) {
                if (dist - r < 1e-7f)
                    goto found;
            } else if (dist < 1.0f)
                goto found;
        } else {
            if (u->Dist_52B460(tobj) - r < 1e-7f)
                goto found;
            if (dist < 1.0f)
                goto found;
        }
        if (cx >= xlo && cx <= xhi && cy >= ylo && cy <= yhi)
            goto found;
        if (hc < best.cost) {
            best.x = heap_4f61c[1].x;
            best.y = heap_4f61c[1].y;
            best.cost = hc;
        }
        int idx = cx * 255 + cy;
        {
            int n = heap_count_ce62c;
            heap_4f61c[1].x = heap_4f61c[n].x;
            heap_4f61c[1].y = heap_4f61c[n].y;
            heap_4f61c[1].cost = heap_4f61c[n].cost;
            heap_count_ce62c = n - 1;
            HeapDown(1);
        }
        iter++;
        int dir = 0;
        int bit = 1;
        do {
            switch (dir) {
            case 0:
                nx--;
                ny--;
                break;
            case 1:
                nx++;
                break;
            case 2:
                ++nx;
                break;
            case 3:
                ny++;
                break;
            case 4:
                ny++;
                break;
            case 5:
                nx--;
                break;
            case 6:
                nx--;
                break;
            case 7:
                ny--;
                break;
            }
            {
            unsigned char v = dir_14[idx];
            int from;
            if ((unsigned char)field_ce634 == (v & 0xf8))
                from = v & 7;
            else
                from = 8;
            if (bit & g_6536b0[from])
                goto next;
            }
            if (nx < 0 || ny < 0 || nx >= field_04 || ny >= field_08)
                goto next;
            if (nx == sx && ny == sy)
                goto next;
            {
            int g = cost_fe18[idx];
            int step = sub_4A9630(cx, cy, nx, ny);
            g -= sub_4A9630(cx, cy, gx, gy);
            int nidx = nx * 255 + ny;
            int nc = step + sub_4A9630(nx, ny, gx, gy) + g;
            unsigned char nd;
            unsigned char v = dir_14[nidx];
            if ((unsigned char)field_ce634 == (v & 0xf8))
                nd = v & 7;
            else
                nd = 0xff;
            if (nd < 8 && cost_fe18[nidx] <= nc)
                goto next;
            int* row = g_66db74->rows_1C[ny];
            unsigned int cell = row[nx];
            if (!(mask1 & cell)) {
                switch (dir) {
                case 0:
                    if ((row[nx + 1] & mask1) || (g_66db74->rows_1C[ny + 1][nx] & mask1))
                        goto blocked;
                    break;
                case 2:
                    if ((g_66db74->rows_1C[ny + 1][nx] & mask1) || (row[nx - 1] & mask1))
                        goto blocked;
                    break;
                case 4:
                    if ((row[nx - 1] & mask1) || (g_66db74->rows_1C[ny - 1][nx] & mask1))
                        goto blocked;
                    break;
                case 6:
                    if ((g_66db74->rows_1C[ny - 1][nx] & mask1) || (row[nx + 1] & mask1))
                        goto blocked;
                    break;
                }
            } else {
            blocked:
                if (field_ce83c == -1 && field_ce840 == -1 && field_ce844 == -1)
                    goto next;
                unsigned char tt = (*(TPathTile_4A83B0***)(0x8e8c + field_0c))[ny][nx].terrain_05;
                if (tt != field_ce83c && tt != field_ce840 && tt != field_ce844)
                    goto next;
            }
            char atGoal = 0;
            if ((nx == goalX && ny == goalY)
                || (nx >= xlo && nx <= xhi && ny >= ylo && ny <= yhi))
                atGoal = 1;
            int blk = 1;
            if (mask2 & cell) {
                if ((cell & 0x3f00) == 0x500) {
                    if (!u->owner_0c->IsSelf_4AAEE0(cell >> 16))
                        goto bad;
                    if (!(((TPathMap_4A83B0*)field_0c)->rows_8e8c[ny][nx].flags_0b & 0x60))
                        goto bad;
                    int ox, oy;
                    if (!((TPathMap_4A83B0*)field_0c)->Link_47CC40(nx, ny, &ox, &oy))
                        goto bad;
                    TPathTile_4A83B0* tile = &((TPathMap_4A83B0*)field_0c)->rows_8e8c[oy][ox];
                    int q;
                    int cnt = tile->count_0d;
                    TPathUnit_4A83B0* gate;
                    for (q = 0; q < cnt; q++) {
                        gate = tile->units_14[q];
                        if (gate->master_08->cls_16 == 0x27)
                            goto gateFound;
                    }
                    { blk = 0xfe; goto checked; }
                gateFound:
                    if (gate->V_2e0(u->owner_0c->player_id) != 1)
                        { blk = 0xfe; goto checked; }
                } else {
                    if (!atGoal)
                        goto bad;
                    if (atGoal == 1 && !tobj)
                        { blk = 0xfe; goto checked; }
                }
            }
            {
            unsigned int v;
            switch (dir) {
            case 0:
                if (g_66db74->rows_1C[ny][nx + 1] & mask2)
                    { blk = 0xfe; goto checked; }
                v = g_66db74->rows_1C[ny + 1][nx];
                break;
            case 2:
                if (g_66db74->rows_1C[ny + 1][nx] & mask2)
                    goto bad;
                v = g_66db74->rows_1C[ny][nx - 1];
                break;
            case 4:
                if (g_66db74->rows_1C[ny][nx - 1] & mask2)
                    goto bad;
                v = g_66db74->rows_1C[ny - 1][nx];
                break;
            case 6:
                if (g_66db74->rows_1C[ny - 1][nx] & mask2)
                    goto bad;
                v = g_66db74->rows_1C[ny][nx + 1];
                break;
            default:
                goto okD;
            }
            if (!(v & mask2))
                goto okD;
            }
        bad:
            blk = 0xfe;
            goto checked;
        okD:
            if (Blocked_4A9680(nx, ny, ids, nids) == 1)
                goto bad;
            switch (dir) {
            case 0:
                if (Blocked_4A9680(nx + 1, ny, ids, nids) == 1)
                    goto bad2;
                if (Blocked_4A9680(nx, ny + 1, ids, nids) == 1)
                    { blk = 0xfe; goto checked; }
                break;
            case 2:
                if (Blocked_4A9680(nx, ny + 1, ids, nids) == 1)
                    goto bad2;
                if (Blocked_4A9680(nx - 1, ny, ids, nids) == 1)
                    { blk = 0xfe; goto checked; }
                break;
            case 4:
                if (Blocked_4A9680(nx - 1, ny, ids, nids) == 1)
                    goto bad2;
                if (Blocked_4A9680(nx, ny - 1, ids, nids) == 1)
                    { blk = 0xfe; goto checked; }
                break;
            case 6:
                if (Blocked_4A9680(nx, ny - 1, ids, nids) == 1)
                    goto bad2;
                if (Blocked_4A9680(nx + 1, ny, ids, nids) == 1)
                    goto bad2;
                break;
            }
            goto checked;
        bad2:
            blk = 0xfe;
        checked:
            if (field_ce83c != -1) {
                if (blk != 0xfe || !((TPathMap_4A83B0*)field_0c)->rows_8e8c[ny][nx].count_0d)
                    goto add;
            } else if (blk != 0xfe)
                goto add;
            if (a10 == -1)
                goto next;
            {
                int lo = nx - 1;
                if (lo < 0)
                    lo = 0;
                char hit = 0;
                for (int ii = lo; ii <= nx + 1 && ii < field_04 && !hit; ii++) {
                    int jlo = ny - 1;
                    if (jlo < 0)
                        jlo = 0;
                    int jhi = ny + 1;
                    for (int jj = jlo; jj <= jhi && jj < field_08 && !hit; jj++) {
                        int cnt = 0;
                        int id = ((C_vt62D238*)field_10)->FindObj_5EA2C0(a9, a10, ii, jj, &cnt, 0);
                        if (cnt > 0 && id == -1)
                            hit = 1;
                    }
                }
                if (hit == 1)
                    goto next;
            }
        add:
            {
            unsigned char cd;
            unsigned char v = dir_14[idx];
            if ((v & 0xf8) == (unsigned char)field_ce634)
                cd = v & 7;
            else
                cd = 0xff;
            if (dir != cd)
                nc++;
            if (atGoal == 1)
                nc = 0;
            if (nd < 8 && nc >= cost_fe18[nidx])
                goto next;
            cost_fe18[nidx] = nc;
            dir_14[nidx] = (dir & 7) | field_ce634;
            HeapPush(nx, ny, nc);
            if (atGoal == 1)
                goto reached;
            }
            }
        next:
            dir++;
            bit = bit << 1;
        } while (dir < 8);
        field_ce630++;
    } while (heap_count_ce62c > 0);
    HeapPush(best.x, best.y, 0);
    if (path && !Trace_4A9710(u, sx, sy, path, a9, a10)) {
        path->count_0c = 0;
        return 0;
    }
    if (len)
        *len = (float)best.cost;
    return 0;
found:
    if (path && !Trace_4A9710(u, sx, sy, path, a9, a10)) {
        path->count_0c = 0;
        return 0;
    }
    if (len)
        *len = (float)cost_fe18[cx * 255 + cy];
    return 1;
reached:
    if (path && !Trace_4A9710(u, sx, sy, path, a9, a10)) {
        path->count_0c = 0;
        return 0;
    }
    if (len)
        *len = (float)cost_fe18[cx * 255 + cy];
    return 1;
    }
fail:
    if (len)
        *(int*)len = 0;
    if (path)
        path->count_0c = 0;
    return 0;
}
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
MATCH_FUNC(0x4A9680)
bool C_vt6222D4::Blocked_4A9680(int x, int y, int* ids, int n)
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
struct P3_9710 { float x, y, z; };
struct World_9710 {
    char pad[0x10]; int field_10;
    int FindObj_5EA2C0(int player, int type, int x, int y, int* count, int flag);
};
struct Obj_9710 { char pad[0x40]; float f40; };
struct Pos_9710 { unsigned char x, y; };
struct P4_9710 { float x, y, z, w; };

class C_vt6222D4_4A9710 {
public:
    int vtbl_00;
    int field_04;
    int field_08;
    int field_0c;
    World_9710* field_10;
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

MATCH_FUNC(0x4A9710)
bool C_vt6222D4_4A9710::Trace_4A9710(Obj_9710* obj, int x0, int y0, TPtList_4A6E60* path, int a5, int a6)
{
    if (!path)
        return false;
    path->count_0c = 0;
    path->field_1c = field_10->field_10;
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
    P3_9710 t;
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
void C_vt6222D4::CopyIds_4A9A00(TIdSet_4A9A00* set)
{
    set->count_04 = 0;
    if (id_count_ce638 > 0)
        for (int i = id_count_ce638; i >= 0; i--)
            set->AddUnique(list_ce63c[i]);
}

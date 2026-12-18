// C_cluster_580060 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>
#include <stdlib.h>
#include "C_vt629C5C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern "C" void __cdecl sub_411630(void* self, const char* fmt, ...);
typedef void (__cdecl *Log0Fn_629C5C)(void*, const char*);

// C_vt629C5C (AI +0x40E4 object) unit-group methods.
MATCH_FUNC(0x580060)
int C_vt629C5C::RemoveUnit_580060(int unit)
{
    T629C5CGroup* g = FindGroup_5800B0(unit);
    if (!g)
        return 0;
    int r = g->Remove_5707E0(unit);
    if (g->count_f0 == 0)
        Disband_57FCD0(g->id_40);
    return r;
}

MATCH_FUNC(0x5800B0)
T629C5CGroup* C_vt629C5C::FindGroup_5800B0(int unit)
{
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if (g->Has_570A70(unit) == 1)
            return g;
    }
    return 0;
}

MATCH_FUNC(0x5800F0)
int C_vt629C5C::CountGroups_5800F0(int type, int sub)
{
    int n = 0;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if ((type == -1 || g->type_48 == type) && (sub == -1 || g->sub_f8 == sub))
            n++;
    }
    return n;
}

MATCH_FUNC(0x580140)
int C_vt629C5C::SumGroupUnits_580140(int type)
{
    int n = 0;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if (type == -1 || g->type_48 == type)
            n += g->count_f0;
    }
    return n;
}



// 0x580180 — nonzero test on the helper result.
extern int __stdcall sub_5800B0(int a1);
MATCH_FUNC(0x580180)
int __stdcall sub_580180(int a1)
{
    return sub_5800B0(a1) != 0;
}

// 0x5801A0 — site count (+0x1658, 0x55F0E0) for the first id of list +0xC98.
MATCH_FUNC(0x5801A0)
int C_vt629C5C::SiteCount_5801A0()
{
    return player_f4->sites_1658.Count_55F0E0(-1, list_c98.AtG(0));
}

// The influence grid (C_vt620BF8) painted by 0x580290.
class T580290Map {
public:
    int FillRect_473710(int x1, int y1, int x2, int y2, unsigned char value);
    int Decay_4739A0(int x1, int y1, int x2, int y2, unsigned char amount);
};
// 0x580290 — paint map: for each group with a target (+0x114 != -1) fill the
// half-radius (0x564E80 of +0xF4) square with 0xFF and decay the full-radius
// square by 10; then the same for each unit of list +0x128 (point fill,
// radius 0x564E80(1) decay). Corners clamp through 0x564E20.
// Remaining diff (54 lines, scheduling only): the original stores each _ftol
// result at once and loads `this` before the lea of the clamp argument; VC6
// holds the first corner word in eax across the second fld/fsub here. The
// block-scoped b/a order fixed the frame slots (a=+0x24 in loop 1, b=+0x1C in
// loop 2). Tried struct points, an inline Set(float,float), aggregate init,
// per-half blocks (worse), a cached sites pointer; permute.py --climb 8: none.
// W8-6 (sched.sh): window 5 is FULL (81 nodes); the orig order (corner stores
// before the next fld/fadd, the player_f4 load before the a[1] store) looks like
// alias edges between the corner stores and pointer loads that ours lacks.
// Tried: inline Clamp(this, p) helper (48), `(g->y_118)` parens on the first a[1]
// (45, kept; no change at the first pair), `int* p0 = &a[0]` store (48), one int pt[4] (72).
// W9-9: 45 -> 37. Function-scope corner arrays give the original's alias
// order (each ftol result stored before the next g-> load) in both loops;
// a struct {lo[2]; hi[2]} q fixes their slots (hi = +0x24, first-filled in
// loop 1; lo = +0x1C, first-filled in loop 2). Two separate arrays sort by
// creation and come out swapped. Left: loop 1's Clamp argument setup is
// A/B-swapped (orig: f4 load before the a[1] store on the 1st/3rd Clamp,
// lea first on the 2nd/4th; ours the reverse; loop 2 matches). Tried: no
// parens (40), function-scope h (37), permute --climb 5 (no gain).
WIP_FUNC(0x580290)
void C_vt629C5C::Paint_580290(C_vt620BF8* map)
{
    T629C5CGroup* g;
    struct { int lo[2]; int hi[2]; } q;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if (g->x_114 == -1.0f)
            continue;
        int r = player_f4->sites_1658.Radius_564E80(g->f_f4);
        float h = (float)(r / 2);
        q.hi[0] = (int)(g->x_114 - h);
        q.hi[1] = (int)((g->y_118) - h);
        player_f4->sites_1658.Clamp_564E20(q.hi);
        q.lo[0] = (int)(h + g->x_114);
        q.lo[1] = (int)(h + g->y_118);
        player_f4->sites_1658.Clamp_564E20(q.lo);
        ((T580290Map*)map)->FillRect_473710(q.hi[0], q.hi[1], q.lo[0], q.lo[1], 0xff);
        h = (float)r;
        q.hi[0] = (int)(g->x_114 - h);
        q.hi[1] = (int)(g->y_118 - h);
        player_f4->sites_1658.Clamp_564E20(q.hi);
        q.lo[0] = (int)(h + g->x_114);
        q.lo[1] = (int)(h + g->y_118);
        player_f4->sites_1658.Clamp_564E20(q.lo);
        ((T580290Map*)map)->Decay_4739A0(q.hi[0], q.hi[1], q.lo[0], q.lo[1], 10);
    }
    for (int i = 0; i < list_128.count; i++) {
        C_vt627094* o = player_f4->Get_410F20(list_128.AtG(i));
        if (!o)
            continue;
        q.lo[0] = (int)o->world_x_38;
        q.lo[1] = (int)o->world_y_3c;
        player_f4->sites_1658.Clamp_564E20(q.lo);
        q.hi[0] = (int)o->world_x_38;
        q.hi[1] = (int)o->world_y_3c;
        player_f4->sites_1658.Clamp_564E20(q.hi);
        ((T580290Map*)map)->FillRect_473710(q.lo[0], q.lo[1], q.hi[0], q.hi[1], 0xff);
        float h = (float)player_f4->sites_1658.Radius_564E80(1);
        q.lo[0] = (int)(o->world_x_38 - h);
        q.lo[1] = (int)(o->world_y_3c - h);
        player_f4->sites_1658.Clamp_564E20(q.lo);
        q.hi[0] = (int)(h + o->world_x_38);
        q.hi[1] = (int)(h + o->world_y_3c);
        player_f4->sites_1658.Clamp_564E20(q.hi);
        ((T580290Map*)map)->Decay_4739A0(q.lo[0], q.lo[1], q.hi[0], q.hi[1], 10);
    }
}

// 0x580640 — mark tile (x, y) for id through the info object's slot +0x44
// (3-byte tile record built in the dead x parameter's home).
MATCH_FUNC(0x580640)
void C_vt629C5C::Mark_580640(int id, char x, char y)
{
    struct { char x, y, flag; } t;
    t.x = x;
    t.y = y;
    t.flag = 1;
    player_f4->info_f0->Mark_44(id, &t, 1);
}

MATCH_FUNC(0x580680)
void C_vt629C5C::M_580680(int id)
{
    if (fd08 != 1) {
        if (f3c0 == 0 || f3c0 == id)
            fd08 = 1;
    }
}

// 0x5806B0 — find a free tile for unit id near the first 0x6D object: rings
// of radius 10/15/20, 8 directions each; in-map, not marked in the site grid
// (+0x1658), same terrain class as the unit (0x52BDB0 == 0x52BEA0); the
// closest to the object wins and is marked (0x55EB20). Without one, fall
// back to 0x565B80. xy gets the tile.
// Remaining diff: case 5 (y += r) is its own block in the original
// (lea ecx,[eax+ebp]) while VC6 cross-jumps it into case 6's tail here
// (tried r + xy[1], (int)m->y_3c + r, case orders 0,2,1,.. and 0..7);
// stack slots differ (u at [esp+0x18] / bx,by at 0x1C/0x20 in the
// original; ours 0x20 / 0x18,0x1C) with the 0x55EAD0 argument loads.
// `c == u->Sound_52BDB0(..)` (left operand first) fixed the cmp operand order.
// Also tried: bx/by declared before u, by before bx, case 5 moved after
// case 1 (-2 lines, not kept). permute.py --types: only short bx/by (wrong).
// W5: jump table 0x580900 = 0,1->mid of 2 (`sub eax,ebp; mov [esi+4],eax`),
// 2,3,4,5,6,7: case 1 is cross-jumped into case 2's tail in the original too;
// only case 5 keeps `lea ecx,[eax+ebp]`. Tried xy[1] = xy[1] + r, a temp,
// dummy x stores: no change.
// W8-6: cases that only touch xy[1] use the forwarded ftol value in eax; orig
// case 5 computes it into ecx (lea). A `y` local for the pre-switch store
// forwards y into every case (133). Not fixed.
// Bucket LAYOUT (docs/wip_analysis.md).
WIP_FUNC(0x5806B0)
int C_vt629C5C::Locate_5806B0(int id, int* xy)
{
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (!u)
        return 0;
    char c = u->Sound_52BEA0();
    C_vt627094* m = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    int bx = -1;
    int by = -1;
    float best = -1.0f;
    if (m) {
        for (int r = 10; r < 25; r += 5) {
            for (int d = 0; d < 8; d++) {
                xy[0] = (int)m->world_x_38;
                xy[1] = (int)m->world_y_3c;
                switch (d) {
                case 0:
                    xy[0] -= r;
                    xy[1] -= r;
                    break;
                case 1:
                    xy[1] -= r;
                    break;
                case 2:
                    xy[0] += r;
                    xy[1] -= r;
                    break;
                case 3:
                    xy[0] += r;
                    break;
                case 4:
                    xy[0] += r;
                    xy[1] += r;
                    break;
                case 5:
                    xy[1] += r;
                    break;
                case 6:
                    xy[0] -= r;
                    xy[1] += r;
                    break;
                case 7:
                    xy[0] -= r;
                    break;
                }
                if (xy[0] >= 0 && xy[1] >= 0 && xy[0] < player_f4->sites_1658.Width_55F910()
                    && xy[1] < player_f4->sites_1658.Height_55F940()
                    && player_f4->sites_1658.IsSet_55EAD0(xy[0], xy[1]) != 1
                    && c == u->Sound_52BDB0(xy[0], xy[1])) {
                    float dist = m->Dist_52B510((float)xy[0], (float)xy[1], m->world_z_40);
                    if (best == -1.0f || dist < best) {
                        best = dist;
                        bx = xy[0];
                        by = xy[1];
                    }
                }
            }
        }
        if (best != -1.0f) {
            xy[0] = bx;
            xy[1] = by;
            player_f4->sites_1658.Clear_55EB20(bx, by);
            return 1;
        }
    }
    return player_f4->sites_1658.Place_565B80(id, xy) != 0;
}

MATCH_FUNC(0x580950)
T629C5CRec* C_vt629C5C::AddRec_580950(int id)
{
    if (id == -1) {
        ((Log0Fn_629C5C)sub_411630)(this, "ERROR adding gatherer id -1.");
        return 0;
    }
    int freeIdx = -1;
    int i;
    for (i = 0; i < 50; i++) {
        if (recs_564[i].id == -1 && freeIdx == -1)
            freeIdx = i;
        else if (recs_564[i].id == id)
            return &recs_564[i];
    }
    if (freeIdx == -1)
        return 0;
    recs_564[freeIdx].id = id;
    recs_564[freeIdx].f10 = -1;
    recs_564[freeIdx].time_14 = 0;
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (u && u->ActionTarget_408A90())
        recs_564[freeIdx].time_14 = timeGetTime();
    recCount_a14++;
    return &recs_564[freeIdx];
}

MATCH_FUNC(0x580A20)
int C_vt629C5C::RemoveRec_580A20(int id)
{
    if (id == -1) {
        ((Log0Fn_629C5C)sub_411630)(this, "ERROR removing gatherer id -1.");
        return 0;
    }
    int i;
    for (i = 0; i < 50; i++) {
        if (recs_564[i].id == id) {
            recs_564[i].id = -1;
            recs_564[i].f4 = -1;
            recs_564[i].f8 = -1;
            recs_564[i].fc = -1;
            recs_564[i].f10 = -1;
            recCount_a14--;
            for (; i < 49; i++) {
                if (recs_564[i + 1].id == -1)
                    break;
                recs_564[i].id = recs_564[i + 1].id;
                recs_564[i].f4 = recs_564[i + 1].f4;
                recs_564[i].f8 = recs_564[i + 1].f8;
                recs_564[i].fc = recs_564[i + 1].fc;
                recs_564[i].f10 = recs_564[i + 1].f10;
                recs_564[i + 1].id = -1;
                recs_564[i + 1].f4 = -1;
                recs_564[i + 1].f8 = -1;
                recs_564[i + 1].fc = -1;
                recs_564[i + 1].f10 = -1;
            }
            return 1;
        }
    }
    return 0;
}

// 0x580B60 — 1 when the retasker (+0x5278, 0x59EF50) accepts unit id.
MATCH_FUNC(0x580B60)
int C_vt629C5C::Retaskable_580B60(int id)
{
    C_vt627094* o = player_f4->Get_410F20(id);
    if (o && player_f4->retask_5278->Can_59EF50(o) == 1)
        return 1;
    return 0;
}

MATCH_FUNC(0x580BA0)
int C_vt629C5C::M_580BA0()
{
    if (f444 <= 0)
        return 1;
    return (int)(player_f4->info_f0->ratio_88->Ratio_5DDCF0() * 100.0f) >= f444;
}

// A player of the world (the AI's info +0xF0 is one): slot +0x1C ally test,
// +0x4C message.
class T580BF0Player {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual int Ally_1C(int id);                                      // +0x1C
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48();
    virtual void Message_4C(int from, int kind, int a, int b, int c); // +0x4C
    int Active_48F970();
    char pad_04[0x9c - 0x04];
    int id_9c;                    // +0x9C
};
// The game world seen through info +0x8C: players and the elected leader.
struct T580BF0World {
    char pad_00[0x48];
    short count_48;               // +0x48
    char pad_4a[0x4c - 0x4a];
    T580BF0Player** players_4c;   // +0x4C
    char pad_50[0x216 - 0x50];
    unsigned char leader_216;     // +0x216 0xFF until elected
};
// 0x580BF0 — when sn[196] is 1, every sn[197] seconds: elect a leader among
// the active players (the only one, else a random one), then send message
// (kind 2, a, b, c) to each active mutual ally when we lead, or when the
// ally outranks us and is not the leader.
MATCH_FUNC(0x580BF0)
void C_vt629C5C::AllyMessage_580BF0(int a, int b, int c)
{
    if (f4b8 != 1)
        return;
    C_vt629C5C_Owner* p = player_f4;
    unsigned int now = p->info_f0->clock_8c->time_10;
    if ((int)(now - time_ec4) / 1000 < f4bc)
        return;
    time_ec4 = now;
    T580BF0World* w = (T580BF0World*)(C_vt629C5C_Clock*)p->info_f0->clock_8c;
    int i;
    if (w->leader_216 == 0xff) {
        int k = 0;
        for (i = 1; i < w->count_48; i++) {
            if (w->players_4c[i]->Active_48F970() == 1)
                k++;
        }
        if (k == 1) {
            w->leader_216 = (unsigned char)((C_vt629C5C_World*)player_f4->info_f0)->id_9c;
        } else {
            int r = rand() % k + 1;
            for (i = 1; i < w->count_48; i++) {
                T580BF0Player* q = w->players_4c[i];
                if (q->Active_48F970() == 1 && --r == 0)
                    w->leader_216 = (unsigned char)q->id_9c;
            }
        }
    }
    for (i = 1; i < w->count_48; i++) {
        T580BF0Player* q = w->players_4c[i];
        if (q->id_9c == player_f4->info_f0->id_9c)
            continue;
        if (!q->Active_48F970())
            continue;
        if (!((T580BF0Player*)(C_vt629C5C_World*)player_f4->info_f0)->Ally_1C(i))
            continue;
        if (!q->Ally_1C(player_f4->info_f0->id_9c))
            continue;
        int me = player_f4->info_f0->id_9c;
        int pid = q->id_9c;
        if ((me < pid && pid != w->leader_216) || me == w->leader_216)
            q->Message_4C(me, 2, a, b, c);
    }
}

// 0x580DD0 — when +0xD08 is set: diplomacy value 100 for player p, and clamp
// +0xF4 to the unit count of every 100/102 group.
MATCH_FUNC(0x580DD0)
int C_vt629C5C::M_580DD0(int unused, int p, int b, int c)
{
    if (!fd08)
        return 0;
    player_f4->diplo_1348.Set_40CE70(p, 0, 100);
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if ((g->type_48 == 100 || g->type_48 == 102) && g->f_f4 > g->count_f0)
            g->f_f4 = g->count_f0;
    }
    return 1;
}

// 0x580E50 — per-kind count fce8[a2] for a2 in 0..3, else -1.
MATCH_FUNC(0x580E50)
int C_vt629C5C::Get_580E50(int a2)
{
    if (a2 < 0 || a2 > 3)
        return -1;
    return this->fce8[a2];
}

// The player's retasker (+0x5278) seen through its vtable: slot +0x188.
class T580E70Retask {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01C();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03C();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05C();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06C(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07C();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08C(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09C();
    virtual void v0A0(); virtual void v0A4(); virtual void v0A8(); virtual void v0AC(); virtual void v0B0(); virtual void v0B4(); virtual void v0B8(); virtual void v0BC();
    virtual void v0C0(); virtual void v0C4(); virtual void v0C8(); virtual void v0CC(); virtual void v0D0(); virtual void v0D4(); virtual void v0D8(); virtual void v0DC();
    virtual void v0E0(); virtual void v0E4(); virtual void v0E8(); virtual void v0EC(); virtual void v0F0(); virtual void v0F4(); virtual void v0F8(); virtual void v0FC();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10C(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11C();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12C(); virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13C();
    virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14C(); virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15C();
    virtual void v160(); virtual void v164(); virtual void v168(); virtual void v16C(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17C();
    virtual void v180(); virtual void v184();
    virtual void Send_188(int id, int target, int a, float x, float y); // +0x188
};
// 0x580E70 — send up to max idle tracked units near unit tid (0x582160) to
// it through the retasker and remember them in list +0xCC8.
MATCH_FUNC(0x580E70)
void C_vt629C5C::Send_580E70(int unused, int max, int tid)
{
    C_vt627094* t = player_f4->Get_410F20(tid);
    if (!t)
        return;
    int n = 0;
    for (int i = 0; i < recCount_a14 && n < max; i++) {
        if (!Near_582160(i, (C_vt61CE24*)t))
            continue;
        C_vt62D238* w = g_6645c4->world_41C;
        C_vt61CE24* o = w->GetObject_5EA420(recs_564[i].id);
        if (!o)
            continue;
        ((T580E70Retask*)(T629C5CRetask*)player_f4->retask_5278)->Send_188(o->id_04, tid, 0, t->world_x_38, t->world_y_3c);
        list_cc8.AddUnique(o->id_04);
        n++;
    }
}

// 0x581020 — number of tracked records near target (0x582160).
MATCH_FUNC(0x581020)
int C_vt629C5C::CountNear_581020(C_vt61CE24* target)
{
    if (!target)
        return 0;
    int n = 0;
    for (int i = 0; i < recCount_a14; i++) {
        if (Near_582160(i, target))
            n++;
    }
    return n;
}

// 0x581070 — move gatherers off resources already above sn[216] onto the
// first other resource at or above it (list +0x168 walked with the growing
// At). The `id` local flips the deref to the original [edx+ecx].
MATCH_FUNC(0x581070)
void C_vt629C5C::Rebalance_581070()
{
    for (int i = 0; i < list_168.count; i++) {
        C_vt627094* u = player_f4->Get_410F20(list_168.AtG(i));
        if (!u)
            continue;
        int res = u->attribute_type_held_4c;
        if (player_f4->res_3720.Amount_56C520(res) >= f508)
            continue;
        for (int r = 2; r >= 0; r--) {
            if (r == res)
                continue;
            if (player_f4->res_3720.Amount_56C520(r) >= f508) {
                int id = list_168.AtG(i);
                player_f4->retask_5278->Retask_59F000(id, r);
                break;
            }
        }
    }
}

// 0x581250 — number of 0x66..0x6A groups whose task is 6.
MATCH_FUNC(0x581250)
int C_vt629C5C::CountPending_581250()
{
    int n = 0;
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if ((g->type_48 == 0x66 || g->type_48 == 0x67 || g->type_48 == 0x68 || g->type_48 == 0x69
             || g->type_48 == 0x6a) && g->sub_f8 == 6)
            n++;
    }
    return n;
}

// 0x5812A0 — this unused (called from 0x43F532): o is usable when its type
// (+0x08) has no +0x1B1 flag and slot +0x118 is at least 0.81.
struct T5812A0Type { char pad_00[0x1b1]; char f1b1; };
MATCH_FUNC(0x5812A0)
char C_vt629C5C::Usable_5812A0(C_vt61CE24* o)
{
    if (!o)
        return 0;
    if (((T5812A0Type*)o->master_08)->f1b1)
        return 0;
    if ((float)o->Get_48E2D0() < 0.81f)
        return 0;
    return 1;
}

// 0x5812E0 — sum a record field over a linked list matching tag 100.
MATCH_FUNC(0x5812E0)
int C_vt629C5C::Sum_5812E0()
{
    int* v1 = *(int**)((char*)this + 661*4);   // groups_a1c next (+0xA54)
    int* v2 = (int*)this + 647;
    int result;
    for (result = 0; v1 != v2; v1 = *(int**)((char*)v1 + 56)) {
        if (!v1)
            break;
        if (*(int*)((char*)v1 + 72) == 100)
            result += *(int*)((char*)v1 + 240);
    }
    return result;
}

// 0x581310 — same sum for tag 102.
MATCH_FUNC(0x581310)
int C_vt629C5C::Sum_581310()
{
    int* v1 = *(int**)((char*)this + 661*4);   // groups_a1c next (+0xA54)
    int* v2 = (int*)this + 647;
    int result;
    for (result = 0; v1 != v2; v1 = *(int**)((char*)v1 + 56)) {
        if (!v1)
            break;
        if (*(int*)((char*)v1 + 72) == 102)
            result += *(int*)((char*)v1 + 240);
    }
    return result;
}

// 0x581340 — form new groups (type 100 from 0x57E4E0's candidates at sn[227]%,
// type 102 from 0x57F0E0's at sn[228]%): split list +0xCB8 with the grouping
// helper (0x43F460, radius sn[230]) and fill one numbered group per split.
#include "game/C_cluster_43EB70.hpp"
extern T43EB70 g_665660;
extern int g_6670ac_581340;
extern unsigned int g_629d04_581340;
MATCH_FUNC(0x581340)
void C_vt629C5C::Form_581340()
{
    for (int k = 0; k < 2; k++) {
        int n;
        if (k == 0) {
            if (f534 <= 0)
                continue;
            n = Collect_57E4E0();
            n = (int)ceil((float)f534 * n * 0.01f);
        } else {
            if (k == 1 && f538 <= 0)
                continue;
            n = Collect_57F0E0();
            n = (int)ceil((float)f538 * n * 0.01f);
        }
        g_6670ac_581340 = 0;
        g_665660.Cluster_43F460((S440A20*)&list_cb8, n, (float)f540, 0, this);
        int done = 0;
        for (int i = 0; i < g_665660.groupCount_A8; i++) {
            int* ids = g_665660.Ids_43EC20(i);
            int cnt = g_665660.Count_43EC00(i);
            if (!ids || cnt <= 0)
                continue;
            T629C5CGroup* g = NewGroup_57FC20(1);
            if (!g)
                break;
            if (k == 0)
                g->type_48 = 100;
            else
                g->type_48 = 102;
            g->sub_f8 = 1;
            g->f_fc = -1;
            g->f100 = -1;
            g->f44 = 0;
            { unsigned* p = &g->flags_1a0.bits; *p |= g_629d04_581340; }
            for (int j = 0; j < cnt; j++) {
                if (done >= n)
                    break;
                g->AddUnit_570790(ids[j]);
                Order_57BE80(ids[j], 100);
                done++;
            }
            g->f_f4 = g->count_f0;
        }
    }
}

MATCH_FUNC(0x581510)
bool C_vt629C5C::M_581510(int id)
{
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (!u)
        return false;
    int t = u->ActionState_408B90();
    if (t != 0 && t != 1 && t != 2 && t != 13 && t != 3 && t != 14)
        return false;
    if (!(u->Get_52BDA0()->Id_5BF820() == 0x267 && u->Get_52BDA0()->Target_412C00() == -1 && t == 2)) {
        if (u->Get_52BDA0()->Id_5BF820() != -1)
            return false;
    }
    int target = u->group_id_78;
    T629C5CWorldGroup* g = (T629C5CWorldGroup*)g_6645c4->world_41C->FindEffect_5EB0F0(target);
    if (g && !g->IsIdle_46E810(0))
        return false;
    return true;
}

// 0x5815E0 — respond to an attack on unit `id` by `target`: collect nearby
// defenders (candidate list +0x118, then list +0xF8), estimate the fight with
// world +0x1E4 (0x440760) and either send everyone at the attacker or (mode 1)
// counter-attack, sending ranged/class-4 units to the nearest type-0x6D site.
static inline C_vt62D238* W5815E0() { return g_6645c4->world_41C; }
MATCH_FUNC(0x5815E0)
void C_vt629C5C::M_5815E0(int id, int target)
{
#ifndef MATCHED_NATIVE
    int ids[50];
    int foes[50];
    T5E2CF0Obj1E4* est = g_6645c4->world_41C->obj_1e4;
    if (!est)
        return;
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (!u || id == -1 || !u->Get_52BDA0())
        return;
    T629C5CUnit* t = (T629C5CUnit*)player_f4->Get_410F20(target);
    if (!t || target == -1 || ((T629C5CType*)t->master_08)->f10 == 0x30)
        return;
    int n = 1;
    foes[0] = target;
    u->Get_52BDA0()->Candidates_417040(((C_vt629C5C_World*)t->owner_int_0c)->id_9c, foes, &n, 50);
    int alive = 0;
    int ranged;
    if (t->F_474800() > 0.0f)
        ranged = 1;
    else
        ranged = 0;
    int i;
    for (i = 0; i < n; i++) {
        C_vt61CE24* o = W5815E0()->GetObject_5EA420(foes[i]);
        if (o && o->F_474800() > 0.0f)
            alive++;
    }
    int cnt = 0;
    if (!ranged || ((T629C5CType*)u->master_08)->id_16 != 4) {
        ids[0] = id;
        cnt = 1;
    }
    for (i = 0; i < list_118.count && cnt < 50; i++) {
        T629C5CUnit* o = (T629C5CUnit*)W5815E0()->GetObject_5EA420(list_118.AtG(i));
        if (!o || !o->Get_52BDA0())
            continue;
        T629C5CType* ty = (T629C5CType*)o->master_08;
        if (ty->id_16 == 0xd) {
            short c = ty->f10;
            if (c == 0x23 || c == 0x1a6 || c == 0x224)
                continue;
            if (alive < n / 2 && (c == 0x118 || c == 0x226 || c == 0x24c))
                continue;
        }
        T629C5CGroup* g = FindGroup_5800B0(o->id_04);
        if (g) {
            if (g->count_f0 > 1 || g->sub_f8 != 0x65)
                continue;
            T629C5CUnit* m = (T629C5CUnit*)W5815E0()->GetObject_5EA420(g->NthUnit_570AA0(0));
            if (!m)
                continue;
            short mc = ((T629C5CType*)m->master_08)->f10;
            if (mc != 0x1c0 && mc != 0x222)
                continue;
        }
        if (!M_581510(o->id_04))
            continue;
        float d = u->Dist_52B460(o);
        float r = o->F_474800();
        if (r < 10.0f)
            r = 10.0f;
        if (d <= r) {
            char z = o->Sound_52BDB0((int)t->world_x_38, (int)t->world_y_alias_3c);
            if (o->Sound_52BEA0() == z)
                ids[cnt++] = o->id_04;
        }
    }
    int total = cnt;
    int extra = 0;
    for (i = 0; i < list_f8.count && cnt < 50; i++) {
        T629C5CUnit* o = (T629C5CUnit*)W5815E0()->GetObject_5EA420(list_f8.AtG(i));
        if (!o || !o->Get_52BDA0())
            continue;
        if (!ranged && o == u)
            continue;
        if (u->Dist_52B460(o) > 5.0f)
            continue;
        char z = o->Sound_52BDB0((int)t->world_x_38, (int)t->world_y_alias_3c);
        if (o->Sound_52BEA0() == z) {
            ids[total] = o->id_04;
            if (!ranged) {
                cnt++;
                extra++;
            }
            total++;
        }
    }
    if (((T629C5CType*)t->master_08)->f10 == 0x7e) {
        int over = extra - 2;
        if (over > 0) {
            extra = 2;
            cnt -= over;
        }
    }
    float a = 0.0f;
    float b = 0.0f;
    if (cnt == 0)
        a = 3.4028235e38f;
    else
        est->Estimate_440760(ids, cnt, foes, n, &a, &b);
    C_vt627094* site = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    float sd = 3.4028235e38f;
    if (site)
        sd = u->Dist_52B460((C_vt61CE24*)site);
    // Both arms are identical in the original too (kept apart, not merged).
    int mode;
    if (sd <= (float)f2d0) {
        if ((b > a && extra < list_f8.count / 3 && n < 5) || ((T629C5CType*)t->master_08)->f10 == 0x7e)
            mode = 0;
        else
            mode = 1;
    } else {
        if ((b > a && extra < list_f8.count / 3 && n < 5) || ((T629C5CType*)t->master_08)->f10 == 0x7e)
            mode = 0;
        else
            mode = 1;
    }
    switch (mode) {
    case 1: {
        int r = rand() % 3;
        player_f4->sites_1658.Hit_5677B0(id, target);
        for (i = 0; i < total; i++) {
            T629C5CUnit* o = (T629C5CUnit*)W5815E0()->GetObject_5EA420(ids[i]);
            if (!o || !o->Get_52BDA0())
                continue;
            if (o->Get_52BDA0()->Id_5BF820() == 600 && o->Get_52BDA0()->Target_412C00() == target)
                continue;
            if (o->Get_52BDA0()->Id_5BF820() == 600
                && (o->Get_52BDA0()->Id_412BD0() != 0x2bc || o->Get_52BDA0()->M_5BFA50() > 50))
                continue;
            if (((T629C5CType*)o->master_08)->id_16 == 4) {
                if (o->Get_52BDA0()->Id_5BF820() == 0x262)
                    continue;
                if (r > 0 && site)
                    Order_57BED0(o->id_04, site->world_x_38, site->world_y_3c, 3.0f, 100);
                else
                    player_f4->info_f0->Order_30(player_f4->info_f0->id_9c, o->id_04, 0x2c3, -1, -1,
                                                 -1.0f, -1.0f, -1.0f, -1.0f, 1, 0, 100);
            } else {
                Order_57D850(o->id_04, t->world_x_38, t->world_y_alias_3c, t->id_04,
                             ((C_vt629C5C_World*)t->owner_int_0c)->id_9c, 0, 0, -1, 0, 100);
            }
        }
        break;
    }
    case 0:
        for (i = 0; i < cnt; i++) {
            T629C5CUnit* o = (T629C5CUnit*)W5815E0()->GetObject_5EA420(ids[i]);
            if (!o || !o->Get_52BDA0())
                continue;
            if (o->Get_52BDA0()->Id_5BF820() == 600)
                continue;
            if (o->Get_52BDA0()->Target_412C00() == t->id_04)
                continue;
            Order_57D850(o->id_04, t->world_x_38, t->world_y_alias_3c, t->id_04,
                         ((C_vt629C5C_World*)t->owner_int_0c)->id_9c, 0, 0, -1, 0, 100);
        }
        break;
    }
#endif
}


// 0x581F10 — once a minute, send idle candidates (list +0x118) to the
// rally point (+0x1078/+0x1080) when they are far (>= 7) and reachable.
// Growing the list first and reading g_6645c4->field_41c into a local before
// the data[i] deref fixed the scratch rotation; a function-scope list pointer
// (`l = &list_118`, declared first) gives the original [offset+data] SIB order
// (declared just before the loop it does not).
MATCH_FUNC(0x581F10)
void C_vt629C5C::Rally_581F10()
{
    T629C5CList* l = &list_118;
    unsigned int now = g_6645c4->world_41C->world_time_10;
    if (now - time_1090 < 60000)
        return;
    time_1090 = now;
    if (f1074 != 0)
        return;
    if (x_1078 < 1e-7f && y_1080 < 1e-7f)
        return;
    for (int i = 0; i < l->count; i++) {
        l->AtG(i);
        C_vt62D238* w = g_6645c4->world_41C;
        T629C5CUnit* u = (T629C5CUnit*)w->GetObject_5EA420(l->data[i]);
        if (!u || !u->Get_52BDA0())
            continue;
        if (FindGroup_5800B0(u->id_04))
            continue;
        if (!M_581510(u->id_04))
            continue;
        if (u->Dist_52B510(x_1078, y_1080, z_107c) < 7.0f)
            continue;
        char a = u->Sound_52BDB0((int)x_1078, (int)y_1080);
        if (u->Sound_52BEA0() != a)
            continue;
        Order_57BED0(u->id_04, x_1078, y_1080, 5.0f, 1);
    }
}

// 0x582100 — free every node of the +0xF30 list (sentinel embedded in the
// module; links +0x11C / +0x120).
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x582100)
void C_vt629C5C::FreeNodes_582100()
{
#ifndef MATCHED_NATIVE
    T629C5CNodeF30* next;
    for (T629C5CNodeF30* n = nodes_f30.next_11c; n != &nodes_f30; n = next) {
        if (!n)
            break;
        n->prev_120->next_11c = n->next_11c;
        n->next_11c->prev_120 = n->prev_120;
        next = n->next_11c;
        sub_5F90B0(n);
    }
#endif
}

// 0x582160 — tracked record i is idle (+0x04 0/-1), its unit's action target
// is not a dead (state 2) class-0x30 object, the unit is not in list +0xCC8,
// and it is within 10 tiles of target.
struct T582160Type { char pad_00[0x10]; short class_10; };
MATCH_FUNC(0x582160)
int C_vt629C5C::Near_582160(int i, C_vt61CE24* target)
{
    if (!target)
        return 0;
    if (recs_564[i].f4 != 0 && recs_564[i].f4 != -1)
        return 0;
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(recs_564[i].id);
    if (!u)
        return 0;
    if (!u->Get_52BDA0())
        return 0;
    C_vt62D238* w = g_6645c4->world_41C;
    C_vt61CE24* o = w->GetObject_5EA420(u->Get_52BDA0()->Target_412C00());
    if (o && ((T582160Type*)o->master_08)->class_10 == 0x30 && o->state_48 == 2)
        return 0;
    int id = u->id_04;
    if (list_cc8.Contains(id))
        return 0;
    if (u->Dist_52B460(target) < 10.0f)
        return 1;
    return 0;
}

// 0x582250 — time-sliced retargeting pass (start, budget; 0 = out of time):
// phase 2 walks the unit groups (+0xA1C) of type 0x64 near the town center
// (0x6D) and moves each to the site map's (+0x1658) better target; phase 1
// retargets ungrouped candidates (+0x118); phase 3 the +0xF8 units when
// nothing was retargeted. +0x1084 phase, +0x1088 resume index.
struct T582250Pt { float x; float z; float y; };
struct T582250Type { char pad_00[0x10]; short class_10; };
class T582250Unit {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01C();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03C();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05C();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06C(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07C();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08C(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09C();
    virtual void v0A0(); virtual void v0A4(); virtual void v0A8(); virtual void v0AC(); virtual void v0B0(); virtual void v0B4(); virtual void v0B8(); virtual void v0BC();
    virtual void v0C0(); virtual void v0C4(); virtual void v0C8(); virtual void v0CC(); virtual void v0D0(); virtual void v0D4(); virtual void v0D8(); virtual void v0DC();
    virtual void v0E0(); virtual void v0E4(); virtual void v0E8(); virtual void v0EC(); virtual void v0F0(); virtual void v0F4(); virtual void v0F8(); virtual void v0FC();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10C(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11C();
    virtual void v120(); virtual void v124();
    virtual float Range_128();    // +0x128
    virtual void v12C(); virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13C(); virtual void v140(); virtual void v144(); virtual void v148();
    virtual void v14C(); virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15C(); virtual void v160(); virtual void v164(); virtual void v168();
    virtual void v16C(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17C(); virtual void v180(); virtual void v184(); virtual void v188();
    virtual void v18C(); virtual void v190(); virtual void v194(); virtual void v198(); virtual void v19C(); virtual void v1A0(); virtual void v1A4(); virtual void v1A8();
    virtual void v1AC(); virtual void v1B0(); virtual void v1B4(); virtual void v1B8();
    virtual int Attack_1BC(int target, float range, int a, int b, int c, int d); // +0x1BC
};

static inline void SetTarget_582250(T629C5CGroup* g, float x, float y, float z)
{
    g->f104 = x;
    g->f108 = y;
    g->f10c = z;
}
// Matched by an `id` local for the GetObject_5EA420(g->f_fc) argument (fixes
// the eax/ecx/edx rotation) and reading the phase-1/3 loop bounds through an
// inline count helper: through a pointer VC6 no longer hoists the count load
// above the idx_1088 store.
static inline int Cnt_582250(T629C5CList* l) { return l->count; }
MATCH_FUNC(0x582250)
char C_vt629C5C::Retarget_582250(unsigned int start, unsigned int budget)
{
#ifndef MATCHED_NATIVE
    if (player_f4->f36bc > 0)
    for (;;) {
        switch (phase_1084) {
        case 2: {
            C_vt627094* town = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (!town)
                return 1;
            T629C5CGroup* g = groups_a1c.next_38;
            int i = 0;
            while (g != &groups_a1c && g && i <= idx_1088) {
                g = g->next_38;
                i++;
            }
            {
                while (g != &groups_a1c) {
                    if (!g)
                        break;
                    if (g->type_48 == 0x64
                        && (g->sub_f8 == 0 || g->sub_f8 == 1 || g->sub_f8 == 2 || g->sub_f8 == 0x12)) {
                        T582250Pt p = *(T582250Pt*)&g->f194;
                        float d = town->Dist_52B510(p.x, p.y, 0); if (d < (float)f2d0 * 1.2f) {
                            int cur = -1;
                            if (g->sub_f8 == 2) {
                                int id = g->f_fc;
                                C_vt61CE24* t = player_f4->info_f0->clock_8c->GetObject_5EA420(id);
                                if (t) {
                                    if (!player_f4->sites_1658.M_5605B0(t))
                                        goto next;
                                    cur = Cost_582960(((T582250Type*)t->master_08)->class_10);
                                }
                            }
                            C_vt61CE24* u = player_f4->info_f0->clock_8c->GetObject_5EA420(g->NthUnit_570AA0(0));
                            if (!u)
                                goto next;
                            int tid = player_f4->sites_1658.Pick_56A0A0(u);
                            if (tid < 0 || tid == g->f_fc)
                                goto next;
                            C_vt61CE24* t = player_f4->info_f0->clock_8c->GetObject_5EA420(tid);
                            if (!t)
                                goto next;
                            int c = Cost_582960(((T582250Type*)t->master_08)->class_10);
                            if (c < cur || c <= Cost_582960(0x46))
                                goto next;
                            if (!((T582250Unit*)u)->Attack_1BC(tid, ((T582250Unit*)u)->Range_128(), 0, -1, -1, 0))
                                goto next;
                            g->f_fc = tid;
                            g->f100 = ((T582250Type*)t->master_08)->class_10;
                            SetTarget_582250(g, t->world_x_38, t->world_y_alias_3c, t->world_z_40);
                            g->sub_f8 = 2;
                            g->Task_570BF0(this, player_f4, 2, 0);
                        }
                    }
                next:
                    g = g->next_38;
                    idx_1088++;
                    if (timeGetTime() - start > budget)
                        return 0;
                }
            }
            phase_1084 = 3;
            idx_1088 = 0;
            break;
        }
        case 1:
            for (; idx_1088 < Cnt_582250(&list_118); idx_1088++) {
                if (timeGetTime() - start > budget)
                    return 0;
                C_vt61CE24* u = player_f4->info_f0->clock_8c->GetObject_5EA420(list_118.At(idx_1088));
                if (u && u->state_48 <= 2 && ((T629C5CUnit*)u)->Get_52BDA0() && !FindGroup_5800B0(u->id_04)
                    && Retarget_582730((T582730Unit*)u))
                    retargeted_108c++;
            }
            phase_1084 = 2;
            idx_1088 = 0;
            break;
        case 3:
            if (retargeted_108c > 0)
                return 1;
            for (; idx_1088 < Cnt_582250(&list_f8); idx_1088++) {
                if (timeGetTime() - start > budget)
                    return 0;
                C_vt61CE24* u = player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(idx_1088));
                if (u && u->state_48 <= 2 && ((T629C5CUnit*)u)->Get_52BDA0() && Retarget_582730((T582730Unit*)u))
                    retargeted_108c++;
            }
            return 1;
        default:
            return 1;
        }
    }
#endif
    return 1;
}

// Unit view for 0x582730: current action list (+0x130), slots +0x128 range
// and +0x1BC attack test.
struct T582730Cur { int vtbl; short kind_4; };
class T582730Acts { public: T582730Cur* Cur_406170(); };
struct T582730Type { char pad_00[0x10]; short class_10; char pad_12[0x16 - 0x12]; short id_16; char pad_18[0x6d - 0x18]; char b6d; };
class T582730Unit {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01C();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03C();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05C();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06C(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07C();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08C(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09C();
    virtual void v0A0(); virtual void v0A4(); virtual void v0A8(); virtual void v0AC(); virtual void v0B0(); virtual void v0B4(); virtual void v0B8(); virtual void v0BC();
    virtual void v0C0(); virtual void v0C4(); virtual void v0C8(); virtual void v0CC(); virtual void v0D0(); virtual void v0D4(); virtual void v0D8(); virtual void v0DC();
    virtual void v0E0(); virtual void v0E4(); virtual void v0E8(); virtual void v0EC(); virtual void v0F0(); virtual void v0F4(); virtual void v0F8();
    virtual char Hostile_0FC(void* info); // +0x0FC
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10C(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11C();
    virtual void v120(); virtual void v124();
    virtual float Range_128();    // +0x128
    virtual void v12C(); virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13C(); virtual void v140(); virtual void v144(); virtual void v148();
    virtual void v14C(); virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15C(); virtual void v160(); virtual void v164(); virtual void v168();
    virtual void v16C(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17C(); virtual void v180(); virtual void v184(); virtual void v188();
    virtual void v18C(); virtual void v190(); virtual void v194(); virtual void v198(); virtual void v19C(); virtual void v1A0(); virtual void v1A4(); virtual void v1A8();
    virtual void v1AC(); virtual void v1B0(); virtual void v1B4(); virtual void v1B8();
    virtual int Attack_1BC(int target, float range, int a, int b, int c, int d); // +0x1BC
    T629C5CAction* Get_52BDA0();
    int id_04;                    // +0x04
    T582730Type* type_08;         // +0x08
    struct T582730Owner* owner_0c; // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char state_48;       // +0x48
    char pad_49[0x130 - 0x49];
    T582730Acts* acts_130;        // +0x130
    float Dist_52B460(void* o);
};
struct T582730Owner { char pad_00[0x9c]; int id_9c; };
struct T582730Obj { char pad_00[0x08]; T582730Type* type_08; T582730Owner* owner_0c; char pad_10[0x38 - 0x10]; float x_38; float y_3c; };

// 0x582730 — retarget unit u: skip units whose current action (+0x130) is
// kind 0x7C/0x7D, busy villagers (type 4 tasks 0x2BC/0x2C6) and units in list
// +0xCC8; pick a target with the site map (+0x1658, 0x56A0A0) and attack it
// (0x57D850) when it outweighs (0x582960) the current 0x258 target.
// Slot +0x128 takes no args: the four constants are +0x1BC's trailing args.
MATCH_FUNC(0x582730)
char C_vt629C5C::Retarget_582730(T582730Unit* u)
{
    if (!u || !u->Get_52BDA0())
        return 0;
    T582730Cur* a = u->acts_130->Cur_406170();
    if (a && (a->kind_4 == 0x7d || a->kind_4 == 0x7c))
        return 0;
    int cur = -1;
    if (u->Get_52BDA0()->Id_5BF820() == 0x258) {
        C_vt61CE24* t = player_f4->info_f0->clock_8c->GetObject_5EA420(u->Get_52BDA0()->Target_412C00());
        if (t) {
            if (!player_f4->sites_1658.M_5605B0(t))
                return 0;
            cur = Cost_582960(((T582730Obj*)t)->type_08->class_10);
        }
    } else if (u->type_08->id_16 != 4 && u->Get_52BDA0()->Id_5BF820() != -1
               && u->Get_52BDA0()->Id_5BF820() != 0x262) {
        return 0;
    }
    if (u->type_08->id_16 == 4
        && (u->Get_52BDA0()->Id_412BD0() == 0x2c6 || u->Get_52BDA0()->Id_412BD0() == 0x2bc))
        return 0;
    int id = u->id_04;
    if (list_cc8.Contains(id))
        return 0;
    int tid = player_f4->sites_1658.Pick_56A0A0(u);
    if (tid < 0)
        return 0;
    T582730Obj* t = (T582730Obj*)player_f4->info_f0->clock_8c->GetObject_5EA420(tid);
    if (!t)
        return 0;
    if (Cost_582960(t->type_08->class_10) <= cur)
        return 1;
    if (!u->Attack_1BC(tid, u->Range_128(), 0, -1, -1, 0))
        return 0;
    char r = Order_57D850(u->id_04, t->x_38, t->y_3c, tid, t->owner_0c->id_9c, 0, 0, -1, 0, 50) != 0;
    return r;
}

// 0x582960 — per-object-type weight table (-1 for unlisted types); cases in
// original body-address order.
MATCH_FUNC(0x582960)
int C_vt629C5C::Cost_582960(short type)
{
    switch (type) {
    case 0x52: return 10000;
    case 0x4f: return 2000;
    case 0x46: return 250;
    case 0x54: return 100;
    case 0x44: return 40;
    case 0x48: return 2;
    case 0x0c: case 0x2d: case 0x31: case 0x57: case 0x65: case 0x68: return 500;
    case 0xea: return 3000;
    case 0x6d: return 1000;
    case 0x67: case 0xd1: return 20;
    case 0x32: case 0xc7: return 10;
    case 0x75: case 0x9b: return 3;
    case 0xeb: return 4000;
    case 0x1e7: return 4;
    case 0x114: return 20000;
    case 0xec: return 5000;
    case 0x232: return 30;
    case 0x256: return 5;
    case 0x248: return 50;
    }
    return -1;
}

// 0x582B90 — re-assign the tracked gatherers of the resource slots the
// dropsite type of o serves (0x6D town center: all four; 0x44 mill: food;
// 0x232 lumber camp: wood; 0x248 mining camp: stone + gold).
MATCH_FUNC(0x582B90)
void C_vt629C5C::Dropsite_582B90(C_vt61CE24* o)
{
#ifndef MATCHED_NATIVE
    if (o) {
        switch (((T582160Type*)o->master_08)->class_10) {
        case 0x6d:
            Reassign_582C10(2);
            Reassign_582C10(3);
            Reassign_582C10(1);
        case 0x44:
            Reassign_582C10(0);
            break;
        case 0x232:
            Reassign_582C10(1);
            break;
        case 0x248:
            Reassign_582C10(2);
            Reassign_582C10(3);
            break;
        }
    }
#endif
}

// 0x582C10 — every tracked record of resource slot `slot` whose unit is
// alive (state <= 2) and not busy with actions 0x258 / 0x25A / 0x26A goes
// through 0x582CE0.
MATCH_FUNC(0x582C10)
void C_vt629C5C::Reassign_582C10(int slot)
{
#ifndef MATCHED_NATIVE
    int tried[4];
    for (int i = 0; i < recCount_a14; i++) {
        if (recs_564[i].f4 == slot) {
            T629C5CUnit* u = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(recs_564[i].id);
            if (u && u->Get_52BDA0() && u->state_48 <= 2 && u->Get_52BDA0()->Id_5BF820() != 0x258
                && u->Get_52BDA0()->Id_5BF820() != 0x25a && u->Get_52BDA0()->Id_5BF820() != 0x26a)
                Keep_582CE0(&recs_564[i], tried, timeGetTime());
        }
    }
#endif
}

// 0x582D30 — with a monastery-class object (0x6D) present: send busy
// candidates (list +0xF8, task 0x2BC, action value <= 50) whose target is a
// type-4 object out of range (+0x2D0) through 0x57BE80; then, while list
// +0x118 holds at most one id, for each enemy (player list +0x36C8) in range
// that is hostile (slot +0xFC) and attacking (0x25A) and not yet answered,
// order up to two candidates within 10 to attack it (0x57D850).
// The four dead locals shift the symbol ids of the inlined AtG `this` by 4,
// which gives the first loop the original [data+off] SIB order
// (docs/matching.md, "SIB base/index order").
MATCH_FUNC(0x582D30)
void C_vt629C5C::Retarget_582D30()
{
    C_vt627094* m = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    if (!m)
        return;
    int i;
    int pad0 = 0, pad1 = 0, pad2 = 0, pad3 = 0;  // symbol-id padding (SIB order)
    for (i = 0; i < list_f8.count; i++) {
        T582730Unit* u = (T582730Unit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(i));
        if (!u || !u->Get_52BDA0() || u->state_48 > 2)
            continue;
        if (u->Get_52BDA0()->Id_412BD0() != 0x2bc)
            continue;
        if (u->Get_52BDA0()->M_5BFA50() > 0x32)
            continue;
        T582730Unit* t = (T582730Unit*)player_f4->info_f0->clock_8c->GetObject_5EA420(u->Get_52BDA0()->Target_412C00());
        if (!t || t->type_08->id_16 != 4)
            continue;
        float d = m->Dist_52B460((C_vt61CE24*)u);
        float r = (float)f2d0;
        if (d > r)
            Order_57BE80(u->id_04, 100);
    }
    if (list_118.count > 1)
        return;
    int cnt = player_f4->list_36c8.count;
    for (int j = 0; j < cnt; j++) {
        int eid = player_f4->list_36c8.AtG(j);
        T582730Unit* e = (T582730Unit*)player_f4->info_f0->clock_8c->GetObject_5EA420(eid);
        if (!e || !e->Get_52BDA0() || e->state_48 > 2)
            continue;
        char h = e->Hostile_0FC(player_f4->info_f0);
        if (!h)
            continue;
        if (h == (char)0x80 && !e->type_08->b6d)
            continue;
        if (e->Get_52BDA0()->Id_5BF820() != 0x25a)
            continue;
        float de = m->Dist_52B460((C_vt61CE24*)e);
        float re = (float)f2d0;
        if (de > re)
            continue;
        if (CountOn_5833D0(e->id_04) > 0)
            continue;
        int k = CountOn_583290(e->id_04);
        int lim = 2 - k;
        for (i = 0; i < list_f8.count; i++) {
            if (k >= lim)
                break;
            T582730Unit* u = (T582730Unit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(i));
            if (!u || !u->Get_52BDA0() || u->state_48 > 2)
                continue;
            if (u->Get_52BDA0()->Id_5BF820() == 0x258)
                continue;
            if (u->Get_52BDA0()->Id_412BD0() == 0x2bc)
                continue;
            if (u->Get_52BDA0()->Id_412BD0() == 0x2c6)
                continue;
            if (!(u->Dist_52B460(e) <= 10.0f))
                continue;
            int id = u->id_04;
            if (list_cc8.Contains(id))
                continue;
            if (!u->Attack_1BC(e->id_04, u->Range_128(), 0, -1, -1, 0))
                continue;
            if (Order_57D850(u->id_04, e->x_38, e->y_3c, e->id_04, e->owner_0c->id_9c, 0, 0, -1, 0, 0x32))
                k++;
        }
    }
}

// 0x583290 — live candidates (list +0xF8) whose action targets target with
// action id 0x258.
MATCH_FUNC(0x583290)
int C_vt629C5C::CountOn_583290(int target)
{
    int n = 0;
    for (int i = 0; i < list_f8.count; i++) {
        T629C5CUnit* u = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(i));
        if (!u || !u->Get_52BDA0())
            continue;
        if (u->state_48 > 2)
            continue;
        if (u->Get_52BDA0()->Target_412C00() == target && u->Get_52BDA0()->Id_5BF820() == 0x258)
            n++;
    }
    return n;
}

// 0x5833D0 — the same count over list +0x118.
MATCH_FUNC(0x5833D0)
int C_vt629C5C::CountOn_5833D0(int target)
{
    int n = 0;
    for (int i = 0; i < list_118.count; i++) {
        T629C5CUnit* u = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_118.AtG(i));
        if (!u || !u->Get_52BDA0())
            continue;
        if (u->state_48 > 2)
            continue;
        if (u->Get_52BDA0()->Target_412C00() == target && u->Get_52BDA0()->Id_5BF820() == 0x258)
            n++;
    }
    return n;
}

// 0x583510 — count candidates (list +0xF8) whose action is 0x25A with state
// <= 2; *out counts those whose target object is type 0x1B.
// Matched by computing the target id into a local before the second lookup
// (scratch-register order follows the evaluation order).
MATCH_FUNC(0x583510)
int C_vt629C5C::CountTraders_583510(int* out)
{
    int n = 0;
    *out = 0;
    for (int i = 0; i < list_f8.count; i++) {
        T629C5CUnit* u = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list_f8.AtG(i));
        if (!u || !u->Get_52BDA0())
            continue;
        if (u->state_48 > 2)
            continue;
        if (u->Get_52BDA0()->Id_5BF820() != 0x25a)
            continue;
        int tid = u->Get_52BDA0()->Target_412C00();
        C_vt61CE24* t = player_f4->info_f0->clock_8c->GetObject_5EA420(tid);
        if (t && ((T629C5CType*)t->master_08)->id_16 == 0x1b)
            (*out)++;
        n++;
    }
    return n;
}

// 0x583670 — search the same list for tag 108 and a matching value field.
MATCH_FUNC(0x583670)
char C_vt629C5C::Contains_583670(int a2)
{
    int* v2 = *(int**)((char*)this + 661*4);   // groups_a1c next (+0xA54)
    int* v3 = (int*)this + 647;
    while (v2 != v3 && v2) {
        if (*(int*)((char*)v2 + 72) == 108 &&
            *(int*)((char*)v2 + 252) == a2)
            return 1;
        v2 = *(int**)((char*)v2 + 56);
    }
    return 0;
}

// Garrison building view for 0x5836B0: type hit points (+0x2A) and capacity
// (+0x30), garrison list (+0x24), hit points (+0x30), slot +0x128 range.
struct T5836B0Type { char pad_00[0x16]; short id_16; char pad_18[0x2a - 0x18]; short hp_2a; char pad_2c[0x30 - 0x2c]; unsigned char cap_30; };
struct T5836B0Units { int data; int count_4; };
class T5836B0Obj {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00C(); virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01C();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02C(); virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03C();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04C(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05C();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06C(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07C();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08C(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09C();
    virtual void v0A0(); virtual void v0A4(); virtual void v0A8(); virtual void v0AC(); virtual void v0B0(); virtual void v0B4(); virtual void v0B8(); virtual void v0BC();
    virtual void v0C0(); virtual void v0C4(); virtual void v0C8(); virtual void v0CC(); virtual void v0D0(); virtual void v0D4(); virtual void v0D8(); virtual void v0DC();
    virtual void v0E0(); virtual void v0E4(); virtual void v0E8(); virtual void v0EC(); virtual void v0F0(); virtual void v0F4(); virtual void v0F8(); virtual void v0FC();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10C(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11C();
    virtual void v120(); virtual void v124();
    virtual float Range_128();    // +0x128
    float Dist_52B460(void* o);
    int id_04;                    // +0x04
    T5836B0Type* type_08;         // +0x08
    char pad_0c[0x24 - 0x0c];
    T5836B0Units* units_24;       // +0x24
    char pad_28[0x30 - 0x28];
    float hp_30;                  // +0x30
};
// 0x5836B0 — garrison into building b (or the first 0x6D object) when it is
// above 20% hit points and threat is within its range - 0.5: up to min(20,
// free capacity) live candidates (list +0xF8) within 8 tiles that are not
// busy on task 0x258 (unless 0x2BC with 0x5BFA50 <= 50), via commander 0x58E4A0.
// Matched by walking the list through a pointer local (`l = &list_f8`):
// the strength-reduced read then comes out as [offset+data] like the
// original (units[n++] fixed the frame/store order).
MATCH_FUNC(0x5836B0)
void C_vt629C5C::Garrison_5836B0(C_vt61CE24* b, C_vt61CE24* threat)
{
    if (!b || !threat)
        return;
    T5836B0Obj* m;
    if (((T5836B0Obj*)b)->type_08->id_16 == 0x6d)
        m = (T5836B0Obj*)b;
    else
        m = (T5836B0Obj*)player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    if (!m)
        return;
    if (!(m->type_08->hp_2a * 0.2f < m->hp_30))
        return;
    float d = m->Dist_52B460(threat);
    if (m->Range_128() - 0.5f < d)
        return;
    int have = m->units_24 == 0 ? 0 : m->units_24->count_4;
    int room = 20;
    if (m->type_08->cap_30 - have <= 20)
        room = m->type_08->cap_30 - have;
    int n = 0;
    C_vt61CE24* units[20];
    T629C5CList* l = &list_f8;
    for (int i = 0; i < l->count; i++) {
        T629C5CUnit* u = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(l->AtG(i));
        if (!u || u->state_48 > 2)
            continue;
        if (u->Get_52BDA0()->Id_5BF820() == 0x258
            && (u->Get_52BDA0()->Id_412BD0() != 0x2bc || u->Get_52BDA0()->M_5BFA50() > 50))
            continue;
        if (u->Dist_52B460((C_vt61CE24*)m) <= 8.0f) {
            units[n++] = u;
            if (n >= room)
                break;
        }
    }
    if (n > 0)
        player_f4->info_f0->clock_8c->cmd_68->Order_58E4A0(units, n, 5, 0, (C_vt61CE24*)m, -1.0f, -1.0f, -1);
}

// 0x583930 — for each of the player's buildings (+0x1990) that is alive
// (state <= 2), holds units (+0x24 list) and is not busy (slot +0x104):
// when no live enemy (+0x36D8) it can see (slot +0xFC; 0x80 only for types
// with +0x6D) is within its range (slot +0x128, below 1 the type's +0x2C),
// order the player's own garrisoned units (not class 0x3B, +0x180 <= 0) out
// through the world's +0x68 commander (0x58E5E0).
// Matched by reading each list id into a local before the world lookup
// (the original evaluates the id first; fixed registers and frame slots too).
#ifndef MATCHED_NATIVE
struct T583930Type { char pad_00[0x16]; short class_16; char pad_18[0x2c - 0x18]; float f2c; char pad_30[0x6d - 0x30]; char f6d; };
struct T583930Info { char pad_00[0x9c]; int id_9c; };
class T583930Obj;
struct T583930Units { T583930Obj** data; int count; };
class T583930Obj {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C(); virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38(); virtual void m_3C();
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C(); virtual void m_50(); virtual void m_54(); virtual void m_58(); virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C(); virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88(); virtual void m_8C(); virtual void m_90(); virtual void m_94(); virtual void m_98(); virtual void m_9C();
    virtual void m_A0(); virtual void m_A4(); virtual void m_A8(); virtual void m_AC(); virtual void m_B0(); virtual void m_B4(); virtual void m_B8(); virtual void m_BC();
    virtual void m_C0(); virtual void m_C4(); virtual void m_C8(); virtual void m_CC(); virtual void m_D0(); virtual void m_D4(); virtual void m_D8(); virtual void m_DC();
    virtual void m_E0(); virtual void m_E4(); virtual void m_E8(); virtual void m_EC(); virtual void m_F0(); virtual void m_F4(); virtual void m_F8();
    virtual char Sees_FC(void* info);       // +0xFC
    virtual void m_100();
    virtual char Busy_104();                // +0x104
    virtual void m_108(); virtual void m_10C(); virtual void m_110(); virtual void m_114(); virtual void m_118(); virtual void m_11C(); virtual void m_120(); virtual void m_124();
    virtual float Range_128();              // +0x128
    float Dist_52B460(T583930Obj* o);
    int id_04;                    // +0x04
    T583930Type* type_08;         // +0x08
    T583930Info* owner_0c;        // +0x0C
    char pad_10[0x24 - 0x10];
    T583930Units* units_24;       // +0x24
    char pad_28[0x48 - 0x28];
    unsigned char state_48;       // +0x48
    char pad_49[0x180 - 0x49];
    int f180;                     // +0x180
};
class T583930Cmd { public: void Order_58E5E0(T583930Obj** objs, int n, float x, float y, int kind, int target); };
struct T583930World { char pad_00[0x68]; T583930Cmd* cmd_68; T583930Obj* Get_5EA420(int id); };
struct T583930InfoW { char pad_00[0x8c]; T583930World* world_8c; char pad_90[0x9c - 0x90]; int id_9c; };
#endif
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
MATCH_FUNC(0x583930)
void C_vt629C5C::Garrison_583930()
{
#ifndef MATCHED_NATIVE
    int n = player_f4->list_1990.count;
    for (int i = 0; i < n; i++) {
        int id = player_f4->list_1990.AtG(i);
        T583930Obj* b = ((T583930InfoW*)player_f4->info_f0)->world_8c->Get_5EA420(id);
        if (!b || b->state_48 > 2 || !b->units_24 || b->units_24->count < 1 || b->Busy_104())
            continue;
        int m = player_f4->list_36d8.count;
        int found = 0;
        for (int j = 0; j < m; j++) {
            int eid = player_f4->list_36d8.AtG(j);
            T583930Obj* e = ((T583930InfoW*)player_f4->info_f0)->world_8c->Get_5EA420(eid);
            if (!e || e->state_48 > 2)
                continue;
            char s = e->Sees_FC(player_f4->info_f0);
            if (!s)
                continue;
            if (s == (char)0x80 && !e->type_08->f6d)
                continue;
            float range = b->Range_128();
            if (range < 1.0f)
                range = b->type_08->f2c;
            if (b->Dist_52B460(e) <= range) {
                found = 1;
                break;
            }
        }
        if (found)
            continue;
        for (int k = 0; k < b->units_24->count; k++) {
            T583930Obj* u = b->units_24->data[k];
            if (u && u->f180 <= 0
                && u->owner_0c->id_9c == ((T583930InfoW*)player_f4->info_f0)->id_9c
                && u->type_08->class_16 != 0x3b) {
                T583930InfoW* info = (T583930InfoW*)player_f4->info_f0;
                info->world_8c->cmd_68->Order_58E5E0(&b, 1, -1.0f, -1.0f, 3, u->id_04);
            }
        }
    }
#endif
}

// 0x583C40 — push every idle (action id -1) live unit of list within range of
// src out to dist tiles away from src along the src->unit direction.
MATCH_FUNC(0x583C40)
void C_vt629C5C::Scatter_583C40(C_vt61CE24* src, T629C5CList* list, float range, float dist)
{
    if (!src || list->count <= 0)
        return;
    for (int i = 0; i < list->count; i++) {
        T629C5CUnit* o = (T629C5CUnit*)player_f4->info_f0->clock_8c->GetObject_5EA420(list->AtG(i));
        if (!o || !o->Get_52BDA0() || o->state_48 > 2 || o->Get_52BDA0()->Id_5BF820() != -1)
            continue;
        if (src->Dist_52B460(o) <= range) {
            float dx = o->world_x_38 - src->world_x_38;
            float dy = o->world_y_alias_3c - src->world_y_alias_3c;
            float d = dx * dx + dy * dy;
            if (d >= 1e-7f) {
                float inv = (float)(1.0 / sqrt(d));
                Order_57BED0(o->id_04, inv * dx * dist + o->world_x_38, inv * dy * dist + o->world_y_alias_3c, 0.0f, 50);
            }
        }
    }
}

// 0x583DD0 — at most every 3 s: scatter list +0x148 (8 tiles) away from a
// class-0x2D object id, list +0x118 (4 tiles) from anything else.
// Matched by re-reading the class field in each select (a shared `c` local
// let VC6 thread the second `c == 0x2d` test into the first) and reading the
// 3/4/8 ranges from their rdata globals.
extern float g_629d80;    // 3.0f
extern float g_629d84;    // 4.0f
extern float g_629d88;    // 8.0f
MATCH_FUNC(0x583DD0)
void C_vt629C5C::Scatter_583DD0(int id)
{
    unsigned int now = player_f4->info_f0->clock_8c->time_10;
    if (now - time_109c < 3000)
        return;
    time_109c = now;
    C_vt61CE24* o = player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (!o)
        return;
    T629C5CList* list = ((T582160Type*)o->master_08)->class_10 == 0x2d ? &list_148 : &list_118;
    float d = ((T582160Type*)o->master_08)->class_10 == 0x2d ? g_629d88 : g_629d84;
    Scatter_583C40(o, list, g_629d80, d);
}

// 0x583E60 — at most every 3 s: when the map (+0x34, 0x481740) reports 2 at
// object id's tile, stop it there (commander +0x68) and scatter lists +0x118
// and +0xF8 5 tiles away from it.
MATCH_FUNC(0x583E60)
void C_vt629C5C::ScatterFrom_583E60(int id)
{
    unsigned int now = player_f4->info_f0->clock_8c->time_10;
    if (now - time_1098 < 3000)
        return;
    time_1098 = now;
    C_vt61CE24* o = player_f4->info_f0->clock_8c->GetObject_5EA420(id);
    if (!o)
        return;
    if (player_f4->info_f0->clock_8c->map_34->M_481740((int)o->world_x_38, (int)o->world_y_alias_3c) != 2)
        return;
    player_f4->info_f0->clock_8c->cmd_68->Order_58E5E0(&o, 1, o->world_x_38, o->world_y_alias_3c, 0, -1);
    Scatter_583C40(o, &list_118, 2.0f, 5.0f);
    Scatter_583C40(o, &list_f8, 2.0f, 5.0f);
}

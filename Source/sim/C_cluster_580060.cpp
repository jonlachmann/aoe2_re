// C_cluster_580060 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views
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

// TribeTacticalAIModule (AI +0x40E4 object) unit-group methods.
MATCH_FUNC(0x580060)
int TribeTacticalAIModule::RemoveUnit_580060(int unit)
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
T629C5CGroup* TribeTacticalAIModule::FindGroup_5800B0(int unit)
{
    T629C5CGroup* g;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if (g->Has_570A70(unit) == 1)
            return g;
    }
    return 0;
}

MATCH_FUNC(0x5800F0)
int TribeTacticalAIModule::CountGroups_5800F0(int type, int sub)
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
int TribeTacticalAIModule::SumGroupUnits_580140(int type)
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
int TribeTacticalAIModule::SiteCount_5801A0()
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
// 2026-12-21 (wave 5) MATCH: the group's f_f4 read through an inline accessor at the Radius call
// (accessor sweep, 37 -> 5), one function-scope `float h` for both loops (the two h symbols shifted the
// inlined AtG's symbol id: SIB order of the list load, 5 -> 4) and the permuter's `(g->y_118)` parens on
// the first hi[1] undone (they added an f32 no-op node: Decay's argument loads, 4 -> 0).
static inline int GroupF4_580290(T629C5CGroup* g) { return g->count_f4; }
MATCH_FUNC(0x580290)
void TribeTacticalAIModule::Paint_580290(C_vt620BF8* map)
{
    T629C5CGroup* g;
    float h;
    struct { int lo[2]; int hi[2]; } q;
    for (g = groups_a1c.next_38; g != &groups_a1c && g; g = g->next_38) {
        if (g->x_114 == -1.0f)
            continue;
        int r = player_f4->sites_1658.Radius_564E80(GroupF4_580290(g));
        h = (float)(r / 2);
        q.hi[0] = (int)(g->x_114 - h);
        q.hi[1] = (int)(g->y_118 - h);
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
        RGE_Static_Object* o = player_f4->Get_410F20(list_128.AtG(i));
        if (!o)
            continue;
        q.lo[0] = (int)o->world_x_38;
        q.lo[1] = (int)o->world_y_3c;
        player_f4->sites_1658.Clamp_564E20(q.lo);
        q.hi[0] = (int)o->world_x_38;
        q.hi[1] = (int)o->world_y_3c;
        player_f4->sites_1658.Clamp_564E20(q.hi);
        ((T580290Map*)map)->FillRect_473710(q.lo[0], q.lo[1], q.hi[0], q.hi[1], 0xff);
        h = (float)player_f4->sites_1658.Radius_564E80(1);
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
void TribeTacticalAIModule::Mark_580640(int id, char x, char y)
{
    struct { char x, y, flag; } t;
    t.x = x;
    t.y = y;
    t.flag = 1;
    player_f4->info_f0->Mark_44(id, &t, 1);
}

MATCH_FUNC(0x580680)
void TribeTacticalAIModule::M_580680(int id)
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
// 2026-12-21 (wave 6, 26 -> 25): `by` declared/initialised before `bx` (declmove.py). Case 5 spellings
// (`*(xy + 1) +=`, `r + xy[1]`, a py pointer, `-= -r`): 26..30.
// 2026-12-21 (wave 6, 25 -> 24): the IsSet test reads player_f4 through an inline accessor (accgreedy.py;
// the other six sites alone: 25..28).
static inline C_vt629C5C_Owner* PlayerF4_5806B0(TribeTacticalAIModule* t) { return t->player_f4; }
WIP_FUNC(0x5806B0)
int TribeTacticalAIModule::Locate_5806B0(int id, int* xy)
{
    T629C5CUnit* u = (T629C5CUnit*)player_f4->Get_410F20(id);
    if (!u)
        return 0;
    char c = u->Sound_52BEA0();
    RGE_Static_Object* m = player_f4->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    int by = -1;
    int bx = -1;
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
                    && PlayerF4_5806B0(this)->sites_1658.IsSet_55EAD0(xy[0], xy[1]) != 1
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
T629C5CRec* TribeTacticalAIModule::AddRec_580950(int id)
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
int TribeTacticalAIModule::RemoveRec_580A20(int id)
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

// A player of the world (the AI's info +0xF0 is one): slot +0x1C ally test,
// +0x4C message.
#include "ui/C_vt622368.hpp"   // folded: T580BF0Player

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

// 0x5812A0 — this unused (called from 0x43F532): o is usable when its type
// (+0x08) has no +0x1B1 flag and slot +0x118 is at least 0.81.
struct T5812A0Type { char pad_00[0x1b1]; char f1b1; };

// 0x581340 — form new groups (type 100 from 0x57E4E0's candidates at sn[227]%,
// type 102 from 0x57F0E0's at sn[228]%): split list +0xCB8 with the grouping
// helper (0x43F460, radius sn[230]) and fill one numbered group per split.
#include "game/C_cluster_43EB70.hpp"
extern T43EB70 g_665660;
extern int g_6670ac_581340;
extern unsigned int g_629d04_581340;

// 0x5815E0 — respond to an attack on unit `id` by `target`: collect nearby
// defenders (candidate list +0x118, then list +0xF8), estimate the fight with
// world +0x1E4 (0x440760) and either send everyone at the attacker or (mode 1)
// counter-attack, sending ranged/class-4 units to the nearest type-0x6D site.
static inline RGE_Game_World* W5815E0() { return g_game_6645c4->world_41C; }

// 0x582100 — free every node of the +0xF30 list (sentinel embedded in the
// module; links +0x11C / +0x120).
extern void __cdecl sub_5F90B0(void* p);

// 0x582160 — tracked record i is idle (+0x04 0/-1), its unit's action target
// is not a dead (state 2) class-0x30 object, the unit is not in list +0xCC8,
// and it is within 10 tiles of target.
#include "ui/C_vt621200.hpp"   // folded: T582160Type, T582250Type

// 0x582250 — time-sliced retargeting pass (start, budget; 0 = out of time):
// phase 2 walks the unit groups (+0xA1C) of type 0x64 near the town center
// (0x6D) and moves each to the site map's (+0x1658) better target; phase 1
// retargets ungrouped candidates (+0x118); phase 3 the +0xF8 units when
// nothing was retargeted. +0x1084 phase, +0x1088 resume index.
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0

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

// Unit view for 0x582730: current action list (+0x130), slots +0x128 range
// and +0x1BC attack test.
struct T582730Cur { int vtbl; short kind_4; };
class T582730Acts { public: T582730Cur* Cur_406170(); };
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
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
    RGE_Master_Static_Object* type_08;         // +0x08
    class RGE_Player* owner_0c; // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char state_48;       // +0x48
    char pad_49[0x130 - 0x49];
    T582730Acts* acts_130;        // +0x130
    float Dist_52B460(void* o);
};
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "sim/C_vt627094.hpp"   // folded: T582730Obj

// Garrison building view for 0x5836B0: type hit points (+0x2A) and capacity
// (+0x30), garrison list (+0x24), hit points (+0x30), slot +0x128 range.
#include "types/game/T5836B0Units.h"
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
    RGE_Master_Static_Object* type_08;         // +0x08
    char pad_0c[0x24 - 0x0c];
    T5836B0Units* units_24;       // +0x24
    char pad_28[0x30 - 0x28];
    float hp_30;                  // +0x30
};

// 0x583930 — for each of the player's buildings (+0x1990) that is alive
// (state <= 2), holds units (+0x24 list) and is not busy (slot +0x104):
// when no live enemy (+0x36D8) it can see (slot +0xFC; 0x80 only for types
// with +0x6D) is within its range (slot +0x128, below 1 the type's +0x2C),
// order the player's own garrisoned units (not class 0x3B, +0x180 <= 0) out
// through the world's +0x68 commander (0x58E5E0).
// Matched by reading each list id into a local before the world lookup
// (the original evaluates the id first; fixed registers and frame slots too).
#ifndef MATCHED_NATIVE
class T583930Obj;
#include "ui/T49AD80List.hpp"   // folded: AttachList627428, GarList52E420, List537610, S52AE20A, S531B00Node, T53ECA0Group, T583930Units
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
    RGE_Master_Static_Object* type_08;         // +0x08
    RGE_Player* owner_0c;        // +0x0C
    char pad_10[0x24 - 0x10];
    T49AD80List* units_24;       // +0x24
    char pad_28[0x48 - 0x28];
    unsigned char state_48;       // +0x48
    char pad_49[0x180 - 0x49];
    int f180;                     // +0x180
};
class T583930Cmd { public: void Order_58E5E0(T583930Obj** objs, int n, float x, float y, int kind, int target); };
struct T583930InfoW { char pad_00[0x8c]; RGE_Game_World* world_8c; char pad_90[0x9c - 0x90]; int id_9c; };
#endif

// 0x583DD0 — at most every 3 s: scatter list +0x148 (8 tiles) away from a
// class-0x2D object id, list +0x118 (4 tiles) from anything else.
// Matched by re-reading the class field in each select (a shared `c` local
// let VC6 thread the second `c == 0x2d` test into the first) and reading the
// 3/4/8 ranges from their rdata globals.
extern float g_629d80;    // 3.0f
extern float g_629d84;    // 4.0f
extern float g_629d88;    // 8.0f

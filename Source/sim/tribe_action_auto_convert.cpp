// tribe_action_auto_convert.cpp: TU200 of the original link order (0x53CC60-0x53D850), medium confidence; name: inferred: core vt:0x6280B4 TRIBE_Action_Auto_Convert.
// Classes: vt:0x6280B4 nv:0x53D4A0; TRIBE action code 0x6B (107; attack-style: finds and engages the next target)
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_53D4A0.cpp, Source/sim/C_vt6280B4.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt6280B4.cpp
#include "ptrint.h"
#include "sim/C_vt628448.hpp"
#include "globals.hpp"
#include "game/C_cluster_422A40.hpp"
#include "C_vt6280B4.hpp"

// 0x53CC60 — three-argument constructor wrapper with type word 0x6B.
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
#include "app/C_vt61CAB4.hpp"
extern char g_vt_6280B4;

// 0x53CC90 — ctor (unit, type, target): base action 0x409600(unit, 1),
// vptr 0x6280B4, code 0x6B, then aim at the target (0x409AD0).
#ifndef MATCHED_NATIVE
class T53CC90Action {
public:
    T53CC90Action(PTRINT unit, int a2);
    ~T53CC90Action();
    virtual void V0();
    void Hook_409AD0(PTRINT target);
    short code_04;                // +0x04
    char pad_06[0x30 - 0x06];
    PTRINT type_30;                  // +0x30
};
class C_vt6280B4_53CC90 : public T53CC90Action {
public:
    C_vt6280B4_53CC90(PTRINT unit, PTRINT type, PTRINT target);
};
#endif

// 0x53CD00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6280B4f;

// 0x53CD40 — thiscall forwarder to 0x4098D0.
class T4098D0 {
public:
    void Save_4098D0(PTRINT a1);
};

// 0x53D0E0 — pick the enemy player to attack: tally the living, idle
// (state 2) non-scenery objects of every player within 3 tiles; a unit 0x252
// against a player with attribute 0x184 > 0 weighs +100 ("special"). Seeing
// our own special object gives up. One candidate wins outright; else the
// nearest (no specials) or the most numerous. Returns the player table entry.
// WIP: control flow, fills and stack frame shape match; register allocation
// differs (original keeps x0 in ebp and the map in ebx->[esp+0x28], `mov di,ax`
// for the x ftol; ours puts the map in ebp, y1 in bx, slots shifted by 4).
extern float g_flt_999_628114;

// ---- from Source/sim/C_cluster_53D4A0.cpp
// C_cluster_53D4A0 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_53D4A0.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <math.h>

// 0x53D4A0 — three-argument wrapper reading the field at +8.
class T53Obj;
class TRIBE_Player;

#ifndef MATCHED_NATIVE

class T53Unit;
class T53List;
#include "engine-late/C_visgrid.hpp"
class RGE_Game_World;
class RGE_Master_Static_Object;

// Object at arg1: a vtable-bearing unit record.
#define V53(n) virtual void s##n##_();
class T53Obj {
public:
    V53(0) V53(1) V53(2) V53(3)
    V53(4) V53(5) V53(6) V53(7)
    V53(8) V53(9) V53(10) V53(11)
    V53(12) V53(13) V53(14) V53(15)
    V53(16) V53(17) V53(18)
#undef V53
    virtual void s19_(TRIBE_Player* p);        // +0x4C
    // 20..41: no-argument slots
#define V53(n) virtual void s##n##_();
    V53(20) V53(21) V53(22) V53(23)
    V53(24) V53(25) V53(26) V53(27)
    V53(28) V53(29) V53(30) V53(31)
    V53(32) V53(33) V53(34) V53(35)
    V53(36) V53(37) V53(38) V53(39)
    V53(40) V53(41)
#undef V53
    virtual void s42_(T53Unit* place, float x, float y, float z);  // +0xA8
    virtual void s43_();                 // +0xAC
    virtual void s44_();                 // +0xB0

    int id_4;                     // +0x04
    RGE_Master_Static_Object* type_8;              // +0x08 type record
    TRIBE_Player* owner_c;              // +0x0C player
    char pad_10[0x38 - 0x10];
    float f38;                    // +0x38
    float f3c;                    // +0x3C
    float f40;                    // +0x40
    char pad_44[0x48 - 0x44];
    unsigned char b48;            // +0x48
};

#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0

class T53Unit {
public:
    char pad_00[0x38];
    float f38;                    // +0x38
    float f3c;                    // +0x3C
    float f40;                    // +0x40
};

class T53List {
public:
    char pad_00[4];
    void** items_4;               // +0x04
    int count_8;                  // +0x08
    T53Unit* NearestReachable_49A6F0(int type1, int type2, float x, float y,
                                     char byOwner, unsigned char owner, void* ref);
};

struct T53Tile {
    char pad_00[0xd];
    unsigned char count_d;        // +0x0D
    char pad_e[0x14 - 0xe];
    T53Obj** objs_14;             // +0x14
    char pad_18[0x1c - 0x18];     // tile size 28
};

#include "ui/C_vt6213C0.hpp"   // folded: T53Map

#include "engine-late/C_vt62D238.hpp"   // folded: T53World

#include "sim/C_vt62B5A0.hpp"   // folded: T546CC0Player, T53Plr, T5C2100Player, S593D30Arg, T590AFFPlayer, T59D370Self, T59EF90Vt, T59F2A0Vt, T5A0F60Self, T5A13A0Self, T5A19C0Vt

class T53Flash {
public:
    void Flash_5D3AA0(int id, int ms, int kind, int clear);
};

class T53View5C {
public:
    void AddPing_5C3260(T53Obj* o, int a);
};

class T53AI {
public:
    int NoteObject_55FF90(T53Obj* o, int flag);
};

#include "game/C_cluster_422A40.hpp"

#include "globals.hpp"

#else

#endif

MATCH_FUNC(0x53CC60)
TRIBE_Action_Auto_Convert* TRIBE_Action_Auto_Convert::Init_53CC60(int a1, PTRINT a2)
{
    Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_6280B4;
    this->actionType_04 = 0x6b;
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x53CC90)
C_vt6280B4_53CC90::C_vt6280B4_53CC90(PTRINT unit, PTRINT type, PTRINT target)
    : T53CC90Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x6b;
    Hook_409AD0(target);
}
#endif

MATCH_FUNC(0x53CD00)
TRIBE_Action_Auto_Convert* TRIBE_Action_Auto_Convert::Init_53CD00(PTRINT a1, RGE_Task* a2, float a3, float a4, float a5)
{
    Init_409600(a1, 1);
    this->task_30 = (a2);
    *(void**)this = &g_vt_6280B4f;
    this->actionType_04 = 0x6b;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->targetZ_28 = a5;
    return this;
}

MATCH_FUNC(0x53CD40)
void C_vt628448::Save_53CD40(PTRINT a1)
{
    Save_4098D0(a1);
}

// 0x53CD50 — vtable +0x1C: on a set flag re-enter state 5 (target held),
// 4 (a move position is set) or 6.
MATCH_FUNC(0x53CD50)
void TRIBE_Action_Auto_Convert::Activate_53CD50(unsigned char on)
{
    if (on)
    {
        if (target_10)
        {
            SetState_4015F0(5);
            return;
        }
        if (targetX_20 != -1.0f && targetY_24 != -1.0f)
        {
            SetState_4015F0(4);
            return;
        }
        SetState_4015F0(6);
    }
}

// 0x53CD90 — vtable +0x5C: store the state byte, then 4 = queue a 0x44 move
// action to (+0x20,+0x24,+0x28) via ctor 0x4073F0, 5 = copy the +0x10 target
// position and queue a 0x407460 action (range 1.0 for unit 0x252 vs target
// kind 0x50), 10 = set +0x2C speed. A queued action re-enters with state 6;
// a failed new calls slot +0x54(0) and resets the position to -1. Source
// case order 4,5,10 gives the EH state numbers (0, 1).
MATCH_FUNC(0x53CD90)
void TRIBE_Action_Auto_Convert::SetState_53CD90(unsigned char s)
{
    state_0c = s;
    switch (s)
    {
    case 4:
    {
        subActions_34->Clear_4058C0();
        T53CD90Action4* a = new T53CD90Action4(((RGE_Static_Object*)actor_08), targetX_20, targetY_24, targetZ_28, 0, ((PTRINT)task_30->moveGfx_34));
        if (a)
        {
            subActions_34->Prepend_405F00(a);
            SetState_4015F0(6);
            return;
        }
        SetTarget_402960(0);
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        break;
    }
    case 5:
    {
        subActions_34->Clear_4058C0();
        float range = 0.0f;
        targetX_20 = target_10->world_x_38;
        targetY_24 = target_10->world_y_3c;
        targetZ_28 = target_10->world_z_40;
        if (actor_08->master_08->id_10 == 0x252 && target_10->master_08->type_04 == 0x50)
            range = 1.0f;
        T53CD90Action5* a = new T53CD90Action5(((RGE_Static_Object*)actor_08), target_10, range, ((PTRINT)task_30->moveGfx_34));
        if (a)
        {
            subActions_34->Prepend_405F00(a);
            SetState_4015F0(6);
            return;
        }
        SetTarget_402960(0);
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        break;
    }
    case 10:
        if (actor_08 && ((RGE_Static_Object*)actor_08)->owner_0c->player_id == 0)
        {
            timer_2C = 0.5f;
            return;
        }
        timer_2C = 1.0f;
        return;
    }
}

// 0x53CF70 — vtable +0x28 update: a failed action (status 1..5) clears the
// list, resets the position and calls +0x54(0). Then by state: 10 = count the
// +0x2C delay down by the world tick (to state 6 at 0), 6 = pick a target via
// 0x53D0E0 (queue it, else state 10), 100 = stop the unit and re-target, then
// state 6; 1 = done (returns 1). Case order follows the body addresses.
MATCH_FUNC(0x53CF70)
unsigned char TRIBE_Action_Auto_Convert::Update_53CF70()
{
    if (subActions_34->Check_4060A0())
    {
        unsigned char r = subActions_34->Status_10();
        if (r > 0 && r <= 5)
        {
            subActions_34->Clear_4058C0();
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            SetTarget_402960(0);
        }
    }
    switch (state_0c)
    {
    case 10:
        timer_2C -= ((RGE_Static_Object*)actor_08)->owner_0c->world_8c->delta_sec_a8;
        if (timer_2C <= 0.0)
        {
            SetState_4015F0(6);
            return 0;
        }
        break;
    case 6:
    {
        int t = PickEnemy_53D0E0();
        if (t)
        {
            subActions_34->Clear_4058C0();
            M_53D4A0(t);
            return 0;
        }
        SetState_4015F0(10);
        break;
    }
    case 100:
        ((T6280B4UnitV*)actor_08)->Stop_B0();
        ((T6280B4UnitV*)actor_08)->Set_4C(*((int*)((RGE_Static_Object*)actor_08)->owner_0c->world_8c->players_4c));
        SetState_4015F0(6);
        return 0;
    case 1:
        return 1;
    }
    return 0;
}

// Bucket RA-CS (docs/wip_analysis.md). `float dist[9]` declared before
// `int cnt[9]` (applied) fixes the array slots: permute score 160->62. Still
// RA-CS: orig computes y1 before x1, keeps cx in di (`mov di,ax`), x0 in ebp,
// map in ebx; permute.py --climb 8 finds nothing further.
// W11: orig `mov di,ax` keeps cx (short) in edi across the second ftol and
// x0 in ebp; x1 before cy, `x1 = cx; x1 += 3`: no change.
// WIP: 82 instructions differ (was 99; permute: reordered x0/cy/x1/y0/x1 declarations, comm swap 0x1b == c, swapped cnt += 100/special = 1, map/n reorder; cleaned pad). Left: register allocation/scheduling differences.
// WIP: 1 instructions differ (was 34; blk-near: moved x0 declaration before cy so x0 computes before second ftol; matches register allocation, only mov di,ax vs mov edi,eax left).
// blk-near 2026-12-18: 6 tries + guided_search improved base, best blk 1 (was 34; move x0 before cy); kept improvement, no drop.
// Tried x0 before cy (34 -> 1), remove cx cast (1), split cx decl/assign (1), cast through int (1), implicit int->short (1), split x0 = cx; x0 -= 3 (1); guided_search improved 1 -> 1.
// logic-check 2026-12-16: imms 0/1 = codegen: x-3 is add edi,-3 in ours vs lea ebp,[edi-3] in the original
// close-WIP 2026-12-18: no cx local; x0/x1 both from (short)u->x_38 (CSE'd short temp gives `mov di,ax`) -> MATCH.
MATCH_FUNC(0x53D0E0)
int TRIBE_Action_Auto_Convert::PickEnemy_53D0E0()
{
    RGE_Static_Object* u = actor_08;
    short x0 = (short)u->world_x_38 - 3;
    short cy = (short)u->world_y_3c;
    short y0 = cy - 3;
    short y1 = cy + 3;
    short x1 = (short)u->world_x_38 + 3;
    RGE_Game_World* w = u->owner_0c->world_8c;
    float dist[9];
    int cnt[9];
    T6280B4Map* map = ((T6280B4Map*)w->map_34);
    int me = u->owner_0c->player_id;
    int n = w->player_count_48;
    int i;
    for (i = 0; i < n; i++) {
        cnt[i] = 0;
        dist[i] = 999.0f;
    }
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= map->width_8)
        x1 = map->width_8 - 1;
    if (y1 >= map->height_c)
        y1 = map->height_c - 1;
    int own = 0;
    int special = 0;
    for (short y = y0; y <= y1; y++) {
        for (short x = x0; x <= x1; x++) {
            for (int k = 0; k < map->rows_8e8c[y][x].count_d; k++) {
                RGE_Static_Object* o = map->rows_8e8c[y][x].objs_14[k];
                RGE_Player* op = o->owner_0c;
                int id = op->player_id;
                if (id == 0)
                    continue;
                short c = o->master_08->cls_16;
                if (c == 1 || c == 0x2a || 0xb == c || c == 0xe || c == 0x1e || c == 0x3a
                    || c == 3 || c == 0x34 || 0x1b == c || c == 0x27 || c == 0x31 || c == 0x25)
                    continue;
                if (o->object_state_48 != 2)
                    continue;
                RGE_Static_Object* self = actor_08;
                int sp = 0;
                if (self->master_08->id_10 == 0x252 && ((T6280B4Res*)op->attrs)->f184 > 0.0f)
                    sp = 1;
                if (id == me) {
                    if (sp)
                        return 0;
                    own = 1;
                }
                cnt[id]++;
                if (sp) {
                    special = 1;
                    cnt[id] += 100;
                }
                float d = o->Dist_52B460(self);
                if (d < dist[id])
                    dist[id] = d;
            }
        }
    }
    if (own && !special)
        return 0;
    int best = -1;
    short found = 0;
    short found_s1 = found;
    for (i = 1; i < n; i++) {
        if (cnt[i] > 0) {
            found_s1++;
            best = i;
        }
    }
    if (found_s1 == 0)
        return 0;
    if (found_s1 == 1) {
        if (best > 0)
            return ((int*)((RGE_Static_Object*)actor_08)->owner_0c->world_8c->players_4c)[best];
        return 0;
    }
    if (found_s1 > 1) {
        if (!special) {
            float m = g_flt_999_628114;
            best = -1;
            for (i = 1; i < n; i++) {
                if (dist[i] < m) {
                    m = dist[i];
                    best = i;
                }
            }
            if (best > 0)
                return ((int*)((RGE_Static_Object*)actor_08)->owner_0c->world_8c->players_4c)[best];
            return 0;
        }
        best = -1;
        int most = 0;
        for (i = 1; i < n; i++) {
            if (cnt[i] > most) {
                most = cnt[i];
                best = i;
            }
        }
        if (best > 0)
            return ((int*)((RGE_Static_Object*)actor_08)->owner_0c->world_8c->players_4c)[best];
    }
    return 0;
}

MATCH_FUNC(0x53D4A0)
void C_cluster_53D4A0::M_53D4A0(PTRINT a1)
{
    NotifyNearby_53D4C0((T53Obj*)this->field_08, (TRIBE_Player*)a1, 1);
}

#ifndef MATCHED_NATIVE
// 0x53D4C0 — reachable-unit lookup and a 7x7 tile scan for the same type,
// then a recursive notification pass over matching cell objects.
MATCH_FUNC(0x53D4C0)
void C_cluster_53D4A0::NotifyNearby_53D4C0(T53Obj* a1, TRIBE_Player* a2, int a3)
{
    a1->s44_();
    a1->s19_(a2);
    if (a2->Get_48F970() && a2->view_1068)
        ((T53AI*)((char*)a2->view_1068 + 0x1658))->NoteObject_55FF90(a1, 0);

    if (a2 == (TRIBE_Player*)g_game_6645c4->CurrentPlayer_41F840()) {
        void* flash = g_game_6645c4->slot_011();
        if (flash)
            ((T53Flash*)flash)->Flash_5D3AA0(a1->id_4, 0x5dc, 2, 4);
        if (a3 && a1->type_8->id_10 == 0x252) {
            g_game_6645c4->PlaySound_4222C0(0x25, 0, 0);
            void* view = g_game_6645c4->slot_012();
            if (view)
                ((T53View5C*)view)->AddPing_5C3260(a1, 1);
            if (g_game_6645c4->helpMode_B48 && g_chat_log_664524)
                g_chat_log_664524->AddLine_422A80(
                    0, g_game_6645c4->GetStringStatic_020(0x29129), -1, 1);
        }
    }

    if (a1->type_8->id_10 == 0x252 && a1->owner_c->Get_48F970()) {
        T53Unit* u = ((T53List*)a1->owner_c->list_78)->NearestReachable_49A6F0(
            0x6d, 0x44, a1->f38, a1->f3c, 1, 2, 0);
        if (u)
            a1->s42_(u, u->f38, u->f3c, u->f40);
    }

    if (a1->type_8->id_10 == 0x252) {
        int x1 = (int)a1->f38 + 3;
        int x0 = (int)a1->f38 - 3;
        int y0 = (int)a1->f3c - 3;
        int y1 = (int)a1->f3c + 3;
        RGE_Map* map = a1->owner_c->world_8c->map_34;
        if (x0 < 0)
            x0 = 0;
        if (y0 < 0)
            y0 = 0;
        if (x1 >= map->width)
            x1 = map->width - 1;
        if (y1 >= map->height)
            y1 = map->height - 1;
        for (int x = x0; x <= x1; x++) {
            for (int y = y0; y <= y1; y++) {
                if (((VisGrid*)a1->owner_c->visible_88)->Get_5DDB50(x, y) == 0xf) {
                    T53Tile* cell = &((T53Tile**)map->rows)[y][x];
                    for (int k = 0; k < cell->count_d; k++) {
                        T53Obj* obj = cell->objs_14[k];
                        if (obj->type_8->id_10 != 0x252)
                            continue;
                        if (obj->owner_c->player_id != 0)
                            continue;
                        if (obj->b48 != 2)
                            continue;
                        this->NotifyNearby_53D4C0(obj, a2, 0);
                    }
                }
            }
        }
    }
    goto done;
done:;
}
#endif

#ifdef MATCHED_NATIVE
MATCH_FUNC(0x53D4C0)
void C_cluster_53D4A0::NotifyNearby_53D4C0(T53Obj* a1, TRIBE_Player* a2, int a3)
{
    (void)a1; (void)a2; (void)a3;
}
#endif

// 0x53D750 — vtable +0x2C: drop a running action (clear the list, reset the
// position, clear the target), then state 6.
MATCH_FUNC(0x53D750)
int TRIBE_Action_Auto_Convert::Stop_53D750()
{
    if (subActions_34->Check_4060A0())
    {
        subActions_34->Clear_4058C0();
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        SetTarget_402960(0);
    }
    SetState_4015F0(6);
    return 1;
}

// 0x53D790 — vtable +0x30: attack a target object (state 5) or move to a
// position (state 4).
MATCH_FUNC(0x53D790)
int TRIBE_Action_Auto_Convert::MoveTo_53D790(RGE_Static_Object* t, float x, float y, float z)
{
    if (t)
    {
        SetTarget_402960(0);
        SetTarget_402960((t));
        SetState_4015F0(5);
        return 1;
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetState_4015F0(4);
    return 1;
}

// 0x53D7F0 — vtable +0x34: as 0x53D790 without dropping the old target first.
MATCH_FUNC(0x53D7F0)
int TRIBE_Action_Auto_Convert::Work_53D7F0(RGE_Static_Object* t, float x, float y, float z)
{
    if (t)
    {
        SetTarget_402960((t));
        SetState_4015F0(5);
        return 1;
    }
    SetTarget_402960(0);
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetState_4015F0(4);
    return 1;
}

#include "sim/C_vt628448.hpp"
#include "C_vt6280B4.hpp"


// 0x53CC60 — three-argument constructor wrapper with type word 0x6B.
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
extern char g_vt_6280B4;
MATCH_FUNC(0x53CC60)
C_vt6280B4* C_vt6280B4::Init_53CC60(int a1, int a2)
{
    ((C_vt61C524*)this)->Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_6280B4;
    this->actionType_04 = 0x6b;
    return this;
}

// 0x53CC90 — ctor (unit, type, target): base action 0x409600(unit, 1),
// vptr 0x6280B4, code 0x6B, then aim at the target (0x409AD0).
#ifndef MATCHED_NATIVE
class T53CC90Action {
public:
    T53CC90Action(int unit, int a2);
    ~T53CC90Action();
    virtual void V0();
    void Hook_409AD0(int target);
    short code_04;                // +0x04
    char pad_06[0x30 - 0x06];
    int type_30;                  // +0x30
};
class C_vt6280B4_53CC90 : public T53CC90Action {
public:
    C_vt6280B4_53CC90(int unit, int type, int target);
};
MATCH_FUNC(0x53CC90)
C_vt6280B4_53CC90::C_vt6280B4_53CC90(int unit, int type, int target)
    : T53CC90Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x6b;
    Hook_409AD0(target);
}
#endif

// 0x53CD00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6280B4f;
MATCH_FUNC(0x53CD00)
C_vt6280B4* C_vt6280B4::Init_53CD00(int a1, S589AF0* a2, float a3, float a4, float a5)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->task_30 = (S589AF0*)(a2);
    *(void**)this = &g_vt_6280B4f;
    this->actionType_04 = 0x6b;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->targetZ_28 = a5;
    return this;
}

// 0x53CD40 — thiscall forwarder to 0x4098D0.
class T4098D0 {
public:
    void Save_4098D0(int a1);
};
MATCH_FUNC(0x53CD40)
void C_vt628448::Save_53CD40(int a1)
{
    ((T4098D0*)this)->Save_4098D0(a1);
}

// 0x53CD50 — vtable +0x1C: on a set flag re-enter state 5 (target held),
// 4 (a move position is set) or 6.
MATCH_FUNC(0x53CD50)
void C_vt6280B4::Activate_53CD50(unsigned char on)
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
void C_vt6280B4::SetState_53CD90(unsigned char s)
{
    state_0c = s;
    switch (s)
    {
    case 4:
    {
        ((T6280B4ActionList*)subActions_34)->Clear_4058C0();
        T53CD90Action4* a = new T53CD90Action4(((T6280B4Unit*)actor_08), targetX_20, targetY_24, targetZ_28, 0, ((int)task_30->moveGfx_34));
        if (a)
        {
            ((T6280B4ActionList*)subActions_34)->Prepend_405F00(a);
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
        ((T6280B4ActionList*)subActions_34)->Clear_4058C0();
        float range = 0.0f;
        targetX_20 = ((T6280B4Target*)target_10)->x_38;
        targetY_24 = ((T6280B4Target*)target_10)->y_3c;
        targetZ_28 = ((T6280B4Target*)target_10)->z_40;
        if (((T6280B4Unit*)actor_08)->proto_08->id_10 == 0x252 && ((T6280B4Target*)target_10)->proto_08->type_04 == 0x50)
            range = 1.0f;
        T53CD90Action5* a = new T53CD90Action5(((T6280B4Unit*)actor_08), ((T6280B4Target*)target_10), range, ((int)task_30->moveGfx_34));
        if (a)
        {
            ((T6280B4ActionList*)subActions_34)->Prepend_405F00(a);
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
        if (actor_08 && ((T6280B4Unit*)actor_08)->player_0c->player_id == 0)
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
unsigned char C_vt6280B4::Update_53CF70()
{
    if (((T6280B4ActionList*)subActions_34)->Check_4060A0())
    {
        unsigned char r = ((T6280B4ActionList*)subActions_34)->Status_10();
        if (r > 0 && r <= 5)
        {
            ((T6280B4ActionList*)subActions_34)->Clear_4058C0();
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            SetTarget_402960(0);
        }
    }
    switch (state_0c)
    {
    case 10:
        timer_2C -= ((T6280B4World*)((T6280B4Unit*)actor_08)->player_0c->world_8c)->tick_a8;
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
            ((T6280B4ActionList*)subActions_34)->Clear_4058C0();
            M_53D4A0(t);
            return 0;
        }
        SetState_4015F0(10);
        break;
    }
    case 100:
        ((T6280B4UnitV*)actor_08)->Stop_B0();
        ((T6280B4UnitV*)actor_08)->Set_4C(*((T6280B4World*)((T6280B4Unit*)actor_08)->player_0c->world_8c)->field_4c);
        SetState_4015F0(6);
        return 0;
    case 1:
        return 1;
    }
    return 0;
}

// 0x53D0E0 — pick the enemy player to attack: tally the living, idle
// (state 2) non-scenery objects of every player within 3 tiles; a unit 0x252
// against a player with attribute 0x184 > 0 weighs +100 ("special"). Seeing
// our own special object gives up. One candidate wins outright; else the
// nearest (no specials) or the most numerous. Returns the player table entry.
// WIP: control flow, fills and stack frame shape match; register allocation
// differs (original keeps x0 in ebp and the map in ebx->[esp+0x28], `mov di,ax`
// for the x ftol; ours puts the map in ebp, y1 in bx, slots shifted by 4).
extern float g_628114;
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
int C_vt6280B4::PickEnemy_53D0E0()
{
    T6280B4Unit* u = ((T6280B4Unit*)actor_08);
    short x0 = (short)u->x_38 - 3;
    short cy = (short)u->y_3c;
    short y0 = cy - 3;
    short y1 = cy + 3;
    short x1 = (short)u->x_38 + 3;
    T6280B4World* w = ((T6280B4World*)u->player_0c->world_8c);
    float dist[9];
    int cnt[9];
    T6280B4Map* map = w->map_34;
    int me = u->player_0c->player_id;
    int n = w->players_48;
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
                T6280B4Unit* o = map->rows_8e8c[y][x].objs_14[k];
                C_vt622368* op = o->player_0c;
                int id = op->player_id;
                if (id == 0)
                    continue;
                short c = o->proto_08->cls_16;
                if (c == 1 || c == 0x2a || 0xb == c || c == 0xe || c == 0x1e || c == 0x3a
                    || c == 3 || c == 0x34 || 0x1b == c || c == 0x27 || c == 0x31 || c == 0x25)
                    continue;
                if (o->state_48 != 2)
                    continue;
                T6280B4Unit* self = ((T6280B4Unit*)actor_08);
                int sp = 0;
                if (self->proto_08->id_10 == 0x252 && ((T6280B4Res*)op->attrs)->f184 > 0.0f)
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
            return ((T6280B4World*)((T6280B4Unit*)actor_08)->player_0c->world_8c)->field_4c[best];
        return 0;
    }
    if (found_s1 > 1) {
        if (!special) {
            float m = g_628114;
            best = -1;
            for (i = 1; i < n; i++) {
                if (dist[i] < m) {
                    m = dist[i];
                    best = i;
                }
            }
            if (best > 0)
                return ((T6280B4World*)((T6280B4Unit*)actor_08)->player_0c->world_8c)->field_4c[best];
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
            return ((T6280B4World*)((T6280B4Unit*)actor_08)->player_0c->world_8c)->field_4c[best];
    }
    return 0;
}

// 0x53D750 — vtable +0x2C: drop a running action (clear the list, reset the
// position, clear the target), then state 6.
MATCH_FUNC(0x53D750)
int C_vt6280B4::Stop_53D750()
{
    if (((T6280B4ActionList*)subActions_34)->Check_4060A0())
    {
        ((T6280B4ActionList*)subActions_34)->Clear_4058C0();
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
int C_vt6280B4::MoveTo_53D790(T6280B4Target* t, float x, float y, float z)
{
    if (t)
    {
        SetTarget_402960(0);
        SetTarget_402960((C_vt627094*)(t));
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
int C_vt6280B4::Work_53D7F0(T6280B4Target* t, float x, float y, float z)
{
    if (t)
    {
        SetTarget_402960((C_vt627094*)(t));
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

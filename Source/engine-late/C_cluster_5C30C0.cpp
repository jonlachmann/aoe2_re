#include "C_cluster_5C30C0.hpp"

// 0x5C30C0 — construct via helper then install vtable 0x62C5A4.
extern char g_vt_62C5A4;
class Tc5D0370 {
public:
    void Init_5D0370(int a1);
};
// 0x5C3090 — 4-arg ctor: base 0x5CFFB0 then vtable 0x62C5A4.
class Tc5CFFB0 {
public:
    void Load_5CFFB0(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x5C3090)
RGE_Victory_Conditions* RGE_Victory_Conditions::Init_5C3090(int a1, int a2, int a3, int a4)
{
    ((Tc5CFFB0*)this)->Load_5CFFB0(a1, a2, a3, a4);
    *(void**)this = &g_vt_62C5A4;
    return this;
}
MATCH_FUNC(0x5C30C0)
RGE_Victory_Conditions* RGE_Victory_Conditions::Init_5C30C0(int a1)
{
    ((Tc5D0370*)this)->Init_5D0370(a1);
    *(void**)this = &g_vt_62C5A4;
    return this;
}

// 0x5C30E0..0x5C3140 — TRIBE_Victory_Conditions (the tribe score object): node type 100
// = "research a tech" (+0x20 tech id, met once the owner's tech tree +0x102C
// reports state 3); other types go to the base switch 0x5D0820.
#include "types/sim/T59C600Tech.h"
// TRIBE_Victory_Conditions is declared in C_cluster_5C30C0.hpp.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C30E0)
void TRIBE_Victory_Conditions::Check_5C30E0(ScoreNode5C30C0* n)
{
    if (n->type != 100)
        Check_5D0820(n);
    else
        Tech_5C3100(n);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C3100)
void TRIBE_Victory_Conditions::Tech_5C3100(ScoreNode5C30C0* n)
{
    if (owner_C && !n->kind_2e) {
        if ((*(T59C600Tech**)((char*)owner_C + 0x102c))->M_5903AB((short)n->amount_20) == 3)
            n->kind_2e = 2;
    }
}
#endif

MATCH_FUNC(0x5C3140)
bool TRIBE_Victory_Conditions::AddTech_5C3140(unsigned char group, int tech)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, 0);
    if (n) {
        n->type = 100;
        n->amount_20 = tech;
        return true;
    }
    return false;
}

// 0x5CFFB0 — load constructor: version (when `has_ver`), node count and
// state, then each 0x34-byte node (object / player ids resolved through the
// owner's world, players through `remap`; unresolved ids mark the node n/a),
// and from version 1.0 the +0x1C/+0x18 score items (2.0 adds +0x20/+0x24).
extern void __cdecl rge_read_4BE980(int fd, void* buf, int size);
extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);   // calloc
MATCH_FUNC(0x5CFFB0)
RGE_Victory_Conditions* RGE_Victory_Conditions::Load_5CFFB0(ScorePlayer5C30C0* owner, int fd, int* remap,
                                                 char has_ver)
{
    int o24;
    int o28;
    int pid;
    int cnt;
    int i;
    unsigned char* kind;
    float ver;
    vtbl_0 = 0x62cbac;
    if (has_ver == 1)
        rge_read_4BE980(fd, &ver, 4);
    else
        ver = 0.0f;
    rge_read_4BE980(fd, &node_count_8, 4);
    rge_read_4BE980(fd, &state_10, 1);
    head_4 = 0;
    ScoreNode5C30C0** link = &head_4;
    owner_C = owner;
    for (i = 0; i < node_count_8; i++) {
        ScoreNode5C30C0* n = (ScoreNode5C30C0*)sub_5F8FF0(1, 0x34);
        rge_read_4BE980(fd, &n->type, 1);
        rge_read_4BE980(fd, &n->obj_type, 4);
        rge_read_4BE980(fd, &pid, 4);
        rge_read_4BE980(fd, &n->x0, 4);
        rge_read_4BE980(fd, &n->y0, 4);
        rge_read_4BE980(fd, &n->x1, 4);
        rge_read_4BE980(fd, &n->y1, 4);
        rge_read_4BE980(fd, &n->amount_1c, 4);
        rge_read_4BE980(fd, &n->amount_20, 4);
        rge_read_4BE980(fd, &o24, 4);
        rge_read_4BE980(fd, &o28, 4);
        rge_read_4BE980(fd, &n->group_2c, 1);
        rge_read_4BE980(fd, &n->allied_2d, 1);
        kind = &n->kind_2e;
        rge_read_4BE980(fd, kind, 1);
        n->obj_28 = 0;
        n->obj_24 = 0;
        n->player = 0;
        *link = n;
        link = &n->next_30;
        if (o24 >= 0) {
            for (int j = 0; j < owner_C->world->player_count_48; j++) {
                n->obj_24 = ((ScorePlayer5C30C0**)owner_C->world->players_4c)[j]->objects->Find_49AA90(o24);
                if (n->obj_24)
                    break;
            }
        }
        if (o24 >= 0 && !n->obj_24)
            *kind = 3;
        if (o28 >= 0)
            n->obj_28 = owner_C->objects->Find_49AA90(o28);
        if (pid >= 0) {
            if (remap)
                pid = remap[pid];
            if (pid >= 0) {
                n->player = ((ScorePlayer5C30C0**)owner_C->world->players_4c)[pid];
                if (n->player && !n->obj_28 && o28 >= 0)
                    n->obj_28 = n->player->objects->Find_49AA90(o28);
            } else
                *kind = 3;
        } else
            n->player = 0;
        if (o28 >= 0 && !n->obj_28)
            *kind = 3;
    }
    items_14 = 0;
    field_18 = 0;
    if (ver >= 1.0) {
        rge_read_4BE980(fd, &total_1C, 4);
        rge_read_4BE980(fd, &cnt, 4);
        if (ver >= 2.0) {
            rge_read_4BE980(fd, &field_20, 4);
            rge_read_4BE980(fd, &field_24, 4);
        }
        for (i = 0; i < cnt; i++) {
            ScoreItem5C30C0* it = NewItem_5D17E0(0, 0);
            rge_read_4BE980(fd, &it->type, 1);
            rge_read_4BE980(fd, &it->disabled, 1);
            rge_read_4BE980(fd, &it->attr, 4);
            rge_read_4BE980(fd, &it->divisor, 4);
            rge_read_4BE980(fd, &it->points, 4);
            rge_read_4BE980(fd, &it->value, 4);
            rge_read_4BE980(fd, &it->tag_2, 1);
            rge_read_4BE980(fd, &it->tag_4, 1);
            rge_read_4BE980(fd, &it->best, 4);
            if (total_1C < 0)
                it->points = 0;
            if (ver >= 2.0) {
                rge_read_4BE980(fd, &it->attr2, 4);
                rge_read_4BE980(fd, &it->best2, 4);
            } else {
                it->attr2 = 0;
                it->best2 = 0;
            }
        }
        if (total_1C < 0)
            total_1C = 0;
    } else
        total_1C = 0;
    return this;
}

MATCH_FUNC(0x5D0370)
RGE_Victory_Conditions* RGE_Victory_Conditions::Init_5D0370(ScorePlayer5C30C0* owner)
{
    owner_C = owner;
    vtbl_0 = 0x62cbac;
    node_count_8 = 0;
    head_4 = 0;
    items_14 = 0;
    state_10 = 0;
    field_18 = 0;
    total_1C = 0;
    field_20 = 0;
    field_24 = -1;
    return this;
}

// 0x5D03A0 — reset: reinstall the vtable, free both lists, clear the state.
MATCH_FUNC(0x5D03A0)
void RGE_Victory_Conditions::Reset_5D03A0()
{
    vtbl_0 = 0x62cbac;
    while (head_4)
        Update_5D1540(head_4);
    while (items_14)
        RemoveItem_5D1840(items_14);
    node_count_8 = 0;
    field_18 = 0;
    state_10 = 0;
    owner_C = 0;
}

// 0x5D03F0 — save: version 2.0f, +0x08, +0x10, every victory node (player
// and object refs as ids, -1 = none), the totals, then every score item.
// The pid/o24/o28 locals are function-scope: their address, taken by the
// writes of the previous iteration, then aliases n->obj_28, so VC6 reloads it
// after the o28 store like the original (block-scope locals: no reload).
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x5D03F0)
void RGE_Victory_Conditions::Save_5D03F0(int fd)
{
    float ver = 2.0f;
    sub_4BEBD0(fd, &ver, 4);
    sub_4BEBD0(fd, &node_count_8, 4);
    sub_4BEBD0(fd, &state_10, 1);
    int pid;
    int o24;
    int o28;
    for (ScoreNode5C30C0* n = head_4; n; n = n->next_30) {
        if (n->player)
            pid = n->player->id;
        else
            pid = -1;
        if (n->obj_24)
            o24 = n->obj_24->id_04;
        else
            o24 = -1;
        if (n->obj_28) {
            o28 = n->obj_28->id_04;
            pid = n->obj_28->owner_0c->player_id;
        } else
            o28 = -1;
        sub_4BEBD0(fd, &n->type, 1);
        sub_4BEBD0(fd, &n->obj_type, 4);
        sub_4BEBD0(fd, &pid, 4);
        sub_4BEBD0(fd, &n->x0, 4);
        sub_4BEBD0(fd, &n->y0, 4);
        sub_4BEBD0(fd, &n->x1, 4);
        sub_4BEBD0(fd, &n->y1, 4);
        sub_4BEBD0(fd, &n->amount_1c, 4);
        sub_4BEBD0(fd, &n->amount_20, 4);
        sub_4BEBD0(fd, &o24, 4);
        sub_4BEBD0(fd, &o28, 4);
        sub_4BEBD0(fd, &n->group_2c, 1);
        sub_4BEBD0(fd, &n->allied_2d, 1);
        sub_4BEBD0(fd, &n->kind_2e, 1);
    }
    sub_4BEBD0(fd, &total_1C, 4);
    sub_4BEBD0(fd, &field_18, 4);
    sub_4BEBD0(fd, &field_20, 4);
    sub_4BEBD0(fd, &field_24, 4);
    for (ScoreItem5C30C0* it = items_14; it; it = it->next_24) {
        sub_4BEBD0(fd, &it->type, 1);
        sub_4BEBD0(fd, &it->disabled, 1);
        sub_4BEBD0(fd, &it->attr, 4);
        sub_4BEBD0(fd, &it->divisor, 4);
        sub_4BEBD0(fd, &it->points, 4);
        sub_4BEBD0(fd, &it->value, 4);
        sub_4BEBD0(fd, &it->tag_2, 1);
        sub_4BEBD0(fd, &it->tag_4, 1);
        sub_4BEBD0(fd, &it->best, 4);
        sub_4BEBD0(fd, &it->attr2, 4);
        sub_4BEBD0(fd, &it->best2, 4);
    }
}

// 0x5D0620 — group the +0x04 nodes by +0x2C and settle +0x10: 1 when every
// group holds a kind-1 node, 2 when a group without one has kind-2 nodes and
// all its nodes are kind 2 or 3 (the kind-3 count runs across groups).
// The unmarked-node search is an inline helper returning a found flag (n by
// reference): VC6 rotates its loop, threads the `return 0` exit straight to
// `done`, and keeps the (dead) `n == 0` check after groups++ because it
// can't prove n non-null on the `return 1` path. Written inline as a goto/for
// search the loop stays unrotated.
static inline int FindUnmarked_5D0620(ScoreNode5C30C0*& n)
{
    for (; n; n = n->next_30)
        if (!n->mark_2f)
            return 1;
    return 0;
}
MATCH_FUNC(0x5D0620)
void RGE_Victory_Conditions::Check_5D0620()
{
    int k3 = 0;
    int groups = 0;
    int settled = 0;
    if (head_4 == 0)
        return;
    state_10 = 0;
    ScoreNode5C30C0* n = head_4;
    do {
        n->mark_2f = 0;
        n = n->next_30;
    } while (n);
    for (;;) {
        n = head_4;
        if (!FindUnmarked_5D0620(n))
            goto done;
        unsigned int grp = n->group_2c;
        groups++;
        if (n == 0)
            break;
        int cnt = 0;
        int k2 = 0;
        int has1 = 0;
        do {
            if (n->group_2c == grp) {
                cnt++;
                n->mark_2f = 1;
                switch (n->kind_2e) {
                case 1: has1 = 1; break;
                case 2: k2++; break;
                case 3: k3++; break;
                }
            }
            n = n->next_30;
        } while (n);
        if (has1 == 1) {
            settled++;
            continue;
        }
        if (k2 > 0 && cnt == k2 + k3) {
            state_10 = 2;
            break;
        }
    }
done:
    if (groups == settled)
        state_10 = 1;
}

// 0x5D0700 — refresh every live item (+0x14 list, vslot 0) and node (+0x04
// list, vslot 1; kinds 1 and 3 are skipped), then settle +0x10 (0x5D0620).
#ifndef MATCHED_NATIVE
class V5D0700 {
public:
    virtual void Item(ScoreItem5C30C0* it);
    virtual void Node(ScoreNode5C30C0* n);
};
#endif
MATCH_FUNC(0x5D0700)
unsigned char RGE_Victory_Conditions::Refresh_5D0700()
{
#ifndef MATCHED_NATIVE
    ScoreItem5C30C0* it;
    for (it = items_14; it; it = it->next_24)
        if (it->disabled != 3 && it->disabled != 1)
            ((V5D0700*)this)->Item(it);
    ScoreNode5C30C0* n;
    for (n = head_4; n; n = n->next_30)
        if (n->kind_2e != 3 && n->kind_2e != 1)
            ((V5D0700*)this)->Node(n);
    Check_5D0620();
#endif
    return state_10;
}

// 0x5D0760 — run 0x5D1540 on every list node that references attribute attr.
MATCH_FUNC(0x5D0760)
void RGE_Victory_Conditions::Notify_5D0760(int attr)
{
    ScoreNode5C30C0* n = head_4;
    while (n) {
        ScoreNode5C30C0* next = n->next_30;
        if (n->attr_24 == attr || n->attr_28 == attr)
            Update_5D1540(n);
        n = next;
    }
}

MATCH_FUNC(0x5D07A0)
void RGE_Victory_Conditions::Update_5D07A0(ScoreItem5C30C0* it)
{
    switch (it->type) {
    case 0: UpdateAttr_5D19D0(it); return;
    case 1: UpdateCat1_5D1AC0(it); return;
    case 2: UpdateCat2_5D1B90(it); return;
    case 3: UpdateCat3_5D1C80(it); return;
    case 4: UpdateMost_5D1D70(it); return;
    case 5: UpdateRatio_5D1E60(it); return;
    case 6: UpdateDiff_5D1A30(it); return;
    case 7: return;
    }
}

// 0x5D0820 — vslot 1: settle one condition node by its type (cases in
// the original's body order; type 11 has no handler).
int __stdcall sub_5D0C60(int a1);
MATCH_FUNC(0x5D0820)
void RGE_Victory_Conditions::Check_5D0820(ScoreNode5C30C0* n)
{
    switch (n->type) {
    case 0: Destroy_5D08E0(n); return;
    case 1: Count_5D09A0(n); return;
    case 8: CountArea_5D0AC0(n); return;
    case 2: sub_5D0C60((int)n); return;
    case 3: Lost_5D0C80(n); return;
    case 9: NoneLeft_5D0D60(n); return;
    case 10: Defeated_5D0E60(n); return;
    case 4: InArea_5D0E90(n); return;
    case 5: Near_5D0F00(n); return;
    case 6: Attr_5D0FD0(n); return;
    case 7: Explored_5D1080(n); return;
    case 12: Score_5D1170(n); return;
    }
}

// 0x5D08E0..0x5D1170 — victory-condition handlers dispatched by the vslot-1
// switch 0x5D0820 on the node type; each settles node->kind_2e.

// 0x5D08E0 — object condition: the target object (+0x28) must end up owned by
// this player (or an allied-victory ally); it fails once the object dies.
MATCH_FUNC(0x5D08E0)
void RGE_Victory_Conditions::Destroy_5D08E0(ScoreNode5C30C0* n)
{
    RGE_Static_Object* o = n->obj_28;
    if (o == 0)
        return;
    if (o->object_state_48 > 2) {
        n->obj_28 = 0;
        if (n->kind_2e == 0)
            n->kind_2e = 1;
        return;
    }
    if (n->kind_2e == 0) {
        if (((ScorePlayer5C30C0*)o->owner_0c) == owner_C
            || (n->allied_2d && owner_C->allied_victory
                && owner_C->diplomacy[o->owner_0c->player_id] == 0
                && ((ScorePlayer5C30C0*)o->owner_0c)->diplomacy[owner_C->id] == 0
                && o->owner_0c->b154))
            n->kind_2e = 2;
    } else if (n->kind_2e == 2) {
        if (((ScorePlayer5C30C0*)o->owner_0c) != owner_C
            && (!n->allied_2d || owner_C->diplomacy[o->owner_0c->player_id] != 0))
            n->kind_2e = 0;
    }
}

// 0x5D09A0 — own at least +0x1C live units of type +0x04 (allies count when
// +0x2D and allied victory are set).
MATCH_FUNC(0x5D09A0)
void RGE_Victory_Conditions::Count_5D09A0(ScoreNode5C30C0* n)
{
    ScorePlayer5C30C0* me = owner_C;
    int cnt = 0;
    ScoreObjList5C30C0* l = me->objects;
    RGE_Static_Object** objs = l->objs;
    int count = l->count;
    int j;
    for (j = 0; j < count; j++) {
        RGE_Static_Object* o = objs[j];
        if (o->master_08->copy_id_12 == n->obj_type && o->object_state_48 == 2)
            cnt++;
    }
    if (n->allied_2d && me->allied_victory) {
        RGE_Game_World* w = me->world;
        ScorePlayer5C30C0** pl = ((ScorePlayer5C30C0**)w->players_4c);
        int np = w->player_count_48;
        for (int i = 1; i < np; i++) {
            if (me->diplomacy[i] == 0) {
                ScorePlayer5C30C0* p = pl[i];
                if (p->diplomacy[me->id] == 0 && i != me->id && p->allied_victory) {
                    l = p->objects;
                    objs = l->objs;
                    count = l->count;
                    for (j = 0; j < count; j++) {
                        RGE_Static_Object* o = objs[j];
                        if (o->master_08->copy_id_12 == n->obj_type && o->object_state_48 == 2)
                            cnt++;
                    }
                }
            }
        }
    }
    if (cnt >= n->amount_1c)
        n->kind_2e = 2;
    else
        n->kind_2e = 0;
}

// 0x5D0AC0 — as 0x5D09A0, counting only units inside the +0x0C..+0x18 area.
MATCH_FUNC(0x5D0AC0)
void RGE_Victory_Conditions::CountArea_5D0AC0(ScoreNode5C30C0* n)
{
    int cnt = 0;
    ScorePlayer5C30C0* me = owner_C;
    ScoreObjList5C30C0* l = me->objects;
    RGE_Static_Object** objs = l->objs;
    int count = l->count;
    int j;
    for (j = 0; j < count; j++) {
        RGE_Static_Object* o = objs[j];
        if (o->master_08->copy_id_12 == n->obj_type && o->object_state_48 == 2
            && o->world_x_38 >= n->x0 && o->world_x_38 <= n->x1 && o->world_y_3c >= n->y0 && o->world_y_3c <= n->y1)
            cnt++;
    }
    if (n->allied_2d && me->allied_victory) {
        RGE_Game_World* w = me->world;
        ScorePlayer5C30C0** pl = ((ScorePlayer5C30C0**)w->players_4c);
        int np = w->player_count_48;
        for (int i = 1; i < np; i++) {
            if (me->diplomacy[i] == 0) {
                ScorePlayer5C30C0* p = pl[i];
                if (p->diplomacy[me->id] == 0 && i != me->id && p->allied_victory) {
                    l = p->objects;
                    objs = l->objs;
                    count = l->count;
                    for (j = 0; j < count; j++) {
                        RGE_Static_Object* o = objs[j];
                        if (o->master_08->copy_id_12 == n->obj_type && o->object_state_48 == 2
                            && o->world_x_38 >= n->x0 && o->world_x_38 <= n->x1 && o->world_y_3c >= n->y0 && o->world_y_3c <= n->y1)
                            cnt++;
                    }
                }
            }
        }
    }
    if (cnt >= n->amount_1c)
        n->kind_2e = 2;
    else
        n->kind_2e = 0;
}

// 0x5D0C60 — stdcall: when the node's +0x28 object is gone (state 7), mark
// the node met (+0x2E = 2) and drop the object.
MATCH_FUNC(0x5D0C60)
int __stdcall sub_5D0C60(int a1)
{
    int result = *(int*)(a1 + 40);
    if (result) {
        if (*(unsigned char*)(result + 72) == 7) {
            *(unsigned char*)(a1 + 46) = 2;
            *(int*)(a1 + 40) = 0;
        }
    }
    return result;
}

// 0x5D0C80 — count destroyed (state 7) units of type +0x04 of the target
// player, or of every enemy, into +0x20 until it reaches +0x1C.
MATCH_FUNC(0x5D0C80)
void RGE_Victory_Conditions::Lost_5D0C80(ScoreNode5C30C0* n)
{
    if (n->kind_2e)
        return;
    ScoreObjList5C30C0* l;
    RGE_Static_Object** objs;
    int count;
    int j;
    if (n->player) {
        l = n->player->objects;
        objs = l->objs;
        count = l->count;
        for (j = 0; j < count; j++) {
            RGE_Static_Object* o = objs[j];
            if (o->master_08->copy_id_12 == n->obj_type && o->object_state_48 == 7)
                n->amount_20++;
        }
    } else {
        ScorePlayer5C30C0** pl = ((ScorePlayer5C30C0**)owner_C->world->players_4c);
        for (int i = 0; i < owner_C->world->player_count_48; i++) {
            if (owner_C->diplomacy[i]) {
                l = pl[i]->objects;
                objs = l->objs;
                count = l->count;
                for (j = 0; j < count; j++) {
                    RGE_Static_Object* o = objs[j];
                    if (o->master_08->copy_id_12 == n->obj_type && o->object_state_48 == 7)
                        n->amount_20++;
                }
            }
        }
    }
    if (n->amount_20 >= n->amount_1c)
        n->kind_2e = 2;
}

// 0x5D0D60 — no unit of type +0x04 left with the target player (or any enemy).
MATCH_FUNC(0x5D0D60)
void RGE_Victory_Conditions::NoneLeft_5D0D60(ScoreNode5C30C0* n)
{
    ScoreObjList5C30C0* l;
    RGE_Static_Object** objs;
    int count;
    int j;
    if (n->player) {
        l = n->player->objects;
        objs = l->objs;
        count = l->count;
        for (j = 0; j < count; j++) {
            if (objs[j]->master_08->copy_id_12 == n->obj_type) {
                n->kind_2e = 0;
                return;
            }
        }
        n->kind_2e = 2;
        return;
    }
    ScorePlayer5C30C0* me = owner_C;
    RGE_Game_World* w = me->world;
    ScorePlayer5C30C0** pl = ((ScorePlayer5C30C0**)w->players_4c);
    int np = w->player_count_48;
    for (int i = 0; i < np; i++) {
        if (me->diplomacy[i] != 0 && i != me->id) {
            l = pl[i]->objects;
            objs = l->objs;
            count = l->count;
            for (j = 0; j < count; j++) {
                if (objs[j]->master_08->copy_id_12 == n->obj_type) {
                    n->kind_2e = 0;
                    return;
                }
            }
        }
    }
    n->kind_2e = 2;
}

// 0x5D0E60 — the target player is defeated (+0xA2 == 2).
MATCH_FUNC(0x5D0E60)
void RGE_Victory_Conditions::Defeated_5D0E60(ScoreNode5C30C0* n)
{
    ScorePlayer5C30C0* p = n->player;
    if (p) {
        if (p->state_a2 != 2)
            n->kind_2e = 0;
        else
            n->kind_2e = 2;
    }
}

// 0x5D0E90 — object +0x24 inside the +0x0C..+0x18 area.
MATCH_FUNC(0x5D0E90)
void RGE_Victory_Conditions::InArea_5D0E90(ScoreNode5C30C0* n)
{
    RGE_Static_Object* o = n->obj_24;
    if (o != 0) {
        if (o->object_state_48 >= 3) {
            if (n->kind_2e == 0)
                n->kind_2e = 1;
            n->obj_24 = 0;
            return;
        }
        if (o->world_x_38 >= n->x0 && o->world_x_38 <= n->x1 && o->world_y_3c >= n->y0 && o->world_y_3c <= n->y1)
            n->kind_2e = 2;
        else
            n->kind_2e = 0;
        return;
    }
    n->kind_2e = 3;
}

// 0x5D0F00 — objects +0x24 and +0x28 within touching distance.
MATCH_FUNC(0x5D0F00)
void RGE_Victory_Conditions::Near_5D0F00(ScoreNode5C30C0* n)
{
    RGE_Static_Object* a = n->obj_24;
    RGE_Static_Object* b;
    if (a == 0 || (b = n->obj_28) == 0) {
        n->kind_2e = 3;
        return;
    }
    if (a->object_state_48 >= 3 || b->object_state_48 >= 3) {
        n->obj_24 = 0;
        n->obj_28 = 0;
        if (n->kind_2e == 0)
            n->kind_2e = 1;
        return;
    }
    float dx = a->world_x_38 - b->world_x_38;
    float dy = a->world_y_3c - b->world_y_3c;
    if (dx < 0.0f)
        dx = -dx;
    if (dy < 0.0f)
        dy = -dy;
    if (dx <= a->master_08->radius_x_34 + b->master_08->radius_x_34 + 1.0f
        && dy <= a->master_08->radius_y_38 + b->master_08->radius_y_38 + 1.0f)
        n->kind_2e = 2;
    else
        n->kind_2e = 0;
}

// 0x5D0FD0 — attribute +0x1C (summed over allied-victory allies) reaches +0x20.
MATCH_FUNC(0x5D0FD0)
void RGE_Victory_Conditions::Attr_5D0FD0(ScoreNode5C30C0* n)
{
    ScorePlayer5C30C0* me = owner_C;
    if (me == 0)
        return;
    float v = me->attributes[n->amount_1c];
    if (n->allied_2d && me->allied_victory) {
        ScorePlayer5C30C0** pl = ((ScorePlayer5C30C0**)me->world->players_4c);
        for (int i = me->world->player_count_48 - 1; i >= 0; i--) {
            if (me->diplomacy[i] == 0 && pl[i]->diplomacy[me->id] == 0
                && i != me->id && pl[i]->allied_victory)
                v += pl[i]->attributes[n->amount_1c];
        }
    }
    if (v >= (float)n->amount_20)
        n->kind_2e = 2;
    else
        n->kind_2e = 0;
}

// 0x5D1080 — explored percentage (this player or an allied-victory ally)
// reaches +0x20.
MATCH_FUNC(0x5D1080)
void RGE_Victory_Conditions::Explored_5D1080(ScoreNode5C30C0* n)
{
    if (n->kind_2e)
        return;
    if (owner_C == 0)
        return;
    if (n->allied_2d && owner_C->allied_victory) {
        ScorePlayer5C30C0** pl = ((ScorePlayer5C30C0**)owner_C->world->players_4c);
        for (int i = owner_C->world->player_count_48 - 1; i >= 0; i--) {
            if ((owner_C->diplomacy[i] == 0 && pl[i]->diplomacy[owner_C->id] == 0
                 && pl[i]->allied_victory)
                || i == owner_C->id) {
                if (pl[i]->explore->Ratio_5DDCF0() * 100.0f >= (float)n->amount_20) {
                    n->kind_2e = 2;
                    return;
                }
            }
        }
        return;
    }
    if (owner_C->explore->Ratio_5DDCF0() * 100.0f >= (float)n->amount_20)
        n->kind_2e = 2;
}

// 0x5D1170 — score (averaged over allied-victory allies) reaches +0x20.
MATCH_FUNC(0x5D1170)
void RGE_Victory_Conditions::Score_5D1170(ScoreNode5C30C0* n)
{
    if (owner_C == 0)
        return;
    int total = total_1C;
    int cnt = 1;
    if (n->allied_2d && owner_C->allied_victory) {
        ScorePlayer5C30C0** pl = ((ScorePlayer5C30C0**)owner_C->world->players_4c);
        for (int i = owner_C->world->player_count_48 - 1; i >= 0; i--) {
            if (owner_C->diplomacy[i] == 0 && pl[i]->diplomacy[owner_C->id] == 0
                && i != owner_C->id && pl[i]->allied_victory) {
                total += pl[i]->score->Get_4A2060();
                cnt++;
            }
        }
    }
    if (total / cnt >= n->amount_20)
        n->kind_2e = 2;
    else
        n->kind_2e = 0;
}

extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);   // calloc

// 0x5D1230 — allocate a blank condition node and push it on the +0x04 list.
MATCH_FUNC(0x5D1230)
ScoreNode5C30C0* RGE_Victory_Conditions::NewNode_5D1230(unsigned char group, unsigned char allied)
{
    ScoreNode5C30C0* n = (ScoreNode5C30C0*)sub_5F8FF0(1, 0x34);
    if (n) {
        n->kind_2e = 0;
        n->group_2c = group;
        n->allied_2d = allied;
        n->amount_20 = 0;
        n->next_30 = head_4;
        head_4 = n;
        node_count_8++;
    }
    return n;
}

// 0x5D1270 — condition 0: destroy object `obj`.
MATCH_FUNC(0x5D1270)
bool RGE_Victory_Conditions::AddDestroy_5D1270(unsigned char group, RGE_Static_Object* obj, unsigned char allied)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, allied);
    if (n) {
        n->type = 0;
        n->obj_28 = obj;
        n->player = ((ScorePlayer5C30C0*)obj->owner_0c);
        return true;
    }
    return false;
}

// 0x5D12A0 — condition 1: own `count` units of type `obj_type`.
MATCH_FUNC(0x5D12A0)
bool RGE_Victory_Conditions::AddCount_5D12A0(unsigned char group, int obj_type, int count, unsigned char allied)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, allied);
    if (n) {
        n->type = 1;
        n->obj_type = obj_type;
        n->amount_1c = count;
        return true;
    }
    return false;
}

// 0x5D12D0 — condition 8: `count` units of type `obj_type` inside an area.
MATCH_FUNC(0x5D12D0)
bool RGE_Victory_Conditions::AddCountArea_5D12D0(unsigned char group, int obj_type, int count,
    float x0, float y0, float x1, float y1, unsigned char allied)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, allied);
    if (n) {
        n->type = 8;
        n->obj_type = obj_type;
        n->amount_1c = count;
        n->x0 = x0;
        n->y0 = y0;
        n->x1 = x1;
        n->y1 = y1;
        return true;
    }
    return false;
}

// 0x5D1320 — condition 2: keep object `obj` alive.
MATCH_FUNC(0x5D1320)
bool RGE_Victory_Conditions::AddKeep_5D1320(unsigned char group, RGE_Static_Object* obj)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, 0);
    if (n) {
        n->type = 2;
        n->obj_28 = obj;
        n->player = ((ScorePlayer5C30C0*)obj->owner_0c);
        return true;
    }
    return false;
}

// 0x5D1350 — condition 3: player loses `count` units of type `obj_type`.
MATCH_FUNC(0x5D1350)
bool RGE_Victory_Conditions::AddLost_5D1350(unsigned char group, int obj_type, int count, ScorePlayer5C30C0* player)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, 0);
    if (n) {
        n->type = 3;
        n->obj_type = obj_type;
        n->amount_1c = count;
        n->player = player;
        return true;
    }
    return false;
}

// 0x5D1390 — condition 9: player has no units of type `obj_type` left.
MATCH_FUNC(0x5D1390)
bool RGE_Victory_Conditions::AddNoneLeft_5D1390(unsigned char group, int obj_type, ScorePlayer5C30C0* player)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, 0);
    if (n) {
        n->type = 9;
        n->obj_type = obj_type;
        n->player = player;
        return true;
    }
    return false;
}

// 0x5D13C0 — condition 10: player defeated.
MATCH_FUNC(0x5D13C0)
bool RGE_Victory_Conditions::AddDefeated_5D13C0(unsigned char group, ScorePlayer5C30C0* player)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, 0);
    if (n) {
        n->type = 10;
        n->player = player;
        return true;
    }
    return false;
}

// 0x5D13F0 — condition 5: object `a` near object `b`.
MATCH_FUNC(0x5D13F0)
bool RGE_Victory_Conditions::AddNear_5D13F0(unsigned char group, RGE_Static_Object* a, RGE_Static_Object* b)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, 0);
    if (n) {
        n->type = 5;
        n->obj_24 = a;
        n->obj_28 = b;
        n->player = ((ScorePlayer5C30C0*)b->owner_0c);
        return true;
    }
    return false;
}

// 0x5D1430 — condition 4: object `obj` inside an area.
MATCH_FUNC(0x5D1430)
bool RGE_Victory_Conditions::AddInArea_5D1430(unsigned char group, RGE_Static_Object* obj,
    float x0, float y0, float x1, float y1)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, 0);
    if (n) {
        n->type = 4;
        n->obj_24 = obj;
        n->x0 = x0;
        n->y0 = y0;
        n->x1 = x1;
        n->y1 = y1;
        return true;
    }
    return false;
}

// 0x5D1470 — condition 6: attribute `attr` reaches `amount`.
MATCH_FUNC(0x5D1470)
bool RGE_Victory_Conditions::AddAttr_5D1470(unsigned char group, int attr, int amount, unsigned char allied)
{
    if (owner_C && attr >= 0 && attr < owner_C->num_attributes) {
        ScoreNode5C30C0* n = NewNode_5D1230(group, allied);
        if (n) {
            n->type = 6;
            n->amount_1c = attr;
            n->amount_20 = amount;
            return true;
        }
    }
    return false;
}

// 0x5D14C0 — condition 7: explore `pct` percent of the map (clamped 1..100).
MATCH_FUNC(0x5D14C0)
bool RGE_Victory_Conditions::AddExplored_5D14C0(unsigned char group, int pct, unsigned char allied)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, allied);
    if (n) {
        n->type = 7;
        if (pct < 1)
            pct = 1;
        else if (pct > 100)
            pct = 100;
        n->amount_20 = pct;
        return true;
    }
    return false;
}

// 0x5D1510 — condition 12: score reaches `amount`.
MATCH_FUNC(0x5D1510)
bool RGE_Victory_Conditions::AddScore_5D1510(unsigned char group, int amount, unsigned char allied)
{
    ScoreNode5C30C0* n = NewNode_5D1230(group, allied);
    if (n) {
        n->type = 12;
        n->amount_20 = amount;
        return true;
    }
    return false;
}

extern void __cdecl Free_5F90B0(void* p);

// 0x5D1540 — unlink node n from the +0x04 list, free it, --count.
MATCH_FUNC(0x5D1540)
void RGE_Victory_Conditions::Update_5D1540(ScoreNode5C30C0* n)
{
    ScoreNode5C30C0** link = &head_4;
    ScoreNode5C30C0* p;
    for (p = head_4; p; p = p->next_30) {
        if (p == n) {
            *link = p->next_30;
            Free_5F90B0(p);
            node_count_8--;
            return;
        }
        link = &p->next_30;
    }
}

// 0x5D1580 — remove every node of the +0x04 list.
MATCH_FUNC(0x5D1580)
void RGE_Victory_Conditions::Clear_5D1580()
{
    while (head_4)
        Update_5D1540(head_4);
}

// 0x5D15A0 — debug text of a condition node (sprintf into a 200-byte
// buffer, returned as a fresh heap copy through 0x499C40).
#include <stdio.h>
extern void __cdecl sub_499C40(void** a1, char* a2);
MATCH_FUNC(0x5D15A0)
char* RGE_Victory_Conditions::Describe_5D15A0(ScoreNode5C30C0* n)
{
    char* r = 0;
    char buf[200];
    switch (n->type) {
    case 0:
        sprintf(buf, "Capture %s", ((char*)(void*)n->obj_24->master_08->name_08));
        break;
    case 1:
        sprintf(buf, "Create %d %s", n->amount_1c, ((char*)(void*)n->player->masters_74[n->obj_type]->name_08));
        break;
    case 8:
        sprintf(buf, "Create %d %s in area (%f, %f) - (%f, %f)", n->amount_1c,
                ((char*)(void*)n->player->masters_74[n->obj_type]->name_08), (double)n->x0, (double)n->y0,
                (double)n->x1, (double)n->y1);
        break;
    case 2:
        sprintf(buf, "Destroy %s", ((char*)(void*)n->obj_24->master_08->name_08));
        break;
    case 3:
        sprintf(buf, "Destroy %d %s of player %d", n->amount_1c,
                ((char*)(void*)n->player->masters_74[n->obj_type]->name_08), n->player->id);
        break;
    case 9:
        sprintf(buf, "Destroy all %s of player %d", ((char*)(void*)n->player->masters_74[n->obj_type]->name_08),
                n->player->id);
        break;
    case 4:
        sprintf(buf, "Bring %s to area (%f, %f) - (%f, %f)", ((char*)(void*)n->obj_24->master_08->name_08),
                (double)n->x0, (double)n->y0, (double)n->x1, (double)n->y1);
        break;
    case 5:
        sprintf(buf, "Bring %s to %s", ((char*)(void*)n->obj_24->master_08->name_08), ((char*)(void*)n->obj_28->master_08->name_08));
        break;
    case 6:
        sprintf(buf, "aqquire %d of attribute %d", n->amount_20, n->amount_1c);
        break;
    case 7:
        sprintf(buf, "explore %d percent of the map", n->amount_20);
        break;
    }
    sub_499C40((void**)&r, buf);
    return r;
}

// 0x5D17B0 — node `index` of the +0x04 condition list, 0 past the end.
MATCH_FUNC(0x5D17B0)
ScoreNode5C30C0* RGE_Victory_Conditions::Node_5D17B0(int index)
{
    int i = 0;
    ScoreNode5C30C0* p = head_4;
    while (p != 0) {
        if (i == index)
            return p;
        p = p->next_30;
        ++i;
    }
    return 0;
}

extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);   // calloc

// 0x5D17D0 — state +0x10 == 2 (ui callers bind to it as S4ACC84::Check_5D17D0;
// the PE alias TU forwards that name here; formerly the S5D17D0 view).
MATCH_FUNC(0x5D17D0)
bool RGE_Victory_Conditions::Check_5D17D0()
{
    if (this->state_10 == 2)
        return true;
    return false;
}

// 0x5D17E0 — allocate a blank score item and push it on the +0x14 list.
MATCH_FUNC(0x5D17E0)
ScoreItem5C30C0* RGE_Victory_Conditions::NewItem_5D17E0(unsigned char tag2, unsigned char tag4)
{
#ifdef MATCHED_NATIVE
    return 0;   // the +0x14 list keeps guest pointers in an int field
#else
    ScoreItem5C30C0* it = (ScoreItem5C30C0*)sub_5F8FF0(1, 0x28);
    if (it) {
        it->disabled = 0;
        it->attr = -1;
        it->attr2 = -1;
        it->divisor = 0;
        it->type = 0xff;
        it->points = 0;
        it->value = 0;
        it->best = 0;
        it->best2 = 0;
        it->next_24 = items_14;
        it->tag_2 = tag2;
        it->tag_4 = tag4;
        items_14 = (ScoreItem5C30C0*)(int)it;
        field_18++;
    }
    return it;
#endif
}

// 0x5D1840 — unlink item `it` from the +0x14 list, free it, --count.
MATCH_FUNC(0x5D1840)
void RGE_Victory_Conditions::RemoveItem_5D1840(ScoreItem5C30C0* it)
{
#ifndef MATCHED_NATIVE
    ScoreItem5C30C0** link = &items_14;
    ScoreItem5C30C0* p;
    for (p = items_14; p; p = p->next_24) {
        if (p == it) {
            *link = p->next_24;
            Free_5F90B0(p);
            field_18--;
            return;
        }
        link = &p->next_24;
    }
#endif
}

MATCH_FUNC(0x5D1880)
bool RGE_Victory_Conditions::AddCat0_5D1880(unsigned char tag4, unsigned char tag2, int attr, int divisor, int points)
{
    if (owner_C && attr >= 0 && attr < owner_C->num_attributes) {
        ScoreItem5C30C0* it = NewItem_5D17E0(tag2, tag4);
        if (it) {
            it->type = 0;
            it->attr = attr;
            it->divisor = divisor;
            it->points = points;
            return true;
        }
    }
    return false;
}

MATCH_FUNC(0x5D18D0)
bool RGE_Victory_Conditions::AddCat7_5D18D0(unsigned char tag4, unsigned char tag2, int attr, int attr2, int divisor, int points)
{
    if (owner_C && attr >= 0 && attr < owner_C->num_attributes
        && attr2 >= 0 && attr2 < owner_C->num_attributes) {
        ScoreItem5C30C0* it = NewItem_5D17E0(tag2, tag4);
        if (it) {
            it->type = 7;
            it->attr = attr;
            it->attr2 = attr2;
            it->divisor = divisor;
            it->points = points;
            return true;
        }
    }
    return false;
}

MATCH_FUNC(0x5D1930)
bool RGE_Victory_Conditions::AddCat3_5D1930(unsigned char tag4, unsigned char tag2, int attr, int divisor, int points)
{
    if (owner_C && attr >= 0 && attr < owner_C->num_attributes) {
        ScoreItem5C30C0* it = NewItem_5D17E0(tag2, tag4);
        if (it) {
            it->type = 3;
            it->attr = attr;
            it->divisor = divisor;
            it->points = points;
            return true;
        }
    }
    return false;
}

MATCH_FUNC(0x5D1980)
bool RGE_Victory_Conditions::AddCat4_5D1980(unsigned char tag4, unsigned char tag2, int attr, int divisor, int points)
{
    if (owner_C && attr >= 0 && attr < owner_C->num_attributes) {
        ScoreItem5C30C0* it = NewItem_5D17E0(tag2, tag4);
        if (it) {
            it->type = 4;
            it->attr = attr;
            it->divisor = divisor;
            it->points = points;
            return true;
        }
    }
    return false;
}

MATCH_FUNC(0x5D19D0)
void RGE_Victory_Conditions::UpdateAttr_5D19D0(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        int v = (int)owner_C->attributes[it->attr];
        int n;
        it->best = (float)v;
        if (it->divisor == 0 || (n = v / it->divisor) < 0)
            n = 0;
        int s = it->points * n;
        if (s != it->value) {
            total_1C += s - it->value;
            it->value = s;
        }
    }
}

MATCH_FUNC(0x5D1A30)
void RGE_Victory_Conditions::UpdateDiff_5D1A30(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        int a = (int)owner_C->attributes[it->attr];
        it->best = (float)a;
        int b = (int)owner_C->attributes[it->attr2];
        int n;
        it->best2 = (float)b;
        if (it->divisor == 0 || (n = (a - b) / it->divisor) < 0)
            n = 0;
        int s = it->points * n;
        if (s != it->value) {
            total_1C += s - it->value;
            it->value = s;
        }
    }
}

// 0x5D1AC0 — "first to reach": once the attribute reaches the threshold
// (+0x10) and no other player already has it, award the points (state 2);
// another player at/over it fails the item (state 1).
MATCH_FUNC(0x5D1AC0)
void RGE_Victory_Conditions::UpdateCat1_5D1AC0(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        ScorePlayer5C30C0* o = owner_C;
        int off = it->attr * 4;
        int v = (int)*(float*)((char*)o->attributes + off);
        int pts = it->points;
        ScorePlayer5C30C0** players = ((ScorePlayer5C30C0**)o->world->players_4c);
        it->best = (float)v;
        int thr = it->divisor;
        if (v < thr)
            return;
        for (int i = 0; i < owner_C->world->player_count_48; i++) {
            if (i != owner_C->id && (float)thr <= *(float*)((char*)players[i]->attributes + off)) {
                it->disabled = 1;
                return;
            }
        }
        total_1C += pts - it->value;
        it->value = pts;
        it->disabled = 2;
    }
}

// 0x5D1B90 / 0x5D1C80 — "most" / "least": points while the attribute is at
// least the threshold and no other player is above (below) it; a tie keeps
// the current value.
// Both WIP: only the total update `field_1C += s - value` swaps ecx/edx
// (orig delta in edx, field in ecx); tried operand orders, a delta local, an inline helper, permute.py.
// ralog -l: the delta is the last round-robin local pick (cursor 1 -> ecx); the
// original needs one more (or two fewer) rr pick upstream. 7 spellings of the
// update, an else-arm s = 0, a players[i] local, no n local: all 18 lines.
// W5-14: id/divisor/owner/players-row locals, s before/after best, f/s order:
// all 18; `d = s - value; value = s; field_1C += d` gives 15 but folds to
// `add [ecx+0x1c],eax` (different shape).
// W7-9: SymPad scans (0..63) of 0x5D1B90/0x5D1C80/0x5D1D70: no change; early
// return / if-else swap / goto / duplicated update tail in the zero arms: no gain.
// W10: ralog -l confirms delta pick at cursor 1 (needs 2); `off + attrs` in q: no change.
// pickwhatif 2026-12-17: only rr cursor +1 just before the total delta temp (pick 7) matches: one rr pick more after the player loop (pure count), as in 0x5D1C80.
WIP_FUNC(0x5D1B90)
void RGE_Victory_Conditions::UpdateCat2_5D1B90(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        int attr = it->attr;
        int off = attr * 4;
        int v = (int)*(float*)((char*)owner_C->attributes + off);
        float f = (float)v;
        int s = it->points;
        it->best = f;
        ScorePlayer5C30C0** players = ((ScorePlayer5C30C0**)owner_C->world->players_4c);
        if (v < it->divisor)
            s = 0;
        else {
            int n = owner_C->world->player_count_48;
            for (int i = 1; i < n; i++) {
                if (i != owner_C->id) {
                    float* q = (float*)((char*)players[i]->attributes + off);
                    if (*q > f) {
                        s = 0;
                        break;
                    }
                    if (*q == f)
                        s = it->value;
                }
            }
        }
        if (s != it->value) {
            total_1C = s - it->value + total_1C;
            it->value = s;
        }
    }
}

// 0x5D1C80: same delta-pick miss as 0x5D1B90 above. close2: `+=`, a delta
// local, an `old` value local, else-if tie test, braces, goto-done, three
// operand orders of the total, the 0x5D1AC0-style owner local `o` (36..45 when
// used for players/n/id): all 5.
// pickwhatif 2026-12-17: only rr cursor +1 just before the total delta temp (pick 7) matches: one rr pick more after the loop (pure count).
WIP_FUNC(0x5D1C80)
void RGE_Victory_Conditions::UpdateCat3_5D1C80(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        int off = it->attr * 4;
        int v = (int)*(float*)((char*)owner_C->attributes + off);
        float f = (float)v;
        int s = it->points;
        it->best = f;
        ScorePlayer5C30C0** players = ((ScorePlayer5C30C0**)owner_C->world->players_4c);
        if (v < it->divisor)
            s = 0;
        else {
            int n = owner_C->world->player_count_48;
            for (int i = 1; i < n; i++) {
                if (i != owner_C->id) {
                    float* q = (float*)((char*)players[i]->attributes + off);
                    if (*q < f) {
                        s = 0;
                        break;
                    }
                    if (*q == f)
                        s = it->value;
                }
            }
        }
        if (s != it->value) {
            total_1C = s - it->value + total_1C;
            it->value = s;
        }
    }
}

// WIP: only diff is the register for the hoisted attr*4 offset in the loop
// (original reloads it into edx before the fild, ours into eax after);
// tried p/q/attrs locals, continue, short i, explicit byte offset, operand orders.
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// Sweep 2: permute --loose --types stays at 9; inline accessor helpers,
// reversed compare, char*/int offset forms and owner_C->world reloads don't move it.
// W5-14: ralog: `a` (prio 20) is the spilled offset, its loop reload gets eax
// after the attributes load; `a + attrs`, `off + (char*)attrs`, `&a[attrs]`,
// a float divisor local: all 9.
WIP_FUNC(0x5D1D70)
void RGE_Victory_Conditions::UpdateMost_5D1D70(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        int a = it->attr;
        int v = (int)owner_C->attributes[a];
        float f = (float)v;
        if (f > it->best)
            it->best = f;
        ScorePlayer5C30C0** players = ((ScorePlayer5C30C0**)owner_C->world->players_4c);
        for (int i = 1; i < owner_C->world->player_count_48; i++) {
            if (i != owner_C->id) {
                float* q = &players[i]->attributes[a];
                if ((float)it->divisor <= *q)
                    it->divisor = (int)*q;
            }
        }
        int s;
        if ((float)it->divisor <= it->best)
            s = it->points;
        else if (v == it->divisor)
            s = it->value;
        else
            s = 0;
        if (s != it->value) {
            total_1C += s - it->value;
            it->value = s;
        }
    }
}

MATCH_FUNC(0x5D1E60)
void RGE_Victory_Conditions::UpdateRatio_5D1E60(ScoreItem5C30C0* it)
{
    if (!it->disabled) {
        float f = (float)(int)owner_C->attributes[it->attr];
        if (f > it->best)
            it->best = f;
        int s = (int)(it->best / (float)it->divisor) * it->points;
        if (s != it->value) {
            total_1C += s - it->value;
            it->value = s;
        }
    }
}

// 0x5D1ED0 — sum of the item values with tag +0x04 (0xFF = all).
MATCH_FUNC(0x5D1ED0)
int RGE_Victory_Conditions::Sum_5D1ED0(unsigned char tag)
{
    int sum = 0;
    for (ScoreItem5C30C0* it = items_14; it; it = it->next_24)
        if (it->tag_4 == tag || tag == 0xff)
            sum += it->value;
    return sum;
}

// 0x5D1F00 — value of the last item with tag +0x02.
MATCH_FUNC(0x5D1F00)
int RGE_Victory_Conditions::Last_5D1F00(char a2)
{
    int* v2 = (int*)this->items_14;
    int result;
    for (result = 0; v2; v2 = *(int**)((char*)v2 + 36)) {
        if (*(unsigned char*)((char*)v2 + 2) == (unsigned char)a2)
            result = *(int*)((char*)v2 + 24);
    }
    return result;
}

// 0x5D1F20 — best value of the last item with tag +0x02.
MATCH_FUNC(0x5D1F20)
int RGE_Victory_Conditions::Best_5D1F20(unsigned char tag)
{
    int r = 0;
    for (ScoreItem5C30C0* it = items_14; it; it = it->next_24)
        if (it->tag_2 == tag)
            r = (int)it->best;
    return r;
}

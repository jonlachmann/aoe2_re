// TRIBE_Action_Make_Obj — see C_vt628B7C.hpp.
#include "C_vt628B7C.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x546850 — ctor (unit, type, a3, prepaid): base action 0x409600(unit, 1),
// vptr 0x628B7C, code 0x66; tells the unit's sound object 0x2CF/0x26B.
#ifndef MATCHED_NATIVE
class T546850Sound {
public:
    void SetOrder_412BE0(int id);
    void SetAction_412BF0(int id);
};
class T546850Unit {
public:
    T546850Sound* Get_52BDA0();
};
class T546850Action {
public:
    T546850Action(T546850Unit* unit, int a2);
    T546850Action(int file, int unit, int a3);
    ~T546850Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T546850Unit* unit_08;         // +0x08
    char pad_0c[0x3c - 0x0c];
    unsigned char paid_3c;        // +0x3C
    char pad_3d[3];
    short type_40;                // +0x40
    short pad_42;
    int progress_44;              // +0x44
    int f48;                      // +0x48
    int f4c;                      // +0x4C
};
class C_vt628B7C_546850 : public T546850Action {
public:
    C_vt628B7C_546850(T546850Unit* unit, short type, int a3, char prepaid);
};
// 0x546770 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x628B7C, code 0x66; reads type/progress/+0x48, then the sound ids.
void __cdecl sub_4BE980(int file, void* buf, int len);
class C_vt628B7C_546770 : public T546850Action {
public:
    C_vt628B7C_546770(int file, int unit);
};
MATCH_FUNC(0x546770)
C_vt628B7C_546770::C_vt628B7C_546770(int file, int unit)
    : T546850Action(file, unit, 1)
{
    f4c = 0;
    code_04 = 0x66;
    sub_4BE980(file, &type_40, 2);
    sub_4BE980(file, &progress_44, 4);
    sub_4BE980(file, &f48, 4);
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2cf);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x26b);
    }
}

#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
class Td546900 {
public:
    void Other_546900();
};
MATCH_FUNC(0x546830)
TRIBE_Action_Make_Obj* TRIBE_Action_Make_Obj::D_546830(int flags)
{
    ((Td546900*)this)->Other_546900();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE

MATCH_FUNC(0x546850)
C_vt628B7C_546850::C_vt628B7C_546850(T546850Unit* unit, short type, int a3, char prepaid)
    : T546850Action(unit, 1)
{
    f48 = a3;
    f4c = 0;
    code_04 = 0x66;
    type_40 = type;
    progress_44 = 0;
    if (prepaid == 0)
        paid_3c = 1;
    else
        paid_3c = 0;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2cf);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x26b);
    }
}
#endif

// 0x546900 — dtor: an unfinished make (state 6/10) in a running game gives
// back the type's count and attribute 0x51 (and its reservation when it
// was not prepaid); stop the work sound; base action dtor 0x409630.
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
class C_vt628B7C_546900 : public T546850Action {
public:
    ~C_vt628B7C_546900();
};
MATCH_FUNC(0x546900)
C_vt628B7C_546900::~C_vt628B7C_546900()
{
    TRIBE_Action_Make_Obj* self = (TRIBE_Action_Make_Obj*)this;
    if (self->state_0c == 6 || self->state_0c == 10) {
        RGE_Game_World* w = g_game_6645c4->world_41C;
        if (!w->game_state_29) {
        self->actor_08->owner_0c->Count_4AEA70(self->type_40, -1);
        ((T628B7CPlayer*)self->actor_08->owner_0c)->AddAttr_78(0x51, -((T628B7CPlayer*)self->actor_08->owner_0c)->Attr_5A5AD0(self->type_40, 0));
        if (!self->field_3c)
            ((T628B7CPlayer*)self->actor_08->owner_0c)->Release_59FA00(self->type_40);
        }
    }
    if (self->actor_08->AI_52BDA0())
        self->actor_08->Notify_407BF0(self->actor_08->id_04, self->actor_08->id_04, 0x1fa, 0x26b, 0, 0);
}
#endif

// 0x5469F0 — vtable +0x14 save: base 0x4098D0, then +0x40 (2) / +0x44 / +0x48.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
MATCH_FUNC(0x5469F0)
void TRIBE_Action_Make_Obj::Save_5469F0(int file)
{
    Save_4098D0(file);
    sub_4BEBD0(file, &type_40, 2);
    sub_4BEBD0(file, &progress_44, 4);
    sub_4BEBD0(file, &f48, 4);
}

// 0x546A30 — slot 7 (sub-action finished): start making the type when it
// exists and is affordable (state 6), else refund and stop (state 1).
MATCH_FUNC(0x546A30)
void TRIBE_Action_Make_Obj::Done_546A30(unsigned char ok)
{
    if (!ok)
        return;
    short id = type_40;
    if (id < 0) {
        ((T628B7CPlayer*)actor_08->owner_0c)->Refund_16C(0, id, actor_08->id_04, f48);
        return;
    }
    if (((T628B7CPlayer*)actor_08->owner_0c)->types_74[id] == 0) {
        ((T628B7CPlayer*)actor_08->owner_0c)->Refund_16C(0, id, actor_08->id_04, f48);
        return;
    }
    if (field_3c == 1 || ((T628B7CPlayer*)actor_08->owner_0c)->CanMake_59F980(id, 1.0f, 1)) {
        actor_08->owner_0c->Count_4AEA70(type_40, 1);
        ((T628B7CPlayer*)actor_08->owner_0c)->AddAttr_78(0x51, ((T628B7CPlayer*)actor_08->owner_0c)->Attr_5A5AD0(type_40, 0));
        SetState_4015F0(6);
        return;
    }
    ((T628B7CPlayer*)actor_08->owner_0c)->Refund_16C(0, type_40, actor_08->id_04, f48);
    actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x26b, 0, 0);
    SetState_4015F0(1);
}

// 0x546B40 — slot 23 (set state): state 6 drops back to 1 when the unit is
// gone or no longer the type's maker; state 10 arms a 5 s timer.
MATCH_FUNC(0x546B40)
void TRIBE_Action_Make_Obj::SetState_546B40(unsigned char s)
{
    state_0c = s;
    switch (s) {
    case 10:
        timer_2C = 5.0f;
        return;
    case 6: {
        RGE_Action_Object* u = actor_08;
        T628B7CType* t = ((T628B7CPlayer*)u->owner_0c)->types_74[type_40];
        if (t == 0 || u->object_state_48 != 2 || t->w180 != u->master_08->id_10)
            SetState_4015F0(1);
        break;
    }
    }
}

// 0x546BA0 — slot 10 (update): accumulate progress (difficulty-scaled for
// computer players, instant with the cheat flag) and finish when done.
MATCH_FUNC(0x546BA0)
char TRIBE_Action_Make_Obj::Update_546BA0()
{
    switch (state_0c) {
    case 10:
        timer_2C -= actor_08->owner_0c->world_8c->delta_sec_a8;
        if (timer_2C <= 0.0f && Finish_546CC0())
            return 1;
        break;
    case 1:
        return 1;
    case 6: {
        float rate;
        if (g_game_6645c4->field_9DC)
            rate = 1000.0f;
        else
            rate = actor_08->owner_0c->world_8c->delta_sec_a8 * ((RGE_Master_Action_Object*)actor_08->master_08)->work_rate_104;
        if (actor_08->owner_0c->Get_48F970()) {
            int d = actor_08->owner_0c->world_8c->Get194_5EA3A0();
            if (d == 3)
                rate *= 0.75f;
            else if (d == 4)
                rate *= 0.5f;
        }
        progress_44 += rate;
        if (progress_44 >= ((T628B7CPlayer*)actor_08->owner_0c)->types_74[type_40]->time_17e && Finish_546CC0())
            return 1;
        break;
    }
    }
    return 0;
}

// 0x546CC0 — finish: place the made object (0x546FF0); no spot -> wait
// (state 10) and notify the game (0x68). Otherwise give back the type's
// count and attribute 0x51, stop (state 1), notify (0x66), report the new
// object to the player (slot +0x170) and play the done sound; then send it to
// the unit's gather point (+0x1FC..+0x210): back into the unit while it has
// room, else to the target object or the nearest type-+0x210 site of either
// list within 3 tiles (garrison when it is a kind-0x50 object that accepts it).
// WIP: one spot only: the original also stores the second unit_08 read (the
// room check, kept in ebp) to the frame slot later used for the site type
// ([esp+0x20]); ours keeps it in ebp only. Tried an inline HasRoom member /
// static helper and permute.py (6x40, no gain). W8-6: v and the site type as
// one int variable, u reused as v: both still ebp-only (VC6 splits the webs).
// The store looks like the write-back of a memory-homed local cached in ebp.
#ifndef MATCHED_NATIVE
class RGE_Action_Object;
class T546CC0Sites { public: RGE_Action_Object* NearestReachable_49A6F0(int type, int a2, float x, float y, int a5, int a6, int a7); };
class T546CC0Lists { public: char pad_00[0x78]; T546CC0Sites* sites_78; T546CC0Sites* sites_7c; };
#include "engine-late/C_vt62D238.hpp"   // folded: T546CC0World
#include "sim/C_vt62B5A0.hpp"   // folded: T546CC0Player, T53Plr, T5C2100Player, S593D30Arg, T590AFFPlayer, T59D370Self, T59EF90Vt, T59F2A0Vt, T5A0F60Self, T5A13A0Self, T5A19C0Vt
class T546CC0Garrison {
public:
    virtual void s00();
    virtual int Accept_04(RGE_Action_Object* o, void* master, RGE_Action_Object* t, float x, float y, int a6, int a7, int a8);
};
#include "ui/C_vt620C7C.hpp"   // folded: T546CC0Master
#include "app/C_vt61CE24.hpp"   // folded: O416D50, T54C060Unit, T548BC0Obj, T628E24Unit, U54CFB0, U5449D0Obj, U406830, T53F670Obj, T546CC0Obj, T6290C4Unit, G62C7CCObj
// 2026-12-21 wave 3: the extra store is `v` written to [esp+0x20] (the slot `type` uses later) while v
// also sits in ebp; reusing u for v or an if(0) arm: no change.
// 2026-12-22 wave 8 (5): v through inline helpers taking it by reference / const& / pointer (address taken)
// still folds to ebp only (5); wave 8 sweeps: nothing.
// 2026-12-22 wave 9 (5): the stored slot [esp+0x20] is type's home; v's store there is a home store at def,
// so in the original v's web is homed (joined with a memory-resident variable), ours stays register-only.
// 2026-12-23 wave 10 (5): raforce over v, t, id, x, y, u, type, obj (each -200..300): never below 5, so v's extra
// home store is not a colour-order effect.
WIP_FUNC(0x546CC0)
char TRIBE_Action_Make_Obj::Finish_546CC0()
{
    RGE_Action_Object* obj;
    if (!Make_546FF0((int*)&obj)) {
        SetState_4015F0(10);
        g_game_6645c4->Notify_40(0x68, actor_08->owner_0c->player_id, type_40, actor_08->id_04, 0);
        return 0;
    }
    actor_08->owner_0c->Count_4AEA70(type_40, -1);
    ((T628B7CPlayer*)actor_08->owner_0c)->AddAttr_78(0x51, -((T628B7CPlayer*)actor_08->owner_0c)->Attr_5A5AD0(type_40, 0));
    SetState_4015F0(1);
    g_game_6645c4->Notify_40(0x66, actor_08->owner_0c->player_id, type_40, actor_08->id_04, 0);
    ((TRIBE_Player*)actor_08->owner_0c)->M_5A1270(type_40, actor_08->id_04, f48, obj->id_04);
    actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1fa, 0x26b, 0, 0);
    RGE_Action_Object* u = actor_08;
    if (((TRIBE_Building_Object*)u)->rallySet_1FC) {
        int id = ((TRIBE_Building_Object*)u)->rally_target_20C;
        float x = ((TRIBE_Building_Object*)u)->rallyX_200;
        float y = ((TRIBE_Building_Object*)u)->rallyY_204;
        RGE_Action_Object* t = 0;
        if (id != -1)
            t = u->owner_0c->world_8c->GetObject_5EA420(id);
        if (t == actor_08) {
            if (actor_08->AttachedCount_52C6A0() < 10) {
                obj->Attach_E0(actor_08, 1);
                return 1;
            }
            RGE_Action_Object* v = actor_08;
            if (v->AttachedCount_52C6A0() < v->master_08->garrison_capacity_30) {
                obj->Attach_E0(actor_08, 1);
                return 1;
            }
        }
        if (id != -1 && !t) {
            int type = ((TRIBE_Building_Object*)actor_08)->f_210;
            t = (*((T546CC0Lists**)actor_08->owner_0c->world_8c->players_4c))->sites_78->NearestReachable_49A6F0(type, -1, x, y, 0, 0, 0);
            if (t) {
                float dx = t->world_x_38 - x;
                float dy = t->world_y_3c - y;
                if (dx >= -3.0f && dx <= 3.0f && dy >= -3.0f && dy <= 3.0f)
                    goto found;
            }
            t = (*((T546CC0Lists**)actor_08->owner_0c->world_8c->players_4c))->sites_7c->NearestReachable_49A6F0(type, -1, x, y, 0, 0, 0);
            if (t) {
                float dx = t->world_x_38 - x;
                float dy = t->world_y_3c - y;
                if (dx < -3.0f || dx > 3.0f || dy < -3.0f || dy > 3.0f)
                    t = 0;
            }
        }
    found:
        obj->SetByte_48E330(1);
        if (t && ((RGE_Master_Action_Object*)t->master_08)->type_04 == 0x50
            && ((T546CC0Garrison*)((RGE_Master_Action_Object*)obj->master_08)->actions_F8)->Accept_04(obj, obj->master_08, t, x, y, 0, 3, 0)) {
            obj->Order_408370(t, x, y, 0, 0, 3);
            return 1;
        }
        obj->OrderTask_408060(t, x, y, 0);
    }
    return 1;
}
#endif

// 0x546FF0 — place the made object: type 0x53 becomes 0x125 half of the
// time; find a spot next to the unit (0x532030), then create it there
// (type slot +0x1C) and return the new object in *out.
class T546FF0Type {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06();
    virtual int Make_1C(T628B7CPlayer* owner, float x, float y, int z);   // +0x1C
};
class T546FF0Unit {
public:
    char pad_00[0x0c];
    T628B7CPlayer* owner_0c;      // +0x0C
    char pad_10[0x40 - 0x10];
    int z_40;                     // +0x40
    char Spot_532030(T546FF0Type* t, float* x, float* y);
};
MATCH_FUNC(0x546FF0)
char TRIBE_Action_Make_Obj::Make_546FF0(int* out)
{
    int id = type_40;
    if (id == 0x53 && rand_5FCA45() % 100 >= 50)
        id = 0x125;
    T546FF0Type* t = (T546FF0Type*)((T628B7CPlayer*)actor_08->owner_0c)->types_74[id];
    float x = -1.0f;
    float y = -1.0f;
    if (((T546FF0Unit*)actor_08)->Spot_532030(t, &x, &y)) {
        T546FF0Unit* u = (T546FF0Unit*)actor_08;
        *out = t->Make_1C(u->owner_0c, x, y, u->z_40);
        return 1;
    }
    return 0;
}

// 0x547080 — cancel: give back the type's count and attribute 0x51, stop
// (state 1), release the reservation unless prepaid, notify the game (0x67)
// and play the cancel sound.
MATCH_FUNC(0x547080)
int TRIBE_Action_Make_Obj::Cancel_547080()
{
    actor_08->owner_0c->Count_4AEA70(type_40, -1);
    ((T628B7CPlayer*)actor_08->owner_0c)->AddAttr_78(0x51, -((T628B7CPlayer*)actor_08->owner_0c)->Attr_5A5AD0(type_40, 0));
    SetState_4015F0(1);
    if (!field_3c)
        ((T628B7CPlayer*)actor_08->owner_0c)->Release_59FA00(type_40);
    g_game_6645c4->Notify_40(0x67, actor_08->owner_0c->player_id, type_40, 0, 0);
    actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x26b, 0, 0);
    return 1;
}

// 0x547130 — report the type being made and its progress in percent (100
// once done or waiting).
MATCH_FUNC(0x547130)
void TRIBE_Action_Make_Obj::Progress_547130(short* type, short* pct, int a3, int a4)
{
    *type = type_40;
    if (state_0c != 1 && state_0c != 10)
        *pct = (short)(progress_44 * 100.0f / ((T628B7CPlayer*)actor_08->owner_0c)->types_74[type_40]->time_17e);
    else
        *pct = 100;
}

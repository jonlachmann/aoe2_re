#include "C_vt6291AC.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600

// 0x54B1A0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6291ACf;

// 0x54AFE0 / 0x54B0F0 — ctors (saved game / unit, target, target object):
// base action 0x4095A0 / 0x409600, vptr 0x6291AC, code 0x6F. +0x40/+0x44
// (saves >= 10.07) and +0x48..+0x50 (saves >= 10.04) default to -1.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T54AFE0Obj {
public:
    char pad_00[0x0c];
    int owner_0c;                 // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[4];
    unsigned char state_48;       // +0x48
};
class T54AFE0Unit { public: char pad_00[0x0c]; int owner_0c; };
class T54AFE0Action {
public:
    T54AFE0Action(T54AFE0Unit* unit, int a2);
    T54AFE0Action(int file, int unit, int a3);
    ~T54AFE0Action();
    virtual void V0();
    void SetTarget_409AD0(T54AFE0Obj* obj);
    void SetTarget2_409B50(T54AFE0Obj* obj);
    short code_04;                // +0x04
    short pad_06;
    T54AFE0Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    char pad_2c[4];
    int target_30;                // +0x30
    char pad_34[0x40 - 0x34];
    float f40;                    // +0x40
    float f44;                    // +0x44
    unsigned char b48;            // +0x48
    char pad_49[3];
    int f4c;                      // +0x4C
    int f50;                      // +0x50
};
class C_vt6291AC_54AFE0 : public T54AFE0Action {
public:
    C_vt6291AC_54AFE0(int file, int unit);
};
// Matches only in this TU: compiled alone the >= 10.07 read branch shares
// one exit instead of getting its own EH epilogue (per-TU VC6 state).
MATCH_FUNC(0x54AFE0)
C_vt6291AC_54AFE0::C_vt6291AC_54AFE0(int file, int unit)
    : T54AFE0Action(file, unit, 1)
{
    code_04 = 0x6f;
    if (g_6611fc >= 10.04f) {
        sub_4BE980(file, &b48, 1);
        sub_4BE980(file, &f4c, 4);
        sub_4BE980(file, &f50, 4);
    } else {
        b48 = 0xff;
        f4c = 0;
        f50 = 0;
    }
    if (g_6611fc >= 10.07f) {
        sub_4BE980(file, &f40, 4);
        sub_4BE980(file, &f44, 4);
    } else {
        f40 = -1.0f;
        f44 = -1.0f;
    }
}
#endif
MATCH_FUNC(0x54B0D0)
C_vt6291AC* C_vt6291AC::D_54B0D0(int flags)
{
    Init_54B1F0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
class C_vt6291AC_54B0F0 : public T54AFE0Action {
public:
    C_vt6291AC_54B0F0(T54AFE0Unit* unit, int target, T54AFE0Obj* obj);
};
MATCH_FUNC(0x54B0F0)
C_vt6291AC_54B0F0::C_vt6291AC_54B0F0(T54AFE0Unit* unit, int target, T54AFE0Obj* obj)
    : T54AFE0Action(unit, 1)
{
    code_04 = 0x6f;
    target_30 = target;
    if (obj && obj->state_48 == 2) {
        if (obj->owner_0c == unit_08->owner_0c) {
            SetTarget2_409B50(obj);
            x_20 = -1.0f;
            y_24 = -1.0f;
            z_28 = -1.0f;
        } else {
            SetTarget_409AD0(obj);
            x_20 = obj->x_38;
            y_24 = obj->y_3c;
            z_28 = obj->z_40;
        }
    }
    f40 = -1.0f;
    f44 = -1.0f;
}
#endif
MATCH_FUNC(0x54B1A0)
C_vt6291AC* C_vt6291AC::Init_54B1A0(int a1, int a2, float a3, float a4, float a5)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->task_30 = (S589AF0*)a2;
    *(void**)this = &g_vt_6291ACf;
    this->actionType_04 = 0x6f;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->field_40 = -1.0f;
    this->field_44 = -1.0f;
    this->targetZ_28 = a5;
    return this;
}

MATCH_FUNC(0x54B1F0)
void C_vt6291AC::Init_54B1F0()
{
    int* p = *(int**)((char*)this + 8);
    *(int*)((char*)this) = 0x6291ac;
    *(int*)((char*)p + 0x44) = 0;
    *(short*)((char*)(*(void**)((char*)this + 8)) + 0x4c) = -1;
    ((T409630*)this)->Init_409630();
}

// 0x54B210 — vtable +0x14 save: base 0x4098D0, then +0x48 (1) / +0x4C /
// +0x50 / +0x40 / +0x44.
// 0x54B270 — vtable +0x1C: when a, code 4 (target) / 8 (+0x14 object) / 2;
// else code 3.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
MATCH_FUNC(0x54B210)
void C_vt6291AC::Save_54B210(int file)
{
    ((Ta4098D0*)this)->Save_4098D0(file);
    sub_4BEBD0(file, &b48, 1);
    sub_4BEBD0(file, &f4c, 4);
    sub_4BEBD0(file, &f50, 4);
    sub_4BEBD0(file, &field_40, 4);
    sub_4BEBD0(file, &field_44, 4);
}

MATCH_FUNC(0x54B270)
void C_vt6291AC::Activate_54B270(char a)
{
    if (a) {
        if (target_10)
            SetState_4015F0(4);
        else if (*(int*)((char*)this + 0x14))
            SetState_4015F0(8);
        else
            SetState_4015F0(2);
    } else
        SetState_4015F0(3);
}

// 0x54B2B0 — vtable +0x5C SetState: 3 plays 0x202 and sets the 0x54BDE0
// task; 2 idles (targets cleared, point -1); 11 / 4 queue a 0x44 move to
// the point / target (+0x30 range); 6 keeps working a foreign-owned target,
// else -> 8; 100 picks up a kind-3 load (amount 1, sound +0x44) -> 8; 8 finds
// a drop site (master +0x108, same player) and moves there, re-deriving the
// pickup point (+0x40/+0x44) and setting the load via target slot +0x228,
// else plays 0x203 -> 13; 101 credits the load by distance (|d| minus twice
// the site size, min 0.1) as kind 3 and 0x65 to the player.
#include <math.h>
#ifndef MATCHED_NATIVE
#define T54B2B0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
class C_vt61CE24;
class T54B2B0Map { public: C_vt61CE24* NearestReachable_49A6F0(int type, int a2, float x, float y, int a5, int a6, C_vt61CE24* u); };
class T54B2B0Res { public: char pad_00[8]; int n_08; };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
#define T54B2B0_P8(p) T54B2B0_P4(p##a) T54B2B0_P4(p##b)
#include "app/C_vt61CE24.hpp"   // folded: U403FC0, T628B7CUnit, T54B2B0Obj, T53FE60Obj
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T54B2B0Move {
public:
    T54B2B0Move(C_vt61CE24* unit, C_vt61CE24* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T54B2B0Move3 {
public:
    T54B2B0Move3(C_vt61CE24* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x54B2B0)
void C_vt6291AC::SetState_54B2B0(unsigned char s)
{
    ((TActList*)subActions_34)->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x267, 0, 0);
        actor_08->SetGraphic_52A380(Get_54BDE0());
        return;
    case 2:
        actor_08->SetGraphic_52A380(Get_54BDE0());
        SetTarget_402960(0);
        SetTarget2_409B50(0);
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        return;
    case 11: {
        T54B2B0Move3* a = new T54B2B0Move3(actor_08, targetX_20, targetY_24, targetZ_28, 0, Get_54BDB0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        ((TActList*)subActions_34)->Prepend_405F00(a);
        return;
    }
    case 4: {
        if (!target_10) {
            SetState_4015F0(8);
            return;
        }
        targetX_20 = ((C_vt61CE24*)target_10)->world_x_38;
        targetY_24 = ((C_vt61CE24*)target_10)->world_y_3c;
        targetZ_28 = ((C_vt61CE24*)target_10)->world_z_40;
        T54B2B0Move* a = new T54B2B0Move(actor_08, (C_vt61CE24*)target_10, task_30->workRange_24, Get_54BDB0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        ((TActList*)subActions_34)->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 6:
        if (target_10 && ((C_vt61CE24*)target_10)->owner_0c->player_id != actor_08->owner_0c->player_id) {
            actor_08->SetGraphic_52A380(Get_54BDB0());
            return;
        }
        SetTarget_402960(0);
        SetState_4015F0(8);
        return;
    case 100:
        field_40 = ((C_vt61CE24*)target_10)->world_x_38;
        field_44 = ((C_vt61CE24*)target_10)->world_y_3c;
        actor_08->SetGraphic_52A380(((int)task_30->procGfx_38));
        if (task_30->gatherSnd_44)
            task_30->gatherSnd_44->Play_51FF10(1, 0, 0, -1, -1);
        actor_08->attribute_type_held_4c = 3;
        actor_08->attribute_amount_held_44 = 1.0f;
        SetState_4015F0(8);
        return;
    case 8: {
        float x, y;
        if (!target2_14 || ((C_vt620C7C*)((C_vt61CE24*)target2_14)->master_08)->id_10 != ((C_vt620C7C*)actor_08->master_08)->drop_site_108
            || ((C_vt61CE24*)target2_14)->owner_0c != actor_08->owner_0c) {
            C_vt61CE24* u = actor_08;
            short d = ((C_vt620C7C*)u->master_08)->drop_site_108;
            if (d != -1)
                SetTarget2_409B50((C_vt61CE24*)((T54B2B0Map*)u->owner_0c->list_78)->NearestReachable_49A6F0(d, ((C_vt620C7C*)u->master_08)->drop_site2_10A, u->world_x_38, u->world_y_3c, 1, 2, u));
            else
                SetTarget2_409B50(0);
        }
        if (target2_14) {
            T54B2B0Move* a = new T54B2B0Move(actor_08, (C_vt61CE24*)target2_14, 0, Get_54BDB0());
            if (!a) {
                SetState_4015F0(0xd);
                return;
            }
            ((TActList*)subActions_34)->Prepend_405F00(a);
            a->SetByte_409E10(1);
            if (target_10 && (field_44 < 0.0f || field_40 < 0.0f)) {
                field_44 = ((C_vt61CE24*)target_10)->world_y_3c;
                field_40 = ((C_vt61CE24*)target_10)->world_x_38;
            }
            y = field_44;
            if (!(y < 0.0f)) {
                x = field_40;
                if (!(x < 0.0f)) {
                    if (actor_08->attribute_amount_held_44 > 0.0f) {
                        actor_08->attribute_amount_held_44 = ((C_vt61CE24*)target2_14)->Get_41A0A0(x, y, ((C_vt620C7C*)actor_08->master_08)->work_rate_104, ((C_vt620C7C*)actor_08->master_08)->speed);
                        actor_08->attribute_type_held_4c = 3;
                    }
                    return;
                }
            }
            actor_08->attribute_amount_held_44 = 0;
            actor_08->attribute_type_held_4c = -1;
            return;
        }
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x203, 0x267, 0, 0);
        SetState_4015F0(0xd);
        return;
    }
    case 101: {
        C_vt61CE24* u = actor_08;
        if (!(u->attribute_amount_held_44 > 0.0f))
            return;
        if (target_10 && (field_44 < 0.0f || field_40 < 0.0f)) {
            field_44 = ((C_vt61CE24*)target_10)->world_y_3c;
            field_40 = ((C_vt61CE24*)target_10)->world_x_38;
        }
        if (field_44 >= 0.0f && field_40 >= 0.0f) {
            C_vt61CE24* t = (C_vt61CE24*)target2_14;
            float dx = field_40 - t->world_x_38;
            float dy = field_44 - t->world_y_3c;
            if (dx < 0.0f)
                dx = -dx;
            if (dy < 0.0f)
                dy = -dy;
            dx = dx - ((C_vt620C7C*)t->master_08)->radius_x_34 * 2.0f;
            dy = dy - ((C_vt620C7C*)t->master_08)->radius_y_38 * 2.0f;
            if (dx < 0.0f)
                dx = 0.0f;
            if (dy < 0.0f)
                dy = 0.0f;
            float d = (float)sqrt(dy * dy + dx * dx);
            if (d < 0.1f)
                d = 0.1f;
            float v = (d / ((T54B2B0Res*)u->owner_0c->world_8c->map_34)->n_08 + 0.3f) * ((C_vt620C7C*)u->master_08)->work_rate_104 * d * 2.0f / ((C_vt620C7C*)u->master_08)->speed;
            f50 = v;
            u->owner_0c->AddAttr_4AC310(3, v, 1);
            actor_08->owner_0c->AddAttr_4AC310(0x65, f50, 0);
        }
        actor_08->attribute_amount_held_44 = 0;
        actor_08->attribute_type_held_4c = -1;
        return;
    }
    }
}
#undef T54B2B0_P8
#undef T54B2B0_P4
#endif

// 0x54B9D0 — vtable update (gatherer-style action): drop vanished/dead
// targets; a target now owned by the unit's own player ends the action
// (state 1, sound 0x1FB unless +0x3C, returns 4); 11/4/8 wait on the +0x34
// move with a 0.5 s retry timer (+0x2C), 6 works the target via unit slot
// +0x2F0 (-> 0x64), 101 picks 4 or 2, 13 plays 0x1F9 and returns 3.
// WIP: full size, only block layout differs: the end-of-switch `xor al,al;
// pop esi; ret` lands after case 11's SetState(4) (ours) instead of after
// case 8's SetState(8) at 0x54BC51 (dupB move-up target), shifting the case
// 11 jumps. Tried break/return mixes, goto-shared SetState(2)/(8), if/else
// timers, case reorder, an explicit default arm.
#ifndef MATCHED_NATIVE
class T54B9D0List {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual unsigned char State_10();
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#define V8(p, n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3(); \
    virtual void p##n##_4(); virtual void p##n##_5(); virtual void p##n##_6(); virtual void p##n##_7();
struct T54B9D0Unit {
public:
    V8(a, 0) V8(a, 1) V8(a, 2) V8(a, 3) V8(a, 4) V8(a, 5) V8(a, 6) V8(a, 7) V8(a, 8) V8(a, 9) V8(a, 10)
    virtual void a11_0(); virtual void a11_1(); virtual void a11_2(); virtual void a11_3();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    V8(b, 0) V8(b, 1) V8(b, 2) V8(b, 3) V8(b, 4) V8(b, 5) V8(b, 6) V8(b, 7) V8(b, 8)
    virtual void b9_0(); virtual void b9_1(); virtual void b9_2();
    V8(c, 0) V8(c, 1) virtual void c2_0(); virtual void c2_1(); virtual void c2_2(); virtual void c2_3();
    virtual char CanWork_2F0(T54B9D0Unit* t, float a2, float a3);   // +0x2F0
    int id_04;                    // +0x04
    char pad_08[4];
    C_vt622368* owner_0c;      // +0x0C
    char pad_10[0x48 - 0x10];
    unsigned char state_48;       // +0x48
};
#undef V8
class C_vt6291AC_54B9D0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void SetTarget_54(T54B9D0Unit* t);                // +0x54
    virtual void SetTarget2_58(T54B9D0Unit* t);               // +0x58
    virtual void SetState_5C(unsigned char s);                // +0x5C
    short code_04;
    short pad_06;
    T54B9D0Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T54B9D0Unit* target_10;       // +0x10
    T54B9D0Unit* target2_14;      // +0x14
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    char pad_20[0x2c - 0x20];
    float timer_2c;               // +0x2C
    char pad_30[4];
    T54B9D0List* actions_34;      // +0x34
    char pad_38[4];
    unsigned char quiet_3c;       // +0x3C
    unsigned char Update_54B9D0();
};
WIP_FUNC(0x54B9D0)
unsigned char C_vt6291AC_54B9D0::Update_54B9D0()
{
    if (target_id_18 != -1) {
        T54B9D0Unit* o = ((T54B9D0Unit*)unit_08->owner_0c->world_8c->GetObject_5EA420(target_id_18));
        if (!o)
            SetTarget_54(o);
    }
    if (target2_id_1c != -1) {
        T54B9D0Unit* o = ((T54B9D0Unit*)unit_08->owner_0c->world_8c->GetObject_5EA420(target2_id_1c));
        if (!o)
            SetTarget2_58(o);
    }
    if (target_10 && target_10->state_48 >= 7)
        SetTarget_54(0);
    if (target2_14 && target2_14->state_48 >= 7)
        SetTarget2_58(0);
    T54B9D0Unit* t = target_10;
    if (t && unit_08->owner_0c->player_id == t->owner_0c->player_id) {
        SetTarget_54(0);
        SetTarget2_58(0);
        SetState_5C(1);
        if (!quiet_3c)
            unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x1fb, 0x267, target_id_18, 0);
        return 4;
    }
    switch (state_0c) {
    case 11:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                if (t) {
                    SetState_5C(4);
                    return 0;
                }
                SetState_5C(2);
                return 0;
            }
            return 0;
        }
        switch (actions_34->State_10()) {
        case 1:
        case 2:
        case 5:
            SetState_5C(2);
            return 0;
        case 3:
        case 4:
            timer_2c = -0.5f;
            return 0;
        }
        return 0;
    case 4:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                if (t) {
                    SetState_5C(4);
                    return 0;
                }
                SetState_5C(8);
                return 0;
            }
            return 0;
        }
        switch (actions_34->State_10()) {
        case 5:
            SetTarget_54(0);
            SetState_5C(8);
            return 0;
        case 1:
        case 2:
            SetState_5C(6);
            return 0;
        case 3:
        case 4:
            timer_2c = -0.5f;
            return 0;
        }
        return 0;
    case 6:
        if (!t) {
            SetState_5C(8);
            return 0;
        }
        if (unit_08->CanWork_2F0(t, 0, 0))
            SetState_5C(0x64);
        return 0;
    case 8:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                SetState_5C(8);
                return 0;
            }
            return 0;
        }
        switch (actions_34->State_10()) {
        case 3:
        case 4:
        case 5:
            timer_2c = -0.5f;
            return 0;
        case 1:
        case 2:
            if (target2_14) {
                SetState_5C(0x65);
                return 0;
            }
            SetState_5C(8);
            return 0;
        }
        return 0;
    case 101:
        if (t) {
            SetState_5C(4);
            return 0;
        }
        SetState_5C(2);
        return 0;
    case 1:
        return 1;
    case 13:
        unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x267, 0, 0);
        SetState_5C(2);
        return 3;
    }
    return 0;
}
#endif

// 0x54BDB0 — speed value with a zero-guarded fallback.
MATCH_FUNC(0x54BDB0)
int C_vt6291AC::Get_54BDB0()
{
    if (*(float*)((char*)((int*)this->actor_08) + 68) > 0.0f) {
        int result = *(int*)((char*)*(int**)((char*)this + 48) + 64);
        if (result)
            return result;
    }
    return *(int*)((char*)*(int**)((char*)this + 48) + 52);
}

// 0x54BDE0 — same value choice through the object's own member.
MATCH_FUNC(0x54BDE0)
int C_vt6291AC::Get_54BDE0()
{
    int* v1 = ((int*)this->actor_08);
    int* v2 = (*(int **)&this->task_30);
    if (*(float*)((char*)v1 + 68) > 0.0f) {
        int result = *(int*)((char*)v2 + 64);
        if (result)
            return result;
    }
    return *(int*)((char*)*(int*)((char*)v1 + 8) + 24);
}

// 0x54BE20 / 0x54BEB0 — vtable +0x30 / +0x34: a drop site of the unit's
// player whose type matches the unit type's +0x108 (code 8 via slot +0x58);
// else move to the point (code 0xB) / work a live (state 2) object (code 4).
class U6291ACMaster { public: char pad_00[0x10]; short id_10; char pad_12[0x108 - 0x12]; short drop_108; };
class U6291ACObj {
public:
    char pad_00[8];
    U6291ACMaster* master_08;     // +0x08
    void* player_0c;              // +0x0C
    char pad_10[0x48 - 0x10];
    unsigned char state_48;       // +0x48
};
MATCH_FUNC(0x54BE20)
int C_vt6291AC::MoveTo_54BE20(U6291ACObj* o, float x, float y, float z)
{
    if (o) {
        U6291ACObj* u = (U6291ACObj*)actor_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            if (o == (U6291ACObj*)target2_14 && state_0c == 8)
                return 1;
            SetTarget2_409B50((C_vt61CE24*)o);
            SetState_4015F0(8);
            return 1;
        }
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xb);
    return 1;
}

MATCH_FUNC(0x54BEB0)
int C_vt6291AC::Work_54BEB0(U6291ACObj* o, float x, float y, float z)
{
    if (o && o->state_48 == 2) {
        if (o == (U6291ACObj*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        U6291ACObj* u = (U6291ACObj*)actor_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            SetTarget2_409B50((C_vt61CE24*)o);
            SetState_4015F0(8);
            return 1;
        }
        SetTarget_402960((C_vt61CE24*)o);
        SetState_4015F0(4);
        return 1;
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xb);
    return 1;
}

// C_vt6287CC — see C_vt6287CC.hpp.
#include "C_vt6287CC.hpp"

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x542A50 — three-argument constructor wrapper with type word 0x69.
extern char g_vt_6287CC;
MATCH_FUNC(0x542A50)
C_vt6287CC* C_vt6287CC::Init_542A50(int a1, int a2)
{
    ((C_vt61C524*)this)->Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_6287CC;
    this->actionType_04 = 0x69;
    return this;
}

// 0x542A80 — ctor (unit, type, target): base action 0x409600(unit, 1), vptr
// 0x6287CC, code 0x69; aims at the target and takes its position as goal.
#ifndef MATCHED_NATIVE
class T542A80Target {
public:
    char pad_00[0x38];
    float x_38, y_3c, z_40;       // +0x38
};
class T542A80Action {
public:
    T542A80Action(int unit, int a2);
    ~T542A80Action();
    virtual void V0();
    void Hook_409AD0(T542A80Target* target);
    short code_04;                // +0x04
    short pad_06;
    char pad_08[0x20 - 0x08];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    int type_30;                  // +0x30
};
class C_vt6287CC_542A80 : public T542A80Action {
public:
    C_vt6287CC_542A80(int unit, int type, T542A80Target* target);
};
MATCH_FUNC(0x542A80)
C_vt6287CC_542A80::C_vt6287CC_542A80(int unit, int type, T542A80Target* target)
    : T542A80Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x69;
    Hook_409AD0(target);
    x_20 = target->x_38;
    y_24 = target->y_3c;
    z_28 = target->z_40;
}
#endif

// 0x542B00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6287CCf;
MATCH_FUNC(0x542B00)
C_vt6287CC* C_vt6287CC::Init_542B00(int a1, int a2, float a3, float a4, float a5)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->task_30 = (S589AF0*)a2;
    *(void**)this = &g_vt_6287CCf;
    this->actionType_04 = 0x69;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->targetZ_28 = a5;
    return this;
}

// 0x542B40 — vtable +0x1C: no target -> code 3; a target of class 0x15 / 2 /
// 0x14 / 0x16 / 0x35 keeps the code, anything else -> code 4.
#include "sim/TActionView.hpp"
MATCH_FUNC(0x542B40)
void C_vt6287CC::Activate_542B40(char a)
{
    if (target_10) {
        short c = ((TActMaster*)((C_vt61CE24*)target_10)->master_08)->class_16;
        if (c != 0x15 && c != 2 && c != 0x14 && c != 0x16 && c != 0x35)
            SetState_4015F0(4);
    } else
        SetState_4015F0(3);
}

// 0x542B80 — vtable +0x5C: store the state; 3 plays the work sound and,
// like 2, idles the unit (slot +0x40); 11 / 4 queue a 0x44 move to the goal
// point (0x4073F0) / to the target (0x407460, range from player attribute
// 0x5A or 0.1) on the +0x34 list (state 0xD when it cannot be built); 6 / 7
// set the unit's task from the type (+0x34 / +0x38) and 7 pings +0x44.
#ifndef MATCHED_NATIVE
class T542B80Res { public: char pad_000[0x168]; float range_168; };
class T542B80Player { public: char pad_00[0xa8]; T542B80Res* res_a8; };
class T542B80Master { public: char pad_00[0x18]; int task_18; };
#include "sim/C_vt627094.hpp"   // folded: T542B80Obj
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T542B80Move3 {
public:
    T542B80Move3(C_vt61CE24* unit, float x, float y, float z, int a5, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T542B80Move {
public:
    T542B80Move(C_vt61CE24* unit, C_vt61CE24* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x542B80)
void C_vt6287CC::SetState_542B80(unsigned char s)
{
    ((TActList*)subActions_34)->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        ((C_vt627094*)actor_08)->M_407BF0(((C_vt627094*)actor_08)->id_04, ((C_vt627094*)actor_08)->id_04, 0x202, 0x25b, 0, 0);
    case 2:
        ((C_vt627094*)actor_08)->SetGraphic_52A380(((T542B80Master*)((C_vt627094*)actor_08)->master_08)->task_18);
        return;
    case 11: {
        T542B80Move3* a = new T542B80Move3(actor_08, targetX_20, targetY_24, targetZ_28, 0, ((int)task_30->moveGfx_34));
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        ((TActList*)subActions_34)->Prepend_405F00(a);
        return;
    }
    case 4: {
        targetX_20 = ((C_vt627094*)((C_vt61CE24*)target_10))->world_x_38;
        targetY_24 = ((C_vt627094*)((C_vt61CE24*)target_10))->world_y_3c;
        targetZ_28 = ((C_vt627094*)((C_vt61CE24*)target_10))->world_z_40;
        float range = 0.1f;
        T542B80Res* r = ((T542B80Player*)((C_vt627094*)actor_08)->owner_0c)->res_a8;
        if (r->range_168 != 0.0f)
            range = r->range_168;
        T542B80Move* a = new T542B80Move(actor_08, ((C_vt61CE24*)target_10), range, ((int)task_30->moveGfx_34));
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        ((TActList*)subActions_34)->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 6:
        targetX_20 = ((C_vt627094*)((C_vt61CE24*)target_10))->world_x_38;
        targetY_24 = ((C_vt627094*)((C_vt61CE24*)target_10))->world_y_3c;
        targetZ_28 = ((C_vt627094*)((C_vt61CE24*)target_10))->world_z_40;
        ((C_vt627094*)actor_08)->SetGraphic_52A380(((int)task_30->moveGfx_34));
        return;
    case 7:
        ((C_vt627094*)actor_08)->SetGraphic_52A380(((int)task_30->procGfx_38));
        if (task_30->gatherSnd_44)
            task_30->gatherSnd_44->Play_51FF10(1, 0, 0, -1, -1);
        return;
    }
}
#endif

// 0x542E00 — vtable +0x28 update: drop a vanished target (state 3), a
// vanished +0x1C target, a target not in state 2 or below half (+0x30 < 0.5);
// a target of a non-allied player stops the unit (state 1, report
// 0x1FB/0x25B, ret 4). 11 / 4 follow the move (done -> 3 / 6, blocked -> 0xB,
// failed -> 0xD); 6 waits for reach (-> 7); 7 re-aims when the target moved
// and is close (0.1 or player attribute 0x5A, or 0.5), then works it by
// world dt * type rate * +0x30 rate * attribute 0x59 (slot +0x94: 1 done ->
// 3, 2 full -> report, state 2). 13 reports 0x1F9/0x25B, state 2, ret 3.
#ifndef MATCHED_NATIVE
class C_vt61CE24;
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class T542E00Res { public: char pad_000[0x164]; float rate_164; float range_168; };
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
class T542E00Master { public: char pad_00[0x104]; float rate_104; };
#include "app/C_vt61CE24.hpp"   // folded: T542E00Obj
MATCH_FUNC(0x542E00)
char C_vt6287CC::Update_542E00()
{
    if (targetId_18 != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18)) {
        SetTarget_402960(0);
        SetState_4015F0(3);
        return 0;
    }
    if (target2Id_1C != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && (((C_vt61CE24*)target_10)->object_state_48 != 2 || ((C_vt61CE24*)target_10)->hp_30 < 0.5f)) {
        SetTarget_402960(0);
        SetState_4015F0(3);
        return 0;
    }
    if (target_10 && !actor_08->owner_0c->IsSelf_4AAEE0(((C_vt61CE24*)target_10)->owner_0c->player_id)) {
        SetState_4015F0(1);
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1fb, 0x25b, 0, 0);
        return 4;
    }
    switch (state_0c) {
    case 11:
        switch (((TActList*)subActions_34)->Status_10()) {
        case 4:
            SetTarget_402960(0);
            SetState_4015F0(0xb);
            break;
        case 1:
        case 2:
        case 5:
            SetState_4015F0(3);
            break;
        case 3:
            SetState_4015F0(0xd);
            break;
        }
        break;
    case 4:
        switch (((TActList*)subActions_34)->Status_10()) {
        case 4:
        case 5:
            SetTarget_402960(0);
            SetState_4015F0(0xb);
            break;
        case 3:
            SetState_4015F0(0xd);
            break;
        case 1:
        case 2:
            SetState_4015F0(6);
            break;
        }
        break;
    case 6:
        if (!target_10) {
            SetState_4015F0(3);
            break;
        }
        if (actor_08->Turn_48CC70(((C_vt61CE24*)target_10), 0, 0))
            SetState_4015F0(7);
        break;
    case 7: {
        C_vt61CE24* t = (C_vt61CE24*)target_10;
        if (!t) {
            SetState_4015F0(3);
            break;
        }
        if (t->world_x_38 != targetX_20 || targetY_24 != t->world_y_3c) {
            float d = actor_08->Dist_52B460(t);
            float r = 0.1f;
            if (((T542E00Res*)actor_08->owner_0c->attrs)->range_168 != 0.0f)
                r = ((T542E00Res*)actor_08->owner_0c->attrs)->range_168;
            if (d > r && d > 0.5) {
                SetState_4015F0(3);
                break;
            }
            targetX_20 = ((C_vt61CE24*)target_10)->world_x_38;
            targetY_24 = ((C_vt61CE24*)target_10)->world_y_3c;
            targetZ_28 = ((C_vt61CE24*)target_10)->world_z_40;
            actor_08->Turn_48CC70(((C_vt61CE24*)target_10), 0, 0);
        }
        float amount = actor_08->owner_0c->world_8c->delta_sec_a8 * ((T542E00Master*)actor_08->master_08)->rate_104 * task_30->workValue1_1c;
        float m = ((T542E00Res*)actor_08->owner_0c->attrs)->rate_164;
        if (m > 0.0f)
            amount *= m;
        char r = ((C_vt61CE24*)target_10)->Heal_94(amount);
        if (r == 1) {
            SetState_4015F0(3);
            break;
        }
        if (r == 2) {
            actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1fb, 0x25b, 0, 0);
            SetState_4015F0(2);
        }
        break;
    }
    case 1:
        return 1;
    case 13:
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x25b, 0, 0);
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}
#endif

// 0x543160 — vtable +0x34: follow target t (kept when already moving to it
// in state 4/6/7): aim at its position, then vtable +0x1C(1).
MATCH_FUNC(0x543160)
int C_vt6287CC::Work_543160(C_vt61CE24* t, float x, float y, float z)
{
    if (t) {
        if (t == ((C_vt61CE24*)target_10) && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        SetTarget_402960(t);
        targetX_20 = t->world_x_38;
        targetY_24 = t->world_y_3c;
        targetZ_28 = t->world_z_40;
        M_401500(1);
        return 1;
    }
    return 0;
}

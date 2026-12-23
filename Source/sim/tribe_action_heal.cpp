// TRIBE_Action_Heal — see C_vt6287CC.hpp.
#include "ptrint.h"
#include "C_vt6287CC.hpp"

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
#include "app/C_vt61CAB4.hpp"
// 0x542A50 — three-argument constructor wrapper with type word 0x69.
extern char g_vt_6287CC;
MATCH_FUNC(0x542A50)
TRIBE_Action_Heal* TRIBE_Action_Heal::Init_542A50(int a1, PTRINT a2)
{
    Init_4095A0(a1, a2, 1);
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
    T542A80Action(PTRINT unit, int a2);
    ~T542A80Action();
    virtual void V0();
    void Hook_409AD0(T542A80Target* target);
    short code_04;                // +0x04
    short pad_06;
    char pad_08[0x20 - 0x08];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    PTRINT type_30;                  // +0x30
};
class C_vt6287CC_542A80 : public T542A80Action {
public:
    C_vt6287CC_542A80(PTRINT unit, PTRINT type, T542A80Target* target);
};
MATCH_FUNC(0x542A80)
C_vt6287CC_542A80::C_vt6287CC_542A80(PTRINT unit, PTRINT type, T542A80Target* target)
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
TRIBE_Action_Heal* TRIBE_Action_Heal::Init_542B00(PTRINT a1, PTRINT a2, float a3, float a4, float a5)
{
    Init_409600(a1, 1);
    this->task_30 = (RGE_Task*)a2;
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
void TRIBE_Action_Heal::Activate_542B40(char a)
{
    if (target_10) {
        short c = target_10->master_08->cls_16;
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
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100
#include "ui/C_vt621200.hpp"   // folded: T542B80Master, T48CAE0Unit
#include "sim/C_vt627094.hpp"   // folded: T542B80Obj
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T542B80Move3 {
public:
    T542B80Move3(RGE_Action_Object* unit, float x, float y, float z, int a5, PTRINT a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T542B80Move {
public:
    T542B80Move(RGE_Action_Object* unit, RGE_Action_Object* target, float range, PTRINT a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x542B80)
void TRIBE_Action_Heal::SetState_542B80(unsigned char s)
{
    subActions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x202, 0x25b, 0, 0);
    case 2:
        actor_08->SetGraphic_52A380(((PTRINT)actor_08->master_08->standing_graphic_18));
        return;
    case 11: {
        T542B80Move3* a = new T542B80Move3(actor_08, targetX_20, targetY_24, targetZ_28, 0, ((PTRINT)task_30->moveGfx_34));
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        return;
    }
    case 4: {
        targetX_20 = (target_10)->world_x_38;
        targetY_24 = ((RGE_Static_Object*)((RGE_Action_Object*)target_10))->world_y_3c;
        targetZ_28 = (target_10)->world_z_40;
        float range = 0.1f;
        T542B80Res* r = ((T542B80Res*)((RGE_Static_Object*)actor_08)->owner_0c->attrs);
        if (r->range_168 != 0.0f)
            range = r->range_168;
        T542B80Move* a = new T542B80Move(actor_08, ((RGE_Action_Object*)target_10), range, ((PTRINT)task_30->moveGfx_34));
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        subActions_34->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 6:
        targetX_20 = (target_10)->world_x_38;
        targetY_24 = ((RGE_Static_Object*)((RGE_Action_Object*)target_10))->world_y_3c;
        targetZ_28 = (target_10)->world_z_40;
        actor_08->SetGraphic_52A380(((PTRINT)task_30->moveGfx_34));
        return;
    case 7:
        actor_08->SetGraphic_52A380(((PTRINT)task_30->procGfx_38));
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
class RGE_Action_Object;
#include "engine-late/C_vt62D238.hpp"   // folded: T542E00World
class T542E00Res { public: char pad_000[0x164]; float rate_164; float range_168; };
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "ui/C_vt621200.hpp"   // folded: T542E00Master
#include "app/C_vt61CE24.hpp"   // folded: T542E00Obj
MATCH_FUNC(0x542E00)
char TRIBE_Action_Heal::Update_542E00()
{
    if (targetId_18 != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18)) {
        SetTarget_402960(0);
        SetState_4015F0(3);
        return 0;
    }
    if (target2Id_1C != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && (((RGE_Action_Object*)target_10)->object_state_48 != 2 || target_10->hp_30 < 0.5f)) {
        SetTarget_402960(0);
        SetState_4015F0(3);
        return 0;
    }
    if (target_10 && !actor_08->owner_0c->IsSelf_4AAEE0(((RGE_Action_Object*)target_10)->owner_0c->player_id)) {
        SetState_4015F0(1);
        actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1fb, 0x25b, 0, 0);
        return 4;
    }
    switch (state_0c) {
    case 11:
        switch (subActions_34->Status_10()) {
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
        switch (subActions_34->Status_10()) {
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
        if (actor_08->Turn_48CC70(((RGE_Action_Object*)target_10), 0, 0))
            SetState_4015F0(7);
        break;
    case 7: {
        RGE_Action_Object* t = (RGE_Action_Object*)target_10;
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
            targetX_20 = target_10->world_x_38;
            targetY_24 = ((RGE_Action_Object*)target_10)->world_y_3c;
            targetZ_28 = target_10->world_z_40;
            actor_08->Turn_48CC70(((RGE_Action_Object*)target_10), 0, 0);
        }
        float amount = actor_08->owner_0c->world_8c->delta_sec_a8 * ((RGE_Master_Action_Object*)actor_08->master_08)->work_rate_104 * task_30->workValue1_1c;
        float m = ((T542E00Res*)actor_08->owner_0c->attrs)->rate_164;
        if (m > 0.0f)
            amount *= m;
        char r = target_10->Heal_94(amount);
        if (r == 1) {
            SetState_4015F0(3);
            break;
        }
        if (r == 2) {
            actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1fb, 0x25b, 0, 0);
            SetState_4015F0(2);
        }
        break;
    }
    case 1:
        return 1;
    case 13:
        actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x25b, 0, 0);
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}
#endif

// 0x543160 — vtable +0x34: follow target t (kept when already moving to it
// in state 4/6/7): aim at its position, then vtable +0x1C(1).
MATCH_FUNC(0x543160)
int TRIBE_Action_Heal::Work_543160(RGE_Action_Object* t, float x, float y, float z)
{
    if (t) {
        if (t == ((RGE_Action_Object*)target_10) && (state_0c == 4 || state_0c == 6 || state_0c == 7))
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

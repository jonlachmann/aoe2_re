// tribe_action_deposit.cpp: TU212 of the original link order (0x5461F0-0x546770), medium confidence; name: inferred: core vt:0x628A9C TRIBE_Action_Deposit.
// Classes: vt:0x628A9C; TRIBE action code 0x88 (136)
// Assembled by Scripts/tu_move.py from Source/sim/C_vt628A9C.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt628A9C.cpp
#include "C_vt628A9C.hpp"
#include "crt/crt_callees.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif

// Scalar deleting destructor wrappers.

class Td546350 {
public:
    void Other_546350();
};

// 0x5461F0 / 0x5462A0 — ctors (saved game / unit, type, target): base action
// 0x4095A0 / 0x409600, vptr 0x628A9C, code 0x88; tell the unit's sound
// object 0x2DB/0x277.
#ifndef MATCHED_NATIVE
class T5461F0Sound {
public:
    void SetOrder_412BE0(int id);
    void SetAction_412BF0(int id);
};
#include "sim/C_vt627094.hpp"   // folded: T57C830Path, T5461F0Unit, U401000
class T5461F0Action {
public:
    T5461F0Action(int file, int unit, int a3);
    T5461F0Action(int unit, int a2);
    ~T5461F0Action();
    virtual void V0();
    void Hook_409AD0(int target);
    short code_04;                // +0x04
    short pad_06;
    RGE_Static_Object* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    int type_30;                  // +0x30
};
class C_vt628A9C_5461F0 : public T5461F0Action {
public:
    C_vt628A9C_5461F0(int file, int unit);
};

#endif

#ifndef MATCHED_NATIVE
class C_vt628A9C_5462A0 : public T5461F0Action {
public:
    C_vt628A9C_5462A0(int unit, int type, int target);
};

// 0x546350 — dtor: stop the unit's work sound (unit slot +0x170), then the
// base action dtor 0x409630.
class C_vt628A9C_546350 : public T5461F0Action {
public:
    ~C_vt628A9C_546350();
};
#endif

// 0x5463D0 — vtable +0x5C: store the state; state 4 queues a 0x44 move-to-
// object action (ctor 0x407460) on the +0x34 list when the target is type 0x68,
// else state 0xD.
#ifndef MATCHED_NATIVE
class T5463D0Move {
public:
    T5463D0Move(RGE_Action_Object* unit, RGE_Action_Object* target, int a3, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
#endif

// 0x5464C0 — vtable +0x28 update: drop vanished/dead targets (+0x18/+0x1C ids,
// +0x10/+0x14), then state 4 waits out a negative +0x2C delay or follows the
// queued move (done -> 6, blocked -> retry in 0.5 s, failed -> 0xD); state 6
// spawns effect 0x11D on the target, plays the hit sound and sets the unit
// state from player +0x74 +0x1F4; 0xD stops the work sound (state 2, ret 3).
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
class T5464C0Fx {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40();
    virtual T5464C0Fx* Spawn_A4(int type, float x, float y, float z, int a5);   // +0xA4
    virtual void t00(); virtual void t01(); virtual void t02(); virtual void t03();
    virtual void t04(); virtual void t05(); virtual void t06(); virtual void t07();
    virtual void t08(); virtual void t09(); virtual void t10(); virtual void t11();
    virtual void t12(); virtual void t13();
    virtual void Attach_E0(void* t, int a2);                                  // +0xE0
};
class T5464C0Map { public: char pad_00[0x660]; RGE_Sound* snd_660; };
#include "engine-late/C_vt62D238.hpp"   // folded: T5464C0World
class T5464C0Res { public: char pad_00[0x1f4]; int f1f4; };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "sim/C_vt627094.hpp"   // folded: T5464C0Obj
#endif

// 0x546720 — vtable +0x30/+0x34: only type-0x68 targets: aim at t (code 4),
// otherwise code 0xD and 0.
#include "sim/TActionView.hpp"


#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5461F0)
C_vt628A9C_5461F0::C_vt628A9C_5461F0(int file, int unit)
    : T5461F0Action(file, unit, 1)
{
    code_04 = 0x88;
    if (unit_08->GetAI_52BDA0()) {
        ((T5461F0Sound*)unit_08->GetAI_52BDA0())->SetOrder_412BE0(0x2db);
        ((T5461F0Sound*)unit_08->GetAI_52BDA0())->SetAction_412BF0(0x277);
    }
}
#endif

MATCH_FUNC(0x546280)
TRIBE_Action_Deposit* TRIBE_Action_Deposit::D_546280(int flags)
{
    ((Td546350*)this)->Other_546350();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5462A0)
C_vt628A9C_5462A0::C_vt628A9C_5462A0(int unit, int type, int target)
    : T5461F0Action(unit, 1)
{
    code_04 = 0x88;
    type_30 = type;
    if (target) {
        Hook_409AD0(target);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
    }
    if (unit_08->GetAI_52BDA0()) {
        ((T5461F0Sound*)unit_08->GetAI_52BDA0())->SetOrder_412BE0(0x2db);
        ((T5461F0Sound*)unit_08->GetAI_52BDA0())->SetAction_412BF0(0x277);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x546350)
C_vt628A9C_546350::~C_vt628A9C_546350()
{
    if (unit_08->GetAI_52BDA0()) {
        RGE_Action_Object* u = (RGE_Action_Object*)unit_08;
        u->M_407BF0(u->id_04, u->id_04, 0x1fa, 0x277, 0, 0);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5463D0)
void TRIBE_Action_Deposit::SetState_5463D0(unsigned char s)
{
    subActions_34->Clear_4058C0();
    state_0c = s;
    if (s == 4) {
        if (target_10 && target_10->master_08->id_10 == 0x68) {
            T5463D0Move* a = new T5463D0Move(actor_08, ((RGE_Action_Object*)target_10), 0, Get_5477D0());
            if (!a) {
                SetState_4015F0(0xd);
                return;
            }
            a->SetByte_409E10(1);
            subActions_34->Prepend_405F00(a);
            return;
        }
        SetState_4015F0(0xd);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5464C0)
char TRIBE_Action_Deposit::Update_5464C0()
{
    if (targetId_18 != -1 && !((RGE_Static_Object*)actor_08)->owner_0c->world_8c->GetObject_5EA420(targetId_18))
        SetTarget_402960(0);
    if (target2Id_1C != -1 && !((RGE_Static_Object*)actor_08)->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && ((RGE_Action_Object*)target_10)->object_state_48 >= 7)
        SetTarget_402960(0);
    if (target2_14 && target2_14->object_state_48 >= 7)
        SetTarget2_409B50(0);
    switch (state_0c) {
    case 4:
        if (!target_10 || target_10->master_08->id_10 != 0x68) {
            SetState_4015F0(0xd);
            break;
        }
        if (timer_2C < 0.0) {
            timer_2C += ((RGE_Static_Object*)actor_08)->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = 0;
                SetState_4015F0(4);
            }
        } else {
            switch (subActions_34->Status_10()) {
            case 3:
            case 4:
                timer_2C = -0.5f;
                break;
            case 5:
                SetTarget_402960(0);
                SetState_4015F0(0xd);
                break;
            case 1:
            case 2:
                SetState_4015F0(6);
                break;
            }
        }
        break;
    case 6:
        if (target_10) {
            RGE_Static_Object* u = actor_08;
            T5464C0Fx* fx = (*((T5464C0Fx**)u->owner_0c->world_8c->players_4c))->Spawn_A4(0x11d, u->world_x_38, u->world_y_3c, u->world_z_40, 0);
            fx->Attach_E0(target_10, 0);
            int x, y;
            if (actor_08->SoundPos_52C240(&x, &y)) {
                RGE_Sound* s = ((T5464C0Map*)((RGE_Static_Object*)actor_08)->owner_0c->world_8c->sounds_3c)->snd_660;
                if (s)
                    s->Play_51FF10(1, x, y, -1, -1);
            }
            actor_08->SetType_408010((RGE_Master_Static_Object*)(((T5464C0Res*)((RGE_Static_Object*)actor_08)->owner_0c->masters_74)->f1f4));
        }
        break;
    case 1:
        return 1;
    case 13:
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x267, 0, 0);
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}
#endif

MATCH_FUNC(0x546720)
int TRIBE_Action_Deposit::Work_546720(RGE_Action_Object* t, float x, float y, float z)
{
    if (t && t->master_08->id_10 == 0x68) {
        if (t == ((RGE_Action_Object*)target_10))
            return 1;
        SetTarget_402960(t);
        SetState_4015F0(4);
        return 1;
    }
    SetState_4015F0(0xd);
    return 0;
}

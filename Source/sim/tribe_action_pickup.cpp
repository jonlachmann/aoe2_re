// tribe_action_pickup.cpp: TU214 of the original link order (0x547190-0x547830), medium confidence; name: inferred: core vt:0x628C60 TRIBE_Action_Pickup.
// Classes: vt:0x628C60; TRIBE action code 0x84 (132)
// Assembled by Scripts/tu_move.py from Source/sim/C_vt628A9C.cpp, Source/sim/C_vt628C60.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt628C60.cpp
// TRIBE_Action_Pickup — see C_vt628C60.hpp.
#include "C_vt628C60.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif

// 0x547190 / 0x547240 — ctors (saved game / unit, target, target object):
// base action 0x4095A0 / 0x409600, vptr 0x628C60, code 0x84; tell the unit's
// sound object 0x2DB/0x277.
#ifndef MATCHED_NATIVE
class T547190Sound {
public:
    void SetOrder_412BE0(int id);
    void SetAction_412BF0(int id);
};
class T547190Unit {
public:
    T547190Sound* Get_52BDA0();
};
class T547190Action {
public:
    T547190Action(T547190Unit* unit, int a2);
    T547190Action(int file, int unit, int a3);
    ~T547190Action();
    virtual void V0();
    void SetTarget_409AD0(int obj);
    short code_04;                // +0x04
    short pad_06;
    T547190Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    char pad_2c[4];
    int target_30;                // +0x30
};
class C_vt628C60_547190 : public T547190Action {
public:
    C_vt628C60_547190(int file, int unit);
};

#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td5472f0 {
public:
    void Other_5472f0();
};

#ifndef MATCHED_NATIVE

class C_vt628C60_547240 : public T547190Action {
public:
    C_vt628C60_547240(T547190Unit* unit, int target, int obj);
};

// 0x5472F0 — dtor: stop the unit's work sound (unit slot +0x170), then the
// base action dtor 0x409630.
class C_vt628C60_5472F0 : public T547190Action {
public:
    ~C_vt628C60_5472F0();
};
#endif

// 0x547380 — vtable +0x5C: store the state; state 4 queues a 0x44 move-to-
// object action (ctor 0x407460) on the +0x34 list when the target is class 0x2A,
// else state 0xD.
#ifndef MATCHED_NATIVE
class T547380Move {
public:
    T547380Move(RGE_Action_Object* unit, RGE_Action_Object* target, int a3, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
#endif

// 0x547470 — vtable update: drop vanished/dead (state >= 7) targets; 4 waits
// on the +0x34 move to a class-0x2A target (retry after 0.5 s); 6 removes the
// target (slot +0x70), notifies 0x8C and turns the unit into the matching
// type for target ids 0x11D..0x12A; 13 plays 0x1F9/0x267 and returns 3.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"   // folded: T547470World
class T547470Player {
public:
    char pad_00[0x74];
    int* types_74;                // +0x74
    char pad_78[0x8c - 0x78];
    RGE_Game_World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
#include "ui/C_vt621200.hpp"   // folded: T547470Master
struct T547470Unit {
public:
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a04(); virtual void a05(); virtual void a06(); virtual void a07();
    virtual void a08(); virtual void a09(); virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void a20(); virtual void a21(); virtual void a22();
    virtual void SetType_5C(int t);                           // +0x5C
    virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27();
    virtual void Die_70();                                    // +0x70
    virtual void b29(); virtual void b30(); virtual void b31(); virtual void b32();
    virtual void b33(); virtual void b34(); virtual void b35(); virtual void b36();
    virtual void b37(); virtual void b38(); virtual void b39(); virtual void b40();
    virtual void b41(); virtual void b42(); virtual void b43(); virtual void b44();
    virtual void b45(); virtual void b46(); virtual void b47(); virtual void b48();
    virtual void b49(); virtual void b50(); virtual void b51(); virtual void b52();
    virtual void b53(); virtual void b54(); virtual void b55(); virtual void b56();
    virtual void b57(); virtual void b58(); virtual void b59(); virtual void b60();
    virtual void b61(); virtual void b62(); virtual void b63(); virtual void b64();
    virtual void b65(); virtual void b66(); virtual void b67(); virtual void b68();
    virtual void b69(); virtual void b70(); virtual void b71(); virtual void b72();
    virtual void b73(); virtual void b74(); virtual void b75(); virtual void b76();
    virtual void b77(); virtual void b78(); virtual void b79(); virtual void b80();
    virtual void b81(); virtual void b82(); virtual void b83(); virtual void b84();
    virtual void b85(); virtual void b86(); virtual void b87(); virtual void b88();
    virtual void b89(); virtual void b90(); virtual void b91();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    int id_04;                    // +0x04
    RGE_Master_Static_Object* master_08;     // +0x08
    T547470Player* owner_0c;      // +0x0C
    char pad_10[0x48 - 0x10];
    unsigned char state_48;       // +0x48
};
#endif

// 0x5477E0 — vtable +0x30/+0x34: only class-0x2A targets: aim at t (code 4,
// kept when already the target), otherwise code 0xD.
#include "sim/TActionView.hpp"

// ---- from Source/sim/C_vt628A9C.cpp
#include "C_vt628A9C.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif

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
class T5461F0Unit {
public:
    T5461F0Sound* Get_52BDA0();
};
class T5461F0Action {
public:
    T5461F0Action(int file, int unit, int a3);
    T5461F0Action(int unit, int a2);
    ~T5461F0Action();
    virtual void V0();
    void Hook_409AD0(int target);
    short code_04;                // +0x04
    short pad_06;
    T5461F0Unit* unit_08;         // +0x08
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
#ifndef MATCHED_NATIVE
C_vt628A9C_546350::~C_vt628A9C_546350();   // moved to Source/sim/tribe_action_deposit.cpp
#endif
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
MATCH_FUNC(0x547190)
C_vt628C60_547190::C_vt628C60_547190(int file, int unit)
    : T547190Action(file, unit, 1)
{
    code_04 = 0x84;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2db);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x277);
    }
}
#endif

MATCH_FUNC(0x547220)
TRIBE_Action_Pickup* TRIBE_Action_Pickup::D_547220(int flags)
{
    ((Td5472f0*)this)->Other_5472f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x547240)
C_vt628C60_547240::C_vt628C60_547240(T547190Unit* unit, int target, int obj)
    : T547190Action(unit, 1)
{
    code_04 = 0x84;
    target_30 = target;
    if (obj) {
        SetTarget_409AD0(obj);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
    }
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2db);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x277);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5472F0)
C_vt628C60_5472F0::~C_vt628C60_5472F0()
{
    if (unit_08->Get_52BDA0()) {
        RGE_Action_Object* u = (RGE_Action_Object*)unit_08;
        u->M_407BF0(u->id_04, u->id_04, 0x1fa, 0x277, 0, 0);
    }
}
#endif

MATCH_FUNC(0x547370)
void TRIBE_Action_Deposit::Activate_547370(int unused)
{
    (void)unused;
    SetState_4015F0(4);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x547380)
void TRIBE_Action_Pickup::SetState_547380(unsigned char s)
{
    subActions_34->Clear_4058C0();
    state_0c = s;
    if (s == 4) {
        if (target_10 && target_10->master_08->cls_16 == 0x2a) {
            T547380Move* a = new T547380Move(actor_08, ((RGE_Action_Object*)target_10), 0, Get_5477D0());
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
MATCH_FUNC(0x547470)
unsigned char TRIBE_Action_Pickup::Update_547470()
{
    if (targetId_18 != -1) {
        T547470Unit* o = ((T547470Unit*)actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18));
        if (!o)
            SetTarget_402960((RGE_Action_Object*)o);
    }
    if (target2Id_1C != -1) {
        T547470Unit* o = ((T547470Unit*)actor_08->owner_0c->world_8c->GetObject_5EA420(target2Id_1C));
        if (!o)
            SetTarget2_409B50((RGE_Action_Object*)o);
    }
    if (target_10 && ((T547470Unit*)target_10)->state_48 >= 7)
        SetTarget_402960(0);
    if (target2_14 && ((T547470Unit*)target2_14)->state_48 >= 7)
        SetTarget2_409B50(0);
    switch (state_0c) {
    case 4:
        if (!target_10 || target_10->master_08->cls_16 != 0x2a)
        {
            SetState_4015F0(0xd);
            return 0;
        }
        if (timer_2C < 0.0) {
            timer_2C += actor_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = 0;
                SetState_4015F0(4);
            }
            return 0;
        }
        switch (subActions_34->Status_10()) {
        case 3:
        case 4:
            timer_2C = -0.5f;
            return 0;
        case 5:
            SetTarget_402960(0);
            SetState_4015F0(0xd);
            return 0;
        case 1:
        case 2:
            SetState_4015F0(6);
            return 0;
        }
        break;
    case 6: {
        T547470Unit* t = (T547470Unit*)target_10;
        if (!t)
            break;
        int id = t->master_08->id_10;
        t->Die_70();
        SetTarget_402960(0);
        g_game_6645c4->Notify_40(0x8c, actor_08->owner_0c->player_id, actor_08->id_04, 0, 0);
        switch (id) {
        case 0x11d: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x11e]); return 1;
        case 0x11f: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x12c]); return 1;
        case 0x120: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x12d]); return 1;
        case 0x121: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x12e]); return 1;
        case 0x122: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x12f]); return 1;
        case 0x124: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x130]); return 1;
        case 0x126: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x131]); return 1;
        case 0x127: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x132]); return 1;
        case 0x128: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x133]); return 1;
        case 0x129: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x134]); return 1;
        case 0x12a: ((T547470Unit*)actor_08)->SetType_5C(((T547470Unit*)actor_08)->owner_0c->types_74[0x135]); return 1;
        }
        break;
    }
    case 13:
        actor_08->M_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x267, 0, 0);
        SetState_4015F0(2);
        return 3;
    case 1:
        return 1;
    }
    return 0;
}
#endif

MATCH_FUNC(0x5477D0)
int TRIBE_Action_Pickup::Get_5477D0()
{
    return *(int*)((char*)task_30 + 0x34);
}

MATCH_FUNC(0x5477E0)
int TRIBE_Action_Pickup::Work_5477E0(RGE_Action_Object* t, float x, float y, float z)
{
    if (t && t->master_08->cls_16 == 0x2a) {
        if (t != ((RGE_Action_Object*)target_10)) {
            SetTarget_402960(t);
            SetState_4015F0(4);
            return 1;
        }
    } else
        SetState_4015F0(0xd);
    return 1;
}

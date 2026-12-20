// C_vt628C60 — see C_vt628C60.hpp.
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

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td5472f0 {
public:
    void Other_5472f0();
};
MATCH_FUNC(0x547220)
C_vt628C60* C_vt628C60::D_547220(int flags)
{
    ((Td5472f0*)this)->Other_5472f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE

class C_vt628C60_547240 : public T547190Action {
public:
    C_vt628C60_547240(T547190Unit* unit, int target, int obj);
};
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

// 0x5472F0 — dtor: stop the unit's work sound (unit slot +0x170), then the
// base action dtor 0x409630.
class C_vt628C60_5472F0 : public T547190Action {
public:
    ~C_vt628C60_5472F0();
};
MATCH_FUNC(0x5472F0)
C_vt628C60_5472F0::~C_vt628C60_5472F0()
{
    if (unit_08->Get_52BDA0()) {
        C_vt61CE24* u = (C_vt61CE24*)unit_08;
        u->M_407BF0(u->id_04, u->id_04, 0x1fa, 0x277, 0, 0);
    }
}
#endif

// 0x547380 — vtable +0x5C: store the state; state 4 queues a 0x44 move-to-
// object action (ctor 0x407460) on the +0x34 list when the target is class 0x2A,
// else state 0xD.
#ifndef MATCHED_NATIVE
class T547380Move {
public:
    T547380Move(C_vt61CE24* unit, C_vt61CE24* target, int a3, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x547380)
void C_vt628C60::SetState_547380(unsigned char s)
{
    ((TActList*)subActions_34)->Clear_4058C0();
    state_0c = s;
    if (s == 4) {
        if (target_10 && ((TActMaster*)((C_vt61CE24*)target_10)->master_08)->class_16 == 0x2a) {
            T547380Move* a = new T547380Move(actor_08, ((C_vt61CE24*)target_10), 0, Get_5477D0());
            if (!a) {
                SetState_4015F0(0xd);
                return;
            }
            a->SetByte_409E10(1);
            ((TActList*)subActions_34)->Prepend_405F00(a);
            return;
        }
        SetState_4015F0(0xd);
    }
}
#endif

// 0x547470 — vtable update: drop vanished/dead (state >= 7) targets; 4 waits
// on the +0x34 move to a class-0x2A target (retry after 0.5 s); 6 removes the
// target (slot +0x70), notifies 0x8C and turns the unit into the matching
// type for target ids 0x11D..0x12A; 13 plays 0x1F9/0x267 and returns 3.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class T547470Player {
public:
    char pad_00[0x74];
    int* types_74;                // +0x74
    char pad_78[0x8c - 0x78];
    C_vt62D238* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
class T547470Master {
public:
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[4];
    short class_16;               // +0x16
};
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
    T547470Master* master_08;     // +0x08
    T547470Player* owner_0c;      // +0x0C
    char pad_10[0x48 - 0x10];
    unsigned char state_48;       // +0x48
};
MATCH_FUNC(0x547470)
unsigned char C_vt628C60::Update_547470()
{
    if (targetId_18 != -1) {
        T547470Unit* o = ((T547470Unit*)((T547470Unit*)actor_08)->owner_0c->world_8c->GetObject_5EA420(targetId_18));
        if (!o)
            SetTarget_402960((C_vt61CE24*)o);
    }
    if (target2Id_1C != -1) {
        T547470Unit* o = ((T547470Unit*)((T547470Unit*)actor_08)->owner_0c->world_8c->GetObject_5EA420(target2Id_1C));
        if (!o)
            SetTarget2_409B50((C_vt61CE24*)o);
    }
    if (target_10 && ((T547470Unit*)target_10)->state_48 >= 7)
        SetTarget_402960(0);
    if (target2_14 && ((T547470Unit*)target2_14)->state_48 >= 7)
        SetTarget2_409B50(0);
    switch (state_0c) {
    case 4:
        if (!target_10 || ((T547470Unit*)target_10)->master_08->class_16 != 0x2a)
        {
            SetState_4015F0(0xd);
            return 0;
        }
        if (timer_2C < 0.0) {
            timer_2C += ((T547470Unit*)actor_08)->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = 0;
                SetState_4015F0(4);
            }
            return 0;
        }
        switch (((TActList*)subActions_34)->Status_10()) {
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
        g_6645c4->Notify_40(0x8c, ((T547470Unit*)actor_08)->owner_0c->id_9c, ((T547470Unit*)actor_08)->id_04, 0, 0);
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
        ((T547470Unit*)actor_08)->Sound_170(((T547470Unit*)actor_08)->id_04, ((T547470Unit*)actor_08)->id_04, 0x1f9, 0x267, 0, 0);
        SetState_4015F0(2);
        return 3;
    case 1:
        return 1;
    }
    return 0;
}
#endif

MATCH_FUNC(0x5477D0)
int C_vt628C60::Get_5477D0()
{
    return *(int*)((char*)task_30 + 0x34);
}

// 0x5477E0 — vtable +0x30/+0x34: only class-0x2A targets: aim at t (code 4,
// kept when already the target), otherwise code 0xD.
#include "sim/TActionView.hpp"
MATCH_FUNC(0x5477E0)
int C_vt628C60::Work_5477E0(C_vt61CE24* t, float x, float y, float z)
{
    if (t && ((TActMaster*)t->master_08)->class_16 == 0x2a) {
        if (t != ((C_vt61CE24*)target_10)) {
            SetTarget_402960(t);
            SetState_4015F0(4);
            return 1;
        }
    } else
        SetState_4015F0(0xd);
    return 1;
}

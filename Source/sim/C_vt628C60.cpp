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
    void M_412BE0(int id);
    void M_412BF0(int id);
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
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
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
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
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
        u->M_407BF0(u->field_04, u->field_04, 0x1fa, 0x277, 0, 0);
    }
}
#endif

// 0x547380 — vtable +0x5C: store the state; state 4 queues a 0x44 move-to-
// object action (ctor 0x407460) on the +0x34 list when the target is class 0x2A,
// else state 0xD.
#ifndef MATCHED_NATIVE
class T547380List { public: void Clear_4058C0(); void M_405F00(void* a); };
class T547380Master { public: char pad_00[0x10]; short id_10; char pad_12[4]; short class_16; };
class T547380Obj { public: char pad_00[8]; T547380Master* master_08; };
class T547380Move {
public:
    T547380Move(T547380Obj* unit, T547380Obj* target, int a3, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x547380)
void C_vt628C60::SetState_547380(unsigned char s)
{
    actions_34->Clear_4058C0();
    state_0c = s;
    if (s == 4) {
        if (target_10 && target_10->master_08->class_16 == 0x2a) {
            T547380Move* a = new T547380Move(unit_08, target_10, 0, Get_5477D0());
            if (!a) {
                SetState_5C(0xd);
                return;
            }
            a->SetByte_409E10(1);
            actions_34->M_405F00(a);
            return;
        }
        SetState_5C(0xd);
    }
}
#endif

// 0x547470 — vtable update: drop vanished/dead (state >= 7) targets; 4 waits
// on the +0x34 move to a class-0x2A target (retry after 0.5 s); 6 removes the
// target (slot +0x70), notifies 0x8C and turns the unit into the matching
// type for target ids 0x11D..0x12A; 13 plays 0x1F9/0x267 and returns 3.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
class T547470List {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual unsigned char State_10();
};
class T547470World {
public:
    char pad_00[0xa8];
    float dt_a8;                  // +0xA8
    struct T547470Unit* GetObject_5EA420(int id);
};
class T547470Player {
public:
    char pad_00[0x74];
    int* types_74;                // +0x74
    char pad_78[0x8c - 0x78];
    T547470World* world_8c;       // +0x8C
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
class C_vt628C60_547470 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void SetTarget_54(T547470Unit* t);                // +0x54
    virtual void SetTarget2_58(T547470Unit* t);               // +0x58
    virtual void SetState_5C(unsigned char s);                // +0x5C
    short code_04;
    short pad_06;
    T547470Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T547470Unit* target_10;       // +0x10
    T547470Unit* target2_14;      // +0x14
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    char pad_20[0x2c - 0x20];
    float timer_2c;               // +0x2C
    char pad_30[4];
    T547470List* actions_34;      // +0x34
    unsigned char Update_547470();
};
MATCH_FUNC(0x547470)
unsigned char C_vt628C60_547470::Update_547470()
{
    if (target_id_18 != -1) {
        T547470Unit* o = unit_08->owner_0c->world_8c->GetObject_5EA420(target_id_18);
        if (!o)
            SetTarget_54(o);
    }
    if (target2_id_1c != -1) {
        T547470Unit* o = unit_08->owner_0c->world_8c->GetObject_5EA420(target2_id_1c);
        if (!o)
            SetTarget2_58(o);
    }
    if (target_10 && target_10->state_48 >= 7)
        SetTarget_54(0);
    if (target2_14 && target2_14->state_48 >= 7)
        SetTarget2_58(0);
    switch (state_0c) {
    case 4:
        if (!target_10 || target_10->master_08->class_16 != 0x2a)
        {
            SetState_5C(0xd);
            return 0;
        }
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->dt_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                SetState_5C(4);
            }
            return 0;
        }
        switch (actions_34->State_10()) {
        case 3:
        case 4:
            timer_2c = -0.5f;
            return 0;
        case 5:
            SetTarget_54(0);
            SetState_5C(0xd);
            return 0;
        case 1:
        case 2:
            SetState_5C(6);
            return 0;
        }
        break;
    case 6: {
        T547470Unit* t = target_10;
        if (!t)
            break;
        int id = t->master_08->id_10;
        t->Die_70();
        SetTarget_54(0);
        g_6645c4->Notify_40(0x8c, unit_08->owner_0c->id_9c, unit_08->id_04, 0, 0);
        switch (id) {
        case 0x11d: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x11e]); return 1;
        case 0x11f: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x12c]); return 1;
        case 0x120: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x12d]); return 1;
        case 0x121: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x12e]); return 1;
        case 0x122: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x12f]); return 1;
        case 0x124: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x130]); return 1;
        case 0x126: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x131]); return 1;
        case 0x127: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x132]); return 1;
        case 0x128: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x133]); return 1;
        case 0x129: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x134]); return 1;
        case 0x12a: unit_08->SetType_5C(unit_08->owner_0c->types_74[0x135]); return 1;
        }
        break;
    }
    case 13:
        unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x267, 0, 0);
        SetState_5C(2);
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
    return *(int*)((char*)field_30 + 0x34);
}

// 0x5477E0 — vtable +0x30/+0x34: only class-0x2A targets: aim at t (code 4,
// kept when already the target), otherwise code 0xD.
#include "sim/TActionView.hpp"
class C_vt628C60_5477E0 : public TActView {
public:
    int M_5477E0(TActUnit* t, float x, float y, float z);
};
MATCH_FUNC(0x5477E0)
int C_vt628C60_5477E0::M_5477E0(TActUnit* t, float x, float y, float z)
{
    if (t && t->master_08->class_16 == 0x2a) {
        if (t != target_10) {
            SetTarget_54(t);
            SetCode_5C(4);
            return 1;
        }
    } else
        SetCode_5C(0xd);
    return 1;
}

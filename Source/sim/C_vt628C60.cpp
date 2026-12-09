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
class Sd547220 {
public:
    Sd547220* D_547220(int flags);
};
MATCH_FUNC(0x547220)
Sd547220* Sd547220::D_547220(int flags)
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
class C_vt628C60_547380 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void SetState_5C(unsigned char s);                  // +0x5C
    short code_04;                // +0x04
    short pad_06;
    T547380Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T547380Obj* target_10;        // +0x10
    char pad_14[0x34 - 0x14];
    T547380List* actions_34;      // +0x34
    int Get_5477D0();
    void SetState_547380(unsigned char s);
};
MATCH_FUNC(0x547380)
void C_vt628C60_547380::SetState_547380(unsigned char s)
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

class S5477D0 {
public:
    char pad_00[0x30];
    int* field_30;
    int Get_5477D0();
};
MATCH_FUNC(0x5477D0)
int S5477D0::Get_5477D0()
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

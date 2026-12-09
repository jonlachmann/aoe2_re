#include "C_vt628A9C.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td546350 {
public:
    void Other_546350();
};
class Sd546280 {
public:
    Sd546280* D_546280(int flags);
};

// 0x5461F0 / 0x5462A0 — ctors (saved game / unit, type, target): base action
// 0x4095A0 / 0x409600, vptr 0x628A9C, code 0x88; tell the unit's sound
// object 0x2DB/0x277.
#ifndef MATCHED_NATIVE
class T5461F0Sound {
public:
    void M_412BE0(int id);
    void M_412BF0(int id);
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
MATCH_FUNC(0x5461F0)
C_vt628A9C_5461F0::C_vt628A9C_5461F0(int file, int unit)
    : T5461F0Action(file, unit, 1)
{
    code_04 = 0x88;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
    }
}

#endif

MATCH_FUNC(0x546280)
Sd546280* Sd546280::D_546280(int flags)
{
    ((Td546350*)this)->Other_546350();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
class C_vt628A9C_5462A0 : public T5461F0Action {
public:
    C_vt628A9C_5462A0(int unit, int type, int target);
};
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
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
    }
}

// 0x546350 — dtor: stop the unit's work sound (unit slot +0x170), then the
// base action dtor 0x409630.
class C_vt628A9C_546350 : public T5461F0Action {
public:
    ~C_vt628A9C_546350();
};
MATCH_FUNC(0x546350)
C_vt628A9C_546350::~C_vt628A9C_546350()
{
    if (unit_08->Get_52BDA0()) {
        C_vt61CE24* u = (C_vt61CE24*)unit_08;
        u->M_407BF0(u->field_04, u->field_04, 0x1fa, 0x277, 0, 0);
    }
}
#endif

// 0x5463D0 — vtable +0x5C: store the state; state 4 queues a 0x44 move-to-
// object action (ctor 0x407460) on the +0x34 list when the target is type 0x68,
// else state 0xD.
#ifndef MATCHED_NATIVE
class T5463D0List { public: void Clear_4058C0(); void M_405F00(void* a); };
class T5463D0Master { public: char pad_00[0x10]; short id_10; char pad_12[4]; short class_16; };
class T5463D0Obj { public: char pad_00[8]; T5463D0Master* master_08; };
class T5463D0Move {
public:
    T5463D0Move(T5463D0Obj* unit, T5463D0Obj* target, int a3, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class C_vt628A9C_5463D0 {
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
    T5463D0Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T5463D0Obj* target_10;        // +0x10
    char pad_14[0x34 - 0x14];
    T5463D0List* actions_34;      // +0x34
    int Get_5477D0();
    void SetState_5463D0(unsigned char s);
};
MATCH_FUNC(0x5463D0)
void C_vt628A9C_5463D0::SetState_5463D0(unsigned char s)
{
    actions_34->Clear_4058C0();
    state_0c = s;
    if (s == 4) {
        if (target_10 && target_10->master_08->id_10 == 0x68) {
            T5463D0Move* a = new T5463D0Move(unit_08, target_10, 0, Get_5477D0());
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

// 0x546720 — vtable +0x30/+0x34: only type-0x68 targets: aim at t (code 4),
// otherwise code 0xD and 0.
#include "sim/TActionView.hpp"
class C_vt628A9C_546720 : public TActView {
public:
    int M_546720(TActUnit* t, float x, float y, float z);
};
MATCH_FUNC(0x546720)
int C_vt628A9C_546720::M_546720(TActUnit* t, float x, float y, float z)
{
    if (t && t->master_08->id_10 == 0x68) {
        if (t == target_10)
            return 1;
        SetTarget_54(t);
        SetCode_5C(4);
        return 1;
    }
    SetCode_5C(0xd);
    return 0;
}

MATCH_FUNC(0x547370)
void C_vt628A9C::M_547370(int unused)
{
    (void)unused;
    Vat_5C(4);
}

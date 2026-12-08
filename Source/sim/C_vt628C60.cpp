// C_vt628C60 — see C_vt628C60.hpp.
#include "C_vt628C60.hpp"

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

// C_vt628E24 — see C_vt628E24.hpp.
#include "C_vt628E24.hpp"

// 0x548120 / 0x548220 — ctors (saved game / unit, target): base action
// 0x4095A0 / 0x409600, vptr 0x628E24, code 0x7C; tell the unit's sound
// object 0x2DB/0x277. Saves before 10.27 lack the +0x2C progress.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T548120Sound {
public:
    void M_412BE0(int id);
    void M_412BF0(int id);
};
class T548120Unit {
public:
    T548120Sound* Get_52BDA0();
};
class T548120Action {
public:
    T548120Action(T548120Unit* unit, int a2);
    T548120Action(int file, int unit, int a3);
    ~T548120Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T548120Unit* unit_08;         // +0x08
    char pad_0c[0x2c - 0x0c];
    float progress_2c;            // +0x2C
    char pad_30[0x40 - 0x30];
    int target_40;                // +0x40
    unsigned char b44;            // +0x44
};
class C_vt628E24_548120 : public T548120Action {
public:
    C_vt628E24_548120(int file, int unit);
};
MATCH_FUNC(0x548120)
C_vt628E24_548120::C_vt628E24_548120(int file, int unit)
    : T548120Action(file, unit, 1)
{
    code_04 = 0x7c;
    sub_4BE980(file, &target_40, 4);
    sub_4BE980(file, &b44, 1);
    if (g_6611fc >= 10.27f)
        sub_4BE980(file, &progress_2c, 4);
    else
        progress_2c = 0.0f;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
    }
}

#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td5482b0 {
public:
    void Other_5482b0();
};
class Sd548200 {
public:
    Sd548200* D_548200(int flags);
};
MATCH_FUNC(0x548200)
Sd548200* Sd548200::D_548200(int flags)
{
    ((Td5482b0*)this)->Other_5482b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE

class C_vt628E24_548220 : public T548120Action {
public:
    C_vt628E24_548220(T548120Unit* unit, int target);
};
MATCH_FUNC(0x548220)
C_vt628E24_548220::C_vt628E24_548220(T548120Unit* unit, int target)
    : T548120Action(unit, 1)
{
    target_40 = target;
    code_04 = 0x7c;
    b44 = 0;
    progress_2c = 0.0f;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
    }
}
#endif

// 0x548550 — progress in percent (100 when state 1).
MATCH_FUNC(0x548550)
void C_vt628E24::Percent_548550(short* pct)
{
    if (state_0c == 1) {
        *pct = 100;
        return;
    }
    *pct = (short)(progress_2c * 100.0f / unit_08->master_08->time_17e);
}

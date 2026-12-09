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

// 0x548400 — vtable +0x14 save: base 0x4098D0, then +0x40 / +0x44 (1) / +0x2C.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
#define V548440_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
class K548440 {                   // +0x1C8 attachments
public:
    V548440_10(a) V548440_10(b)
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7();
    virtual void Kill_70();                                   // +0x70
};
struct M548440 { char pad_00[0x1bc]; int gfx_1bc; };
class U548440 {
public:
    V548440_10(a)
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5();
    virtual void SetGraphic_40(int g);                        // +0x40
    int id_04;                    // +0x04
    M548440* master_08;           // +0x08
    char pad_0c[0x1c8 - 0x0c];
    K548440* att_1c8[4];          // +0x1C8
};
class C_vt628E24_548400 : public TActView {
public:
    int f40;                      // +0x40
    unsigned char f44;            // +0x44
    void Save_548400(int file);
    void SetCode_548440(unsigned char c);
};
MATCH_FUNC(0x548400)
void C_vt628E24_548400::Save_548400(int file)
{
    ((Ta4098D0*)this)->Other_4098D0(file);
    sub_4BEBD0(file, &f40, 4);
    sub_4BEBD0(file, &f44, 1);
    sub_4BEBD0(file, (char*)this + 0x2c, 4);
}

// 0x548440 — vtable +0x5C: set the code; code 6 flags +0x44, switches the
// unit to its type's +0x1BC graphic and kills the four +0x1C8 attachments.
MATCH_FUNC(0x548440)
void C_vt628E24_548400::SetCode_548440(unsigned char c)
{
    state_0c = c;
    if (c == 6) {
        f44 = 1;
        U548440* u = (U548440*)unit_08;
        u->SetGraphic_40(u->master_08->gfx_1bc);
        *(int*)((char*)this + 0x2c) = 0;
        for (int i = 0; i < 4; i++) {
            K548440* k = ((U548440*)unit_08)->att_1c8[i];
            if (k)
                k->Kill_70();
        }
    }
}

// 0x548490 — vtable +0x28 update: state 6 accumulates progress (instant
// with the cheat flag) and, once the type's time is reached, stops (state 1)
// and turns the unit into the type's +0x1FA successor.
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
MATCH_FUNC(0x548490)
char C_vt628E24::Update_548490()
{
    switch (state_0c) {
    case 6: {
        float rate;
        if (g_6645c4->field_9DC)
            rate = 1000.0f;
        else
            rate = unit_08->owner_0c->world_8c->dt_a8 * unit_08->master_08->rate_104;
        progress_2c += rate;
        if (progress_2c >= unit_08->master_08->time_17e) {
            SetState_5C(1);
            T628E24Unit* u = unit_08;
            short id = u->master_08->next_1fa;
            if (id != -1) {
                void* t = u->owner_0c->types_74[id];
                if (t) {
                    b44 = 2;
                    u->Morph_5C(t);
                }
            }
            return 1;
        }
        break;
    }
    case 1:
    case 13:
        return 1;
    }
    return 0;
}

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

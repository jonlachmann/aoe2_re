// C_vt628B7C — see C_vt628B7C.hpp.
#include "C_vt628B7C.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x546850 — ctor (unit, type, a3, prepaid): base action 0x409600(unit, 1),
// vptr 0x628B7C, code 0x66; tells the unit's sound object 0x2CF/0x26B.
#ifndef MATCHED_NATIVE
class T546850Sound {
public:
    void M_412BE0(int id);
    void M_412BF0(int id);
};
class T546850Unit {
public:
    T546850Sound* Get_52BDA0();
};
class T546850Action {
public:
    T546850Action(T546850Unit* unit, int a2);
    T546850Action(int file, int unit, int a3);
    ~T546850Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T546850Unit* unit_08;         // +0x08
    char pad_0c[0x3c - 0x0c];
    unsigned char paid_3c;        // +0x3C
    char pad_3d[3];
    short type_40;                // +0x40
    short pad_42;
    int progress_44;              // +0x44
    int f48;                      // +0x48
    int f4c;                      // +0x4C
};
class C_vt628B7C_546850 : public T546850Action {
public:
    C_vt628B7C_546850(T546850Unit* unit, short type, int a3, char prepaid);
};
// 0x546770 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x628B7C, code 0x66; reads type/progress/+0x48, then the sound ids.
int __cdecl sub_4BE980(int file, void* buf, int len);
class C_vt628B7C_546770 : public T546850Action {
public:
    C_vt628B7C_546770(int file, int unit);
};
MATCH_FUNC(0x546770)
C_vt628B7C_546770::C_vt628B7C_546770(int file, int unit)
    : T546850Action(file, unit, 1)
{
    f4c = 0;
    code_04 = 0x66;
    sub_4BE980(file, &type_40, 2);
    sub_4BE980(file, &progress_44, 4);
    sub_4BE980(file, &f48, 4);
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2cf);
        unit_08->Get_52BDA0()->M_412BF0(0x26b);
    }
}

#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td546900 {
public:
    void Other_546900();
};
class Sd546830 {
public:
    Sd546830* D_546830(int flags);
};
MATCH_FUNC(0x546830)
Sd546830* Sd546830::D_546830(int flags)
{
    ((Td546900*)this)->Other_546900();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE

MATCH_FUNC(0x546850)
C_vt628B7C_546850::C_vt628B7C_546850(T546850Unit* unit, short type, int a3, char prepaid)
    : T546850Action(unit, 1)
{
    f48 = a3;
    f4c = 0;
    code_04 = 0x66;
    type_40 = type;
    progress_44 = 0;
    if (prepaid == 0)
        paid_3c = 1;
    else
        paid_3c = 0;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2cf);
        unit_08->Get_52BDA0()->M_412BF0(0x26b);
    }
}
#endif

// 0x546900 — dtor: an unfinished make (state 6/10) in a running game gives
// back the type's count and attribute 0x51 (and its reservation when it
// was not prepaid); stop the work sound; base action dtor 0x409630.
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
class C_vt628B7C_546900 : public T546850Action {
public:
    ~C_vt628B7C_546900();
};
MATCH_FUNC(0x546900)
C_vt628B7C_546900::~C_vt628B7C_546900()
{
    C_vt628B7C* self = (C_vt628B7C*)this;
    if (self->state_0c == 6 || self->state_0c == 10) {
        C_vt62D238* w = g_6645c4->field_41c;
        if (!w->game_state_29) {
        self->unit_08->owner_0c->Count_4AEA70(self->type_40, -1);
        self->unit_08->owner_0c->AddAttr_78(0x51, -self->unit_08->owner_0c->Attr_5A5AD0(self->type_40, 0));
        if (!self->paid_3c)
            self->unit_08->owner_0c->Release_59FA00(self->type_40);
        }
    }
    if (self->unit_08->Get_52BDA0())
        self->unit_08->M_170(self->unit_08->id_04, self->unit_08->id_04, 0x1fa, 0x26b, 0, 0);
}
#endif

// 0x5469F0 — vtable +0x14 save: base 0x4098D0, then +0x40 (2) / +0x44 / +0x48.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
class C_vt628B7C_5469F0 : public TActView {
public:
    short f40;                    // +0x40
    short pad_42;
    int f44;                      // +0x44
    int f48;                      // +0x48
    void Save_5469F0(int file);
};
MATCH_FUNC(0x5469F0)
void C_vt628B7C_5469F0::Save_5469F0(int file)
{
    ((Ta4098D0*)this)->Other_4098D0(file);
    sub_4BEBD0(file, &f40, 2);
    sub_4BEBD0(file, &f44, 4);
    sub_4BEBD0(file, &f48, 4);
}

// 0x546A30 — slot 7 (sub-action finished): start making the type when it
// exists and is affordable (state 6), else refund and stop (state 1).
MATCH_FUNC(0x546A30)
void C_vt628B7C::Done_546A30(unsigned char ok)
{
    if (!ok)
        return;
    short id = type_40;
    if (id < 0) {
        unit_08->owner_0c->Refund_16C(0, id, unit_08->id_04, f48);
        return;
    }
    if (unit_08->owner_0c->types_74[id] == 0) {
        unit_08->owner_0c->Refund_16C(0, id, unit_08->id_04, f48);
        return;
    }
    if (paid_3c == 1 || unit_08->owner_0c->CanMake_59F980(id, 1.0f, 1)) {
        unit_08->owner_0c->Count_4AEA70(type_40, 1);
        unit_08->owner_0c->AddAttr_78(0x51, unit_08->owner_0c->Attr_5A5AD0(type_40, 0));
        Vat_5C(6);
        return;
    }
    unit_08->owner_0c->Refund_16C(0, type_40, unit_08->id_04, f48);
    unit_08->M_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x26b, 0, 0);
    Vat_5C(1);
}

// 0x546B40 — slot 23 (set state): state 6 drops back to 1 when the unit is
// gone or no longer the type's maker; state 10 arms a 5 s timer.
MATCH_FUNC(0x546B40)
void C_vt628B7C::SetState_546B40(unsigned char s)
{
    state_0c = s;
    switch (s) {
    case 10:
        timer_2c = 5.0f;
        return;
    case 6: {
        T628B7CUnit* u = unit_08;
        T628B7CType* t = u->owner_0c->types_74[type_40];
        if (t == 0 || u->state_48 != 2 || t->w180 != u->master_08->id_10)
            Vat_5C(1);
        break;
    }
    }
}

// 0x546BA0 — slot 10 (update): accumulate progress (difficulty-scaled for
// computer players, instant with the cheat flag) and finish when done.
MATCH_FUNC(0x546BA0)
char C_vt628B7C::Update_546BA0()
{
    switch (state_0c) {
    case 10:
        timer_2c -= unit_08->owner_0c->world_8c->dt_a8;
        if (timer_2c <= 0.0f && Finish_546CC0())
            return 1;
        break;
    case 1:
        return 1;
    case 6: {
        float rate;
        if (g_6645c4->field_9DC)
            rate = 1000.0f;
        else
            rate = unit_08->owner_0c->world_8c->dt_a8 * unit_08->master_08->rate_104;
        if (unit_08->owner_0c->IsHuman_48F970()) {
            int d = unit_08->owner_0c->world_8c->Difficulty_5EA3A0();
            if (d == 3)
                rate *= 0.75f;
            else if (d == 4)
                rate *= 0.5f;
        }
        progress_44 += rate;
        if (progress_44 >= unit_08->owner_0c->types_74[type_40]->time_17e && Finish_546CC0())
            return 1;
        break;
    }
    }
    return 0;
}

// 0x546FF0 — place the made object: type 0x53 becomes 0x125 half of the
// time; find a spot next to the unit (0x532030), then create it there
// (type slot +0x1C) and return the new object in *out.
extern int __cdecl sub_5FCA45();
class T546FF0Type {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06();
    virtual int Make_1C(T628B7CPlayer* owner, float x, float y, int z);   // +0x1C
};
class T546FF0Unit {
public:
    char pad_00[0x0c];
    T628B7CPlayer* owner_0c;      // +0x0C
    char pad_10[0x40 - 0x10];
    int z_40;                     // +0x40
    char Spot_532030(T546FF0Type* t, float* x, float* y);
};
MATCH_FUNC(0x546FF0)
char C_vt628B7C::Make_546FF0(int* out)
{
    int id = type_40;
    if (id == 0x53 && sub_5FCA45() % 100 >= 50)
        id = 0x125;
    T546FF0Type* t = (T546FF0Type*)unit_08->owner_0c->types_74[id];
    float x = -1.0f;
    float y = -1.0f;
    if (((T546FF0Unit*)unit_08)->Spot_532030(t, &x, &y)) {
        T546FF0Unit* u = (T546FF0Unit*)unit_08;
        *out = t->Make_1C(u->owner_0c, x, y, u->z_40);
        return 1;
    }
    return 0;
}

// 0x547080 — cancel: give back the type's count and attribute 0x51, stop
// (state 1), release the reservation unless prepaid, notify the game (0x67)
// and play the cancel sound.
MATCH_FUNC(0x547080)
int C_vt628B7C::Cancel_547080()
{
    unit_08->owner_0c->Count_4AEA70(type_40, -1);
    unit_08->owner_0c->AddAttr_78(0x51, -unit_08->owner_0c->Attr_5A5AD0(type_40, 0));
    Vat_5C(1);
    if (!paid_3c)
        unit_08->owner_0c->Release_59FA00(type_40);
    g_6645c4->Notify_40(0x67, unit_08->owner_0c->id_9c, type_40, 0, 0);
    unit_08->M_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x26b, 0, 0);
    return 1;
}

// 0x547130 — report the type being made and its progress in percent (100
// once done or waiting).
MATCH_FUNC(0x547130)
void C_vt628B7C::Progress_547130(short* type, short* pct, int a3, int a4)
{
    *type = type_40;
    if (state_0c != 1 && state_0c != 10)
        *pct = (short)(progress_44 * 100.0f / unit_08->owner_0c->types_74[type_40]->time_17e);
    else
        *pct = 100;
}

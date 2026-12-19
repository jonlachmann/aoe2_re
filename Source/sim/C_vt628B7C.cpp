// C_vt628B7C — see C_vt628B7C.hpp.
#include "C_vt628B7C.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x546850 — ctor (unit, type, a3, prepaid): base action 0x409600(unit, 1),
// vptr 0x628B7C, code 0x66; tells the unit's sound object 0x2CF/0x26B.
#ifndef MATCHED_NATIVE
class T546850Sound {
public:
    void SetOrder_412BE0(int id);
    void SetAction_412BF0(int id);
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
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2cf);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x26b);
    }
}

#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td546900 {
public:
    void Other_546900();
};
MATCH_FUNC(0x546830)
C_vt628B7C* C_vt628B7C::D_546830(int flags)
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
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2cf);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x26b);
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
        C_vt62D238* w = g_6645c4->world_41C;
        if (!w->game_state_29) {
        ((T628B7CUnit*)self->actor_08)->owner_0c->Count_4AEA70(self->type_40, -1);
        ((T628B7CUnit*)self->actor_08)->owner_0c->AddAttr_78(0x51, -((T628B7CUnit*)self->actor_08)->owner_0c->Attr_5A5AD0(self->type_40, 0));
        if (!self->field_3c)
            ((T628B7CUnit*)self->actor_08)->owner_0c->Release_59FA00(self->type_40);
        }
    }
    if (((T628B7CUnit*)self->actor_08)->Get_52BDA0())
        ((T628B7CUnit*)self->actor_08)->M_170(((T628B7CUnit*)self->actor_08)->id_04, ((T628B7CUnit*)self->actor_08)->id_04, 0x1fa, 0x26b, 0, 0);
}
#endif

// 0x5469F0 — vtable +0x14 save: base 0x4098D0, then +0x40 (2) / +0x44 / +0x48.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
MATCH_FUNC(0x5469F0)
void C_vt628B7C::Save_5469F0(int file)
{
    ((Ta4098D0*)this)->Save_4098D0(file);
    sub_4BEBD0(file, &type_40, 2);
    sub_4BEBD0(file, &progress_44, 4);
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
        ((T628B7CUnit*)actor_08)->owner_0c->Refund_16C(0, id, ((T628B7CUnit*)actor_08)->id_04, f48);
        return;
    }
    if (((T628B7CUnit*)actor_08)->owner_0c->types_74[id] == 0) {
        ((T628B7CUnit*)actor_08)->owner_0c->Refund_16C(0, id, ((T628B7CUnit*)actor_08)->id_04, f48);
        return;
    }
    if (field_3c == 1 || ((T628B7CUnit*)actor_08)->owner_0c->CanMake_59F980(id, 1.0f, 1)) {
        ((T628B7CUnit*)actor_08)->owner_0c->Count_4AEA70(type_40, 1);
        ((T628B7CUnit*)actor_08)->owner_0c->AddAttr_78(0x51, ((T628B7CUnit*)actor_08)->owner_0c->Attr_5A5AD0(type_40, 0));
        SetState_4015F0(6);
        return;
    }
    ((T628B7CUnit*)actor_08)->owner_0c->Refund_16C(0, type_40, ((T628B7CUnit*)actor_08)->id_04, f48);
    ((T628B7CUnit*)actor_08)->M_170(((T628B7CUnit*)actor_08)->id_04, ((T628B7CUnit*)actor_08)->id_04, 0x1f9, 0x26b, 0, 0);
    SetState_4015F0(1);
}

// 0x546B40 — slot 23 (set state): state 6 drops back to 1 when the unit is
// gone or no longer the type's maker; state 10 arms a 5 s timer.
MATCH_FUNC(0x546B40)
void C_vt628B7C::SetState_546B40(unsigned char s)
{
    state_0c = s;
    switch (s) {
    case 10:
        timer_2C = 5.0f;
        return;
    case 6: {
        T628B7CUnit* u = ((T628B7CUnit*)actor_08);
        T628B7CType* t = u->owner_0c->types_74[type_40];
        if (t == 0 || u->state_48 != 2 || t->w180 != u->master_08->id_10)
            SetState_4015F0(1);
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
        timer_2C -= ((T628B7CUnit*)actor_08)->owner_0c->world_8c->dt_a8;
        if (timer_2C <= 0.0f && Finish_546CC0())
            return 1;
        break;
    case 1:
        return 1;
    case 6: {
        float rate;
        if (g_6645c4->field_9DC)
            rate = 1000.0f;
        else
            rate = ((T628B7CUnit*)actor_08)->owner_0c->world_8c->dt_a8 * ((T628B7CUnit*)actor_08)->master_08->work_rate_104;
        if (((T628B7CUnit*)actor_08)->owner_0c->IsHuman_48F970()) {
            int d = ((T628B7CUnit*)actor_08)->owner_0c->world_8c->Difficulty_5EA3A0();
            if (d == 3)
                rate *= 0.75f;
            else if (d == 4)
                rate *= 0.5f;
        }
        progress_44 += rate;
        if (progress_44 >= ((T628B7CUnit*)actor_08)->owner_0c->types_74[type_40]->time_17e && Finish_546CC0())
            return 1;
        break;
    }
    }
    return 0;
}

// 0x546CC0 — finish: place the made object (0x546FF0); no spot -> wait
// (state 10) and notify the game (0x68). Otherwise give back the type's
// count and attribute 0x51, stop (state 1), notify (0x66), report the new
// object to the player (slot +0x170) and play the done sound; then send it to
// the unit's gather point (+0x1FC..+0x210): back into the unit while it has
// room, else to the target object or the nearest type-+0x210 site of either
// list within 3 tiles (garrison when it is a kind-0x50 object that accepts it).
// WIP: one spot only: the original also stores the second unit_08 read (the
// room check, kept in ebp) to the frame slot later used for the site type
// ([esp+0x20]); ours keeps it in ebp only. Tried an inline HasRoom member /
// static helper and permute.py (6x40, no gain). W8-6: v and the site type as
// one int variable, u reused as v: both still ebp-only (VC6 splits the webs).
// The store looks like the write-back of a memory-homed local cached in ebp.
#ifndef MATCHED_NATIVE
class T546CC0Obj;
class T546CC0Sites { public: T546CC0Obj* NearestReachable_49A6F0(int type, int a2, float x, float y, int a5, int a6, int a7); };
class T546CC0Lists { public: char pad_00[0x78]; T546CC0Sites* sites_78; T546CC0Sites* sites_7c; };
class T546CC0World { public: char pad_00[0x4c]; T546CC0Lists** lists_4c; T546CC0Obj* Get_5EA420(int id); };
class T546CC0Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c(); virtual void p010(); virtual void p014(); virtual void p018(); virtual void p01c(); virtual void p020(); virtual void p024(); virtual void p028(); virtual void p02c(); virtual void p030(); virtual void p034(); virtual void p038(); virtual void p03c(); virtual void p040(); virtual void p044(); virtual void p048(); virtual void p04c(); virtual void p050(); virtual void p054(); virtual void p058(); virtual void p05c(); virtual void p060(); virtual void p064(); virtual void p068(); virtual void p06c(); virtual void p070(); virtual void p074(); virtual void p078(); virtual void p07c(); virtual void p080(); virtual void p084(); virtual void p088(); virtual void p08c(); virtual void p090(); virtual void p094(); virtual void p098(); virtual void p09c(); virtual void p0a0(); virtual void p0a4(); virtual void p0a8(); virtual void p0ac(); virtual void p0b0(); virtual void p0b4(); virtual void p0b8(); virtual void p0bc(); virtual void p0c0(); virtual void p0c4(); virtual void p0c8(); virtual void p0cc(); virtual void p0d0(); virtual void p0d4(); virtual void p0d8(); virtual void p0dc(); virtual void p0e0(); virtual void p0e4(); virtual void p0e8(); virtual void p0ec(); virtual void p0f0(); virtual void p0f4(); virtual void p0f8(); virtual void p0fc(); virtual void p100(); virtual void p104(); virtual void p108(); virtual void p10c(); virtual void p110(); virtual void p114(); virtual void p118(); virtual void p11c(); virtual void p120(); virtual void p124(); virtual void p128(); virtual void p12c(); virtual void p130(); virtual void p134(); virtual void p138(); virtual void p13c(); virtual void p140(); virtual void p144(); virtual void p148(); virtual void p14c(); virtual void p150(); virtual void p154(); virtual void p158(); virtual void p15c(); virtual void p160(); virtual void p164(); virtual void p168(); virtual void p16c(); virtual void Made_170(int type, int unit, int a3, int obj);   // +0x170 
    char pad_04[0x8c - 0x04];
    T546CC0World* world_8c;       // +0x8C
};
class T546CC0Garrison {
public:
    virtual void s00();
    virtual int Accept_04(T546CC0Obj* o, void* master, T546CC0Obj* t, float x, float y, int a6, int a7, int a8);
};
class T546CC0Master {
public:
    unsigned char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05[0x30 - 0x05];
    unsigned char room_30;        // +0x30
    char pad_31[0xf8 - 0x31];
    T546CC0Garrison* garrison_f8; // +0xF8
};
class T546CC0Obj {
public:
    virtual void o000(); virtual void o004(); virtual void o008(); virtual void o00c(); virtual void o010(); virtual void o014();
    virtual void o018(); virtual void o01c(); virtual void o020(); virtual void o024(); virtual void o028(); virtual void o02c();
    virtual void o030(); virtual void o034(); virtual void o038(); virtual void o03c(); virtual void o040(); virtual void o044();
    virtual void o048(); virtual void o04c(); virtual void o050(); virtual void o054(); virtual void o058(); virtual void o05c();
    virtual void o060(); virtual void o064(); virtual void o068(); virtual void o06c(); virtual void o070(); virtual void o074();
    virtual void o078(); virtual void o07c(); virtual void o080(); virtual void o084(); virtual void o088(); virtual void o08c();
    virtual void o090(); virtual void o094(); virtual void o098(); virtual void o09c();
    virtual void Place_A0(T546CC0Obj* t, float x, float y, float a4);   // +0xA0
    virtual void o0a4(); virtual void o0a8(); virtual void o0ac(); virtual void o0b0(); virtual void o0b4(); virtual void o0b8();
    virtual void o0bc(); virtual void o0c0(); virtual void o0c4(); virtual void o0c8(); virtual void o0cc(); virtual void o0d0();
    virtual void o0d4(); virtual void o0d8(); virtual void o0dc();
    virtual void Attach_E0(void* by, int a2);   // +0xE0
    virtual void o0e4(); virtual void o0e8(); virtual void o0ec(); virtual void o0f0(); virtual void o0f4(); virtual void o0f8();
    virtual void o0fc(); virtual void o100(); virtual void o104(); virtual void o108(); virtual void o10c(); virtual void o110();
    virtual void o114(); virtual void o118(); virtual void o11c(); virtual void o120(); virtual void o124(); virtual void o128();
    virtual void o12c(); virtual void o130(); virtual void o134(); virtual void o138(); virtual void o13c(); virtual void o140();
    virtual void o144();
    virtual void Show_148(int a);   // +0x148
    virtual void o14c(); virtual void o150(); virtual void o154(); virtual void o158(); virtual void o15c(); virtual void o160();
    virtual void o164(); virtual void o168(); virtual void o16c(); virtual void o170(); virtual void o174(); virtual void o178();
    virtual void o17c(); virtual void o180(); virtual void o184(); virtual void o188(); virtual void o18c(); virtual void o190();
    virtual void o194(); virtual void o198(); virtual void o19c(); virtual void o1a0(); virtual void o1a4(); virtual void o1a8();
    virtual void o1ac(); virtual void o1b0(); virtual void o1b4(); virtual void o1b8(); virtual void o1bc(); virtual void o1c0();
    virtual void o1c4(); virtual void o1c8(); virtual void o1cc(); virtual void o1d0(); virtual void o1d4(); virtual void o1d8();
    virtual void o1dc(); virtual void o1e0(); virtual void o1e4(); virtual void o1e8(); virtual void o1ec(); virtual void o1f0();
    virtual void o1f4(); virtual void o1f8(); virtual void o1fc(); virtual void o200(); virtual void o204(); virtual void o208();
    virtual void o20c(); virtual void o210(); virtual void o214();
    virtual int Count_218();   // +0x218
    virtual void o21c(); virtual void o220(); virtual void o224(); virtual void o228(); virtual void o22c(); virtual void o230();
    virtual void o234(); virtual void o238(); virtual void o23c(); virtual void o240(); virtual void o244(); virtual void o248();
    virtual void o24c(); virtual void o250(); virtual void o254(); virtual void o258(); virtual void o25c(); virtual void o260();
    virtual void o264(); virtual void o268(); virtual void o26c(); virtual void o270(); virtual void o274(); virtual void o278();
    virtual void o27c(); virtual void o280(); virtual void o284(); virtual void o288(); virtual void o28c(); virtual void o290();
    virtual void o294(); virtual void o298(); virtual void o29c(); virtual void o2a0(); virtual void o2a4(); virtual void o2a8();
    virtual void o2ac(); virtual void o2b0(); virtual void o2b4(); virtual void o2b8(); virtual void o2bc(); virtual void o2c0();
    virtual void o2c4(); virtual void o2c8(); virtual void o2cc(); virtual void o2d0(); virtual void o2d4(); virtual void o2d8();
    virtual void o2dc(); virtual void o2e0(); virtual void o2e4(); virtual void o2e8(); virtual void o2ec(); virtual void o2f0();
    virtual void o2f4(); virtual void o2f8(); virtual void o2fc(); virtual void o300(); virtual void o304();
    virtual void Garrison_308(T546CC0Obj* t, float x, float y, float a4, int a5, int a6);   // +0x308
    int id_04;                    // +0x04
    T546CC0Master* master_08;     // +0x08
    T546CC0Player* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c;             // +0x38
    char pad_40[0x1fc - 0x40];
    int gather_1fc;               // +0x1FC
    float gx_200, gy_204;         // +0x200
    int pad_208;
    int gather_id_20c;            // +0x20C
    short gather_type_210;        // +0x210
};
WIP_FUNC(0x546CC0)
char C_vt628B7C::Finish_546CC0()
{
    T546CC0Obj* obj;
    if (!Make_546FF0((int*)&obj)) {
        SetState_4015F0(10);
        g_6645c4->Notify_40(0x68, ((T628B7CUnit*)actor_08)->owner_0c->id_9c, type_40, ((T628B7CUnit*)actor_08)->id_04, 0);
        return 0;
    }
    ((T628B7CUnit*)actor_08)->owner_0c->Count_4AEA70(type_40, -1);
    ((T628B7CUnit*)actor_08)->owner_0c->AddAttr_78(0x51, -((T628B7CUnit*)actor_08)->owner_0c->Attr_5A5AD0(type_40, 0));
    SetState_4015F0(1);
    g_6645c4->Notify_40(0x66, ((T628B7CUnit*)actor_08)->owner_0c->id_9c, type_40, ((T628B7CUnit*)actor_08)->id_04, 0);
    ((T546CC0Player*)((T628B7CUnit*)actor_08)->owner_0c)->Made_170(type_40, ((T628B7CUnit*)actor_08)->id_04, f48, obj->id_04);
    ((T628B7CUnit*)actor_08)->M_170(((T628B7CUnit*)actor_08)->id_04, ((T628B7CUnit*)actor_08)->id_04, 0x1fa, 0x26b, 0, 0);
    T546CC0Obj* u = (T546CC0Obj*)actor_08;
    if (u->gather_1fc) {
        int id = u->gather_id_20c;
        float x = u->gx_200;
        float y = u->gy_204;
        T546CC0Obj* t = 0;
        if (id != -1)
            t = u->owner_0c->world_8c->Get_5EA420(id);
        if (t == (T546CC0Obj*)actor_08) {
            if (((T546CC0Obj*)actor_08)->Count_218() < 10) {
                obj->Attach_E0(actor_08, 1);
                return 1;
            }
            T546CC0Obj* v = (T546CC0Obj*)actor_08;
            if (v->Count_218() < v->master_08->room_30) {
                obj->Attach_E0(actor_08, 1);
                return 1;
            }
        }
        if (id != -1 && !t) {
            int type = ((T546CC0Obj*)actor_08)->gather_type_210;
            t = (*((T546CC0Obj*)actor_08)->owner_0c->world_8c->lists_4c)->sites_78->NearestReachable_49A6F0(type, -1, x, y, 0, 0, 0);
            if (t) {
                float dx = t->x_38 - x;
                float dy = t->y_3c - y;
                if (dx >= -3.0f && dx <= 3.0f && dy >= -3.0f && dy <= 3.0f)
                    goto found;
            }
            t = (*((T546CC0Obj*)actor_08)->owner_0c->world_8c->lists_4c)->sites_7c->NearestReachable_49A6F0(type, -1, x, y, 0, 0, 0);
            if (t) {
                float dx = t->x_38 - x;
                float dy = t->y_3c - y;
                if (dx < -3.0f || dx > 3.0f || dy < -3.0f || dy > 3.0f)
                    t = 0;
            }
        }
    found:
        obj->Show_148(1);
        if (t && t->master_08->kind_04 == 0x50
            && obj->master_08->garrison_f8->Accept_04(obj, obj->master_08, t, x, y, 0, 3, 0)) {
            obj->Garrison_308(t, x, y, 0, 0, 3);
            return 1;
        }
        obj->Place_A0(t, x, y, 0);
    }
    return 1;
}
#endif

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
    T546FF0Type* t = (T546FF0Type*)((T628B7CUnit*)actor_08)->owner_0c->types_74[id];
    float x = -1.0f;
    float y = -1.0f;
    if (((T546FF0Unit*)actor_08)->Spot_532030(t, &x, &y)) {
        T546FF0Unit* u = (T546FF0Unit*)actor_08;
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
    ((T628B7CUnit*)actor_08)->owner_0c->Count_4AEA70(type_40, -1);
    ((T628B7CUnit*)actor_08)->owner_0c->AddAttr_78(0x51, -((T628B7CUnit*)actor_08)->owner_0c->Attr_5A5AD0(type_40, 0));
    SetState_4015F0(1);
    if (!field_3c)
        ((T628B7CUnit*)actor_08)->owner_0c->Release_59FA00(type_40);
    g_6645c4->Notify_40(0x67, ((T628B7CUnit*)actor_08)->owner_0c->id_9c, type_40, 0, 0);
    ((T628B7CUnit*)actor_08)->M_170(((T628B7CUnit*)actor_08)->id_04, ((T628B7CUnit*)actor_08)->id_04, 0x1f9, 0x26b, 0, 0);
    return 1;
}

// 0x547130 — report the type being made and its progress in percent (100
// once done or waiting).
MATCH_FUNC(0x547130)
void C_vt628B7C::Progress_547130(short* type, short* pct, int a3, int a4)
{
    *type = type_40;
    if (state_0c != 1 && state_0c != 10)
        *pct = (short)(progress_44 * 100.0f / ((T628B7CUnit*)actor_08)->owner_0c->types_74[type_40]->time_17e);
    else
        *pct = 100;
}

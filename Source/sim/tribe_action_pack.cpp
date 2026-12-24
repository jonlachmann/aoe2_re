// TRIBE_Action_Pack — see C_vt628E24.hpp.
#include "ptrint.h"
#include "C_vt628E24.hpp"
#include "crt/crt_callees.hpp"

// 0x548120 / 0x548220 — ctors (saved game / unit, target): base action
// 0x4095A0 / 0x409600, vptr 0x628E24, code 0x7C; tell the unit's sound
// object 0x2DB/0x277. Saves before 10.27 lack the +0x2C progress.
void __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_save_version_6611fc;                // data file version
class T548120Sound {
public:
    void SetOrder_412BE0(int id);
    void SetAction_412BF0(int id);
};
class T548120Unit {
public:
    T548120Sound* Get_52BDA0();
};
class T548120Action {
public:
    T548120Action(T548120Unit* unit, int a2);
    T548120Action(int file, PTRINT unit, int a3);
    ~T548120Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T548120Unit* unit_08;         // +0x08
    char pad_0c[PAD(0x2c - 0x0c, 44)];
    float progress_2c;            // +0x2C
    char pad_30[PAD(0x40 - 0x30, 28)];
    int target_40;                // +0x40
    unsigned char b44;            // +0x44
};
class C_vt628E24_548120 : public T548120Action {
public:
    C_vt628E24_548120(int file, PTRINT unit);
};
MATCH_FUNC(0x548120)
C_vt628E24_548120::C_vt628E24_548120(int file, PTRINT unit)
    : T548120Action(file, unit, 1)
{
    code_04 = 0x7c;
    sub_4BE980(file, &target_40, 4);
    sub_4BE980(file, &b44, 1);
    if (g_save_version_6611fc >= 10.27f)
        sub_4BE980(file, &progress_2c, 4);
    else
        progress_2c = 0.0f;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2db);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x277);
    }
}


// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
class Td5482b0 {
public:
    void Other_5482b0();
};
MATCH_FUNC(0x548200)
TRIBE_Action_Pack* TRIBE_Action_Pack::D_548200(int flags)
{
    ((Td5482b0*)this)->Other_5482b0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}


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
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2db);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x277);
    }
}

// 0x5482B0 — destructor: tell the unit (when it has a sound object) via its
// +0x170 slot (0x1FA / 0x277); if the world is not in play-state 0x29 and
// +0x44 is 1, clear it, restore the type's +0x18 graphic and recreate the
// four +0x1C8 attachments from the type's +0x1D0 ids at the +0x1D8/+0x1E8
// offsets; then the base action dtor 0x409630.
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"
class K5482B0 {
public:
    char pad_00[PAD(0x30, 88)];
    int f30;                      // +0x30
    char pad_34[PAD(0x1c4 - 0x34, 524)];
    void* owner_1c4;              // +0x1C4
};
class RGE_Player;
class T5482B0Type {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06();
    virtual K5482B0* Make_1C(RGE_Player* owner, float x, float y, float z);   // +0x1C
};
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "sim/C_vt62B0A8.hpp"   // folded: M531BF0, M5482B0, M548440, T628E24Master, T54C3D0Master
class U5482B0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void SetGraphic_40(PTRINT g);                                     // +0x40
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18();
    virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c();
    virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20();
    virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28();
    virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c();
    virtual void s2d(); virtual void s2e(); virtual void s2f(); virtual void s30();
    virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34();
    virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38();
    virtual void s39(); virtual void s3a(); virtual void s3b(); virtual void s3c();
    virtual void s3d(); virtual void s3e(); virtual void s3f(); virtual void s40();
    virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44();
    virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48();
    virtual void s49(); virtual void s4a(); virtual void s4b(); virtual void s4c();
    virtual void s4d(); virtual void s4e(); virtual void s4f(); virtual void s50();
    virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54();
    virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58();
    virtual void s59(); virtual void s5a(); virtual void s5b();
    virtual void Notify_170(int a, int b, int c, int d, int e, int f);      // +0x170
    void* Get_52BDA0();
    int id_04;                    // +0x04
    TRIBE_Master_Building_Object* master_08;           // +0x08
    RGE_Player* owner_0c;            // +0x0C
    char pad_10[PAD(0x30 - 0x10, 56)];
    int f30;                      // +0x30
    char pad_34[0x38 - 0x34];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[PAD(0x1c8 - 0x44, 516)];
    K5482B0* att_1c8[4];          // +0x1C8
};
static inline RGE_Game_World* W5482B0() { return g_game_6645c4->world_41C; }
class C_vt628E24_5482B0 : public T548120Action {
public:
    ~C_vt628E24_5482B0();
};
MATCH_FUNC(0x5482B0)
C_vt628E24_5482B0::~C_vt628E24_5482B0()
{
    if (((U5482B0*)unit_08)->Get_52BDA0()) {
        U5482B0* u = (U5482B0*)unit_08;
        u->Notify_170(u->id_04, u->id_04, 0x1fa, 0x277, 0, 0);
    }
    if (W5482B0()->game_state_29 == 0 && b44 == 1) {
        b44 = 0;
        ((U5482B0*)unit_08)->SetGraphic_40(((PTRINT)((U5482B0*)unit_08)->master_08->standing_graphic_18));
        TRIBE_Master_Building_Object* m = ((U5482B0*)unit_08)->master_08;
        for (int i = 0; i < 4; i++) {
            short id = m->annex_unit_1d0[i];
            if (id != -1) {
                U5482B0* u = (U5482B0*)unit_08;
                ((U5482B0*)unit_08)->att_1c8[i] =
                    ((T5482B0Type**)u->owner_0c->masters_74)[m->annex_unit_1d0[i]]->Make_1C(
                        u->owner_0c, u->x_38 + m->annex_x_1d8[i],
                        m->annex_y_1e8[i] + u->y_3c, u->z_40);
                if (((U5482B0*)unit_08)->att_1c8[i]) {
                    ((U5482B0*)unit_08)->att_1c8[i]->owner_1c4 = unit_08;
                    ((U5482B0*)unit_08)->att_1c8[i]->f30 = ((U5482B0*)unit_08)->f30;
                }
            }
        }
    }
}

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
class U548440 {
public:
    V548440_10(a)
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5();
    virtual void SetGraphic_40(PTRINT g);                        // +0x40
    int id_04;                    // +0x04
    TRIBE_Master_Building_Object* master_08;           // +0x08
    char pad_0c[PAD(0x1c8 - 0x0c, 600)];
    K548440* att_1c8[4];          // +0x1C8
};
MATCH_FUNC(0x548400)
void TRIBE_Action_Pack::Save_548400(int file)
{
    Save_4098D0(file);
    sub_4BEBD0(file, &target_40, 4);
    sub_4BEBD0(file, &b44, 1);
    sub_4BEBD0(file, (char*)this + OFF(TRIBE_Action_Pack, 0x2c, 68), 4);
}

// 0x548440 — vtable +0x5C: set the code; code 6 flags +0x44, switches the
// unit to its type's +0x1BC graphic and kills the four +0x1C8 attachments.
MATCH_FUNC(0x548440)
void TRIBE_Action_Pack::SetCode_548440(unsigned char c)
{
    state_0c = c;
    if (c == 6) {
        b44 = 1;
        U548440* u = (U548440*)actor_08;
        u->SetGraphic_40(((PTRINT)(void*)u->master_08->construction_graphic_1bc));
        *(int*)&this->timer_2C = 0;
        for (int i = 0; i < 4; i++) {
            K548440* k = ((U548440*)actor_08)->att_1c8[i];
            if (k)
                k->Kill_70();
        }
    }
}

// 0x548490 — vtable +0x28 update: state 6 accumulates progress (instant
// with the cheat flag) and, once the type's time is reached, stops (state 1)
// and turns the unit into the type's +0x1FA successor.
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
MATCH_FUNC(0x548490)
char TRIBE_Action_Pack::Update_548490()
{
    switch (state_0c) {
    case 6: {
        REGFLOAT rate;
        if (g_game_6645c4->field_9DC)
            rate = 1000.0f;
        else
            rate = actor_08->owner_0c->world_8c->delta_sec_a8 * ((TRIBE_Master_Building_Object*)actor_08->master_08)->work_rate_104;
        timer_2C += rate;
        if (timer_2C >= ((TRIBE_Master_Building_Object*)actor_08->master_08)->train_time_17e) {
            SetState_4015F0(1);
            RGE_Action_Object* u = actor_08;
            short id = ((TRIBE_Master_Building_Object*)u->master_08)->transform_unit_1fa;
            if (id != -1) {
                void* t = ((void**)u->owner_0c->masters_74)[id];
                if (t) {
                    b44 = 2;
                    u->SetType_408010((RGE_Master_Static_Object*)(t));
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
void TRIBE_Action_Pack::Percent_548550(short* pct)
{
    if (state_0c == 1) {
        *pct = 100;
        return;
    }
    *pct = (short)(timer_2C * 100.0f / ((TRIBE_Master_Building_Object*)actor_08->master_08)->train_time_17e);
}

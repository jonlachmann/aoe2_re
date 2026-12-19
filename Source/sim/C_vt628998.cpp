#include "C_vt628998.hpp"
#include "sim/C_vt627844.hpp"   // downcasts of folded views
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"

extern float g_6289F8;


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td544db0 {
public:
    void Other_544db0();
};
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600

// 0x544D80 — two-argument constructor wrapper, field +0x40.
extern char g_vt_628998f;
// 0x544CF0 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x628998, code 0x7B, then the 4-byte field +0x40.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
class T628998Action {
public:
    T628998Action(int file, int unit, int a3);
    ~T628998Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    char pad_08[0x40 - 0x08];
    int f40;                      // +0x40
};
class C_vt628998_544CF0 : public T628998Action {
public:
    C_vt628998_544CF0(int file, int unit);
};
MATCH_FUNC(0x544CF0)
C_vt628998_544CF0::C_vt628998_544CF0(int file, int unit)
    : T628998Action(file, unit, 1)
{
    code_04 = 0x7b;
    sub_4BE980(file, &f40, 4);
}
#endif

MATCH_FUNC(0x544D60)
C_vt628998* C_vt628998::D_544D60(int flags)
{
    ((Td544db0*)this)->Other_544db0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x544D80)
C_vt628998* C_vt628998::Init_544D80(int a1, int a2)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    *(void**)this = &g_vt_628998f;
    this->field_40 = a2;
    this->actionType_04 = 0x7b;
    return this;
}

// 0x544DB0 — dtor: in state 6 (world not in game state 0x29) finish the job
// through 0x544FD0 first, then the base action dtor 0x409630.
#ifndef MATCHED_NATIVE
class C_vt628998_544DB0 : public T628998Action {
public:
    ~C_vt628998_544DB0();
    unsigned char State() { return *((unsigned char*)this + 0xc); }
};
MATCH_FUNC(0x544DB0)
C_vt628998_544DB0::~C_vt628998_544DB0()
{
    if (State() == 6) {
        C_vt62D238* w = g_6645c4->world_41C;
        if (!w->game_state_29)
            ((C_vt628998*)this)->Stop_544FD0();
    }
}
#endif

// 0x544E20 — vtable +0x1C: when a, pay the cost (player attribute 1) and go
// to code 6, or code 0xD when it cannot be paid.
#include "sim/TActionView.hpp"
extern float g_6289f8;
MATCH_FUNC(0x544E20)
void C_vt628998::Activate_544E20(char a)
{
    if (!a)
        return;
    TActRes* r = ((TActPlayer*)actor_08->owner_0c)->res_a8;
    if (r->f[1] < g_6289f8) {
        SetState_4015F0(0xd);
        return;
    }
    r->f[1] = r->f[1] - g_6289f8;
    SetState_4015F0(6);
}

MATCH_FUNC(0x544E70)
void C_vt628998::SetState_544E70(unsigned char v)
{
    state_0c = v;
    if (v == 6) {
        char* a = (char*)actor_08;
        char* b = *(char**)(a + 0xc);
        char* c = *(char**)(b + 0xa8);
        *(int*)&timer_2C = *(int*)(c + 0xf8);
    }
}

// 0x544EA0 — vtable +0x28 update: state 6 counts the job time (+0x2C) down
// by the work rate (scaled by the unit's health, at least half; instant with
// the cheat flag); when done, load the unit with resource 4 (+5), notify it
// (slot +0x360), give the owner attribute 4 (+5), stop, and tell the game
// (0x4222C0(0x13)) when the owner is the viewed player. State 13 stops (3).
class U544EA0World { public: char pad_00[0x94]; short viewed_94; char pad_96[0xa8 - 0x96]; float dt_a8; };
class U544EA0Player {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24s(); virtual void s25s(); virtual void s26s(); virtual void s27s();
    virtual void s28s(); virtual void s29s();
    virtual void AddAttr_78(int i, float v, int a3);         // +0x78
    char pad_04[0x8c - 0x04];
    U544EA0World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
class U544EA0Master { public: char pad_00[0x2a]; short hp_2a; char pad_2c[0x104 - 0x2c]; float rate_104; };
#include "app/C_vt61CE24.hpp"   // folded: U544EA0Unit
MATCH_FUNC(0x544EA0)
char C_vt628998::Update_544EA0()
{
    switch (state_0c) {
    case 13:
        SetState_4015F0(1);
        return 3;
    case 6: {
        float rate;
        if (g_6645c4->field_9DC)
            rate = 1000.0f;
        else {
            C_vt61CE24* u = (C_vt61CE24*)actor_08;
            rate = ((U544EA0Player*)u->owner_0c)->world_8c->dt_a8 * ((U544EA0Master*)u->master_08)->rate_104;
            float hp = ((U544EA0Master*)u->master_08)->hp_2a;
            if (hp > u->hp_30) {
                float r = u->hp_30 / hp;
                if (r < 0.5f)
                    r = 0.5f;
                rate *= r;
            }
        }
        timer_2C -= rate;
        if (timer_2C <= 0.0f) {
            C_vt61CE24* u = (C_vt61CE24*)actor_08;
            float v = 0.0f;
            if (u->attribute_type_held_4c == 4)
                v = u->attribute_amount_held_44;
            u->Set_52B330(4, v + 5.0f);
            ((C_vt627844*)actor_08)->Slot_360();
            ((U544EA0Player*)actor_08->owner_0c)->AddAttr_78(4, 5.0f, 0);
            SetState_4015F0(1);
            U544EA0Player* p = ((U544EA0Player*)actor_08->owner_0c);
            if (p->id_9c == p->world_8c->viewed_94)
                g_6645c4->PlaySound_4222C0(0x13, 0, 0);
            return 1;
        }
        break;
    }
    case 1:
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x544FD0)
int C_vt628998::Stop_544FD0()
{
    SetState_4015F0(1);
    C544FD0* c = ((C544FD0*)((A544FD0*)actor_08)->field_c->attrs);
    float t = c->field_4;
    t += g_6289F8;
    c->field_4 = t;
    return 1;
}

// 0x545000 — progress in percent: 100 once done (state 1), else the share of
// the job time (+0x2C) used so far.
MATCH_FUNC(0x545000)
void C_vt628998::Progress_545000(short* pct)
{
    if (state_0c == 1) {
        *pct = 100;
        return;
    }
    char* a = (char*)actor_08;
    char* b = *(char**)(a + 0xc);
    char* c = *(char**)(b + 0xa8);
    float t = *(float*)(c + 0xf8);
    *pct = (short)((t - timer_2C) / t * 100.0f);
}

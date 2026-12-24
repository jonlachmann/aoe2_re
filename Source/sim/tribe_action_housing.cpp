#include "vtable.h"
#include "ptrint.h"
#include "C_vt628998.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt627844.hpp"   // downcasts of folded views
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"

#include "globals.hpp"


// Scalar deleting destructor wrappers.

class Td544db0 {
public:
    void Other_544db0();
};
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600

// 0x544D80 — two-argument constructor wrapper, field +0x40.
// 0x544CF0 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x628998, code 0x7B, then the 4-byte field +0x40.
void __cdecl sub_4BE980(int file, void* buf, int len);
class T628998Action {
public:
    T628998Action(int file, PTRINT unit, int a3);
    ~T628998Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    char pad_08[PAD(0x40 - 0x08, 88)];
    int f40;                      // +0x40
};
class C_vt628998_544CF0 : public T628998Action {
public:
    C_vt628998_544CF0(int file, PTRINT unit);
};
MATCH_FUNC(0x544CF0)
C_vt628998_544CF0::C_vt628998_544CF0(int file, PTRINT unit)
    : T628998Action(file, unit, 1)
{
    code_04 = 0x7b;
    sub_4BE980(file, &f40, 4);
}

MATCH_FUNC(0x544D60)
TRIBE_Action_Housing* TRIBE_Action_Housing::D_544D60(int flags)
{
    ((Td544db0*)this)->Other_544db0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}
MATCH_FUNC(0x544D80)
TRIBE_Action_Housing* TRIBE_Action_Housing::Init_544D80(PTRINT a1, int a2)
{
    Init_409600(a1, 1);
    SET_VTABLE(this, 628998);
    this->field_40 = a2;
    this->actionType_04 = 0x7b;
    return this;
}

// 0x544DB0 — dtor: in state 6 (world not in game state 0x29) finish the job
// through 0x544FD0 first, then the base action dtor 0x409630.
class C_vt628998_544DB0 : public T628998Action {
public:
    ~C_vt628998_544DB0();
    unsigned char State() { return *((unsigned char*)this + OFF(RGE_Action, 0xc, 24)); }
};
MATCH_FUNC(0x544DB0)
C_vt628998_544DB0::~C_vt628998_544DB0()
{
    if (State() == 6) {
        RGE_Game_World* w = g_game_6645c4->world_41C;
        if (!w->game_state_29)
            ((TRIBE_Action_Housing*)this)->Stop_544FD0();
    }
}

// 0x544E20 — vtable +0x1C: when a, pay the cost (player attribute 1) and go
// to code 6, or code 0xD when it cannot be paid.
#include "sim/TActionView.hpp"
MATCH_FUNC(0x544E20)
void TRIBE_Action_Housing::Activate_544E20(char a)
{
    if (!a)
        return;
    TActRes* r = ((TActRes*)actor_08->owner_0c->attrs);
    if (r->f[1] < g_flt_50_6289f8) {
        SetState_4015F0(0xd);
        return;
    }
    r->f[1] = r->f[1] - g_flt_50_6289f8;
    SetState_4015F0(6);
}

MATCH_FUNC(0x544E70)
void TRIBE_Action_Housing::SetState_544E70(unsigned char v)
{
    state_0c = v;
    if (v == 6) {
        char* a = (char*)actor_08;
        char* b = *(char**)(a + OFF(RGE_Static_Object, 0xc, 24));
        char* c = *(char**)(b + OFF(RGE_Player, 0xa8, 216));
        *(int*)&timer_2C = *(int*)(c + 0xf8);
    }
}

// 0x544EA0 — vtable +0x28 update: state 6 counts the job time (+0x2C) down
// by the work rate (scaled by the unit's health, at least half; instant with
// the cheat flag); when done, load the unit with resource 4 (+5), notify it
// (slot +0x360), give the owner attribute 4 (+5), stop, and tell the game
// (0x4222C0(0x13)) when the owner is the viewed player. State 13 stops (3).
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "ui/C_vt621200.hpp"   // folded: U544EA0Master
#include "app/C_vt61CE24.hpp"   // folded: U544EA0Unit
MATCH_FUNC(0x544EA0)
char TRIBE_Action_Housing::Update_544EA0()
{
    switch (state_0c) {
    case 13:
        SetState_4015F0(1);
        return 3;
    case 6: {
        float rate;
        if (g_game_6645c4->field_9DC)
            rate = 1000.0f;
        else {
            RGE_Action_Object* u = actor_08;
            rate = u->owner_0c->world_8c->delta_sec_a8 * ((RGE_Master_Action_Object*)u->master_08)->work_rate_104;
            float hp = u->master_08->hit_points_2a;
            if (hp > u->hp_30) {
                float r = u->hp_30 / hp;
                if (r < 0.5f)
                    r = 0.5f;
                rate *= r;
            }
        }
        timer_2C -= rate;
        if (timer_2C <= 0.0f) {
            RGE_Action_Object* u = actor_08;
            float v = 0.0f;
            if (u->attribute_type_held_4c == 4)
                v = u->attribute_amount_held_44;
            u->SetHeldAttribute_52B330(4, v + 5.0f);
            ((TRIBE_Combat_Object*)actor_08)->UpdateFacet_360();
            actor_08->owner_0c->AddAttr_4AC310(4, 5.0f, 0);
            SetState_4015F0(1);
            RGE_Player* p = actor_08->owner_0c;
            if (p->player_id == p->world_8c->curr_player_94)
                g_game_6645c4->PlaySound_4222C0(0x13, 0, 0);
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
int TRIBE_Action_Housing::Stop_544FD0()
{
    SetState_4015F0(1);
    C544FD0* c = ((C544FD0*)((RGE_Static_Object*)actor_08)->owner_0c->attrs);
    REGFLOAT t = c->field_4;
    t += g_flt_50_6289f8;
    c->field_4 = t;
    return 1;
}

// 0x545000 — progress in percent: 100 once done (state 1), else the share of
// the job time (+0x2C) used so far.
MATCH_FUNC(0x545000)
void TRIBE_Action_Housing::Progress_545000(short* pct)
{
    if (state_0c == 1) {
        *pct = 100;
        return;
    }
    char* a = (char*)actor_08;
    char* b = *(char**)(a + OFF(RGE_Static_Object, 0xc, 24));
    char* c = *(char**)(b + OFF(RGE_Player, 0xa8, 216));
    REGFLOAT t = *(float*)(c + 0xf8);
    *pct = (short)((t - timer_2C) / t * 100.0f);
}

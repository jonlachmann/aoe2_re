#include "C_vt628998.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"

extern float g_6289F8;


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td544db0 {
public:
    void Other_544db0();
};
class Sd544D60 {
public:
    Sd544D60* D_544D60(int flags);
};
extern void __stdcall sub_409600(int a1, int a2);

// 0x544D80 — two-argument constructor wrapper, field +0x40.
extern char g_vt_628998f;
class Sc544D80 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x3a];
    int field_40;                 // +0x40
    Sc544D80* Init_544D80(int a1, int a2);
};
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
Sd544D60* Sd544D60::D_544D60(int flags)
{
    ((Td544db0*)this)->Other_544db0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x544D80)
Sc544D80* Sc544D80::Init_544D80(int a1, int a2)
{
    sub_409600(a1, 1);
    *(void**)this = &g_vt_628998f;
    this->field_40 = a2;
    this->type_04 = 0x7b;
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
        C_vt62D238* w = g_6645c4->field_41c;
        if (!w->game_state_29)
            ((C_vt628998*)this)->M_544FD0();
    }
}
#endif

// 0x544E20 — vtable +0x1C: when a, pay the cost (player attribute 1) and go
// to code 6, or code 0xD when it cannot be paid.
#include "sim/TActionView.hpp"
extern float g_6289f8;
class C_vt628998_544E20 : public TActView {
public:
    void M_544E20(char a);
};
MATCH_FUNC(0x544E20)
void C_vt628998_544E20::M_544E20(char a)
{
    if (!a)
        return;
    TActRes* r = unit_08->player_0c->res_a8;
    if (r->f[1] < g_6289f8) {
        SetCode_5C(0xd);
        return;
    }
    r->f[1] = r->f[1] - g_6289f8;
    SetCode_5C(6);
}

MATCH_FUNC(0x544E70)
void C_vt628998::M_544E70(unsigned char v)
{
    field_0C = v;
    if (v == 6) {
        char* a = (char*)field_08;
        char* b = *(char**)(a + 0xc);
        char* c = *(char**)(b + 0xa8);
        field_2C = *(int*)(c + 0xf8);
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
class U544EA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24s(); virtual void s25s(); virtual void s26s(); virtual void s27s();
    virtual void s28s(); virtual void s29s(); virtual void s30s(); virtual void s31s();
    virtual void s32s(); virtual void s33s();
    virtual void Load_88(int res, float amount);             // +0x88
    virtual void t035(); virtual void t036(); virtual void t037(); virtual void t038(); virtual void t039(); virtual void t040();
    virtual void t041(); virtual void t042(); virtual void t043(); virtual void t044(); virtual void t045(); virtual void t046();
    virtual void t047(); virtual void t048(); virtual void t049(); virtual void t050(); virtual void t051(); virtual void t052();
    virtual void t053(); virtual void t054(); virtual void t055(); virtual void t056(); virtual void t057(); virtual void t058();
    virtual void t059(); virtual void t060(); virtual void t061(); virtual void t062(); virtual void t063(); virtual void t064();
    virtual void t065(); virtual void t066(); virtual void t067(); virtual void t068(); virtual void t069(); virtual void t070();
    virtual void t071(); virtual void t072(); virtual void t073(); virtual void t074(); virtual void t075(); virtual void t076();
    virtual void t077(); virtual void t078(); virtual void t079(); virtual void t080(); virtual void t081(); virtual void t082();
    virtual void t083(); virtual void t084(); virtual void t085(); virtual void t086(); virtual void t087(); virtual void t088();
    virtual void t089(); virtual void t090(); virtual void t091(); virtual void t092(); virtual void t093(); virtual void t094();
    virtual void t095(); virtual void t096(); virtual void t097(); virtual void t098(); virtual void t099(); virtual void t100();
    virtual void t101(); virtual void t102(); virtual void t103(); virtual void t104(); virtual void t105(); virtual void t106();
    virtual void t107(); virtual void t108(); virtual void t109(); virtual void t110(); virtual void t111(); virtual void t112();
    virtual void t113(); virtual void t114(); virtual void t115(); virtual void t116(); virtual void t117(); virtual void t118();
    virtual void t119(); virtual void t120(); virtual void t121(); virtual void t122(); virtual void t123(); virtual void t124();
    virtual void t125(); virtual void t126(); virtual void t127(); virtual void t128(); virtual void t129(); virtual void t130();
    virtual void t131(); virtual void t132(); virtual void t133(); virtual void t134(); virtual void t135(); virtual void t136();
    virtual void t137(); virtual void t138(); virtual void t139(); virtual void t140(); virtual void t141(); virtual void t142();
    virtual void t143(); virtual void t144(); virtual void t145(); virtual void t146(); virtual void t147(); virtual void t148();
    virtual void t149(); virtual void t150(); virtual void t151(); virtual void t152(); virtual void t153(); virtual void t154();
    virtual void t155(); virtual void t156(); virtual void t157(); virtual void t158(); virtual void t159(); virtual void t160();
    virtual void t161(); virtual void t162(); virtual void t163(); virtual void t164(); virtual void t165(); virtual void t166();
    virtual void t167(); virtual void t168(); virtual void t169(); virtual void t170(); virtual void t171(); virtual void t172();
    virtual void t173(); virtual void t174(); virtual void t175(); virtual void t176(); virtual void t177(); virtual void t178();
    virtual void t179(); virtual void t180(); virtual void t181(); virtual void t182(); virtual void t183(); virtual void t184();
    virtual void t185(); virtual void t186(); virtual void t187(); virtual void t188(); virtual void t189(); virtual void t190();
    virtual void t191(); virtual void t192(); virtual void t193(); virtual void t194(); virtual void t195(); virtual void t196();
    virtual void t197(); virtual void t198(); virtual void t199(); virtual void t200(); virtual void t201(); virtual void t202();
    virtual void t203(); virtual void t204(); virtual void t205(); virtual void t206(); virtual void t207(); virtual void t208();
    virtual void t209(); virtual void t210(); virtual void t211(); virtual void t212(); virtual void t213(); virtual void t214();
    virtual void t215();
    virtual void Done_360();                                  // +0x360
    char pad_04[0x08 - 0x04];
    U544EA0Master* master_08;     // +0x08
    U544EA0Player* owner_0c;      // +0x0C
    char pad_10[0x30 - 0x10];
    float hp_30;                  // +0x30
    char pad_34[0x44 - 0x34];
    float carry_44;               // +0x44
    char pad_48[0x4c - 0x48];
    short res_4c;                 // +0x4C
};
class C_vt628998_544EA0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void SetCode_5C(int code);                        // +0x5C
    int pad_04;
    U544EA0Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x2c - 0x0d];
    float timer_2c;               // +0x2C
    char Update_544EA0();
};
MATCH_FUNC(0x544EA0)
char C_vt628998_544EA0::Update_544EA0()
{
    switch (state_0c) {
    case 13:
        SetCode_5C(1);
        return 3;
    case 6: {
        float rate;
        if (g_6645c4->field_9DC)
            rate = 1000.0f;
        else {
            U544EA0Unit* u = unit_08;
            rate = u->owner_0c->world_8c->dt_a8 * u->master_08->rate_104;
            float hp = u->master_08->hp_2a;
            if (hp > u->hp_30) {
                float r = u->hp_30 / hp;
                if (r < 0.5f)
                    r = 0.5f;
                rate *= r;
            }
        }
        timer_2c -= rate;
        if (timer_2c <= 0.0f) {
            U544EA0Unit* u = unit_08;
            float v = 0.0f;
            if (u->res_4c == 4)
                v = u->carry_44;
            u->Load_88(4, v + 5.0f);
            unit_08->Done_360();
            unit_08->owner_0c->AddAttr_78(4, 5.0f, 0);
            SetCode_5C(1);
            U544EA0Player* p = unit_08->owner_0c;
            if (p->id_9c == p->world_8c->viewed_94)
                g_6645c4->M_4222C0(0x13, 0, 0);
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
int C_vt628998::M_544FD0()
{
    Vat_5c(1);
    C544FD0* c = ((A544FD0*)field_08)->field_c->field_a8;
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
    if (field_0C == 1) {
        *pct = 100;
        return;
    }
    char* a = (char*)field_08;
    char* b = *(char**)(a + 0xc);
    char* c = *(char**)(b + 0xa8);
    float t = *(float*)(c + 0xf8);
    *pct = (short)((t - *(float*)&field_2C) / t * 100.0f);
}

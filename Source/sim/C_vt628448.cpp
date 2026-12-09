#include "C_vt628448.hpp"

#include "app/Tc4095A0.hpp"
// 0x540750 — three-argument constructor wrapper with type word 0x85.
extern char g_vt_628448;
class Sc540750 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc540750* Init_540750(int a1, int a2);
};
MATCH_FUNC(0x540750)
Sc540750* Sc540750::Init_540750(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628448;
    this->type_04 = 0x85;
    return this;
}

// 0x540790 — ctor (unit, target): base action 0x409600(unit, 1), vptr
// 0x628448, code 0x85; with a target, aim at it and clear the goal point.
#ifndef MATCHED_NATIVE
class T540790Action {
public:
    T540790Action(int unit, int a2);
    ~T540790Action();
    virtual void V0();
    void Hook_409AD0(int target);
    short code_04;                // +0x04
    short pad_06;
    char pad_08[0x20 - 0x08];
    float x_20, y_24, z_28;       // +0x20
};
class C_vt628448_540790 : public T540790Action {
public:
    C_vt628448_540790(int unit, int target);
};
MATCH_FUNC(0x540790)
C_vt628448_540790::C_vt628448_540790(int unit, int target)
    : T540790Action(unit, 1)
{
    code_04 = 0x85;
    if (target) {
        Hook_409AD0(target);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
    }
}
#endif

MATCH_FUNC(0x540800)
void C_vt628448::M_540800(unsigned char unused)
{
    (void)unused;
    if (field_10 != 0)
        Vat_5C(4);
    else
        Vat_5C(0xd);
}

// 0x540820 — vtable +0x5C: store the state; 4 / 100 queue a 0x44 move-to-
// object action (ctor 0x407460, range 2 / 0) on the +0x34 list (state 0xD
// when it cannot be built); 6 hands the target to the unit (slot +0x338),
// stops (state 1) and faces it (slot +0xAC).
#ifndef MATCHED_NATIVE
class T540820List { public: void Clear_4058C0(); void M_405F00(void* a); };
class T540820Obj {
public:
    virtual void a000(); virtual void a001(); virtual void a002(); virtual void a003(); virtual void a004(); virtual void a005();
    virtual void a006(); virtual void a007(); virtual void a008(); virtual void a009(); virtual void a010(); virtual void a011();
    virtual void a012(); virtual void a013(); virtual void a014(); virtual void a015(); virtual void a016(); virtual void a017();
    virtual void a018(); virtual void a019(); virtual void a020(); virtual void a021(); virtual void a022(); virtual void a023();
    virtual void a024(); virtual void a025(); virtual void a026(); virtual void a027(); virtual void a028(); virtual void a029();
    virtual void a030(); virtual void a031(); virtual void a032(); virtual void a033(); virtual void a034(); virtual void a035();
    virtual void a036(); virtual void a037(); virtual void a038(); virtual void a039(); virtual void a040(); virtual void a041();
    virtual void a042();
    virtual void Face_AC(T540820Obj* t, float x, float y, float z);   // +0xAC
    virtual void b044(); virtual void b045(); virtual void b046(); virtual void b047(); virtual void b048(); virtual void b049();
    virtual void b050(); virtual void b051(); virtual void b052(); virtual void b053(); virtual void b054(); virtual void b055();
    virtual void b056(); virtual void b057(); virtual void b058(); virtual void b059(); virtual void b060(); virtual void b061();
    virtual void b062(); virtual void b063(); virtual void b064(); virtual void b065(); virtual void b066(); virtual void b067();
    virtual void b068(); virtual void b069(); virtual void b070(); virtual void b071(); virtual void b072(); virtual void b073();
    virtual void b074(); virtual void b075(); virtual void b076(); virtual void b077(); virtual void b078(); virtual void b079();
    virtual void b080(); virtual void b081(); virtual void b082(); virtual void b083(); virtual void b084(); virtual void b085();
    virtual void b086(); virtual void b087(); virtual void b088(); virtual void b089(); virtual void b090(); virtual void b091();
    virtual void b092(); virtual void b093(); virtual void b094(); virtual void b095(); virtual void b096(); virtual void b097();
    virtual void b098(); virtual void b099(); virtual void b100(); virtual void b101(); virtual void b102(); virtual void b103();
    virtual void b104(); virtual void b105(); virtual void b106(); virtual void b107(); virtual void b108(); virtual void b109();
    virtual void b110(); virtual void b111(); virtual void b112(); virtual void b113(); virtual void b114(); virtual void b115();
    virtual void b116(); virtual void b117(); virtual void b118(); virtual void b119(); virtual void b120(); virtual void b121();
    virtual void b122(); virtual void b123(); virtual void b124(); virtual void b125(); virtual void b126(); virtual void b127();
    virtual void b128(); virtual void b129(); virtual void b130(); virtual void b131(); virtual void b132(); virtual void b133();
    virtual void b134(); virtual void b135(); virtual void b136(); virtual void b137(); virtual void b138(); virtual void b139();
    virtual void b140(); virtual void b141(); virtual void b142(); virtual void b143(); virtual void b144(); virtual void b145();
    virtual void b146(); virtual void b147(); virtual void b148(); virtual void b149(); virtual void b150(); virtual void b151();
    virtual void b152(); virtual void b153(); virtual void b154(); virtual void b155(); virtual void b156(); virtual void b157();
    virtual void b158(); virtual void b159(); virtual void b160(); virtual void b161(); virtual void b162(); virtual void b163();
    virtual void b164(); virtual void b165(); virtual void b166(); virtual void b167(); virtual void b168(); virtual void b169();
    virtual void b170(); virtual void b171(); virtual void b172(); virtual void b173(); virtual void b174(); virtual void b175();
    virtual void b176(); virtual void b177(); virtual void b178(); virtual void b179(); virtual void b180(); virtual void b181();
    virtual void b182(); virtual void b183(); virtual void b184(); virtual void b185(); virtual void b186(); virtual void b187();
    virtual void b188(); virtual void b189(); virtual void b190(); virtual void b191(); virtual void b192(); virtual void b193();
    virtual void b194(); virtual void b195(); virtual void b196(); virtual void b197(); virtual void b198(); virtual void b199();
    virtual void b200(); virtual void b201(); virtual void b202(); virtual void b203(); virtual void b204(); virtual void b205();
    virtual void Take_338(T540820Obj* t, T540820Obj* by);                          // +0x338
    char pad_04[0x38 - 0x04];
    float x_38, y_3c, z_40;       // +0x38
};
class T540820Move {
public:
    T540820Move(T540820Obj* unit, T540820Obj* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class C_vt628448_540820 {
public:
    virtual void s000(); virtual void s001(); virtual void s002(); virtual void s003(); virtual void s004(); virtual void s005();
    virtual void s006(); virtual void s007(); virtual void s008(); virtual void s009(); virtual void s010(); virtual void s011();
    virtual void s012(); virtual void s013(); virtual void s014(); virtual void s015(); virtual void s016(); virtual void s017();
    virtual void s018(); virtual void s019(); virtual void s020(); virtual void s021(); virtual void s022();
    virtual void SetState_5C(unsigned char s);                       // +0x5C
    int pad_04;
    T540820Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T540820Obj* target_10;        // +0x10
    char pad_14[0x34 - 0x14];
    T540820List* actions_34;      // +0x34
    int Get_540BD0();
    int Get_540BE0();
    void SetState_540820(unsigned char s);
};
MATCH_FUNC(0x540820)
void C_vt628448_540820::SetState_540820(unsigned char s)
{
    actions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 4: {
        T540820Move* a = new T540820Move(unit_08, target_10, 2.0f, Get_540BD0());
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        break;
    }
    case 6:
        unit_08->Take_338(target_10, unit_08);
        SetState_5C(1);
        unit_08->Face_AC(target_10, target_10->x_38, target_10->y_3c, target_10->z_40);
        break;
    case 100: {
        T540820Move* a = new T540820Move(unit_08, target_10, 0, Get_540BE0());
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        break;
    }
    }
}
#endif

// 0x5409A0 — vtable +0x28 update: drop a vanished / dead target; states
// 4 / 100 wait out a negative +0x2C delay, else follow the queued move's
// status (done -> 100 / 6, blocked -> retry in 0.5 s, failed -> 0xD).
// WIP: block placement only — the original keeps the shared `return 0` right
// after case 4's SetState(4) and merges the inner 3/4 and 5 blocks into case
// 100's copies; ours shares the return after inner case 1/2 (tried break vs
// return, if/else, inner case orders).
#ifndef MATCHED_NATIVE
class T5409A0World { public: char pad_00[0xa8]; float dt_a8; void* Get_5EA420(int id); };
class T5409A0Player { public: char pad_00[0x8c]; T5409A0World* world_8c; };
class T5409A0Obj { public: char pad_00[0x0c]; T5409A0Player* owner_0c; char pad_10[0x48 - 0x10]; unsigned char state_48; };
class T5409A0List {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                               // +0x10
};
class C_vt628448_5409A0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void SetTarget_54(void* t);                              // +0x54
    virtual void s22();
    virtual void SetState_5C(unsigned char s);                       // +0x5C
    int pad_04;
    T5409A0Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T5409A0Obj* target_10;        // +0x10
    int pad_14;
    int target_id_18;             // +0x18
    char pad_1c[0x2c - 0x1c];
    float timer_2c;               // +0x2C
    char pad_30[0x34 - 0x30];
    T5409A0List* actions_34;      // +0x34
    char Update_5409A0();
};
WIP_FUNC(0x5409A0)
char C_vt628448_5409A0::Update_5409A0()
{
    if (target_id_18 != -1 && !unit_08->owner_0c->world_8c->Get_5EA420(target_id_18))
        SetTarget_54(0);
    if (target_10 && target_10->state_48 >= 7)
        SetTarget_54(0);
    switch (state_0c) {
    case 4:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->dt_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                if (target_10)
                    SetState_5C(4);
                else
                    SetState_5C(0xd);
            }
        } else {
            switch (actions_34->Status_10()) {
            case 1:
            case 2:
                SetState_5C(100);
                return 0;
            case 3:
            case 4:
                timer_2c = -0.5f;
                return 0;
            case 5:
                SetTarget_54(0);
                SetState_5C(0xd);
                return 0;
            }
        }
        break;
    case 100:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->dt_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                if (target_10) {
                    SetState_5C(100);
                    return 0;
                }
                SetState_5C(0xd);
                return 0;
            }
        } else {
            switch (actions_34->Status_10()) {
            case 1:
            case 2:
                SetState_5C(6);
                return 0;
            case 3:
            case 4:
                timer_2c = -0.5f;
                return 0;
            case 5:
                SetTarget_54(0);
                SetState_5C(0xd);
                return 0;
            }
        }
        break;
    case 1:
        return 1;
    case 13:
        return 3;
    }
    return 0;
}
#endif

class S540BD0 {
public:
    char pad_00[8];
    int* field_8;
    int Get_540BD0();
};
MATCH_FUNC(0x540BD0)
int S540BD0::Get_540BD0()
{
    int* p = *(int**)((char*)field_8 + 8);
    return *(int*)((char*)p + 0xc8);
}

// 0x540BE0 — choose between a fallback and a table value using a signed index.
class S540BE0 {
public:
    char pad_00[8];
    int* field_08;                // self[2]
    int Get_540BE0();
};
MATCH_FUNC(0x540BE0)
int S540BE0::Get_540BE0()
{
    int* v1 = this->field_08;
    int* v2 = *(int**)((char*)v1 + 8);
    int v3 = *(int*)((char*)v2 + 428);
    if (v3 >= 0) {
        int* v4 = *(int**)((char*)*(int**)((char*)v1 + 12) + 140);
        int* v5 = *(int**)((char*)v4 + 68);
        return *(int*)((char*)v5 + 4 * v3);
    }
    return *(int*)((char*)v2 + 200);
}

// C_vt6287CC — see C_vt6287CC.hpp.
#include "C_vt6287CC.hpp"

#include "app/Tc4095A0.hpp"
// 0x542A50 — three-argument constructor wrapper with type word 0x69.
extern char g_vt_6287CC;
MATCH_FUNC(0x542A50)
C_vt6287CC* C_vt6287CC::Init_542A50(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_6287CC;
    this->type_04 = 0x69;
    return this;
}

// 0x542A80 — ctor (unit, type, target): base action 0x409600(unit, 1), vptr
// 0x6287CC, code 0x69; aims at the target and takes its position as goal.
#ifndef MATCHED_NATIVE
class T542A80Target {
public:
    char pad_00[0x38];
    float x_38, y_3c, z_40;       // +0x38
};
class T542A80Action {
public:
    T542A80Action(int unit, int a2);
    ~T542A80Action();
    virtual void V0();
    void Hook_409AD0(T542A80Target* target);
    short code_04;                // +0x04
    short pad_06;
    char pad_08[0x20 - 0x08];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    int type_30;                  // +0x30
};
class C_vt6287CC_542A80 : public T542A80Action {
public:
    C_vt6287CC_542A80(int unit, int type, T542A80Target* target);
};
MATCH_FUNC(0x542A80)
C_vt6287CC_542A80::C_vt6287CC_542A80(int unit, int type, T542A80Target* target)
    : T542A80Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x69;
    Hook_409AD0(target);
    x_20 = target->x_38;
    y_24 = target->y_3c;
    z_28 = target->z_40;
}
#endif

extern void __stdcall sub_409600(int a1, int a2);
// 0x542B00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6287CCf;
class Sc542B00 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc542B00* Init_542B00(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x542B00)
Sc542B00* Sc542B00::Init_542B00(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_6287CCf;
    this->type_04 = 0x69;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

// 0x542B40 — vtable +0x1C: no target -> code 3; a target of class 0x15 / 2 /
// 0x14 / 0x16 / 0x35 keeps the code, anything else -> code 4.
#include "sim/TActionView.hpp"
class C_vt6287CC_542B40 : public TActView {
public:
    void M_542B40(char a);
    int M_543160(TActUnit* t, float x, float y, float z);
};
MATCH_FUNC(0x542B40)
void C_vt6287CC_542B40::M_542B40(char a)
{
    if (target_10) {
        short c = target_10->master_08->class_16;
        if (c != 0x15 && c != 2 && c != 0x14 && c != 0x16 && c != 0x35)
            SetCode_5C(4);
    } else
        SetCode_5C(3);
}

// 0x542B80 — vtable +0x5C: store the state; 3 plays the work sound and,
// like 2, idles the unit (slot +0x40); 11 / 4 queue a 0x44 move to the goal
// point (0x4073F0) / to the target (0x407460, range from player attribute
// 0x5A or 0.1) on the +0x34 list (state 0xD when it cannot be built); 6 / 7
// set the unit's task from the type (+0x34 / +0x38) and 7 pings +0x44.
#ifndef MATCHED_NATIVE
class T542B80List { public: void Clear_4058C0(); void M_405F00(void* a); };
class T542B80Res { public: char pad_000[0x168]; float range_168; };
class T542B80Player { public: char pad_00[0xa8]; T542B80Res* res_a8; };
class T542B80Master { public: char pad_00[0x18]; int task_18; };
class T542B80Obj {
public:
    virtual void a000(); virtual void a001(); virtual void a002(); virtual void a003(); virtual void a004(); virtual void a005();
    virtual void a006(); virtual void a007(); virtual void a008(); virtual void a009(); virtual void a010(); virtual void a011();
    virtual void a012(); virtual void a013(); virtual void a014(); virtual void a015();
    virtual void SetTask_40(int task);                               // +0x40
    virtual void b017(); virtual void b018(); virtual void b019(); virtual void b020(); virtual void b021(); virtual void b022();
    virtual void b023(); virtual void b024(); virtual void b025(); virtual void b026(); virtual void b027(); virtual void b028();
    virtual void b029(); virtual void b030(); virtual void b031(); virtual void b032(); virtual void b033(); virtual void b034();
    virtual void b035(); virtual void b036(); virtual void b037(); virtual void b038(); virtual void b039(); virtual void b040();
    virtual void b041(); virtual void b042(); virtual void b043(); virtual void b044(); virtual void b045(); virtual void b046();
    virtual void b047(); virtual void b048(); virtual void b049(); virtual void b050(); virtual void b051(); virtual void b052();
    virtual void b053(); virtual void b054(); virtual void b055(); virtual void b056(); virtual void b057(); virtual void b058();
    virtual void b059(); virtual void b060(); virtual void b061(); virtual void b062(); virtual void b063(); virtual void b064();
    virtual void b065(); virtual void b066(); virtual void b067(); virtual void b068(); virtual void b069(); virtual void b070();
    virtual void b071(); virtual void b072(); virtual void b073(); virtual void b074(); virtual void b075(); virtual void b076();
    virtual void b077(); virtual void b078(); virtual void b079(); virtual void b080(); virtual void b081(); virtual void b082();
    virtual void b083(); virtual void b084(); virtual void b085(); virtual void b086(); virtual void b087(); virtual void b088();
    virtual void b089(); virtual void b090(); virtual void b091();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    int id_04;                    // +0x04
    T542B80Master* master_08;     // +0x08
    T542B80Player* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
};
class T542B80Ping { public: void M_51FF10(int a1, int a2, int a3, int a4, int a5); };
class T542B80Type {
public:
    char pad_00[0x34];
    int task_34;                  // +0x34
    int task_38;                  // +0x38
    char pad_3c[0x44 - 0x3c];
    T542B80Ping* ping_44;         // +0x44
};
class T542B80Move3 {
public:
    T542B80Move3(T542B80Obj* unit, float x, float y, float z, int a5, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T542B80Move {
public:
    T542B80Move(T542B80Obj* unit, T542B80Obj* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
MATCH_FUNC(0x542B80)
void C_vt6287CC::SetState_542B80(unsigned char s)
{
    actions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x202, 0x25b, 0, 0);
    case 2:
        unit_08->SetTask_40(unit_08->master_08->task_18);
        return;
    case 11: {
        T542B80Move3* a = new T542B80Move3(unit_08, x_20, y_24, z_28, 0, type_30->task_34);
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        return;
    }
    case 4: {
        x_20 = target_10->x_38;
        y_24 = target_10->y_3c;
        z_28 = target_10->z_40;
        float range = 0.1f;
        T542B80Res* r = unit_08->owner_0c->res_a8;
        if (r->range_168 != 0.0f)
            range = r->range_168;
        T542B80Move* a = new T542B80Move(unit_08, target_10, range, type_30->task_34);
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        actions_34->M_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 6:
        x_20 = target_10->x_38;
        y_24 = target_10->y_3c;
        z_28 = target_10->z_40;
        unit_08->SetTask_40(type_30->task_34);
        return;
    case 7:
        unit_08->SetTask_40(type_30->task_38);
        if (type_30->ping_44)
            type_30->ping_44->M_51FF10(1, 0, 0, -1, -1);
        return;
    }
}
#endif

// 0x542E00 — vtable +0x28 update: drop a vanished target (state 3), a
// vanished +0x1C target, a target not in state 2 or below half (+0x30 < 0.5);
// a target of a non-allied player stops the unit (state 1, report
// 0x1FB/0x25B, ret 4). 11 / 4 follow the move (done -> 3 / 6, blocked -> 0xB,
// failed -> 0xD); 6 waits for reach (-> 7); 7 re-aims when the target moved
// and is close (0.1 or player attribute 0x5A, or 0.5), then works it by
// world dt * type rate * +0x30 rate * attribute 0x59 (slot +0x94: 1 done ->
// 3, 2 full -> report, state 2). 13 reports 0x1F9/0x25B, state 2, ret 3.
#ifndef MATCHED_NATIVE
class T542E00Obj;
class T542E00World { public: char pad_00[0xa8]; float dt_a8; T542E00Obj* Get_5EA420(int id); };
class T542E00Res { public: char pad_000[0x164]; float rate_164; float range_168; };
class T542E00Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c(); virtual void p010(); virtual void p014(); virtual void p018(); virtual int Ally_1C(int player);   // +0x1C 
    char pad_04[0x8c - 0x04];
    T542E00World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    char pad_a0[0xa8 - 0xa0];
    T542E00Res* res_a8;           // +0xA8
};
class T542E00Master { public: char pad_00[0x104]; float rate_104; };
class T542E00Obj {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090();
    virtual char Work_94(float amount);   // +0x94
    virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4(); virtual void v0a8(); virtual void v0ac();
    virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc(); virtual void v0c0(); virtual void v0c4();
    virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4(); virtual void v0d8(); virtual void v0dc();
    virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec(); virtual void v0f0(); virtual void v0f4();
    virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10c();
    virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c(); virtual void v120(); virtual void v124();
    virtual void v128(); virtual void v12c(); virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13c();
    virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c(); virtual void v150(); virtual void v154();
    virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164(); virtual void v168(); virtual void v16c();
    virtual void Notify_170(int a, int b, int ev, int c, int d, int e);   // +0x170
    virtual void v174(); virtual void v178(); virtual void v17c(); virtual void v180(); virtual void v184(); virtual void v188();
    virtual void v18c(); virtual void v190(); virtual void v194(); virtual void v198(); virtual void v19c(); virtual void v1a0();
    virtual void v1a4(); virtual void v1a8(); virtual void v1ac(); virtual void v1b0(); virtual void v1b4(); virtual void v1b8();
    virtual void v1bc(); virtual void v1c0(); virtual void v1c4(); virtual void v1c8(); virtual void v1cc(); virtual void v1d0();
    virtual void v1d4(); virtual void v1d8(); virtual void v1dc(); virtual void v1e0(); virtual void v1e4(); virtual void v1e8();
    virtual void v1ec(); virtual void v1f0(); virtual void v1f4(); virtual void v1f8(); virtual void v1fc(); virtual void v200();
    virtual void v204(); virtual void v208(); virtual void v20c(); virtual void v210(); virtual void v214(); virtual void v218();
    virtual void v21c(); virtual void v220(); virtual void v224(); virtual void v228(); virtual void v22c(); virtual void v230();
    virtual void v234(); virtual void v238(); virtual void v23c(); virtual void v240(); virtual void v244(); virtual void v248();
    virtual void v24c(); virtual void v250(); virtual void v254(); virtual void v258(); virtual void v25c(); virtual void v260();
    virtual void v264(); virtual void v268(); virtual void v26c(); virtual void v270(); virtual void v274(); virtual void v278();
    virtual void v27c(); virtual void v280(); virtual void v284(); virtual void v288(); virtual void v28c(); virtual void v290();
    virtual void v294(); virtual void v298(); virtual void v29c(); virtual void v2a0(); virtual void v2a4(); virtual void v2a8();
    virtual void v2ac(); virtual void v2b0(); virtual void v2b4(); virtual void v2b8(); virtual void v2bc(); virtual void v2c0();
    virtual void v2c4(); virtual void v2c8(); virtual void v2cc(); virtual void v2d0(); virtual void v2d4(); virtual void v2d8();
    virtual void v2dc(); virtual void v2e0(); virtual void v2e4(); virtual void v2e8(); virtual void v2ec();
    virtual char Reach_2F0(T542E00Obj* t, int a2, int a3);   // +0x2F0
    int id_04;                    // +0x04
    T542E00Master* master_08;     // +0x08
    T542E00Player* player_0c;     // +0x0C
    char pad_10[0x30 - 0x10];
    float hp_30;                  // +0x30
    char pad_34[0x38 - 0x34];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48
    float Dist_52B460(T542E00Obj* o);
};
class T542E00Type { public: char pad_00[0x1c]; float rate_1c; };
class T542E00List {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                     // +0x10
};
class C_vt6287CC_542E00 {
public:
    virtual void s000(); virtual void s001(); virtual void s002(); virtual void s003(); virtual void s004(); virtual void s005();
    virtual void s006(); virtual void s007(); virtual void s008(); virtual void s009(); virtual void s010(); virtual void s011();
    virtual void s012(); virtual void s013(); virtual void s014(); virtual void s015(); virtual void s016(); virtual void s017();
    virtual void s018(); virtual void s019(); virtual void s020();
    virtual void SetTarget_54(T542E00Obj* t);              // +0x54
    virtual void SetTarget2_58(T542E00Obj* t);             // +0x58
    virtual void SetState_5C(unsigned char s);             // +0x5C
    int pad_04;
    T542E00Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T542E00Obj* target_10;        // +0x10
    int pad_14;
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    T542E00Type* type_30;         // +0x30
    T542E00List* actions_34;      // +0x34
    char Update_542E00();
};
MATCH_FUNC(0x542E00)
char C_vt6287CC_542E00::Update_542E00()
{
    if (target_id_18 != -1 && !unit_08->player_0c->world_8c->Get_5EA420(target_id_18)) {
        SetTarget_54(0);
        SetState_5C(3);
        return 0;
    }
    if (target2_id_1c != -1 && !unit_08->player_0c->world_8c->Get_5EA420(target2_id_1c))
        SetTarget2_58(0);
    if (target_10 && (target_10->state_48 != 2 || target_10->hp_30 < 0.5f)) {
        SetTarget_54(0);
        SetState_5C(3);
        return 0;
    }
    if (target_10 && !unit_08->player_0c->Ally_1C(target_10->player_0c->id_9c)) {
        SetState_5C(1);
        unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1fb, 0x25b, 0, 0);
        return 4;
    }
    switch (state_0c) {
    case 11:
        switch (actions_34->Status_10()) {
        case 4:
            SetTarget_54(0);
            SetState_5C(0xb);
            break;
        case 1:
        case 2:
        case 5:
            SetState_5C(3);
            break;
        case 3:
            SetState_5C(0xd);
            break;
        }
        break;
    case 4:
        switch (actions_34->Status_10()) {
        case 4:
        case 5:
            SetTarget_54(0);
            SetState_5C(0xb);
            break;
        case 3:
            SetState_5C(0xd);
            break;
        case 1:
        case 2:
            SetState_5C(6);
            break;
        }
        break;
    case 6:
        if (!target_10) {
            SetState_5C(3);
            break;
        }
        if (unit_08->Reach_2F0(target_10, 0, 0))
            SetState_5C(7);
        break;
    case 7: {
        T542E00Obj* t = target_10;
        if (!t) {
            SetState_5C(3);
            break;
        }
        if (t->x_38 != x_20 || y_24 != t->y_3c) {
            float d = unit_08->Dist_52B460(t);
            float r = 0.1f;
            if (unit_08->player_0c->res_a8->range_168 != 0.0f)
                r = unit_08->player_0c->res_a8->range_168;
            if (d > r && d > 0.5) {
                SetState_5C(3);
                break;
            }
            x_20 = target_10->x_38;
            y_24 = target_10->y_3c;
            z_28 = target_10->z_40;
            unit_08->Reach_2F0(target_10, 0, 0);
        }
        float amount = unit_08->player_0c->world_8c->dt_a8 * unit_08->master_08->rate_104 * type_30->rate_1c;
        float m = unit_08->player_0c->res_a8->rate_164;
        if (m > 0.0f)
            amount *= m;
        char r = target_10->Work_94(amount);
        if (r == 1) {
            SetState_5C(3);
            break;
        }
        if (r == 2) {
            unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1fb, 0x25b, 0, 0);
            SetState_5C(2);
        }
        break;
    }
    case 1:
        return 1;
    case 13:
        unit_08->Notify_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x25b, 0, 0);
        SetState_5C(2);
        return 3;
    }
    return 0;
}
#endif

// 0x543160 — vtable +0x34: follow target t (kept when already moving to it
// in state 4/6/7): aim at its position, then vtable +0x1C(1).
MATCH_FUNC(0x543160)
int C_vt6287CC_542B40::M_543160(TActUnit* t, float x, float y, float z)
{
    if (t) {
        if (t == target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        SetTarget_54(t);
        x_20 = t->x_38;
        y_24 = t->y_3c;
        z_28 = t->z_40;
        Slot_1C(1);
        return 1;
    }
    return 0;
}

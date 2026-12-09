// C_vt6287CC — see C_vt6287CC.hpp.
#include "C_vt6287CC.hpp"

#include "app/Tc4095A0.hpp"
// 0x542A50 — three-argument constructor wrapper with type word 0x69.
extern char g_vt_6287CC;
class Sc542A50 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc542A50* Init_542A50(int a1, int a2);
};
MATCH_FUNC(0x542A50)
Sc542A50* Sc542A50::Init_542A50(int a1, int a2)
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
class C_vt6287CC_542B80 {
public:
    virtual void s000(); virtual void s001(); virtual void s002(); virtual void s003(); virtual void s004(); virtual void s005();
    virtual void s006(); virtual void s007(); virtual void s008(); virtual void s009(); virtual void s010(); virtual void s011();
    virtual void s012(); virtual void s013(); virtual void s014(); virtual void s015(); virtual void s016(); virtual void s017();
    virtual void s018(); virtual void s019(); virtual void s020(); virtual void s021(); virtual void s022();
    virtual void SetState_5C(unsigned char s);                       // +0x5C
    int pad_04;
    T542B80Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T542B80Obj* target_10;        // +0x10
    char pad_14[0x20 - 0x14];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    T542B80Type* type_30;         // +0x30
    T542B80List* actions_34;      // +0x34
    void SetState_542B80(unsigned char s);
};
MATCH_FUNC(0x542B80)
void C_vt6287CC_542B80::SetState_542B80(unsigned char s)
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

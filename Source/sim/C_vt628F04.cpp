#include "C_vt628F04.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td548720 {
public:
    void Other_548720();
};

// 0x53DA60 — helper call then three-argument call on the subobject at +0x40.
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"

// 0x548810 — helper then appends at +0x40 (size 1) and +0x44 (size 4).
extern void __stdcall sub_409600(int a1, int a2);

// 0x5486D0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628F04f;

// 0x5485A0 / 0x548640 — ctors (saved game / unit, target, target object):
// base action 0x4095A0 / 0x409600, vptr 0x628F04, code 0x6A. +0x44 holds a
// claim on a resource object (its +0x194 user count, released by the dtor).
#ifndef MATCHED_NATIVE
#define T5485A0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
class T5485A0Obj;
class T5485A0Master { public: char pad_00[0x10]; short id_10; char pad_12[4]; short class_16; };
class T5485A0Act { public: float X_409DE0(); float Y_409DF0(); };
class T5485A0Link { public: T5485A0Act* Get_406170(); };
class T5485A0List { public: int pad_00; T5485A0Obj** items_04; int count_08; };
class T5485A0Player { public: char pad_00[0x78]; T5485A0List* objects_78; };
class T5485A0Obj {
public:
    T5485A0_P4(a0) T5485A0_P4(a1) T5485A0_P4(a2) T5485A0_P4(a3) T5485A0_P4(a4) T5485A0_P4(a5) T5485A0_P4(a6)
    T5485A0_P4(a7) T5485A0_P4(a8) T5485A0_P4(a9) T5485A0_P4(a10) T5485A0_P4(a11) T5485A0_P4(a12)
    virtual void ax0();
    virtual void ax1();
    virtual T5485A0Obj* Target_D8();                  // +0xD8
    T5485A0_P4(b0) T5485A0_P4(b1) T5485A0_P4(b2) T5485A0_P4(b3) T5485A0_P4(b4) T5485A0_P4(b5) T5485A0_P4(b6)
    virtual void bx0();
    virtual unsigned char State_150();                // +0x150
    T5485A0_P4(c0) T5485A0_P4(c1)
    virtual void cx0();
    virtual void cx1();
    virtual void SetGoal_17C(float x, float y, float z, int a4, int a5, int a6); // +0x17C
    T5485A0_P4(d0) T5485A0_P4(d1) T5485A0_P4(d2) T5485A0_P4(d3) T5485A0_P4(d4)
    virtual void dx0();
    virtual void dx1();
    virtual void dx2();
    virtual int FindSpot_1DC(int* from, int* to, int* out, int a4, int a5, int a6); // +0x1DC
    int id_04;
    T5485A0Master* master_08;     // +0x08
    T5485A0Player* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x130 - 0x44];
    T5485A0Link* link_130;        // +0x130
    unsigned char b134;           // +0x134
};
class T5485A0Res {
public:
    char pad_00[0x194];
    unsigned char users_194;      // +0x194
};
class T5485A0Action {
public:
    T5485A0Action(int unit, int a2);
    T5485A0Action(int file, int unit, int a3);
    ~T5485A0Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T5485A0Obj* unit_08;          // +0x08
    char pad_0c[4];
    T5485A0Obj* target_10;        // +0x10
    char pad_14[0x20 - 0x14];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    char pad_2c[4];
    int target_30;                // +0x30
    char pad_34[0x40 - 0x34];
    unsigned char b40;            // +0x40
    char pad_41[3];
    int f44;                      // +0x44
    int Load_548790(int file, int unit);
    T5485A0Res* Res_53E790();
    void SetTarget_549260(T5485A0Obj* obj);
    void Aim_5490C0();
};
class C_vt628F04_5485A0 : public T5485A0Action {
public:
    C_vt628F04_5485A0(int file, int unit, int load);
};
MATCH_FUNC(0x5485A0)
C_vt628F04_5485A0::C_vt628F04_5485A0(int file, int unit, int load)
    : T5485A0Action(file, unit, 0)
{
    f44 = 0;
    if (load)
        Load_548790(file, unit);
    code_04 = 0x6a;
}
#endif
MATCH_FUNC(0x548620)
C_vt628F04* C_vt628F04::D_548620(int flags)
{
    ((Td548720*)this)->Other_548720();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
class C_vt628F04_548640 : public T5485A0Action {
public:
    C_vt628F04_548640(int unit, int target, T5485A0Obj* obj);
};
MATCH_FUNC(0x548640)
C_vt628F04_548640::C_vt628F04_548640(int unit, int target, T5485A0Obj* obj)
    : T5485A0Action(unit, 1)
{
    target_30 = target;
    code_04 = 0x6a;
    b40 = 0;
    f44 = 0;
    SetTarget_549260(obj);
    if (obj) {
        x_20 = obj->x_38;
        y_24 = obj->y_3c;
        z_28 = obj->z_40;
        Aim_5490C0();
    }
}
#endif
MATCH_FUNC(0x5486D0)
C_vt628F04* C_vt628F04::Init_5486D0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_628F04f;
    this->type_04 = 0x6a;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_44 = 0;
    this->byte_40 = 0;
    this->field_28 = a5;
    return this;
}
// 0x548720 — dtor: release the resource claim at +0x44, then the base
// action dtor 0x409630.
#ifndef MATCHED_NATIVE
class C_vt628F04_548720 : public T5485A0Action {
public:
    ~C_vt628F04_548720();
};
MATCH_FUNC(0x548720)
C_vt628F04_548720::~C_vt628F04_548720()
{
    if (f44) {
        T5485A0Res* r = Res_53E790();
        if (r)
            r->users_194--;
        f44 = 0;
    }
}
#endif
// 0x548790 — load: base action load 0x409660, then the +0x40 flag (data
// version >= 6.5) and the +0x44 claim (>= 10.47); older files clear them.
#ifndef MATCHED_NATIVE
extern float g_6611fc;                // data file version
extern int __cdecl sub_4BE980(int file, void* buf, int len);
class T548790Base { public: int Load_409660(int file, int unit); };
MATCH_FUNC(0x548790)
int T5485A0Action::Load_548790(int file, int unit)
{
    int r = ((T548790Base*)this)->Load_409660(file, unit);
    if (g_6611fc >= 6.5f)
        sub_4BE980(file, &b40, 1);
    else
        b40 = 0;
    if (g_6611fc >= 10.47f)
        sub_4BE980(file, &f44, 4);
    else
        f44 = 0;
    return r;
}
#endif
MATCH_FUNC(0x548810)
void C_vt628F04::M_548810(int a1)
{
    ((Ta4098D0*)this)->Other_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 1);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

MATCH_FUNC(0x548840)
void C_vt628F04::M_548840(unsigned char v)
{
    if (v != 0 && field_10 != 0)
        Vat_5C(4);
    else
        Vat_5C(3);
}

// 0x548870 — vtable +0x5C: release the resource claim (+0x44), store the
// state; 3 / 1 play the work sound (0x202 / 0x1FA unless +0x3C) and, like 2,
// idle the unit; 11 / 4 queue a 0x44 move to the goal point (0x4073F0) / the
// target (0x407460, range = master +0x134); 10 re-aims a dock-class target
// (class 20-22, 2, 53) whose +0x134 matches +0x40; 6 / 7 set the type's
// work task (+0x34 / +0x38), 7 pings +0x44 and claims the resource.
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#include "sim/C_vt62C1E0.hpp"
#define T548870_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
class T548870List { public: void Clear_4058C0(); void M_405F00(void* a); };
class T548870Master {
public:
    char pad_00[0x16];
    short class_16;               // +0x16
    int task_18;                  // +0x18
    char pad_1c[0x134 - 0x1c];
    float range_134;              // +0x134
};
class T548870Res { public: char pad_00[0x194]; unsigned char users_194; };
class T548870Ping { public: void M_51FF10(int a1, int a2, int a3, int a4, int a5); };
class T548870Type {
public:
    char pad_00[0x34];
    int task_34;                  // +0x34
    int task_38;                  // +0x38
    char pad_3c[0x44 - 0x3c];
    T548870Ping* ping_44;         // +0x44
};
class T548870Obj {
public:
    T548870_P4(a0) T548870_P4(a1) T548870_P4(a2) T548870_P4(a3)
    virtual void SetTask_40(int task);                        // +0x40
    T548870_P4(b0) T548870_P4(b1) T548870_P4(b2) T548870_P4(b3) T548870_P4(b4) T548870_P4(b5)
    T548870_P4(b6) T548870_P4(b7) T548870_P4(b8) T548870_P4(b9) T548870_P4(b10) T548870_P4(b11)
    T548870_P4(b12) T548870_P4(b13) T548870_P4(b14) T548870_P4(b15) T548870_P4(b16) T548870_P4(b17)

    virtual void bx0(); virtual void bx1(); virtual void bx2();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    virtual void cx0(); virtual void cx1();
    virtual void SetGoal_17C(float x, float y, float z, int a4, int a5, int a6); // +0x17C
    int id_04;                    // +0x04
    T548870Master* master_08;     // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x134 - 0x44];
    unsigned char b134;           // +0x134
};
class T548870Move {
public:
    T548870Move(T548870Obj* unit, T548870Obj* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T548870Move3 {
public:
    T548870Move3(T548870Obj* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class C_vt628F04_548870 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void SetTarget_54(T548870Obj* t);                 // +0x54
    virtual void SetTarget2_58(T548870Obj* t);                // +0x58
    virtual void SetState_5C(unsigned char s);                // +0x5C
    short code_04;
    short pad_06;
    T548870Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T548870Obj* target_10;        // +0x10
    char pad_14[0x20 - 0x14];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    float timer_2c;               // +0x2C
    T548870Type* type_30;         // +0x30
    T548870List* actions_34;      // +0x34
    char pad_38[4];
    unsigned char quiet_3c;       // +0x3C
    char pad_3d[3];
    unsigned char b40;            // +0x40
    char pad_41[3];
    int f44;                      // +0x44
    T548870Res* Res_53E790();
    void SetState_548870(unsigned char s);
};
MATCH_FUNC(0x548870)
void C_vt628F04_548870::SetState_548870(unsigned char s)
{
    if (f44) {
        T548870Res* r = Res_53E790();
        if (r)
            r->users_194--;
        f44 = 0;
    }
    actions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x202, 0x26a, 0, 0);
        unit_08->SetTask_40(unit_08->master_08->task_18);
        return;
    case 11: {
        T548870Move3* a = new T548870Move3(unit_08, x_20, y_24, z_28, 0, type_30->task_34);
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        return;
    }
    case 4: {
        if (target_10) {
            x_20 = target_10->x_38;
            y_24 = target_10->y_3c;
            z_28 = target_10->z_40;
        }
        T548870Move* a = new T548870Move(unit_08, target_10, unit_08->master_08->range_134, type_30->task_34);
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        actions_34->M_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 10: {
        unit_08->SetTask_40(unit_08->master_08->task_18);
        timer_2c = 1.0f;
        T548870Obj* t = target_10;
        if (!t)
            return;
        short k = t->master_08->class_16;
        if ((k == 0x14 || k == 0x15 || k == 0x16 || k == 2 || k == 0x35) && t->b134 == b40) {
            T548870Obj* u = unit_08;
            t->SetGoal_17C(u->x_38, u->y_3c, u->z_40, 0, 1, 0);
        }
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
        if (!f44) {
            T548870Res* r = Res_53E790();
            if (r) {
                r->users_194++;
                f44 = 1;
            }
        }
        return;
    case 1:
        SetTarget_54(0);
        if (!quiet_3c)
            unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x1fa, 0x26a, 0, 0);
    case 2:
        unit_08->SetTask_40(unit_08->master_08->task_18);
        return;
    }
}

// 0x548BC0 — vtable +0x28 update (twin of 0x542E00): drop a vanished, dead,
// below-half or hostile (non-gaia) target (state 1); 11 / 4 follow the move,
// 4 then compares the target distance - 2 (kept in 0x7409D8) with 0.1 (6 at
// the target, else 10); 6 waits for reach (7); 7 works the target by world
// dt * master rate * type rate, shared by the +0x194 users (kind 0x46 / 0x50
// via slot +0x370, else +0x94), full -> report 0x6B, state 2; 10 waits 1 s
// then re-checks the distance. 13 plays 0x1F9, state 2, ret 3.
// WIP: 13 byte misses, only two if-arm orders: in case 4 (1/2/3) and case 10
// the original falls into SetState(6) and jumps to SetState(10) / timer = 1
// (ours the reverse). `<=` in case 4 alone fixes it, but in case 10 it makes
// SP5 cross-jump the two SetState(6) tails. Matches the 0x46/0x50 arms only
// after 0x548870 in this TU (the FPO/SIB size estimate).
#define T548BC0_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
extern float g_7409d8;
class T548BC0Obj;
class T548BC0World { public: char pad_00[0xa8]; float dt_a8; T548BC0Obj* Get_5EA420(int id); };
class T548BC0Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c();
    virtual void p010(); virtual void p014(); virtual void p018();
    virtual int Ally_1C(int player);                          // +0x1C
    char pad_04[0x8c - 0x04];
    T548BC0World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
};
class T548BC0Master { public: char pad_00[4]; unsigned char kind_04; char pad_05[0x104 - 5]; float rate_104; };
class T548BC0Res { public: char pad_00[0x194]; unsigned char users_194; };
class T548BC0Obj {
public:
    T548BC0_P4(a0) T548BC0_P4(a1) T548BC0_P4(a2) T548BC0_P4(a3) T548BC0_P4(a4) T548BC0_P4(a5)
    T548BC0_P4(a6) T548BC0_P4(a7) T548BC0_P4(a8)
    virtual void ax0();
    virtual char Work_94(float amount);                       // +0x94
    T548BC0_P4(b0) T548BC0_P4(b1) T548BC0_P4(b2) T548BC0_P4(b3) T548BC0_P4(b4) T548BC0_P4(b5)
    T548BC0_P4(b6) T548BC0_P4(b7) T548BC0_P4(b8) T548BC0_P4(b9) T548BC0_P4(b10) T548BC0_P4(b11)
    T548BC0_P4(b14)
    virtual void bx0(); virtual void bx1();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    T548BC0_P4(c0) T548BC0_P4(c1) T548BC0_P4(c2) T548BC0_P4(c3) T548BC0_P4(c4) T548BC0_P4(c5)
    T548BC0_P4(c6) T548BC0_P4(c7) T548BC0_P4(c8) T548BC0_P4(c9) T548BC0_P4(c10) T548BC0_P4(c11)
    T548BC0_P4(c12) T548BC0_P4(c13) T548BC0_P4(c14) T548BC0_P4(c15) T548BC0_P4(c16) T548BC0_P4(c17)
    T548BC0_P4(c18) T548BC0_P4(c19) T548BC0_P4(c20) T548BC0_P4(c21) T548BC0_P4(c22)
    virtual void cx0(); virtual void cx1(); virtual void cx2();
    virtual char Reach_2F0(T548BC0Obj* t, int a2, int a3);    // +0x2F0
    T548BC0_P4(d0) T548BC0_P4(d1) T548BC0_P4(d2) T548BC0_P4(d3) T548BC0_P4(d4) T548BC0_P4(d5)
    T548BC0_P4(d6)
    virtual void dx0(); virtual void dx1(); virtual void dx2();
    virtual char Gather_370(float amount, T548BC0Player* pl, int a3); // +0x370
    int id_04;                    // +0x04
    T548BC0Master* master_08;     // +0x08
    T548BC0Player* player_0c;     // +0x0C
    char pad_10[0x30 - 0x10];
    float hp_30;                  // +0x30
    char pad_34[0x38 - 0x34];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48
    float Dist_52B460(T548BC0Obj* o);
};
class T548BC0Type { public: char pad_00[0x1c]; float rate_1c; };
class T548BC0List {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                        // +0x10
};
class C_vt628F04_548BC0 {
public:
    virtual void s000(); virtual void s001(); virtual void s002(); virtual void s003(); virtual void s004(); virtual void s005();
    virtual void s006(); virtual void s007(); virtual void s008(); virtual void s009(); virtual void s010(); virtual void s011();
    virtual void s012(); virtual void s013(); virtual void s014(); virtual void s015(); virtual void s016(); virtual void s017();
    virtual void s018(); virtual void s019(); virtual void s020();
    virtual void SetTarget_54(T548BC0Obj* t);                 // +0x54
    virtual void SetTarget2_58(T548BC0Obj* t);                // +0x58
    virtual void SetState_5C(unsigned char s);                // +0x5C
    int pad_04;
    T548BC0Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T548BC0Obj* target_10;        // +0x10
    int pad_14;
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    float x_20, y_24, z_28;       // +0x20
    float timer_2c;               // +0x2C
    T548BC0Type* type_30;         // +0x30
    T548BC0List* actions_34;      // +0x34
    T548BC0Res* Res_53E790();
    char Update_548BC0();
};
WIP_FUNC(0x548BC0)
char C_vt628F04_548BC0::Update_548BC0()
{
    if (target_id_18 != -1 && !unit_08->player_0c->world_8c->Get_5EA420(target_id_18)) {
        SetTarget_54(0);
        SetState_5C(1);
        return 0;
    }
    if (target2_id_1c != -1 && !unit_08->player_0c->world_8c->Get_5EA420(target2_id_1c))
        SetTarget2_58(0);
    if (target_10 && (target_10->state_48 != 2 || target_10->hp_30 < 0.5f)) {
        SetTarget_54(0);
        SetState_5C(1);
        return 0;
    }
    if (target_10 && !unit_08->player_0c->Ally_1C(target_10->player_0c->id_9c)
        && target_10->player_0c->id_9c) {
        SetTarget_54(0);
        SetState_5C(1);
        return 0;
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
        case 3:
        case 5:
            SetState_5C(1);
            break;
        }
        break;
    case 4:
        switch (actions_34->Status_10()) {
        case 4:
        case 5:
            SetTarget_54(0);
            SetState_5C(1);
            break;
        case 1:
        case 2:
        case 3:
            g_7409d8 = unit_08->Dist_52B460(target_10) - 2.0f;
            if (g_7409d8 > 0.1f) {
                SetState_5C(10);
                break;
            }
            SetState_5C(6);
            break;
        }
        break;
    case 6:
        if (!target_10) {
            SetState_5C(1);
            break;
        }
        if (unit_08->Reach_2F0(target_10, 0, 0))
            SetState_5C(7);
        break;
    case 7: {
        T548BC0Obj* t = target_10;
        if (!t) {
            SetState_5C(1);
            break;
        }
        if (t->x_38 != x_20 || y_24 != t->y_3c) {
            g_7409d8 = unit_08->Dist_52B460(t) - 2.0f;
            if (g_7409d8 > 0.1f) {
                SetState_5C(3);
                break;
            }
            x_20 = target_10->x_38;
            y_24 = target_10->y_3c;
            z_28 = target_10->z_40;
            break;
        }
        float amount = unit_08->player_0c->world_8c->dt_a8 * unit_08->master_08->rate_104 * type_30->rate_1c;
        float n = Res_53E790()->users_194;
        if (n > 1.0f)
            amount = ((n - 1.0f) * 0.5f + 1.0f) / n * amount;
        char r;
        unsigned char k = target_10->master_08->kind_04;
        if (k == 0x46)
            r = target_10->Gather_370(amount, unit_08->player_0c, 1);
        else if (k == 0x50)
            r = target_10->Gather_370(amount, unit_08->player_0c, 1);
        else
            r = target_10->Work_94(amount);
        if (r == 1) {
            SetState_5C(1);
            break;
        }
        if (r == 2) {
            unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x1fb, 0x26a, 0, 0);
            g_6645c4->Notify_40(0x6b, unit_08->player_0c->id_9c, target_10->id_04, 0, 0);
            SetState_5C(2);
        }
        break;
    }
    case 10: {
        T548BC0Obj* t = target_10;
        if (!t)
            break;
        timer_2c -= unit_08->player_0c->world_8c->dt_a8;
        if (timer_2c > 0.0f)
            break;
        g_7409d8 = unit_08->Dist_52B460(t) - 2.0f;
        if (g_7409d8 > 0.1f) {
            timer_2c = 1.0f;
            break;
        }
        SetState_5C(6);
        break;
    }
    case 1:
        return 1;
    case 13:
        unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x26a, 0, 0);
        SetState_5C(2);
        return 3;
    }
    return 0;
}
#endif

// 0x548FF0 — vtable +0x30: go to the point (x, y, z): drop the target, code 0xB.
#include "sim/TActionView.hpp"
class C_vt628F04_548FF0 : public TActView {
public:
    int M_548FF0(TActUnit* t, float x, float y, float z);
};
MATCH_FUNC(0x548FF0)
int C_vt628F04_548FF0::M_548FF0(TActUnit* t, float x, float y, float z)
{
    x_20 = x;
    y_24 = y;
    z_28 = z;
    SetTarget_54(0);
    SetCode_5C(0xb);
    return 1;
}

// 0x549030 — vtable +0x30: work object t (aim 0x5490C0, code 4) or go to
// the point (code 0xB).
class C_vt628F04_549030 : public TActView {
public:
    int M_549030(TActUnit* t, float x, float y, float z);
    void Aim_5490C0();
};
MATCH_FUNC(0x549030)
int C_vt628F04_549030::M_549030(TActUnit* t, float x, float y, float z)
{
    if (t) {
        if (t == target_10 && (state_0c == 4 || state_0c == 6))
            return 1;
        SetTarget_54(t);
        x_20 = t->x_38;
        y_24 = t->y_3c;
        z_28 = t->z_40;
        Aim_5490C0();
        SetCode_5C(4);
        return 1;
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    SetTarget_54(0);
    SetCode_5C(0xb);
    return 1;
}

// 0x549260 — vtable +0x54: on a new target release the tracked one (its
// +0x194 count, +0x44 flag), then 0x409AD0.
#include "sim/TActionView.hpp"
struct O549260 { char pad_00[0x194]; unsigned char b194; };
class C_vt628F04_549260 : public TActView {
public:
    int f40;                      // +0x40
    int f44;                      // +0x44
    O549260* Target_53E790();
    void M_409AD0(TActUnit* t);
    void SetTarget_549260(TActUnit* t);
};
MATCH_FUNC(0x549260)
void C_vt628F04_549260::SetTarget_549260(TActUnit* t)
{
    if (t != target_10) {
        if (f44) {
            O549260* o = Target_53E790();
            if (o)
                o->b194--;
            f44 = 0;
        }
    }
    M_409AD0(t);
}

// 0x5490C0 — aim at the target: for docks/shore-type targets (class 20-22,
// 2, 53) take a free spot next to it (FindSpot +0x1DC) unless another
// unit of type 0x9C already works it, then send the target there.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5490C0)
void T5485A0Action::Aim_5490C0()
{
    short k = target_10->master_08->class_16;
    if (k != 0x14 && k != 0x15 && k != 0x16 && k != 2 && k != 0x35)
        return;
    T5485A0Obj** items = unit_08->owner_0c->objects_78->items_04;
    for (int i = 0; i < unit_08->owner_0c->objects_78->count_08; i++, items++) {
        T5485A0Obj* o = *items;
        if (o != unit_08 && o->master_08->id_10 == 0x9c && o->Target_D8() == target_10
            && o->State_150() != 2) {
            if (target_10->State_150() == 0xb) {
                x_20 = target_10->link_130->Get_406170()->X_409DE0();
                y_24 = target_10->link_130->Get_406170()->Y_409DF0();
                return;
            }
            x_20 = target_10->x_38;
            y_24 = target_10->y_3c;
            return;
        }
    }
    T5485A0Obj* u = unit_08;
    int from[2];
    int to[2];
    int out[2];
    from[0] = (int)u->x_38;
    from[1] = (int)u->y_3c;
    T5485A0Obj* t = target_10;
    to[0] = (int)t->x_38;
    to[1] = (int)t->y_3c;
    if (u->FindSpot_1DC(from, to, out, 2, 2, 1) == 1) {
        float fx, fy;
        x_20 = fx = out[0] + 0.5f;
        y_24 = fy = out[1] + 0.5f;
        target_10->SetGoal_17C(fx, fy, target_10->z_40, 0, 1, 0);
        b40 = target_10->b134;
    }
}
#endif

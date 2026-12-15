// C_vt628D40 — see C_vt628D40.hpp.
#include "C_vt628D40.hpp"

// 0x547830 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x628D40, code 0x83; reads +0x40 and +0x44.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
class T547830Action {
public:
    T547830Action(int file, int unit, int a3);
    ~T547830Action();
    virtual void V0();
    short code_04;                // +0x04
    char pad_06[0x40 - 0x06];
    int f40;                      // +0x40
    int f44;                      // +0x44
};
class C_vt628D40_547830 : public T547830Action {
public:
    C_vt628D40_547830(int file, int unit);
};
MATCH_FUNC(0x547830)
C_vt628D40_547830::C_vt628D40_547830(int file, int unit)
    : T547830Action(file, unit, 1)
{
    code_04 = 0x83;
    sub_4BE980(file, &f40, 4);
    sub_4BE980(file, &f44, 4);
}
#endif

extern void __stdcall sub_409600(int a1, int a2);
// 0x5478B0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628D40f;
class Sc5478B0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    char pad_34[0xc];
    int field_40;                 // +0x40
    Sc5478B0* Init_5478B0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x5478B0)
Sc5478B0* Sc5478B0::Init_5478B0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_628D40f;
    this->type_04 = 0x83;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    this->field_40 = -1;
    return this;
}

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"
// 0x547900 — helper then two subobject appends at +0x40 and +0x44.
MATCH_FUNC(0x547900)
void C_vt628D40::M_547900(int a1)
{
    ((Ta4098D0*)this)->Other_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 4);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

// 0x547930 — vtable +0x1C: put the unit on task 9 (unless 9 or 3), then
// code 8 (with a +0x14 object) / 2 when a, else 3.
#include "sim/TActionView.hpp"
struct U547930 { char pad_00[0x44]; int f44; char pad_48[0x4c - 0x48]; short task_4c; };
class C_vt628D40_547930 : public TActView {
public:
    void M_547930(char a);
};
MATCH_FUNC(0x547930)
void C_vt628D40_547930::M_547930(char a)
{
    short t = ((U547930*)unit_08)->task_4c;
    if (t != 9 && t != 3) {
        ((U547930*)unit_08)->task_4c = 9;
        ((U547930*)unit_08)->f44 = 0;
    }
    if (a) {
        if (*(int*)((char*)this + 0x14))
            SetCode_5C(8);
        else
            SetCode_5C(2);
    } else
        SetCode_5C(3);
}

// 0x547980 — vtable +0x5C: store the state; 3 plays 0x202 and, like 2,
// sets the idle task (0x547F20); 11 / 4 queue a 0x44 move to the goal point
// (4 only while gathering is still possible); 6 starts work at the target
// record (+0x40, else a fresh 0x5A5400 site with a random +10% time spread);
// 100 hands the gathered load over and walks back (8); 8 finds the drop site
// (master +0x108) and queues a move to it, else plays 0x203 -> 2; 101 drops
// a carried kind-3 load.
#ifndef MATCHED_NATIVE
extern "C" int __cdecl rand();
extern float g_61cca0;              // 1 / 32767
extern float g_61e0d4;              // 0.1
#define T547980_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
class T547980List { public: void Clear_4058C0(); void M_405F00(void* a); };
struct T547980Obj;
class T547980Map { public: T547980Obj* M_49A6F0(int type, int a2, float x, float y, int a5, int a6, T547980Obj* u); };
class T547980Player {
public:
    T547980_P4(p0) T547980_P4(p1) T547980_P4(p2) T547980_P4(p3) T547980_P4(p4) T547980_P4(p5)
    T547980_P4(p6)
    virtual void px0(); virtual void px1();
    virtual void Drop_78(int kind, float amount, int a3);    // +0x78
    char pad_04[0x78 - 4];
    T547980Map* map_78;           // +0x78
    int Find_5A5400(T547980Obj* u);
    int Time_5A54A0(int id);
    void M_5A5490(T547980Obj* u, int id);
    void M_5A56C0(int id, T547980Obj* u);
};
class T547980Master {
public:
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x108 - 0x12];
    short drop_108;               // +0x108
    short f10a;                   // +0x10A
};
struct T547980Obj {
public:
    T547980_P4(a0) T547980_P4(a1) T547980_P4(a2)
    virtual void ax0();
    virtual void Idle_34();                                   // +0x34
    virtual float Goto_38(float x, float y, float z);         // +0x38
    virtual void ax3();
    virtual void SetTask_40(int task);                        // +0x40
    T547980_P4(b0) T547980_P4(b1) T547980_P4(b2) T547980_P4(b3) T547980_P4(b4) T547980_P4(b5)
    T547980_P4(b6) T547980_P4(b7) T547980_P4(b8) T547980_P4(b9) T547980_P4(b10) T547980_P4(b11)
    T547980_P4(b12) T547980_P4(b13) T547980_P4(b14) T547980_P4(b15) T547980_P4(b16) T547980_P4(b17)
    virtual void bx0(); virtual void bx1(); virtual void bx2();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6); // +0x170
    int id_04;                    // +0x04
    T547980Master* master_08;     // +0x08
    T547980Player* player_0c;     // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float amount_44;              // +0x44
    char pad_48[4];
    short kind_4c;                // +0x4C
};
class T547980Move {
public:
    T547980Move(T547980Obj* unit, T547980Obj* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T547980Move3 {
public:
    T547980Move3(T547980Obj* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class C_vt628D40_547980 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void SetTarget_54(T547980Obj* t);                 // +0x54
    virtual void SetTarget2_58(T547980Obj* t);                // +0x58
    virtual void SetState_5C(unsigned char s);                // +0x5C
    short code_04;
    short pad_06;
    T547980Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T547980Obj* target_10;        // +0x10
    T547980Obj* target2_14;       // +0x14
    char pad_18[0x20 - 0x18];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    float timer_2c;               // +0x2C
    void* type_30;                // +0x30
    T547980List* actions_34;      // +0x34
    char pad_38[0x40 - 0x38];
    int f40;                      // +0x40
    int f44;                      // +0x44
    int Value_547EF0();
    int Value_547F20();
    void SetState_547980(unsigned char s);
};
MATCH_FUNC(0x547980)
void C_vt628D40_547980::SetState_547980(unsigned char s)
{
    actions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x202, 0x267, 0, 0);
        unit_08->SetTask_40(Value_547F20());
        return;
    case 2:
        unit_08->SetTask_40(Value_547F20());
        SetTarget_54(0);
        SetTarget2_58(0);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
        return;
    case 11: {
        T547980Move3* a = new T547980Move3(unit_08, x_20, y_24, z_28, 0, Value_547EF0());
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        return;
    }
    case 4: {
        if (f40 >= 0 && (unit_08->kind_4c != 9 || unit_08->amount_44 < 1.0f)) {
            SetState_5C(8);
            return;
        }
        T547980Move3* a = new T547980Move3(unit_08, x_20, y_24, z_28, 0, Value_547EF0());
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        return;
    }
    case 6:
        if (unit_08->kind_4c == 3) {
            SetState_5C(8);
            return;
        }
        unit_08->SetTask_40(Value_547EF0());
        if (f40 < 0) {
            f44 = unit_08->player_0c->Find_5A5400(unit_08);
            if (f44 < 0) {
                SetState_5C(3);
                return;
            }
            timer_2c = (float)unit_08->player_0c->Time_5A54A0(f44);
            float j = ((float)rand() * timer_2c) * g_61e0d4 * g_61cca0;
            timer_2c = j + timer_2c;
        } else
            timer_2c = (float)unit_08->player_0c->Time_5A54A0(f40);
        x_20 = unit_08->x_38;
        y_24 = unit_08->y_3c;
        z_28 = unit_08->z_40;
        unit_08->Idle_34();
        return;
    case 100:
        if (f40 < 0)
            unit_08->player_0c->M_5A5490(unit_08, f44);
        else
            unit_08->player_0c->M_5A56C0(f40, unit_08);
        unit_08->Goto_38(x_20, y_24, z_28);
        SetState_5C(8);
        return;
    case 8: {
        if (!target2_14 || target2_14->master_08->id_10 != unit_08->master_08->drop_108) {
            T547980Obj* u = unit_08;
            short d = u->master_08->drop_108;
            if (d != -1)
                SetTarget2_58(u->player_0c->map_78->M_49A6F0(d, u->master_08->f10a, u->x_38, u->y_3c, 1, 2, u));
            else
                SetTarget2_58(0);
        }
        if (target2_14) {
            T547980Move* a = new T547980Move(unit_08, target2_14, 0, Value_547EF0());
            if (!a) {
                SetState_5C(0xd);
                return;
            }
            actions_34->M_405F00(a);
            a->SetByte_409E10(1);
            return;
        }
        unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x203, 0x267, 0, 0);
        SetState_5C(2);
        return;
    }
    case 101:
        if (unit_08->kind_4c == 3) {
            unit_08->player_0c->Drop_78(3, unit_08->amount_44, 1);
            unit_08->amount_44 = 0;
        }
        unit_08->kind_4c = 9;
        return;
    }
}
#endif

MATCH_FUNC(0x547EF0)
int C_vt628D40::Value_547EF0()
{
    T628D40Target* t = target_30;
    if (t->kind_14 != -1 && unit_08->kind_4c == t->kind_14 && (int)unit_08->amount_44 > 0 && t->f40)
        return t->f40;
    return t->f34;
}

MATCH_FUNC(0x547F20)
int C_vt628D40::Value_547F20()
{
    T628D40Target* t = target_30;
    if (t->kind_14 != -1 && t->kind_14 == unit_08->kind_4c && (int)unit_08->amount_44 > 0 && t->f40)
        return t->f40;
    return unit_08->master_08->f18;
}

// 0x547F60 / 0x548060 — vtable +0x30 / +0x34: a drop site of the unit's
// player whose type matches the unit type's +0x108 (code 8 via slot +0x58),
// else move to the point (code 0xB inside the map border) / work it (4).
class U628D40Map { public: char pad_00[8]; int w_08; int h_0c; };
class U628D40World { public: char pad_00[0x34]; U628D40Map* map_34; };
class U628D40Player { public: char pad_00[0x8c]; U628D40World* world_8c; };
class U628D40Master { public: char pad_00[0x10]; short id_10; char pad_12[0x108 - 0x12]; short drop_108; };
class U628D40Obj {
public:
    char pad_00[8];
    U628D40Master* master_08;     // +0x08
    U628D40Player* player_0c;     // +0x0C
};
class C_vt628D40_547F60 : public TActView {
public:
    int M_547F60(U628D40Obj* o, float x, float y, float z);
    int M_548060(U628D40Obj* o, float x, float y, float z);
};
MATCH_FUNC(0x547F60)
int C_vt628D40_547F60::M_547F60(U628D40Obj* o, float x, float y, float z)
{
    if (o) {
        U628D40Obj* u = (U628D40Obj*)unit_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            if (o == (U628D40Obj*)target2_14 && state_0c == 8)
                return 1;
            SetTarget2_58((TActUnit*)o);
            SetCode_5C(8);
            return 1;
        }
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    SetTarget_54(0);
    if (x > 2.0f && y > 2.0f) {
        U628D40Map* m = ((U628D40Obj*)unit_08)->player_0c->world_8c->map_34;
        if (m->w_08 - 2.0f > x && m->h_0c - 2.0f > y) {
            SetCode_5C(0xb);
            return 1;
        }
    }
    SetCode_5C(4);
    return 1;
}

MATCH_FUNC(0x548060)
int C_vt628D40_547F60::M_548060(U628D40Obj* o, float x, float y, float z)
{
    if (o) {
        if (o == (U628D40Obj*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        U628D40Obj* u = (U628D40Obj*)unit_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            SetTarget2_58((TActUnit*)o);
            SetCode_5C(8);
            return 1;
        }
        SetTarget_54((TActUnit*)o);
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

// 0x548110 — set the +0x40 value (caller 0x5A5883 finds the unit's code-0x83
// action through 0x406180, then stores it).
MATCH_FUNC(0x548110)
void C_vt628D40::SetInt_548110(int v)
{
    *(int*)((char*)this + 0x40) = v;
}

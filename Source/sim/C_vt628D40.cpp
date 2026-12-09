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
class Sc547900 {
public:
    void M_547900(int a1);
};
MATCH_FUNC(0x547900)
void Sc547900::M_547900(int a1)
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

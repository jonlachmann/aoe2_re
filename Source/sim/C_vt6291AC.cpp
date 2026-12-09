#include "C_vt6291AC.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td54b1f0 {
public:
    void Other_54b1f0();
};
class Sd54B0D0 {
public:
    Sd54B0D0* D_54B0D0(int flags);
};
extern void __stdcall sub_409600(int a1, int a2);

// 0x54B1A0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6291ACf;
class Sc54B1A0 {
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
    float field_40;               // +0x40
    float field_44;               // +0x44
    Sc54B1A0* Init_54B1A0(int a1, int a2, int a3, int a4, int a5);
};

// 0x54AFE0 / 0x54B0F0 — ctors (saved game / unit, target, target object):
// base action 0x4095A0 / 0x409600, vptr 0x6291AC, code 0x6F. +0x40/+0x44
// (saves >= 10.07) and +0x48..+0x50 (saves >= 10.04) default to -1.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T54AFE0Obj {
public:
    char pad_00[0x0c];
    int owner_0c;                 // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[4];
    unsigned char state_48;       // +0x48
};
class T54AFE0Unit { public: char pad_00[0x0c]; int owner_0c; };
class T54AFE0Action {
public:
    T54AFE0Action(T54AFE0Unit* unit, int a2);
    T54AFE0Action(int file, int unit, int a3);
    ~T54AFE0Action();
    virtual void V0();
    void SetTarget_409AD0(T54AFE0Obj* obj);
    void SetTarget2_409B50(T54AFE0Obj* obj);
    short code_04;                // +0x04
    short pad_06;
    T54AFE0Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    char pad_2c[4];
    int target_30;                // +0x30
    char pad_34[0x40 - 0x34];
    float f40;                    // +0x40
    float f44;                    // +0x44
    unsigned char b48;            // +0x48
    char pad_49[3];
    int f4c;                      // +0x4C
    int f50;                      // +0x50
};
class C_vt6291AC_54AFE0 : public T54AFE0Action {
public:
    C_vt6291AC_54AFE0(int file, int unit);
};
// Matches only in this TU: compiled alone the >= 10.07 read branch shares
// one exit instead of getting its own EH epilogue (per-TU VC6 state).
MATCH_FUNC(0x54AFE0)
C_vt6291AC_54AFE0::C_vt6291AC_54AFE0(int file, int unit)
    : T54AFE0Action(file, unit, 1)
{
    code_04 = 0x6f;
    if (g_6611fc >= 10.04f) {
        sub_4BE980(file, &b48, 1);
        sub_4BE980(file, &f4c, 4);
        sub_4BE980(file, &f50, 4);
    } else {
        b48 = 0xff;
        f4c = 0;
        f50 = 0;
    }
    if (g_6611fc >= 10.07f) {
        sub_4BE980(file, &f40, 4);
        sub_4BE980(file, &f44, 4);
    } else {
        f40 = -1.0f;
        f44 = -1.0f;
    }
}
#endif
MATCH_FUNC(0x54B0D0)
Sd54B0D0* Sd54B0D0::D_54B0D0(int flags)
{
    ((Td54b1f0*)this)->Other_54b1f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
class C_vt6291AC_54B0F0 : public T54AFE0Action {
public:
    C_vt6291AC_54B0F0(T54AFE0Unit* unit, int target, T54AFE0Obj* obj);
};
MATCH_FUNC(0x54B0F0)
C_vt6291AC_54B0F0::C_vt6291AC_54B0F0(T54AFE0Unit* unit, int target, T54AFE0Obj* obj)
    : T54AFE0Action(unit, 1)
{
    code_04 = 0x6f;
    target_30 = target;
    if (obj && obj->state_48 == 2) {
        if (obj->owner_0c == unit_08->owner_0c) {
            SetTarget2_409B50(obj);
            x_20 = -1.0f;
            y_24 = -1.0f;
            z_28 = -1.0f;
        } else {
            SetTarget_409AD0(obj);
            x_20 = obj->x_38;
            y_24 = obj->y_3c;
            z_28 = obj->z_40;
        }
    }
    f40 = -1.0f;
    f44 = -1.0f;
}
#endif
MATCH_FUNC(0x54B1A0)
Sc54B1A0* Sc54B1A0::Init_54B1A0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_6291ACf;
    this->type_04 = 0x6f;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_40 = -1.0f;
    this->field_44 = -1.0f;
    this->field_28 = a5;
    return this;
}

MATCH_FUNC(0x54B1F0)
void C_vt6291AC::Init_54B1F0()
{
    int* p = *(int**)((char*)this + 8);
    *(int*)((char*)this) = 0x6291ac;
    *(int*)((char*)p + 0x44) = 0;
    *(short*)((char*)(*(void**)((char*)this + 8)) + 0x4c) = -1;
    ((T409630*)this)->Init_409630();
}

// 0x54B210 — vtable +0x14 save: base 0x4098D0, then +0x48 (1) / +0x4C /
// +0x50 / +0x40 / +0x44.
// 0x54B270 — vtable +0x1C: when a, code 4 (target) / 8 (+0x14 object) / 2;
// else code 3.
#include "sim/TActionView.hpp"
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
class C_vt6291AC_54B210 : public TActView {
public:
    int f40;                      // +0x40
    int f44;                      // +0x44
    unsigned char f48;            // +0x48
    char pad_49[3];
    int f4c;                      // +0x4C
    int f50;                      // +0x50
    void Save_54B210(int file);
    void M_54B270(char a);
};
MATCH_FUNC(0x54B210)
void C_vt6291AC_54B210::Save_54B210(int file)
{
    ((Ta4098D0*)this)->Other_4098D0(file);
    sub_4BEBD0(file, &f48, 1);
    sub_4BEBD0(file, &f4c, 4);
    sub_4BEBD0(file, &f50, 4);
    sub_4BEBD0(file, &f40, 4);
    sub_4BEBD0(file, &f44, 4);
}

MATCH_FUNC(0x54B270)
void C_vt6291AC_54B210::M_54B270(char a)
{
    if (a) {
        if (target_10)
            SetCode_5C(4);
        else if (*(int*)((char*)this + 0x14))
            SetCode_5C(8);
        else
            SetCode_5C(2);
    } else
        SetCode_5C(3);
}

// 0x54BDB0 — speed value with a zero-guarded fallback.
class S54BDB0 {
public:
    char pad_00[8];
    int* object;                  // self[2]
    char pad_0c[48 - 8 - 4];
    int* field_30;                // self[12]
    int Get_54BDB0();
};
MATCH_FUNC(0x54BDB0)
int S54BDB0::Get_54BDB0()
{
    if (*(float*)((char*)this->object + 68) > 0.0f) {
        int result = *(int*)((char*)*(int**)((char*)this + 48) + 64);
        if (result)
            return result;
    }
    return *(int*)((char*)*(int**)((char*)this + 48) + 52);
}

// 0x54BDE0 — same value choice through the object's own member.
class S54BDE0 {
public:
    char pad_00[8];
    int* object;                  // self[2]
    char pad_0c[48 - 8 - 4];
    int* field_30;                // self[12]
    int Get_54BDE0();
};
MATCH_FUNC(0x54BDE0)
int S54BDE0::Get_54BDE0()
{
    int* v1 = this->object;
    int* v2 = this->field_30;
    if (*(float*)((char*)v1 + 68) > 0.0f) {
        int result = *(int*)((char*)v2 + 64);
        if (result)
            return result;
    }
    return *(int*)((char*)*(int*)((char*)v1 + 8) + 24);
}

// 0x54BE20 / 0x54BEB0 — vtable +0x30 / +0x34: a drop site of the unit's
// player whose type matches the unit type's +0x108 (code 8 via slot +0x58);
// else move to the point (code 0xB) / work a live (state 2) object (code 4).
class U6291ACMaster { public: char pad_00[0x10]; short id_10; char pad_12[0x108 - 0x12]; short drop_108; };
class U6291ACObj {
public:
    char pad_00[8];
    U6291ACMaster* master_08;     // +0x08
    void* player_0c;              // +0x0C
    char pad_10[0x48 - 0x10];
    unsigned char state_48;       // +0x48
};
class C_vt6291AC_54BE20 : public TActView {
public:
    int M_54BE20(U6291ACObj* o, float x, float y, float z);
    int M_54BEB0(U6291ACObj* o, float x, float y, float z);
};
MATCH_FUNC(0x54BE20)
int C_vt6291AC_54BE20::M_54BE20(U6291ACObj* o, float x, float y, float z)
{
    if (o) {
        U6291ACObj* u = (U6291ACObj*)unit_08;
        if (o->player_0c == u->player_0c && o->master_08->id_10 == u->master_08->drop_108) {
            if (o == (U6291ACObj*)target2_14 && state_0c == 8)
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
    SetCode_5C(0xb);
    return 1;
}

MATCH_FUNC(0x54BEB0)
int C_vt6291AC_54BE20::M_54BEB0(U6291ACObj* o, float x, float y, float z)
{
    if (o && o->state_48 == 2) {
        if (o == (U6291ACObj*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        U6291ACObj* u = (U6291ACObj*)unit_08;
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

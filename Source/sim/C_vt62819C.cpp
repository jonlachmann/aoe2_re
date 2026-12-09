// C_vt62819C — unit action, code 0x65 (vtable 0x62819C): scalar deleting
// dtor, the two ctors, the +0x40 save hook, slot +0x1C, the live-target
// getter and slot +0x54 (0x53D8E0..0x53E7E0).
#include "Function.hpp"
#include "globals.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x53D850 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x62819C, code 0x65; +0x40 is read from 10.47 saves on, else 0.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T53D850Action {
public:
    T53D850Action(int file, int unit, int a3);
    ~T53D850Action();
    virtual void V0();
    short code_04;                // +0x04
    char pad_06[0x40 - 0x06];
};
class C_vt62819C_53D850 : public T53D850Action {
public:
    C_vt62819C_53D850(int file, int unit);
    int f40;                      // +0x40
};
MATCH_FUNC(0x53D850)
C_vt62819C_53D850::C_vt62819C_53D850(int file, int unit)
    : T53D850Action(file, unit, 1)
{
    code_04 = 0x65;
    if (g_6611fc >= 10.47f)
        sub_4BE980(file, &f40, 4);
    else
        f40 = 0;
}
#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td53d9f0 {
public:
    void Other_53d9f0();
};
class Sd53D8E0 {
public:
    Sd53D8E0* D_53D8E0(int flags);
};
MATCH_FUNC(0x53D8E0)
Sd53D8E0* Sd53D8E0::D_53D8E0(int flags)
{
    ((Td53d9f0*)this)->Other_53d9f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// ---- batch 18 (u1): 0x62819C action (type 0x65) ----
#ifndef MATCHED_NATIVE
class T53D900Owner { public: char pad_00[0x9c]; int id_9c; };
class T53D900Unit {
public:
    char pad_00[0x0c];
    T53D900Owner* owner_0c;       // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
};
// Two distinct declared names for the same +0x5C slot keep the two code-3
// call sites separate (VC6 merges identical indirect calls otherwise).
#define DECL24(p) virtual void p##00(); virtual void p##01(); virtual void p##02(); virtual void p##03(); \
    virtual void p##04(); virtual void p##05(); virtual void p##06(); virtual void p##07(); virtual void p##08(); \
    virtual void p##09(); virtual void p##10(); virtual void p##11(); virtual void p##12(); virtual void p##13(); \
    virtual void p##14(); virtual void p##15(); virtual void p##16(); virtual void p##17(); virtual void p##18(); \
    virtual void p##19(); virtual void p##20(); virtual void p##21(); virtual void p##22(); virtual void p##23(int code);
class T53DACallA { public: DECL24(A) };
class T53DACallB { public: DECL24(B) };

class B53D900Action {
public:
    B53D900Action(void* unit, int a2);
    ~B53D900Action();
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23(int code);   // +0x5C
    short code_04;                // +0x04
    short pad_06;
    void* unit_08;                // +0x08
    char pad_0c[4];               // +0x0C
    void* target_10;              // +0x10
    char pad_14[0x4];             // +0x14
    int target_id_18;             // +0x18
    char pad_1c[4];               // +0x1C
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    void* type_30;                // +0x30
    char pad_34[0x40 - 0x34];
    int f40;                      // +0x40
    void M_409AD0(T53D900Unit* t);
};
// 0x53D900 — ctor (unit, type, target): base action 0x409600(unit, 1),
// vptr 0x62819C, code 0x65; aims at a same-owner target's position.
class C_vt62819C_53D900 : public B53D900Action {
public:
    C_vt62819C_53D900(T53D900Unit* unit, void* type, T53D900Unit* target);
    void SetTarget_53E7E0(T53D900Unit* t);
    void Slot_53DA90(char a1);
};
MATCH_FUNC(0x53D900)
C_vt62819C_53D900::C_vt62819C_53D900(T53D900Unit* unit, void* type, T53D900Unit* target)
    : B53D900Action(unit, 1)
{
    code_04 = 0x65;
    type_30 = type;
    f40 = 0;
    if (target && unit->owner_0c->id_9c == target->owner_0c->id_9c) {
        SetTarget_53E7E0(target);
        x_20 = target->x_38;
        y_24 = target->y_3c;
        z_28 = target->z_40;
    }
}

#endif

extern void __stdcall sub_409600(int a1, int a2);
// 0x53D9A0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_62819Cf;
class Sc53D9A0 {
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
    Sc53D9A0* Init_53D9A0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x53D9A0)
Sc53D9A0* Sc53D9A0::Init_53D9A0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_62819Cf;
    this->type_04 = 0x65;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    this->field_40 = 0;
    return this;
}

// 0x53D9F0 — dtor: release the claim on the live target (its +0x194
// count, +0x40 flag), then the base action dtor 0x409630.
#ifndef MATCHED_NATIVE
struct O53D9F0 { char pad_00[0x194]; unsigned char b194; };
class C_vt62819C_53D9F0 : public B53D900Action {
public:
    ~C_vt62819C_53D9F0();
    O53D9F0* Target_53E790();
};
MATCH_FUNC(0x53D9F0)
C_vt62819C_53D9F0::~C_vt62819C_53D9F0()
{
    if (f40) {
        O53D9F0* o = Target_53E790();
        if (o)
            o->b194--;
        f40 = 0;
    }
}
#endif

// 0x53DA60 — helper call then three-argument call on the subobject at +0x40
// (save hook; the identical body is shared by the vtables of several
// actions, this copy sits in the 0x62819C range).
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"
class Sb53DA60 {
public:
    void M_53DA60(int a1);
};
MATCH_FUNC(0x53DA60)
void Sb53DA60::M_53DA60(int a1)
{
    ((Ta4098D0*)this)->Other_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 4);
}

#ifndef MATCHED_NATIVE
// 0x53DA90 — slot +0x1C: choose code 3 when a1 is 0 or no target, else 4.
// Nested if/else with the a1==0 arm last keeps the three call sites apart.
MATCH_FUNC(0x53DA90)
void C_vt62819C_53D900::Slot_53DA90(char a1)
{
    if (a1 != 0)
    {
        if (target_10)
            ((T53DACallA*)this)->A23(4);
        else
            ((T53DACallA*)this)->A23(3);
    }
    else
        ((T53DACallA*)this)->A23(3);
}
#endif

// 0x53E6E0 / 0x53E700 — slots +0x30 / +0x34 (target t or point x, y, z).
// +0x30 defers to the base (0x5C6880, returns 0). +0x34 follows a same-owner
// target (code 4 unless already moving to it in state 4/6), otherwise goes
// to the point (code 0xB).
#ifndef MATCHED_NATIVE
class C_vt62819C_53E6E0 {
public:
    DECL24(S)
    int Base_5C6880(T53D900Unit* t, float x, float y, float z);
    int Set_53E6E0(T53D900Unit* t, float x, float y, float z);
};
MATCH_FUNC(0x53E6E0)
int C_vt62819C_53E6E0::Set_53E6E0(T53D900Unit* t, float x, float y, float z)
{
    return Base_5C6880(t, x, y, z);
}

class C_vt62819C_53E700 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20();
    virtual void SetTarget_54(T53D900Unit* t);                 // +0x54
    virtual void V22();
    virtual void SetCode_5C(int code);                         // +0x5C
    short code_04;                // +0x04
    short pad_06;
    T53D900Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T53D900Unit* target_10;       // +0x10
    char pad_14[0x20 - 0x14];
    float x_20, y_24, z_28;       // +0x20
    int Set_53E700(T53D900Unit* t, float x, float y, float z);
};
MATCH_FUNC(0x53E700)
int C_vt62819C_53E700::Set_53E700(T53D900Unit* t, float x, float y, float z)
{
    if (t && t->owner_0c->id_9c == unit_08->owner_0c->id_9c)
    {
        if (t == target_10 && (state_0c == 4 || state_0c == 6))
            return 1;
        SetTarget_54(t);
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
#endif

// 0x53E790 — the live target: re-resolve the id at +0x18 and return the
// target (a kind-0x50 building with a parent at +0x1C4 yields the parent).
// The original reads +0x10 twice (test, then reload into esi); VC6 would CSE
// a plain re-read, so the test read is volatile. The world local (loaded
// before the id) gives the eax/ecx/edx picks.
class T53E790Master { public: char pad_00[4]; unsigned char kind_04; };
class T53E790Obj {
public:
    char pad_00[8];
    T53E790Master* master_08;     // +0x08
    char pad_0c[0x194 - 0x0c];
    unsigned char b194;           // +0x194
    char pad_195[0x1c4 - 0x195];
    T53E790Obj* parent_1c4;       // +0x1C4
};
class T53E790Objs { public: T53E790Obj* Find_5EA420(int id); };
class C_vt62819C_53E790 {
public:
    char pad_00[0x10];
    T53E790Obj* target_10;        // +0x10
    char pad_14[4];
    int target_id_18;             // +0x18
    T53E790Obj* Target_53E790();
};
MATCH_FUNC(0x53E790)
T53E790Obj* C_vt62819C_53E790::Target_53E790()
{
    if (*(T53E790Obj* volatile*)&target_10) {
        T53E790Objs* w = (T53E790Objs*)g_6645c4->field_41c;
        T53E790Obj* t = target_10;
        if (w->Find_5EA420(target_id_18) == t) {
            if (t->master_08->kind_04 != 0x50)
                return t;
            if (!t->parent_1c4)
                return t;
            return t->parent_1c4;
        }
    }
    return 0;
}

// 0x53E7E0 — slot +0x54: when the new target differs and a live target is
// tracked, decrement its +0x194 and clear +0x40, then forward a1 to 0x409AD0.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x53E7E0)
void C_vt62819C_53D900::SetTarget_53E7E0(T53D900Unit* t)
{
    if (t != (T53D900Unit*)target_10)
    {
        if (f40)
        {
            T53E790Obj* o = ((C_vt62819C_53E790*)this)->Target_53E790();
            if (o)
                o->b194--;
            f40 = 0;
        }
    }
    M_409AD0(t);
}
#endif

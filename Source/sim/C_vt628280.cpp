#include "C_vt628280.hpp"


#include "app/Tc4095A0.hpp"
// 0x53E820 — three-argument constructor wrapper with type word 0x87.
extern char g_vt_628280;
class Sc53E820 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc53E820* Init_53E820(int a1, int a2);
};
MATCH_FUNC(0x53E820)
Sc53E820* Sc53E820::Init_53E820(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628280;
    this->type_04 = 0x87;
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td53e8d0 {
public:
    void Other_53e8d0();
};
class Sd53E850 {
public:
    Sd53E850* D_53E850(int flags);
};
MATCH_FUNC(0x53E850)
Sd53E850* Sd53E850::D_53E850(int flags)
{
    ((Td53e8d0*)this)->Other_53e8d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x53E870 — ctor (unit, target): base action 0x409600(unit, 1), vptr
// 0x628280, code 0x87, then target via 0x409AD0.
#ifndef MATCHED_NATIVE
class B53E870Action {
public:
    B53E870Action(void* unit, int a2);   // 0x409600
    ~B53E870Action();                    // 0x409630
    virtual void V0();
    short code_04;                       // +0x04
    void M_409AD0(void* t);
};
class C_vt628280_53E870 : public B53E870Action {
public:
    C_vt628280_53E870(void* unit, void* target);
};
MATCH_FUNC(0x53E870)
C_vt628280_53E870::C_vt628280_53E870(void* unit, void* target)
    : B53E870Action(unit, 1)
{
    code_04 = 0x87;
    M_409AD0(target);
}
#endif

MATCH_FUNC(0x53E8D0)
void C_vt628280::Init_53E8D0()
{
    *(int*)((char*)this) = 0x628280;
    ((T409630*)this)->Init_409630();
}

// 0x53E8E0 / 0x53F0B0 / 0x53F150 — slot overrides of the 0x628280 action
// (code 0x87): go to a type-0x6D drop site (code 8) of the unit's own
// player when the unit carries resource 0x39, else work / move.
#include "sim/TActionView.hpp"
class T628280Sound;
class T5492Snd { public: T628280Sound* Get_52BDA0(); };
class U628280 : public TActUnit {
public:
    short res_4c;                 // +0x4C
    char pad_4e[0x1c4 - 0x4e];
    U628280* f1c4;                // +0x1C4 (transport of a kind-0x50 unit)
};
class T628280Sound {
public:
    void M_412BE0(int id);
    void M_412BF0(int id);
};
class C_vt628280_53E8E0 : public TActView {
public:
    void M_53E8E0(char ok);
    int M_53F0B0(U628280* o, float x, float y, float z);
    int M_53F150(U628280* o, float x, float y, float z);
    void M_53F200();
};
MATCH_FUNC(0x53E8E0)
void C_vt628280_53E8E0::M_53E8E0(char ok)
{
    if (ok) {
        if (!target_10) {
            SetCode_5C(0xd);
            return;
        }
        if (((T5492Snd*)unit_08)->Get_52BDA0()) {
            ((T5492Snd*)unit_08)->Get_52BDA0()->M_412BE0(0x2db);
            ((T5492Snd*)unit_08)->Get_52BDA0()->M_412BF0(0x277);
        }
        U628280* o = (U628280*)target_10;
        U628280* p = o;
        if (o->master_08->kind_04 == 0x50 && o->f1c4)
            p = o->f1c4;
        U628280* u = (U628280*)unit_08;
        if (o->player_0c == u->player_0c && p->master_08->id_10 == 0x6d && u->res_4c == 0x39) {
            SetTarget2_58(o);
            SetTarget_54(0);
            SetCode_5C(8);
            return;
        }
        M_53F200();
        SetCode_5C(4);
    }
}

// 0x53F020 — helper test then nested field at +0xc8.
class Th409A10 {
public:
    int Other_409A10();
};
#include "sim/Aa53F020.hpp"
#include "sim/Bb53F020.hpp"
#include "sim/Cc53F020.hpp"
class Sc53F020 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_53F020();
};
MATCH_FUNC(0x53F020)
int Sc53F020::M_53F020()
{
    int r = ((Th409A10*)this)->Other_409A10();
    if (r)
        return r;
    return ((Cc53F020*)((Bb53F020*)this->field_08)->field_08)->field_c8;
}

// 0x53F040 — helper test then nested field at +0x18.
class Th409A10b {
public:
    int Other_409A10();
};
#include "sim/Bb53F040.hpp"
#include "sim/Cb53F040.hpp"
class Sc53F040 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_53F040();
};
MATCH_FUNC(0x53F040)
int Sc53F040::M_53F040()
{
    int r = ((Th409A10b*)this)->Other_409A10();
    if (r)
        return r;
    return ((Cb53F040*)((Bb53F040*)this->field_08)->field_08)->field_18;
}

// 0x53F070 — vtable +0x2C: report event 0x1F9/0x277 for a unit with an AI
// (unit vtable +0x170), then code 1.
#define V628280_10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
class U53F070 {
public:
    V628280_10(a) V628280_10(b) V628280_10(c) V628280_10(d) V628280_10(e)
    V628280_10(f) V628280_10(g) V628280_10(h) V628280_10(i)
    virtual void j0(); virtual void j1();
    virtual void Notify_170(int a, int b, int ev, int c, int d, int e);   // +0x170
    int field_04;                 // +0x04
    void* AI_52BDA0();
};
class C_vt628280_53F070 {
public:
    V628280_10(a) V628280_10(b)
    virtual void c0(); virtual void c1(); virtual void c2();
    virtual void SetCode_5C(int code);                        // +0x5C
    int pad_04;
    U53F070* unit_08;             // +0x08
    int M_53F070();
};
MATCH_FUNC(0x53F070)
int C_vt628280_53F070::M_53F070()
{
    if (unit_08->AI_52BDA0())
        unit_08->Notify_170(unit_08->field_04, unit_08->field_04, 0x1f9, 0x277, 0, 0);
    SetCode_5C(1);
    return 1;
}

class S53F060 {
public:
    char pad_00[8];
    int* field_8;
    int Get_53F060();
};
MATCH_FUNC(0x53F060)
int S53F060::Get_53F060()
{
    int* p = *(int**)((char*)field_8 + 8);
    return *(int*)((char*)p + 0x11c);
}

// 0x53F0B0 — vtable +0x30 (new target while carrying): drop at o (code 8)
// or move to the point (code 0xB).
MATCH_FUNC(0x53F0B0)
int C_vt628280_53E8E0::M_53F0B0(U628280* o, float x, float y, float z)
{
    U628280* p = o;
    if (o) {
        if (o->master_08->kind_04 == 0x50 && o->f1c4)
            p = o->f1c4;
        U628280* u = (U628280*)unit_08;
        if (o->player_0c == u->player_0c && p->master_08->id_10 == 0x6d && u->res_4c == 0x39) {
            SetTarget_54(0);
            SetTarget2_58(o);
            SetCode_5C(8);
            return 1;
        }
    }
    SetTarget_54(0);
    x_20 = x;
    y_24 = y;
    z_28 = z;
    SetCode_5C(0xb);
    return 1;
}

// 0x53F150 — vtable +0x34: as 0x53F0B0 but keeps a current target and
// reports failure (0) instead of moving.
MATCH_FUNC(0x53F150)
int C_vt628280_53E8E0::M_53F150(U628280* o, float x, float y, float z)
{
    if (o) {
        if (o == (U628280*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        if (o == (U628280*)target2_14 && state_0c == 8)
            return 1;
        U628280* p = o;
        if (o->master_08->kind_04 == 0x50 && o->f1c4)
            p = o->f1c4;
        U628280* u = (U628280*)unit_08;
        if (o->player_0c == u->player_0c && p->master_08->id_10 == 0x6d && u->res_4c == 0x39) {
            SetTarget_54(0);
            SetTarget2_58(o);
            SetCode_5C(8);
            return 1;
        }
    }
    return 0;
}

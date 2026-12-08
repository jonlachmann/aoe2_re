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

#include "C_vt628608.hpp"

#include "app/Tc4095A0.hpp"
// 0x541020 — three-argument constructor wrapper with type word 0x79.
extern char g_vt_628608;
class Sc541020 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc541020* Init_541020(int a1, int a2);
};
MATCH_FUNC(0x541020)
Sc541020* Sc541020::Init_541020(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628608;
    this->type_04 = 0x79;
    return this;
}

extern void __stdcall sub_409600(int a1, int a2);
// 0x541050 — two-argument constructor wrapper, field +0x30.
extern char g_vt_628608f;
class Sc541050 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x2a];
    int field_30;                 // +0x30
    Sc541050* Init_541050(int a1, int a2);
};
MATCH_FUNC(0x541050)
Sc541050* Sc541050::Init_541050(int a1, int a2)
{
    sub_409600(a1, 1);
    *(void**)this = &g_vt_628608f;
    this->type_04 = 0x79;
    this->field_30 = a2;
    return this;
}

// 0x541080 — vtable +0x1C: code 100, and deselect a selected unit.
#ifndef MATCHED_NATIVE
#include "ui/C_vt622368.hpp"
class U541080 {
public:
    char pad_00[0x0c];
    C_vt622368* owner_0c;         // +0x0C
    char pad_10[0x36 - 0x10];
    unsigned char sel_36;         // +0x36
    unsigned char sel_37;         // +0x37
};
class C_vt628608_541080 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void SetCode_5C(int code);                        // +0x5C
    int pad_04;
    U541080* unit_08;             // +0x08
    void M_541080(char a);
};
MATCH_FUNC(0x541080)
void C_vt628608_541080::M_541080(char a)
{
    SetCode_5C(100);
    U541080* u = unit_08;
    if (u->sel_36 & 1)
    {
        u->owner_0c->M_4AD860((S622368Item*)u);
        unit_08->sel_37 = 0;
    }
}
#endif

MATCH_FUNC(0x5410B0)
void C_vt628608::M_5410B0(unsigned char v)
{
    field_C = v;
    if (v == 0x64) {
        char* a = (char*)field_8;
        char* b = *(char**)(a + 0xc);
        char* c = *(char**)(b + 0xa8);
        field_2C = *(int*)(c + 0x90);
    }
}

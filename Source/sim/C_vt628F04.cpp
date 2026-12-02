#include "C_vt628F04.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td548720 {
public:
    void Other_548720();
};
class Sd548620 {
public:
    Sd548620* D_548620(int flags);
};

// 0x53DA60 — helper call then three-argument call on the subobject at +0x40.
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"

// 0x548810 — helper then appends at +0x40 (size 1) and +0x44 (size 4).
class Sc548810 {
public:
    void M_548810(int a1);
};
extern void __stdcall sub_409600(int a1, int a2);

// 0x5486D0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628F04f;
class Sc5486D0 {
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
    char byte_40;                 // +0x40
    char pad_41[3];
    int field_44;                 // +0x44
    Sc5486D0* Init_5486D0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x548620)
Sd548620* Sd548620::D_548620(int flags)
{
    ((Td548720*)this)->Other_548720();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x5486D0)
Sc5486D0* Sc5486D0::Init_5486D0(int a1, int a2, int a3, int a4, int a5)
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
MATCH_FUNC(0x548810)
void Sc548810::M_548810(int a1)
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

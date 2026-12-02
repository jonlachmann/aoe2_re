#include "C_vt6291AC.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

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
MATCH_FUNC(0x54B0D0)
Sd54B0D0* Sd54B0D0::D_54B0D0(int flags)
{
    ((Td54b1f0*)this)->Other_54b1f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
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

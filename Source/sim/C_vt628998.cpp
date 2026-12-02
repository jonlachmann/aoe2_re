#include "C_vt628998.hpp"

extern float g_6289F8;


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td544db0 {
public:
    void Other_544db0();
};
class Sd544D60 {
public:
    Sd544D60* D_544D60(int flags);
};
extern void __stdcall sub_409600(int a1, int a2);

// 0x544D80 — two-argument constructor wrapper, field +0x40.
extern char g_vt_628998f;
class Sc544D80 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x3a];
    int field_40;                 // +0x40
    Sc544D80* Init_544D80(int a1, int a2);
};
MATCH_FUNC(0x544D60)
Sd544D60* Sd544D60::D_544D60(int flags)
{
    ((Td544db0*)this)->Other_544db0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x544D80)
Sc544D80* Sc544D80::Init_544D80(int a1, int a2)
{
    sub_409600(a1, 1);
    *(void**)this = &g_vt_628998f;
    this->field_40 = a2;
    this->type_04 = 0x7b;
    return this;
}

MATCH_FUNC(0x544E70)
void C_vt628998::M_544E70(unsigned char v)
{
    field_0C = v;
    if (v == 6) {
        char* a = (char*)field_08;
        char* b = *(char**)(a + 0xc);
        char* c = *(char**)(b + 0xa8);
        field_2C = *(int*)(c + 0xf8);
    }
}

MATCH_FUNC(0x544FD0)
int C_vt628998::M_544FD0()
{
    Vat_5c(1);
    C544FD0* c = ((A544FD0*)field_08)->field_c->field_a8;
    float t = c->field_4;
    t += g_6289F8;
    c->field_4 = t;
    return 1;
}

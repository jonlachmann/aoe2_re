// C_vt61CB58 — unit action class 0x61CB58 (action type 0x15; base: the
// 0x4095A0/0x409600 action in app/S409600). This TU carries the two-argument
// ctor 0x4062D0, moved out of app/free_app.cpp; the type-0x15 load ctor
// 0x406230 (WIP, BActApp view) is still in app/free_app.cpp.
#include "Function.hpp"

// 0x4062D0 — two-argument constructor wrapper, fields +0x30 and +0x40.
extern void __stdcall sub_409600(int a1, int a2);
extern char g_vt_61CB58f;
class Sc4062D0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x2a];
    int field_30;                 // +0x30
    char pad_34[0xc];
    float field_40;               // +0x40
    Sc4062D0* Init_4062D0(int a1, int a2);
};
MATCH_FUNC(0x4062D0)
Sc4062D0* Sc4062D0::Init_4062D0(int a1, int a2)
{
    sub_409600(a1, 1);
    *(void**)this = &g_vt_61CB58f;
    this->type_04 = 0x15;
    this->field_30 = a2;
    this->field_40 = 120.0f;
    return this;
}

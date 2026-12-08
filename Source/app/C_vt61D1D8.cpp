// C_vt61D1D8 — unit action class 0x61D1D8 (action type 0xC; base: the
// 0x4095A0/0x409600 action in app/S409600). This TU carries the load-ctor
// wrapper 0x408ED0 and the five-argument ctor 0x408F00, moved out of
// app/free_app.cpp.
#include "Function.hpp"
#include "app/Tc4095A0.hpp"

// 0x408ED0 — three-argument constructor wrapper with type word 0xc.
extern char g_vt_61D1D8;
class Sc408ED0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc408ED0* Init_408ED0(int a1, int a2);
};
MATCH_FUNC(0x408ED0)
Sc408ED0* Sc408ED0::Init_408ED0(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61D1D8;
    this->type_04 = 0xc;
    return this;
}

extern void __stdcall sub_409600(int a1, int a2);
// 0x408F00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61D1D8f;
class Sc408F00 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc408F00* Init_408F00(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x408F00)
Sc408F00* Sc408F00::Init_408F00(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_61D1D8f;
    this->type_04 = 0xc;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

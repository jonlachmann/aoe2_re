// C_vt61CB58 — unit action class 0x61CB58 (action type 0x15; base: the
// 0x4095A0/0x409600 action in app/S409600). This TU carries the two-argument
// ctor 0x4062D0 and the type-0x15 load ctor 0x406230 (BActApp view), both
// moved out of app/free_app.cpp.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
class BActApp {
public:
    BActApp(int fd, int a2, int a3);  // 0x4095A0
    BActApp(void* unit, int a2);      // 0x409600
    ~BActApp();
    virtual void V0();
};
#endif
#ifndef MATCHED_NATIVE   // (formerly app/free_app.cpp)
// 0x406230 — type-0x15 action load ctor: +0x40 saved from data version 9.41
// on, else 120.0. Matches only as the first function of this TU: VC6 gives
// the read branch its own EH epilogue there (in free_app it was a WIP).
class T_406230 : public BActApp {
public:
    short type_04;                // +0x04
    char pad_06[0x40 - 6];
    float field_40;               // +0x40
    T_406230(int fd, int a2);
};
MATCH_FUNC(0x406230)
T_406230::T_406230(int fd, int a2) : BActApp(fd, a2, 1)
{
    this->type_04 = 0x15;
    if (g_6611fc >= 9.41f)
        sub_4BE980(fd, (char*)&this->field_40, 4);
    else
        this->field_40 = 120.0f;
}
#endif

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

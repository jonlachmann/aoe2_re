// C_vt61C9D4 — unit action class 0x61C9D4 (action type 0xD; base: the
// 0x4095A0/0x409600 action in app/C_vt61C524.cpp). This TU carries the
// load-ctor wrapper 0x405680 and the type-0xD ctor 0x4056B0 (a real C++ ctor
// over the BActApp view), both moved out of app/free_app.cpp.
#include "Function.hpp"
#include "app/Tc4095A0.hpp"

// 0x405680 — three-argument constructor wrapper with type word 0xd.
extern char g_vt_61C9D4;
class Sc405680 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc405680* Init_405680(int a1, int a2);
};
MATCH_FUNC(0x405680)
Sc405680* Sc405680::Init_405680(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61C9D4;
    this->type_04 = 0xd;
    return this;
}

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
// 0x4056B0 — type-0xD action ctor: base 0x409600(unit, 1), target a2.
class T_4056B0 : public BActApp {
public:
    short type_04;                // +0x04
    T_4056B0(void* unit, int a2);
    void Hook_409AD0(int t);
};
MATCH_FUNC(0x4056B0)
T_4056B0::T_4056B0(void* unit, int a2) : BActApp(unit, 1)
{
    this->type_04 = 0xd;
    Hook_409AD0(a2);
}
#endif

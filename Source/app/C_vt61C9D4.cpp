// C_vt61C9D4 — unit action class 0x61C9D4 (action type 0xD; base: the
// 0x4095A0/0x409600 action in app/S409600). This TU carries the load-ctor
// wrapper 0x405680, moved out of app/free_app.cpp; the type-0xD ctor 0x4056B0
// (a real C++ ctor over the BActApp view) is still in app/free_app.cpp.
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

// C_vt626614 — panel_ez screen with vtable 0x626614 (87 slots). Deleting dtor
// 0x51BE20 (slot 0) runs the dtor body 0x51BE40.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td51be40 {
public:
    void Other_51be40();
};
class Sd51BE20 {
public:
    Sd51BE20* D_51BE20(int flags);
};
MATCH_FUNC(0x51BE20)
Sd51BE20* Sd51BE20::D_51BE20(int flags)
{
    ((Td51be40*)this)->Other_51be40();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x51BE40 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B51BE40 {
public:
    virtual void vslot_00(int a1);
    ~B51BE40();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt626614_51BE40 : public B51BE40 {
public:
    virtual void vslot_00(int a1);
    ~C_vt626614_51BE40();
    void* f_7e4;                  // +0x7E4
    char pad_7e8[0x7ec - 0x7e8];
    void* f_7ec;                  // +0x7EC
    void* f_7f0;                  // +0x7F0
    void* f_7f4;                  // +0x7F4
    void* f_7f8;                  // +0x7F8
    void* f_7fc;                  // +0x7FC
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x51BE40)
C_vt626614_51BE40::~C_vt626614_51BE40()
{
    Destroy_4A2120(&f_7e4);
    Destroy_4A2120(&f_7ec);
    Destroy_4A2120(&f_7f0);
    Destroy_4A2120(&f_7f4);
    Destroy_4A2120(&f_7f8);
    Destroy_4A2120(&f_7fc);
}
#endif

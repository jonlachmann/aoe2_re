// C_vt624E2C — panel_ez screen with vtable 0x624E2C (87 slots). Deleting dtor
// 0x4EA710 (slot 0) runs the dtor body 0x4EA780.
#include "Function.hpp"
#include "C_vt624E2C.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4ea780 {
public:
    void Other_4ea780();
};
MATCH_FUNC(0x4EA710)
C_vt624E2C* C_vt624E2C::D_4EA710(int flags)
{
    ((Td4ea780*)this)->Other_4ea780();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4EA730 — reset the child panel pointers; no selection (-1).
MATCH_FUNC(0x4EA730)
void C_vt624E2C::Init_4EA730()
{
    sel_808 = -1;
    f_7ec = 0;
    f_7e4 = 0;
    f_7e8 = 0;
    f_7f0 = 0;
    f_7f4 = 0;
    f_7f8 = 0;
    f_7fc = 0;
    f_800 = 0;
    f_804 = 0;
    f_80c = 0;
}


// 0x4EA780 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).
#include "ui/T51E7F0Entry.hpp"
class B4EA780 {
public:
    virtual void vslot_00(int a1);
    ~B4EA780();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt624E2C_4EA780 : public B4EA780 {
public:
    virtual void vslot_00(int a1);
    ~C_vt624E2C_4EA780();
    void* f_7e4;                  // +0x7E4
    void* f_7e8;                  // +0x7E8
    void* f_7ec;                  // +0x7EC
    void* f_7f0;                  // +0x7F0
    void* f_7f4;                  // +0x7F4
    void* f_7f8;                  // +0x7F8
    void* f_7fc;                  // +0x7FC
    void* f_800;                  // +0x800
    void* f_804;                  // +0x804
    char pad_808[0x80c - 0x808];
    T51E7F0Entry* f_80c;          // +0x80C
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4EA780)
C_vt624E2C_4EA780::~C_vt624E2C_4EA780()
{
    Destroy_4A2120(&f_7ec);
    Destroy_4A2120(&f_7e4);
    Destroy_4A2120(&f_7e8);
    Destroy_4A2120(&f_7f0);
    Destroy_4A2120(&f_7f4);
    Destroy_4A2120(&f_7f8);
    Destroy_4A2120(&f_7fc);
    Destroy_4A2120(&f_800);
    Destroy_4A2120(&f_804);
    if (f_80c)
    {
        delete f_80c;
        f_80c = 0;
    }
}
#endif

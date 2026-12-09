// C_vt625008 — panel_ez screen with vtable 0x625008 (87 slots). Deleting dtor
// 0x4EAE50 (slot 0) runs the dtor body 0x4EAE70.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4eae70 {
public:
    void Other_4eae70();
};
class Sd4EAE50 {
public:
    Sd4EAE50* D_4EAE50(int flags);
};
MATCH_FUNC(0x4EAE50)
Sd4EAE50* Sd4EAE50::D_4EAE50(int flags)
{
    ((Td4eae70*)this)->Other_4eae70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x4EAE70 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B4EAE70 {
public:
    virtual void vslot_00(int a1);
    ~B4EAE70();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt625008_4EAE70 : public B4EAE70 {
public:
    virtual void vslot_00(int a1);
    ~C_vt625008_4EAE70();
    void* f_7e4;                  // +0x7E4
    void* f_7e8;                  // +0x7E8
    void* f_7ec;                  // +0x7EC
    void* f_7f0;                  // +0x7F0
    void* f_7f4;                  // +0x7F4
    void* f_7f8;                  // +0x7F8
    void* f_7fc;                  // +0x7FC
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4EAE70)
C_vt625008_4EAE70::~C_vt625008_4EAE70()
{
    Destroy_4A2120(&f_7e4);
    Destroy_4A2120(&f_7e8);
    Destroy_4A2120(&f_7ec);
    Destroy_4A2120(&f_7f0);
    Destroy_4A2120(&f_7f4);
    Destroy_4A2120(&f_7f8);
    Destroy_4A2120(&f_7fc);
}
#endif

// 0x4EB080 — slot +0x64 (WM_USER): message 0x17CA shows message box 0x2337.
#include "ui/C_vt622060.hpp"
class S4EB080 : public C_vt622060 {
public:
    int Msg_4EB080(unsigned a4, int a5);
};
MATCH_FUNC(0x4EB080)
int S4EB080::Msg_4EB080(unsigned a4, int a5)
{
    if (a4 == 0x17ca)
        M_4A5CE0(0x2337, 0, 0x1c2, 0x64, 1);
    return 1;
}

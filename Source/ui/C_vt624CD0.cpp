// C_vt624CD0 — panel_ez screen with vtable 0x624CD0 (87 slots). Deleting dtor
// 0x4E95B0 (slot 0) runs the dtor body 0x4E95D0.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4e95d0 {
public:
    void Other_4e95d0();
};
class Sd4E95B0 {
public:
    Sd4E95B0* D_4E95B0(int flags);
};
MATCH_FUNC(0x4E95B0)
Sd4E95B0* Sd4E95B0::D_4E95B0(int flags)
{
    ((Td4e95d0*)this)->Other_4e95d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x4E95D0 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B4E95D0 {
public:
    virtual void vslot_00(int a1);
    ~B4E95D0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt624CD0_4E95D0 : public B4E95D0 {
public:
    virtual void vslot_00(int a1);
    ~C_vt624CD0_4E95D0();
    char pad_7e4[0x810 - 0x7e4];
    void* f_810;                  // +0x810
    char pad_814[0x820 - 0x814];
    void* f_820;                  // +0x820
    void* f_824;                  // +0x824
    void* f_828[8];               // +0x828
    void* f_848[8];               // +0x848
    void* f_868;                  // +0x868
    char pad_86c[0x870 - 0x86c];
    void* f_870;                  // +0x870
    void* f_874;                  // +0x874
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E95D0)
C_vt624CD0_4E95D0::~C_vt624CD0_4E95D0()
{
    Destroy_4A2120(&f_810);
    Destroy_4A2120(&f_820);
    Destroy_4A2120(&f_824);
    Destroy_4A2120(&f_868);
    Destroy_4A2120(&f_870);
    Destroy_4A2120(&f_874);
    for (int i = 0; i < 8; i++)
    {
        Destroy_4A2120(&f_828[i]);
        Destroy_4A2120(&f_848[i]);
    }
}
#endif

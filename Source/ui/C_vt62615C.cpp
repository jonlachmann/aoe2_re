// C_vt62615C — panel_ez screen with vtable 0x62615C (87 slots). Deleting dtor
// 0x5052A0 (slot 0) runs the dtor body 0x5052C0.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td5052c0 {
public:
    void Other_5052c0();
};
class Sd5052A0 {
public:
    Sd5052A0* D_5052A0(int flags);
};
MATCH_FUNC(0x5052A0)
Sd5052A0* Sd5052A0::D_5052A0(int flags)
{
    ((Td5052c0*)this)->Other_5052c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x5052C0 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).
#include "ui/C_cluster_49F630.hpp"
class B5052C0 {
public:
    virtual void vslot_00(int a1);
    ~B5052C0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt62615C_5052C0 : public B5052C0 {
public:
    virtual void vslot_00(int a1);
    ~C_vt62615C_5052C0();
    void* f_7e4;                  // +0x7E4
    void* f_7e8;                  // +0x7E8
    void* f_7ec;                  // +0x7EC
    void* f_7f0;                  // +0x7F0
    void* f_7f4;                  // +0x7F4
    void* f_7f8;                  // +0x7F8
    void* f_7fc;                  // +0x7FC
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5052C0)
C_vt62615C_5052C0::~C_vt62615C_5052C0()
{
    g_66EA48.M_49F960("Cancel Dialog");
    Destroy_4A2120(&f_7e4);
    Destroy_4A2120(&f_7e8);
    Destroy_4A2120(&f_7ec);
    Destroy_4A2120(&f_7f0);
    Destroy_4A2120(&f_7f4);
    Destroy_4A2120(&f_7f8);
    Destroy_4A2120(&f_7fc);
}
#endif

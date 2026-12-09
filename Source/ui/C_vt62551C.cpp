// C_vt62551C — panel_ez screen with vtable 0x62551C (87 slots). Deleting dtor
// 0x4F2980 (slot 0) runs the dtor body 0x4F29A0.
#include "Function.hpp"
#include "C_vt62551C.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4f29a0 {
public:
    void Other_4f29a0();
};
MATCH_FUNC(0x4F2980)
C_vt62551C* C_vt62551C::D_4F2980(int flags)
{
    ((Td4f29a0*)this)->Other_4f29a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x4F29A0 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B4F29A0 {
public:
    virtual void vslot_00(int a1);
    ~B4F29A0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt62551C_4F29A0 : public B4F29A0 {
public:
    virtual void vslot_00(int a1);
    ~C_vt62551C_4F29A0();
    void* f_7e4;                  // +0x7E4
    void* f_7e8;                  // +0x7E8
    void* f_7ec;                  // +0x7EC
    void* f_7f0;                  // +0x7F0
    void* f_7f4;                  // +0x7F4
    void* f_7f8;                  // +0x7F8
    void* f_7fc;                  // +0x7FC
    void* f_800;                  // +0x800
    void* f_804;                  // +0x804
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F29A0)
C_vt62551C_4F29A0::~C_vt62551C_4F29A0()
{
    Destroy_4A2120(&f_7e4);
    Destroy_4A2120(&f_7e8);
    Destroy_4A2120(&f_7f0);
    Destroy_4A2120(&f_7f4);
    Destroy_4A2120(&f_7f8);
    Destroy_4A2120(&f_7fc);
    Destroy_4A2120(&f_800);
    Destroy_4A2120(&f_804);
    Destroy_4A2120(&f_7ec);
}
#endif

// 0x4F3190 — with a saved game selected, hand its name to the main menu's
// join path (0x4F1390) and drop this screen.
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt6251E4.hpp"
MATCH_FUNC(0x4F3190)
void C_vt62551C::Load_4F3190()
{
    if (*(char*)list_7f0->M_4BCE80()) {
        C_vt6251E4* menu = (C_vt6251E4*)g_66EA48.M_49F630("Main Menu");
        if (menu) {
            menu->M_4F1390(list_7f0->M_4BCE80());
            g_66EA48.M_49F960("Load Multiplayer Saved Game Screen");
        }
    }
}

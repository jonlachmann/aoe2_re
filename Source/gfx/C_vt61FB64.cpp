// C_vt61FB64 — vtable class 0x61FB64: a panel_ez game screen (base dtor
// 0x4B11A0) that owns the "Open Dialog" / "New Dialog" popups.
#include "Function.hpp"
#include "gfx/C_vt61FB64.hpp"
#include "ui/C_cluster_49F630.hpp"   // the panel system g_66EA48

extern void __cdecl sub_5F90B0(void* p);
class Td44d3c0 {
public:
    void Other_44d3c0();
};
MATCH_FUNC(0x44D3A0)
C_vt61FB64* C_vt61FB64::D_44D3A0(int flags)
{
    ((Td44d3c0*)this)->Other_44d3c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x44D3C0 — destructor body: destroy the two popups by name, drop the
// +0x804 and seven +0x808 children (0x4A2120), clear +0x800, then the
// screen base dtor 0x4B11A0.
class P44D3C0;
class B44D3C0_4B11A0 {
public:
    virtual void vslot_00();
    ~B44D3C0_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x800 - 4];
};
class C_vt61FB64_44D3C0 : public B44D3C0_4B11A0 {
public:
    int field_800;
    P44D3C0* field_804;
    P44D3C0* items_808[7];
    virtual void vslot_00();
    ~C_vt61FB64_44D3C0();
};
MATCH_FUNC(0x44D3C0)
C_vt61FB64_44D3C0::~C_vt61FB64_44D3C0()
{
    g_66EA48.M_49F960("Open Dialog");
    g_66EA48.M_49F960("New Dialog");
    Destroy_4A2120(&field_804);
    for (int i = 0; i < 7; i++)
        Destroy_4A2120(&items_808[i]);
    field_800 = 0;
}
#endif

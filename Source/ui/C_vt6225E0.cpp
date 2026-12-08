// C_vt6225E0 — the 0x6225E0-vtable panel_ez screen base (89 slots): ctor
// 0x4B0F30 runs the panel_ez ctor 0x4A2370, dtor body 0x4B11A0 runs the
// panel_ez dtor 0x4A2C00; the game screens at 0x44xxxx call 0x4B0F30/0x4B11A0
// as their base ctor/dtor; deleting dtor 0x4B0F80.
// Own fields from +0x7E4 (the panel_ez part ends below it):
//   +0x7E4, +0x7E8 (panel focused before this screen), +0x7EC (0x5C07A0
//   object), +0x7F0/+0x7F4/+0x7F8 (default 11), +0x7FC.
// Guest-only: the ctor/dtor carry the guest layout (vptr shadow bases).
#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/C_cluster_49F630.hpp"

#ifndef MATCHED_NATIVE
// 0x4B0F30 — constructor: panel_ez ctor (0x4A2370) with the name argument,
// zero +0x7E4/+0x7E8/+0x7EC/+0x7FC, +0x7F0..+0x7F8 = 11, then install the
// 0x6225E0 vtable word. The class name carries the address for the ctor symbol.
class C_vt6225E0_4B0F30 : public C_vt622060_4A2370 {
public:
    char pad_f8[0x7e4 - 0xf8];
    int field_7e4;                // +0x7E4
    int field_7e8;                // +0x7E8
    int field_7ec;                // +0x7EC
    int field_7f0;                // +0x7F0
    int field_7f4;                // +0x7F4
    int field_7f8;                // +0x7F8
    int field_7fc;                // +0x7FC
    C_vt6225E0_4B0F30(char* a1);
};

MATCH_FUNC(0x4B0F30)
C_vt6225E0_4B0F30::C_vt6225E0_4B0F30(char* a1)
    : C_vt622060_4A2370(a1)
{
    field_7e4 = 0;
    field_7e8 = 0;
    field_7ec = 0;
    field_7f0 = 11;
    field_7f4 = 11;
    field_7f8 = 11;
    field_7fc = 0;
    *(int*)((char*)this + 0) = 0x6225E0;
}

// 0x4B11A0 — destructor body: reinstall the 0x6225E0 vtable, clear the panel
// system's current panel when it has none (0x49F910/0x49F850), give the
// parent (+0x40) a full redraw and hand its focus back to the +0x7E8 panel,
// then the panel_ez dtor 0x4A2C00 (shadow base B4B11A0) finishes.
class B4B11A0 {
public:
    virtual void vslot_00(int a1);
    ~B4B11A0();                   // 0x4A2C00
    char pad_04[0x40 - 4];
    C_vt621F6C* field_40;         // +0x40 parent panel
    char pad_44[0x7e4 - 0x44];
};
class C_vt6225E0_4B11A0 : public B4B11A0 {
public:
    int field_7e4;                // +0x7E4
    C_vt621F6C* field_7e8;        // +0x7E8 panel to refocus on close
    virtual void vslot_00(int a1);
    ~C_vt6225E0_4B11A0();
};

#endif

extern void __cdecl sub_5F90B0(void* p);
class Td4b11a0 {
public:
    void Other_4b11a0();
};
class Sd4B0F80 {
public:
    Sd4B0F80* D_4B0F80(int flags);
};
MATCH_FUNC(0x4B0F80)
Sd4B0F80* Sd4B0F80::D_4B0F80(int flags)
{
    ((Td4b11a0*)this)->Other_4b11a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE

MATCH_FUNC(0x4B11A0)
C_vt6225E0_4B11A0::~C_vt6225E0_4B11A0()
{
    if (!g_66EA48.M_49F910())
        g_66EA48.M_49F850(0);
    if (field_40)
    {
        field_40->slot_08(2);
        field_40->SetCurrChild_4A1DD0(field_7e8);
    }
}
#endif

// 0x4B1220 — thiscall forwarder to 0x4A5C10.
class T4A5C10 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int a1);   // +0x20 palette/rect refresh
    void* Other_4A5C10(int a2);
};
class S4B1220 {
public:
    void* M_4B1220(int a2);
};
MATCH_FUNC(0x4B1220)
void* S4B1220::M_4B1220(int a2)
{
    return ((T4A5C10*)this)->Other_4A5C10(a2);
}


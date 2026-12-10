// C_vt625A6C — panel_ez screen with vtable 0x625A6C (87 slots). Deleting dtor
// 0x4FFD50 (slot 0) runs the dtor body 0x4FFD70. 0x4FFDE0/0x4FFE00 (forwarders
// through the +0x7E4 text object, called by the game object with string ids)
// sit in the same address run before the next screen's 0x5001F0.
#include "Function.hpp"
#include "C_vt625A6C.hpp"

// 0x4FFC10 — the "Multiplayer Wait Screen" constructor (vtable 0x625A6C,
// "scr2"): a full-screen text (+0x7E4) and a hidden-frame button +0x7EC (id
// 0x3EA). Address-suffixed view over a local screen base (ctor 0x4B9B30 /
// dtor 0x4B9B50 = EH state 0), like 0x4F2390.
#include "ui/C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"
extern char g_vt_625a6c;
extern char g_662be0[];
class TScr4FFC10 {                // local view kept: real base ctor/dtor for the EH frame
public:
    TScr4FFC10(char* name);       // 0x4B9B30
    ~TScr4FFC10();                // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetF8_4A3410(int a, int b);
    int M_4A4830(void* parent, C_vt621F6C** out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A3D40(void* parent, C_vt621F6C** out, int id, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt625A6C_4FFC10 : public TScr4FFC10 {
public:
    C_vt625A6C_4FFC10();
    C_vt621F6C* field_7e4;        // +0x7E4
    C_vt621F6C* field_7e8;        // +0x7E8
    C_vt621F6C* field_7ec;        // +0x7EC
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4FFC10)
C_vt625A6C_4FFC10::C_vt625A6C_4FFC10() : TScr4FFC10("Multiplayer Wait Screen")
{
    *(void**)this = &g_vt_625a6c;
    field_7e8 = 0;
    field_7e4 = 0;
    field_7ec = 0;
    int dd = g_6645c4->field_6c;
    if (!M_4B9B60(dd, "scr2", 0xc384, 0)) {
        field_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetF8_4A3410(0x280, 0x1e0);
    M_4A4830(this, &field_7e4, g_662be0, 0x28, 0x28, 0x230, 0x190, 4, 1, 1, 1);
    if (M_4A3D40(this, &field_7ec, 0x3ea, 0, 0, 0, 0, 0, -1, -1, 0)) {
        field_7ec->slot_05(1);
        field_7ec->slot_06(9, 4, 4, 4, 4, 0x11, 0x11, 0x11, 0x11, 0, 0, 0, 0);
    }
}
#endif

extern void __cdecl sub_5F90B0(void* p);

class Td4ffd70 {
public:
    void Other_4ffd70();
};
MATCH_FUNC(0x4FFD50)
C_vt625A6C* C_vt625A6C::D_4FFD50(int flags)
{
    ((Td4ffd70*)this)->Other_4ffd70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4FFD70 — dtor: release the child panels (+0x7E4/+0x7EC, 0x4A2120), then
// the screen base dtor 0x4B9B50 (address-suffixed view, like 0x503E00).
#include "ui/C_vt622060.hpp"
#include "sim/C_vt62C1E0.hpp"
class B4FFD70 {
public:
    virtual void vslot_00(int a1);
    ~B4FFD70();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt625A6C_4FFD70 : public B4FFD70 {
public:
    virtual void vslot_00(int a1);
    ~C_vt625A6C_4FFD70();
    void* field_7e4;              // +0x7E4
    void* field_7e8;              // +0x7E8
    void* field_7ec;              // +0x7EC
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4FFD70)
C_vt625A6C_4FFD70::~C_vt625A6C_4FFD70()
{
    Destroy_4A2120(&field_7e4);
    Destroy_4A2120(&field_7ec);
}
#endif

// sub_4FFDE0 (VA 0x4FFDE0) - member: forwards (arg, 0) through virtual slot
// 0xfc of the object at +0x7e4.
#include "ui/S4FFDE0.hpp"   // T4FFDE0 / S4FFDE0 / T4FFE00 / S4FFE00

MATCH_FUNC(0x4FFDE0)
void S4FFDE0::M_4FFDE0(int v)
{
    field_7e4->Vat_fc(v, 0);
}

// sub_4FFE00 (VA 0x4FFE00) - member: forwards the arg through virtual slot
// 0xf8 of the object at +0x7e4.

MATCH_FUNC(0x4FFE00)
void S4FFE00::M_4FFE00(int v)
{
    field_7e4->Vat_f8(v);
}

// 0x4FFE20 — slot +0xC4 (child notify): the +0x7EC button -> game 0x41F5F0;
// else the panel_ez handler.
class S4FFE20 : public C_vt622060 {
public:
    char pad_484[0x7ec - 0x484];
    C_vt621F6C* field_7ec;        // +0x7EC
    int Notify_4FFE20(C_vt621F6C* who, int code, int a3, int a4);
};
MATCH_FUNC(0x4FFE20)
int S4FFE20::Notify_4FFE20(C_vt621F6C* who, int code, int a3, int a4)
{
    if (who && who == field_7ec && code == 1)
    {
        g_6645c4->M_41F5F0();
        return 1;
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}

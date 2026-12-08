// C_vt622F54 — panel_ez screen base with vtable 0x622F54 (87 slots): ctor
// 0x4B9B30 runs the panel_ez ctor 0x4A2370 and installs the vtable, dtor body
// 0x4B9B50 reinstalls it and runs the panel_ez dtor 0x4A2C00, deleting dtor
// 0x4B9B10 (slot 0). The remaining bodies 0x4B9B60..0x4B9BB0 sit in the same
// address run; 0x4B9B90/0x4B9BA0/0x4B9BB0 are slots that many later screens
// inherit (0x4B9BB0 is slot 52, the fading set-active override).
#include "Function.hpp"
#include "ui/C_vt622060.hpp"   // panel_ez C_vt622060 (0x4B9B60 forwards to M_4A23E0)

extern void __cdecl sub_5F90B0(void* p);

class Td4b9b50 {
public:
    void Other_4b9b50();
};
class Sd4B9B10 {
public:
    Sd4B9B10* D_4B9B10(int flags);
};
MATCH_FUNC(0x4B9B10)
Sd4B9B10* Sd4B9B10::D_4B9B10(int flags)
{
    ((Td4b9b50*)this)->Other_4b9b50();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4B9B30 — construct via helper then install vtable 0x622F54.
extern char g_vt_622F54;
class Tc4A2370 {
public:
    void Other_4A2370(int a1);
};
class Sc4B9B30 {
public:
    Sc4B9B30* Init_4B9B30(int a1);
};
MATCH_FUNC(0x4B9B30)
Sc4B9B30* Sc4B9B30::Init_4B9B30(int a1)
{
    ((Tc4A2370*)this)->Other_4A2370(a1);
    *(void**)this = &g_vt_622F54;
    return this;
}

// 0x4B9B50 — install the vtable at 0x622F54 then forward.
extern char g_vt_622F54;
class T4A2C00 {
public:
    void Other_4A2C00();
};
class S4B9B50 {
public:
    void M_4B9B50();
};
MATCH_FUNC(0x4B9B50)
void S4B9B50::M_4B9B50()
{
    *(void**)this = &g_vt_622F54;
    ((T4A2C00*)this)->Other_4A2C00();
}

// 0x4B9B60 — ten-argument thiscall forwarder to 0x4A23E0 on the same object
// (ecx is never touched), returns the nonzero flag. The callee is the
// C_vt622060 info-script setup (C_vt621F6C.cpp).
class S4B9B60 {
public:
    int M_4B9B60(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x4B9B60)
int S4B9B60::M_4B9B60(int a1, int a2, int a3, int a4)
{
    return ((C_vt622060*)this)->M_4A23E0(a1, 0, (char*)a2, a3, 1, 0, 0, 0, 0, a4) != 0;
}


// 0x4B9B90 — tail-call forwarder to 0x4A2F40.
extern void sub_4A2F40();
MATCH_FUNC(0x4B9B90)
void __cdecl sub_4B9B90()
{
    sub_4A2F40();
}

// 0x4B9BA0 — run the cleanup helper and report success.
class T4A1440 {
public:
    void Other_4A1440();
};
class S4B9BA0 {
public:
    int M_4B9BA0();
};
MATCH_FUNC(0x4B9BA0)
int S4B9BA0::M_4B9BA0()
{
    ((T4A1440*)this)->Other_4A1440();
    return 0;
}

// 0x4B9BB0 — panel_ez (vtable 0x622F54) slot 52 (+0xD0), the set-active
// override around the base 0x4A5C10. When the panel is not the current
// g_73E350 one, a1 is set and the +0x20 draw area's surface is in mode
// +0x3D == 2 (or +0x3C == 1), fade it out first: snapshot the palette (the
// +0x210 HPALETTE through GetPaletteEntries, else the area's own 0x461C70
// copy), 0x422FF0(black, 0.13) then clear (0x460180) and release (0x45EF10).
// After the base call, fade back in: 0x422FF0(mode 2 with the snapshot),
// redraw through slot +0x54, 0x422FF0(mode 1), release, 0x422FF0(mode 2, 0.13).
// Finally, when a1 differs from the old +0x78 and +0x78 is now set, record
// this panel in g_73E350. Locals are written colour-first, then the
// not-current flag, then the old +0x78 (that order fixes the prologue).
// Guest-only: GetPaletteEntries is a GDI32 import.
#ifndef MATCHED_NATIVE
struct T4B9BB0Rgb { unsigned char r, g, b, f; };
class T4B9BB0Surf {
public:
    char pad_00[0x3c];
    unsigned char field_3c;       // +0x3C
    unsigned char field_3d;       // +0x3D
    void M_45EF10(int a1);
};
class T4B9BB0Area {
public:
    T4B9BB0Surf* field_0;         // +0x00
    void CopyPalette_461C70(void* dest);
    void M_460180(int a1, int a2);
};
extern void __cdecl sub_422FF0(T4B9BB0Area* area, T4B9BB0Rgb c, float f, int mode, void* pal, int a6, int a7);
extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(void* pal, unsigned int start, unsigned int n, void* out);
class S4B9BB0;
extern S4B9BB0* g_73E350;
class S4B9BB0 {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();         // +0x54 redraw
    char pad_04[0x20 - 4];
    T4B9BB0Area* field_20;        // +0x20 draw area
    char pad_24[0x78 - 0x24];
    int field_78;                 // +0x78 active
    char pad_7c[0x210 - 0x7c];
    void* field_210;              // +0x210 palette (HPALETTE)
    void Other_4A5C10(int a1);
    void M_4B9BB0(int a1);
};
MATCH_FUNC(0x4B9BB0)
void S4B9BB0::M_4B9BB0(int a1)
{
    int old78;
    bool notFocus;
    T4B9BB0Rgb c;
    unsigned char pal[0x400];
    c.r = 0;
    c.g = 0;
    c.b = 0;
    c.f = 0;
    notFocus = (this != g_73E350);
    old78 = field_78;
    if (field_20 != 0 && field_20->field_0 != 0 && a1 != 0 && notFocus
        && (field_20->field_0->field_3d == 2 || field_20->field_0->field_3c == 1))
    {
        c.r = 0;
        c.g = 0;
        c.b = 0;
        if (field_210 == 0)
            field_20->CopyPalette_461C70(pal);
        else
            GetPaletteEntries(field_210, 0, 0x100, pal);
        sub_422FF0(field_20, c, 0.13f, 1, 0, -1, -1);
        field_20->M_460180(0, 0);
        field_20->field_0->M_45EF10(0);
    }
    Other_4A5C10(a1);
    if (field_20 != 0 && field_20->field_0 != 0 && a1 != 0 && notFocus
        && (field_20->field_0->field_3d == 2 || field_20->field_0->field_3c == 1))
    {
        sub_422FF0(field_20, c, 0.0f, 2, pal, -1, -1);
        Vt_21();
        sub_422FF0(field_20, c, 0.0f, 1, 0, -1, -1);
        field_20->field_0->M_45EF10(0);
        sub_422FF0(field_20, c, 0.13f, 2, pal, -1, -1);
    }
    if (a1 != old78 && field_78 != 0)
        g_73E350 = this;
}
#endif

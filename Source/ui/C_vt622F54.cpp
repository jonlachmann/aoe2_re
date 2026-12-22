// TScreenPanel — panel_ez screen base with vtable 0x622F54 (87 slots): ctor
// 0x4B9B30 runs the panel_ez ctor 0x4A2370 and installs the vtable, dtor body
// 0x4B9B50 reinstalls it and runs the panel_ez dtor 0x4A2C00, deleting dtor
// 0x4B9B10 (slot 0). The remaining bodies 0x4B9B60..0x4B9BB0 sit in the same
// address run; 0x4B9B90/0x4B9BA0/0x4B9BB0 are slots that many later screens
// inherit (0x4B9BB0 is slot 52, the fading set-active override).
#include "Function.hpp"
#include "C_vt622F54.hpp"
#include "ui/C_vt622060.hpp"   // panel_ez TEasy_Panel (0x4B9B60 forwards to M_4A23E0)

extern void __cdecl sub_5F90B0(void* p);

class Td4b9b50 {
public:
    void Other_4b9b50();
};
MATCH_FUNC(0x4B9B10)
TScreenPanel* TScreenPanel::D_4B9B10(int flags)
{
    this->Dtor_4B9B50();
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

// 0x4B9B50 — install the vtable at 0x622F54 then forward.
extern char g_vt_622F54;
class T4A2C00 {
public:
    void Other_4A2C00();
};

// 0x4B9B90 — tail-call forwarder to 0x4A2F40.
extern void sub_4A2F40();

// 0x4B9BA0 — run the cleanup helper and report success.
#include "ui/C_TribePopUpHelp.hpp"   // folded: T4A1160, T4A1440

// 0x4B9BB0 — panel_ez (vtable 0x622F54) slot 52 (+0xD0), the set-active
// override around the base 0x4A5C10. When the panel is not the current
// g_screen_panel_73e350 one, a1 is set and the +0x20 draw area's surface is in mode
// +0x3D == 2 (or +0x3C == 1), fade it out first: snapshot the palette (the
// +0x210 HPALETTE through GetPaletteEntries, else the area's own 0x461C70
// copy), 0x422FF0(black, 0.13) then clear (0x460180) and release (0x45EF10).
// After the base call, fade back in: 0x422FF0(mode 2 with the snapshot),
// redraw through slot +0x54, 0x422FF0(mode 1), release, 0x422FF0(mode 2, 0.13).
// Finally, when a1 differs from the old +0x78 and +0x78 is now set, record
// this panel in g_screen_panel_73e350. Locals are written colour-first, then the
// not-current flag, then the old +0x78 (that order fixes the prologue).
// Guest-only: GetPaletteEntries is a GDI32 import.
#ifndef MATCHED_NATIVE
#include "gfx/PaletteEntry.hpp"   // folded: T45F5C0Entry, TPalEntry446840, DAPalEntry, PalEntry422FF0, T4B9BB0Rgb, TPalEntry44, TPalEntry49
class T4B9BB0Surf {
public:
    char pad_00[0x3c];
    unsigned char field_3c;       // +0x3C
    unsigned char field_3d;       // +0x3D
    void Present_45EF10(int a1);
};
class T4B9BB0Area {
public:
    T4B9BB0Surf* field_0;         // +0x00
    void CopyPalette_461C70(void* dest);
    void Fill_460180(int a1, int a2);
};
extern void __cdecl sub_422FF0(T4B9BB0Area* area, PaletteEntry c, float f, int mode, void* pal, int a6, int a7);
extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(void* pal, unsigned int start, unsigned int n, void* out);
class TScreenPanel;
extern TScreenPanel* g_screen_panel_73e350;
#endif

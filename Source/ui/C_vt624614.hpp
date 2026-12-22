// TRIBE_Screen_Credits — the "Credits Screen" (vtable 0x624614, 87 slots,
// panel_ez-derived; ctor 0x4D6120, dtor 0x4D63F0, deleting dtor 0x4D63D0 in
// ui/free_ui.cpp). Hosts the scrolling credits list (TRIBE_Panel_Credits, +0x7E4) read
// from data\list.cr, three background pictures (+0xC00) and the credits music
// stream (+0xC24). Fields are added at their offsets as bodies match.
#pragma once
#include "ui/C_vt622060.hpp"

// vtable 0x624614 (was C_vt624614)
class TRIBE_Screen_Credits : public TEasy_Panel {
public:
    TRIBE_Screen_Credits();                 // 0x4D6120
    char pad_484[0x7e4 - 0x484];
    TPanel* credits_7e4;        // +0x7E4 credits list (TRIBE_Panel_Credits)
    int field_7e8;                // +0x7E8
    int field_7ec;                // +0x7EC
    int time_7f0;                // +0x7F0
    int time_7f4;                // +0x7F4
    int field_7f8;                // +0x7F8
    int pal_7fc[256];             // +0x7FC palette snapshot for the fades
    unsigned char rgb_bfc[4];     // +0xBFC fade target colour (passed as a dword)
    TShape* pics_c00[3];   // +0xC00 background pictures ([0] = the screen's own)
    int field_c0c[4];             // +0xC0C
    int field_c1c;                // +0xC1C
    int code_c20;                // +0xC20
    int music_c24;                // +0xC24 music stream (-1 = none)

    void Draw_4B9B90();              // 0x4B9B90 screen draw
    int Idle_4D64B0();            // slot +0x4C idle: fade/picture cycle
    void Draw_4D6730();           // slot +0x30 draw
    int Key_4D67B0(int key, int a2, int alt, int ctrl, int shift); // slot +0x58
    int Notify_4D67D0(TPanel* who, int code, int a3, int a4);  // slot +0xC4
    void Exit_4D6810();
    TRIBE_Screen_Credits* D_4D63D0(int flags);   // 0x4D63D0 scalar deleting dtor
    int M_4D64A0(int a1, int a2, int a3, int a4, int a5);
};

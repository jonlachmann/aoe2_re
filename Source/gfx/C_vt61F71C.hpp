// C_vt61F71C — vtable class 0x61F71C: a panel_ez game screen (base ctor
// 0x4B0F30 / dtor 0x4B11A0) with a child at +0x804 and three buttons at
// +0x808..+0x810 that report 0/1/2 to the parent (+0x40).
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_btn.hpp"

class C_vt61F71C : public C_vt622060 {
public:
    char pad_484[0x800 - 0x484];
    unsigned char button_set_800;      // +0x800 button set (0..4)
    char pad_801[3];
    C_vt621F6C* text_804;        // +0x804 message text
    C_pnl_btn* buttons_808[3];    // +0x808 buttons (parent code 0/1/2)

    int Setup_4B0FA0(void* area, C_vt621F6C* parent, int w, int h, char* pic, int pal, int a7);
    int Setup_44C870(C_vt621F6C* parent, char* pic, int pal, int w, int h, char mode, int text,
                     int bw, int bh, int font);

    int Notify_44CB40(void* who, int code, int a3, int a4);
    int M_4A6360(void* who, int code, int a3, int a4);
    C_vt61F71C* D_44C7D0(int flags);   // 0x44C7D0 scalar deleting dtor (slot 0)
};

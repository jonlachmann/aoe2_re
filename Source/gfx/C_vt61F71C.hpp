// C_vt61F71C — vtable class 0x61F71C: a panel_ez game screen (base ctor
// 0x4B0F30 / dtor 0x4B11A0) with a child at +0x804 and three buttons at
// +0x808..+0x810 that report 0/1/2 to the parent (+0x40).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt6225E0.hpp"   // TDialogPanel
#include "ui/C_pnl_btn.hpp"

class C_vt61F71C : public TDialogPanel {
public:
    unsigned char button_set_800;      // +0x800 button set (0..4)
    char pad_801[3];
    TPanel* text_804;        // +0x804 message text
    TButtonPanel* buttons_808[3];    // +0x808 buttons (parent code 0/1/2)

    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    int Setup_44C870(TPanel* parent, char* pic, int pal, int w, int h, char mode, PTRINT text,
                     int bw, int bh, int font);

    int Notify_44CB40(void* who, int code, int a3, int a4);
    C_vt61F71C* D_44C7D0(int flags);   // 0x44C7D0 scalar deleting dtor (slot 0)
};

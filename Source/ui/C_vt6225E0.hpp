// TDialogPanel — vtable class 0x6225E0. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

// panel_ez screen base (0x6225E0): own fields from +0x7E4 (see C_vt6225E0.cpp).
// vtable 0x6225E0 (was C_vt6225E0)
class TDialogPanel : public TEasy_Panel {
public:
    char pad_484[0x7e4 - 0x484];
    int field_7e4;                // +0x7E4
    TPanel* prev_focus_7e8;        // +0x7E8 panel focused before this screen
    TPanel* owner_7ec;        // +0x7EC owner panel the screen is centred on
    int field_7f0;                // +0x7F0 (default 11)
    int field_7f4;                // +0x7F4 (default 11)
    int field_7f8;                // +0x7F8 (default 11)
    int field_7fc;                // +0x7FC

    TDialogPanel* D_4B0F80(int flags);   // 0x4B0F80 scalar deleting dtor (slot 0)
    int Setup_4B0FA0(TDrawArea* area, TPanel* owner, int w, int h,
                     char* pic, int picId, int a7);    // slot +0x160
    int Setup_4B10C0(TDrawArea* area, TPanel* owner, int w, int h,
                     int a5, int a6);                  // slot +0x15C
    void* M_4B1220(int a2);
};

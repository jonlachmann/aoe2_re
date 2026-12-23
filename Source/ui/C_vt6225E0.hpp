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
#include "ui/tdialog_panel_fields.inc"

    TDialogPanel* D_4B0F80(int flags);   // 0x4B0F80 scalar deleting dtor (slot 0)
    int Setup_4B0FA0(TDrawArea* area, TPanel* owner, int w, int h,
                     char* pic, int picId, int a7);    // slot +0x160
    int Setup_4B10C0(TDrawArea* area, TPanel* owner, int w, int h,
                     int a5, int a6);                  // slot +0x15C
    void* M_4B1220(int a2);
};

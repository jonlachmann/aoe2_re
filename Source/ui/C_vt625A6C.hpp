// TRIBE_Screen_MP_Wait — vtable class 0x625A6C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

// "Multiplayer Wait Screen" (panel_ez; ctor 0x4FFC10, dtor 0x4FFD70).
// vtable 0x625A6C (was C_vt625A6C)
class TRIBE_Screen_MP_Wait : public TEasy_Panel {
public:
    char pad_484[0x7e4 - 0x484];
    TPanel* text_7e4;        // +0x7E4 full-screen text
    TPanel* panel_7e8;        // +0x7E8
    TPanel* x_btn_7ec;        // +0x7EC hidden-frame button (id 0x3EA)
    TRIBE_Screen_MP_Wait* D_4FFD50(int flags);   // 0x4FFD50 scalar deleting dtor (slot 0)
    int Notify_4FFE20(TPanel* who, int code, int a3, int a4);   // slot +0xC4
};

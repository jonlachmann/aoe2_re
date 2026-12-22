// TRIBE_Dialog_Menu — vtable class 0x61F5B8. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_btn.hpp"

// The in-game "Menu Dialog" (screen base 0x6225E0, ctor 0x44BD30): up to
// eleven 220x30 buttons at +0x800; 0x44C1E0 acts on the pressed button id.
// vtable 0x61F5B8 (was C_vt61F5B8)
class TRIBE_Dialog_Menu : public TEasy_Panel {
public:
    char pad_484[0x800 - 0x484];
    TButtonPanel* buttons_800[11];   // +0x800
    char pad_82c[0x830 - 0x82c];  // +0x82C: sizeof 0x830 (new(0x830) before the ctor 0x44BD30 in 0x4E36B0)

    TRIBE_Dialog_Menu* D_44C150(int flags);
    int Notify_44C1E0(TPanel* who, int code, int id, int id2);   // slot +0xC4
};

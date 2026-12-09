// C_vt61F268 — the "Help Dialog" screen (vtable 0x61F268, panel_ez-derived:
// base ctor 0x4B0F30 / dtor 0x4B11A0). Setup 0x44B500 builds the buttons;
// +0x800 is the help topic string id, +0x804 the screen to return to.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

class C_vt61F268 : public C_vt622060 {
public:
    char pad_484[0x800 - 0x484];
    int topic_800;                // +0x800 help topic (string id)
    char back_804[0x100];         // +0x804 screen to reactivate on close
    C_vt621F6C* field_904;        // +0x904
    C_vt621F6C* field_908;        // +0x908
    C_vt621F6C* ok_90c;           // +0x90C ok button
    C_vt621F6C* help_910;         // +0x910 more-help button (WinHelp)

    int M_44B860(void* who, int code, int a3, int a4);
    int M_44B920(int a1, int x, int y, int a4, int a5);
    C_vt61F268* D_44B3E0(int flags);   // 0x44B3E0 scalar deleting dtor (slot 0)
};

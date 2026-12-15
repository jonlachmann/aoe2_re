// C_vt625A6C — vtable class 0x625A6C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

// "Multiplayer Wait Screen" (panel_ez; ctor 0x4FFC10, dtor 0x4FFD70).
class C_vt625A6C : public C_vt622060 {
public:
    char pad_484[0x7e4 - 0x484];
    C_vt621F6C* field_7e4;        // +0x7E4 full-screen text
    C_vt621F6C* field_7e8;        // +0x7E8
    C_vt621F6C* field_7ec;        // +0x7EC hidden-frame button (id 0x3EA)
    C_vt625A6C* D_4FFD50(int flags);   // 0x4FFD50 scalar deleting dtor (slot 0)
    int Notify_4FFE20(C_vt621F6C* who, int code, int a3, int a4);   // slot +0xC4
};

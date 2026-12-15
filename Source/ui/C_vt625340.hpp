// C_vt625340 — vtable class 0x625340. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

// "Main Error Screen" (panel_ez, 0x7F0 bytes; ctor 0x4F2390, dtor 0x4F2510).
class C_vt625340 : public C_vt622060 {
public:
    char pad_484[0x7e4 - 0x484];
    C_vt621F6C* field_7e4;        // +0x7E4 full-screen text
    C_vt621F6C* field_7e8;        // +0x7E8 OK button
    C_vt621F6C* field_7ec;        // +0x7EC hidden-frame button (id 0x3EA)
    C_vt625340* D_4F24F0(int flags);   // 0x4F24F0 scalar deleting dtor (slot 0)
    int Notify_4F2580(C_vt621F6C* who, int code, int a3, int a4);   // slot +0xC4
};

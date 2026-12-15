// C_vt624E2C — vtable class 0x624E2C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

// panel_ez screen (87 slots), child panels +0x7E4..+0x804, picture +0x80C.
class C_vt624E2C : public C_vt622060 {
public:
    char pad_484[0x7e4 - 0x484];
    C_vt621F6C* topic_list_7e4;            // +0x7E4 list
    C_vt621F6C* f_7e8;            // +0x7E8
    C_vt621F6C* f_7ec;            // +0x7EC
    C_vt621F6C* text_7f0;            // +0x7F0
    C_vt621F6C* f_7f4;            // +0x7F4
    C_vt621F6C* f_7f8;            // +0x7F8
    C_vt621F6C* f_7fc;            // +0x7FC
    C_vt621F6C* f_800;            // +0x800
    C_vt621F6C* f_804;            // +0x804
    int sel_808;                  // +0x808 current selection (-1 = none)
    T51E7F0Entry* f_80c;          // +0x80C

    C_vt624E2C* D_4EA710(int flags);   // 0x4EA710 scalar deleting dtor (slot 0)
    void Init_4EA730();
    int Notify_4EA870(C_vt621F6C* who, int code, int id1, int id2);   // slot +0xC4
};

// C_vt626614 — vtable class 0x626614. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_btn.hpp"

// The "Load Scenario" style screen ("scr2", 0xC384): a scenario list (+0x7EC,
// filled from "<dir>*.scn" by 0x51BEE0) with its scroll bar and buttons.
class C_vt626614 : public C_vt622060 {
public:
    char pad_484[0x7e4 - 0x484];
    C_vt621F6C* title_7e4;        // +0x7E4 title
    C_vt621F6C* select_label_7e8;        // +0x7E8
    C_pnl_lst* list_7ec;          // +0x7EC scenario list
    C_vt621F6C* scrollbar_7f0;        // +0x7F0 scroll bar
    C_pnl_btn* ok_btn_7f4;         // +0x7F4 load button
    C_pnl_btn* cancel_btn_7f8;         // +0x7F8 cancel button
    C_pnl_btn* delete_btn_7fc;         // +0x7FC delete button
    void Fill_51BEE0();
    int Notify_51BFB0(C_vt621F6C* who, int code, int a3, int a4);   // slot +0xC4
    C_vt626614* D_51BE20(int flags);   // 0x51BE20 scalar deleting dtor (slot 0)
};

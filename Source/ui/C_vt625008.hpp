// C_vt625008 — vtable class 0x625008. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

#include "ui/C_vt622060.hpp"

// "Load Saved Game Screen" (panel_ez, 0x800 bytes).
class C_pnl_lst;
class C_pnl_btn;
class C_vt625008 : public C_vt622060 {
public:
    char pad_484[0x7e4 - 0x484];
    C_vt621F6C* title_7e4;            // +0x7E4 title
    C_vt621F6C* caption_7e8;            // +0x7E8 caption
    C_pnl_lst* list_7ec;          // +0x7EC saved/recorded game list
    C_vt621F6C* scroll_7f0;            // +0x7F0 scroll bar
    C_pnl_btn* load_btn_7f4;             // +0x7F4 load
    C_pnl_btn* cancel_btn_7f8;             // +0x7F8 cancel
    C_pnl_btn* delete_btn_7fc;             // +0x7FC delete
    int Msg_4EB080(unsigned a4, int a5);   // slot +0x64 (WM_USER)
    int Notify_4EB0B0(C_vt621F6C* who, int code, int id1, int id2);   // slot +0xC4
    void Fill_4EAF20();
    C_vt625008* D_4EAE50(int flags);   // 0x4EAE50 scalar deleting dtor (slot 0)
};

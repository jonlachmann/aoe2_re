// C_vt624100 — the "Aftermath Screen" (vtable 0x624100, 87 slots,
// panel_ez-derived; ctor 0x4D3C60, dtor 0x4D3E70, deleting dtor 0x4D3E50 in
// ui/free_ui.cpp). A title, the scenario's aftermath text in a scrolling text
// panel and a continue button. Fields are added at their offsets as bodies
// match.
#pragma once
#include "ui/C_vt622060.hpp"

class C_vt624100 : public C_vt622060 {
public:
    char pad_484[0x7e4 - 0x484];
    C_vt621F6C* title_7e4;        // +0x7E4 title
    C_vt621F6C* text_7e8;        // +0x7E8 aftermath text
    C_vt621F6C* scrollbar_7ec;        // +0x7EC its scroll bar
    C_vt621F6C* continue_7f0;        // +0x7F0 continue button
    C_vt624100* D_4D3E50(int flags);   // 0x4D3E50 scalar deleting dtor
    int M_4A1160();
    int Idle_4D3F00();
    int M_4A6360(void* who, int code, int a3, int a4);
    int Notify_4D3F30(void* who, int code, int a3, int a4);
};

// TRIBE_Screen_Aftermath — the "Aftermath Screen" (vtable 0x624100, 87 slots,
// panel_ez-derived; ctor 0x4D3C60, dtor 0x4D3E70, deleting dtor 0x4D3E50 in
// ui/free_ui.cpp). A title, the scenario's aftermath text in a scrolling text
// panel and a continue button. Fields are added at their offsets as bodies
// match.
#pragma once
#include "ui/C_vt622060.hpp"

// vtable 0x624100 (was C_vt624100)
class TRIBE_Screen_Aftermath : public TEasy_Panel {
public:
    char pad_484[0x7e4 - 0x484];
    TPanel* title_7e4;        // +0x7E4 title
    TPanel* text_7e8;        // +0x7E8 aftermath text
    TPanel* scrollbar_7ec;        // +0x7EC its scroll bar
    TPanel* continue_7f0;        // +0x7F0 continue button
    TRIBE_Screen_Aftermath* D_4D3E50(int flags);   // 0x4D3E50 scalar deleting dtor
    int Idle_4D3F00();
    int Notify_4D3F30(void* who, int code, int a3, int a4);
};

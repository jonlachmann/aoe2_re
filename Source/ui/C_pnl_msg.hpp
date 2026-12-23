// TMessagePanel — pnl_msg panel (vtable 0x622C74, 62 slots): the panel base
// TPanel plus its own fields from +0xF8. Ctor 0x4B6890 and dtor body
// 0x4B69C0 stay on address-named ctor/dtor classes in ui/C_pnl_msg.cpp.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

// a message waiting for the panel to be free
struct TQueuedMessage {
    char message_00[0x240];
    TQueuedMessage* next_240;     // +0x240
};

// vtable 0x622C74 (was C_pnl_msg)
class TMessagePanel : public TPanel {
public:
#include "ui/tmessage_panel_fields.inc"

    TMessagePanel* D_4B69A0(int flags);
    void SetPosition_4B6AA0(int a1, int a2, int a3, int a4);   // slot +0x0C set position/size
    void M_4B6C30(int a, int b, int c);              // +0x324/+0x328/+0x32C
    void GetRect_4B75E0(int* out);
    void SetText_4B7EE0(int a1, int a2, int a3);
    int Get_4B7830();             // +0x300
    void SetInt_4B7840(int v);
};

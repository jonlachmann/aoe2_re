// TRIBE_Screen_History — vtable class 0x624E2C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

// panel_ez screen (87 slots), child panels +0x7E4..+0x804, picture +0x80C.
// vtable 0x624E2C (was C_vt624E2C)
class TRIBE_Screen_History : public TEasy_Panel {
public:
#include "ui/history_fields.inc"

    TRIBE_Screen_History* D_4EA710(int flags);   // 0x4EA710 scalar deleting dtor (slot 0)
    void Init_4EA730();
    int Notify_4EA870(TPanel* who, int code, int id1, int id2);   // slot +0xC4
};

// TRIBE_Dialog_Send_Quick_Message — vtable class 0x61FEAC: a panel_ez game dialog (base dtor
// 0x4B11A0) with an ok button at +0x800 and a second child at +0x804.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_edit.hpp"

// vtable 0x61FEAC (was C_vt61FEAC)
class TRIBE_Dialog_Send_Quick_Message : public TEasy_Panel {
public:
    char pad_484[0x800 - 0x484];
    TEditPanel* edit_800;         // +0x800 message edit box
    TPanel* label_804;        // +0x804 label
    int mode_808;                 // +0x808 0 chat, 1 command

    void Send_44ED50(char* text); // 0x44ED50 (body: TRIBE_Dialog_Send_Message::Send_44ED50)
    int Notify_44EF90(TPanel* who, int code, int a3, int a4);   // slot +0xC4
    int Mouse_44F170(int a1, int x, int y, int a4, int a5);
    TRIBE_Dialog_Send_Quick_Message* D_44EF00(int flags);   // 0x44EF00 scalar deleting dtor (slot 0)
};

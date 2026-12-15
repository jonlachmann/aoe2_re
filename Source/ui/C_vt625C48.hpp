// C_vt625C48 — vtable class 0x625C48. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

// "Multiplayer Save Game Screen" (panel_ez; ctor 0x4FFE70, dtor 0x500210).
class C_pnl_lst;
class C_pnl_btn;
class C_vt625C48 : public C_vt622060 {
public:
    char pad_484[0x7e4 - 0x484];
    C_vt621F6C* title_7e4;        // +0x7E4 title
    C_vt621F6C* name_edit_7e8;        // +0x7E8 name edit
    C_pnl_lst* game_list_7ec;         // +0x7EC saved game list
    C_vt621F6C* scrollbar_7f0;        // +0x7F0 scroll bar
    C_pnl_btn* save_btn_7f4;         // +0x7F4 save
    C_pnl_btn* cancel_btn_7f8;         // +0x7F8 cancel
    C_pnl_btn* delete_btn_7fc;         // +0x7FC delete
    char file_800[0x104];         // +0x800 save file name ("<name>.mgs")
    char name_904[0x104];         // +0x904 typed name
    char pad_a08[0xa0c - 0xa08];
    int save_arg_a0c;             // +0xA0C ctor arg (0x432A60 second argument)
    C_vt625C48* D_5001F0(int flags);   // 0x5001F0 scalar deleting dtor (slot 0)
    void Fill_5002D0();
    int Notify_500410(C_vt621F6C* who, int code, int a3, int a4);   // slot +0xC4
};

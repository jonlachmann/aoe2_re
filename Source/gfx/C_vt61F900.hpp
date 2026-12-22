// TRIBE_Dialog_Player_Name — vtable class 0x61F900. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_btn.hpp"

class TRIBE_Screen_Main_Menu;
class TEditPanel;

// The "PlayerName Dialog" (ctor 0x44CBD0) opened by the main menu: mode 0
// confirms a profile delete, 1 adds a profile, 2 renames one.
// vtable 0x61F900 (was C_vt61F900)
class TRIBE_Dialog_Player_Name : public TEasy_Panel {
public:
    char pad_484[0x800 - 0x484];
    int mode_800;                 // +0x800
    int delete_index_804;                // +0x804 profile index to delete (-1 none)
    TRIBE_Screen_Main_Menu* parent_808;       // +0x808 main menu
    void* text_80c;               // +0x80C
    void* label_810;              // +0x810
    void* label_814;              // +0x814
    TButtonPanel* ok_818;            // +0x818
    TButtonPanel* cancel_81c;        // +0x81C
    TEditPanel* edit_820;         // +0x820 name edit box
    int return_mode_824;                // +0x824 main-menu mode to return to

    TRIBE_Dialog_Player_Name* D_44CEE0(int flags);
    void SetInt_44CFC0(int v);    // 0x44CFC0 delete_index_804 = v
    int Notify_44CFD0(TPanel* who, int code, int a3, int a4);   // slot +0xC4
};

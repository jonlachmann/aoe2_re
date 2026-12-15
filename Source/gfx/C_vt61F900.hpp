// C_vt61F900 — vtable class 0x61F900. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_btn.hpp"

class C_vt6251E4;
class C_pnl_edit;

// The "PlayerName Dialog" (ctor 0x44CBD0) opened by the main menu: mode 0
// confirms a profile delete, 1 adds a profile, 2 renames one.
class C_vt61F900 : public C_vt622060 {
public:
    char pad_484[0x800 - 0x484];
    int mode_800;                 // +0x800
    int delete_index_804;                // +0x804 profile index to delete (-1 none)
    C_vt6251E4* parent_808;       // +0x808 main menu
    void* text_80c;               // +0x80C
    void* label_810;              // +0x810
    void* label_814;              // +0x814
    C_pnl_btn* ok_818;            // +0x818
    C_pnl_btn* cancel_81c;        // +0x81C
    C_pnl_edit* edit_820;         // +0x820 name edit box
    int return_mode_824;                // +0x824 main-menu mode to return to

    C_vt61F900* D_44CEE0(int flags);
    void SetInt_44CFC0(int v);    // 0x44CFC0 delete_index_804 = v
    int Notify_44CFD0(C_vt621F6C* who, int code, int a3, int a4);   // slot +0xC4
};

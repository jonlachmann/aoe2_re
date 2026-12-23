// TRIBE_Dialog_Scenario_Menu — vtable class 0x61FB64. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt6225E0.hpp"   // TDialogPanel
#include "ui/C_pnl_btn.hpp"

class TRIBE_Screen_Sed;

// The scenario editor's "Scenario Menu Dialog" (ctor 0x44D1B0): seven
// buttons; it also owns the "Open Dialog" / "New Dialog" popups.
// vtable 0x61FB64 (was C_vt61FB64)
class TRIBE_Dialog_Scenario_Menu : public TDialogPanel {
public:
    TRIBE_Screen_Sed* editor_800;        // +0x800 scenario editor screen
    void* field_804;              // +0x804
    TButtonPanel* buttons_808[7];    // +0x808

    TRIBE_Dialog_Scenario_Menu* D_44D3A0(int flags);
    int Notify_44D460(TPanel* who, int code, int a3, int a4);   // slot +0xC4
};

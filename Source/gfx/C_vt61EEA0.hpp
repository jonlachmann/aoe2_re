// TRIBE_Dialog_Config — vtable class 0x61EEA0. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views.
// The in-game "Config Dialog" (panel_ez screen, ctor 0x447E00, dtor 0x448960);
// 0x448B70 (slot +0xC4) acts on its buttons and sliders.
#pragma once

#include "Function.hpp"
#include "ui/C_vt6225E0.hpp"   // TDialogPanel
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_scbr.hpp"

// vtable 0x61EEA0 (was C_vt61EEA0)
class TRIBE_Dialog_Config : public TDialogPanel {
public:
#include "ui/dialog_config_fields.inc"

    TRIBE_Dialog_Config* D_448940(int flags);
    int Notify_448B70(TPanel* who, int code, int a3, int a4);   // slot +0xC4
};

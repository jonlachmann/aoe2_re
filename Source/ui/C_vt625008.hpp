// TRIBE_Screen_Load_Saved_Game — vtable class 0x625008. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

#include "ui/C_vt622060.hpp"

// "Load Saved Game Screen" (panel_ez, 0x800 bytes).
class TListPanel;
class TButtonPanel;
// vtable 0x625008 (was C_vt625008)
class TRIBE_Screen_Load_Saved_Game : public TEasy_Panel {
public:
#include "ui/load_saved_game_fields.inc"
    int Msg_4EB080(unsigned a4, int a5);   // slot +0x64 (WM_USER)
    int Notify_4EB0B0(TPanel* who, int code, int id1, int id2);   // slot +0xC4
    void Fill_4EAF20();
    TRIBE_Screen_Load_Saved_Game* D_4EAE50(int flags);   // 0x4EAE50 scalar deleting dtor (slot 0)
};

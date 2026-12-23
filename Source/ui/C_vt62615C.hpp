// TRIBE_Screen_Save_Game — vtable class 0x62615C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_lst.hpp"

// The saved game / scenario picker ("scr2", 0xC384, ctor 0x504EB0): a file
// list (+0x7EC, filled by 0x5053C0 from "<dir>*.gam" or "<dir>*.scn").
// vtable 0x62615C (was C_vt62615C)
class TRIBE_Screen_Save_Game : public TEasy_Panel {
public:
#include "ui/save_game_fields.inc"
    void Fill_5053C0();
    void SaveScenario_505AE0();
    int Notify_5054C0(TPanel* who, int code, int a3, int a4);   // 0x5054C0 notify (slot +0xC4)
    TRIBE_Screen_Save_Game* D_5052A0(int flags);   // 0x5052A0 scalar deleting dtor (slot 0)
};

// TRIBE_Dialog_Game_Mission — vtable class 0x624CD0. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

class TTextPanel;
// "Game Mission Dialog" (panel_ez, 87 slots): scenario buttons 0x65..0x6C.
// vtable 0x624CD0 (was C_vt624CD0)
class TRIBE_Dialog_Game_Mission : public TEasy_Panel {
public:
#include "ui/game_mission_fields.inc"

    TRIBE_Dialog_Game_Mission* D_4E95B0(int flags);   // 0x4E95B0 scalar deleting dtor (slot 0)
    int Notify_4E96A0(TPanel* who, int code, int id1, int id2);   // slot +0xC4
    void StartScenario_4E98A0();
    void Init_4E9BD0();
    void BuildButtons_4E9C20();              // 0x4E9C20 build the mission buttons
    void ReadButtonTable_4E9F80();              // 0x4E9F80 read the mission button table
};

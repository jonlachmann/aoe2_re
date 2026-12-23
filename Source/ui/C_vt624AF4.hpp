// TRIBE_Screen_Campaign_Game — vtable class 0x624AF4. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

// Campaign game screen (panel_ez, 87 slots): child panels from +0x7E4,
// per-scenario button tables 0x810..0x950 (8 entries each).
// vtable 0x624AF4 (was C_vt624AF4)
class TRIBE_Screen_Campaign_Game : public TEasy_Panel {
public:
#include "ui/campaign_game_fields.inc"

    TRIBE_Screen_Campaign_Game* D_4E8860(int flags);   // 0x4E8860 scalar deleting dtor (slot 0)
    void Init_4E8880();
    void M_4E8C40();              // 0x4E8C40 read the button table
    void M_4E8EA0();              // 0x4E8EA0 build the campaign buttons
    int Notify_4E8A70(TPanel* who, int code, int id1, int id2);   // slot +0xC4
    void OpenMission_4E9110();
};

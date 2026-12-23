// rge_combat_object_shared2.hpp: TU-local records the files game/rge_combat_object.cpp, game/tlocaladdresslist.cpp, gfx/tribe_dialog_vote.cpp, ui/panel_ez.cpp, ui/tpanel.cpp, ui/tribe_dialog_about.cpp, ui/tribe_dialog_config.cpp, ui/tribe_screen_options.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// 0x448960 — TRIBE_Dialog_Config destructor body: drop every child panel group
// (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B448960_4B11A0 {
public:
    virtual void vslot_00();
    ~B448960_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
};

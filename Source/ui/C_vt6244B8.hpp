// TRIBE_Screen_Campaign_Selection — the "Campaign Selection Screen" (vtable 0x6244B8, 87 slots,
// panel_ez-derived; ctor 0x4D53F0, dtor 0x4D5920, deleting dtor 0x4D5890 in
// ui/free_ui.cpp). A player-name list (+0x7FC) and a campaign list (+0x818)
// from the app's +0x1C profile object, a difficulty drop-down (+0x824) and
// the OK/Cancel buttons. Fields are added at their offsets as bodies match.
#pragma once
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_vt6258F8.hpp"       // TDropDownPanel drop-down list

// The app's +0x1C player-profile object as used by this screen.
class T6244B8Prof {
public:
    void SelectPlayer_464DB0(int idx);       // select player
    void SelectCampaign_464DE0(int idx, int a2); // select campaign
    int GetPlayerNames_464E80(char*** names, int* sel);   // player names
    int GetCampaignNames_464F00(char*** names, int* sel);   // campaign names
    // Inline wrappers: clearing *names inside them places the zero store
    // after both argument pushes, as in the original.
    int GetPlayers(char*** names, int* sel)
    {
        *names = 0;
        return GetPlayerNames_464E80(names, sel);
    }
    int GetCampaigns(char*** names, int* sel)
    {
        *names = 0;
        return GetCampaignNames_464F00(names, sel);
    }
};

// vtable 0x6244B8 (was C_vt6244B8)
class TRIBE_Screen_Campaign_Selection : public TEasy_Panel {
public:
#include "ui/campaign_selection_fields.inc"

    void Reset_4D58B0();
    int Idle_4D5A10();            // slot +0x4C
    int Notify_4D5A70(TPanel* who, int code, int a3, int a4); // slot +0xC4
    void FillPlayers_4D5C20();
    void FillCampaigns_4D5D40();
    void Start_4D5E00();
    TRIBE_Screen_Campaign_Selection* D_4D5890(int flags);   // 0x4D5890 scalar deleting dtor
};

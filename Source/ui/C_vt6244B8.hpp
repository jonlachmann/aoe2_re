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
    char pad_484[0x7e4 - 0x484];
    TPanel* title_7e4;        // +0x7E4 title
    int player_x_7e8, player_y_7ec, player_w_7f0, player_h_7f4; // +0x7E8 player list rect
    TPanel* player_label_7f8;        // +0x7F8 player list label
    TListPanel* player_list_7fc;         // +0x7FC player list
    TPanel* player_scroll_800;        // +0x800 its scroll bar
    int campaign_x_804, campaign_y_808, campaign_w_80c, campaign_h_810; // +0x804 campaign list rect
    TPanel* campaign_label_814;        // +0x814 campaign list label
    TListPanel* campaign_list_818;         // +0x818 campaign list
    TPanel* campaign_scroll_81c;        // +0x81C its scroll bar
    TPanel* difficulty_label_820;        // +0x820 difficulty label
    TDropDownPanel* difficulty_824;        // +0x824 difficulty drop-down
    TPanel* ok_btn_828;        // +0x828 OK button
    TPanel* cancel_btn_82c;        // +0x82C cancel button
    TPanel* extra_btn_830;        // +0x830 extra button
    int built_834;                // +0x834 built

    void Reset_4D58B0();
    int Idle_4D5A10();            // slot +0x4C
    int Notify_4D5A70(TPanel* who, int code, int a3, int a4); // slot +0xC4
    void FillPlayers_4D5C20();
    void FillCampaigns_4D5D40();
    void Start_4D5E00();
    TRIBE_Screen_Campaign_Selection* D_4D5890(int flags);   // 0x4D5890 scalar deleting dtor
};

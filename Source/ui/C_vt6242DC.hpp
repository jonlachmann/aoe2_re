// TRIBE_Screen_Campaign_Editor — the campaign editor screen (vtable 0x6242DC, 87 slots,
// panel_ez-derived; ctor 0x4D3F90, dtor 0x4D4480, deleting dtor 0x4D4460 in
// ui/free_ui.cpp). Two scenario lists (+0x7F8 available .scn files, +0x7FC
// the campaign's scenarios), a campaign drop-down (+0x828) and the campaign
// name edit box (+0x808). Its non-virtual helpers run 0x4D4600..0x4D5340.
// Fields are added at their offsets as bodies match.
#pragma once
#include "ui/C_vt622060.hpp"
#include "ui/C_vt6258F8.hpp"       // TDropDownPanel drop-down list
#include "ui/C_pnl_lst.hpp"
#include "game/C_cluster_422460.hpp"

// Edit box at +0x808 (0x4B32E0 returns its text).
class T6242DCEdit : public TPanel {
public:
    char* GetText_4B32E0();
};

// vtable 0x6242DC (was C_vt6242DC)
class TRIBE_Screen_Campaign_Editor : public TEasy_Panel {
public:
    char pad_484[0x7e4 - 0x484];
    unsigned char modified_7e4;      // +0x7E4 campaign modified
    char pad_7E5[0x3];
    TPanel *panel_7e8;  // +0x7E8 aka field_7e8
    TPanel *panel_7ec;  // +0x7EC aka field_7ec
    TPanel *panel_7f0;  // +0x7F0 aka field_7f0
    TPanel *panel_7f4;  // +0x7F4 aka field_7f4
    TListPanel* scenario_list_7f8;         // +0x7F8 available scenarios list
    TListPanel* campaign_list_7fc;         // +0x7FC campaign scenarios list
    TPanel *panel_800;  // +0x800 aka field_800
    TPanel *panel_804;  // +0x804 aka field_804
    T6242DCEdit* name_edit_808;       // +0x808 campaign name edit box
    TPanel* cancel_btn_80c;        // +0x80C cancel button
    TPanel* exit_btn_810;        // +0x810 exit button
    TPanel* save_btn_814;        // +0x814 save button
    TPanel* add_btn_818;        // +0x818 add button
    TPanel* remove_btn_81c;        // +0x81C remove button
    TPanel* up_btn_820;        // +0x820 move-up button
    TPanel* down_btn_824;        // +0x824 move-down button
    TDropDownPanel* campaign_drop_828;        // +0x828 campaign drop-down
    TCampaignFile* campaign_82c;  // +0x82C open campaign

    void FillCampaigns_4D4600();
    void FillScenarios_4D4710();
    void LoadCampaign_4D47E0();
    bool CheckScenarios_4D4860();
    void Open_4D48E0();
    void Save_4D4A30();
    void Add_4D4C60();
    void Remove_4D4CE0();
    void MoveUp_4D4D60();
    void MoveDown_4D4E00();
    int Notify_4D4EB0(TPanel* who, int code, int a3, int a4); // slot +0xC4
    int YesNoDialog_4A6090(char* text, char* name, int w, int h);          // yes/no dialog
    int M_4D5340();
    TRIBE_Screen_Campaign_Editor* D_4D4460(int flags);   // 0x4D4460 scalar deleting dtor
};

// C_vt6242DC — the campaign editor screen (vtable 0x6242DC, 87 slots,
// panel_ez-derived; ctor 0x4D3F90, dtor 0x4D4480, deleting dtor 0x4D4460 in
// ui/free_ui.cpp). Two scenario lists (+0x7F8 available .scn files, +0x7FC
// the campaign's scenarios), a campaign drop-down (+0x828) and the campaign
// name edit box (+0x808). Its non-virtual helpers run 0x4D4600..0x4D5340.
// Fields are added at their offsets as bodies match.
#pragma once
#include "ui/C_vt622060.hpp"
#include "ui/C_vt6258F8.hpp"       // C_vt622744 drop-down list
#include "ui/C_pnl_lst.hpp"
#include "game/C_cluster_422460.hpp"

// Edit box at +0x808 (0x4B32E0 returns its text).
class T6242DCEdit : public C_vt621F6C {
public:
    char* GetText_4B32E0();
};

class C_vt6242DC : public C_vt622060 {
public:
    char pad_484[0x7e4 - 0x484];
    unsigned char modified_7e4;      // +0x7E4 campaign modified
    char pad_7E5[0x3];
    C_vt621F6C *f_7e8;  // +0x7E8 aka field_7e8
    C_vt621F6C *f_7ec;  // +0x7EC aka field_7ec
    C_vt621F6C *f_7f0;  // +0x7F0 aka field_7f0
    C_vt621F6C *f_7f4;  // +0x7F4 aka field_7f4
    C_pnl_lst* scenario_list_7f8;         // +0x7F8 available scenarios list
    C_pnl_lst* campaign_list_7fc;         // +0x7FC campaign scenarios list
    C_vt621F6C *f_800;  // +0x800 aka field_800
    C_vt621F6C *f_804;  // +0x804 aka field_804
    T6242DCEdit* name_edit_808;       // +0x808 campaign name edit box
    C_vt621F6C* cancel_btn_80c;        // +0x80C cancel button
    C_vt621F6C* exit_btn_810;        // +0x810 exit button
    C_vt621F6C* save_btn_814;        // +0x814 save button
    C_vt621F6C* add_btn_818;        // +0x818 add button
    C_vt621F6C* remove_btn_81c;        // +0x81C remove button
    C_vt621F6C* up_btn_820;        // +0x820 move-up button
    C_vt621F6C* down_btn_824;        // +0x824 move-down button
    C_vt622744* campaign_drop_828;        // +0x828 campaign drop-down
    C_cluster_422460* campaign_82c;  // +0x82C open campaign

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
    int Notify_4D4EB0(C_vt621F6C* who, int code, int a3, int a4); // slot +0xC4
    int YesNoDialog_4A6090(char* text, char* name, int w, int h);          // yes/no dialog
    int M_4D5340();
    C_vt6242DC* D_4D4460(int flags);   // 0x4D4460 scalar deleting dtor
};

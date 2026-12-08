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
    unsigned char field_7e4;      // +0x7E4 campaign modified
    char pad_7e5[0x7f8 - 0x7e5];
    C_pnl_lst* field_7f8;         // +0x7F8 available scenarios list
    C_pnl_lst* field_7fc;         // +0x7FC campaign scenarios list
    char pad_800[0x808 - 0x800];
    T6242DCEdit* field_808;       // +0x808 campaign name edit box
    char pad_80c[0x810 - 0x80c];
    C_vt621F6C* field_810;        // +0x810
    char pad_814[0x828 - 0x814];
    C_vt622744* field_828;        // +0x828 campaign drop-down
    C_cluster_422460* field_82c;  // +0x82C open campaign

    void FillCampaigns_4D4600();
    void FillScenarios_4D4710();
    void LoadCampaign_4D47E0();
    bool CheckScenarios_4D4860();
    void Save_4D4A30();
    void Add_4D4C60();
    void Remove_4D4CE0();
    void MoveUp_4D4D60();
    void MoveDown_4D4E00();
    int M_4D5340();
};

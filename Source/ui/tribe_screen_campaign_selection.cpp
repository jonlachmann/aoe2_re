#include "ptrint.h"
#include "C_vt6244B8.hpp"
#include "crt/crt_callees.hpp"
#include "gfx/T464FD0.hpp"   // player-profile list (app +0x1C)
#include "sim/C_vt62C1E0.hpp"
#include "game/C_global_66451C.hpp"   // g_comm_handler_664520
#include "ui/C_cluster_49F630.hpp"
#include <string.h>
#include "globals.hpp"


#define PROF6244B8 ((T6244B8Prof*)g_game_6645c4->playerProfile_1C)

// 0x4D53F0 — the campaign selection screen constructor ("Campaign Selection
// Screen", vtable 0x6244B8). Written as the ctor of an address-suffixed view
// over a local screen base (ctor 0x4B9B30 / dtor 0x4B9B50 = EH state 0), like
// 0x4EB4B0. Builds the title, the player and campaign lists with scroll bars
// and labels, the difficulty drop-down (0..4, default 3), the OK/Cancel and
// the hidden extra button, links the tab ring and fills both lists.
extern char g_vt_6244B8;
class P4D53F0 {                   // created child panels (panel base slots)
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04();
    virtual void slot_05(int active);                                   // +0x14
    virtual void slot_06(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11, int a12, int a13); // +0x18
    virtual void s07(); virtual void s08(); virtual void s09(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18();
    virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22();
    virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26();
    virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30();
    virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34();
    virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38();
    virtual void s39(); virtual void s40(); virtual void s41(); virtual void s42();
    virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46();
    virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50();
    virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54();
    virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58();
    virtual void s59(); virtual void s60(); virtual void s61();
    virtual void slot_62(int text);                                     // +0xF8
    void Clear_4B2AD0();
    int AddString_4B2940(int text, int value);
    int M_4B2A10(int v);
    void SelectByValue_4B2810(int v);
    char pad_04[0x174 - 4];
    int field_174;                // +0x174 (list) bulk-add flag
    char pad_178[0x2a8 - 0x178];
    int field_2a8;                // +0x2A8 (button)
    int field_2ac;
    int field_2b0;
    int field_2b4;
};
class TScr4D53F0 {
public:
    TScr4D53F0(char* name);       // 0x4B9B30
    ~TScr4D53F0();                // 0x4B9B50
    int M_4B9B60(PTRINT a1, char* a2, int a3, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, P4D53F0** out, PTRINT id, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int CreateList_4A5230(void* parent, P4D53F0** out, int x, int y, int w, int h, int font);
    int M_4A4ED0(void* parent, P4D53F0** out, int a3, int a4, int x, int y, int w,
                 int h, int font);
    int M_4A3D40(void* parent, P4D53F0** out, int id, int a4, PTRINT x, int y, int w,
                 int h, int a9, int a10, int a11);
    void M_4A1FF0(P4D53F0** list, int n);
    void SetCurrChild_4A1DD0(P4D53F0* p);
    char pad_00[0xdc];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt6244B8_4D53F0 : public TScr4D53F0 {
public:
    C_vt6244B8_4D53F0();
    void Reset_4D58B0();
    void FillPlayers_4D5C20();
    void FillCampaigns_4D5D40();
    P4D53F0* title_7e4;           // +0x7E4
    int player_x_7e8, player_y_7ec, player_w_7f0, player_h_7f4;
    P4D53F0* player_label_7f8;           // +0x7F8
    P4D53F0* player_list_7fc;           // +0x7FC
    P4D53F0* player_scroll_800;           // +0x800
    int campaign_x_804, campaign_y_808, campaign_w_80c, campaign_h_810;
    P4D53F0* campaign_label_814;           // +0x814
    P4D53F0* campaign_list_818;           // +0x818
    P4D53F0* campaign_scroll_81c;           // +0x81C
    P4D53F0* difficulty_label_820;           // +0x820
    P4D53F0* difficulty_824;           // +0x824
    P4D53F0* ok_btn_828;           // +0x828
    P4D53F0* cancel_btn_82c;           // +0x82C
    P4D53F0* extra_btn_830;           // +0x830
    int built_834;                // +0x834
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D53F0)
C_vt6244B8_4D53F0::C_vt6244B8_4D53F0() : TScr4D53F0("Campaign Selection Screen")
{
    P4D53F0* tab[5];
    int d;
    PTRINT dd;
    P4D53F0* b;

    *(void**)this = &g_vt_6244B8;
    g_game_6645c4->M_421A50();
    Reset_4D58B0();
    dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr2", 0xc384, 1))
    {
        error_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x280, 0x1e0);
    if (!M_4A4570(this, &title_7e4, 0x2bcd, 0x14, 0xa, 0x258, 0x1e, 1, 1, 0, 0))
        return;
    player_x_7e8 = 0x46;
    player_y_7ec = 0x46;
    player_w_7f0 = 0x1f4;
    player_h_7f4 = 0x82;
    if (!CreateList_4A5230(this, &player_list_7fc, player_x_7e8, player_y_7ec, player_w_7f0, player_h_7f4, 0xb))
        return;
    if (!((TEasy_Panel*)this)->M_4A55F0(&player_scroll_800, player_list_7fc, 0x14))
        return;
    if (!M_4A4570(this, &player_label_7f8, 0x2bce, player_x_7e8 + 2, player_y_7ec - 0x14, 0xc8, 0x14,
                  4, 0, 0, 0))
        return;
    player_list_7fc->slot_62(0x2b5d);
    campaign_x_804 = 0x46;
    campaign_y_808 = player_y_7ec + player_h_7f4 + 0x1e;
    campaign_w_80c = 0x1f4;
    campaign_h_810 = 0x82;
    if (!CreateList_4A5230(this, &campaign_list_818, campaign_x_804, campaign_y_808, campaign_w_80c, campaign_h_810, 0xb))
        return;
    if (!((TEasy_Panel*)this)->M_4A55F0(&campaign_scroll_81c, campaign_list_818, 0x14))
        return;
    if (!M_4A4570(this, &campaign_label_814, 0x25fe, campaign_x_804 + 2, campaign_y_808 - 0x14, 0xc8, 0x14,
                  4, 0, 0, 0))
        return;
    campaign_list_818->field_174 = 0;
    if (!M_4A4570(this, &difficulty_label_820, 0x2bcf, 0x41, 0x172, 0xc8, 0x14, 4, 0, 0, 0))
        return;
    if (!M_4A4ED0(this, &difficulty_824, 0x82, 0x64, 0x46, 0x186, 0x82, 0x18, 0xb))
        return;
    difficulty_824->Clear_4B2AD0();
    difficulty_824->AddString_4B2940(0x2bd4, 4);
    difficulty_824->AddString_4B2940(0x2bd3, 3);
    difficulty_824->AddString_4B2940(0x2bd2, 2);
    difficulty_824->AddString_4B2940(0x2bd1, 1);
    difficulty_824->AddString_4B2940(0x2bd0, 0);
    d = g_game_6645c4->Get_422320();
    if (d < 0 || d > 4)
    {
        d = 3;
        g_game_6645c4->Set_422330(d);
    }
    g_game_6645c4->Set9BE_421C20(d);
    difficulty_824->SelectByValue_4B2810(difficulty_824->M_4B2A10(d));
    if (!M_4A3D40(this, &ok_btn_828, 0xfa1, 0, 0xaa, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &cancel_btn_82c, 0xfa2, 0, 0x14a, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    b = cancel_btn_82c;
    b->field_2a8 = 0x1b;
    b->field_2ac = 0;
    b->field_2b0 = 0;
    b->field_2b4 = 0;
    if (!M_4A3D40(this, &extra_btn_830, 0x3ea, 0, 0, 0, 0, 0, -1, -1, 0))
        return;
    extra_btn_830->slot_05(1);
    extra_btn_830->slot_06(9, 4, 4, 4, 4, 0x11, 0x11, 0x11, 0x11, 0, 0, 0, 0);
    tab[0] = player_list_7fc;
    tab[1] = campaign_list_818;
    tab[2] = difficulty_824;
    tab[3] = ok_btn_828;
    tab[4] = cancel_btn_82c;
    M_4A1FF0(tab, 5);
    SetCurrChild_4A1DD0(ok_btn_828);
    FillPlayers_4D5C20();
    FillCampaigns_4D5D40();
    SetCurrChild_4A1DD0(player_list_7fc);
    built_834 = 1;
}
#endif

// 0x4D5920 — campaign selection screen destructor: release the child panels
// (0x4A2120 on +0x7E4..+0x830), then the screen base dtor 0x4B9B50. Written
// as an address-suffixed dtor view over a local vptr-carrying screen base
// (like 0x503E00) so the vtable and EH-state stores are compiler-emitted.
class B4D5920 {
public:
    virtual void vslot_00(int a1);
    ~B4D5920();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt6244B8_4D5920 : public B4D5920 {
public:
    virtual void vslot_00(int a1);
    ~C_vt6244B8_4D5920();
    void* title_7e4;              // +0x7E4
    int player_x_7e8[4];             // +0x7E8
    void* player_label_7f8;              // +0x7F8
    void* player_list_7fc;              // +0x7FC
    void* player_scroll_800;              // +0x800
    int campaign_x_804[4];             // +0x804
    void* campaign_label_814;              // +0x814
    void* campaign_list_818;              // +0x818
    void* campaign_scroll_81c;              // +0x81C
    void* difficulty_label_820;              // +0x820
    void* difficulty_824;              // +0x824
    void* ok_btn_828;              // +0x828
    void* cancel_btn_82c;              // +0x82C
    void* extra_btn_830;              // +0x830
};
class Td4d5920 {
public:
    void Other_4d5920();
};
MATCH_FUNC(0x4D5890)
TRIBE_Screen_Campaign_Selection* TRIBE_Screen_Campaign_Selection::D_4D5890(int flags)
{
    ((Td4d5920*)this)->Other_4d5920();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x4D58B0 — forget the child panels (the ctor's failure path) and restore
// the app's saved +0x9BE value.
MATCH_FUNC(0x4D58B0)
void TRIBE_Screen_Campaign_Selection::Reset_4D58B0()
{
    title_7e4 = 0;
    player_label_7f8 = 0;
    player_list_7fc = 0;
    player_scroll_800 = 0;
    campaign_label_814 = 0;
    campaign_list_818 = 0;
    campaign_scroll_81c = 0;
    difficulty_label_820 = 0;
    difficulty_824 = 0;
    ok_btn_828 = 0;
    cancel_btn_82c = 0;
    extra_btn_830 = 0;
    built_834 = 0;
    g_game_6645c4->Set9BE_421C20(g_game_6645c4->Get_422320());
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D5920)
C_vt6244B8_4D5920::~C_vt6244B8_4D5920()
{
    Destroy_4A2120(&title_7e4);
    Destroy_4A2120(&player_label_7f8);
    Destroy_4A2120(&player_list_7fc);
    Destroy_4A2120(&player_scroll_800);
    Destroy_4A2120(&campaign_label_814);
    Destroy_4A2120(&campaign_list_818);
    Destroy_4A2120(&campaign_scroll_81c);
    Destroy_4A2120(&difficulty_label_820);
    Destroy_4A2120(&difficulty_824);
    Destroy_4A2120(&ok_btn_828);
    Destroy_4A2120(&cancel_btn_82c);
    Destroy_4A2120(&extra_btn_830);
}
#endif

// 0x4D5A10 — slot +0x4C idle: fill both lists once (focus the player list),
// keep the app active, then the panel base tick.
MATCH_FUNC(0x4D5A10)
int TRIBE_Screen_Campaign_Selection::Idle_4D5A10()
{
    if (!built_834)
    {
        FillPlayers_4D5C20();
        FillCampaigns_4D5D40();
        SetCurrChild_4A1DD0(player_list_7fc);
        built_834 = 1;
    }
    if (built_834 && !g_game_6645c4->active_200)
        g_game_6645c4->Hook_421EC0();
    return Idle_4A1160();
}

// 0x4D5A70 — slot +0xC4 child notify: OK starts the campaign, Cancel builds
// the main menu (0x4EB4B0), the extra button quits, a player pick refills the
// campaigns and a campaign double click presses OK.
class T4D5A70Menu {
public:
    T4D5A70Menu();                // 0x4EB4B0
    char pad_00[0xd2c];
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D5A70)
int TRIBE_Screen_Campaign_Selection::Notify_4D5A70(TPanel* who, int code, int a3, int a4)
{
    if (who && built_834)
    {
        if (who == ok_btn_828 && code == 1)
        {
            Start_4D5E00();
            return 1;
        }
        if (who == cancel_btn_82c && code == 1)
        {
            g_game_6645c4->Hook_421E60();
            new T4D5A70Menu;
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Campaign Selection Screen");
            return 1;
        }
        if (who == extra_btn_830 && code == 1)
        {
            g_game_6645c4->M_41F5F0();
            return 1;
        }
        if (who == player_list_7fc && code == 1)
        {
            T6244B8Prof* prof = PROF6244B8;
            prof->SelectPlayer_464DB0(player_list_7fc->GetSelectedValue_4BD5A0());
            FillCampaigns_4D5D40();
            return 1;
        }
        if (who == campaign_list_818 && code == 3)
        {
            Notify_C4(ok_btn_828, 1, 0, 0);
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif

// 0x4D5C20 — fill the player list from the profile's names (the bare "cam"
// entry skipped) and select the current player.
MATCH_FUNC(0x4D5C20)
void TRIBE_Screen_Campaign_Selection::FillPlayers_4D5C20()
{
    char** names;
    int sel;
    int n;
    int i;

    player_list_7fc->Clear_4BD5E0();
    n = PROF6244B8->GetPlayers(&names, &sel);
    if (n != 0)
    {
        player_list_7fc->bulkAdd_174 = 1;
        for (i = 0; i < n; i++)
        {
            if (strncmp_5FF7F0(names[i], "cam", 3) != 0 || strlen(names[i]) != 4)
                player_list_7fc->AddLine_4BCF90((PTRINT)names[i], i, 0);
        }
        player_list_7fc->SetCurLine_4BCEB0(player_list_7fc->FindValue_4BD400(sel));
        for (i = 0; i < n; i++)
            free_5F90B0(names[i]);
        free_5F90B0(names);
        if (player_list_7fc->GetSelection_4BD3E0() != -1)
        {
            T6244B8Prof* prof = PROF6244B8;
            prof->SelectPlayer_464DB0(player_list_7fc->GetSelectedValue_4BD5A0());
        }
    }
}

// 0x4D5D40 — fill the campaign list from the profile and select the current
// campaign.
MATCH_FUNC(0x4D5D40)
void TRIBE_Screen_Campaign_Selection::FillCampaigns_4D5D40()
{
    char** names;
    int sel;
    int n;
    int i;

    campaign_list_818->Clear_4BD5E0();
    n = PROF6244B8->GetCampaigns(&names, &sel);
    if (n != 0)
    {
        for (i = 0; i < n; i++)
            campaign_list_818->AddLine_4BCF90((PTRINT)names[i], i, 0);
        campaign_list_818->SetCurLine_4BCEB0(campaign_list_818->FindValue_4BD400(sel));
        for (i = 0; i < n; i++)
            free_5F90B0(names[i]);
        free_5F90B0(names);
        campaign_list_818->MoveSelection_4B60B0(7, 0, 1);
    }
}

// Scenario header returned by the app's 0x41CB00 (player slot queries).
class T4D5E00Saved {
public:
    virtual void s00();
    virtual void Destroy_04(int flags);                       // +0x04
    int M_4CED80(int slot);       // slot is the human player
    int M_4CEDC0(int slot);       // slot is used
};

// 0x4D5E00 — start the selected campaign: select it in the profile, reset the
// game options (difficulty from +0x824), load the scenario header and assign
// the used slots in order (the human slot first), set the comm player kinds
// and start the game (0x5B7BC0); message box on failure.
MATCH_FUNC(0x4D5E00)
void TRIBE_Screen_Campaign_Selection::Start_4D5E00()
{
    T4D5E00Saved* sc;
    int count;
    int i;
    int human;
    int humanCol;

    if (campaign_list_818->GetSelection_4BD3E0() == -1)
        return;
    T6244B8Prof* prof = PROF6244B8;
    prof->SelectCampaign_464DE0(campaign_list_818->GetSelection_4BD3E0(), 0);
    g_game_6645c4->Set928_421A60(1);
    g_game_6645c4->Set9D4_421AB0(1);
    g_game_6645c4->Set9D8_421AC0(0);
    g_game_6645c4->Set_5BAF70(0, 0);
    g_game_6645c4->Set9BE_421C20(difficulty_824->M_4B2A90());
    g_game_6645c4->Set_422330(difficulty_824->M_4B2A90());
    g_game_6645c4->SetByte_5BB1E0(0);
    g_game_6645c4->SetByte_5BB210(0);
    g_game_6645c4->SetInt_5BAF20(1);
    g_game_6645c4->SetInt_5BAF40(1);
    g_game_6645c4->SetInt_5BAD60(0);
    g_game_6645c4->Set9B1_421B70(1);
    g_game_6645c4->Set9AE_421B40(1);
    g_game_6645c4->SetByte_5BB190(0);
    g_game_6645c4->SetByte_5BB180(0);
    g_game_6645c4->SetByte_5BB170(1);
    g_game_6645c4->SetByte_5BB1A0(0);
    g_game_6645c4->SetInt_5BB1B0(0);
    g_game_6645c4->SetInt_5BB1C0(0);
    g_game_6645c4->SetByte_5BB1D0(0);
    g_game_6645c4->SetByte_5BB200(0x4b);
    human = -1;
    humanCol = 0;
    sc = (T4D5E00Saved*)g_game_6645c4->LoadGame_41CB00(0, 1);
    if (!sc)
    {
        MessageBoxId_4A5CE0(0x9ca, 0, 0x1c2, 0x64, 1);
        return;
    }
    count = 0;
    for (i = 0; i < 9; i++)
    {
        if (sc->M_4CEDC0(i))
        {
            g_game_6645c4->SetInt_5BAFD0(count, i);
            g_game_6645c4->Set_5BB000(count, i + 1);
            g_game_6645c4->Set_421C30(count, 1);
            count++;
            if (human == -1 && sc->M_4CED80(i) == 1)
            {
                human = i;
                humanCol = i + 1;
            }
        }
    }
    sc->Destroy_04(1);
    if (count == 0)
        return;
    g_game_6645c4->Set9B3_421B90(count);
    if (human != -1)
    {
        for (i = 1; i < count; i++)
        {
            if (g_game_6645c4->Get_5BAFC0(i) == human)
            {
                g_game_6645c4->SetInt_5BAFD0(i, g_game_6645c4->Get_5BAFC0(0));
                g_game_6645c4->Set_5BB000(i, g_game_6645c4->Get_5BAFF0(0));
                break;
            }
        }
        g_game_6645c4->SetInt_5BAFD0(0, human);
        g_game_6645c4->Set_5BB000(0, humanCol);
    }
    g_comm_handler_664520->SetPlayerState_42D5B0(1, 2);
    for (i = 1; i < count; i++)
        g_comm_handler_664520->SetPlayerState_42D5B0(i + 1, 4);
    for (i = count; i < 9; i++)
        g_comm_handler_664520->SetPlayerState_42D5B0(i + 1, 0);
    if (!g_game_6645c4->StartGame_5B7BC0(0))
        MessageBoxId_4A5CE0(0x961, 0, 0x1c2, 0x64, 1);
}

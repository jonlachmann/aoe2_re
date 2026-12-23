// TRIBE_Dialog_Game_Mission — panel_ez screen with vtable 0x624CD0 (87 slots). Deleting dtor
// 0x4E95B0 (slot 0) runs the dtor body 0x4E95D0.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt624CD0.hpp"


// 0x4E91A0 — constructor ("Game Mission Dialog", vtable 0x624CD0, screen
// "cam<n>"): read the button table (0x4E9F80), the title (the last campaign
// adds two more texts), the start button (+0x824, string 0x2BF4 for a new
// Conqueror game), the difficulty drop-down (+0x870) outside the last
// campaign, the hidden +0x868 control, then the mission buttons (0x4E9C20)
// and the tab ring. Written as the ctor of an address-suffixed view over a
// local screen base, like 0x4E8620.
#ifndef MATCHED_NATIVE
#include <stdio.h>
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_txt.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_vt6258F8.hpp"
#include "globals.hpp"
extern char g_vt_624CD0;
extern int g_movie_8_1_played_75ff40;
class TScr4E91A0 {               // local view kept: real screen base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    TScr4E91A0(char* name);
    ~TScr4E91A0();
    int M_4B9B60(PTRINT dd, char* name, int id, int a4);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, void* out, PTRINT a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    int M_4A3D40(void* parent, void* out, int a3, int a4, PTRINT a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    int M_4A4ED0(void* parent, void* out, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
    void M_4A1FF0(TPanel** list, short n);
    void SetCurrChild_4A1DD0(TPanel* child);
    char pad_00[0xdc];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt624CD0_4E91A0 : public TScr4E91A0 {
public:
    C_vt624CD0_4E91A0(void* a1, int a2, int a3, int a4);
    void Init_4E9BD0();
    void BuildButtons_4E9C20();
    void ReadButtonTable_4E9F80();
    char pad_7e4[0x80c - 0x7e4];
    int f_80c;                    // +0x80C
    TTextPanel* panel_810;             // +0x810 title
    TTextPanel* text_814;             // +0x814
    char pad_818[0x824 - 0x818];
    TButtonPanel* cancel_btn_824;             // +0x824 start button
    char pad_828[0x868 - 0x828];
    TPanel* quit_btn_868;            // +0x868
    TPanel* f_86c;            // +0x86C difficulty caption
    TDropDownPanel* difficulty_870;            // +0x870 difficulty drop-down
    TTextPanel* f_874;             // +0x874
};
MATCH_FUNC(0x4E91A0)
C_vt624CD0_4E91A0::C_vt624CD0_4E91A0(void* a1, int a2, int a3, int a4)
    : TScr4E91A0("Game Mission Dialog")
{
    TPanel* list[12];
    char name[0x100];
    *(void**)this = &g_vt_624CD0;
    Init_4E9BD0();
    ReadButtonTable_4E9F80();
    int camp = g_game_6645c4->Get_5B4560();
    sprintf(name, "cam%d", camp);
    PTRINT dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, name, camp + 0xc44a, 1)) {
        error_dc = 1;
        return;
    }
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x320, 0x258);
    f_874 = 0;
    if (g_game_6645c4->Get_5B4560() == 8) {
        if (!M_4A4570(this, &panel_810, 0x2894a, 0x19, 4, 0x2ee, 0xc8, 1, 1, 0, 0))
            return;
        panel_810->M_4BBA40(0);
        panel_810->SetTextColors_4BBA80(0, 0);
        if (!M_4A4570(this, &text_814, 0x2894b, 0xf5, 0x21, 0x12c, 0xc8, 0xb, 1, 0, 0))
            return;
        text_814->M_4BBA40(0);
        text_814->SetTextColors_4BBA80(0, 0);
        if (!M_4A4570(this, &f_874, 0x28d47, 4, 0x203, 0x11b, 0x50, 0xb, 0, 0, 1))
            return;
        f_874->SetTextColors_4BBA80(0, 0);
        f_874->M_4BBA40(0);
    } else {
        if (!M_4A4570(this, &panel_810, camp * 30 + 0x28859, 0x19, 0xc, 0x2ee, 0x25, 1, 1, 0, 0))
            return;
    }
    f_80c = a4;
    int text;
    if (g_game_6645c4->Get_5B4560() == 8 && !a4)
        text = 0x2bf4;
    else
        text = 0x2bf3;
    M_4A3D40(this, &cancel_btn_824, text, 0, 0x124, 0x226, 0xc3, 0x25, 0, 0, 0);
    TButtonPanel* b = cancel_btn_824;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    if (g_game_6645c4->Get_5B4560() != 8) {
        if (!M_4A4570(this, &f_86c, 0x2bcf, 0x25a, 0x1a4, 0xbe, 0x14, 0, 0, 0, 0))
            return;
        if (!M_4A4ED0(this, &difficulty_870, 0x82, 0x64, 0x25f, 0x1bc, 0x82, 0x18, 0xb))
            return;
        difficulty_870->Clear_4B2AD0();
        difficulty_870->AddString_4B2940(0x2bd4, 4);
        difficulty_870->AddString_4B2940(0x2bd3, 3);
        difficulty_870->AddString_4B2940(0x2bd2, 2);
        difficulty_870->AddString_4B2940(0x2bd1, 1);
        difficulty_870->AddString_4B2940(0x2bd0, 0);
        int d = g_game_6645c4->Get_422320();
        if (d < 0 || d > 4) {
            d = 3;
            g_game_6645c4->Set_422330(3);
        }
        g_game_6645c4->Set9BE_421C20(d);
        difficulty_870->SelectByValue_4B2810(difficulty_870->M_4B2A10(d));
    }
    if (!M_4A3D40(this, &quit_btn_868, 0x3ea, 0, 0, 0, 0, 0, -1, -1, 0))
        return;
    quit_btn_868->SetPositioning_18(9, 4, 4, 4, 4, 0x11, 0x11, 0x11, 0x11, 0, 0, 0, 0);
    BuildButtons_4E9C20();
    int n = 0;
    if (difficulty_870) {
        list[0] = difficulty_870;
        n = 1;
    }
    list[n] = cancel_btn_824;
    n++;
    M_4A1FF0(list, n);
    SetCurrChild_4A1DD0(cancel_btn_824);
    g_movie_8_1_played_75ff40 = 0;
    g_game_6645c4->SetByte_5BC9F0(3);
}
#endif

class Td4e95d0 {
public:
    void Other_4e95d0();
};
MATCH_FUNC(0x4E95B0)
TRIBE_Dialog_Game_Mission* TRIBE_Dialog_Game_Mission::D_4E95B0(int flags)
{
    ((Td4e95d0*)this)->Other_4e95d0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}


// 0x4E95D0 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B4E95D0 {
public:
    virtual void vslot_00(int a1);
    ~B4E95D0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt624CD0_4E95D0 : public B4E95D0 {
public:
    virtual void vslot_00(int a1);
    ~C_vt624CD0_4E95D0();
    char pad_7e4[0x810 - 0x7e4];
    void* panel_810;                  // +0x810
    char pad_814[0x820 - 0x814];
    void* start_btn_820;                  // +0x820
    void* cancel_btn_824;                  // +0x824
    void* panel_button_828[8];               // +0x828
    void* text_848[8];               // +0x848
    void* quit_btn_868;                  // +0x868
    char pad_86c[0x870 - 0x86c];
    void* difficulty_870;                  // +0x870
    void* f_874;                  // +0x874
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E95D0)
C_vt624CD0_4E95D0::~C_vt624CD0_4E95D0()
{
    Destroy_4A2120(&panel_810);
    Destroy_4A2120(&start_btn_820);
    Destroy_4A2120(&cancel_btn_824);
    Destroy_4A2120(&quit_btn_868);
    Destroy_4A2120(&difficulty_870);
    Destroy_4A2120(&f_874);
    for (int i = 0; i < 8; i++)
    {
        Destroy_4A2120(&panel_button_828[i]);
        Destroy_4A2120(&text_848[i]);
    }
}
#endif

// 0x4E96A0 — slot +0xC4 child notify: cancel returns to the main menu (last
// campaign scenario, +0x80C clear) or to the campaign screen, start runs the
// scenario (0x4E98A0), quit leaves through 0x41F5F0, and a scenario button
// (id 0x65..0x6C) selects that scenario and starts it.
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
class T4E96A0Menu {              // local view kept: real ctor (0x4EB4B0) for the new-expression EH state
public:
    T4E96A0Menu();
    char pad_00[0xd2c];
};
class T4E96A0Camp {              // local view kept: real ctor (0x4E8620) for the new-expression EH state
public:
    T4E96A0Camp();
    char pad_00[0x98c];
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E96A0)
int TRIBE_Dialog_Game_Mission::Notify_4E96A0(TPanel* who, int code, int id1, int id2)
{
    if (who == cancel_btn_824 && code == 1) {
        if (g_game_6645c4->Get_5B4560() == 8 && !f_80c) {
            g_game_6645c4->SetByte_5BC9F0(0);
            g_game_6645c4->Hook_421E60();
            new T4E96A0Menu();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
        } else {
            g_game_6645c4->Hook_421E60();
            new T4E96A0Camp();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Campaign Game Screen", 0);
        }
        g_panel_system_66ea48.DestroyPanel_49F960("Game Mission Dialog");
        return 1;
    }
    if (who == start_btn_820 && code == 1) {
        StartScenario_4E98A0();
        return 1;
    }
    if (who == quit_btn_868 && code == 1) {
        g_game_6645c4->SetByte_5BC9F0(0);
        g_game_6645c4->M_41F5F0();
        return 1;
    }
    if (who && (code == 1 || code == 7) && (unsigned)id1 >= 0x65 && (unsigned)id1 <= 0x6c) {
        int idx = id1 - 0x65;
        g_game_6645c4->SetInt_5B4530(1);
        g_game_6645c4->SetByte_5B4570((unsigned char)(idx + 1));
        scen_7e4 = idx + 1;
        StartScenario_4E98A0();
        return 1;
    }
    return M_4A6360((class T4A6360Panel*)who, code, id1, id2);
}
#endif

// 0x4E98A0 — start the selected campaign scenario: pick the scenario,
// reset the game options for a campaign game, load the scenario's player
// table (message 0x9CA when it fails), seat the active players (the first
// human one in slot 0), set the comm slots and start the game (0x961 when
// that fails).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "gfx/T464FD0.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_cluster_4CED80.hpp"
#include "ui/C_vt6258F8.hpp"
class T4E98A0Info {               // local view kept: the scenario info object's slot 1 (deleting dtor); C_cluster_4CED80 has no vptr modelled
public:
    virtual void v00();
    virtual void Delete_04(int flags);
};
MATCH_FUNC(0x4E98A0)
void TRIBE_Dialog_Game_Mission::StartScenario_4E98A0()
{
    int i;
    int n;
    RGE_Game_Info* list = g_game_6645c4->playerProfile_1C;
    list->SelectScenario_464DE0(g_game_6645c4->Get_5B4580() - 1, 1);
    g_game_6645c4->playerProfile_1C->GetScenario_464F50();
    g_game_6645c4->Set928_421A60(1);
    g_game_6645c4->Set9D4_421AB0(1);
    g_game_6645c4->Set9D8_421AC0(0);
    g_game_6645c4->Set_5BAF70(0, 0);
    if (difficulty_870)
    {
        g_game_6645c4->Set9BE_421C20(((TDropDownPanel*)difficulty_870)->M_4B2A90());
        g_game_6645c4->Set_422330(((TDropDownPanel*)difficulty_870)->M_4B2A90());
    }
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
    g_game_6645c4->SetByte_5BC9F0(3);
    g_game_6645c4->SetByte_5BB200(0x4b);
    int human = -1;
    int humanId = 0;
    C_cluster_4CED80* info = (C_cluster_4CED80*)g_game_6645c4->LoadGame_41CB00(0, 1);
    if (!info)
    {
        MessageBoxId_4A5CE0(0x9ca, 0, 0x1c2, 0x64, 1);
        return;
    }
    n = 0;
    for (i = 0; i < 9; i++)
    {
        if (info->Get_4CEDC0(i))
        {
            g_game_6645c4->SetInt_5BAFD0(n, i);
            g_game_6645c4->Set_5BB000(n, i + 1);
            g_game_6645c4->Set_421C30(n, 1);
            n++;
            if (human == -1 && info->Get_4CED80(i) == 1)
            {
                human = i;
                humanId = i + 1;
            }
        }
    }
    ((T4E98A0Info*)info)->Delete_04(1);
    if (!n)
        return;
    g_game_6645c4->Set9B3_421B90(n);
    if (human != -1)
    {
        for (i = 1; i < n; i++)
        {
            if (g_game_6645c4->Get_5BAFC0(i) == human)
            {
                g_game_6645c4->SetInt_5BAFD0(i, g_game_6645c4->Get_5BAFC0(0));
                g_game_6645c4->Set_5BB000(i, g_game_6645c4->Get_5BAFF0(0));
                break;
            }
        }
        g_game_6645c4->SetInt_5BAFD0(0, human);
        g_game_6645c4->Set_5BB000(0, humanId);
    }
    g_comm_handler_664520->SetPlayerState_42D5B0(1, 2);
    for (i = 1; i < n; i++)
        g_comm_handler_664520->SetPlayerState_42D5B0(i + 1, 4);
    for (i = n; i < 9; i++)
        g_comm_handler_664520->SetPlayerState_42D5B0(i + 1, 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Game Mission Dialog");
    if (!g_game_6645c4->StartGame_5B7BC0(0))
        MessageBoxId_4A5CE0(0x961, 0, 0x1c2, 0x64, 1);
}
#endif

// 0x4E9BD0 — reset the child panel pointers and the two button tables.
MATCH_FUNC(0x4E9BD0)
void TRIBE_Dialog_Game_Mission::Init_4E9BD0()
{
    panel_810 = 0;
    start_btn_820 = 0;
    cancel_btn_824 = 0;
    quit_btn_868 = 0;
    f_808 = 0;
    difficulty_870 = 0;
    for (int i = 0; i < 8; i++) {
        panel_button_828[i] = 0;
        text_848[i] = 0;
    }
    scen_7e4 = 0;
}

// 0x4E9C20 — build the mission buttons of the current campaign (+0x808 =
// mission count; the last campaign shows seven): picture buttons (+0x828,
// ids 0x65.., the unlocked-frame variant for played Conqueror missions) and
// their captions (+0x848, string 0x28853 + 30*campaign + i), then fill the
// +0x7E8 index table and free the mission names.
// WIP: 864 vs 854 bytes, register allocation only: the original keeps camp in
// ebx and the shown count in ebp (count homed at [esp+0x10] and reloaded after
// `= 7`, n at [esp+0x1c]); ours puts camp in ebp, count in memory, and the
// caption id in ebx instead of ebp. Tried: frame as i*4+2 / own counter,
// id operand order, permute.py --climb 8 (no gain). Wave 5: ours pushes ebx
// late (shrink-wrapped past the n <= 0 return), the original saves all four
// at entry; an inline getter for g_game_6645c4->field_1C gives 87 -> 77 lines.
// w11: ralog: camp's split piece (prio 58) takes ebp, count only gets a
// late ecx piece (prio 24); the original gives count ebp pieces, camp ebx.
// f_808 = count / count <= 0: copy-propagated, no change.
// blk-near 2026-12-18: 3 tries + guided_search (no improvement), best blk 42 (baseline), no drop.
// Tried declare camp,n,count first then assign (42), move count=n init after f_808 store (42),
// declare count before camp and assign count=n after Missions (42); guided_search 42 -> 42.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "gfx/T464FD0.hpp"
#include "sim/C_tpnl_btn.hpp"
#include "ui/C_pnl_txt.hpp"
#include "ui/S4AGetBulk.hpp"
static inline int Missions_4E9C20(RGE_Game_Info* t, char*** out, int* sel)
{
    *out = 0;
    return t->ScenarioNames_464F00((PTRINT)out, sel);
}
// wave 3 2026-12-21 (blk 42 -> 38): the player profile through an inline accessor at all three sites.
static inline RGE_Game_Info* PP_4E9C20() { return g_game_6645c4->playerProfile_1C; }
// wave 6 2026-12-21: the `n <= 0` exit as `if (n > 0) {..}` or a goto to the end gives the same code
// (the late ebx save stays): 38.
// wave 7 2026-12-22 (38 -> 37): `int sel = 0;` (initx first-reference sweep). `int frame = 2;` at the top of
// the function gives 26 (entry ebx save like the original) but the original sets 2 in the loop preheader:
// not applied. Left: camp/count roles (camp ebx and count ebp in the original).
// wave 9 2026-12-22: MATCH: `sel` uninitialised (the original stores no 0 there; wave 7's `int sel = 0`
// had registered the #0 constant), and the button loop's `frame = 2` inside an explicit `i < count` guard
// (the original sets ebx = 2 in the preheader after the guard, so frame no longer overlaps camp's piece).
MATCH_FUNC(0x4E9C20)
void TRIBE_Dialog_Game_Mission::BuildButtons_4E9C20()
{
    char** names;
    int sel;
    int i;
    RGE_Game_Info* list = PP_4E9C20();
    int camp = g_game_6645c4->Get_5B4560();
    int n = Missions_4E9C20(list, &names, &sel);
    int count = n;
    f_808 = n;
    if (n <= 0)
        return;
    if (camp == 8)
        count = 7;
    int* font = (int*)g_game_6645c4->Font_41F6A0(6);
    PTRINT pal = g_game_6645c4->Sound_41F6E0(0);
    PTRINT shape = ((S4AGetBulk*)this)->Get_4A3CD0();
    PP_4E9C20()->GetScenario_464F50();
    i = 0;
    if (i < count) {
        int frame = 2;
        for (; i < count; i++, frame += 4) {
            panel_button_828[i] = (TPanel*)new TRIBE_Panel_Button((PTRINT)render_area_20, (PTRINT)this, pal, font[0], font[1],
                                                  font[2], shape);
            if (camp == 8)
            {
                if (PP_4E9C20()->IsScenarioDone_465040(i))
                {
                    panel_button_828[i]->SetFixedPos_1C(a_878[i], a_898[i], a_8b8[i], a_8d8[i]);
                    ((TRIBE_Panel_Button*)panel_button_828[i])->SetNotifyIds_4AF4B0(0, i + 0x65, 0);
                    ((TRIBE_Panel_Button*)panel_button_828[i])->M_5A6830(frame);
                    ((TRIBE_Panel_Button*)panel_button_828[i])->M_5A67B0(frame);
                    ((TRIBE_Panel_Button*)panel_button_828[i])->M_5A67A0();
                    SetHelp_4A6520(panel_button_828[i], 0, 0x23);
                }
                else
                {
                    panel_button_828[i]->SetFixedPos_1C(a_878[i], a_898[i], a_8b8[i], a_8d8[i]);
                    ((TRIBE_Panel_Button*)panel_button_828[i])->SetNotifyIds_4AF4B0(0, i + 0x65, 0);
                    ((TRIBE_Panel_Button*)panel_button_828[i])->M_5A6830(frame - 1);
                    ((TRIBE_Panel_Button*)panel_button_828[i])->M_5A67B0(frame);
                    ((TRIBE_Panel_Button*)panel_button_828[i])->M_5A67A0();
                    SetHelp_4A6520(panel_button_828[i], 0, 0x23);
                }
            }
            else
            {
                panel_button_828[i]->SetFixedPos_1C(a_878[i], a_898[i], a_8b8[i], a_8d8[i]);
                ((TRIBE_Panel_Button*)panel_button_828[i])->SetNotifyIds_4AF4B0(0, i + 0x65, 0);
                ((TRIBE_Panel_Button*)panel_button_828[i])->M_5A6830(frame - 1);
                ((TRIBE_Panel_Button*)panel_button_828[i])->M_5A67B0(frame);
                ((TRIBE_Panel_Button*)panel_button_828[i])->M_5A67A0();
                SetHelp_4A6520(panel_button_828[i], 0, 0x23);
            }
            ((TPanel*)panel_button_828[i])->M_4A1E50(1, 1);
            if (camp == 3)
                ((TRIBE_Panel_Button*)panel_button_828[i])->SetInt_5AED50(7);
        }
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    for (i = 0; i < count; i++)
    {
        slot_72(this, &text_848[i], camp * 30 + 0x28853 + i, a_8f8[i], a_918[i], a_938[i], a_958[i],
                0xb, 1, 0, 1);
        if (camp != 2 && camp != 4 && camp != 8)
        {
            ((TTextPanel*)text_848[i])->M_4BBA40(1);
            ((TTextPanel*)text_848[i])->SetTextColors_4BBA80(0, 0xb6d4e3);
        }
        else
        {
            ((TTextPanel*)text_848[i])->M_4BBA40(0);
            ((TTextPanel*)text_848[i])->SetTextColors_4BBA80(0, 0);
        }
        ((TTextPanel*)text_848[i])->SetBackground_4BBAC0(2, 0);
    }
    for (i = 0; i < count; i++)
        mission_7e8[i] = i;
    for (i = 0; i < n; i++)
        free_5F90B0(names[i]);
    free_5F90B0(names);
}
#endif

// 0x4E9F80 — read the mission button table: extract resource 'bina'
// 0xC4A8 + campaign number to a temp file, split it into up to eight lines
// and parse each line's numbers into the per-button tables (missing values
// default to -1, -1, 100, 100, 0, 0, 50, 50), then delete the temp file.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "gfx/T464FD0.hpp"
#include "ui/tu_4BE0F0.hpp"
MATCH_FUNC(0x4E9F80)
void TRIBE_Dialog_Game_Mission::ReadButtonTable_4E9F80()
{
    char path[260];
    char* lines[8];
    void* fp;
    int k;
    void* tmp;
    char* buf;
    char nl[2] = "\n";
    char sp[2] = " ";
    path[0] = 0;
    buf = 0;
    int camp = g_game_6645c4->playerProfile_1C->ScenarioCount_464F90();
    if (!sub_4BE550(0x62696e61, camp + 0xc4a8, path, &tmp))
        goto fail;
    fclose_5FCD00(tmp);
    fp = fopen_5FCE01(path, "rb");
    if (!fp)
    {
    fail:
        if (path[0])
            unlink_5FCC68(path);
        return;
    }
    fseek_5FFB8D(fp, 0, 0);
    ftell_5FFE0B(fp);
    if (fseek_5FFB8D(fp, 0, 2) == 0)
    {
        int size = ftell_5FFE0B(fp);
        fseek_5FFB8D(fp, 0, 0);
        buf = (char*)malloc_5F8F80(size);
        if (fread_5FFD23(buf, 1, size, fp) != size)
        {
            __asm nop
        }
    }
    lines[0] = strtok_5FE735(buf, nl);
    for (int i = 1; i < 8; i++)
    {
        lines[i] = strtok_5FE735(0, nl);
        if (!lines[i])
            break;
    }
    for (k = 0; k < 8; k++)
    {
        strtok_5FE735(lines[k], sp);
        char* t = strtok_5FE735(0, sp);
        if (t)
            a_878[k] = atoi_5FD067(t);
        else
            a_878[k] = -1;
        t = strtok_5FE735(0, sp);
        if (t)
            a_898[k] = atoi_5FD067(t);
        else
            a_898[k] = -1;
        t = strtok_5FE735(0, sp);
        if (t)
            a_8b8[k] = atoi_5FD067(t);
        else
            a_8b8[k] = 100;
        t = strtok_5FE735(0, sp);
        if (t)
            a_8d8[k] = atoi_5FD067(t);
        else
            a_8d8[k] = 100;
        t = strtok_5FE735(0, sp);
        if (t)
            a_8f8[k] = atoi_5FD067(t);
        else
            a_8f8[k] = 0;
        t = strtok_5FE735(0, sp);
        if (t)
            a_918[k] = atoi_5FD067(t);
        else
            a_918[k] = 0;
        t = strtok_5FE735(0, sp);
        if (t)
            a_938[k] = atoi_5FD067(t);
        else
            a_938[k] = 0x32;
        t = strtok_5FE735(0, sp);
        if (t)
            a_958[k] = atoi_5FD067(t);
        else
            a_958[k] = 0x32;
    }
    fclose_5FCD00(fp);
    if (path[0])
        unlink_5FCC68(path);
    if (buf)
        free_5F90B0(buf);
}
#endif

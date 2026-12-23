// TRIBE_Screen_Select_Scenario — panel_ez screen with vtable 0x6267F0 (87 slots). Deleting dtor
// 0x51C770 (slot 0) runs the dtor body 0x51C810; 0x51CE40 is called by its
// 0x51C990/0x51CA70 methods.
#include "vtable.h"
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_vt6267F0.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include <string.h>


typedef int (__cdecl *Sprintf2_51CD10)(char* dst, const char* fmt, char* a);
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
struct T51CD10Find {
    unsigned attrib;
    long time_create, time_access, time_write;
    unsigned long size;
    char name[260];
};

// 0x51C320 — ctor ("Select Scenario Screen", vtable 0x6267F0): screen base
// 0x4B9B30, child slots cleared (0x51C790), the "MP Setup Screen" looked up,
// background "scr2"/0xC384; title, scenario list (+0x7F0..+0x7FC geometry;
// shorter when the 0x4217B0 option is on) with its scroll bar and caption,
// the difficulty drop-down (0x4217B0 only), OK/cancel/help buttons, fill and
// select, then the tab ring; OK is disabled when nothing is selected.
class B51C320 {                   // real screen-base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    virtual void Delete_00(int a1);
    B51C320(char* name);          // 0x4B9B30
    ~B51C320();                   // 0x4B9B50
    int M_4A23E0(PTRINT dd, PTRINT a2, char* name, int id, int a5, int a6, int a7, int a8, int a9, int a10);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, void* out, PTRINT text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int CreateList_4A5230(void* parent, void* out, int x, int y, int w, int h, int font);
    int M_4A3D40(void* parent, void* out, int text, int text2, PTRINT x, int y, int w, int h,
                 int a9, int a10, int a11);
    int M_4A4ED0(void* parent, void* out, int a3, int a4, int x, int y, int w, int h, int font);
    void SetCurrChild_4A1DD0(void* child);
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
};
class C_vt6267F0_51C320 : public B51C320 {
public:
    virtual void Delete_00(int a1);
    C_vt6267F0_51C320();
    void Reset_51C790();
    void Fill_51CD10();
    void ReadSelection_51CE40();
    void Select_51CE60();
    void Tabs_51CF50();
#include "ui/select_scenario_fields.inc"
};
MATCH_FUNC(0x51C320)
C_vt6267F0_51C320::C_vt6267F0_51C320()
    : B51C320("Select Scenario Screen")
{
    Reset_51C790();
    relookup_850 = 0;
    mp_setup_834 = g_panel_system_66ea48.FindPanel_49F630("MP Setup Screen");
    PTRINT dd = g_game_6645c4->drawArea_6C;
    if (!M_4A23E0(dd, 0, "scr2", 0xc384, 1, 0, 0, 0, 0, 1)) {
        error_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x280, 0x1e0);
    if (!M_4A4570(this, &title_7e4, 0x25fa, 0x14, 0xa, 0x258, 0x1e, 1, 1, 0, 0))
        return;
    f_7f8 = 0x1f4;
    f_7f0 = 0x46;
    f_7f4 = 0x46;
    if (g_game_6645c4->Get9A9_4217B0())
        f_7fc = 0x122;
    else
        f_7fc = 0x15c;
    if (!CreateList_4A5230(this, &scenario_list_800, f_7f0, f_7f4, f_7f8, f_7fc, 0xb))
        return;
    ((TTextPanel*)scenario_list_800)->M_4BD680((f_7f8 - 0x3c) * width_14 / design_w_F8);
    ((TTextPanel*)scenario_list_800)->SetTextId_F8(0x25fd);
    if (!((TEasy_Panel*)this)->M_4A55F0(&scrollbar_804, scenario_list_800, 0x14))
        return;
    ((TButtonPanel*)scrollbar_804)->SetHelp_4A21B0(-1, -1);
    if (!M_4A4570(this, &select_label_7e8, 0x25fe, f_7f0, f_7f4 - 0x14, 0x12c, 0x14, 4, 0, 0, 0))
        return;
    if (g_game_6645c4->Get9A9_4217B0()) {
        if (!M_4A4570(this, &difficulty_label_848, 0x2bcf, 0x41, 0x172, 0xc8, 0x14, 4, 0, 0, 0))
            return;
        if (!M_4A4ED0(this, &difficulty_drop_84c, 0x82, 0x64, 0x46, 0x186, 0x82, 0x18, 0xb))
            return;
        difficulty_drop_84c->Clear_4B2AD0();
        difficulty_drop_84c->AddString_4B2940(0x2bd4, 4);
        difficulty_drop_84c->AddString_4B2940(0x2bd3, 3);
        difficulty_drop_84c->AddString_4B2940(0x2bd2, 2);
        difficulty_drop_84c->AddString_4B2940(0x2bd1, 1);
        difficulty_drop_84c->AddString_4B2940(0x2bd0, 0);
        int level = g_game_6645c4->Get_422320();
        if (level < 0 || level > 4) {
            level = 3;
            g_game_6645c4->Set_422330(level);
        }
        g_game_6645c4->Set9BE_421C20(level);
        difficulty_drop_84c->SelectByValue_4B2810(difficulty_drop_84c->M_4B2A10(level));
    }
    if (!M_4A3D40(this, &ok_btn_838, 0xfa1, 0, 0xaa, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    ok_btn_838->SetHelp_4A21B0(0x7531, -1);
    if (!M_4A3D40(this, &cancel_btn_83c, 0xfa2, 0, 0x14a, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    cancel_btn_83c->SetHelp_4A21B0(0x7532, -1);
    TButtonPanel* b = cancel_btn_83c;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    if (!M_4A3D40(this, &help_btn_840, 0x3ea, 0, 0, 0, 0, 0, -1, -1, 0))
        return;
    help_btn_840->SetPositioning_18(9, 4, 4, 4, 4, 0x11, 0x11, 0x11, 0x11, 0, 0, 0, 0);
    Fill_51CD10();
    list_filled_814 = 1;
    Select_51CE60();
    ReadSelection_51CE40();
    Tabs_51CF50();
    SetCurrChild_4A1DD0(scenario_list_800);
    if (scenario_list_800->GetSelection_4BD3E0() == -1) {
        ok_btn_838->SetDisabled_4AF980(1);
        SetCurrChild_4A1DD0(cancel_btn_83c);
    }
}

class Td51c810 {
public:
    void Other_51c810();
};
MATCH_FUNC(0x51C770)
TRIBE_Screen_Select_Scenario* TRIBE_Screen_Select_Scenario::D_51C770(int flags)
{
    ((Td51c810*)this)->Other_51c810();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x51C790 — clear the child pointers/state (+0x844 = -1).
MATCH_FUNC(0x51C790)
void TRIBE_Screen_Select_Scenario::Reset_51C790()
{
    selected_844 = -1;
    title_7e4 = 0;
    select_label_7e8 = 0;
    panel_7ec = 0;
    scenario_list_800 = 0;
    scrollbar_804 = 0;
    name_count_808 = 0;
    names_80c = 0;
    field_810 = 0;
    list_filled_814 = 0;
    panel_818 = 0;
    panel_82c = 0;
    panel_830 = 0;
    ok_btn_838 = 0;
    cancel_btn_83c = 0;
    help_btn_840 = 0;
    difficulty_label_848 = 0;
    difficulty_drop_84c = 0;
}

// 0x51C810 — dtor: release the child panels (0x4A2120), free the +0x80C
// string table and +0x810, then the screen base dtor 0x4B9B50. Written as an
// address-suffixed dtor view over a local vptr-carrying base (like 0x503E00).
class B51C810 {
public:
    virtual void vslot_00(int a1);
    ~B51C810();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
};
class C_vt6267F0_51C810 : public B51C810 {
public:
    virtual void vslot_00(int a1);
    ~C_vt6267F0_51C810();
#include "ui/select_scenario_fields.inc"
};
MATCH_FUNC(0x51C810)
C_vt6267F0_51C810::~C_vt6267F0_51C810()
{
    DTOR_VTABLE(this, 6267F0);
    Destroy_4A2120(&title_7e4);
    Destroy_4A2120(&select_label_7e8);
    Destroy_4A2120(&panel_7ec);
    Destroy_4A2120(&scenario_list_800);
    Destroy_4A2120(&scrollbar_804);
    Destroy_4A2120(&panel_818);
    Destroy_4A2120(&panel_82c);
    Destroy_4A2120(&panel_830);
    Destroy_4A2120(&ok_btn_838);
    Destroy_4A2120(&cancel_btn_83c);
    Destroy_4A2120(&help_btn_840);
    if (names_80c)
    {
        for (int i = 0; i < name_count_808; i++)
        {
            if (names_80c[i])
            {
                free_5F90B0(names_80c[i]);
                names_80c[i] = 0;
            }
        }
        free_5F90B0(names_80c);
        names_80c = 0;
    }
    if (field_810)
    {
        free_5F90B0(field_810);
        field_810 = 0;
    }
    Destroy_4A2120(&difficulty_label_848);
    Destroy_4A2120(&difficulty_drop_84c);
}

// 0x51C990 — slot +0x4C (tick): fill the list on the first tick, re-activate
// the game object, re-find the MP setup screen when asked, tick it, then the
// base tick.
MATCH_FUNC(0x51C990)
int TRIBE_Screen_Select_Scenario::Tick_51C990()
{
    if (!list_filled_814)
    {
        Fill_51CD10();
        ReadSelection_51CE40();
        list_filled_814 = 1;
        Tabs_51CF50();
        SetCurrChild_4A1DD0(scenario_list_800);
    }
    if (g_game_6645c4->active_200 == 0)
        g_game_6645c4->Hook_421EC0();
    if (mp_setup_834 && relookup_850)
    {
        relookup_850 = 0;
        mp_setup_834 = g_panel_system_66ea48.FindPanel_49F630("MP Setup Screen");
    }
    if (mp_setup_834)
        mp_setup_834->Idle_4C();
    return Idle_4A1160();
}

// 0x51CA30 — slot +0x64: offer the message to the MP setup screen first.
MATCH_FUNC(0x51CA30)
int TRIBE_Screen_Select_Scenario::Msg_51CA30(unsigned a4, int a5)
{
    int r;
    if (!mp_setup_834 || !(r = mp_setup_834->User_64(a4, a5)))
        r = M_4364F0(a4, a5);
    return r;
}

#include "ui/C_vt6251E4.hpp"
// 0x51CA70 — slot +0xC4 (child notify): OK loads the selected scenario (or
// reports it to the MP setup screen), cancel returns to the MP setup screen
// or the main menu, help opens help; list double click = OK, selection
// change updates the selection.
class T51CA70Menu {
public:
    T51CA70Menu();                // 0x4EB4B0
    char pad_00[sizeof(TRIBE_Screen_Main_Menu)];
};
MATCH_FUNC(0x51CA70)
int TRIBE_Screen_Select_Scenario::Notify_51CA70(TPanel* who, int code, int a3, int a4)
{
    if (who && list_filled_814)
    {
        if (who == ok_btn_838 && code == 1)
        {
            SetCurrChild_4A1DD0(scenario_list_800);
            Apply_51CEC0();
            if (g_game_6645c4->Get9AA_4217C0())
            {
                g_game_6645c4->Hook_421E60();
                TPanel* mp = g_panel_system_66ea48.FindPanel_49F630("MP Setup Screen");
                if (mp)
                    mp->Notify_C4(this, 1, 0, 0);
                g_panel_system_66ea48.SetCurrentPanel_49F770("MP Setup Screen", 0);
                g_panel_system_66ea48.DestroyPanel_49F960("Select Scenario Screen");
                return 1;
            }
            g_game_6645c4->ClearCA_421D40();
            if (g_game_6645c4->M_5B8260(g_game_6645c4->Ptr9A9_4217A0(), 0))
                g_panel_system_66ea48.DestroyPanel_49F960("Select Scenario Screen");
            return 1;
        }
        if (who == cancel_btn_83c && code == 1)
        {
            g_game_6645c4->Hook_421E60();
            if (g_game_6645c4->Get9AA_4217C0())
            {
                TPanel* mp = g_panel_system_66ea48.FindPanel_49F630("MP Setup Screen");
                if (mp)
                    mp->Notify_C4(this, 2, 0, 0);
                g_panel_system_66ea48.SetCurrentPanel_49F770("MP Setup Screen", 0);
                g_panel_system_66ea48.DestroyPanel_49F960("Select Scenario Screen");
                return 1;
            }
            SetCurrChild_4A1DD0(scenario_list_800);
            new T51CA70Menu;
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Select Scenario Screen");
            return 1;
        }
        if (who == help_btn_840 && code == 1)
        {
            g_game_6645c4->M_41F5F0();
            return 1;
        }
        if (who == scenario_list_800)
        {
            if (code == 3)
            {
                Notify_C4(ok_btn_838, 1, 0, 0);
                return 1;
            }
            if (code == 1)
            {
                ReadSelection_51CE40();
                Tabs_51CF50();
                return 1;
            }
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}

// 0x51CD10 — fill the list with the scenario names ("<dir>*.scn" without the
// extension), skipping "aoecomb" and names starting with "default".
MATCH_FUNC(0x51CD10)
void TRIBE_Screen_Select_Scenario::Fill_51CD10()
{
    long h;
    char buf[260];
    T51CD10Find fd;
    scenario_list_800->Clear_4BD5E0();
    scenario_list_800->sorted_174 = 1;
    ((Sprintf2_51CD10)sub_5FCE14)(buf, "%s*.scn", g_game_6645c4->progInfo_24->dir_d44);
    h = findfirst_5FEB15(buf, &fd);
    if (h != -1)
    {
        do
        {
            int len = strlen(fd.name) - 4;
            strncpy_5FCB40(buf, fd.name, len);
            buf[len] = 0;
            if (strcmp(buf, "aoecomb") && strncmp_5FF7F0(buf, "default", 7))
                scenario_list_800->AddLine_4BCF90((PTRINT)buf, 0, 0);
        } while (findnext_5FEBDF(h, &fd) != -1);
    }
}

// sub_51CE40 (VA 0x51CE40) - member: field_844 <- GetSelection_4BD3E0() of the object at
// +0x800.
MATCH_FUNC(0x51CE40)
void TRIBE_Screen_Select_Scenario::ReadSelection_51CE40()
{
    selected_844 = scenario_list_800->GetSelection_4BD3E0();
}

// 0x51CE60 — select the current scenario name (game +0x9A9) in the list.
MATCH_FUNC(0x51CE60)
void TRIBE_Screen_Select_Scenario::Select_51CE60()
{
    selected_844 = -1;
    int i = scenario_list_800->FindText_4BD430(g_game_6645c4->Ptr9A9_4217A0());
    if (i != -1)
    {
        scenario_list_800->MoveSelection_4B60B0(1, i, 1);
        selected_844 = i - 1;
        return;
    }
    scenario_list_800->MoveSelection_4B60B0(1, 0, 1);
}

// 0x51CEC0 — store the selected scenario name in the game object; for a
// multiplayer game also take the drop-down's choice and reset the options.
MATCH_FUNC(0x51CEC0)
void TRIBE_Screen_Select_Scenario::Apply_51CEC0()
{
    g_game_6645c4->M_421A80((char*)scenario_list_800->GetCurLineValue_4BD490());
    if (g_game_6645c4->Get9A9_4217B0())
    {
        g_game_6645c4->Set9BE_421C20(difficulty_drop_84c->M_4B2A90());
        g_game_6645c4->Set_422330(difficulty_drop_84c->M_4B2A90());
        g_game_6645c4->Set928_421A60(1);
        g_game_6645c4->SetByte_5BB1E0(0);
        g_game_6645c4->SetByte_5BB1F0(0);
        g_game_6645c4->Set9D4_421AB0(0);
    }
}

// 0x51CF50 — link the tab ring: list, [drop-down], OK, cancel; then focus
// the OK button unless a child already has the focus.
MATCH_FUNC(0x51CF50)
void TRIBE_Screen_Select_Scenario::Tabs_51CF50()
{
    TPanel* ring[5];
    ring[0] = scenario_list_800;
    int n = 1;
    if (difficulty_drop_84c)
    {
        ring[1] = difficulty_drop_84c;
        n = 2;
    }
    ring[n++] = ok_btn_838;
    ring[n++] = cancel_btn_83c;
    SetTabRing_4A1FF0(ring, n);
    if (!curr_child_3c || !curr_child_3c->active_6c)
        SetCurrChild_4A1DD0(ok_btn_838);
}

// 0x51CFC0 — slot +0xD0 (focus): on activation re-find the MP setup screen on
// the next tick; then the base handler.
MATCH_FUNC(0x51CFC0)
void TRIBE_Screen_Select_Scenario::Focus_51CFC0(int on)
{
    if (on)
        relookup_850 = 1;
    Focus_4B9BB0(on);
}

// TRIBE_Dialog_Scenario_Menu — vtable class 0x61FB64: a panel_ez game screen (base dtor
// 0x4B11A0) that owns the "Open Dialog" / "New Dialog" popups.
#include "vtable.h"
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "gfx/C_vt61FB64.hpp"
#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48

// 0x44D1B0 — constructor ("Scenario Menu Dialog"): 460x400 frame, then a
// column of seven 400x40 buttons (Esc on the last).
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include "ui/C_pnl_btn.hpp"
#include "ui/S4AGetBulk.hpp"
class B44D1B0_4B0F30 {
public:
    B44D1B0_4B0F30(char* name);   // 0x4B0F30
    ~B44D1B0_4B0F30();            // 0x4B11A0
    PTRINT field_00;              // +0x00 vtable word
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
};
class C_vt61FB64_44D1B0 : public B44D1B0_4B0F30 {
public:
    TPanel* parent_800;       // +0x800
    void* field_804;              // +0x804
    TButtonPanel* buttons_808[7];    // +0x808
    C_vt61FB64_44D1B0(TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    int Add_4A3D40(void* parent, TButtonPanel** out, int text, int text2, PTRINT x, int y, int w,
                   int h, int a9, int a10, int id);
};
MATCH_FUNC(0x44D1B0)
C_vt61FB64_44D1B0::C_vt61FB64_44D1B0(TPanel* parent)
    : B44D1B0_4B0F30("Scenario Menu Dialog")
{
    parent_800 = parent;
    field_804 = 0;
    SET_VTABLE(this, 61FB64);
    for (int i = 0; i < 7; i++)
        buttons_808[i] = 0;
    if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, 0x1cc, 0x190,
                      ((S4AGetBulk*)parent)->Get_4A3D20(), ((S4AGetBulk*)parent)->Get_4A3D30(), 1))
        return;
    if (!Add_4A3D40(this, &buttons_808[0], 0x2443, 0, 0x1e, 0x14, 0x190, 0x28, 0, 0, 0))
        return;
    if (!Add_4A3D40(this, &buttons_808[1], 0x2441, 0, 0x1e, 0x46, 0x190, 0x28, 0, 0, 0))
        return;
    if (!Add_4A3D40(this, &buttons_808[2], 0x2442, 0, 0x1e, 0x78, 0x190, 0x28, 0, 0, 0))
        return;
    if (!Add_4A3D40(this, &buttons_808[3], 0x2445, 0, 0x1e, 0xaa, 0x190, 0x28, 0, 0, 0))
        return;
    if (!Add_4A3D40(this, &buttons_808[4], 0x242e, 0, 0x1e, 0xdc, 0x190, 0x28, 0, 0, 0))
        return;
    if (!Add_4A3D40(this, &buttons_808[5], 0x2446, 0, 0x1e, 0x10e, 0x190, 0x28, 0, 0, 0))
        return;
    if (!Add_4A3D40(this, &buttons_808[6], 0x2444, 0, 0x1e, 0x154, 0x190, 0x28, 0, 0, 0))
        return;
    TButtonPanel* esc = buttons_808[6];
    esc->hotkey_2a8 = 0x1b;
    esc->hotkeyShift_2ac = 0;
    esc->hotkeyCtrl_2b0 = 0;
    esc->hotkeyAlt_2b4 = 0;
}

class Td44d3c0 {
public:
    void Other_44d3c0();
};
MATCH_FUNC(0x44D3A0)
TRIBE_Dialog_Scenario_Menu* TRIBE_Dialog_Scenario_Menu::D_44D3A0(int flags)
{
    ((Td44d3c0*)this)->Other_44d3c0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x44D3C0 — destructor body: destroy the two popups by name, drop the
// +0x804 and seven +0x808 children (0x4A2120), clear +0x800, then the
// screen base dtor 0x4B11A0.
class P44D3C0;
class B44D3C0_4B11A0 {
public:
    virtual void vslot_00();
    ~B44D3C0_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
};
class C_vt61FB64_44D3C0 : public B44D3C0_4B11A0 {
public:
    PTRINT editor_800;
    P44D3C0* field_804;
    P44D3C0* items_808[7];
    virtual void vslot_00();
    ~C_vt61FB64_44D3C0();
};
MATCH_FUNC(0x44D3C0)
C_vt61FB64_44D3C0::~C_vt61FB64_44D3C0()
{
    g_panel_system_66ea48.DestroyPanel_49F960("Open Dialog");
    g_panel_system_66ea48.DestroyPanel_49F960("New Dialog");
    Destroy_4A2120(&field_804);
    for (int i = 0; i < 7; i++)
        Destroy_4A2120(&items_808[i]);
    editor_800 = 0;
}

// 0x44D460 — child notify: each menu button returns to the editor screen
// and runs its action (quit, save-as, save, open, new, test the scenario,
// back); the "New Dialog" / "Open Dialog" popups report 0 (save first) / 1
// (go on) / 2 (cancel): new starts a fresh map (0x5BA080), open builds the
// "Scenario Editor Open" screen.
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_scr_sed.hpp"
#include "ui/C_vt621F6C_views.hpp"
#include <string.h>
class T44D460Open { public: T44D460Open(); char pad_00[PAD(0x800, 2480)]; };   // 0x51BB40
MATCH_FUNC(0x44D460)
int TRIBE_Dialog_Scenario_Menu::Notify_44D460(TPanel* who, int code, int a3, int a4)
{
    TRIBE_Screen_Sed* ed = editor_800;
    if (code == 1) {
        if (who == buttons_808[0]) {
            g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
            ed->Quit_513E50();
            return 1;
        }
        if (who == buttons_808[1]) {
            g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
            ed->M_513EE0(1, 0);
            return 1;
        }
        if (who == buttons_808[2]) {
            g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
            ed->SaveAs_514140(0);
            return 1;
        }
        if (who == buttons_808[3]) {
            g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
            ed->Open_513DB0();
            return 1;
        }
        if (who == buttons_808[4]) {
            g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
            ed->New_50D6D0();
            return 1;
        }
        if (who == buttons_808[5]) {
            g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
            char* name = ed->TestScenario_5142F0();
            if (name) {
                g_game_6645c4->StartScenario_5B81B0(name);
                return 1;
            }
            g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
            return 1;
        }
        if (who == buttons_808[6]) {
            g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
            return 1;
        }
    }
    if (!who)
        return 0;
    if (who->Get_4A2060()
        && !strcmp((char*)who->Get_4A2060(), "New Dialog")) {
        g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("New Dialog");
        g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
        if (code == 0)
            ed->M_5142D0();
        else if (code != 1)
            goto new_done;
        g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
        g_game_6645c4->M_5BA080(0, 0);
    new_done:
        if (code == 2)
            g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
        return 1;
    }
    if (who->Get_4A2060()
        && !strcmp((char*)who->Get_4A2060(), "Open Dialog")) {
        g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("Open Dialog");
        g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
        if (code == 0)
            ed->M_5142D0();
        else if (code != 1)
            goto open_done;
        new T44D460Open;
        g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Open", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
    open_done:
        if (code == 2)
            g_panel_system_66ea48.DestroyPanel_49F960("Scenario Menu Dialog");
        return 1;
    }
    return 0;
}

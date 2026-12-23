// TRIBE_Dialog_Player_Name — vtable class 0x61F900: a panel_ez game screen (base dtor
// 0x4B11A0); children at +0x80C and +0x818..+0x820.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "gfx/C_vt61F900.hpp"

#ifndef MATCHED_NATIVE
// 0x44CBD0 — constructor ("PlayerName Dialog", a2 = prompt text, a3 = mode,
// a4 kept at +0x824): 367x164 frame, the prompt (+0x80C); mode 0 shows a
// label (+0x814) and ok/cancel, otherwise a label (+0x810), the name edit
// box (+0x820, prefilled with the player name in mode 2) and ok/cancel.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_edit.hpp"
#include "ui/S4AGetBulk.hpp"
#include "globals.hpp"
class B44CBD0_4B0F30 {
public:
    B44CBD0_4B0F30(char* name);   // 0x4B0F30
    ~B44CBD0_4B0F30();            // 0x4B11A0
    char pad_00[0x800];
};
class C_vt61F900_44CBD0 : public B44CBD0_4B0F30 {
public:
    int mode_800;                 // +0x800
    int delete_index_804;                // +0x804
    TPanel* parent_808;       // +0x808
    void* text_80c;               // +0x80C
    void* label_810;              // +0x810
    void* label_814;              // +0x814
    TButtonPanel* ok_818;            // +0x818
    TButtonPanel* cancel_81c;        // +0x81C
    TEditPanel* edit_820;         // +0x820
    int return_mode_824;                // +0x824
    C_vt61F900_44CBD0(TPanel* parent, PTRINT text, int mode, int a4);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    int Text_4A4830(void* parent, void** out, PTRINT text, int x, int y, int w, int h, int a8,
                    int a9, int a10, int a11);
    int Label_4A4570(void* parent, void** out, PTRINT text, int x, int y, int w, int h, int a8,
                     int a9, int a10, int a11);
    int Add_4A3D40(void* parent, TButtonPanel** out, int text, int text2, PTRINT x, int y, int w,
                   int h, int a9, int a10, int id);
    int Edit_4A4CE0(void* parent, TEditPanel** out, char* font, int len, int a5, int x, int y,
                    int w, int h, int a10, int a11, int a12, int a13);
    void Link_4A1FF0(void** list, short n);
    void SetCurrChild_4A1DD0(void* child);
};
MATCH_FUNC(0x44CBD0)
C_vt61F900_44CBD0::C_vt61F900_44CBD0(TPanel* parent, PTRINT text, int mode, int a4)
    : B44CBD0_4B0F30("PlayerName Dialog")
{
    void* list[3];
    *(int*)this = 0x61f900;
    text_80c = 0;
    label_810 = 0;
    edit_820 = 0;
    ok_818 = 0;
    cancel_81c = 0;
    parent_808 = parent;
    mode_800 = mode;
    return_mode_824 = a4;
    delete_index_804 = -1;
    if (!Setup_4B0FA0(parent_808->GetRenderArea_460650(), parent_808, 0x16f, 0xa4,
                      ((S4AGetBulk*)parent_808)->Get_4A3D20(),
                      ((S4AGetBulk*)parent_808)->Get_4A3D30(), 1))
        return;
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    if (!Text_4A4830(this, &text_80c, text, 5, 10, 0x165, 0x1e, 1, 1, 0, 0))
        return;
    if (mode_800 == 0) {
        if (!Label_4A4570(this, &label_814, 0xc353, 0x23, 0x46, 0x129, 0x16, 0xb, 1, 0, 0))
            return;
        if (!Add_4A3D40(this, &ok_818, 0xfa1, 0, 0x23, 0x78, 0x90, 0x1e, 0, 0, 0))
            return;
        if (!Add_4A3D40(this, &cancel_81c, 0xfa2, 0, 0xbd, 0x78, 0x90, 0x1e, 0, 0, 0))
            return;
        TButtonPanel* esc = cancel_81c;
        esc->hotkey_2a8 = 0x1b;
        esc->hotkeyShift_2ac = 0;
        esc->hotkeyCtrl_2b0 = 0;
        esc->hotkeyAlt_2b4 = 0;
        list[0] = ok_818;
        list[1] = cancel_81c;
        Link_4A1FF0(list, 2);
        SetCurrChild_4A1DD0(ok_818);
        return;
    }
    if (!Label_4A4570(this, &label_810, 0xc354, 0x41, 0x46, 0x3c, 0x16, 0xb, 0, 0, 0))
        return;
    if (!Edit_4A4CE0(this, &edit_820, g_str_empty_662BE0, 0xf, 0, 0x7d, 0x46, 0xa0, 0x16, 0xb, 1, 0, 1))
        return;
    if (!Add_4A3D40(this, &ok_818, 0xfa1, 0, 0x23, 0x78, 0x90, 0x1e, 0, 0, 0))
        return;
    if (!Add_4A3D40(this, &cancel_81c, 0xfa2, 0, 0xbd, 0x78, 0x90, 0x1e, 0, 0, 0))
        return;
    TButtonPanel* esc = cancel_81c;
    esc->hotkey_2a8 = 0x1b;
    esc->hotkeyShift_2ac = 0;
    esc->hotkeyCtrl_2b0 = 0;
    esc->hotkeyAlt_2b4 = 0;
    if (mode_800 == 2)
        edit_820->SetText_4B3160(g_game_6645c4->M_41CE60());
    list[0] = edit_820;
    list[1] = ok_818;
    list[2] = cancel_81c;
    Link_4A1FF0(list, 3);
    SetCurrChild_4A1DD0(edit_820);
}
#endif

class Td44cf00 {
public:
    void Other_44cf00();
};
MATCH_FUNC(0x44CEE0)
TRIBE_Dialog_Player_Name* TRIBE_Dialog_Player_Name::D_44CEE0(int flags)
{
    ((Td44cf00*)this)->Other_44cf00();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x44CF00 — destructor body: delete (and clear) the children, clear
// +0x808, then the screen base dtor 0x4B11A0. +0x80C is released twice, as
// in the original.
class T44CF00Child {
public:
    virtual ~T44CF00Child();
};
class B44CF00_4B11A0 {
public:
    virtual void vslot_00();
    ~B44CF00_4B11A0();            // 0x4B11A0
    char pad_04[0x808 - 4];
};
class C_vt61F900_44CF00 : public B44CF00_4B11A0 {
public:
    int parent_808;
    T44CF00Child* text_80c;
    int label_810, label_814;
    T44CF00Child* ok_818;
    T44CF00Child* cancel_81c;
    T44CF00Child* edit_820;
    virtual void vslot_00();
    ~C_vt61F900_44CF00();
};
MATCH_FUNC(0x44CF00)
C_vt61F900_44CF00::~C_vt61F900_44CF00()
{
    if (text_80c) {
        delete text_80c;
        text_80c = 0;
    }
    if (edit_820) {
        delete edit_820;
        edit_820 = 0;
    }
    if (text_80c) {
        delete text_80c;
        text_80c = 0;
    }
    if (ok_818) {
        delete ok_818;
        ok_818 = 0;
    }
    if (cancel_81c) {
        delete cancel_81c;
        cancel_81c = 0;
    }
    parent_808 = 0;
}
#endif

// 0x44CFD0 — child notify: mode 0 (delete) ok removes profile +0x804 and
// refreshes, ok/cancel return to the main menu; in the edit modes ok (or
// Enter in the edit box) takes the trimmed name (empty: refocus), adds (1)
// or renames (2) the profile, and returns to "Main Menu" (switching its
// mode for 1); cancel / Esc just close. Else the panel base 0x4A1BE0.
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_edit.hpp"
#include "ui/C_vt6251E4.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "gfx/T464FD0.hpp"
#include <string.h>
// 0x44CFC0 — set the profile index to delete (+0x804).
MATCH_FUNC(0x44CFC0)
void TRIBE_Dialog_Player_Name::SetInt_44CFC0(int v)
{
    delete_index_804 = v;
}

MATCH_FUNC(0x44CFD0)
int TRIBE_Dialog_Player_Name::Notify_44CFD0(TPanel* who, int code, int a3, int a4)
{
    if ((who && code == 1) || code == 0 || code == 1) {
        if (mode_800 == 0) {
            if (who == ok_818) {
                if (delete_index_804 != -1) {
                    g_game_6645c4->playerProfile_1C->Remove_465090(delete_index_804);
                    g_game_6645c4->M_5B1CD0();
                }
                parent_808->FillNameList_4EF0D0();
                g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
                g_panel_system_66ea48.DestroyPanel_49F960("PlayerName Dialog");
                return 1;
            }
            if (who == cancel_81c) {
                parent_808->FillNameList_4EF0D0();
                g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
                g_panel_system_66ea48.DestroyPanel_49F960("PlayerName Dialog");
                return 1;
            }
        }
        if ((who == ok_818 && code == 1) || (who == edit_820 && code == 0)) {
            char name[52];
            edit_820->GetTrimmed_4B4400(name, 0x32);
            if (!strlen(name)) {
                SetCurrChild_4A1DD0(edit_820);
                return 1;
            }
            switch (mode_800) {
            case 1:
                g_game_6645c4->playerProfile_1C->Add_464CA0(name);
                g_game_6645c4->M_5B1CD0();
                break;
            case 2:
                g_game_6645c4->playerProfile_1C->SetName_464D70(name);
                break;
            }
            parent_808->FillNameList_4EF0D0();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            TRIBE_Screen_Main_Menu* menu = (TRIBE_Screen_Main_Menu*)parent_40;
            int mode = mode_800;
            int back = return_mode_824;
            g_panel_system_66ea48.DestroyPanel_49F960("PlayerName Dialog");
            if (mode == 1 && back != -1)
                menu->SetMode_4EFD70(back);
            return 1;
        }
        if ((who == cancel_81c && code == 1) || (who == edit_820 && code == 1)) {
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("PlayerName Dialog");
            return 1;
        }
    }
    return Forward_4A1BE0(who, code, a3, a4);
}

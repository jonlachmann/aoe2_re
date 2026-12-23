// TRIBE_Screen_Load_Saved_Game — panel_ez screen with vtable 0x625008 (87 slots). Deleting dtor
// 0x4EAE50 (slot 0) runs the dtor body 0x4EAE70.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt625008.hpp"


// 0x4EAB30 — constructor ("Load Saved Game Screen", vtable 0x625008, "scr2"):
// title and caption texts, the saved/recorded game list (+0x7EC) with its
// scroll bar, the load / delete / cancel buttons, then fill the list, select
// the current game name and link the tab ring. Written as the ctor of an
// address-suffixed view over a local screen base, like 0x4E8620.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_btn.hpp"
extern char g_vt_625008;
class TScr4EAB30 {               // local view kept: real screen base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    TScr4EAB30(char* name);
    ~TScr4EAB30();
    int M_4B9B60(PTRINT dd, char* name, int id, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, void* out, PTRINT a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    int CreateList_4A5230(void* parent, void* out, int x, int y, int w, int h, int font);
    int M_4A3D40(void* parent, void* out, int a3, int a4, PTRINT a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    void M_4A1FF0(TPanel** list, short n);
    void SetCurrChild_4A1DD0(TPanel* child);
    char pad_00[0xdc];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt625008_4EAB30 : public TScr4EAB30 {
public:
    C_vt625008_4EAB30();
    void Fill_4EAF20();
    TPanel* title_7e4;            // +0x7E4 title
    TPanel* caption_7e8;            // +0x7E8 caption
    TListPanel* list_7ec;             // +0x7EC game list
    TPanel* scroll_7f0;            // +0x7F0 scroll bar
    TButtonPanel* load_btn_7f4;             // +0x7F4 load
    TButtonPanel* cancel_btn_7f8;             // +0x7F8 cancel
    TButtonPanel* delete_btn_7fc;             // +0x7FC delete
};
MATCH_FUNC(0x4EAB30)
C_vt625008_4EAB30::C_vt625008_4EAB30() : TScr4EAB30("Load Saved Game Screen")
{
    TPanel* list[4];
    *(void**)this = &g_vt_625008;
    title_7e4 = 0;
    caption_7e8 = 0;
    list_7ec = 0;
    scroll_7f0 = 0;
    load_btn_7f4 = 0;
    cancel_btn_7f8 = 0;
    delete_btn_7fc = 0;
    if (g_game_6645c4->gameMode_1D8 == 2)
        g_game_6645c4->M_421A50();
    PTRINT dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr2", 0xc384, 1)) {
        error_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x280, 0x1e0);
    if (!M_4A4570(this, &title_7e4, 0x24ff, 0x14, 0xa, 0x258, 0x1e, 1, 1, 0, 0))
        return;
    if (!M_4A4570(this, &caption_7e8, 0x2502, 0x46, 0x32, 0x12c, 0x14, 4, 0, 0, 0))
        return;
    if (!CreateList_4A5230(this, &list_7ec, 0x46, 0x46, 0x1f4, 0x15c, 0xb))
        return;
    if (!((TEasy_Panel*)this)->M_4A55F0(&scroll_7f0, list_7ec, 0x14))
        return;
    scroll_7f0->SetHelp_4A21B0(0x7670, -1);
    if (!M_4A3D40(this, &load_btn_7f4, 0xfa1, 0, 0x5a, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &delete_btn_7fc, 0x24c9, 0, 0xfa, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &cancel_btn_7f8, 0xfa2, 0, 0x19a, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    load_btn_7f4->SetHelp_4A21B0(0x7531, -1);
    cancel_btn_7f8->SetHelp_4A21B0(0x7532, -1);
    TButtonPanel* b = cancel_btn_7f8;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    b = delete_btn_7fc;
    b->hotkey_2a8 = 0x2e;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    Fill_4EAF20();
    if (*(char*)list_7ec->GetCurLineValueThunk_4BCE80() == 0) {
        load_btn_7f4->SetDisabled_4AF980(1);
        delete_btn_7fc->SetDisabled_4AF980(1);
    }
    int i = list_7ec->FindText_4BD430(g_game_6645c4->Get_5B42E0());
    if (i != -1)
        list_7ec->MoveSelection_4B60B0(1, i, 1);
    SetCurrChild_4A1DD0(list_7ec);
    list[0] = list_7ec;
    list[1] = load_btn_7f4;
    list[2] = delete_btn_7fc;
    list[3] = cancel_btn_7f8;
    M_4A1FF0(list, 4);
}
#endif

class Td4eae70 {
public:
    void Other_4eae70();
};
MATCH_FUNC(0x4EAE50)
TRIBE_Screen_Load_Saved_Game* TRIBE_Screen_Load_Saved_Game::D_4EAE50(int flags)
{
    ((Td4eae70*)this)->Other_4eae70();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}


// 0x4EAE70 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B4EAE70 {
public:
    virtual void vslot_00(int a1);
    ~B4EAE70();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt625008_4EAE70 : public B4EAE70 {
public:
    virtual void vslot_00(int a1);
    ~C_vt625008_4EAE70();
    void* title_7e4;                  // +0x7E4
    void* caption_7e8;                  // +0x7E8
    void* list_7ec;                  // +0x7EC
    void* scroll_7f0;                  // +0x7F0
    void* load_btn_7f4;                  // +0x7F4
    void* cancel_btn_7f8;                  // +0x7F8
    void* delete_btn_7fc;                  // +0x7FC
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4EAE70)
C_vt625008_4EAE70::~C_vt625008_4EAE70()
{
    Destroy_4A2120(&title_7e4);
    Destroy_4A2120(&caption_7e8);
    Destroy_4A2120(&list_7ec);
    Destroy_4A2120(&scroll_7f0);
    Destroy_4A2120(&load_btn_7f4);
    Destroy_4A2120(&cancel_btn_7f8);
    Destroy_4A2120(&delete_btn_7fc);
}
#endif

// 0x4EAF20 — fill the +0x7EC list with the saved games ("<dir>*.gam", type 0)
// and the recorded games ("<dir>*.mgl", type 1), names without extension.
#include "ui/C_pnl_lst.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <string.h>
#pragma intrinsic(strlen)
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
typedef int (__cdecl *Sprintf1_4EAF20)(char* dst, const char* fmt, char* a);
struct T4EAF20Find {
    unsigned attrib;
    long time_create, time_access, time_write;
    unsigned long size;
    char name[260];
};
MATCH_FUNC(0x4EAF20)
void TRIBE_Screen_Load_Saved_Game::Fill_4EAF20()
{
    char name[0x104];
    T4EAF20Find fd;
    long h;
    int n;
    list_7ec->Clear_4BD5E0();
    list_7ec->bulkAdd_174 = 1;
    ((Sprintf1_4EAF20)sub_5FCE14)(name, "%s*.gam", g_game_6645c4->progInfo_24->dir_b3a);
    h = findfirst_5FEB15(name, &fd);
    if (h != -1) {
        do {
            n = strlen(fd.name) - 4;
            strncpy_5FCB40(name, fd.name, n);
            name[n] = 0;
            list_7ec->AddLine_4BCF90((PTRINT)name, 0, 0);
        } while (findnext_5FEBDF(h, &fd) != -1);
    }
    ((Sprintf1_4EAF20)sub_5FCE14)(name, "%s*.mgl", g_game_6645c4->progInfo_24->dir_b3a);
    h = findfirst_5FEB15(name, &fd);
    if (h != -1) {
        do {
            n = strlen(fd.name) - 4;
            strncpy_5FCB40(name, fd.name, n);
            name[n] = 0;
            list_7ec->AddLine_4BCF90((PTRINT)name, 1, 0);
        } while (findnext_5FEBDF(h, &fd) != -1);
    }
}
#pragma function(strlen)

// 0x4EB080 — slot +0x64 (WM_USER): message 0x17CA shows message box 0x2337.
MATCH_FUNC(0x4EB080)
int TRIBE_Screen_Load_Saved_Game::Msg_4EB080(unsigned a4, int a5)
{
    if (a4 == 0x17ca)
        MessageBoxId_4A5CE0(0x2337, 0, 0x1c2, 0x64, 1);
    return 1;
}

// 0x4EB0B0 — slot +0xC4 child notify: the "Cancel Dialog" confirmation
// deletes the selected saved/recorded game file; delete asks for it;
// double-click and load start the game (recorded games through mode 3,
// a failed saved-game load shows 0x2501); cancel returns to the game screen
// (resuming it) or the main menu.
#ifndef MATCHED_NATIVE
#include "ui/C_pnl_btn.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt621F6C_views.hpp"
class T4EB0B0Menu {               // local view kept: real ctor (0x4EB4B0) for the new-expression EH state
public:
    T4EB0B0Menu();
    char pad_00[0xd2c];
};
#pragma intrinsic(strcpy, strcmp)
MATCH_FUNC(0x4EB0B0)
int TRIBE_Screen_Load_Saved_Game::Notify_4EB0B0(TPanel* who, int code, int id1, int id2)
{
    char path[0x100];
    char file[0x104];
    char name[0x104];
    char msg[0x22c];
    if (!who)
        goto base;
    if (who->Get_4A2060()
        && strcmp((char*)who->Get_4A2060(), "Cancel Dialog") == 0)
    {
        g_panel_system_66ea48.DestroyPanel_49F960("Cancel Dialog");
        if (code == 0)
        {
            if (list_7ec->GetLineValue_4BD5B0(list_7ec->GetCurLine_4BCE60()) == 1)
            {
                char* dir = g_game_6645c4->progInfo_24->dir_b3a;
                sub_5FCE14(path, "%s%s.mgl", dir, (char*)list_7ec->GetCurLineValueThunk_4BCE80());
            }
            else
            {
                char* dir = g_game_6645c4->progInfo_24->dir_b3a;
                sub_5FCE14(path, "%s%s.gam", dir, (char*)list_7ec->GetCurLineValueThunk_4BCE80());
            }
            unlink_5FCC68(path);
            list_7ec->RemoveLine_4BD310(list_7ec->GetSelection_4BD3E0());
            if (*(char*)list_7ec->GetCurLineValueThunk_4BCE80() == 0)
            {
                load_btn_7f4->SetDisabled_4AF980(1);
                delete_btn_7fc->SetDisabled_4AF980(1);
            }
        }
        return 1;
    }
    if (who == delete_btn_7fc && code == 1 && *(char*)list_7ec->GetCurLineValueThunk_4BCE80() != 0)
    {
        Hook_4A2140(0x24ca, path, 0x100);
        sub_5FCE14(msg, path, (char*)list_7ec->GetCurLineValueThunk_4BCE80());
        YesNoBox_4A5EA0(msg, "Cancel Dialog", 0x1c2, 0x64);
    }
    if (who == list_7ec)
    {
        if (code == 3)
        {
            Notify_C4(load_btn_7f4, 1, 0, 0);
            return 1;
        }
    }
    else if (who == load_btn_7f4)
    {
        if (code == 1)
        {
            if (list_7ec->GetLineCount_4BCE40() > 0)
            {
                strcpy(name, (char*)list_7ec->GetCurLineValueThunk_4BCE80());
                if (list_7ec->GetLineValue_4BD5B0(list_7ec->GetCurLine_4BCE60()) == 1)
                {
                    sub_5FCE14(file, "%s.mgl", name);
                    g_game_6645c4->M_5B84F0(file, 3);
                    return 1;
                }
                sub_5FCE14(file, "%s.gam", name);
                if (!g_game_6645c4->M_5B84F0(file, 0))
                    MessageBoxId_4A5CE0(0x2501, 0, 0x1c2, 0x64, 1);
            }
            return 1;
        }
    }
    else if (who == cancel_btn_7f8 && code == 1)
    {
        if (g_panel_system_66ea48.FindPanel_49F630("Game Screen"))
        {
            if (g_game_6645c4->Get9A9_4217B0() == code && !g_game_6645c4->last_41F660_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
        }
        else
        {
            g_game_6645c4->Hook_421E60();
            new T4EB0B0Menu();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
        }
        g_panel_system_66ea48.DestroyPanel_49F960("Load Saved Game Screen");
        return 1;
    }
base:
    return M_4A6360((class T4A6360Panel*)who, code, id1, id2);
}
#pragma function(strcpy, strcmp)
#endif

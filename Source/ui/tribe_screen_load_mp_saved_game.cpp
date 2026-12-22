// tribe_screen_load_mp_saved_game.cpp: TU172 of the original link order (0x4F25D0-0x4F3460), medium confidence; name: inferred: core vt:0x62551C TRIBE_Screen_Load_MP_Saved_Game.
// Classes: vt:0x62551C; "Load Multiplayer Saved Game Screen"
// Assembled by Scripts/tu_move.py from Source/ui/C_vt62551C.cpp, Source/ui/C_vt6256F8.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt62551C.cpp
// TRIBE_Screen_Load_MP_Saved_Game — panel_ez screen with vtable 0x62551C (87 slots). Deleting dtor
// 0x4F2980 (slot 0) runs the dtor body 0x4F29A0.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt62551C.hpp"


// 0x4F25D0 — constructor ("Load Multiplayer Saved Game Screen", vtable
// 0x62551C, "scr2"): title and two captions, the saved game list (+0x7F0)
// with its scroll bar, the player list (+0x7F4), the load / delete / cancel
// buttons, then fill the list, show the first game, select the current game
// name and link the tab ring. Written as the ctor of an address-suffixed view
// over a local screen base, like 0x4EAB30.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_txt.hpp"
extern char g_vt_62551C;
class TScr4F25D0 {               // local view kept: real screen base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    TScr4F25D0(char* name);
    ~TScr4F25D0();
    int M_4B9B60(int dd, char* name, int id, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, void* out, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    int CreateList_4A5230(void* parent, void* out, int x, int y, int w, int h, int font);
    int M_4A3D40(void* parent, void* out, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    void M_4A1FF0(TPanel** list, short n);
    void SetCurrChild_4A1DD0(TPanel* child);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt62551C_4F25D0 : public TScr4F25D0 {
public:
    C_vt62551C_4F25D0();
    void Fill_4F30F0();
    void Show_4F2A70(int name);
    TPanel* f_7e4;            // +0x7E4 title
    TPanel* f_7e8;            // +0x7E8 caption
    TPanel* f_7ec;            // +0x7EC caption
    TListPanel* list_7f0;          // +0x7F0 saved game list
    TListPanel* list_7f4;          // +0x7F4 player list
    TPanel* f_7f8;            // +0x7F8 scroll bar
    TButtonPanel* btn_7fc;           // +0x7FC load
    TButtonPanel* btn_800;           // +0x800 cancel
    TButtonPanel* btn_804;           // +0x804 delete
};
#endif

class Td4f29a0 {
public:
    void Other_4f29a0();
};

// 0x4F29A0 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B4F29A0 {
public:
    virtual void vslot_00(int a1);
    ~B4F29A0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt62551C_4F29A0 : public B4F29A0 {
public:
    virtual void vslot_00(int a1);
    ~C_vt62551C_4F29A0();
    void* f_7e4;                  // +0x7E4
    void* f_7e8;                  // +0x7E8
    void* f_7ec;                  // +0x7EC
    void* f_7f0;                  // +0x7F0
    void* f_7f4;                  // +0x7F4
    void* f_7f8;                  // +0x7F8
    void* f_7fc;                  // +0x7FC
    void* f_800;                  // +0x800
    void* f_804;                  // +0x804
};
#ifndef MATCHED_NATIVE

// 0x4F2A70 — show the saved game `name` in the player list (+0x7F4): its
// header (0x439C90) must load with both valid flags, else string 0x2655.
// Lines: the three header names (0x264A..0x264C), the game kind
// (0x264D + 0x264E/0x2650/0x2651/0x264F), the scenario (0x2F58) or map
// type/size (0x2652/0x2653, 0x2973.. sizes, 0x2A7B.. map types), a blank
// line, then the players of records 0..4 and 5..8 (0x2654) skipping the
// ones whose +0x0C equals the header's +0x594.
#include "game/C_cluster_438F10.hpp"
extern TSavedGameList* g_saved_game_list_66450c;
extern char g_662be0[];
struct T4F2A70Player {            // 0xA0-byte player record (R439840Player)
    int used_00;                  // +0x00
    int field_04;                 // +0x04
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C
    char name_10[0x84];           // +0x10
    int field_94;                 // +0x94
    int field_98;                 // +0x98
    int field_9c;                 // +0x9C
};
struct T4F2A70Hdr {               // R439840Hdr (0xE48 bytes)
    char pad_00[0x14];
    int field_14;                 // +0x014 valid
    int field_18;                 // +0x018 valid
    char pad_1c[0x120 - 0x1c];
    char text_120[0x1f4];         // +0x120
    char text_314[0x1f4];         // +0x314
    char text_508[0x58c - 0x508]; // +0x508
    int field_58c;                // +0x58C
    int field_590;                // +0x590
    int field_594;                // +0x594
    char pad_598[0x5c4 - 0x598];
    T4F2A70Player players[9];     // +0x5C4
    char pad_b64[0xc04 - 0xb64];
    int field_c04;                // +0xC04 scenario game
    char text_c08[0xdfc - 0xc08]; // +0xC08 scenario name
    int field_dfc;                // +0xDFC
    int field_e00;                // +0xE00
    int field_e04;                // +0xE04
    int field_e08;                // +0xE08 map size
    int field_e0c;                // +0xE0C map type
    char pad_e10[0xe48 - 0xe10];
};
#include "types/ui/C_cluster_4BCFE0.h"
typedef int (__cdecl* Sprintf4F2A70a)(char* dst, const char* fmt);
typedef int (__cdecl* Sprintf4F2A70b)(char* dst, const char* fmt, char* a);
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
#endif

// 0x4F30F0 — refill the saved game list: every listed game (last first) whose
// header loads with both valid flags set goes in with its index.
#include "game/C_cluster_438F10.hpp"
extern TSavedGameList* g_saved_game_list_66450c;

// 0x4F3190 — with a saved game selected, hand its name to the main menu's
// join path (0x4F1390) and drop this screen.
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt6251E4.hpp"

// 0x4F31E0 — slot +0xC4 child notify. "Cancel Dialog" answers (yes deletes
// the selected game and refills the list), delete asks first (string 0x24CA),
// list double click = load, load / cancel buttons.
#include "ui/C_vt621F6C_views.hpp"
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
#include "sim/C_vt62C1E0.hpp"

// ---- from Source/ui/C_vt6256F8.cpp
#include "C_vt6256F8.hpp"
#include "gfx/T464FD0.hpp"   // player-profile list (app +0x1C)
#include "globals.hpp"
#include "C_pnl_btn.hpp"

#include "game/C_global_66451C.hpp"   // g_comm_handler_664520
#include "game/S438120.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

class Td4f37c0 {
public:
    void Other_4f37c0();
};

#define REC hdr_ddc.players_5c4[slot]

#undef REC

// 0x4F4420 — slot +0x64 override: COMM_LAUNCH_GAME (0x17AF) starts the saved
// game (stop the +0xB9C sound, reset the chat, load the comm object's save
// name); everything else goes to the base handler 0x4F9AE0.
#include "game/C_cluster_422A40.hpp"

#include "ui/C_cluster_49F630.hpp"

#undef REC

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F25D0)
C_vt62551C_4F25D0::C_vt62551C_4F25D0() : TScr4F25D0("Load Multiplayer Saved Game Screen")
{
    TPanel* list[4];
    *(void**)this = &g_vt_62551C;
    f_7e4 = 0;
    f_7e8 = 0;
    list_7f0 = 0;
    f_7f8 = 0;
    list_7f4 = 0;
    btn_7fc = 0;
    btn_800 = 0;
    btn_804 = 0;
    f_7ec = 0;
    if (g_game_6645c4->gameMode_1D8 == 2)
        g_game_6645c4->M_421A50();
    int dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr2", 0xc384, 1)) {
        field_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x280, 0x1e0);
    if (!M_4A4570(this, &f_7e4, 0x24ff, 0x14, 0xa, 0x258, 0x1e, 1, 1, 0, 0))
        return;
    if (!M_4A4570(this, &f_7e8, 0x2502, 0x46, 0x32, 0x12c, 0x14, 4, 0, 0, 0))
        return;
    if (!M_4A4570(this, &f_7ec, 0x3336, 0x46, 0x113, 0x12c, 0x14, 4, 0, 0, 0))
        return;
    if (!CreateList_4A5230(this, &list_7f0, 0x46, 0x46, 0x1f4, 0xc8, 0xb))
        return;
    if (!((TEasy_Panel*)this)->M_4A55F0(&f_7f8, list_7f0, 0x14))
        return;
    f_7f8->SetHelp_4A21B0(0x7670, -1);
    if (!CreateList_4A5230(this, &list_7f4, 0x46, 0x127, 0x1f4, 0x87, 0xb))
        return;
    list_7f4->field_88 = 0;
    ((S4BBA00*)list_7f4)->M_4BBA60(0);
    if (!M_4A3D40(this, &btn_7fc, 0xfa1, 0, 0x5a, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &btn_804, 0x24c9, 0, 0xfa, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &btn_800, 0xfa2, 0, 0x19a, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    btn_7fc->SetHelp_4A21B0(0x7531, -1);
    btn_800->SetHelp_4A21B0(0x7532, -1);
    TButtonPanel* b = btn_800;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    b = btn_804;
    b->hotkey_2a8 = 0x2e;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    Fill_4F30F0();
    if (*(char*)list_7f0->GetCurLineValueThunk_4BCE80() == 0) {
        btn_7fc->SetDisabled_4AF980(1);
        btn_804->SetDisabled_4AF980(1);
        list_7f4->Clear_4BD5E0();
    } else
        Show_4F2A70(list_7f0->GetCurLineValueThunk_4BCE80());
    int i = list_7f0->FindText_4BD430(g_game_6645c4->Get_5B42E0());
    if (i != -1)
        list_7f0->MoveSelection_4B60B0(1, i, 1);
    SetCurrChild_4A1DD0(list_7f0);
    list[0] = list_7f0;
    list[1] = btn_7fc;
    list[2] = btn_804;
    list[3] = btn_800;
    M_4A1FF0(list, 4);
}
#endif

MATCH_FUNC(0x4F2980)
TRIBE_Screen_Load_MP_Saved_Game* TRIBE_Screen_Load_MP_Saved_Game::D_4F2980(int flags)
{
    ((Td4f29a0*)this)->Other_4f29a0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F29A0)
C_vt62551C_4F29A0::~C_vt62551C_4F29A0()
{
    Destroy_4A2120(&f_7e4);
    Destroy_4A2120(&f_7e8);
    Destroy_4A2120(&f_7f0);
    Destroy_4A2120(&f_7f4);
    Destroy_4A2120(&f_7f8);
    Destroy_4A2120(&f_7fc);
    Destroy_4A2120(&f_800);
    Destroy_4A2120(&f_804);
    Destroy_4A2120(&f_7ec);
}
#endif

#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy, strcat)
MATCH_FUNC(0x4F2A70)
void TRIBE_Screen_Load_MP_Saved_Game::Show_4F2A70(int name)
{
    int first;
    int i;
    char kind[0x100];
    char line[0x400];
    char size[0x400];
    T4F2A70Hdr hdr;

    player_list_7f4->Clear_4BD5E0();
    if (g_saved_game_list_66450c->Load_439C90((R439840Hdr*)&hdr, (char*)name) && hdr.field_14 && hdr.field_18) {
        ((Sprintf4F2A70b)sub_5FCE14)(line, GetString_4A2180(0x264a), hdr.text_120);
        player_list_7f4->AddLine_4BCF90((int)line, 0, 0);
        ((Sprintf4F2A70b)sub_5FCE14)(line, GetString_4A2180(0x264b), hdr.text_314);
        player_list_7f4->AddLine_4BCF90((int)line, 0, 0);
        ((Sprintf4F2A70b)sub_5FCE14)(line, GetString_4A2180(0x264c), hdr.text_508);
        player_list_7f4->AddLine_4BCF90((int)line, 0, 0);
        ((Sprintf4F2A70a)sub_5FCE14)(line, GetString_4A2180(0x264d));
        if (hdr.field_dfc)
            strcat(line, GetString_4A2180(0x264e));
        else if (hdr.field_e00)
            strcat(line, GetString_4A2180(0x2650));
        else if (hdr.field_c04)
            strcat(line, GetString_4A2180(0x2651));
        else if (hdr.field_e04)
            strcat(line, GetString_4A2180(0x264f));
        player_list_7f4->AddLine_4BCF90((int)line, 0, 0);
        if (hdr.field_c04) {
            ((Sprintf4F2A70b)sub_5FCE14)(line, GetString_4A2180(0x2f58), hdr.text_c08);
        } else {
            switch (hdr.field_e08) {
            case 0: strcpy(size, GetString_4A2180(0x2973)); break;
            case 1: strcpy(size, GetString_4A2180(0x2974)); break;
            case 2: strcpy(size, GetString_4A2180(0x2975)); break;
            case 3: strcpy(size, GetString_4A2180(0x2976)); break;
            case 4: strcpy(size, GetString_4A2180(0x2977)); break;
            case 5: strcpy(size, GetString_4A2180(0x2978)); break;
            }
            if (hdr.field_e04) {
                switch (hdr.field_e0c) {
                case 9: strcpy(kind, GetString_4A2180(0x2a7b)); break;
                case 10: strcpy(kind, GetString_4A2180(0x2a7c)); break;
                case 11: strcpy(kind, GetString_4A2180(0x2a7d)); break;
                case 12: strcpy(kind, GetString_4A2180(0x2a7e)); break;
                case 13: strcpy(kind, GetString_4A2180(0x2a7f)); break;
                case 14: strcpy(kind, GetString_4A2180(0x2a80)); break;
                case 15: strcpy(kind, GetString_4A2180(0x2a81)); break;
                case 16: strcpy(kind, GetString_4A2180(0x2a82)); break;
                case 17: strcpy(kind, GetString_4A2180(0x2a83)); break;
                case 18: strcpy(kind, GetString_4A2180(0x2a84)); break;
                case 19: strcpy(kind, GetString_4A2180(0x2a85)); break;
                case 20: strcpy(kind, GetString_4A2180(0x2a86)); break;
                case 21: strcpy(kind, GetString_4A2180(0x2a87)); break;
                case 22: strcpy(kind, GetString_4A2180(0x2a88)); break;
                case 23: strcpy(kind, GetString_4A2180(0x2a89)); break;
                case 24: strcpy(kind, GetString_4A2180(0x2a8a)); break;
                default: strcpy(kind, "Unknown Map Type"); break;
                }
                ((Sprintf4F2A70a)sub_5FCE14)(line, GetString_4A2180(0x2652));
                strcat(line, kind);
                strcat(line, ", ");
                strcat(line, size);
            } else {
                ((Sprintf4F2A70b)sub_5FCE14)(line, GetString_4A2180(0x2653), size);
            }
        }
        player_list_7f4->AddLine_4BCF90((int)line, 0, 0);
        player_list_7f4->AddLine_4BCF90((int)g_662be0, 0, 0);
        ((Sprintf4F2A70a)sub_5FCE14)(line, GetString_4A2180(0x2654));
        first = 1;
        for (i = 0; i < 5; i++) {
            if (hdr.players[i].used_00 && hdr.players[i].field_0c != hdr.field_594) {
                if (first)
                    first = 0;
                else
                    strcat(line, ", ");
                strcat(line, hdr.players[i].name_10);
            }
        }
        player_list_7f4->AddLine_4BCF90((int)line, 0, 0);
        ((Sprintf4F2A70a)sub_5FCE14)(line, GetString_4A2180(0x2654));
        first = 1;
        int any = 0;
        for (i = 5; i < 9; i++) {
            if (hdr.players[i].used_00 && hdr.players[i].field_0c != hdr.field_594) {
                if (first)
                    first = 0;
                else
                    strcat(line, ", ");
                strcat(line, hdr.players[i].name_10);
                any = 1;
            }
        }
        if (any)
            player_list_7f4->AddLine_4BCF90((int)line, 0, 0);
    } else {
        ((C_cluster_4BCFE0*)player_list_7f4)->AppendLineId_4BCFE0(0x2655, 0);
    }
}
#pragma function(strcpy, strcat)
#endif

#pragma function(strcat)
#pragma function(strcpy)
MATCH_FUNC(0x4F30F0)
void TRIBE_Screen_Load_MP_Saved_Game::Fill_4F30F0()
{
    list_7f0->Clear_4BD5E0();
    for (int i = g_saved_game_list_66450c->count_E58 - 1; i >= 0; i--) {
        char name[260];
        R439840Hdr hdr;
        g_saved_game_list_66450c->GetName_4393A0(i, name);
        g_saved_game_list_66450c->Default_439410(&hdr);
        int ok = g_saved_game_list_66450c->Load_439C90(&hdr, name);
        if (hdr.field_14 && hdr.valid_18 && ok)
            list_7f0->AddLine_4BCF90((int)name, i, 0);
    }
}
#pragma intrinsic(strcat)
#pragma intrinsic(strcpy)

#pragma function(strcat)
#pragma function(strcpy)
MATCH_FUNC(0x4F3190)
void TRIBE_Screen_Load_MP_Saved_Game::Load_4F3190()
{
    if (*(char*)list_7f0->GetCurLineValueThunk_4BCE80()) {
        TRIBE_Screen_Main_Menu* menu = (TRIBE_Screen_Main_Menu*)g_panel_system_66ea48.FindPanel_49F630("Main Menu");
        if (menu) {
            menu->Join_4F1390(list_7f0->GetCurLineValueThunk_4BCE80());
            g_panel_system_66ea48.DestroyPanel_49F960("Load Multiplayer Saved Game Screen");
        }
    }
}
#pragma intrinsic(strcat)
#pragma intrinsic(strcpy)

#pragma function(strcat)
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F31E0)
int TRIBE_Screen_Load_MP_Saved_Game::Notify_4F31E0(TPanel* who, int code, int a3, int a4)
{
    char fmt[0x100];
    char buf[0x22c];

    if (who) {
        if (who->Get_4A2060()
            && !strcmp((char*)who->Get_4A2060(), "Cancel Dialog")) {
            g_panel_system_66ea48.DestroyPanel_49F960("Cancel Dialog");
            if (code)
                return 1;
            g_saved_game_list_66450c->Delete_439A70((char*)list_7f0->GetCurLineValueThunk_4BCE80());
            Fill_4F30F0();
            if (!*(char*)list_7f0->GetCurLineValueThunk_4BCE80()) {
                ok_btn_7fc->SetDisabled_4AF980(1);
                delete_btn_804->SetDisabled_4AF980(1);
                player_list_7f4->Clear_4BD5E0();
                return 1;
            }
            Show_4F2A70(list_7f0->GetCurLineValueThunk_4BCE80());
            return 1;
        }
        if (who == delete_btn_804 && code == 1 && *(char*)list_7f0->GetCurLineValueThunk_4BCE80()) {
            Hook_4A2140(0x24ca, fmt, 0x100);
            sub_5FCE14(buf, fmt, list_7f0->GetCurLineValueThunk_4BCE80());
            YesNoBox_4A5EA0(buf, "Cancel Dialog", 0x1c2, 0x64);
        }
        if (who == list_7f0) {
            if (code == 3) {
                Notify_C4(ok_btn_7fc, 1, 0, 0);
                return 1;
            }
            if (code == 1) {
                Show_4F2A70(list_7f0->GetCurLineValueThunk_4BCE80());
                return 1;
            }
        } else if (who == ok_btn_7fc) {
            if (code == 1) {
                Load_4F3190();
                return 1;
            }
        } else if (who == cancel_btn_800 && code == 1) {
            g_game_6645c4->Hook_421E60();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Load Multiplayer Saved Game Screen");
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif
#pragma intrinsic(strcat)
#pragma intrinsic(strcpy)

MATCH_FUNC(0x4F3440)
TRIBE_Screen_MP_Setup_Load* TRIBE_Screen_MP_Setup_Load::D_4F3440(int flags)
{
    ((Td4f37c0*)this)->Other_4f37c0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

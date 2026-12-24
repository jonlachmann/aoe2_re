#include "ptrint.h"
#include "C_scr_ach.hpp"
#include "globals.hpp"
#include "game/C_global_66451C.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_scr_game.hpp"
#include "engine-late/C_vt62C9CC.hpp"
#include "engine-late/C_cluster_5C30C0.hpp"
#include "sim/C_vt62B5A0.hpp"
#include "sim/C_cluster_5942E0.hpp"
#include <string.h>


// 0x4CFC10 — achievements screen ctor ("Achievements Screen", background
// "scr10"/0xC38D): clear the child panel pointers, load the six shapes
// (decal, two banners, tabs, button, team) and their frame sizes, the game
// time text, title/subtitle labels, the timeline graph (+0xC90), the six page
// tabs, the OK button (+0xAC8; exit kind +0x7EC from the game state), the
// "restart" button (+0xACC), the player name/team rows, the column labels and
// the 8x8 value table; then open page 1. Written over an address-suffixed
// view so the real screen-base ctor/dtor give the EH frame.
// A local for g_game_6645c4->field_90 gives the original's eax for the +0xC84 store.
#include "sim/C_vt62C064.hpp"
#include "ui/C_pnl_btn.hpp"
#include "globals.hpp"
class B4CFC10 {                   // local view kept: real screen-base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    virtual void Delete_00(int a1);
    B4CFC10(char* name);          // 0x4B9B30
    ~B4CFC10();                   // 0x4B9B50
    void SetF8_4A3410(int a, int b);
    int M_4B9B60(PTRINT a1, char* a2, int a3, int a4);
    void SetInt_4A38F0(int v);
    int M_4A4830(void* parent, void* out, char* text, int x, int y, int w, int h,
                  int font, int a9, int a10, int a11);
    int Text_4A4570(void* parent, void* out, PTRINT text, int x, int y, int w, int h,
                    int font, int a9, int a10, int a11);
    int M_4A6730(void* parent, void* out, int a3, int a4, int a5, int a6, int c7, int c8,
                 int c9, int c10, int a11, int a12);
    int Button_4A3D40(void* parent, void* out, int text, int text2, PTRINT x, int y, int w,
                      int h, int a9, int a10, int a11);
    int CreateButton_4A3DE0(void* parent, void* out, char* text, PTRINT text2, PTRINT x, int y,
                            int w, int h, int style, int font, int id);
    void M_4A1FF0(TPanel** list, short n);
    void SetCurrChild_4A1DD0(TPanel* child);
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
};
class T4CFC10Graph {              // local view kept: this caller passes the colours int-widened (owner TRIBE_Panel_Timeline declares 0x5ADE20 with byte params)
public:
    void Set_5ADE20(int a, int b, int c, int d, int e, int f, int g);
    void SetMarkerShapeX_5AE260(char* name, int id);    // 0x5AE260 marker shape
    void SetBackgroundShape_5ADF80(char* name, int id);    // 0x5ADF80 background shape
};
struct TAchColor { PTRINT f0; int index_4; };
struct TAchPl { char pad_00[PAD(0x98, 192)]; char* name_98; char pad_9c[PAD(0x158 - 0x9c, 208)]; TAchColor* color_158; };
struct TAchWorld { char pad_00[PAD(0x10, 24)]; unsigned time_10; char pad_14[PAD(0x48 - 0x14, 76)]; short count_48;
                   char pad_4a[2]; TAchPl** players_4c; };
extern int g_close_requested_74067C;
typedef int (__cdecl *AchCtorSprintf)(char* dst, const char* fmt, int a, int b, int c);
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);
class C_scr_ach_4CFC10 : public B4CFC10 {
public:
    virtual void Delete_00(int a1);
    C_scr_ach_4CFC10(char* title, int mode);
    void ShowPage_4D0D60(int page);
    void GetColors_4D3B00(int index, int* color, int* shadow);
    int end_mode_7e4;                // +0x7E4
    int page_7e8;                // +0x7E8
    int exit_kind_7ec;                // +0x7EC
    int columns_7f0;                // +0x7F0
    int tab_hover_7f4;                // +0x7F4
    PTRINT hover_tab_7f8;                // +0x7F8
    int w_7fc;                    // +0x7FC shape frame sizes
    int h_800;                    // +0x800
    int w_804;                    // +0x804
    int h_808;                    // +0x808
    int w_80c;                    // +0x80C
    int h_810;                    // +0x810
    int w_814;                    // +0x814
    int h_818;                    // +0x818
    int cell_char_w_81c;                // +0x81C
    int cell_chars_820;                // +0x820
    TTextPanel* field_824;         // +0x824
    TTextPanel* title_828;         // +0x828
    TTextPanel* panel_82c;         // +0x82C
    char pad_830[0xab0 - 0x830];
    TTextPanel* field_ab0[6];      // +0xAB0
    TButtonPanel* field_ac8;         // +0xAC8
    TButtonPanel* panel_acc;         // +0xACC
    TTextPanel* table_ad0[8][8];   // +0xAD0
    TTextPanel* col_headers_bd0[8];      // +0xBD0
    TTextPanel* names_bf0[8];      // +0xBF0
    TTextPanel* panel_c10;         // +0xC10
    TTextPanel* teams_c14[8];      // +0xC14
    TTextPanel* panel_c34;         // +0xC34
    TTextPanel* col_labels_c38[8];      // +0xC38
    TTextPanel* text_c58;         // +0xC58
    TTextPanel* panel_c5c;         // +0xC5C
    TTextPanel* back_btn_c60;         // +0xC60
    TShape* marker_shape_c64;      // +0xC64
    TShape* color_shape_c68;      // +0xC68
    TShape* shape_c6c;      // +0xC6C
    TShape* tab_shape_c70;      // +0xC70
    TShape* team_shape_c74;      // +0xC74
    TShape* shape_c78;      // +0xC78
    PTRINT sound_C7C;                // +0xC7C
    int sound_id_c80;                // +0xC80
    TSound_Driver* sound_mgr_c84;  // +0xC84
    int field_c88;                // +0xC88
    int field_c8c;                // +0xC8C
    TPanel* panel_c90;        // +0xC90
    TTextPanel* panel_c94;         // +0xC94
    int music_started_c98;                // +0xC98
};
#define ACH_CW() ((TAchWorld*)g_game_6645c4->world_41C)
MATCH_FUNC(0x4CFC10)
C_scr_ach_4CFC10::C_scr_ach_4CFC10(char* title, int mode) : B4CFC10("Achievements Screen")
{
    char bg[260];
    char text[100];
    TPanel* list[2];
    int color;
    int shadow;
    int i;
    int j;
    int x;
    int y;
    int n;

    end_mode_7e4 = mode;
    exit_kind_7ec = 0;
    tab_hover_7f4 = 0;
    hover_tab_7f8 = 0;
    field_824 = 0;
    panel_82c = 0;
    title_828 = 0;
    text_c58 = 0;
    panel_c90 = 0;
    panel_c94 = 0;
    marker_shape_c64 = 0;
    color_shape_c68 = 0;
    shape_c6c = 0;
    tab_shape_c70 = 0;
    shape_c78 = 0;
    team_shape_c74 = 0;
    sound_C7C = 0;
    sound_id_c80 = -1;
    w_7fc = 0;
    h_800 = 0;
    w_804 = 0;
    h_808 = 0;
    w_80c = 0;
    h_810 = 0;
    w_814 = 0;
    h_818 = 0;
    back_btn_c60 = 0;
    field_c88 = 0;
    field_c8c = 0;
    TSound_Driver* snd = g_game_6645c4->soundManager_90;
    sound_mgr_c84 = snd;
    music_started_c98 = 0;
    g_close_requested_74067C = 0;
    cell_char_w_81c = 8;
    cell_chars_820 = 0xc;
    {
        int* e = (int*)g_game_6645c4->Font_41F6A0(0x1d);
        if (e) {
            int w = e[1];
            cell_char_w_81c = w;
            cell_chars_820 = 0x55 / w;
        }
    }
    for (i = 0; i < 6; i++)
        field_ab0[i] = 0;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            table_ad0[i][j] = 0;
    field_ac8 = 0;
    panel_acc = 0;
    for (i = 0; i < 8; i++)
        col_headers_bd0[i] = 0;
    for (i = 0; i < 8; i++) {
        names_bf0[i] = 0;
        teams_c14[i] = 0;
    }
    panel_c5c = 0;
    panel_c34 = 0;
    for (i = 0; i < 8; i++)
        col_labels_c38[i] = 0;
    panel_c10 = 0;
    strcpy(bg, "scr10");
    SetF8_4A3410(0x320, 0x258);
    PTRINT dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, bg, 0xc38d, 1)) {
        error_dc = 1;
        return;
    }
    SetInt_4A38F0(0);

    marker_shape_c64 = new TShape("AchDecal.slp", 0xc64e);
    if (marker_shape_c64 && !marker_shape_c64->valid_14) {
        delete marker_shape_c64;
        marker_shape_c64 = 0;
    } else
        marker_shape_c64->Size_51EB40(0, &w_7fc, &h_800);
    color_shape_c68 = new TShape("PNBnr1.slp", 0xc64a);
    if (color_shape_c68 && !color_shape_c68->valid_14) {
        delete color_shape_c68;
        color_shape_c68 = 0;
    } else
        color_shape_c68->Size_51EB40(0, &w_804, &h_808);
    shape_c6c = new TShape("PNBnr2.slp", 0xc64f);
    if (color_shape_c68 && !color_shape_c68->valid_14) {
        delete shape_c6c;
        shape_c6c = 0;
    } else
        shape_c6c->Size_51EB40(0, &w_80c, &h_810);
    tab_shape_c70 = new TShape("sat_tabs.slp", 0xc64d);
    if (tab_shape_c70 && !tab_shape_c70->valid_14) {
        delete tab_shape_c70;
        tab_shape_c70 = 0;
        error_dc = 1;
        return;
    }
    tab_shape_c70->Size_51EB40(0, &w_814, &h_818);
    shape_c78 = new TShape("sat_btn.slp", 0xc650);
    if (shape_c78 && !shape_c78->valid_14) {
        delete shape_c78;
        shape_c78 = 0;
        error_dc = 1;
        return;
    }
    team_shape_c74 = new TShape("AchTeam.slp", 0xc651);
    if (team_shape_c74 && !team_shape_c74->valid_14) {
        delete team_shape_c74;
        team_shape_c74 = 0;
        error_dc = 1;
        return;
    }

    {
        int secs = ACH_CW()->time_10 / 1000;
        int mins = 0;
        int hrs = 0;
        if (secs > 59) {
            mins = secs / 60;
            secs -= mins * 60;
            if (mins > 59) {
                hrs = mins / 60;
                mins -= hrs * 60;
            }
        }
        ((AchCtorSprintf)sub_5FCE14)(text, "%02ld:%02ld:%02ld", hrs, mins, secs);
    }
    M_4A4830(this, &panel_82c, text, 0x276, 0x10, 0x6e, 0x19, 0xb, 0, 0, 0);
    panel_82c->SetAlign_4BB9E0(3, 2);
    if (!Text_4A4570(this, &field_824, 0x26d0, 0x113, 1, 0x12c, 0x23, 1, 1, 1, 1)) {
        error_dc = 1;
        return;
    }
    if (!Text_4A4570(this, &title_828, 0x26d2, 0x140, 0x1c, 0xc8, 0x19, 4, 1, 1, 1)) {
        error_dc = 1;
        return;
    }
    if (!Text_4A4570(this, &text_c58, 0, 0x41, 0x1e7, 0x1c2, 0x37, 0x1d, 0, 0, 1)) {
        error_dc = 1;
        return;
    }
    if (!M_4A6730(this, &panel_c90, 0x1e, 0x23, 0x2ee, 0x1c3, 0xd, 0xd, 0xd, 0xd, 0x320, 0x258)) {
        error_dc = 1;
        return;
    }
    ((T4CFC10Graph*)panel_c90)->Set_5ADE20(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                                         bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    ((T4CFC10Graph*)panel_c90)->SetMarkerShapeX_5AE260("AchDecal.slp", 0xc64e);
    ((T4CFC10Graph*)panel_c90)->SetBackgroundShape_5ADF80("tml_bck.slp", 0xc64b);
    panel_c90->SetActive_14(0);
    ((TPanel*)panel_c90)->M_4A1E50(1, 0);
    if (!Text_4A4570(this, &panel_c94, 0, 0x21, 0x26, 0x2d4, 0x1c1, 0x1d, 0, 0, 0)) {
        error_dc = 1;
        return;
    }
    panel_c94->SetActive_14(1);
    panel_c94->SetHelp_4A21B0(0xa597, -1);
    SetInt_4A38F0(1);
    if (!Button_4A3D40(this, &back_btn_c60, 0x3ea, 0, 0, 0, 0, 0, -1, -1, 0)) {
        error_dc = 1;
        return;
    }
    SetInt_4A38F0(0);
    back_btn_c60->SetActive_14(0);
    back_btn_c60->SetPositioning_18(9, 4, 4, 4, 4, 0x14, 0x14, 0x14, 0x14, 0, 0, 0, 0);
    for (i = 0; i < 6; i++) {
        if (!Text_4A4570(this, &field_ab0[i], 0, i * 0x6c + 0x50, 0x217, 0x64, 0x3c, 0xb, 1, 1, 1)) {
            error_dc = 1;
            return;
        }
        field_ab0[i]->SetText_104(i + 0x268f, 0, 0);
        field_ab0[i]->SetHelp_4A21B0(i + 0xa4ec, -1);
        field_ab0[i]->SetAlign_4BB9E0(0, 0);
        ((TPanel*)field_ab0[i])->M_4A1E50(1, 0);
        field_ab0[i]->SetActive_14(1);
    }
    sound_id_c80 = 1;
    sound_C7C = g_game_6645c4->Sound_41F6E0(1);
    if (!CreateButton_4A3DE0(this, &field_ac8, g_str_empty_662BE0, 0, 0x282, 0x1ee, 0x89, 0x28, 0x1e, 0, 0)) {
        error_dc = 1;
        return;
    }
    field_ac8->SetInt_5AED50(4);
    field_ac8->SetBevelStyle_4AF350(0);
    field_ac8->SetShape_4AF4D0(0, shape_c78, 0);
    field_ac8->SetShape_4AF4D0(1, shape_c78, 1);
    if (end_mode_7e4 == 0) {
        field_ac8->SetTextId_4AF720(0, 0x2699);
        field_ac8->SetHelp_4A21B0(0xa4f3, -1);
        exit_kind_7ec = 1;
    } else {
        back_btn_c60->SetActive_14(1);
        if (g_game_6645c4->Get9A9_4217B0() != 1) {
            if (end_mode_7e4 == 1) {
                field_ac8->SetTextId_4AF720(0, 0x2699);
                field_ac8->SetHelp_4A21B0(0xa4f3, -1);
                exit_kind_7ec = 2;
            } else if (g_comm_handler_664520 && g_comm_handler_664520->IsLobbyLaunched_42DBB0() == 1) {
                field_ac8->SetTextId_4AF720(0, 0x269c);
                field_ac8->SetHelp_4A21B0(0xa4f6, -1);
                exit_kind_7ec = 3;
            } else {
                field_ac8->SetTextId_4AF720(0, 0x269a);
                field_ac8->SetHelp_4A21B0(0xa4f5, -1);
                exit_kind_7ec = 4;
            }
        } else if (g_game_6645c4->Get9D4_421780() == 1 && g_game_6645c4->IsZero928_421770() != 1) {
            if (end_mode_7e4 == 1) {
                field_ac8->SetTextId_4AF720(0, 0x2699);
                field_ac8->SetHelp_4A21B0(0xa4f3, -1);
                exit_kind_7ec = 2;
            } else {
                field_ac8->SetTextId_4AF720(0, 0x269b);
                field_ac8->SetHelp_4A21B0(0xa4f4, -1);
                exit_kind_7ec = 5;
            }
        } else if (g_game_6645c4->Get9D4_421780() == 1 && g_game_6645c4->Get9D8_421790() == 1) {
            field_ac8->SetTextId_4AF720(0, 0x269b);
            field_ac8->SetHelp_4A21B0(0xa4f4, -1);
            exit_kind_7ec = 5;
        } else if (end_mode_7e4 == 1) {
            field_ac8->SetTextId_4AF720(0, 0x2699);
            field_ac8->SetHelp_4A21B0(0xa4f3, -1);
            exit_kind_7ec = 2;
        } else {
            field_ac8->SetTextId_4AF720(0, 0x269a);
            field_ac8->SetHelp_4A21B0(0xa4f5, -1);
            exit_kind_7ec = 4;
        }
    }
    if (end_mode_7e4 && g_game_6645c4->Get9A9_4217B0()) {
        if (!Button_4A3D40(this, &panel_acc, 0x26da, 0, 0x1fe, 0x1ee, 0x89, 0x28, 0x1e, 0, 0)) {
            error_dc = 1;
            return;
        }
        panel_acc->SetInt_5AED50(4);
        panel_acc->SetBevelStyle_4AF350(0);
        panel_acc->SetShape_4AF4D0(0, shape_c78, 0);
        panel_acc->SetShape_4AF4D0(1, shape_c78, 1);
        panel_acc->SetHelp_4A21B0(0xa4f2, -1);
    }
    for (i = 0; i < 8; i++) {
        char* name;
        y = i * 0x34 + 0x59;
        if (i + 1 < ACH_CW()->count_48)
            name = ACH_CW()->players_4c[i + 1]->name_98;
        else
            name = 0;
        color = 0xffffff;
        shadow = 0;
        if (!M_4A4830(this, &names_bf0[i], name, 0x19, y - 0xb, 0x6e, 0x2d, 0x1d, 1, 0, 1)) {
            error_dc = 1;
            return;
        }
        names_bf0[i]->SetTextColors_4BBA80(color, shadow);
        names_bf0[i]->SetAlign_4BB9E0(0, 1);
        if (!Text_4A4570(this, &teams_c14[i], 0, 0x2dd, y, 0x1e, 0x14, 0x1d, 1, 1, 0)) {
            error_dc = 1;
            return;
        }
        color = 0xffffff;
        shadow = 0;
        teams_c14[i]->SetTextColors_4BBA80(color, shadow);
    }
    if (!Text_4A4570(this, &panel_c10, 0, 5, 0x55, 0x7d, 0x186, 0x1d, 0, 0, 0)) {
        error_dc = 1;
        return;
    }
    panel_c10->SetActive_14(1);
    panel_c10->SetHelp_4A21B0(0xa596, -1);
    if (!Text_4A4570(this, &panel_c5c, 0x26d1, 0x19, 0x37, 0x82, 0x37, 0x1d, 1, 0, 0)) {
        error_dc = 1;
        return;
    }
    panel_c5c->SetAlign_4BB9E0(3, 1);
    if (!Text_4A4570(this, &panel_c34, 0x26d9, 0x2d5, 0x38, 0x50, 0x19, 0x1d, 1, 0, 0)) {
        error_dc = 1;
        return;
    }
    panel_c34->SetAlign_4BB9E0(3, 1);
    for (i = 0; i < 8; i++) {
        if (!Text_4A4570(this, &col_labels_c38[i], 0, i * 0x5f + 0x8c, 0x3a, 0x64, 0x32, 0x1d, 0, 0, 1)) {
            error_dc = 1;
            return;
        }
        col_labels_c38[i]->SetText_104(i + 0x269e, 0, 0);
        col_labels_c38[i]->SetAlign_4BB9E0(3, 1);
    }
    for (i = 0; i < 8; i++) {
        if (i + 1 < ACH_CW()->count_48)
            GetColors_4D3B00(ACH_CW()->players_4c[i + 1]->color_158->index_4, &color, &shadow);
        else {
            color = 0xffffff;
            shadow = 0xffffff;
        }
        for (j = 0; j < 8; j++) {
            if (!Text_4A4570(this, &table_ad0[i][j], 0, j * 0x5e + 0x8c, i * 0x34 + 0x5a, 0x69, 0x19, 0x1d, 0, 0, 1)) {
                error_dc = 1;
                return;
            }
            table_ad0[i][j]->SetTextColors_4BBA80(color, shadow);
            table_ad0[i][j]->SetAlign_4BB9E0(3, 0);
            table_ad0[i][j]->M_4BBA40(0);
        }
    }
    for (i = 0; i < 8; i++) {
        if (!Text_4A4570(this, &col_headers_bd0[i], 0, i * 0x5e + 0x8c, 0x3a, 0x5f, 0x1a4, 0x1d, 0, 0, 0)) {
            error_dc = 1;
            return;
        }
        col_headers_bd0[i]->SetActive_14(1);
        col_headers_bd0[i]->SetHelp_4A21B0(-1, -1);
    }
    ((TPanel*)field_ac8)->M_4A1E50(1, 0);
    if (panel_acc)
        ((TPanel*)panel_acc)->M_4A1E50(1, 0);
    list[0] = field_ac8;
    n = 1;
    if (panel_acc) {
        list[1] = panel_acc;
        n = 2;
    }
    M_4A1FF0(list, n);
    SetCurrChild_4A1DD0(field_ac8);
    ShowPage_4D0D60(1);
}

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.

class Td4d0af0 {
public:
    void Other_4d0af0();
};
MATCH_FUNC(0x4D0AD0)
TRIBE_Screen_Achievements* TRIBE_Screen_Achievements::D_4D0AD0(int flags)
{
    ((Td4d0af0*)this)->Other_4d0af0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x4D0AF0 — achievements screen destructor: stop the end music, drop the
// yes/no dialog, delete the six shapes (+0xC64..+0xC78), release the child
// panels (0x4A2120), mark the screen dead and run the screen base dtor
// 0x4B9B50. Written as an address-suffixed dtor view (like 0x4D5920).
class B4D0AF0 {
public:
    virtual void vslot_00(int a1);
    ~B4D0AF0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
    char pad_7e4[PAD(0x824 - 0x7e4, 72)];
};
class C_scr_ach_4D0AF0 : public B4D0AF0 {
public:
    virtual void vslot_00(int a1);
    ~C_scr_ach_4D0AF0();
    void StopMusic_4D3A70();
    void* field_824;              // +0x824
    void* title_828;              // +0x828
    void* panel_82c;              // +0x82C
    char pad_830[0xab0 - 0x830];
    void* field_ab0[6];           // +0xAB0 page tabs
    void* field_ac8;              // +0xAC8
    void* panel_acc;              // +0xACC
    void* table_ad0[8][8];        // +0xAD0
    void* col_headers_bd0[8];           // +0xBD0
    void* names_bf0[8];           // +0xBF0
    void* panel_c10;              // +0xC10
    void* teams_c14[8];           // +0xC14
    void* panel_c34;              // +0xC34
    void* col_labels_c38[8];           // +0xC38
    void* text_c58;              // +0xC58
    void* panel_c5c;              // +0xC5C
    void* back_btn_c60;              // +0xC60
    TShape* marker_shape_c64;      // +0xC64
    TShape* color_shape_c68;      // +0xC68
    TShape* shape_c6c;      // +0xC6C
    TShape* tab_shape_c70;      // +0xC70
    TShape* team_shape_c74;      // +0xC74
    TShape* shape_c78;      // +0xC78
    char pad_c7c[PAD(0xc90 - 0xc7c, 32)];
    void* panel_c90;              // +0xC90
    void* panel_c94;              // +0xC94
};
MATCH_FUNC(0x4D0AF0)
C_scr_ach_4D0AF0::~C_scr_ach_4D0AF0()
{
    int i;
    int j;

    StopMusic_4D3A70();
    g_panel_system_66ea48.DestroyPanel_49F960("YesNoDialog");
    if (marker_shape_c64)
    {
        delete marker_shape_c64;
        marker_shape_c64 = 0;
    }
    if (color_shape_c68)
    {
        delete color_shape_c68;
        color_shape_c68 = 0;
    }
    if (shape_c6c)
    {
        delete shape_c6c;
        shape_c6c = 0;
    }
    if (tab_shape_c70)
    {
        delete tab_shape_c70;
        tab_shape_c70 = 0;
    }
    if (shape_c78)
    {
        delete shape_c78;
        shape_c78 = 0;
    }
    if (team_shape_c74)
    {
        delete team_shape_c74;
        team_shape_c74 = 0;
    }
    Destroy_4A2120(&panel_acc);
    Destroy_4A2120(&field_ac8);
    Destroy_4A2120(&field_824);
    Destroy_4A2120(&title_828);
    Destroy_4A2120(&panel_82c);
    Destroy_4A2120(&text_c58);
    if (panel_c90)
        Destroy_4A2120(&panel_c90);
    Destroy_4A2120(&panel_c94);
    Destroy_4A2120(&back_btn_c60);
    for (i = 0; i < 6; i++)
        Destroy_4A2120(&field_ab0[i]);
    for (i = 0; i < 8; i++)
    {
        Destroy_4A2120(&names_bf0[i]);
        Destroy_4A2120(&teams_c14[i]);
        for (j = 0; j < 8; j++)
            Destroy_4A2120(&table_ad0[i][j]);
    }
    for (i = 0; i < 8; i++)
        Destroy_4A2120(&col_headers_bd0[i]);
    Destroy_4A2120(&panel_c10);
    Destroy_4A2120(&panel_c5c);
    Destroy_4A2120(&panel_c34);
    for (i = 0; i < 8; i++)
        Destroy_4A2120(&col_labels_c38[i]);
    error_dc = -1;
}

// 0x4D0D60 — open achievements page `page` (1..6 tables, 7 = leave): show or
// hide the page frame, refresh team numbers/scores per player, fill the page's
// column table from each player's score object (+0x84) and mark the best value
// of every column (cells_830[player][column].hi).
typedef int (__cdecl *AchSprintf3)(char* dst, const char* fmt, char* a);
typedef int (__cdecl *AchSprintf4)(char* dst, const char* fmt, char* a, char* b);
typedef int (__cdecl *AchSprintfT2)(char* dst, const char* fmt, int a, int b);
typedef int (__cdecl *AchSprintfT3)(char* dst, const char* fmt, int a, int b, int c);
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);

struct AchBest { unsigned max; UPTRINT v[8]; };

#define ACH_WORLD() ((TRIBE_World*)g_game_6645c4->world_41C)
#define ACH_PLAYER(i) ((TRIBE_Player*)g_game_6645c4->world_41C->players_4c[i])
#define ACH_SCORE(pl) ((RGE_Victory_Conditions*)(pl)->score_84)

// Largest positive value wins column c.
#define ACH_MAX(c, val, i)                                               \
    if (best[c].max <= (val) && (val) > 0)                               \
    {                                                                    \
        best[c].max = (val);                                             \
        best[c].v[(i) - 1] = (val);                                      \
        win[c][(i) - 1] = (i) - 1;                                       \
        for (j = 1; j < n; j++)                                          \
        {                                                                \
            if ((i) != j && best[c].v[j - 1] < (val) && best[c].v[j - 1] > 0) \
            {                                                            \
                win[c][j - 1] = -1;                                      \
                best[c].v[j - 1] = 0;                                    \
            }                                                            \
        }                                                                \
    }

// Smallest positive value wins column c.
#define ACH_MIN(c, val, i)                                               \
    if (best[c].max == 0 || best[c].max >= (val))                        \
    {                                                                    \
        best[c].max = (val);                                             \
        best[c].v[(i) - 1] = (val);                                      \
        win[c][(i) - 1] = (i) - 1;                                       \
        for (j = 1; j < n; j++)                                          \
        {                                                                \
            if ((i) != j && best[c].v[j - 1] > (val) && best[c].v[j - 1] > 0) \
            {                                                            \
                win[c][j - 1] = -1;                                      \
                best[c].v[j - 1] = 0;                                    \
            }                                                            \
        }                                                                \
    }

#define ACH_TIME(t)                                                      \
    {                                                                    \
        int secs = (t) / 1000;                                           \
        int mins = 0;                                                    \
        if (secs > 59)                                                   \
        {                                                                \
            mins = secs / 60;                                            \
            secs -= mins * 60;                                            \
            if (mins > 59)                                               \
            {                                                            \
                int hrs = mins / 60;                                     \
                mins -= hrs * 60;                                         \
                if (hrs >= 10)                                           \
                {                                                        \
                    ((AchSprintfT3)sub_5FCE14)(timebuf, "%2ld:%02ld:%02ld", hrs, mins, secs); \
                    goto ACH_CAT(fmt_done, t);                           \
                }                                                        \
                if (hrs > 0)                                             \
                {                                                        \
                    ((AchSprintfT3)sub_5FCE14)(timebuf, "%1ld:%02ld:%02ld", hrs, mins, secs); \
                    goto ACH_CAT(fmt_done, t);                           \
                }                                                        \
            }                                                            \
        }                                                                \
        ((AchSprintfT2)sub_5FCE14)(timebuf, "%02ld:%02ld", mins, secs);  \
    }                                                                    \
    ACH_CAT(fmt_done, t):

#define ACH_CAT2(a, b) a##b
#define ACH_CAT(a, b) ACH_CAT2(a, b)

#define ACH_MARK()                                                       \
    for (c = 0; c < 8; c++)                                              \
        for (p = 0; p < 8; p++)                                          \
            if (win[c][p] >= 0)                                          \
                cells_830[win[c][p]][c].hi = 1;

#pragma intrinsic(memset)
MATCH_FUNC(0x4D0D60)
void TRIBE_Screen_Achievements::ShowPage_4D0D60(int page)
{
    char numbuf[64];
    AchBest best[8];
    int win[8][8];
    char pctbuf[64];
    char timebuf[128];
    char line[64];
    char teambuf[52];
    int i;
    int j;
    int c;
    int p;
    int n;
    UPTRINT v;
    TRIBE_Player* pl;
    unsigned t0;
    unsigned t1;
    unsigned t2;

    timebuf[0] = 0;
    numbuf[0] = 0;
    pctbuf[0] = 0;
    line[0] = 0;
    g_game_6645c4->Hook_421E60();
    n = g_game_6645c4->world_41C->player_count_48;
    page_7e8 = page;
    panel_c90->SetActive_14(0);
    title_828->SetActive_14(1);
    panel_c5c->SetActive_14(1);
    panel_c10->SetActive_14(1);
    panel_c94->SetActive_14(0);
    panel_82c->SetActive_14(1);
    for (i = 0; i < 8; i++)
    {
        rows_a30[i].score = 0;
        rows_a30[i].team = -1;
        rows_a30[i].leader = 0;
        field_a90[i] = 0;
        for (j = 0; j < 8; j++)
        {
            cells_830[i][j].hi = 0;
            cells_830[i][j].f4 = 0;
        }
    }
    memset(best, 0, sizeof(best));
    memset(win, -1, sizeof(win));
    for (i = 1; i < n; i++)
    {
        rows_a30[i - 1].score = ACH_WORLD()->Score_5CF6E0(i);
        p = ((TRIBE_World*)ACH_WORLD())->Get_5CF980(i);
        rows_a30[i - 1].team = p;
        if (p > 1)
        {
            teambuf[0] = 0;
            itoa_6087FE(p - 1, teambuf, 10);
            teams_c14[i - 1]->SetTextLines_FC(teambuf, 0);
        }
        else
            teams_c14[i - 1]->SetTextLines_FC("", 0);
        rows_a30[i - 1].leader = ACH_WORLD()->TeamLeader_5CF750(i);
    }
    switch (page)
    {
    case 1:
        columns_7f0 = 5;
        title_828->SetTextId_F8(0x26d2);
        for (i = 0; i < 8; i++)
        {
            col_headers_bd0[i]->SetHelp_4A21B0(-1, -1);
            if (i < 5)
                col_headers_bd0[i]->SetHelp_4A21B0(i + 0xa53c, -1);
        }
        for (i = 0; i < 8; i++)
            col_labels_c38[i]->SetText_104(i + 0x269e, 0, 0);
        for (i = 1; i < n; i++)
        {
            pl = ACH_PLAYER(i);
            v = ACH_SCORE(pl)->Sum_5D1ED0(0);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][0]->SetTextLines_FC(numbuf, 0);
            v = ACH_SCORE(pl)->Sum_5D1ED0(1);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][1]->SetTextLines_FC(numbuf, 0);
            v = ACH_SCORE(pl)->Sum_5D1ED0(3);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][2]->SetTextLines_FC(numbuf, 0);
            v = ACH_SCORE(pl)->Sum_5D1ED0(5);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][3]->SetTextLines_FC(numbuf, 0);
            v = ACH_SCORE(pl)->Get_4A2060();
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][4]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(4, v, i)
        }
        ACH_MARK()
        break;
    case 2:
        columns_7f0 = 6;
        title_828->SetTextId_F8(0x26d3);
        for (i = 0; i < 8; i++)
        {
            col_headers_bd0[i]->SetHelp_4A21B0(-1, -1);
            if (i < 6)
                col_headers_bd0[i]->SetHelp_4A21B0(i + 0xa546, -1);
        }
        for (i = 0; i < 8; i++)
            col_labels_c38[i]->SetText_104(i + 0x26a8, 0, 0);
        for (i = 1; i < n; i++)
        {
            pl = ACH_PLAYER(i);
            v = ACH_SCORE(pl)->Best_5D1F20(0);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][0]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(0, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x58);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][1]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(1, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(1);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][2]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(2, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x59);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][3]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(3, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0xa);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][4]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(4, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(3);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][5]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(5, v, i)
        }
        ACH_MARK()
        break;
    case 3:
        columns_7f0 = 6;
        title_828->SetTextId_F8(0x26d4);
        for (i = 0; i < 8; i++)
        {
            col_headers_bd0[i]->SetHelp_4A21B0(-1, -1);
            if (i < 6)
                col_headers_bd0[i]->SetHelp_4A21B0(i + 0xa550, -1);
            if (i == 6)
                col_headers_bd0[6]->SetHelp_4A21B0(0xa556, -1);
        }
        for (i = 0; i < 8; i++)
            col_labels_c38[i]->SetText_104(i + 0x26b2, 0, 0);
        for (i = 1; i < n; i++)
        {
            pl = ACH_PLAYER(i);
            v = ACH_SCORE(pl)->Best_5D1F20(0x54);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][0]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(0, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x55);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][1]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(1, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x56);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][2]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(2, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x57);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][3]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(3, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x1c);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][4]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(4, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x5b);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][5]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(5, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x20);
            itoa_6087FE(v, pctbuf, 10);
            ACH_MAX(6, v, i)
            line[0] = 0;
            ((AchSprintf4)sub_5FCE14)(line, "%s/%s", numbuf, pctbuf);
            table_ad0[i - 1][5]->SetTextLines_FC(line, 0);
        }
        ACH_MARK()
        break;
    case 4:
        columns_7f0 = 6;
        title_828->SetTextId_F8(0x26d5);
        for (i = 0; i < 8; i++)
        {
            col_headers_bd0[i]->SetHelp_4A21B0(-1, -1);
            if (i < 6)
                col_headers_bd0[i]->SetHelp_4A21B0(i + 0xa55a, -1);
        }
        for (i = 0; i < 8; i++)
            col_labels_c38[i]->SetText_104(i + 0x26bc, 0, 0);
        for (i = 1; i < n; i++)
        {
            t0 = 0;
            t1 = 0;
            t2 = 0;
            pl = ACH_PLAYER(i);
            if (pl->res_1674)
            {
                S539870Node* node = ((S539870*)pl->res_1674)->Find_539870(0);
                if (node)
                    t0 = node->time_08;
                node = ((S539870*)pl->res_1674)->Find_539870(1);
                if (node)
                    t1 = node->time_08;
                node = ((S539870*)pl->res_1674)->Find_539870(2);
                if (node)
                    t2 = node->time_08;
            }
            if (t0 > 0)
            {
                ACH_TIME(t0)
                table_ad0[i - 1][0]->SetTextLines_FC(timebuf, 0);
                ACH_MIN(0, t0, i)
            }
            else
                table_ad0[i - 1][0]->SetTextLines_FC(" ", 0);
            if (t1 > 0)
            {
                ACH_TIME(t1)
                table_ad0[i - 1][1]->SetTextLines_FC(timebuf, 0);
                ACH_MIN(1, t1, i)
            }
            else
                table_ad0[i - 1][1]->SetTextLines_FC(" ", 0);
            if (t2 > 0)
            {
                ACH_TIME(t2)
                table_ad0[i - 1][2]->SetTextLines_FC(timebuf, 0);
                ACH_MIN(2, t2, i)
            }
            else
                table_ad0[i - 1][2]->SetTextLines_FC(" ", 0);
            v = ACH_SCORE(pl)->Best_5D1F20(7);
            itoa_6087FE(v, numbuf, 10);
            ((AchSprintf3)sub_5FCE14)(pctbuf, "%s%%", numbuf);
            table_ad0[i - 1][3]->SetTextLines_FC(pctbuf, 0);
            if (ACH_SCORE(pl)->Last_5D1F00(8) > 0)
                cells_830[i - 1][3].hi = 1;
            ACH_MAX(3, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x11);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][4]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(4, v, i)
            {
                unsigned r = ((C_cluster_5942E0*)pl->obj_16c0)->Count_595A20();
                int pct;
                if (r > 0)
                    pct = (int)((REGFLOAT)v / (REGFLOAT)r * 100.0f);
                else
                    pct = 0;
                itoa_6087FE(pct, numbuf, 10);
            }
            ((AchSprintf3)sub_5FCE14)(pctbuf, "%s%%", numbuf);
            table_ad0[i - 1][5]->SetTextLines_FC(pctbuf, 0);
        }
        ACH_MARK()
        break;
    case 5:
        columns_7f0 = 6;
        title_828->SetTextId_F8(0x26d6);
        for (i = 0; i < 8; i++)
        {
            col_headers_bd0[i]->SetHelp_4A21B0(-1, -1);
            if (i < 6)
                col_headers_bd0[i]->SetHelp_4A21B0(i + 0xa564, -1);
        }
        for (i = 0; i < 8; i++)
            col_labels_c38[i]->SetText_104(i + 0x26c6, 0, 0);
        for (i = 1; i < n; i++)
        {
            pl = ACH_PLAYER(i);
            v = ACH_SCORE(pl)->Best_5D1F20(0x53);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][0]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(0, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x51);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][1]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(1, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0xd);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][2]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(2, v, i)
            v = ACH_SCORE(pl)->Best_5D1F20(0x1b);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][3]->SetTextLines_FC(numbuf, 0);
            if (best[3].max <= v && v > 0)
            {
                best[3].max = v;
                best[3].v[i - 1] = v;
                win[3][i - 1] = i - 1;
                for (j = 1; j < n; j++)
                {
                    if (best[3].v[j - 1] < v && best[3].v[j - 1] > 0 && i != j)
                    {
                        win[3][j - 1] = -1;
                        best[3].v[j - 1] = 0;
                    }
                }
            }
            v = ACH_SCORE(pl)->Best_5D1F20(5);
            itoa_6087FE(v, numbuf, 10);
            table_ad0[i - 1][4]->SetTextLines_FC(numbuf, 0);
            ACH_MAX(4, v, i)
            if (ACH_SCORE(pl)->Best_5D1F20(0x16) > 0)
                table_ad0[i - 1][5]->SetTextId_F8(0xfa3);
            else
                table_ad0[i - 1][5]->SetTextLines_FC("", 0);
        }
        ACH_MARK()
        break;
    case 6:
        columns_7f0 = 0;
        for (i = 0; i < 8; i++)
            col_headers_bd0[i]->SetHelp_4A21B0(-1, -1);
        panel_c90->SetActive_14(1);
        title_828->SetActive_14(0);
        panel_c10->SetActive_14(0);
        panel_c94->SetActive_14(1);
        break;
    case 7:
        if (end_mode_7e4)
        {
            StopMusic_4D3A70();
            g_game_6645c4->GameOver_5B5360();
            g_panel_system_66ea48.DestroyPanel_49F960("Achievements Screen");
            return;
        }
        if (g_game_6645c4->Get9A9_4217B0() == 1 && g_game_6645c4->last_41F660_B3C == 0)
            g_game_6645c4->Hook_41F730(0, 0);
        g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
        g_game_6645c4->M_421F20();
        g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("Achievements Screen");
        return;
    }
    panel_c34->SetActive_14(0);
    panel_c5c->SetActive_14(0);
    for (i = 0; i < 8; i++)
    {
        names_bf0[i]->SetActive_14(0);
        teams_c14[i]->SetActive_14(0);
        for (j = 0; j < 8; j++)
        {
            table_ad0[i][j]->SetActive_14(0);
            col_labels_c38[j]->SetActive_14(0);
        }
    }
    if (page != 6)
    {
        panel_c34->SetActive_14(1);
        panel_c5c->SetActive_14(1);
    }
    for (i = 1; i < n; i++)
    {
        if (page != 6)
        {
            teams_c14[i - 1]->SetActive_14(1);
            names_bf0[i - 1]->SetActive_14(1);
            for (j = 0; j < 8 && j < columns_7f0; j++)
            {
                table_ad0[i - 1][j]->SetActive_14(1);
                col_labels_c38[j]->SetActive_14(1);
            }
        }
    }
    this->SetRedraw_20(2);
}
#pragma function(memset)

// 0x4D2900 — draw: the base screen draw, then (under the area lock) the six
// page tabs (+0xC70, the current page's frame lit), each player's colour
// swatch (+0xC68) and team badge (+0xC74), and the best-value markers
// (+0xC64) next to the team leader / winner names and the winning cells.
struct TAchDrawColor { int f0; int index_4; };
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100
class TAchDrawTxt { public: char* GetCurLineValue_4BD490(); };
#define ACH_DPL(i) ((RGE_Player*)g_game_6645c4->world_41C->players_4c[i])
#define ACH_AREA() (((TPanel*)this)->render_area_20)
// The j == 6 marker indexes [j - 1]/[j]: VC6 folds j to 6 there, after
// strength reduction gave strlen's [5] its own pointer (two IVs, as orig).
MATCH_FUNC(0x4D2900)
void TRIBE_Screen_Achievements::Draw_4D2900()
{
    int x = 0;
    int y = 0;
    int i;
    int j;
    int n;
    int frame;
    int off;
    int len;
    int mark;
    int lead;
    RGE_Player* pl;

    Draw_4B9B90();
    this->BeginDraw_28(0);
    n = g_game_6645c4->world_41C->player_count_48;
    if (ACH_AREA()->Lock_45FD90("scr_ach::draw", 1))
    {
        if (tab_shape_c70)
        {
            for (i = 0; i < 6; i++)
            {
                switch (i)
                {
                case 0: x = 0x52; y = 0x206; break;
                case 1: x = 0xbe; y = 0x209; break;
                case 2: x = 0x12a; y = 0x209; break;
                case 3: x = 0x196; y = 0x209; break;
                case 4: x = 0x203; y = 0x208; break;
                case 5: x = 0x26e; y = 0x207; break;
                }
                frame = i;
                switch (i)
                {
                case 0: if (page_7e8 != 1) frame = 1; break;
                case 1: frame = (page_7e8 != 2) + 2; break;
                case 2: frame = (page_7e8 != 3) + 4; break;
                case 3: frame = (page_7e8 != 4) + 6; break;
                case 4: frame = (page_7e8 != 5) + 8; break;
                case 5: frame = (page_7e8 != 6) + 10; break;
                }
                tab_shape_c70->Draw_51EFF0(ACH_AREA(), x, y, frame, 0);
            }
        }
        if (color_shape_c68 && page_7e8 != 6)
        {
            for (i = 1; i < n; i++)
            {
                y = (i - 1) * 0x34 + 0x52;
                pl = ACH_DPL(i);
                if (pl && pl->color_table_158)
                {
                    color_shape_c68->Draw_51EFF0(ACH_AREA(), 0, y - 8, pl->color_table_158->type_04, 0);
                    int team = ((TRIBE_World*)g_game_6645c4->world_41C)->Get_5CF980(i);
                    if (team > 1 && team <= 5)
                        team_shape_c74->Draw_51EFF0(ACH_AREA(), 0x2da, y, team - 2, 0);
                    else
                        team_shape_c74->Draw_51EFF0(ACH_AREA(), 0x2da, y, 4, 0);
                }
            }
        }
        if (marker_shape_c64 && n > 1)
        {
            for (i = 1; i < n; i++)
            {
                pl = ACH_DPL(i);
                mark = 0;
                lead = 0;
                if (pl && page_7e8 != 6)
                {
                    if (end_mode_7e4 && pl->b_a2 == 1)
                        mark = 1;
                    if (rows_a30[i - 1].leader == 1)
                        lead = 1;
                    if (mark == 1)
                    {
                        if (lead == mark)
                        {
                            marker_shape_c64->Draw_51EFF0(ACH_AREA(), 8, names_bf0[i - 1]->GetY_49F620(), 5, 0);
                            marker_shape_c64->Draw_51EFF0(ACH_AREA(), 8, names_bf0[i - 1]->GetY_49F620() + 0x11, 4, 0);
                        }
                        else
                            marker_shape_c64->Draw_51EFF0(ACH_AREA(), 8, names_bf0[i - 1]->GetY_49F620(), 5, 0);
                    }
                    else if (lead == 1)
                        marker_shape_c64->Draw_51EFF0(ACH_AREA(), 8, names_bf0[i - 1]->GetY_49F620(), 4, 0);
                }
                for (j = 0; j < 8; j++)
                {
                    if (cells_830[i - 1][j].hi == 1)
                    {
                        if (page_7e8 == 3 && j == 6)
                        {
                            off = 0;
                            len = (int)strlen(((TAchDrawTxt*)table_ad0[i - 1][5])->GetCurLineValue_4BD490()) / 2;
                            if (len > 0)
                                off = cell_char_w_81c * len + 0x34;
                            marker_shape_c64->Draw_51EFF0(ACH_AREA(), table_ad0[i - 1][j - 1]->GetX_47DA00() + off + 0xf,
                                                   table_ad0[i - 1][j]->GetY_49F620(), 6, 0);
                        }
                        else
                        {
                            off = 0;
                            len = (cell_chars_820 - (int)strlen(((TAchDrawTxt*)table_ad0[i - 1][j])->GetCurLineValue_4BD490())) / 2;
                            if (len > 0)
                                off = cell_char_w_81c * len;
                            marker_shape_c64->Draw_51EFF0(ACH_AREA(), table_ad0[i - 1][j]->GetX_47DA00() + off - 0xf,
                                                   table_ad0[i - 1][j]->GetY_49F620(), 6, 0);
                        }
                    }
                }
            }
        }
        ACH_AREA()->Unlock_45FE10("scr_ach::draw");
    }
    this->EndDraw_2C();
}

#include "sim/C_cluster_520720.hpp"   // the +0xC7C sound

// 0x4D2DB0 — slot +0x48 input dispatcher: on a click, find the page tab under
// the pointer, open that page (0x4D0D60) and play the click sound.
// Plain else-if arms, each with its own sound block: VC6 rebuilds the
// original's push N / shared-call cross-jumps and the late `push ebp`.
MATCH_FUNC(0x4D2DB0)
int TRIBE_Screen_Achievements::MouseDown_4D2DB0(char a1, int a2, int a3, int a4, int a5)
{
    if (a1 == 1)
    {
        int i;
        for (i = 0; i < 8; i++)
        {
            if (col_headers_bd0[i]->Contains_CC(a2, a3))
                break;
        }
        if (tabs_ab0[0]->Contains_CC(a2, a3))
        {
            ShowPage_4D0D60(1);
        if (sound_C7C)
        {
            if (sound_C7C->IsPlaying_520C40())
                sound_C7C->Stop_520BA0();
            sound_C7C->Play_520A80(1);
        }
        }
        else if (tabs_ab0[1]->Contains_CC(a2, a3))
        {
            ShowPage_4D0D60(2);
        if (sound_C7C)
        {
            if (sound_C7C->IsPlaying_520C40())
                sound_C7C->Stop_520BA0();
            sound_C7C->Play_520A80(1);
        }
        }
        else if (tabs_ab0[2]->Contains_CC(a2, a3))
        {
            ShowPage_4D0D60(3);
        if (sound_C7C)
        {
            if (sound_C7C->IsPlaying_520C40())
                sound_C7C->Stop_520BA0();
            sound_C7C->Play_520A80(1);
        }
        }
        else if (tabs_ab0[3]->Contains_CC(a2, a3))
        {
            ShowPage_4D0D60(4);
        if (sound_C7C)
        {
            if (sound_C7C->IsPlaying_520C40())
                sound_C7C->Stop_520BA0();
            sound_C7C->Play_520A80(1);
        }
        }
        else if (tabs_ab0[4]->Contains_CC(a2, a3))
        {
            ShowPage_4D0D60(5);
        if (sound_C7C)
        {
            if (sound_C7C->IsPlaying_520C40())
                sound_C7C->Stop_520BA0();
            sound_C7C->Play_520A80(1);
        }
        }
        else if (tabs_ab0[5]->Contains_CC(a2, a3))
        {
            ShowPage_4D0D60(6);
        if (sound_C7C)
        {
            if (sound_C7C->IsPlaying_520C40())
                sound_C7C->Stop_520BA0();
            sound_C7C->Play_520A80(1);
        }
        }
    }
    return M_4A3370(a1, a2, a3, a4, a5);
}

MATCH_FUNC(0x4D2EF0)
int TRIBE_Screen_Achievements::Notify_4D2EF0(void* who, int code, int a3, int a4)
{
    if (code == 1)
    {
        if (who == back_btn_c60)
        {
            StopMusic_4D3A70();
            g_game_6645c4->M_41F5F0();
            return 1;
        }
        if (who == tabs_ab0[6])
        {
            switch (exit_kind_7ec)
            {
            case 1:
                if (g_game_6645c4->Get9A9_4217B0() == 1 && g_game_6645c4->last_41F660_B3C == 0)
                    g_game_6645c4->Hook_41F730(0, 0);
            case 2:
                g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
                g_game_6645c4->M_421F20();
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
                break;
            case 3:
                StopMusic_4D3A70();
                g_game_6645c4->M_41F5F0();
                break;
            case 4:
            case 5:
                StopMusic_4D3A70();
                g_game_6645c4->GameOver_5B5360();
                break;
            }
            g_panel_system_66ea48.DestroyPanel_49F960("Achievements Screen");
            return 1;
        }
        if (who == panel_acc)
        {
            TRIBE_Screen_Game* game = (TRIBE_Screen_Game*)g_panel_system_66ea48.FindPanel_49F630("Game Screen");
            if (game && game->HelpActive_4E85F0())
            {
                g_game_6645c4->SetGameMode_00C(5);
                g_comm_handler_664520->PostNotify_428460(0x17cb);
                return 1;
            }
            g_game_6645c4->Restart_5B55A0();
            return 1;
        }
    }
    return M_4A6360(who, code, a3, a4);
}

MATCH_FUNC(0x4D3070)
int TRIBE_Screen_Achievements::Idle_4D3070()
{
    if (!g_game_6645c4->active_200)
        g_game_6645c4->Hook_421EC0();
    if (!music_started_c98 && have_focus_78 && end_mode_7e4)
        PlayMusic_4D3970();
    return TPanel::Idle_4A1160();
}

// The screen's own virtual slot +0x20 (redraw), reached through a view.
#include "ui/C_scr_ach.hpp"   // folded: T4D30E0Vt

// 0x4D30C0 — forward four args to the shared screen input dispatcher 0x4A0CD0
// on the same `this` (ecx passes through; the callee pops the 0x10 args).
MATCH_FUNC(0x4D30C0)
int TRIBE_Screen_Achievements::M_4D30C0(PTRINT a1, int a2, int a3, int a4)
{
    return TPanel::HandleMessage_4A0CD0(a1, a2, a3, a4);
}

// 0x4D30E0 — reset the seven page tab labels to white, highlight the chosen
// page's tab (1..7) and redraw.
MATCH_FUNC(0x4D30E0)
void TRIBE_Screen_Achievements::SelectPage_4D30E0(int page)
{
    tabs_ab0[0]->SetTextColors_4BBA80(0xffffff, 0);
    tabs_ab0[1]->SetTextColors_4BBA80(0xffffff, 0);
    tabs_ab0[2]->SetTextColors_4BBA80(0xffffff, 0);
    tabs_ab0[3]->SetTextColors_4BBA80(0xffffff, 0);
    tabs_ab0[4]->SetTextColors_4BBA80(0xffffff, 0);
    tabs_ab0[5]->SetTextColors_4BBA80(0xffffff, 0);
#ifndef MATCHED_NATIVE
    // the last one is the return button, where the colours land in unused notify ids
    tabs_ab0[6]->SetTextColors_4BBA80(0xffffff, 0);
#endif
    switch (page)
    {
    case 1:
        tabs_ab0[0]->SetTextColors_4BBA80(0x94edfc, 0);
        break;
    case 2:
        tabs_ab0[1]->SetTextColors_4BBA80(0x94edfc, 0);
        break;
    case 3:
        tabs_ab0[2]->SetTextColors_4BBA80(0x94edfc, 0);
        break;
    case 4:
        tabs_ab0[3]->SetTextColors_4BBA80(0x94edfc, 0);
        break;
    case 5:
        tabs_ab0[4]->SetTextColors_4BBA80(0x94edfc, 0);
        break;
    case 6:
        tabs_ab0[5]->SetTextColors_4BBA80(0x94edfc, 0);
        break;
    case 7:
#ifndef MATCHED_NATIVE
        tabs_ab0[6]->SetTextColors_4BBA80(0x94edfc, 0);
#endif
        break;
    }
    this->SetRedraw_20(1);
}

// 0x4D3270 — mouse move (slot +0xC0?): hovering a page tab lights it and
// shows its help line in the status text (+0xC58); leaving the tabs clears
// it. Column headers, the timeline/graph toggles and the OK/restart buttons
// show their help string; 0x4A6570 does the base handling.
class TAchHelp { public: int HelpId_4A21A0(); };
#define ACH_HELP(p) (((TAchHelp*)(p))->HelpId_4A21A0())
#define ACH_STATUS() ((TTextPanel*)text_c58)
MATCH_FUNC(0x4D3270)
int TRIBE_Screen_Achievements::Mouse_4D3270(int x, int y, int a3, int a4)
{
    char buf[512];
    char t1[256];
    char t2[256];
    int i;

    if (tabs_ab0[0]->Contains_CC(x, y))
    {
        if (hover_tab_7f8 != tabs_ab0[0])
        {
            SelectPage_4D30E0(1);
            ACH_STATUS()->SetText_104(ACH_HELP(tabs_ab0[0]), 0, 0);
            tab_hover_7f4 = 1;
            hover_tab_7f8 = tabs_ab0[0];
        }
    }
    else if (tabs_ab0[1]->Contains_CC(x, y))
    {
        if (hover_tab_7f8 != tabs_ab0[1])
        {
            SelectPage_4D30E0(2);
            ACH_STATUS()->SetText_104(ACH_HELP(tabs_ab0[1]), 0, 0);
            hover_tab_7f8 = tabs_ab0[1];
            tab_hover_7f4 = 1;
        }
    }
    else if (tabs_ab0[2]->Contains_CC(x, y))
    {
        if (hover_tab_7f8 != tabs_ab0[2])
        {
            SelectPage_4D30E0(3);
            ACH_STATUS()->SetText_104(ACH_HELP(tabs_ab0[2]), 0, 0);
            tab_hover_7f4 = 1;
            hover_tab_7f8 = tabs_ab0[2];
        }
    }
    else if (tabs_ab0[3]->Contains_CC(x, y))
    {
        if (hover_tab_7f8 != tabs_ab0[3])
        {
            SelectPage_4D30E0(4);
            ACH_STATUS()->SetText_104(ACH_HELP(tabs_ab0[3]), 0, 0);
            hover_tab_7f8 = tabs_ab0[3];
            tab_hover_7f4 = 1;
        }
    }
    else if (tabs_ab0[4]->Contains_CC(x, y))
    {
        if (hover_tab_7f8 != tabs_ab0[4])
        {
            SelectPage_4D30E0(5);
            ACH_STATUS()->SetText_104(ACH_HELP(tabs_ab0[4]), 0, 0);
            tab_hover_7f4 = 1;
            hover_tab_7f8 = tabs_ab0[4];
        }
    }
    else if (tabs_ab0[5]->Contains_CC(x, y))
    {
        if (hover_tab_7f8 != tabs_ab0[5])
        {
            SelectPage_4D30E0(6);
            ACH_STATUS()->SetText_104(ACH_HELP(tabs_ab0[5]), 0, 0);
            hover_tab_7f8 = tabs_ab0[5];
            tab_hover_7f4 = 1;
        }
    }
    else
    {
        if (tab_hover_7f4 == 1)
        {
            SelectPage_4D30E0(0);
            ACH_STATUS()->SetMarkupText_108(" ", 0, 0);
            hover_tab_7f8 = 0;
            tab_hover_7f4 = 1;
        }
        ACH_STATUS()->SetMarkupText_108(" ", 0, 0);
        for (i = 0; i < 8; i++)
        {
            if (col_headers_bd0[i]->Contains_CC(x, y))
            {
                buf[0] = 0;
                switch (page_7e8)
                {
                case 1:
                    if (i < 5)
                        g_game_6645c4->GetString_41C920(ACH_HELP(col_headers_bd0[i]), buf, 0xff);
                    break;
                case 2:
                    if (i < 6)
                        g_game_6645c4->GetString_41C920(ACH_HELP(col_headers_bd0[i]), buf, 0xff);
                    break;
                case 3:
                    if (i < 6)
                    {
                        g_game_6645c4->GetString_41C920(ACH_HELP(col_headers_bd0[i]), buf, 0xff);
                        if (i == 5)
                        {
                            t1[0] = 0;
                            t2[0] = 0;
                            g_game_6645c4->GetString_41C920(ACH_HELP(col_headers_bd0[5]), t1, 0xff);
                            g_game_6645c4->GetString_41C920(ACH_HELP(col_headers_bd0[6]), t2, 0xff);
                            sub_5FCE14(buf, "%s / %s", t1, t2);
                        }
                    }
                    break;
                case 4:
                    if (i < 6)
                        g_game_6645c4->GetString_41C920(ACH_HELP(col_headers_bd0[i]), buf, 0xff);
                    break;
                case 5:
                    if (i < 6)
                        g_game_6645c4->GetString_41C920(ACH_HELP(col_headers_bd0[i]), buf, 0xff);
                    break;
                }
                ACH_STATUS()->SetMarkupText_108(buf, 0, 0);
                break;
            }
        }
        if (panel_c10->Contains_CC(x, y))
        {
            buf[0] = 0;
            g_game_6645c4->GetString_41C920(ACH_HELP(panel_c10), buf, 0xff);
            ACH_STATUS()->SetMarkupText_108(buf, 0, 0);
        }
        else if (panel_c94->Contains_CC(x, y))
        {
            buf[0] = 0;
            g_game_6645c4->GetString_41C920(ACH_HELP(panel_c94), buf, 0xff);
            ACH_STATUS()->SetMarkupText_108(buf, 0, 0);
        }
        else if (tabs_ab0[6]->Contains_CC(x, y))
        {
            buf[0] = 0;
            g_game_6645c4->GetString_41C920(ACH_HELP(tabs_ab0[6]), buf, 0xff);
            ACH_STATUS()->SetMarkupText_108(buf, 0, 0);
        }
        else if (panel_acc && ((TPanel*)panel_acc)->Contains_CC(x, y))
        {
            buf[0] = 0;
            g_game_6645c4->GetString_41C920(ACH_HELP(panel_acc), buf, 0xff);
            ACH_STATUS()->SetMarkupText_108(buf, 0, 0);
        }
    }
    return M_4A6570(x, y, a3, a4);
}

class T4D3870Keys {
public:
    int Find_472FB0(int row, int value, unsigned char f8, unsigned char f9,
                    unsigned char fa);
};

MATCH_FUNC(0x4D3870)
int TRIBE_Screen_Achievements::Key_4D3870(int key, int a2, int alt, int ctrl, int shift)
{
    if (((T4D3870Keys*)g_game_6645c4->Get_5BC9B0())->Find_472FB0(1, key, ctrl, alt, shift) != 0x2c)
    {
        if (key == 0x1b)
        {
            if (!end_mode_7e4)
            {
                if (g_game_6645c4->Get9A9_4217B0() == 1 && g_game_6645c4->last_41F660_B3C == 0)
                    g_game_6645c4->Hook_41F730(0, 0);
                g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
                g_game_6645c4->M_421F20();
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            }
            else
            {
                StopMusic_4D3A70();
                g_game_6645c4->GameOver_5B5360();
            }
        }
        else
            return 0;
    }
    else
    {
        if (end_mode_7e4)
        {
            StopMusic_4D3A70();
            g_game_6645c4->GameOver_5B5360();
        }
        else
        {
            if (g_game_6645c4->Get9A9_4217B0() == 1 && g_game_6645c4->last_41F660_B3C == 0)
                g_game_6645c4->Hook_41F730(0, 0);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
            g_game_6645c4->M_421F20();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
        }
    }
    g_panel_system_66ea48.DestroyPanel_49F960("Achievements Screen");
    return 1;
}

// 0x4D3970 — start the end-of-game music once: the victory stream (won2 for
// game-over kinds 0x64/0x65, else won1) or the defeat stream, each loaded on
// first use into the app's +0x10/+0x14.
MATCH_FUNC(0x4D3970)
void TRIBE_Screen_Achievements::PlayMusic_4D3970()
{
    if (music_started_c98 == 0)
    {
        sound_mgr_c84 = g_game_6645c4->soundManager_90;
        if (sound_mgr_c84)
        {
            if (g_game_6645c4->CurrentPlayer_41F840()->field_a2 == 1)
            {
                if (g_game_6645c4->victoryMusic_10 == -1)
                {
                    char k = g_game_6645c4->world_41C->game_over_2a;
                    if (k == 0x64 || k == 0x65)
                        g_game_6645c4->victoryMusic_10 = sound_mgr_c84->LoadEx_521090((PTRINT)"stream\\won2.mp3", 0, 0, 6);
                    else
                        g_game_6645c4->victoryMusic_10 = sound_mgr_c84->LoadEx_521090((PTRINT)"stream\\won1.mp3", 0, 0, 6);
                }
                sound_mgr_c84->Play_5215F0(g_game_6645c4->victoryMusic_10);
            }
            else
            {
                if (g_game_6645c4->defeatMusic_14 == -1)
                    g_game_6645c4->defeatMusic_14 = sound_mgr_c84->LoadEx_521090((PTRINT)"stream\\lost.mp3", 0, 0, 6);
                sound_mgr_c84->Play_5215F0(g_game_6645c4->defeatMusic_14);
            }
        }
        music_started_c98 = 1;
    }
}

MATCH_FUNC(0x4D3A70)
void TRIBE_Screen_Achievements::StopMusic_4D3A70()
{
    sound_mgr_c84 = g_game_6645c4->soundManager_90;
    if (sound_mgr_c84)
    {
        sound_mgr_c84->Stop_521720(g_game_6645c4->victoryMusic_10);
        sound_mgr_c84->Release_521470(g_game_6645c4->victoryMusic_10);
        g_game_6645c4->victoryMusic_10 = -1;
        sound_mgr_c84->Stop_521720(g_game_6645c4->defeatMusic_14);
        sound_mgr_c84->Release_521470(g_game_6645c4->defeatMusic_14);
        g_game_6645c4->defeatMusic_14 = -1;
    }
    music_started_c98 = 0;
}

// 0x4D3B00 — the colour pair of achievement row `index` (0..7; white
// otherwise).
MATCH_FUNC(0x4D3B00)
void TRIBE_Screen_Achievements::GetColors_4D3B00(int index, int* color, int* shadow)
{
    switch (index)
    {
    case 0:
        *color = 0x6b2d0c;
        *shadow = 0x6b2d0c;
        return;
    case 1:
        *color = 0x6096b;
        *shadow = 0x6096b;
        return;
    case 2:
        *color = 0x93406;
        *shadow = 0x93406;
        return;
    case 3:
        *color = 0x313b;
        *shadow = 0x313b;
        return;
    case 4:
        *color = 0x35330b;
        *shadow = 0x35330b;
        return;
    case 5:
        *color = 0x30112a;
        *shadow = 0x30112a;
        return;
    case 6:
        *color = 0x10204;
        *shadow = 0x10204;
        return;
    case 7:
        *color = 0x71828;
        *shadow = 0x71828;
        return;
    }
    *color = 0xffffff;
    *shadow = 0xffffff;
}

MATCH_FUNC(0x4D3C10)
void TRIBE_Screen_Achievements::M_4D3C10()
{
    if (sound_C7C != 0)
        sound_C7C = 0;
    TPanel::M_4A2280();
}

MATCH_FUNC(0x4D3C30)
int TRIBE_Screen_Achievements::M_4D3C30()
{
    if (sound_id_c80 != -1)
        sound_C7C = (C_cluster_520720*)g_game_6645c4->Sound_41F6E0(sound_id_c80);
    return TPanel::AllOk_4A22A0();
}

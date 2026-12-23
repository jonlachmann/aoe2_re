#include "vtable.h"
#include "ptrint.h"
#include "C_vt61FD48.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt62C1E0.hpp"          // g_game_6645c4
#include "engine-late/C_vt62D238.hpp"  // the world
#include "game/C_cluster_422A40.hpp"

extern "C" void __cdecl sub_619860(int a1);
#include "globals.hpp"

// 0x44D7E0 — constructor ("Send Message Dialog", parent screen): the two
// row shapes, a 595x548 (595x629 with more than four players, centred) frame,
// the title, the four recipient radio buttons (+0x884), one name/civ row per
// player with mute/ignore check boxes for the humans, the chat history
// (+0x8AC), the edit line (+0x8A4), the taunt list (+0x8C0, filled from the
// "*.mp3" files of the taunt directory) and the send/cancel buttons.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include "ui/C_pnl_lst.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_vt622368.hpp"
#include "ui/T51E7F0Entry.hpp"
#include <io.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
extern int g_66bda4;
extern int g_send_msg_ime_66bda8;
class B44D7E0_4B0F30 {
public:
    B44D7E0_4B0F30(char* name);   // 0x4B0F30
    ~B44D7E0_4B0F30();            // 0x4B11A0
    PTRINT field_00;              // +0x00 vtable word
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
};
class C_vt61FD48_44D7E0 : public B44D7E0_4B0F30 {
public:
    void* title_800;              // +0x800
    void* col_804[8];             // +0x804 player names
    void* col_824[8];             // +0x824 civ names
    TButtonPanel* checkA_844[8];     // +0x844
    TButtonPanel* checkB_864[8];     // +0x864
    TButtonPanel* to_884[4];         // +0x884 recipient radio buttons
    void* field_894;              // +0x894
    TButtonPanel* toggle_898;        // +0x898
    int no_icons_89c;                // +0x89C
    int field_8a0;
    TPanel* edit_8a4;         // +0x8A4
    void* label_8a8;              // +0x8A8
    TListPanel* chat_8ac;          // +0x8AC
    TButtonPanel* send_8b0;          // +0x8B0
    TButtonPanel* cancel_8b4;        // +0x8B4
    void* busy_8b8;              // +0x8B8
    void* label_8bc;              // +0x8BC
    TListPanel* taunts_8c0;        // +0x8C0
    void* field_8c4;              // +0x8C4
    TShape* shape_8c8;      // +0x8C8
    TShape* shape_8cc;      // +0x8CC
    int players_8d0[8];           // +0x8D0
    int row_y_8f0;                // +0x8F0
    int chat_top_8f4;                // +0x8F4
    int chat_h_8f8;                // +0x8F8
    C_vt61FD48_44D7E0(TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    void M_4A0890(int x, int y, int w, int h);
    int Label_4A4570(void* parent, void** out, PTRINT text, int x, int y, int w, int h, int a8,
                     int a9, int a10, int a11);
    int Add_4A3D40(void* parent, TButtonPanel** out, int text, int text2, PTRINT x, int y, int w,
                   int h, int a9, int a10, int id);
    int Text_4A4830(void* parent, void** out, char* text, int x, int y, int w, int h, int a8,
                    int a9, int a10, int a11);
    int Check_4A4010(void* parent, TButtonPanel** out, int x, int y, int w, int h, int a7, int a8);
    int Edit_4A4CE0(void* parent, TPanel** out, char* font, int len, int a5, int x, int y,
                    int w, int h, int a10, int a11, int a12, int a13);
    void List_4A5230(void* parent, TListPanel** out, int x, int y, int w, int h, int a7);
    int Scroll_4A55F0(void** out, TListPanel* list, int w);
    char* GetString_4A2140(PTRINT id, char* buf, int len);
    void SetCurrChild_4A1DD0(TPanel* child);
    void SetInt_4A38F0(int v);
    void Toggle_44EA30();
};
MATCH_FUNC(0x44D7E0)
C_vt61FD48_44D7E0::C_vt61FD48_44D7E0(TPanel* parent)
    : B44D7E0_4B0F30("Send Message Dialog")
{
    char name[256];
    char civ[100];
    struct _finddata_t fd;
    char line[260];
    int i;
    SET_VTABLE(this, 61FD48);
    title_800 = 0;
    for (i = 0; i < 8; i++) {
        col_804[i] = 0;
        col_824[i] = 0;
        checkA_844[i] = 0;
        players_8d0[i] = 0;
        checkB_864[i] = 0;
    }
    for (i = 0; i < 3; i++)
        to_884[i] = 0;
    toggle_898 = 0;
    edit_8a4 = 0;
    label_8a8 = 0;
    send_8b0 = 0;
    cancel_8b4 = 0;
    busy_8b8 = 0;
    shape_8c8 = 0;
    label_8bc = 0;
    taunts_8c0 = 0;
    field_8c4 = 0;
    no_icons_89c = g_66bda4 & 0xff;
    shape_8cc = 0;
    RGE_Game_World* w = g_game_6645c4->world_41C;
    shape_8c8 = new TShape("dlg_plbn.shp", 0xc63a);
    if (!shape_8c8)
        return;
    shape_8cc = new TShape("btn_mute.slp", 0xc667);
    if (shape_8cc && !shape_8cc->valid_14) {
        delete shape_8cc;
        shape_8cc = 0;
    }
    int count = 1;
    for (i = 0; i < 9; i++) {
        if (g_game_6645c4->Get_422210(i) > 0)
            count++;
    }
    int y;
    if (count <= 5) {
        if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, 0x253, 0x224, "dlg_cha1", 0xc361, 1))
            return;
        y = 0x14;
    } else {
        if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, 0x253, 0x275, "dlg_cha2", 0xc363, 1))
            return;
        M_4A0890(parent->GetWidth_5C07A0() / 2 - 0x122, parent->GetHeight_5C05A0() / 2 - 0x12c, 0x253, 0x275);
        y = 10;
    }
    if (!Label_4A4570(this, &title_800, 0x2668, 0x1c, y, width_14 - 0x6e, 0x28, 1, 1, 1, 0))
        return;
    if (count <= 5)
        y += 0x3c;
    else
        y += 0x32;
    if (!Add_4A3D40(this, &to_884[0], 0x2669, 0, 0x24, y, 0x78, 0x1e, 10, 0, 0))
        return;
    if (!Add_4A3D40(this, &to_884[1], 0x266a, 0, 0xa4, y, 0x78, 0x1e, 10, 0, 0))
        return;
    if (!Add_4A3D40(this, &to_884[2], 0x266b, 0, 0x125, y, 0x78, 0x1e, 10, 0, 0))
        return;
    if (!Add_4A3D40(this, &to_884[3], 0x26de, 0, 0x1a5, y, 0x78, 0x1e, 10, 0, 0))
        return;
    for (i = 0; i < 4; i++)
        to_884[i]->SetRadioGroup_4AF400(to_884, 4);
    to_884[3]->SetState_F4(1);
    to_884[0]->SetHelp_4A21B0(0x7851, -1);
    to_884[1]->SetHelp_4A21B0(0x7852, -1);
    to_884[2]->SetHelp_4A21B0(0x7853, -1);
    to_884[3]->SetHelp_4A21B0(0x7854, -1);
    y += 0x28;
    row_y_8f0 = y;
    int row = 0;
    for (i = 0; i < count; i++) {
        int p = g_game_6645c4->Get_422210(i);
        if (p <= 0)
            continue;
        players_8d0[row] = i;
        int color;
        if (w->players_4c[p]->b_a2 == 2)
            goto eight;
        if (!g_game_6645c4->Get9AA_4217C0() || g_comm_handler_664520->PlayerState_42D580(i) == 2
            || g_comm_handler_664520->PlayerState_42D580(i) == 4)
            color = 0xb;
        else
        eight:
            color = 8;
        if (g_comm_handler_664520->PlayerState_42D580(i) == 2) {
            if (!Text_4A4830(this, &col_804[row], g_comm_handler_664520->PlayerName_42DB70(i), 0x4e, y, 0xbe,
                             0x1e, color, 0, 1, 0))
                return;
        } else {
            if (!Text_4A4830(this, &col_804[row], w->players_4c[p]->str_98, 0x4e,
                             y, 0xbe, 0x1e, color, 0, 1, 0))
                return;
        }
        g_game_6645c4->GetMessageText_028(0x69, w->players_4c[p]->civ_155, 0, (PTRINT)civ, 100);
        if (!Text_4A4830(this, &col_824[row], civ, 0x120, y, 0x78, 0x1e, 0xb, 0, 1, 0))
            return;
        if (i != g_comm_handler_664520->GetMe_42D470()
            && (g_comm_handler_664520->PlayerState_42D580(i) == 2 || g_comm_handler_664520->PlayerState_42D580(i) == 4)) {
            if (!Check_4A4010(this, &checkA_844[row], 0x26, y, 0x1e, 0x1e, 0, 0))
                return;
            checkA_844[row]->SetHelp_4A21B0(0x7855, -1);
            if (!Check_4A4010(this, &checkB_864[row], 0x1fc, y, 0x1e, 0x1e, 0, 0))
                return;
            checkB_864[row]->SetShape_4AF4D0(0, shape_8cc, 0);
            checkB_864[row]->SetShape_4AF4D0(1, shape_8cc, 2);
            checkB_864[row]->SetInt_5AED50(2);
            if (g_chat_log_664524->GetHidden_422DB0(i))
                checkB_864[row]->SetState_F4(1);
            else
                checkB_864[row]->SetState_F4(0);
            if (g_chat_log_664524->GetChatTo_422D70(i))
                checkA_844[row]->SetState_F4(1);
            else
                checkA_844[row]->SetState_F4(0);
        }
        row++;
        y += 0x1e;
    }
    y += 5;
    int n = count - 1;
    int rows;
    if (n <= 4)
        rows = 4 - n;
    else
        rows = 8 - n;
    chat_top_8f4 = y;
    if (count <= 5)
        chat_h_8f8 = rows * 30 + 0x60;
    else
        chat_h_8f8 = rows * 30 + 0x50;
    if (!Text_4A4830(this, (void**)&chat_8ac, g_str_empty_662BE0, 0x26, y, 0x1f4, chat_h_8f8, 10, 0, 0, 0))
        return;
    if (!Scroll_4A55F0(&field_894, chat_8ac, 0x14))
        return;
    y += chat_h_8f8 + 4;
    chat_8ac->SetBevel_10C(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2], bevel_colors_328[3],
                      bevel_colors_328[4], bevel_colors_328[5]);
    chat_8ac->Clear_4BD5E0();
    if (!Label_4A4570(this, &label_8a8, 0x2668, 0x1c, y, 0x63, 0x1e, 4, 1, 1, 0))
        return;
    y += 5;
    if (!Edit_4A4CE0(this, &edit_8a4, g_str_empty_662BE0, 0x41, 0, 0x7f, y, 0x183, 0x17, 0xb, 1,
                     g_send_msg_ime_66bda8, 1))
        return;
    edit_8a4->SetHelp_4A21B0(0x7850, -1);
    if (!Add_4A3D40(this, &toggle_898, 0x266f, 0, 0x202, y, 0x17, 0x17, 10, 0, 0))
        return;
    y += 0x19;
    if (!Label_4A4570(this, &label_8bc, 0x26df, 0x1c, y, 0x63, 0x1e, 4, 1, 1, 0))
        return;
    y += 5;
    List_4A5230(this, &taunts_8c0, 0x7f, y, 0x199, 0x55, 0xb);
    Scroll_4A55F0(&field_8c4, taunts_8c0, 0x14);
    taunts_8c0->Clear_4BD5E0();
    y += 0x5a;
    taunts_8c0->sorted_174 = 1;
    sprintf(name, "%s*.mp3", g_game_6645c4->progInfo_24->dir_1776);
    long h = _findfirst(name, &fd);
    if (h != -1) {
        do {
            int len = strlen(fd.name) - 7;
            if (len > 0) {
                strncpy(name, fd.name, 3);
                name[3] = 0;
                int id = atoi(name);
                if (id <= 0x1e) {
                    GetString_4A2140(id + 0x1bc5, name, 0x100);
                } else {
                    strncpy(name, fd.name + 3, len);
                    name[len] = 0;
                }
                sprintf(line, "%3d) %s", id, name);
                taunts_8c0->AddLine_4BCF90((PTRINT)line, id, 0);
            }
        } while (_findnext(h, &fd) != -1);
    }
    if (!Add_4A3D40(this, &send_8b0, 0x26e0, 0, 0x44, y, 0xc8, 0x1e, 0, 0, 0))
        return;
    send_8b0->SetHelp_4A21B0(0x7531, -1);
    TButtonPanel* esc = send_8b0;
    esc->hotkey_2a8 = 0x1b;
    esc->hotkeyShift_2ac = 0;
    esc->hotkeyCtrl_2b0 = 0;
    esc->hotkeyAlt_2b4 = 0;
    if (!Add_4A3D40(this, &cancel_8b4, 0x4e85, 0, 0x134, y, 0xc8, 0x1e, 0, 0, 0))
        return;
    cancel_8b4->SetHelp_4A21B0(0x7531, -1);
    int last;
    int j;
    if (g_chat_log_664524->Wrapped_422E10()) {
        last = g_chat_log_664524->LineIndex_438680();
        for (j = last + 1; j < 50; j++)
            chat_8ac->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(j), 0, 0);
        for (j = 0; j <= last; j++)
            chat_8ac->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(j), 0, 0);
    } else {
        last = g_chat_log_664524->LineIndex_438680();
        for (j = 0; j <= last; j++)
            chat_8ac->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(j), 0, 0);
    }
    Toggle_44EA30();
    chat_8ac->Scroll_4BBF20(7, 0, 1);
    SetCurrChild_4A1DD0(edit_8a4);
    SetInt_4A38F0(0);
}

class Td44e2f0 {
public:
    void Other_44e2f0();
};
MATCH_FUNC(0x44E2D0)
TRIBE_Dialog_Send_Message* TRIBE_Dialog_Send_Message::D_44E2D0(int flags)
{
    ((Td44e2f0*)this)->Other_44e2f0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x44E2F0 — destructor body: drop the child panels (four 8-row columns,
// the optional +0x884 row, the buttons), delete the two civ icon shapes
// (0x51EAE0), restore the 0x66BDA4 flag from +0x89C, then the screen base
// dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class S44E2F0Shape { public: ~S44E2F0Shape(); };   // 0x51EAE0
extern unsigned char g_66BDA4;
class B44E2F0_4B11A0 {
public:
    virtual void vslot_00();
    ~B44E2F0_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
    char pad_800[0x804 - 0x800];
};
class C_vt61FD48_44E2F0 : public B44E2F0_4B11A0 {
public:
    void* col_804[8];
    void* col_824[8];
    void* col_844[8];
    void* col_864[8];
    void* opt_884[4];
    char pad_894[PAD(0x89c - 0x894, 16)];
    unsigned char flag_89c;
    char pad_89d[0x8a4 - 0x89d];
    void* edit_8a4;
    void* label_8a8;
    void* chat_8ac;
    void* send_8b0;
    void* cancel_8b4;
    void* busy_8b8;
    void* label_8bc;
    void* taunts_8c0;
    void* f_8c4;
    S44E2F0Shape* shape_8c8;
    S44E2F0Shape* shape_8cc;
    virtual void vslot_00();
    ~C_vt61FD48_44E2F0();
};
MATCH_FUNC(0x44E2F0)
C_vt61FD48_44E2F0::~C_vt61FD48_44E2F0()
{
    int i;
    Destroy_4A2120(&label_8bc);
    Destroy_4A2120(&taunts_8c0);
    Destroy_4A2120(&f_8c4);
    for (i = 0; i < 8; i++) {
        Destroy_4A2120(&col_804[i]);
        Destroy_4A2120(&col_824[i]);
        Destroy_4A2120(&col_844[i]);
        Destroy_4A2120(&col_864[i]);
    }
    for (i = 0; i < 4; i++) {
        if (opt_884[i])
            Destroy_4A2120(&opt_884[i]);
    }
    Destroy_4A2120(&edit_8a4);
    Destroy_4A2120(&label_8a8);
    Destroy_4A2120(&send_8b0);
    Destroy_4A2120(&cancel_8b4);
    Destroy_4A2120(&busy_8b8);
    delete shape_8c8;
    delete shape_8cc;
    g_66BDA4 = flag_89c;
}

// 0x44E450 — slot +0xC4 (child notify): the toggle button flips the player
// rows; a taunt picked in the list (code 3, or 2) goes into the edit line, and
// code 3 then sends it like Enter; Enter (code 0) on the edit line sends the
// text (chat command first, slot +0x5C); Send/Cancel/edit code 1 close the
// dialog back to the game screen (Send applies the rows and sends); the
// allies/enemies/all radio buttons tick the matching rows; a row box selects
// the custom radio button. Then the rows go into the 0x664524 table.
#include "ui/C_cluster_49F630.hpp"
extern int g_send_msg_ime_66bda8;
#include "ui/C_vt622368.hpp"   // folded: T44E450Player
// WIP: 1504/1504 B, layout, calls and frame exact; two instructions differ
// twice: the &buf argument of the chat-command call (game slot +0x5C, both
// the Enter and the Send path) is `lea esi,[esp+0x10]; push esi` in the
// original, ours `lea eax` (a local round-robin pick; the original makes it a
// global temp in the dead `who` register). Tried &buf[0], (char*)&buf, a
// pointer local, an inline command helper, block-scoped buffers, buf[64]
// and permute.py (8x60): no change.
// w8: `char* s = strcpy(buf, ...)` as the argument: 94 lines (worse).
// W11-2: same diagnosis as w8/w9; nothing new tried. Recommend park.
// W12: the original's lea esi is the 'any' fallback: eax/ecx/edx are all live (world, vtable, this)
// when &buf is picked. `int pl = ...curr_player_94;` before the call reproduces lea esi at site 1
// but computes pl first (mov edx,[ecx+0x41c]; movsx eax) and shifts the later picks (13). A
// function-scope `char* cmd = buf` is copy-propagated (4).
// 2026-12-21 (blk 4 -> MATCH): the world read through an inline accessor at all six sites
// (scratchpad acc2 sweep; first site alone 2, the others alone 4).
static inline RGE_Game_World* World44E450() { return g_game_6645c4->world_41C; }
MATCH_FUNC(0x44E450)
int TRIBE_Dialog_Send_Message::Notify_44E450(TPanel* who, int code, int a3, int a4)
{
    char buf[68];
    int i;
    if (who) {
        if (who == toggle_898) {
            no_icons_89c = !no_icons_89c;
            Toggle_44EA30();
            return 1;
        }
        if (who == taunts_8c0 && code == 3) {
            edit_8a4->SetText_4B3160((char*)taunts_8c0->GetCurLineValue_4BD490());
            who = edit_8a4;
            code = 0;
        }
        if (who == taunts_8c0 && code == 2)
            edit_8a4->SetText_4B3160((char*)taunts_8c0->GetCurLineValue_4BD490());
        if (who == edit_8a4) {
            if (code == 0) {
                if (edit_8a4->GetText_4B32E0() && *edit_8a4->GetText_4B32E0()) {
                    strcpy(buf, edit_8a4->GetText_4B32E0());
                    if (buf[0]) {
                        if (!g_game_6645c4->slot_023(World44E450()->curr_player_94, buf)) {
                            if (g_game_6645c4->Get9AA_4217C0())
                                Send_44ED50(buf);
                            else {
                                g_game_6645c4->PlaySound_4222C0(2, 0, 0);
                                Send_44ED50(buf);
                                chat_8ac->AddLine_4BCF90((PTRINT)buf, 0, 0);
                                chat_8ac->Scroll_4BBF20(7, 0, 1);
                            }
                        }
                        edit_8a4->SetText_4B3160(g_str_empty_662BE0);
                        return 1;
                    }
                }
            } else if (code == 1) {
                g_send_msg_ime_66bda8 = edit_8a4->GetImeOpenStatus_4B4550();
                if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->last_41F660_B3C)
                    g_game_6645c4->Hook_41F730(0, 0);
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
                g_panel_system_66ea48.DestroyPanel_49F960("Send Message Dialog");
            }
            return 1;
        }
        if (who == cancel_8b4) {
            g_send_msg_ime_66bda8 = edit_8a4->GetImeOpenStatus_4B4550();
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->last_41F660_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Send Message Dialog");
            return 1;
        }
        if (who == send_8b0) {
            if (code == 1) {
                Apply_44EB40();
                if (edit_8a4->GetText_4B32E0() && *edit_8a4->GetText_4B32E0())
                    strcpy(buf, edit_8a4->GetText_4B32E0());
                else
                    buf[0] = 0;
                g_send_msg_ime_66bda8 = edit_8a4->GetImeOpenStatus_4B4550();
                if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->last_41F660_B3C)
                    g_game_6645c4->Hook_41F730(0, 0);
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
                g_panel_system_66ea48.DestroyPanel_49F960("Send Message Dialog");
                if (buf[0] && !g_game_6645c4->slot_023(World44E450()->curr_player_94, buf)) {
                    if (g_game_6645c4->Get9AA_4217C0()) {
                        Send_44ED50(buf);
                        return 1;
                    }
                    Send_44ED50(buf);
                    g_comm_handler_664520->ChatToSelected_42A630((PTRINT)buf);
                }
                return 1;
            }
        } else if (who == busy_8b8) {
            BusyOn_4A61E0();
            return 1;
        } else if (who == checkA_844[0] || who == checkA_844[1] || who == checkA_844[2] ||
                   who == checkA_844[3] || who == checkA_844[4] || who == checkA_844[5] ||
                   who == checkA_844[6] || who == checkA_844[7]) {
            to_884[0]->SetState_F4(0);
            to_884[1]->SetState_F4(0);
            to_884[2]->SetState_F4(0);
            to_884[3]->SetState_F4(1);
        } else if (who == to_884[0]) {
            RGE_Player* me = World44E450()->players_4c[World44E450()->curr_player_94];
            for (i = 0; i < 8; i++) {
                if (checkA_844[i]) {
                    int id = g_game_6645c4->Get_422210(players_8d0[i]);
                    if (id == me->player_id || me->IsSelf_4AAEE0(id))
                        checkA_844[i]->SetState_F4(1);
                    else
                        checkA_844[i]->SetState_F4(0);
                }
            }
            Apply_44EB40();
            return 1;
        } else if (who == to_884[1]) {
            RGE_Player* me = World44E450()->players_4c[World44E450()->curr_player_94];
            for (i = 0; i < 8; i++) {
                if (checkA_844[i]) {
                    int id = g_game_6645c4->Get_422210(players_8d0[i]);
                    if (id != me->player_id && me->IsEnemy_4AAEA0(id))
                        checkA_844[i]->SetState_F4(1);
                    else
                        checkA_844[i]->SetState_F4(0);
                }
            }
            Apply_44EB40();
            return 1;
        } else if (who == to_884[2] && code == 1) {
            for (i = 0; i < 8; i++) {
                if (checkA_844[i])
                    checkA_844[i]->SetState_F4(1);
            }
            Apply_44EB40();
            return 1;
        }
        Apply_44EB40();
        return 1;
    }
    return Forward_4A1BE0(who, code, a3, a4);
}

// 0x44EA30 — toggle: with +0x89C clear show the four row columns and put
// the chat below them (caption 0x266F), else hide them and let the chat use
// the whole area (caption 0x2670); then a full redraw.
// The redraw is written in both arms: VC6 merges the copies, but the extra
// pick moves the hide loop's scratch rotation to the original's (edx first).
MATCH_FUNC(0x44EA30)
void TRIBE_Dialog_Send_Message::Toggle_44EA30()
{
    int i;
    if (!no_icons_89c) {
        for (i = 0; i < 8; i++) {
            if (col_804[i])
                col_804[i]->SetActive_14(1);
            if (col_824[i])
                col_824[i]->SetActive_14(1);
            if (checkA_844[i])
                checkA_844[i]->SetActive_14(1);
            if (checkB_864[i])
                checkB_864[i]->SetActive_14(1);
        }
        chat_8ac->SetFixedPos_1C(0x26, chat_top_8f4, 0x1f4, chat_h_8f8);
        toggle_898->SetTextId_4AF720(0, 0x266f);
        SetRedraw_20(2);
        return;
    } else {
        for (i = 0; i < 8; i++) {
            if (col_804[i])
                col_804[i]->SetActive_14(0);
            if (col_824[i])
                col_824[i]->SetActive_14(0);
            if (checkA_844[i])
                checkA_844[i]->SetActive_14(0);
            if (checkB_864[i])
                checkB_864[i]->SetActive_14(0);
        }
        chat_8ac->SetFixedPos_1C(0x26, row_y_8f0, 0x1f4, chat_h_8f8 + chat_top_8f4 - row_y_8f0);
        toggle_898->SetTextId_4AF720(0, 0x2670);
        SetRedraw_20(2);
    }
}

// 0x44EB40 — store both check boxes of every used row into the 0x664524
// player table (0x422D50 / 0x422D90).
MATCH_FUNC(0x44EB40)
void TRIBE_Dialog_Send_Message::Apply_44EB40()
{
    for (int i = 0; i < 8; i++) {
        if (players_8d0[i] && checkA_844[i]) {
            if (!checkA_844[i]->GetState_4AF9F0())
                g_chat_log_664524->SetChatTo_422D50(players_8d0[i], 0);
            else
                g_chat_log_664524->SetChatTo_422D50(players_8d0[i], 1);
            if (!checkB_864[i]->GetState_4AF9F0())
                g_chat_log_664524->SetHidden_422D90(players_8d0[i], 0);
            else
                g_chat_log_664524->SetHidden_422D90(players_8d0[i], 1);
        }
    }
}

// Player view: +0x158 civ record (+0x0C palette/colour handle).
#include "game/C_vt61E15C.hpp"   // folded: T44EBB0Civ
#include "ui/C_vt622368.hpp"   // folded: T44EBB0Player

// 0x44EBB0 — draw: the panel_ez body, then the civ icon of each row's
// player at x + 0x50, y + +0x8F0 + row * 0x1E.
MATCH_FUNC(0x44EBB0)
void TRIBE_Dialog_Send_Message::Draw_44EBB0()
{
    Draw_4A2F40();
    if (!shape_8c8)
        return;
    RGE_Game_World* w = g_game_6645c4->world_41C;
    BeginDraw_28(0);
    if (no_icons_89c)
        return;
    for (int i = 0, y = 0; y < 0xf0; i++, y += 0x1e) {
        if (players_8d0[i] > 0) {
            int idx = g_game_6645c4->Get_422210(players_8d0[i]);
            if (w->players_4c[idx]->color_table_158) {
                sub_619860(((RGE_Color_Table*)w->players_4c[idx]->color_table_158)->f_0C);
                shape_8c8->Draw_51EFF0(render_area_20, x_0c + 0x50, row_y_8f0 + y_10 + y, 0, 0);
            }
        }
    }
    EndDraw_2C();
}

// 0x44EC60 — chat line from a player: outside 0x4217B0 mode, drop the
// oldest of 100 lines, append the player's 0x664524 text and keep the view
// scrolled to the end when it was there.
MATCH_FUNC(0x44EC60)
void TRIBE_Dialog_Send_Message::AddChat_44EC60(int player)
{
    if (g_game_6645c4->Get9A9_4217B0())
        return;
    int n = chat_8ac->GetLineCount_4BCE40();
    int atEnd;
    if (n > 0 && chat_8ac->bottomLine_102 == n - 1)
        atEnd = 1;
    else
        atEnd = 0;
    if (n >= 100)
        chat_8ac->RemoveLine_4BD310(0);
    chat_8ac->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(player), 0, 0);
    if (atEnd)
        chat_8ac->Scroll_4BBF20(7, 0, 1);
}

// 0x44ECF0 — mouse handler: a press outside the screen (slot +0xCC) acts as
// the ok button; otherwise the panel_ez handler 0x4A3370.
MATCH_FUNC(0x44ECF0)
int TRIBE_Dialog_Send_Message::Mouse_44ECF0(int a1, int x, int y, int a4, int a5)
{
    if (!Contains_CC(x, y)) {
        Notify_C4(edit_8a4, 1, 0, 0);
        return 1;
    }
    return M_4A3370(a1, x, y, a4, a5);
}

// 0x44ED50 — send a chat line: a ';' line goes only to allies: save the
// nine 0x664524 send flags, set each from the current player's ally test
// (vtable +0x1C), send (0x42A630), restore the flags.
// local view kept: the player class (0x622368) declares no virtual slots.
#include "game/C_global_66451C.hpp"
class T44ED50Player {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual int IsAlly_1C(int player);   // +0x1C (0x4AAEE0)
};
MATCH_FUNC(0x44ED50)
void TRIBE_Dialog_Send_Message::Send_44ED50(char* text)
{
    unsigned char saved[9];
    int i;
    if (!text)
        return;
    if (*text == ';') {
        for (i = 0; i < 9; i++)
            saved[i] = g_chat_log_664524->GetChatTo_422D70(i);
        for (i = 0; i < 9; i++) {
            int id = g_game_6645c4->Get_422210(i);
            if (id > 0)
                g_chat_log_664524->SetChatTo_422D50(i, ((T44ED50Player*)g_game_6645c4->CurrentPlayer_41F840())->IsAlly_1C(id));
        }
        g_comm_handler_664520->ChatToSelected_42A630((PTRINT)text);
        for (i = 0; i < 9; i++)
            g_chat_log_664524->SetChatTo_422D50(i, saved[i]);
        return;
    }
    g_comm_handler_664520->ChatToSelected_42A630((PTRINT)text);
}

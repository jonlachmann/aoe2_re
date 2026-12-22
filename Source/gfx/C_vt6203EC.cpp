// TRIBE_Dialog_Vote — the "Vote System Dialog" (vtable 0x6203EC; scalar deleting dtor
// 0x45BDA0 lives in ui/C_TRIBE_Screen_Options.cpp). Vote bookkeeping over the
// comm object g_comm_handler_664520 and the debug sink 0x4378C0.
#include "Function.hpp"
#include "gfx/C_vt6203EC.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "app/S48F970Get.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_inp.hpp"
#include "ui/C_pnl_txt.hpp"
#include "ui/C_cluster_4B3220.hpp"
#include "ui/C_cluster_4AF870.hpp"
#include "ui/C_scr_game.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "game/S422D50.hpp"

extern "C" void __cdecl sub_4378C0(void* self, int level, const char* fmt, ...);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" void __cdecl sub_619860(int a1);
extern void __cdecl sub_5F90B0(void* p);
extern S422D50* g_chat_log_664524;
extern char g_662be0[];

// Local views of the world's per-player record and its palette entry at
// +0x158, exactly as the tpnl button draw uses them.
#include "game/C_vt61E15C.hpp"   // folded: Pal6203EC, T44B330Civ
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100

// 0x45B600 — constructor (parent, player, name, status): screen base
// 0x4B0F30 "Vote System Dialog", vtable 0x6203EC, clear the child slots,
// load "dlg_plbn.shp" (+0x898), the 0x208 x 0x212 dialog frame (0x4B0FA0),
// the title (0x23C5 when player_940 is set, else 0x23C7) and the three column
// headers; one name/latency/vote row per human player 1..8; the abstain/yes/no
// radio buttons, the drop button (only with player_940), the chat history list
// (+0x890, filled from the g_chat_log_664524 chat ring) and the chat edit (+0x884);
// stamp the creation time; a spectator (state 3) gets abstain/yes disabled
// and no relabelled "Exit"; then reset the eight vote rows (0x45C2F0).
// Original quirk kept: the -1 loop writes voter_8bc[1..8], so index 8 lands
// on created_8dc (overwritten with the creation time further down).
// Written over an address-suffixed view so the real screen-base ctor/dtor
// (0x4B0F30/0x4B11A0) give the EH frame.
#ifndef MATCHED_NATIVE
#include "ui/S4AGetBulk.hpp"
#include <string.h>
class B45B600_4B0F30 {            // local view: screen base ctor/dtor and panel_ez creators
public:
    B45B600_4B0F30(char* name);   // 0x4B0F30
    ~B45B600_4B0F30();            // 0x4B11A0
    int Setup_4B0FA0(void* area, TPanel* owner, int w, int h, char* pic, int picId, int a7);
    char* GetString_4A2180(int id);
    int Label_4A4830(void* parent, void* out, char* text, int x, int y, int w, int h,
                     int font, int a9, int a10, int a11);
    int Text_4A4570(void* parent, void* out, int text, int x, int y, int w, int h,
                    int font, int a9, int a10, int a11);
    int Button_4A3D40(void* parent, void* out, int text, int text2, int x, int y, int w,
                      int h, int a9, int a10, int a11);
    int Scroll_4A55F0(void* out, void* list, int w);
    int Edit_4A4CE0(void* parent, void* out, char* text, int a4, int a5, int x, int y, int w,
                    int h, int font, int a11, int a12, int a13);
    void SetCurrChild_4A1DD0(TPanel* child);
    char pad_00[0x14];
    int width_14;                 // +0x14
    char pad_18[0x328 - 0x18];
    unsigned char bevel_328[6];   // +0x328 bevel colours
    char pad_32e[0x800 - 0x32e];
};
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);
typedef int (__cdecl *Sprintf2_45B600)(char* dst, char* fmt);
class C_vt6203EC_45B600 : public B45B600_4B0F30 {
public:
    C_vt6203EC_45B600(TPanel* parent, int player, char* name, int status);
    int CountVoters_45BE60();
    void SetVote_45C2F0(int player, int state);
    void* child_800;              // +0x800
    void* child_804;              // +0x804
    void* child_808;              // +0x808
    void* child_80c;              // +0x80C
    void* arr_810[8];             // +0x810
    void* arr_830[8];             // +0x830
    void* buttons_850[8];         // +0x850
    TButtonPanel* btnAbstain_870;    // +0x870
    TButtonPanel* btnYes_874;        // +0x874
    TButtonPanel* btnNo_878;         // +0x878
    TButtonPanel* btnDrop_87c;       // +0x87C
    void* field_880;              // +0x880
    TEditPanel* chatEdit_884;     // +0x884
    void* field_888;              // +0x888
    void* field_88c;              // +0x88C
    TListPanel* list_890;          // +0x890
    void* field_894;              // +0x894
    TShape* entry_898;      // +0x898
    int players_89c[8];           // +0x89C
    int voter_8bc[8];             // +0x8BC
    unsigned long created_8dc;    // +0x8DC
    char pad_8e0[0x8e4 - 0x8e0];
    int state_8e4[9];             // +0x8E4
    char pad_908[0x90c - 0x908];
    int saved_90c[9];             // +0x90C
    char pad_930[0x938 - 0x930];
    int humans_938;               // +0x938
    void* log_93c;                // +0x93C
    int player_940;               // +0x940
    char name_944[0xa48 - 0x944]; // +0x944
    int status_a48;               // +0xA48
    unsigned int time_a4c;        // +0xA4C
};
MATCH_FUNC(0x45B600)
C_vt6203EC_45B600::C_vt6203EC_45B600(TPanel* parent, int player, char* name, int status)
    : B45B600_4B0F30("Vote System Dialog")
{
    char buf[100];
    TButtonPanel* group[3];
    *(int*)this = 0x6203ec;
    humans_938 = CountVoters_45BE60();
    child_800 = 0;
    child_804 = 0;
    child_80c = 0;
    child_808 = 0;
    btnAbstain_870 = 0;
    btnDrop_87c = 0;
    btnYes_874 = 0;
    btnNo_878 = 0;
    player_940 = player;
    status_a48 = status;
    time_a4c = 0;
    log_93c = (void*)g_comm_handler_664520->log_160c;
    if (name)
        strcpy(name_944, name);
    else
        name_944[0] = 0;
    int i;
    for (i = 0; i < 8; i++) {
        arr_810[i] = 0;
        arr_830[i] = 0;
        buttons_850[i] = 0;
        players_89c[i] = 0;
    }
    chatEdit_884 = 0;
    field_888 = 0;
    field_88c = 0;
    field_894 = 0;
    entry_898 = 0;
    entry_898 = new TShape("dlg_plbn.shp", 0xc63a);
    if (entry_898 == 0)
        return;
    if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, 0x208, 0x212,
                      ((S4AGetBulk*)parent)->Get_4A3D20(), ((S4AGetBulk*)parent)->Get_4A3D30(), 1))
        return;
    if (player_940)
        ((Sprintf2_45B600)sub_5FCE14)(buf, GetString_4A2180(0x23c5));
    else
        ((Sprintf2_45B600)sub_5FCE14)(buf, GetString_4A2180(0x23c7));
    if (!Label_4A4830(this, &child_800, buf, 10, 3, width_14 - 0x14, 0x28, 1, 1, 1, 0))
        return;
    if (!Text_4A4570(this, &child_804, 0x333d, 0x32, 0x25, 0xbe, 0x1e, 4, 0, 1, 0))
        return;
    if (!Text_4A4570(this, &child_808, 0x333e, 0xf0, 0x25, 0xbe, 0x1e, 4, 0, 1, 0))
        return;
    if (!Text_4A4570(this, &child_80c, 0x333f, 0x140, 0x25, 0xbe, 0x1e, 4, 0, 1, 0))
        return;
    for (i = 1; i < 9; i++) {
        voter_8bc[i] = -1;
        state_8e4[i] = 1;
        saved_90c[i] = 1;
    }
    int row = 0;
    int y = 0x41;
    for (i = 1; i < 9; i++) {
        int id = g_game_6645c4->Get_422210(i);
        if (id > 0) {
            int st = 0;
            for (int j = 1; j <= g_game_6645c4->Get9B3_4219F0(); j++) {
                if (g_game_6645c4->Get_422210(j) == id)
                    st = g_comm_handler_664520->PlayerState_42D580(j);
            }
            if (st == 2) {
                if (!Label_4A4830(this, &arr_810[row], (char*)g_comm_handler_664520->PlayerName_42DB70(i), 0x32, y,
                                  0xbe, 0x1e, 0xb, 0, 1, 0))
                    return;
                if (!Label_4A4830(this, &arr_830[row], "--", 0xf0, y, 0xbe, 0x1e, 0xb, 0, 1, 0))
                    return;
                if (!Text_4A4570(this, &buttons_850[row], 0x3330, 0x140, y, 0xbe, 0x1e, 0xb, 0, 1, 0))
                    return;
                state_8e4[i] = 0;
                players_89c[row] = i;
                voter_8bc[row] = id;
                row++;
                y += 0x1e;
            }
        }
    }
    if (!Text_4A4570(this, &field_88c, 0x333b, 0, 0x140, 0x5a, 0x1e, 4, 1, 1, 0))
        return;
    if (!Button_4A3D40(this, &btnAbstain_870, 0x23bf, 0, 0x64, 0x140, 0x82, 0x1e, 0xa, 0, 0))
        return;
    if (!Button_4A3D40(this, &btnYes_874, 0x3331, 0, 0xf0, 0x140, 0x82, 0x1e, 0xa, 0, 0))
        return;
    if (!Button_4A3D40(this, &btnNo_878, 0x23c1, 0, 0x17c, 0x140, 0x82, 0x1e, 0xa, 0, 0))
        return;
    group[0] = btnAbstain_870;
    group[1] = btnYes_874;
    group[2] = btnNo_878;
    btnAbstain_870->SetRadioGroup_4AF400(group, 3);
    btnYes_874->SetRadioGroup_4AF400(group, 3);
    btnNo_878->SetRadioGroup_4AF400(group, 3);
    btnAbstain_870->SelectRadio_4AF870();
    if (player_940) {
        if (!Button_4A3D40(this, &btnDrop_87c, 0x333c, 0, 0xb4, 0x1ef, 0xb4, 0x1e, 0xa, 0, 0))
            return;
    }
    if (!Label_4A4830(this, &list_890, g_662be0, 0xa, 0x165, 0x1f4, 0x60, 0xa, 0, 0, 0))
        return;
    if (!Scroll_4A55F0(&field_880, list_890, 0x14))
        return;
    list_890->SetBevel_10C(3, bevel_328[0], bevel_328[1], bevel_328[2], bevel_328[3], bevel_328[4],
                           bevel_328[5]);
    list_890->Clear_4BD5E0();
    if (!Text_4A4570(this, &field_888, 0x2668, 0, 0x1c9, 0x4b, 0x1e, 4, 1, 1, 0))
        return;
    if (!Edit_4A4CE0(this, &chatEdit_884, g_662be0, 0x41, 0, 0x42, 0x1ce, 0x1bb, 0x17, 0xb, 1, 0, 1))
        return;
    chatEdit_884->SetHelp_4A21B0(0x7850, -1);
    int n;
    int k;
    if (g_chat_log_664524->Get_422E10()) {
        n = g_chat_log_664524->GetBufLeft_438680();
        for (k = n + 1; k < 0x32; k++)
            list_890->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(k), 0, 0);
        for (k = 0; k <= n; k++)
            list_890->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(k), 0, 0);
    } else {
        n = g_chat_log_664524->GetBufLeft_438680();
        for (k = 0; k <= n; k++)
            list_890->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(k), 0, 0);
    }
    list_890->Scroll_4BBF20(7, 0, 1);
    SetCurrChild_4A1DD0(chatEdit_884);
    created_8dc = timeGetTime();
    sub_4378C0(log_93c, 1, "Vote Dialog - mCreationTime %ld", created_8dc);
    if (g_comm_handler_664520->PlayerState_42D580(g_comm_handler_664520->GetMe_42D470()) == 3) {
        btnAbstain_870->SetDisabled_4AF980(1);
        btnYes_874->SetDisabled_4AF980(1);
        btnNo_878->SetText_4AF510(0, "Exit");
    }
    for (i = 1; i < 9; i++)
        SetVote_45C2F0(i, 0);
}
#endif

// 0x45BDC0 — slot +0x64: a resign command (0x17BC/0x17BD) for player 1..8
// marks that player's vote state 4 (0x45C2F0); then the screen base handler.
MATCH_FUNC(0x45BDC0)
int TRIBE_Dialog_Vote::User_45BDC0(unsigned msg, int player)
{
    if ((msg == 0x17bc || msg == 0x17bd) && player > 0 && player < 9) {
        sub_4378C0(log_93c, 1, "VoteDialog handle_user_command() Player Resigned - Player %d", player);
        state_8e4[player] = 4;
        SetVote_45C2F0(player, 4);
    }
    return M_4364F0(msg, player);
}

// 0x45BE30 — number of the eight comm players in state 2.
MATCH_FUNC(0x45BE30)
int TRIBE_Dialog_Vote::CountHumans_45BE30()
{
    int n = 0;
    for (int i = 0; i < 8; i++) {
        if (g_comm_handler_664520->PlayerState_42D580(i) == 2)
            n++;
    }
    return n;
}

// 0x45BE60 — number of seated players that can still vote: state 2, or not
// resigned (+0x04), not dropped (app +0x1095) and not flagged (0x428AE0).
MATCH_FUNC(0x45BE60)
int TRIBE_Dialog_Vote::CountVoters_45BE60()
{
    int n = 0;
    for (int i = 0; i < 8; i++) {
        int idx = g_game_6645c4->Get_422210(i);
        if (idx > 0) {
            if (g_comm_handler_664520->PlayerState_42D580(i) == 2) {
                n++;
            } else {
                RGE_Game_World* world = g_game_6645c4->world_41C;
                if (!world->players_4c[idx]->Get_48F970()
                    && !g_game_6645c4->array_1095[i] && !g_comm_handler_664520->Get_428AE0(i)) {
                    n++;
                }
            }
        }
    }
    return n;
}

// 0x45BEE0 — recommend dropping player when both the dialog and the
// player's last message are over a minute old and the player is in state 2.
MATCH_FUNC(0x45BEE0)
int TRIBE_Dialog_Vote::DropRecommended_45BEE0(int player)
{
    int now = timeGetTime();
    if (now - created_8dc > 60000) {
        int last = g_comm_handler_664520->time_1344[player];
        if (timeGetTime() - last > 60000 && g_comm_handler_664520->PlayerState_42D580(player) == 2) {
            sub_4378C0(log_93c, 1, "getDropRecommended() = TRUE - Player %d", player);
            sub_4378C0(log_93c, 1, "  mCreationTime %ld, timeGetTime() %ld", created_8dc, timeGetTime());
            return 1;
        }
    }
    return 0;
}

// 0x45BF80 — send the vote message (type 0x38, status, this player).
struct T45BF80Msg {
    unsigned char type;           // +0x00 0x38
    char pad_01[3];
    int f4;                       // +0x04 filled by 0x431D60
    int status;                   // +0x08
    unsigned char player;         // +0x0C
    char pad_0d[3];
};
MATCH_FUNC(0x45BF80)
void TRIBE_Dialog_Vote::SendVote_45BF80(int status)
{
    T45BF80Msg m;
    m.type = 0x38;
    m.status = status;
    m.player = player_940;
    g_comm_handler_664520->M_431D60((char*)&m);
    sub_4378C0(log_93c, 1, "VoteDialog sendVoteMessage - status %d", status);
}

// 0x45BFD0 — refresh the eight vote-row labels from each voter's ping:
// every 200 ms, per non-empty row, show "connection lost" when the state is 5,
// else the latency text (or clear it when negative / this player), then set
// the visible flag and colour the text by latency bands.
// PARKED (register rotation): body is byte-aligned except the state==5 arm,
// where the original materialises the sprintf dst in eax (`lea eax,[esp+0xc]`
// / `push eax`) and we get ecx. Tried: typedef return int/void/char, direct
// variadic extern call, `(char*)0x6527b8` fmt, `&buf[0]` vs `buf` vs a local
// `char* pb`, buf declared inside/at-top/after-lat, `ADDR`. All still ecx; the
// eax/ecx rotation is intrinsic to the allocator phase (docs/matching.md 190).
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);
typedef int (__cdecl* Sprintf2_45BFD0)(char*, int);
typedef int (__cdecl* Sprintf3_45BFD0)(char*, int, int);
// pickwhatif 2026-12-17: only rr cursor -1 just before the sprintf lea buf (pick 3) matches: two hidden rr picks after the g_comm_handler_664520 load (pure count).
// 2026-12-21 (wave 4, 2): pickdiff: the extra pick is a `gone` eax pick on the Latency line; switch on
// the state (16), tt/pid/split locals, inline accessors for g_comm_handler_664520 / turnTiming, a slot pointer: 2..6.
// 2026-12-21 wave 6 (2): pickdiff: our extra rr pick is merged away on the Latency line; st/pid locals, an
// `int* sp` state pointer, `1 + i`, a turnTiming local: 2..6.
WIP_FUNC(0x45BFD0)
void TRIBE_Dialog_Vote::RefreshRows_45BFD0()
{
    unsigned long now = timeGetTime();
    if (now - time_a4c <= 200)
        return;
    time_a4c = now;
    for (int i = 0; i < 8; i++) {
        char buf[20];
        if (arr_830[i] == 0)
            continue;
        int lat = g_comm_handler_664520->turnTiming_15f8->Latency_438910(i + 1);
        if (state_8e4[i + 1] == 5) {
            ((Sprintf2_45BFD0)sub_5FCE14)(&buf[0], 0x6527b8);
            ((TTextPanel*)arr_830[i])->SetActive_14(1);
        } else if (lat >= 0 && i != g_comm_handler_664520->GetMe_42D470() - 1) {
            ((Sprintf3_45BFD0)sub_5FCE14)(buf, 0x64daf4, lat);
            ((TTextPanel*)arr_830[i])->SetActive_14(1);
        } else {
            buf[0] = 0;
            ((TTextPanel*)arr_830[i])->SetTextLines_FC(g_662be0, 0);
            ((TTextPanel*)arr_830[i])->SetActive_14(0);
        }
        if (state_8e4[i + 1] == 5)
            ((TTextPanel*)arr_830[i])->SetTextColors_4BBA80(0xff, 0);
        else if ((unsigned int)lat <= 500)
            ((TTextPanel*)arr_830[i])->SetTextColors_4BBA80(0xff00, 0);
        else if ((unsigned int)lat <= 1100)
            ((TTextPanel*)arr_830[i])->SetTextColors_4BBA80(0xffff, 0);
        else
            ((TTextPanel*)arr_830[i])->SetTextColors_4BBA80(0xff, 0);
        ((TTextPanel*)arr_830[i])->SetTextLines_FC(buf, 0);
    }
}

// 0x45C100 — per-tick vote check: refresh the rows; when every other comm
// player has left or dropped and the host's vote count holds, close the
// dialog (0x45C880). Otherwise flag players silent for over 20 s as PROBLEM
// (state 5, old state kept at +0x90C) and restore them once they speak again.
class B45C100 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61();
    virtual void F8_45C100(int msg);
};
MATCH_FUNC(0x45C100)
void TRIBE_Dialog_Vote::Tick_45C100()
{
    int ok = 1;
    RefreshRows_45BFD0();
    int i;
    for (i = 1; i < 9; i++) {
        if (i == g_comm_handler_664520->GetMe_42D470())
            continue;
        if (g_comm_handler_664520->PlayerState_42D580(i) != 2 || g_game_6645c4->array_1095[i] || g_comm_handler_664520->Get_428AE0(i))
            ok = 0;
    }
    if (!ok && player_940 && CountHumans_45BE30() == humans_938
        && g_comm_handler_664520->AllReachedTurn_42AAF0()) {
        Close_45C880();
        return;
    }
    for (i = 1; i < 9; i++) {
        unsigned long last = g_comm_handler_664520->time_1344[i];
        if (timeGetTime() - last > 20000 && g_comm_handler_664520->PlayerState_42D580(i) == 2
            && i != g_comm_handler_664520->GetMe_42D470() && state_8e4[i] != 4 && state_8e4[i] != 5) {
            int k = Row_45C100(i);
            if (k == -1)
                continue;
            B45C100* b = (B45C100*)buttons_850[k];
            if (!b)
                continue;
            b->F8_45C100(0x23be);
            saved_90c[i] = state_8e4[i];
            state_8e4[i] = 5;
            sub_4378C0(log_93c, 1, "VoteDialog - setting player %d to PROBLEM", i);
        } else {
            unsigned long last2 = g_comm_handler_664520->time_1344[i];
            if (timeGetTime() - last2 <= 20000 && g_comm_handler_664520->PlayerState_42D580(i) == 2
                && i != g_comm_handler_664520->GetMe_42D470() && state_8e4[i] == 5) {
                SetVote_45C2F0(i, saved_90c[i]);
                sub_4378C0(log_93c, 1, "VoteDialog - setting player %d to %d", i,
                           saved_90c[i]);
            }
        }
    }
}

// 0x45C4E0 — game-can-continue status: 1 when nobody has voted yet (or, on
// the host, when somebody voted 2); 0 while any player is 0/5/3; otherwise
// log, and unless two players still voting 2 are not mutual allies (slot
// +0x1C, +0x154 flag), clear the game screen flag (0x4E8610).
#include "ui/C_vt622368.hpp"   // folded: P45C4E0, P45C8B0
MATCH_FUNC(0x45C4E0)
int TRIBE_Dialog_Vote::CanContinue_45C4E0()
{
    int i;
    if (player_940) {
        for (i = 1; i < 9; i++) {
            if (state_8e4[i] != 0)
                break;
        }
        if (i >= 9)
            return 1;
    }
    if (!player_940) {
        for (i = 1; i < 9; i++) {
            if (state_8e4[i] == 2)
                return 1;
        }
    }
    for (i = 1; i < 9; i++) {
        int v = state_8e4[i];
        if (v == 0 || v == 5 || v == 3)
            return 0;
    }
    sub_4378C0(log_93c, 1, "UpdateStatus - getGameCanContinue returns TRUE");
    int bad = 0;
    if (g_game_6645c4->world_41C) {
        for (i = 1; i < 9; i++) {
            if (state_8e4[i] != 2)
                continue;
            int a = g_game_6645c4->Get_422210(i);
            if (a <= 0 || a >= g_game_6645c4->world_41C->player_count_48)
                continue;
            RGE_Player* pa = g_game_6645c4->world_41C->players_4c[a];
            if (!pa)
                continue;
            for (int j = 1; j < 9; j++) {
                if (state_8e4[j] != 2)
                    continue;
                int b = g_game_6645c4->Get_422210(j);
                if (b <= 0 || a == b || b >= g_game_6645c4->world_41C->player_count_48)
                    continue;
                RGE_Player* pb = g_game_6645c4->world_41C->players_4c[b];
                if (!pb)
                    continue;
                if (!pa->IsSelf_4AAEE0(b) || !pb->IsSelf_4AAEE0(a) || !pa->b154 || !pb->b154)
                    bad = 1;
            }
        }
        if (bad)
            return 1;
    }
    if (g_game_6645c4->screen_game_149c)
        g_game_6645c4->screen_game_149c->SetInt_4E8610(0);
    return 1;
}

// 0x45C6E0 — game-can-save status: returns 0 while any of the eight opponent
// slots (state_8e4[1..8]) is 0/2/5; otherwise logs, fills the caller's name
// buffer (from name_944, or the 0x26E2 status string), writes field_a48 to the
// out slot and returns 1.
MATCH_FUNC(0x45C6E0)
int TRIBE_Dialog_Vote::CanSave_45C6E0(char* buffer, int* out)
{
    for (int i = 1; i < 9; i++) {
        int v = state_8e4[i];
        if (v == 0 || v == 5 || v == 2)
            return 0;
    }
    sub_4378C0(log_93c, 1, "UpdateStatus - getGameCanSaveAndExit returns TRUE");
    if (name_944[0] != 0) {
        strcpy(buffer, name_944);
    } else {
        g_comm_handler_664520->MakeSaveName_426F50(buffer, g_game_6645c4->GetStringStatic_020(0x26e2), 1);
    }
    *out = status_a48;
    return 1;
}

// 0x45C790 — host-or-candidate test: when the first comm player equals this
// player, or when the drop-recommended scan ends on this player, log and
// return 1; otherwise 0.
MATCH_FUNC(0x45C790)
int TRIBE_Dialog_Vote::IsHostOrCandidate_45C790()
{
    int rec = -1;
    int h = g_comm_handler_664520->GetHostPlayer_42FBC0();
    if (h == g_comm_handler_664520->GetMe_42D470()) {
        sub_4378C0(log_93c, 1, "UpdateStatus - IAmHostOrHostCanidate returns TRUE");
        return 1;
    }
    for (int i = 0; i < 9; i++) {
        if (g_comm_handler_664520->GetHostPlayer_42FBC0() == i) {
            int j = i;
            for (; j < 9; j++) {
                if (g_comm_handler_664520->PlayerState_42D580(j) == 2 && !DropRecommended_45BEE0(j))
                    rec = j;
            }
            if (j == 9) {
                j = 0;
                if (i > 0) {
                    for (; j < i; j++) {
                        if (g_comm_handler_664520->PlayerState_42D580(j) == 2 && !DropRecommended_45BEE0(j))
                            rec = j;
                    }
                }
            }
        }
    }
    if (rec == g_comm_handler_664520->GetMe_42D470()) {
        sub_4378C0(log_93c, 1, "UpdateStatus - IAmHostOrHostCanidate returns TRUE");
        return 1;
    }
    return 0;
}

#ifndef MATCHED_NATIVE
// 0x45C8B0 — destructor body: install the 0x6203EC vtable, clear the comm
// object's vote state, scan the seated players for two allied vote records
// whose +0x154 bytes disagree (found flag at stack +0x20), clear the game
// screen's +0x1818 when none, release the comm object, destroy every child
// slot in the original order (0x4A2120), delete the +0x898 entry (0x51EAE0 +
// 0x5F90B0), then the 0x4B11A0 base dtor (panel_ez = TDialogPanel).
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B45C8B0_4B11A0 {
public:
    virtual void vslot_00();
    ~B45C8B0_4B11A0();                     // 0x4B11A0 (masked)
    void Destroy_4A2120(void* slot);       // 0x4A2120
    char pad_04[0x800 - 4];
};
class C_vt6203EC_45C8B0 : public B45C8B0_4B11A0 {
public:
    void* child_800;                       // +0x800
    void* child_804;                       // +0x804
    void* child_808;                       // +0x808
    void* child_80c;                       // +0x80C
    void* arr_810[8];                      // +0x810
    void* arr_830[8];                      // +0x830
    void* arr_850[8];                      // +0x850 (per-row vote buttons)
    void* btn_870;                         // +0x870
    void* btn_874;                         // +0x874
    void* btn_878;                         // +0x878
    void* btn_87c;                         // +0x87C
    void* f_880;                           // +0x880
    void* chat_884;                        // +0x884
    void* f_888;                           // +0x888
    void* f_88c;                           // +0x88C
    void* list_890;                        // +0x890
    void* f_894;                           // +0x894
    TShape* entry_898;               // +0x898
    int players_89c[8];                    // +0x89C
    int voter_8bc[8];                      // +0x8BC
    unsigned long created_8dc;             // +0x8DC
    char pad_8e0[4];                       // +0x8E0
    int state_8e4[9];                      // +0x8E4
    virtual void vslot_00();
    ~C_vt6203EC_45C8B0();
};
MATCH_FUNC(0x45C8B0)
C_vt6203EC_45C8B0::~C_vt6203EC_45C8B0()
{
    int found;
    g_comm_handler_664520->IncrementVoteCount_426F10();
    found = 0;
    RGE_Game_World* world = g_game_6645c4->world_41C;
    if (world) {
        for (int i = 1; i < 9; i++) {
            if (state_8e4[i] == 5 || state_8e4[i] == 1 || state_8e4[i] == 4)
                continue;
            int idx = g_game_6645c4->Get_422210(i);
            if (idx <= 0)
                continue;
            RGE_Game_World* world = g_game_6645c4->world_41C;
            if (idx >= world->player_count_48)
                continue;
            RGE_Player* rec = world->players_4c[idx];
            if (!rec)
                continue;
            for (int j = 1; j < 9; j++) {
                if (state_8e4[j] == 5 || state_8e4[j] == 1 || state_8e4[j] == 4)
                    continue;
                int other = g_game_6645c4->Get_422210(j);
                if (other <= 0 || idx == other)
                    continue;
                RGE_Game_World* w2 = g_game_6645c4->world_41C;
                if (other >= w2->player_count_48)
                    continue;
                RGE_Player* rec2 = w2->players_4c[other];
                if (!rec2)
                    continue;
                if (!rec->IsSelf_4AAEE0(other) || !rec2->IsSelf_4AAEE0(idx)
                    || !rec->b154 || !rec2->b154)
                    found = 1;
            }
        }
    }
    if (!found && g_game_6645c4->screen_game_149c)
        g_game_6645c4->screen_game_149c->SetInt_4E8610(0);
    if (g_comm_handler_664520)
        g_comm_handler_664520->Clear206C_431D90();
    Destroy_4A2120(&child_800);
    Destroy_4A2120(&child_80c);
    Destroy_4A2120(&child_804);
    Destroy_4A2120(&child_808);
    for (int i = 0; i < 8; i++) {
        Destroy_4A2120(&arr_810[i]);
        Destroy_4A2120(&arr_850[i]);
        Destroy_4A2120(&arr_830[i]);
    }
    Destroy_4A2120(&list_890);
    Destroy_4A2120(&f_880);
    Destroy_4A2120(&chat_884);
    Destroy_4A2120(&f_888);
    Destroy_4A2120(&f_88c);
    Destroy_4A2120(&f_894);
    Destroy_4A2120(&btn_870);
    Destroy_4A2120(&btn_87c);
    Destroy_4A2120(&btn_874);
    Destroy_4A2120(&btn_878);
    TShape* entry = entry_898;
    if (entry) {
        entry->Dtor_51EAE0();
        sub_5F90B0(entry);
    }
}
#endif

// 0x45C880 — close: back to the game screen, drop the dialog, clear the
// comm object's vote state (0x431D90).
MATCH_FUNC(0x45C880)
void TRIBE_Dialog_Vote::Close_45C880()
{
    g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Vote System Dialog");
    if (g_comm_handler_664520)
        g_comm_handler_664520->Clear206C_431D90();
}

// The chat-edit branch body lives in an inline member helper: in the original
// its prologue pushes ebp only where it is inlined (after the a2 load), and its
// early returns all land in a helper-local epilogue that pops ebp.
inline int TRIBE_Dialog_Vote::ChatEdit_Inline_45CBA0(int a2)
{
    if (a2 != 0)
        return 1;
    TRIBE_Screen_Game* parent = (TRIBE_Screen_Game*)parent_40;
    if ((char*)((C_cluster_4B3220*)chatEdit_884)->M_4B32E0() == 0)
        return 1;
    if (((char*)((C_cluster_4B3220*)chatEdit_884)->M_4B32E0())[0] == 0)
        return 1;
    char buf[0x44];
    strcpy(buf, (char*)((C_cluster_4B3220*)chatEdit_884)->M_4B32E0());
    if (buf[0] == 0)
        return 1;
    RGE_Game_World* world = g_game_6645c4->world_41C;
    if (g_game_6645c4->slot_023(world->curr_player_94, buf) != 0)
        goto done;
    if (g_game_6645c4->Get9AA_4217C0() != 0) {
        if (g_game_6645c4->gameMode_1D8 != 5)
            g_comm_handler_664520->ChatToAll_42A6A0(buf);
    } else {
        parent->Sound_4DCB10((int)buf, 0);
    }
done:
    chatEdit_884->SetText_4B3160(g_662be0);
    return 1;
}

// 0x45CBA0 — child-notify handler for the dialog's controls: the chat edit
// returns status through the parent, the four vote buttons send one of the
// status codes (0/2/3 or the drop flow), anything else returns 1. Both branches
// live in inline member helpers: the chat helper's late push ebp/epilogue and
// the buttons helper's esi=1 register range reproduce the original's split.
inline int TRIBE_Dialog_Vote::VoteButtons_Inline_45CBA0(TPanel* who, int a2)
{
    int r = 1;
    if (who == btnAbstain_870) {
        if (a2 == r) {
            SendVote_45BF80(0);
            SetVote_45C2F0(g_comm_handler_664520->GetMe_42D470(), 0);
        }
        return r;
    }
    if (who == btnDrop_87c) {
        if (a2 == r) {
            g_comm_handler_664520->M_433500(g_comm_handler_664520->GetMe_42D470(), 2);
            g_game_6645c4->QuitGame_5B8800();
        }
        return r;
    }
    if (who == btnYes_874) {
        if (a2 == r) {
            SendVote_45BF80(2);
            SetVote_45C2F0(g_comm_handler_664520->GetMe_42D470(), 2);
        }
        return r;
    }
    if (who == btnNo_878) {
        if (a2 == r) {
            SendVote_45BF80(3);
            SetVote_45C2F0(g_comm_handler_664520->GetMe_42D470(), 3);
        }
        return r;
    }
    return r;
}

MATCH_FUNC(0x45CBA0)
int TRIBE_Dialog_Vote::Notify_45CBA0(TPanel* who, int a2, int a3, int a4)
{
    if (who) {
        if (who == chatEdit_884)
            return ChatEdit_Inline_45CBA0(a2);
        return VoteButtons_Inline_45CBA0(who, a2);
    }
    return Forward_4A1BE0(0, a2, a3, a4);
}

// Vote-row button view: the original calls its vtable slot at +0xF8 with a
// single message id (0x23BF/0x23C1/0x23C4/0x3331/0x3333).
class B45C2F0 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void F8_45C2F0(int msg);
};

// 0x45C2F0 — record a player's vote state: find the player's row, message its
// button for the new state, store state_8e4, and refresh the dialog buttons.
// The `case 4: goto vote4;` + `default: vote4:` split keeps the switch range at
// 0..4 (cmp ebp,4 / 5-entry table) while one body serves both labels.
MATCH_FUNC(0x45C2F0)
void TRIBE_Dialog_Vote::SetVote_45C2F0(int player, int state)
{
    int idx = 0;
    for (; idx < 8; idx++) {
        if (players_89c[idx] == player)
            break;
    }
    if (idx >= 8)
        return;
    if (buttons_850[idx] == 0)
        return;
    if (player < 0)
        return;

    if (g_comm_handler_664520->PlayerState_42D580(player) == 2
        && !g_game_6645c4->array_1095[player]
        && g_comm_handler_664520->Get_428AE0(player) == 0) {

        switch (state) {
        case 0:
            ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x23bf);
            break;
        case 1:
            ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x3331);
            break;
        case 2:
            ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x23c1);
            break;
        case 3:
            g_comm_handler_664520->M_433500(player, 3);
            ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x3333);
            break;
        case 4:
            goto vote4;
        default:
        vote4:
            ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x23c4);
            break;
        }
        state_8e4[player] = state;
        if (player == g_comm_handler_664520->GetMe_42D470()) {
            TButtonPanel* btn;
            switch (state) {
            case 0:
                btn = btnAbstain_870;
                break;
            case 2:
                if (player_940 == 0) {
                    char* s = g_game_6645c4->GetStringStatic_020(0x3342);
                    g_comm_handler_664520->ChatToAll_42A6A0(s);
                }
                btn = btnYes_874;
                break;
            case 3:
                btn = btnNo_878;
                break;
            default:
                btn = btnAbstain_870;
                break;
            }
            btn->SelectRadio_4AF870();
        }
        sub_4378C0(log_93c, 1, "UpdateStatus - player %d - status %d", player, state);
    } else {
        ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x3333);
        g_comm_handler_664520->M_433500(player, 2);
        state_8e4[player] = 4;
        sub_4378C0(log_93c, 1, "UpdateStatus - player %d - status %d", player, 1);
    }
}

// 0x45CD80 — draw the eight vote rows: reset the panel shape, then for each
// row with a player index set that player's palette colour and draw the entry
// shape at (x+0x32, y+row*0x1e+0x43); post-draw the panel.
MATCH_FUNC(0x45CD80)
void TRIBE_Dialog_Vote::DrawRows_45CD80()
{
    Draw_4A2F40();
    if (entry_898 == 0)
        return;
    RGE_Game_World* world = g_game_6645c4->world_41C;
    BeginDraw_28(0);
    int y = 0;
    int* p = voter_8bc;
    for (; y < 0xf0; y += 0x1e, p++) {
        int idx = *p;
        if (idx <= 0)
            continue;
        RGE_Player* player = world->players_4c[idx];
        RGE_Color_Table* pal = player->color_table_158;
        if (pal == 0)
            continue;
        sub_619860(pal->f_0C);
        entry_898->Draw_51EFF0(render_area_20, x_0c + 0x32, y_10 + y + 0x43, 0, 0);
    }
    EndDraw_2C();
}

// 0x45CE10 — while the in-game chat overlay is absent, append player a1's
// chat line to the history list; keep the list under 100 lines and, if the
// last line is the current one, scroll the view to the end.
MATCH_FUNC(0x45CE10)
void TRIBE_Dialog_Vote::AddChat_45CE10(int a1)
{
    if (g_game_6645c4->Get9A9_4217B0() != 0)
        return;
    int c = list_890->GetLineCount_4BCE40();
    int flag;
    if (c > 0 && (int)list_890->bottomLine_102 == c - 1)
        flag = 1;
    else
        flag = 0;
    if (c >= 0x64)
        list_890->RemoveLine_4BD310(0);
    list_890->WordWrapAppend_4BA810(g_chat_log_664524->GetLine_422CE0(a1), 0, 0);
    if (flag)
        list_890->Scroll_4BBF20(7, 0, 1);
}

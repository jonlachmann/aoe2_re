// C_vt6203EC — the "Vote System Dialog" (vtable 0x6203EC; scalar deleting dtor
// 0x45BDA0 lives in ui/C_TRIBE_Screen_Options.cpp). Vote bookkeeping over the
// comm object g_664520 and the debug sink 0x4378C0.
#include "Function.hpp"
#include "gfx/C_vt6203EC.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "app/S48F970Get.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_inp.hpp"
#include "ui/C_cluster_4B3220.hpp"
#include "ui/C_cluster_4AF870.hpp"
#include "ui/C_scr_game.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "game/S422D50.hpp"

extern "C" void __cdecl sub_4378C0(void* self, int level, const char* fmt, ...);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" void __cdecl sub_619860(int a1);
extern S422D50* g_664524;
extern char g_662be0[];

// Local views of the world's per-player record and its palette entry at
// +0x158, exactly as the tpnl button draw uses them.
class Pal6203EC {
public:
    char pad_c[0xc];
    int field_c;                  // +0xC palette colour
};
class P6203EC {
public:
    char pad_158[0x158];
    Pal6203EC* field_158;         // +0x158 palette record
};

// 0x45BDC0 — slot +0x64: a resign command (0x17BC/0x17BD) for player 1..8
// marks that player's vote state 4 (0x45C2F0); then the screen base handler.
MATCH_FUNC(0x45BDC0)
int C_vt6203EC::User_45BDC0(unsigned msg, int player)
{
    if ((msg == 0x17bc || msg == 0x17bd) && player > 0 && player < 9) {
        sub_4378C0(log_93c, 1, "VoteDialog handle_user_command() Player Resigned - Player %d", player);
        state_8e4[player] = 4;
        M_45C2F0(player, 4);
    }
    return M_4364F0(msg, player);
}

// 0x45BE30 — number of the eight comm players in state 2.
MATCH_FUNC(0x45BE30)
int C_vt6203EC::CountHumans_45BE30()
{
    int n = 0;
    for (int i = 0; i < 8; i++) {
        if (g_664520->M_42D580(i) == 2)
            n++;
    }
    return n;
}

// 0x45BE60 — number of seated players that can still vote: state 2, or not
// resigned (+0x04), not dropped (app +0x1095) and not flagged (0x428AE0).
WIP_FUNC(0x45BE60)
int C_vt6203EC::CountVoters_45BE60()
{
    int n = 0;
    for (int i = 0; i < 8; i++) {
        int idx = g_6645c4->Get_422210(i);
        if (idx > 0) {
            if (g_664520->M_42D580(i) == 2
                || (!((S48F970Get*)g_6645c4->field_41c->players_4c[idx])->Get_48F970()
                    && !g_6645c4->array_1095[i] && !g_664520->Get_428AE0(i)))
                n++;
        }
    }
    return n;
}

// 0x45BEE0 — recommend dropping player when both the dialog and the
// player's last message are over a minute old and the player is in state 2.
WIP_FUNC(0x45BEE0)
int C_vt6203EC::DropRecommended_45BEE0(int player)
{
    if (timeGetTime() - created_8dc > 60000
        && timeGetTime() - g_664520->time_1344[player] > 60000
        && g_664520->M_42D580(player) == 2) {
        sub_4378C0(log_93c, 1, "getDropRecommended() = TRUE - Player %d", player);
        sub_4378C0(log_93c, 1, "  mCreationTime %ld, timeGetTime() %ld", created_8dc, timeGetTime());
        return 1;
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
void C_vt6203EC::SendVote_45BF80(int status)
{
    T45BF80Msg m;
    m.type = 0x38;
    m.status = status;
    m.player = player_940;
    g_664520->M_431D60((char*)&m);
    sub_4378C0(log_93c, 1, "VoteDialog sendVoteMessage - status %d", status);
}

// 0x45C6E0 — game-can-save status: returns 0 while any of the eight opponent
// slots (state_8e4[1..8]) is 0/2/5; otherwise logs, fills the caller's name
// buffer (from name_944, or the 0x26E2 status string), writes field_a48 to the
// out slot and returns 1.
MATCH_FUNC(0x45C6E0)
int C_vt6203EC::M_45C6E0(char* buffer, int* out)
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
        g_664520->M_426F50(buffer, g_6645c4->slot08_41C900(0x26e2), 1);
    }
    *out = field_a48;
    return 1;
}

// 0x45C790 — host-or-candidate test: when the first comm player equals this
// player, or when the drop-recommended scan ends on this player, log and
// return 1; otherwise 0.
MATCH_FUNC(0x45C790)
int C_vt6203EC::IsHostOrCandidate_45C790()
{
    int rec = -1;
    int h = g_664520->M_42FBC0();
    if (h == g_664520->M_42D470()) {
        sub_4378C0(log_93c, 1, "UpdateStatus - IAmHostOrHostCanidate returns TRUE");
        return 1;
    }
    for (int i = 0; i < 9; i++) {
        if (g_664520->M_42FBC0() == i) {
            int j = i;
            for (; j < 9; j++) {
                if (g_664520->M_42D580(j) == 2 && !DropRecommended_45BEE0(j))
                    rec = j;
            }
            if (j == 9) {
                j = 0;
                if (i > 0) {
                    for (; j < i; j++) {
                        if (g_664520->M_42D580(j) == 2 && !DropRecommended_45BEE0(j))
                            rec = j;
                    }
                }
            }
        }
    }
    if (rec == g_664520->M_42D470()) {
        sub_4378C0(log_93c, 1, "UpdateStatus - IAmHostOrHostCanidate returns TRUE");
        return 1;
    }
    return 0;
}

// 0x45C880 — close: back to the game screen, drop the dialog, clear the
// comm object's vote state (0x431D90).
MATCH_FUNC(0x45C880)
void C_vt6203EC::Close_45C880()
{
    g_66EA48.M_49F770("Game Screen", 0);
    g_66EA48.M_49F960("Vote System Dialog");
    if (g_664520)
        g_664520->Clear206C_431D90();
}

// The chat-edit branch body lives in an inline member helper: in the original
// its prologue pushes ebp only where it is inlined (after the a2 load), and its
// early returns all land in a helper-local epilogue that pops ebp.
inline int C_vt6203EC::ChatEdit_Inline_45CBA0(int a2)
{
    if (a2 != 0)
        return 1;
    C_scr_game* parent = (C_scr_game*)field_40;
    if ((char*)((C_cluster_4B3220*)chatEdit_884)->M_4B32E0() == 0)
        return 1;
    if (((char*)((C_cluster_4B3220*)chatEdit_884)->M_4B32E0())[0] == 0)
        return 1;
    char buf[0x44];
    strcpy(buf, (char*)((C_cluster_4B3220*)chatEdit_884)->M_4B32E0());
    if (buf[0] == 0)
        return 1;
    C_vt62D238* world = g_6645c4->field_41c;
    if (g_6645c4->slot_023(world->curr_player_94, buf) != 0)
        goto done;
    if (g_6645c4->Get9A9_4217B0() != 0) {
        if (g_6645c4->field_1D8 != 5)
            g_664520->M_42A6A0(buf);
    } else {
        parent->Sound_4DCB10((int)buf, 0);
    }
done:
    ((C_pnl_inp*)chatEdit_884)->M_4B3160(g_662be0);
    return 1;
}

// 0x45CBA0 — child-notify handler for the dialog's controls: the chat edit
// returns status through the parent, the four vote buttons send one of the
// status codes (0/2/3 or the drop flow), anything else returns 1.
// PARKED: the chat-edit inline helper reproduced the original's late push ebp
// and block-local epilogue byte for byte. The buttons region still differs only
// in register allocation: the original keeps `r = 1` in esi (an outer range
// that pushes esi in the prologue), ours constant-folds 1 to immediates and
// pushes esi late in the helper (ours 480 vs 475; 5 bytes of pop/push esi).
WIP_FUNC(0x45CBA0)
int C_vt6203EC::M_45CBA0(C_vt621F6C* who, int a2, int a3, int a4)
{
    if (who) {
        if (who == (C_vt621F6C*)chatEdit_884)
            return ChatEdit_Inline_45CBA0(a2);

        int r = 1;
        if (who == (C_vt621F6C*)btnAbstain_870) {
            if (a2 == r) {
                SendVote_45BF80(0);
                M_45C2F0(g_664520->M_42D470(), 0);
            }
            return r;
        }
        if (who == (C_vt621F6C*)btnDrop_87c) {
            if (a2 == r) {
                g_664520->M_433500(g_664520->M_42D470(), 2);
                g_6645c4->M_5B8800();
            }
            return r;
        }
        if (who == (C_vt621F6C*)btnYes_874) {
            if (a2 == r) {
                SendVote_45BF80(2);
                M_45C2F0(g_664520->M_42D470(), 2);
            }
            return r;
        }
        if (who == (C_vt621F6C*)btnNo_878) {
            if (a2 == r) {
                SendVote_45BF80(3);
                M_45C2F0(g_664520->M_42D470(), 3);
            }
            return r;
        }
        return r;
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
void C_vt6203EC::M_45C2F0(int player, int state)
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

    if (g_664520->M_42D580(player) == 2
        && !g_6645c4->array_1095[player]
        && g_664520->Get_428AE0(player) == 0) {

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
            g_664520->M_433500(player, 3);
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
        if (player == g_664520->M_42D470()) {
            C_pnl_btn* btn;
            switch (state) {
            case 0:
                btn = btnAbstain_870;
                break;
            case 2:
                if (player_940 == 0) {
                    char* s = g_6645c4->slot08_41C900(0x3342);
                    g_664520->M_42A6A0(s);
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
            ((C_cluster_4AF870*)btn)->M_4AF870();
        }
        sub_4378C0(log_93c, 1, "UpdateStatus - player %d - status %d", player, state);
    } else {
        ((B45C2F0*)buttons_850[idx])->F8_45C2F0(0x3333);
        g_664520->M_433500(player, 2);
        state_8e4[player] = 4;
        sub_4378C0(log_93c, 1, "UpdateStatus - player %d - status %d", player, 1);
    }
}

// 0x45CD80 — draw the eight vote rows: reset the panel shape, then for each
// row with a player index set that player's palette colour and draw the entry
// shape at (x+0x32, y+row*0x1e+0x43); post-draw the panel.
MATCH_FUNC(0x45CD80)
void C_vt6203EC::M_45CD80()
{
    Draw_4A2F40();
    if (entry_898 == 0)
        return;
    C_vt62D238* world = g_6645c4->field_41c;
    slot_10(0);
    int y = 0;
    int* p = voter_8bc;
    for (; y < 0xf0; y += 0x1e, p++) {
        int idx = *p;
        if (idx <= 0)
            continue;
        P6203EC* player = (P6203EC*)world->players_4c[idx];
        Pal6203EC* pal = player->field_158;
        if (pal == 0)
            continue;
        sub_619860(pal->field_c);
        entry_898->Draw_51EFF0(field_20, field_0c + 0x32, field_10 + y + 0x43, 0, 0);
    }
    slot_11();
}

// 0x45CE10 — while the in-game chat overlay is absent, append player a1's
// chat line to the history list; keep the list under 100 lines and, if the
// last line is the current one, scroll the view to the end.
MATCH_FUNC(0x45CE10)
void C_vt6203EC::M_45CE10(int a1)
{
    if (g_6645c4->Get9A9_4217B0() != 0)
        return;
    int c = list_890->M_4BCE40();
    int flag;
    if (c > 0 && (int)list_890->field_102 == c - 1)
        flag = 1;
    else
        flag = 0;
    if (c >= 0x64)
        list_890->M_4BD310(0);
    list_890->M_4BA810(g_664524->M_422CE0(a1), 0, 0);
    if (flag)
        list_890->M_4BBF20(7, 0, 1);
}

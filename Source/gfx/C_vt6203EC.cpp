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

extern "C" void __cdecl sub_4378C0(void* self, int level, const char* fmt, ...);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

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

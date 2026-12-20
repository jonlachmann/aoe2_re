#include "Function.hpp"
#include "ui/C_vt622368.hpp"
#include "ui/S4ACC84.hpp"

// 0x4ACB80 — reset-slot one: only when the +0xA2 gate is clear.
MATCH_FUNC(0x4ACB80)
void C_vt622368::SetOne_4ACB80()
{
    if (b_a2 == 0)
        SetState_4AACE0(1);
}

// 0x4ACBA0 — reset-slot two: only when the +0xA2 gate is clear.
MATCH_FUNC(0x4ACBA0)
void C_vt622368::SetTwo_4ACBA0()
{
    if (b_a2 == 0)
        SetState_4AACE0(2);
}

// Local view of the +0x8C world for the 4ACBC0/4ACC80 scans.
#include "engine-late/C_vt62D238.hpp"   // folded: S4ACC60World

// 0x4ACBC0 — reset slot one on this player, then per other player: slot one
// when both sides are valid (+0x154) and neither holds the other in its +0xD4
// table, else slot two.
MATCH_FUNC(0x4ACBC0)
void C_vt622368::M_4ACBC0()
{
    SetOne_4ACB80();
    for (int i = 1; i < world_8c->player_count_48; i++) {
        if (i == player_id)
            continue;
        if (b154 != 0 && Stance_4AD440(i) == 0 &&
            world_8c->players_4c[i]->Stance_4AD440(player_id) == 0 &&
            world_8c->players_4c[i]->b154 != 0)
            world_8c->players_4c[i]->SetOne_4ACB80();
        else
            world_8c->players_4c[i]->SetTwo_4ACBA0();
    }
}

// 0x4ACC60 — clear gate -> the +0x84 score subobject's 0x5D17D0 state query;
// gate value 2 reports true without the query.
MATCH_FUNC(0x4ACC60)
bool C_vt622368::Check_4ACC60()
{
    if (b_a2 != 2)
        return ((S4ACC84*)score_84)->Check_5D17D0();
    return true;
}

// 0x4ACC80 — reset/scan gate: with +0xA2 == 2 or a <=1 player count it returns
// the true flag untouched; otherwise it zeroes `out` and scans players 1..count-1,
// failing when a player with a zero +0xD4 byte also reports nonzero through
// 4AD440(player_id) or a zero +0x154 flag; `start` preserves the caller's `*out`
// so only an unchanged counter returns true. The `o` copy of `out` frees the
// argument home for `ret` (original keeps ret at [esp+0x14]).
MATCH_FUNC(0x4ACC80)
char C_vt622368::M_4ACC80(int* out)
{
    int start = *out;
    int* o = out;
    char ret = 1;
    if (b_a2 != 2) {
        *o = 0;
        for (int i = 1; i < world_8c->player_count_48; i++) {
            if (diplomacy[i] == 0 &&
                (world_8c->players_4c[i]->Stance_4AD440(player_id) != 0 ||
                 world_8c->players_4c[i]->b154 == 0)) {
                ret = 0;
                break;
            }
            (*o)++;
        }
    }
    if (start >= 0 && *o != start)
        return 0;
    return ret;
}

// 0x4AD420/0x4AD430 — set/get the +0x154 per-player valid flag byte.
MATCH_FUNC(0x4AD420)
void C_vt622368::ResetStance_4AD420(char v)
{
    b154 = v;
}

MATCH_FUNC(0x4AD430)
unsigned char C_vt622368::Valid_4AD430()
{
    return b154;
}

// 0x4AD440 — byte table at +0xD4 indexed by the index argument.
MATCH_FUNC(0x4AD440)
char C_vt622368::Stance_4AD440(int index)
{
    char* base = (char*)diplomacy;
    return base[index];
}

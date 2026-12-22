// 0x43A0A0 — TSyncChecker dword setter (+0x10); the class-map cluster
// "C_cluster_43A0A0" is the 0x7F4 TSyncChecker object (0x425650 calls it and
// 0x43A090 on the same +0x15FC pointer).
#include "Sc439CB0.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"
#include "game/C_global_66451C.hpp"

// Folded accessors (defined elsewhere under these names).
#include "app/S48F970Get.hpp"   // 0x48F970 return +4
// world map_34 flag

#define G439 ((TRIBE_Game*)ADDR(g_game_6645c4))

// 0x439F40 — periodic sync tick: once now passes the +0x08 deadline (advanced
// by the +0x34 interval) gather the player totals and state bits and hand
// them to 0x439D70 and the comm object's checksum sender (0x42AB80).
// WIP: register roles only. The original keeps t (world time) in the stack
// slot and gives ebp to n (0x43A300 result), reloading t into ebp for the
// final pushes; ours keeps t in ebp throughout and spills n. The shared zero
// register (ebx, later u) and frame now match. Tried: c/b/a order, u=0 at
// the top, field_8 + field_34 order; permute.py --climb 6: no exact form.
// W5-02: parked again (same diagnosis, no newer lesson applied).
// Matched with Scripts/permute (moved unsigned u = 0 after guard/nextCheck update; rejected candidate that moved nextCheck update above early returns).
MATCH_FUNC(0x439F40)
int TSyncChecker::Tick_439F40(unsigned now)
{
    unsigned t = 0;
    if (!enabled_24)
        return 0;
    RGE_Game_World* w = G439->world_41C;
    if (w)
        t = w->world_time_10;
    if (now < (unsigned)nextCheck_8)
        return 0;
    nextCheck_8 = nextCheck_8 + interval_34;
    unsigned u = 0;
    int c = 0;
    int b = 0;
    int a = 0;
    G439->SumPlayers_421DB0(&c, &b, &a);
    int bits = StateBits_43A1F0();
    int n = SumPlayers_43A300();
    bits |= ((G439->Get9AE_421800() << 15) | n) << 16;
    bits |= G439->Get9B4_421850() << 30;
    w = G439->world_41C;
    if (w)
        u = w->field_8 + t;
    AddRecord_439D70(comm_0->GetMe_42D470(), t, now, field_28, u, c, b, a, bits);
    comm_0->SendChecksum_42AB80(t, field_28, u, c, b, a, bits);
    return 1;
}

// 0x43A070..0x43A0B0 — dword setters (+0x28, +0x0C, +0x10, +0x14) and the
// empty nine-argument hook 0x43A080 (same shape as 0x439D70).
MATCH_FUNC(0x43A070)
void TSyncChecker::SetInt_43A070(int v)
{
    field_28 = v;
}

MATCH_FUNC(0x43A080)
void TSyncChecker::Nop_43A080(int, int, int, int, int, int, int, int, int)
{
}

MATCH_FUNC(0x43A090)
void TSyncChecker::SetInt_43A090(int v)
{
    field_c = v;
}

MATCH_FUNC(0x43A0A0)
void TSyncChecker::SetInt_43A0A0(int v)
{
    field_10 = v;
}

MATCH_FUNC(0x43A0B0)
void TSyncChecker::SetInt_43A0B0(int v)
{
    field_14 = v;
}

// 0x43A0C0 — find record (id, turn) in 1..0x36, then count the other
// players' records for the same turn whose seven values agree / differ, and
// the players in state 2 (dropped). 0 when agree + differ < dropped - 1, else
// whether the differing records outnumber the agreeing ones.
// WIP: the original keeps a third counter at [esp+0xC] that is zeroed and
// read but never incremented (agree [+0x10], differ [+0x14]); as a scalar
// VC6 folds it to 0, as int[3] or a struct the array lands above the spills
// (or is folded), volatile breaks the loads. The inner loop also keeps its
// count in memory and field_20 in eax (ours spills field_20). Park.
// W5-02: three scalars with their address taken by an empty inline helper:
// no better (74 lines; differ stays in a register, frame 0x18).
// 2026-12-21 (wave 4, 40): reading the never-incremented counter through a pointer to it (array or
// scalar, at the top or at the final test) still folds it to 0 (40-42).
// 2026-12-21 wave 5 (40 -> 34): the search loop's exit test at the top of an endless for (the
// rotated guard and the not-found return as in the original). Left: the never-incremented counter.
// 2026-12-21 wave 6 (34 -> 19): LOGIC FIX. There is no never-incremented counter: the original
// counts agree ([esp+0xC], all seven equal), differ ([+0x10]) and dropped players ([+0x14], state 2)
// separately; ours had added the dropped players to differ and kept a dead third counter. Three
// scalars zeroed differ/agree/dropped (the original's store order). Left: the inner loop keeps its
// down-count in a register and spills the +0x20 value (orig: count in memory, +0x20 in eax).
// 2026-12-21 wave 6 (19): prioscan best 14 (the loop counter temp to the top, #0 down); a pointer walk with a
// named down-count 71; unsigned/<=/function-scope j, v20 first: 19..65.
WIP_FUNC(0x43A0C0)
int TSyncChecker::Compare_43A0C0(int id, int turn)
{
    int agree, differ, dropped;
    differ = 0;
    agree = 0;
    dropped = 0;
    for (unsigned i = 1; ; i++)
    {
        if (i > 0x36)
            return 0;
        if (recs_38[i].player_0 == id && recs_38[i].field_8 == turn)
        {
            int v4 = recs_38[i].field_4;
            int vc = recs_38[i].field_c;
            int v10 = recs_38[i].field_10;
            int v14 = recs_38[i].field_14;
            int v18 = recs_38[i].field_18;
            int v1c = recs_38[i].field_1c;
            int v20 = recs_38[i].field_20;
            for (int j = 1; j < 0x37; j++)
            {
                if (recs_38[j].player_0 != id && recs_38[j].field_8 == turn)
                {
                    if (v4 == recs_38[j].field_4 && vc == recs_38[j].field_c
                        && v10 == recs_38[j].field_10 && v14 == recs_38[j].field_14
                        && v18 == recs_38[j].field_18 && v1c == recs_38[j].field_1c
                        && v20 == recs_38[j].field_20)
                        agree++;
                    else
                        differ++;
                }
            }
            for (int p = 1; p <= 9; p++)
            {
                if (comm_0->PlayerState_42D580(p) == 2)
                    dropped++;
            }
            if (agree + differ < dropped - 1)
                return 0;
            return differ > agree;
        }
    }
}

// 0x43A1F0 — two state bits per player slot 1..8 (bit pair 2*(p-1)):
// skipped for empty slots and players whose 0x48F970 flag is set; the local
// player (comm +0x10E0) reports the world map flags, a set +0x1095 byte
// reports 2, others the game object's slot +0x6C/+0x70 flags.
// The bit-pair shift is VC6's strength-reduced (p-1)*2 (ebp, also the loop
// test); the +0x1095 case is v = 2 through the shared or-tail.
MATCH_FUNC(0x43A1F0)
int TSyncChecker::StateBits_43A1F0()
{
    int mask = 0;
    for (int p = 1; p < 9; p++)
    {
        int idx = G439->Get_422210(p);
        if (idx != 0)
        {
            if (idx > 0)
            {
                RGE_Game_World* w = G439->world_41C;
                if (idx < w->player_count_48 && w->players_4c[idx]
                    && ((S48F970Get*)w->players_4c[idx])->Get_48F970())
                    continue;
            }
            int v;
            if (p == comm_0->me_10e0)
            {
                RGE_Game_World* w = G439->world_41C;
                v = (unsigned char)w->Explored_5EA3F0() | ((unsigned char)w->AllVisible_5EA3D0() << 1);
            }
            else if (G439->array_1095[p])
            {
                v = 2;
            }
            else
            {
                unsigned char hi = G439->slot_027();
                v = (unsigned char)G439->slot_028() | (hi << 1);
            }
            mask |= v << ((p - 1) * 2);
        }
    }
    return mask;
}

// 0x43A300 — sum the 0x422210 values of player slots 1..8, skipping empty
// slots and players whose 0x48F970 flag is set; the local player (comm
// +0x10E0) contributes the world's +0x94 instead.
MATCH_FUNC(0x43A300)
int TSyncChecker::SumPlayers_43A300()
{
    int sum = 0;
    for (int p = 1; p < 9; p++)
    {
        int idx = G439->Get_422210(p);
        if (idx == 0)
            continue;
        if (idx > 0)
        {
            RGE_Game_World* w = G439->world_41C;
            if (idx < w->player_count_48 && w->players_4c[idx]
                && ((S48F970Get*)w->players_4c[idx])->Get_48F970())
                continue;
        }
        int v;
        if (p == comm_0->me_10e0)
            v = G439->world_41C->curr_player_94;
        else
            v = G439->Get_422210(p);
        sum += v;
    }
    return sum;
}

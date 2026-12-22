// C_cluster_54D2C0 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x54D820 — AI rule player-group expander: group -101..-111 calls
// fn(player, a, b) for the first matching player, -201..-205 for every
// matching one (players 1..count-1 of the world at g_world_7409f4; stance is the
// AI player's 0x4AD440 diplomacy byte: 0 ally, 1 neutral, 3 enemy).
#ifndef MATCHED_NATIVE
#include "ui/C_vt622368.hpp"   // folded: T54D820Player
#include "engine-late/C_vt62D238.hpp"   // folded: T54D820World
extern RGE_Player* g_player_7409ec;
extern RGE_Game_World* g_world_7409f4;
typedef void (__cdecl* T54D2C0Fn)(int player, int a);
// 0x54D2C0 — two-argument twin of 0x54D820 below: fn(player, a) for the
// first (-101..-111) or every (-201..-205) matching player.
// Two-test first-match loops carry an explicit latch (`if (++i >= n) break;`),
// which gives the original's `jge <exit>; jmp top` tails (as 0x54D820).
MATCH_FUNC(0x54D2C0)
void __cdecl sub_54D2C0(int group, T54D2C0Fn fn, int a)
{
    int i;
    switch (group) {
    case -101:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (g_player_7409ec->player_id != i && g_player_7409ec->Stance_4AD440(i) == 0) {
                fn(i, a);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -102:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_world_7409f4->players_4c[i]->Get_48F970()) {
                fn(i, a);
                return;
            }
        break;
    case -103:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (g_player_7409ec->player_id != i && g_world_7409f4->players_4c[i]->Get_48F970()
                && g_player_7409ec->Stance_4AD440(i) == 0) {
                fn(i, a);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -104:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (g_world_7409f4->players_4c[i]->Get_48F970() && g_player_7409ec->Stance_4AD440(i) == 3) {
                fn(i, a);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -105:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (g_world_7409f4->players_4c[i]->Get_48F970() && g_player_7409ec->Stance_4AD440(i) == 1) {
                fn(i, a);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -106:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_player_7409ec->Stance_4AD440(i) == 3) {
                fn(i, a);
                return;
            }
        break;
    case -107:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (!g_world_7409f4->players_4c[i]->Get_48F970()) {
                fn(i, a);
                return;
            }
        break;
    case -108:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (g_player_7409ec->player_id != i && !g_world_7409f4->players_4c[i]->Get_48F970()
                && g_player_7409ec->Stance_4AD440(i) == 0) {
                fn(i, a);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -109:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (!g_world_7409f4->players_4c[i]->Get_48F970() && g_player_7409ec->Stance_4AD440(i) == 3) {
                fn(i, a);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -110:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (!g_world_7409f4->players_4c[i]->Get_48F970() && g_player_7409ec->Stance_4AD440(i) == 1) {
                fn(i, a);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -111:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_player_7409ec->Stance_4AD440(i) == 1) {
                fn(i, a);
                return;
            }
        break;
    case -201:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_player_7409ec->player_id != i && g_player_7409ec->Stance_4AD440(i) == 0)
                fn(i, a);
        break;
    case -202:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_world_7409f4->players_4c[i]->Get_48F970())
                fn(i, a);
        break;
    case -203:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_player_7409ec->Stance_4AD440(i) == 3)
                fn(i, a);
        break;
    case -204:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (!g_world_7409f4->players_4c[i]->Get_48F970())
                fn(i, a);
        break;
    case -205:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_player_7409ec->Stance_4AD440(i) == 1)
                fn(i, a);
        break;
    }
}

typedef void (__cdecl* T54D820Fn)(int player, int a, int b);
// The first-match loops with two or more tests (-101, -103..-105, -108..-110)
// end `jge <shared exit>; jmp top` in the original: written with an explicit
// latch `if (++i >= n) break;` at the end of the body (single-test loops keep
// the plain for and its `jl top` + duplicated epilogue).
MATCH_FUNC(0x54D820)
void __cdecl sub_54D820(int group, T54D820Fn fn, int a, int b)
{
    int i;
    switch (group) {
    case -101:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (g_player_7409ec->player_id != i && g_player_7409ec->Stance_4AD440(i) == 0) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -102:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_world_7409f4->players_4c[i]->Get_48F970()) {
                fn(i, a, b);
                return;
            }
        break;
    case -103:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (g_player_7409ec->player_id != i && g_world_7409f4->players_4c[i]->Get_48F970()
                && g_player_7409ec->Stance_4AD440(i) == 0) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -104:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (g_world_7409f4->players_4c[i]->Get_48F970() && g_player_7409ec->Stance_4AD440(i) == 3) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -105:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (g_world_7409f4->players_4c[i]->Get_48F970() && g_player_7409ec->Stance_4AD440(i) == 1) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -106:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_player_7409ec->Stance_4AD440(i) == 3) {
                fn(i, a, b);
                return;
            }
        break;
    case -107:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (!g_world_7409f4->players_4c[i]->Get_48F970()) {
                fn(i, a, b);
                return;
            }
        break;
    case -108:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (g_player_7409ec->player_id != i && !g_world_7409f4->players_4c[i]->Get_48F970()
                && g_player_7409ec->Stance_4AD440(i) == 0) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -109:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (!g_world_7409f4->players_4c[i]->Get_48F970() && g_player_7409ec->Stance_4AD440(i) == 3) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -110:
        for (i = 1; i < g_world_7409f4->player_count_48; ) {
            if (!g_world_7409f4->players_4c[i]->Get_48F970() && g_player_7409ec->Stance_4AD440(i) == 1) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_world_7409f4->player_count_48)
                break;
        }
        break;
    case -111:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_player_7409ec->Stance_4AD440(i) == 1) {
                fn(i, a, b);
                return;
            }
        break;
    case -201:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_player_7409ec->player_id != i && g_player_7409ec->Stance_4AD440(i) == 0)
                fn(i, a, b);
        break;
    case -202:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_world_7409f4->players_4c[i]->Get_48F970())
                fn(i, a, b);
        break;
    case -203:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_player_7409ec->Stance_4AD440(i) == 3)
                fn(i, a, b);
        break;
    case -204:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (!g_world_7409f4->players_4c[i]->Get_48F970())
                fn(i, a, b);
        break;
    case -205:
        for (i = 1; i < g_world_7409f4->player_count_48; i++)
            if (g_player_7409ec->Stance_4AD440(i) == 1)
                fn(i, a, b);
        break;
    }
}
#endif

#include "globals.hpp"
MATCH_FUNC(0x54DDE0)
void Zero_54DDE0(int unused, int index)
{
    if (index >= 0 && index < 0x100)
        g_741758[index] = 0;
}

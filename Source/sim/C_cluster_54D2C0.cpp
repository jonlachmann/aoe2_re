// C_cluster_54D2C0 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x54D820 — AI rule player-group expander: group -101..-111 calls
// fn(player, a, b) for the first matching player, -201..-205 for every
// matching one (players 1..count-1 of the world at g_7409F4; stance is the
// AI player's 0x4AD440 diplomacy byte: 0 ally, 1 neutral, 3 enemy).
#ifndef MATCHED_NATIVE
class T54D820Player {
public:
    int Get_48F970();
    char Stance_4AD440(int player);
    char pad_00[0x9c];
    int id_9c;                    // +0x9C
};
class T54D820World {
public:
    char pad_00[0x48];
    short count_48;               // +0x48
    short pad_4a;
    T54D820Player** players_4c;   // +0x4C
};
extern T54D820Player* g_7409EC;
extern T54D820World* g_7409F4;
typedef void (__cdecl* T54D2C0Fn)(int player, int a);
// 0x54D2C0 — two-argument twin of 0x54D820 below: fn(player, a) for the
// first (-101..-111) or every (-201..-205) matching player.
// WIP: same loop-layout diff as 0x54D820 (1376 vs 1199 bytes): two-test
// first-match loops end `jge <exit>; jmp top` in the original.
WIP_FUNC(0x54D2C0)
void __cdecl sub_54D2C0(int group, T54D2C0Fn fn, int a)
{
    int i;
    switch (group) {
    case -101:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->id_9c != i && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a);
                return;
            }
        break;
    case -102:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409F4->players_4c[i]->Get_48F970()) {
                fn(i, a);
                return;
            }
        break;
    case -103:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->id_9c != i && g_7409F4->players_4c[i]->Get_48F970()
                && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a);
                return;
            }
        break;
    case -104:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409F4->players_4c[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a);
                return;
            }
        break;
    case -105:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409F4->players_4c[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a);
                return;
            }
        break;
    case -106:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a);
                return;
            }
        break;
    case -107:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (!g_7409F4->players_4c[i]->Get_48F970()) {
                fn(i, a);
                return;
            }
        break;
    case -108:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->id_9c != i && !g_7409F4->players_4c[i]->Get_48F970()
                && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a);
                return;
            }
        break;
    case -109:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (!g_7409F4->players_4c[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a);
                return;
            }
        break;
    case -110:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (!g_7409F4->players_4c[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a);
                return;
            }
        break;
    case -111:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a);
                return;
            }
        break;
    case -201:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->id_9c != i && g_7409EC->Stance_4AD440(i) == 0)
                fn(i, a);
        break;
    case -202:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409F4->players_4c[i]->Get_48F970())
                fn(i, a);
        break;
    case -203:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 3)
                fn(i, a);
        break;
    case -204:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (!g_7409F4->players_4c[i]->Get_48F970())
                fn(i, a);
        break;
    case -205:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 1)
                fn(i, a);
        break;
    }
}

typedef void (__cdecl* T54D820Fn)(int player, int a, int b);
// WIP: only loop layout differs (1472 vs 1295 bytes): the original's
// first-match loops with two tests (-101, -103..-105, -108..-110) end
// `jge <shared exit>; jmp top`, ours `jl top` + a duplicated epilogue
// (single-test loops duplicate in both). Case order, found-block merging and
// registers match. Tried nested ifs, continue guards, return vs break, a
// preceding function in the TU: no change. Bucket LAYOUT.
WIP_FUNC(0x54D820)
void __cdecl sub_54D820(int group, T54D820Fn fn, int a, int b)
{
    int i;
    switch (group) {
    case -101:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->id_9c != i && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a, b);
                return;
            }
        break;
    case -102:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409F4->players_4c[i]->Get_48F970()) {
                fn(i, a, b);
                return;
            }
        break;
    case -103:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->id_9c != i && g_7409F4->players_4c[i]->Get_48F970()
                && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a, b);
                return;
            }
        break;
    case -104:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409F4->players_4c[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a, b);
                return;
            }
        break;
    case -105:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409F4->players_4c[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a, b);
                return;
            }
        break;
    case -106:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a, b);
                return;
            }
        break;
    case -107:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (!g_7409F4->players_4c[i]->Get_48F970()) {
                fn(i, a, b);
                return;
            }
        break;
    case -108:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->id_9c != i && !g_7409F4->players_4c[i]->Get_48F970()
                && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a, b);
                return;
            }
        break;
    case -109:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (!g_7409F4->players_4c[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a, b);
                return;
            }
        break;
    case -110:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (!g_7409F4->players_4c[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a, b);
                return;
            }
        break;
    case -111:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a, b);
                return;
            }
        break;
    case -201:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->id_9c != i && g_7409EC->Stance_4AD440(i) == 0)
                fn(i, a, b);
        break;
    case -202:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409F4->players_4c[i]->Get_48F970())
                fn(i, a, b);
        break;
    case -203:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 3)
                fn(i, a, b);
        break;
    case -204:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (!g_7409F4->players_4c[i]->Get_48F970())
                fn(i, a, b);
        break;
    case -205:
        for (i = 1; i < g_7409F4->count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 1)
                fn(i, a, b);
        break;
    }
}
#endif

extern int g_741758[];
MATCH_FUNC(0x54DDE0)
void Zero_54DDE0(int unused, int index)
{
    if (index >= 0 && index < 0x100)
        g_741758[index] = 0;
}

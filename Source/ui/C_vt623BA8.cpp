// TRIBE_RMM_Script_Module — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt623BA8.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x4CBD80 — tail-call forwarder to 0x4C5640.
extern void sub_4C5640();

// 0x4CBD40 — two-argument constructor wrapper installing vtable 0x623BA8.
extern char g_vt_623BA8;
class Tc4C5540 {
public:
    void Other_4C5540(int a1, int a2);
};
MATCH_FUNC(0x4CBD40)
TRIBE_RMM_Script_Module* TRIBE_RMM_Script_Module::Init_4CBD40(int a1, int a2)
{
    ((Tc4C5540*)this)->Other_4C5540(a1, a2);
    *(void**)this = &g_vt_623BA8;
    return this;
}

class Td4cbd80 {
public:
    void Other_4cbd80();
};
MATCH_FUNC(0x4CBD60)
TRIBE_RMM_Script_Module* TRIBE_RMM_Script_Module::D_4CBD60(int flags)
{
    ((Td4cbd80*)this)->Other_4cbd80();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4CBD80)
void __cdecl sub_4CBD80()
{
    sub_4C5640();
}

// 0x4CBD90 — derived RMS script setup (overrides 0x4C65B0): run the base,
// then #define the game-setting labels: map size (strings 0x21FC..0x2201 by
// 0x5BAD70), 0x2202 unless 0x5BB0F0, then 0x2208 / 0x2203 / the 0x5BB110
// victory label (1 -> 0x2206, 2 -> 0x2205, 3 -> 0x2204, else 0x2207).
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
MATCH_FUNC(0x4CBD90)
void TRIBE_RMM_Script_Module::DefineCommands_4CBD90()
{
    DefineCommands_4C65B0();
    switch (g_game_6645c4->Get_5BAD70())
    {
    case 0: DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x21fc), 1, 0, 0, 0, 0, 0); break;
    case 1: DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x21fd), 1, 0, 0, 0, 0, 0); break;
    case 2: DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x21fe), 1, 0, 0, 0, 0, 0); break;
    case 3: DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x21ff), 1, 0, 0, 0, 0, 0); break;
    case 4: DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x2200), 1, 0, 0, 0, 0, 0); break;
    case 5: DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x2201), 1, 0, 0, 0, 0, 0); break;
    }
    if (!g_game_6645c4->Get_5BB0F0())
        DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x2202), 1, 0, 0, 0, 0, 0);
    if (g_game_6645c4->Get_5BB150())
        DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x2208), 1, 0, 0, 0, 0, 0);
    else if (g_game_6645c4->Get_5BB140())
        DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x2203), 1, 0, 0, 0, 0, 0);
    else
    {
        switch (g_game_6645c4->Get_5BB110())
        {
        case 1: DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x2206), 1, 0, 0, 0, 0, 0); break;
        case 2: DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x2205), 1, 0, 0, 0, 0, 0); break;
        case 3: DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x2204), 1, 0, 0, 0, 0, 0); break;
        default: DefineLabel_4C7540(g_game_6645c4->GetStringStatic_020(0x2207), 1, 0, 0, 0, 0, 0); break;
        }
    }
}

// 0x4CBFC0 — slot +0x08 override: place the player lands. Walks the ally
// matrix (results unused), then defers to the base 0x4C6240 when 0x5BB0F0 is
// set. Otherwise as the base, but players go round the ring grouped by team:
// for each of the 8 teams in random order, every player that is allied with
// it (or is it) gets its lands placed in turn, each with a random jitter of
// +-step/players/2 along the ring, and the side positions get an extra
// margin plus a random +-margin/2 offset across the side.
extern int __cdecl rand_5FCA45();
// WIP (56 diff lines, every one inside the first loop; the rest only shifts
// by 4): the original keeps top_24 in ebx (`bottom - top + (-2b)` into ecx)
// and reloads left_20/base for `left + base` (spilled to [esp+0x24]); ours
// CSEs left_20 into ebx and computes `(-2b - top) + bottom` in eax. In
// ralog the left_20 CSE (prio 54) beats the top_24 one (40). Not moved by:
// expression spellings/shared vs own vs inline locals (324 combos), compare
// operand order, a land pointer local, players++ position, declaration
// order, SymPad 0..63. The `int full = half + half` local is what keeps the
// original's `add eax,eax; imul ecx,eax` for the ring start (the folded
// `rand * (2*half)` otherwise becomes `imul; shl`).
WIP_FUNC(0x4CBFC0)
char TRIBE_RMM_Script_Module::PlaceLands_4CBFC0()
{
    int order[8];
    char used[100];
    int ring[99];
    int i;
    int k;
    int m;
    for (i = 1; i < world_140->player_count_48; i++) {
        for (k = 1; k < i; k++) {
            if (world_140->players_4c[i]->IsSelf_4AAEE0(k))
                break;
        }
    }
    if (g_game_6645c4->Get_5BB0F0())
        return PlaceLands_4C6240();
    int minX = width;
    int minY = height;
    int players = 0;
    int left = 0;
    int top = 0;
    for (i = 0; i < land_count_28830; i++) {
        if (pos_2691c[i].player_0c > 0) {
            players++;
            int c = land_27414[i].right_28 - land_27414[i].left_20 - 2 * land_27414[i].base_size_10;
            if (c < minX)
                minX = c;
            c = land_27414[i].bottom_2c - land_27414[i].top_24 - 2 * land_27414[i].base_size_10;
            if (c < minY)
                minY = c;
            c = land_27414[i].left_20 + land_27414[i].base_size_10;
            if (c > left)
                left = c;
            c = land_27414[i].base_size_10 + land_27414[i].top_24;
            if (c > top)
                top = c;
        }
    }
    if (players < 1)
        players = 1;
    int w = minX * 6 / 10;
    int h = minY * 6 / 10;
    int margin = minX * 2 / 10;
    int half = w + h;
    int full = half + half;
    int step = full / players;
    int third = half + w;
    int jitter = step / players;
    for (i = 0; i < 8; i++) {
        char ok;
        do {
            ok = 1;
            order[i] = rand_5FCA45() * 8 / 0x7fff + 1;
            if (order[i] == 9)
                order[i] = 8;
            for (k = 0; k < i; k++)
                if (order[k] == order[i])
                    ok = 0;
        } while (!ok);
    }
    for (i = 0; i < land_count_28830; i++)
        used[i] = 0;
    int pos = rand_5FCA45() * full / 0x7fff;
    for (k = 0; k < 8; k++) {
        int team = order[k];
        for (m = 0; m < 8; m++) {
            RGE_Game_World* wd = world_140;
            int p = order[m];
            if (p < wd->player_count_48
                && (wd->players_4c[p]->IsSelf_4AAEE0(team) || p == team)) {
                for (i = 0; i < land_count_28830; i++) {
                    if (!used[i] && pos_2691c[i].player_0c > 0 && pos_2691c[i].player_0c == p) {
                        used[i] = 1;
                        ring[i] = rand_5FCA45() * jitter / 0x7fff - jitter / 2 + pos;
                        if (ring[i] < 0)
                            ring[i] += full;
                        if (ring[i] > full)
                            ring[i] -= full;
                        pos += step;
                        if (pos >= full)
                            pos -= full;
                    }
                }
            }
        }
    }
    for (i = 0; i < land_count_28830; i++) {
        if (pos_2691c[i].player_0c > 0) {
            int p = ring[i];
            if (p < w) {
                land_27414[i].x_08 = p + margin + left;
                land_27414[i].y_0c = margin / 2 + top;
                land_27414[i].y_0c += rand_5FCA45() * margin / 0x7fff - margin / 2;
            } else if (p < half) {
                land_27414[i].x_08 = margin / 2 + margin + w + left;
                land_27414[i].y_0c = p - w + margin + top;
                land_27414[i].x_08 += rand_5FCA45() * margin / 0x7fff - margin / 2;
            } else if (p < third) {
                land_27414[i].x_08 = half - p + margin + w + left;
                land_27414[i].y_0c = margin / 2 + margin + h + top;
                land_27414[i].y_0c += rand_5FCA45() * margin / 0x7fff - margin / 2;
            } else {
                land_27414[i].x_08 = margin / 2 + left;
                land_27414[i].y_0c = third - p + margin + h + top;
                land_27414[i].x_08 += rand_5FCA45() * margin / 0x7fff - margin / 2;
            }
        }
    }
    return 1;
}

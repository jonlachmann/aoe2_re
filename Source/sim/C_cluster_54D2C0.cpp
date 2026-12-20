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
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
extern T54D820Player* g_7409EC;
extern C_vt62D238* g_7409F4;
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
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (g_7409EC->id_9c != i && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -102:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970()) {
                fn(i, a);
                return;
            }
        break;
    case -103:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (g_7409EC->id_9c != i && ((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970()
                && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -104:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -105:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -106:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a);
                return;
            }
        break;
    case -107:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (!((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970()) {
                fn(i, a);
                return;
            }
        break;
    case -108:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (g_7409EC->id_9c != i && !((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970()
                && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -109:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (!((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -110:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (!((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -111:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a);
                return;
            }
        break;
    case -201:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (g_7409EC->id_9c != i && g_7409EC->Stance_4AD440(i) == 0)
                fn(i, a);
        break;
    case -202:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970())
                fn(i, a);
        break;
    case -203:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 3)
                fn(i, a);
        break;
    case -204:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (!((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970())
                fn(i, a);
        break;
    case -205:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 1)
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
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (g_7409EC->id_9c != i && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -102:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970()) {
                fn(i, a, b);
                return;
            }
        break;
    case -103:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (g_7409EC->id_9c != i && ((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970()
                && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -104:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -105:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -106:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a, b);
                return;
            }
        break;
    case -107:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (!((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970()) {
                fn(i, a, b);
                return;
            }
        break;
    case -108:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (g_7409EC->id_9c != i && !((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970()
                && g_7409EC->Stance_4AD440(i) == 0) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -109:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (!((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 3) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -110:
        for (i = 1; i < g_7409F4->player_count_48; ) {
            if (!((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970() && g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a, b);
                return;
            }
            if (++i >= g_7409F4->player_count_48)
                break;
        }
        break;
    case -111:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 1) {
                fn(i, a, b);
                return;
            }
        break;
    case -201:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (g_7409EC->id_9c != i && g_7409EC->Stance_4AD440(i) == 0)
                fn(i, a, b);
        break;
    case -202:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970())
                fn(i, a, b);
        break;
    case -203:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (g_7409EC->Stance_4AD440(i) == 3)
                fn(i, a, b);
        break;
    case -204:
        for (i = 1; i < g_7409F4->player_count_48; i++)
            if (!((T54D820Player**)g_7409F4->players_4c)[i]->Get_48F970())
                fn(i, a, b);
        break;
    case -205:
        for (i = 1; i < g_7409F4->player_count_48; i++)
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

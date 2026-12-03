#include "C_cluster_456360.hpp"

// 0x551B90 / 0x552300 / 0x552AE0: cdecl free functions (AI rule engine) that expand a
// player wildcard (-101..-111 "any-*" -> remember the first player whose
// callback succeeds in g_ej_740b00[k]; -201..-205 "every-*") over the players
// of the world at 0x741F70, relative to the current player at 0x741F68.
// No owning class; kept here because 0x5532F0 directly follows them, and so do
// the rule-engine fact functions 0x553540..0x5569A0 (cdecl, reached only through
// the fact table, compare a player/AI value against an operand with op 0..5).

// The player (world players[] and the current player at 0x741F68).
class EJ_Player552 {
public:
    char pad_00[0x9c];
    int id;                  // +0x9c
    char pad_a0[0xa8 - 0xa0];
    float* attrs;            // +0xa8 attribute/resource values
    char pad_ac[0x2d0 - 0xac];
    short counts_2d0[754];   // +0x2d0
    short total_8b4;         // +0x8b4
    char pad_8b6[0x974 - 0x8b6];
    short counts_974[754];   // +0x974
    short total_f58;         // +0xf58
    int IsActive_48F970();
    char Stance_4AD440(int player);
    int Has_4AB180(int id);
    char Can_59F7F0(int id, int a, float f, int b, int c, int d);
};
typedef EJ_Player552 EJ_Me552;
class EJ_World552 {
public:
    char pad_00[0x48];
    short numPlayers;        // +0x48
    char pad_4a[2];
    EJ_Player552** players;  // +0x4c
    EJ_Player552* Player(int i)
    {
        if (i < numPlayers && i >= 0)
            return players[i];
        return 0;
    }
};
class EJ_Ctx552 {
public:
    int Get_40E2A0();
};
struct EJ_Match552 { int player; int value; };

extern EJ_Me552* g_ej_741f68;
extern EJ_Ctx552* g_ej_741f6c;
extern EJ_World552* g_ej_741f70;
extern EJ_Match552 g_ej_740b00[11];

typedef int (*EJ_Cb2)(int, int);

MATCH_FUNC(0x551B90)
int ForEachPlayer_551B90(int which, EJ_Cb2 cb, int a)
{
    int i;
    switch (which) {
    case -101:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a)) {
                g_ej_740b00[0].player = i;
                g_ej_740b00[0].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -102:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a)) {
                g_ej_740b00[1].player = i;
                g_ej_740b00[1].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -103:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a)) {
                g_ej_740b00[2].player = i;
                g_ej_740b00[2].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -104:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a)) {
                g_ej_740b00[3].player = i;
                g_ej_740b00[3].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -105:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a)) {
                g_ej_740b00[4].player = i;
                g_ej_740b00[4].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -106:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a)) {
                g_ej_740b00[5].player = i;
                g_ej_740b00[5].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -107:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a)) {
                g_ej_740b00[6].player = i;
                g_ej_740b00[6].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -108:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && !g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a)) {
                g_ej_740b00[7].player = i;
                g_ej_740b00[7].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -109:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a)) {
                g_ej_740b00[8].player = i;
                g_ej_740b00[8].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -110:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a)) {
                g_ej_740b00[9].player = i;
                g_ej_740b00[9].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -111:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a)) {
                g_ej_740b00[10].player = i;
                g_ej_740b00[10].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -201:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f68->Stance_4AD440(i) == 0 && !cb(i, a))
                return 0;
        }
        return 1;
    case -202:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && !cb(i, a))
                return 0;
        }
        return 1;
    case -203:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && !cb(i, a))
                return 0;
        }
        return 1;
    case -204:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && !cb(i, a))
                return 0;
        }
        return 1;
    case -205:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && !cb(i, a))
                return 0;
        }
        return 1;
    }
    return 0;
}

typedef int (*EJ_Cb3)(int, int, int);

typedef int (*EJ_Cb4)(int, int, int, int);

MATCH_FUNC(0x552300)
int ForEachPlayer_552300(int which, EJ_Cb3 cb, int a, int b)
{
    int i;
    switch (which) {
    case -101:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b)) {
                g_ej_740b00[0].player = i;
                g_ej_740b00[0].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -102:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a, b)) {
                g_ej_740b00[1].player = i;
                g_ej_740b00[1].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -103:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b)) {
                g_ej_740b00[2].player = i;
                g_ej_740b00[2].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -104:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b)) {
                g_ej_740b00[3].player = i;
                g_ej_740b00[3].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -105:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b)) {
                g_ej_740b00[4].player = i;
                g_ej_740b00[4].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -106:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b)) {
                g_ej_740b00[5].player = i;
                g_ej_740b00[5].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -107:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a, b)) {
                g_ej_740b00[6].player = i;
                g_ej_740b00[6].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -108:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && !g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b)) {
                g_ej_740b00[7].player = i;
                g_ej_740b00[7].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -109:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b)) {
                g_ej_740b00[8].player = i;
                g_ej_740b00[8].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -110:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b)) {
                g_ej_740b00[9].player = i;
                g_ej_740b00[9].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -111:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b)) {
                g_ej_740b00[10].player = i;
                g_ej_740b00[10].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -201:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f68->Stance_4AD440(i) == 0 && !cb(i, a, b))
                return 0;
        }
        return 1;
    case -202:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && !cb(i, a, b))
                return 0;
        }
        return 1;
    case -203:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && !cb(i, a, b))
                return 0;
        }
        return 1;
    case -204:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && !cb(i, a, b))
                return 0;
        }
        return 1;
    case -205:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && !cb(i, a, b))
                return 0;
        }
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x552AE0)
int ForEachPlayer_552AE0(int which, EJ_Cb4 cb, int a, int b, int c)
{
    int i;
    switch (which) {
    case -101:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b, c)) {
                g_ej_740b00[0].player = i;
                g_ej_740b00[0].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -102:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a, b, c)) {
                g_ej_740b00[1].player = i;
                g_ej_740b00[1].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -103:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b, c)) {
                g_ej_740b00[2].player = i;
                g_ej_740b00[2].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -104:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b, c)) {
                g_ej_740b00[3].player = i;
                g_ej_740b00[3].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -105:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b, c)) {
                g_ej_740b00[4].player = i;
                g_ej_740b00[4].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -106:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b, c)) {
                g_ej_740b00[5].player = i;
                g_ej_740b00[5].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -107:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a, b, c)) {
                g_ej_740b00[6].player = i;
                g_ej_740b00[6].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -108:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && !g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b, c)) {
                g_ej_740b00[7].player = i;
                g_ej_740b00[7].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -109:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b, c)) {
                g_ej_740b00[8].player = i;
                g_ej_740b00[8].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -110:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b, c)) {
                g_ej_740b00[9].player = i;
                g_ej_740b00[9].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -111:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b, c)) {
                g_ej_740b00[10].player = i;
                g_ej_740b00[10].value = g_ej_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -201:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f68->Stance_4AD440(i) == 0 && !cb(i, a, b, c))
                return 0;
        }
        return 1;
    case -202:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && !cb(i, a, b, c))
                return 0;
        }
        return 1;
    case -203:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && !cb(i, a, b, c))
                return 0;
        }
        return 1;
    case -204:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && !cb(i, a, b, c))
                return 0;
        }
        return 1;
    case -205:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && !cb(i, a, b, c))
                return 0;
        }
        return 1;
    }
    return 0;
}


MATCH_FUNC(0x5532F0)
int C_cluster_456360::Get_5532F0()
{
    return 1;
}

// The AI info object (C_vt62983C, the AI player's +0x1658 sub-object) the
// fact functions below query through 0x741F60.
class EJ_Info553 {
public:
    char pad_00[0x1a8];
    int f1a8;                // +0x1a8
    int Map_560BE0(int id);
    int Map_560E10(int id);
    int Get_562EE0(int index);
    int Map_5612F0(int id);
};
class EJ_Ctx553 {
public:
    int Get_5508F0(int id);
};
extern EJ_Info553* g_ej_741f60;
extern EJ_Ctx553* g_ej_741f64;
extern int g_ej_740af8;

int Fact_553F20(int player, int id, int op, int x);
int Fact_554110(int player, int id, int op, int x);
int Fact_555470(int player, int op, int x);
int Fact_555690(int player, int op, int x);
int Fact_555900(int player, int x);

#define EJ_CMP(v, op, x) \
    { int r = 0; \
    switch (op) { \
    case 0: r = v < x; break; \
    case 1: r = v <= x; break; \
    case 2: r = v > x; break; \
    case 3: r = v >= x; break; \
    case 4: r = v == x; break; \
    case 5: r = v != x; break; \
    } \
    return r; }

MATCH_FUNC(0x553540)
int Fact_553540(int id, int op, int x)
{
    int v;
    if (id < -397 && id > -400) {
        v = 0;
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i))
            v += g_ej_741f68->counts_974[i];
    } else {
        v = g_ej_741f68->counts_974[id];
    }
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x553610)
int Fact_553610(int id, int op, int x)
{
    int v;
    if (id < -397 && id > -400) {
        v = 0;
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i))
            v += g_ej_741f68->counts_2d0[i];
    } else {
        v = g_ej_741f68->counts_2d0[id];
    }
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x553B20)
int Fact_553B20(int id)
{
    if (g_ej_740af8)
        return 0;
    if (id == 0x48 || id == 0x75 || id == 0x9b || id == 0x1e7 || id == -399)
        return 0;
    if (id < -397 && id > -400) {
        id = g_ej_741f60->Map_5612F0(id);
        if (id == -1)
            return 0;
    } else if (!g_ej_741f68->Has_4AB180(id)) {
        return 0;
    }
    if (!g_ej_741f68->Can_59F7F0(id, 0, 1.0f, 1, 1, 0))
        return 0;
    return g_ej_741f64->Get_5508F0(id) <= 0;
}

// The per-player body of 0x553F20 (an inline helper keeps the edi save
// after the wildcard dispatch, as in the original).
static inline int PlayerCount2d0_553F20(int player, int id, int op, int x)
{
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v;
    if (id < -397 && id > -400) {
        v = 0;
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i))
            v += p->counts_2d0[i];
    } else {
        v = p->counts_2d0[id];
    }
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x553F20)
int Fact_553F20(int player, int id, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552AE0(player, Fact_553F20, id, op, x);
    return PlayerCount2d0_553F20(player, id, op, x);
}

static inline int PlayerCount974_554110(int player, int id, int op, int x)
{
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v;
    if (id == 0x53) {
        v = p->total_f58;
        EJ_CMP(v, op, x)
    }
    if (id < -270 && id > -300) {
        v = 0;
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i))
            v += p->counts_974[i];
    } else {
        v = p->counts_974[id];
    }
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x554110)
int Fact_554110(int player, int id, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552AE0(player, Fact_554110, id, op, x);
    return PlayerCount974_554110(player, id, op, x);
}

MATCH_FUNC(0x554C80)
int Fact_554C80(int index, int v)
{
    return g_ej_741f60->Get_562EE0(index - 1) == v;
}

MATCH_FUNC(0x554CA0)
int Fact_554CA0(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[3];
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x554D30)
int Fact_554D30(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[4];
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x555470)
int Fact_555470(int player, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552300(player, Fact_555470, op, x);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int age = x;               // 101..105 -> age index
    switch (age) {
    case 104: age = 0; break;
    case 101: age = 1; break;
    case 102: age = 2; break;
    case 103:
    case 105: age = 3; break;
    }
    int v = (int)p->attrs[6];
    EJ_CMP(v, op, age)
}

MATCH_FUNC(0x555690)
int Fact_555690(int player, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552300(player, Fact_555690, op, x);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v = (int)p->attrs[40];
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x555900)
int Fact_555900(int player, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_551B90(player, Fact_555900, x);
    int me = g_ej_741f68->id;
    if (player == me)
        return 0;
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    return (unsigned char)p->Stance_4AD440(me) == x;
}

MATCH_FUNC(0x555F80)
int Fact_555F80(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[11];
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x556130)
int Fact_556130(int op, int x)
{
    int v = g_ej_741f60->f1a8;
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x556840)
int Fact_556840(int id, int op, int x)
{
    int v;
    if (id == 0x53) {
        v = g_ej_741f68->total_f58;
        EJ_CMP(v, op, x)
    }
    if (id < -270 && id > -300) {
        v = 0;
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i))
            v += g_ej_741f68->counts_974[i];
    } else {
        v = g_ej_741f68->counts_974[id];
    }
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x5569A0)
int Fact_5569A0(int id, int op, int x)
{
    int v;
    if (id == 0x53) {
        v = g_ej_741f68->total_8b4;
        EJ_CMP(v, op, x)
    }
    if (id < -270 && id > -300) {
        v = 0;
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i))
            v += g_ej_741f68->counts_2d0[i];
    } else {
        v = g_ej_741f68->counts_2d0[id];
    }
    EJ_CMP(v, op, x)
}

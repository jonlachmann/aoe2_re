#include "C_cluster_456360.hpp"

// 0x551B90 / 0x552300 / 0x552AE0: cdecl free functions (AI rule engine) that expand a
// player wildcard (-101..-111 "any-*" -> remember the first player whose
// callback succeeds in g_ej_740b00[k]; -201..-205 "every-*") over the players
// of the world at 0x741F70, relative to the current player at 0x741F68.
// No owning class; kept here because 0x5532F0 directly follows them.

class EJ_Player552 {
public:
    int IsActive_48F970();
};
class EJ_Me552 {
public:
    char pad_00[0x9c];
    int id;                  // +0x9c
    char Stance_4AD440(int player);
};
class EJ_World552 {
public:
    char pad_00[0x48];
    short numPlayers;        // +0x48
    char pad_4a[2];
    EJ_Player552** players;  // +0x4c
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

#include "C_cluster_456360.hpp"

// 0x551B90 / 0x552300 / 0x552AE0: cdecl free functions (AI rule engine) that expand a
// player wildcard (-101..-111 "any-*" -> remember the first player whose
// callback succeeds in g_ej_740b00[k]; -201..-205 "every-*") over the players
// of the world at 0x741F70, relative to the current player at 0x741F68.
// No owning class; kept here because 0x5532F0 directly follows them, and so do
// the rule-engine fact functions 0x553540..0x5569A0 (cdecl, reached only through
// the fact table, compare a player/AI value against an operand with op 0..5).

// The player (world players[] and the current player at 0x741F68).
struct EJ_Type559;
class EJ_Player552 {
public:
    char pad_00[0x74];
    struct EJ_Type559** types_74; // +0x74 type-object pointer array
    char pad_78[0x9c - 0x78];
    int id;                  // +0x9c
    char pad_a0[0xa8 - 0xa0];
    float* attrs;            // +0xa8 attribute/resource values
    char pad_ac[0x2d0 - 0xac];
    short counts_2d0[754];   // +0x2d0
    short total_8b4;         // +0x8b4
    char pad_8b6[0x974 - 0x8b6];
    short counts_974[754];   // +0x974
    short total_f58;         // +0xf58
    char pad_f5a[0x102c - 0xf5a];
    struct EJ_List552* list_102c; // +0x102c
    char pad_1030[0x1068 - 0x1030];
    char* ai_1068;           // +0x1068 AI player object
    int IsActive_48F970();
    char Stance_4AD440(int player);
    int Has_4AB180(int id);
    char Can_59F7F0(int id, int a, float f, int b, int c, int d);
    char Can_59FA60(int id, int a, int b, int c);
    char Can_59F980(int id, float f, int b);
};
struct EJ_Item552 { char pad_00[4]; short kind_4; char pad_06[0x10 - 6]; };
struct EJ_List552 { EJ_Item552* items; short count; char M_590AFF(int,int,int,int); };
typedef EJ_Player552 EJ_Me552;
class EJ_World552 {
public:
    char pad_00[0x10];
    unsigned time_10;        // +0x10 world time (ms)
    char pad_14[0x48 - 0x14];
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
    char pad_1ac[0x1324 - 0x1ac];
    int f1324;               // +0x1324
    int f1328;               // +0x1328
    int f132c;               // +0x132c
    int f1330;               // +0x1330
    int Map_560BE0(int id);
    int Map_560E10(int id);
    int Get_562EE0(int index);
    int Map_5612F0(int id);
    int Find_55F170(int id);
    int Find_55F1B0(int id);
    int Count_567B90(int player, int id);
};
class EJ_Ctx553 {
public:
    int Get_5508F0(int id);
};
extern EJ_Info553* g_ej_741f60;
extern EJ_Ctx553* g_ej_741f64;
extern int g_ej_740af8;
extern int g_ej_741f88;
extern int g_ej_741f94;
extern unsigned char g_ej_740e58[][256];

int Fact_553F20(int player, int id, int op, int x);
int Fact_554110(int player, int id, int op, int x);
int Fact_555470(int player, int op, int x);
int Fact_555690(int player, int op, int x);
int Fact_555900(int player, int x);
int Fact_5551A0(int player, int id, int op, int x);
int Fact_5553A0(int player, int op, int x);
int Fact_556360(int player, int x);
int Fact_556650(int player, int x);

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

MATCH_FUNC(0x553840)
int Fact_553840(int id)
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
    if (!g_ej_741f68->Can_59F7F0(id, 0, 1.0f, 1, 1, 1))
        return 0;
    return g_ej_741f64->Get_5508F0(id) <= 0;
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

MATCH_FUNC(0x553C60)
int Fact_553C60(int id)
{
    if (id >= 0 && id < g_ej_741f68->list_102c->count
        && g_ej_741f68->list_102c->items[id].kind_4 == 1
        && g_ej_741f68->Can_59FA60(id, 0, 1, 0))
        return g_ej_741f60->Find_55F1B0(id) != -1;
    return 0;
}

MATCH_FUNC(0x553D50)
int Fact_553D50(int id)
{
    if (id < -270 && id > -300) {
        id = g_ej_741f60->Map_5612F0(id);
        if (id == -1)
            return 0;
    } else if (!g_ej_741f68->Has_4AB180(id)) {
        return 0;
    }
    if (!g_ej_741f68->Can_59F7F0(id, 0, 1.0f, 0, 1, 1))
        return 0;
    return g_ej_741f60->Find_55F170(id) != -1;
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

MATCH_FUNC(0x5542E0)
int Fact_5542E0(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[37];
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x554490)
int Fact_554490(int op, int x)
{
    int age = x;               // 101..105 -> age index
    switch (age) {
    case 104: age = 0; break;
    case 101: age = 1; break;
    case 102: age = 2; break;
    case 103:
    case 105: age = 3; break;
    }
    int v = (int)g_ej_741f68->attrs[6];
    EJ_CMP(v, op, age)
}

MATCH_FUNC(0x554810)
int Fact_554810(int op, int x)
{
    EJ_CMP(g_ej_741f94, op, x)
}

MATCH_FUNC(0x554B60)
int Fact_554B60(int op, int x)
{
    int v = g_ej_741f70->time_10 / 1000;
    EJ_CMP(v, op, x)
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

MATCH_FUNC(0x554E90)
int Fact_554E90(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[40];
    EJ_CMP(v, op, x)
}

// The per-player body of 0x5551A0 (inline helper: late ebp/edi save, as 0x553F20).
static inline int PlayerCount_5551A0(int player, int id, int op, int x)
{
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int ally;
    if (g_ej_741f68->id == player
        || (!g_ej_741f68->Stance_4AD440(player) && !p->Stance_4AD440(g_ej_741f68->id)))
        ally = 1;
    else
        ally = 0;
    int v = 0;
    if (id < -397 && id > -400) {
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i)) {
            if (ally)
                v += p->counts_2d0[i];
            else
                v += g_ej_741f60->Count_567B90(player, i);
        }
    } else if (ally) {
        v = p->counts_2d0[id];
    } else {
        v = g_ej_741f60->Count_567B90(player, id);
    }
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x5551A0)
int Fact_5551A0(int player, int id, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552AE0(player, Fact_5551A0, id, op, x);
    return PlayerCount_5551A0(player, id, op, x);
}

MATCH_FUNC(0x5553A0)
int Fact_5553A0(int player, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552300(player, Fact_5553A0, op, x);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v = (int)p->attrs[37];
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

MATCH_FUNC(0x5560A0)
int Fact_5560A0(int op, int x)
{
    float* a = g_ej_741f68->attrs;
    int v = (int)(a[32] - (a[11] + a[4]));
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x556130)
int Fact_556130(int op, int x)
{
    int v = g_ej_741f60->f1a8;
    EJ_CMP(v, op, x)
}

MATCH_FUNC(0x5561C0)
int Fact_5561C0(int id)
{
    if (id >= 0 && id < g_ej_741f68->list_102c->count)
        return g_ej_741f68->list_102c->items[id].kind_4 == 1;
    return 0;
}

MATCH_FUNC(0x556240)
int Fact_556240(int which)
{
    switch (which) {
    case 0: return g_ej_741f60->f1324;
    case 1: return g_ej_741f60->f1328;
    case 2: return g_ej_741f60->f132c;
    case 3: return g_ej_741f60->f1330;
    }
    return 0;
}

MATCH_FUNC(0x556360)
int Fact_556360(int player, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_551B90(player, Fact_556360, x);
    if (player >= g_ej_741f70->numPlayers)
        return 0;
    return (unsigned char)g_ej_741f68->Stance_4AD440(player) == x;
}

MATCH_FUNC(0x556490)
int Fact_556490(int op, int x)
{
    EJ_CMP(g_ej_741f88, op, x)
}

MATCH_FUNC(0x556650)
int Fact_556650(int player, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_551B90(player, Fact_556650, x);
    if (!g_ej_741f70->Player(player))
        return 0;
    if (x < 1 || x > 256)
        return 0;
    return (g_ej_740e58[g_ej_741f68->id][x - 1] & (unsigned char)(1 << (player - 1))) != 0;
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

MATCH_FUNC(0x556CC0)
int Fact_556CC0(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[1];
    EJ_CMP(v, op, x)
}

// 0x55A010 — register two default entries (0x559DE0) for gaia's type 83.
// 0x55A060 — select the current AI player: cache its rule context (+0x104),
// info object (+0x1658) and +0x40E4 block; reset the wildcard matches.
// 0x55A110 — rule-engine constructor: bind world/context, allocate the
// 0x144-byte 0x411A40 object, clear the fact tables.
extern int g_ej_741f5c;
extern int g_ej_741f58;
extern int g_ej_741f98;
extern int g_ej_741f9c;
extern int g_ej_629780;
extern int g_ej_62977c;
extern int g_ej_740b58[256];
extern int g_ej_740f58[512];
extern int g_ej_741758[256];
extern int g_ej_741b58[256];

extern void __cdecl sub_5F90B0(void* p);

// 0x559DE0 — offer a map position to the AI players: for up to six probe
// offsets around (x, y) (steps d1/d2), query the per-player hit lists
// (0x485620) and hand the first entry of kind > 3 with its flag set to that
// player's AI info (0x562620, once per player); stop when all have one.
struct EJ_Hit559 { int kind_0; unsigned char flag_4; char pad_05[0x18 - 5]; EJ_Hit559* next_18; };
struct EJ_HitList559 { int count; EJ_Hit559* head; };
class EJ_Map559 { public: EJ_HitList559* Query_485620(int x, int y, int a); };
class EJ_Info559 { public: void M_562620(int id, EJ_HitList559* l); };
MATCH_FUNC(0x559DE0)
void __cdecl Add_559DE0(EJ_Map559* m, int id, int x0, int y0, int d1, int d2)
{
#ifndef MATCHED_NATIVE
    int done = 0;
    int flags[8];
    int pass;
    for (int k0 = 0; k0 < 8; k0++)
        flags[k0] = 0;
    for (pass = 0; pass < 6; pass++) {
        int x, y;
        switch (pass) {
        case 1: x = x0 + d1; y = y0 + d1; break;
        case 2: x = x0 + d1 * 2; y = y0 + d1 * 2; break;
        case 3: x = x0 + d2; y = y0 - d2; break;
        case 4: x = x0 + d1 + d2; y = y0 - d2 + d1; break;
        case 5: x = x0 + d1 * 2 + d2; y = d1 * 2 - d2 + y0; break;
        case 0: x = x0; y = y0; break;
        default: x = x0; y = y0; break;
        }
        EJ_HitList559* lists = m->Query_485620(x, y, 1);
        for (int i = 0; i < g_ej_741f70->numPlayers - 1; i++) {
            if (flags[i])
                continue;
            EJ_Player552* p = g_ej_741f70->players[i + 1];
            if (p->IsActive_48F970() && p->ai_1068) {
                EJ_HitList559* l = &lists[p->id];
                int n = l->count;
                if (n < 1)
                    continue;
                EJ_Hit559* q = l->head;
                int k;
                for (k = 0; k < n && q; k++) {
                    if (q->kind_0 > 3 && q->flag_4) {
                        ((EJ_Info559*)(p->ai_1068 + 0x1658))->M_562620(id, l);
                        flags[i] = 1;
                        done++;
                        break;
                    }
                    q = q->next_18;
                }
                q = l->head;
                for (k = 0; k < n && q; k++) {
                    EJ_Hit559* nx = q->next_18;
                    sub_5F90B0(q);
                    q = nx;
                }
                l->head = 0;
            } else {
                flags[i] = 1;
                done++;
            }
        }
        sub_5F90B0(lists);
        if (done >= g_ej_741f70->numPlayers - 1)
            break;
    }
#endif
}

#ifndef MATCHED_NATIVE
struct EJ_Type55A010;
struct EJ_Types55A010 { char pad_00[0x74]; EJ_Type55A010** types_74; };
class EJ_Res55A010 { public: EJ_Map559* M_487370(EJ_Type55A010* t); };
struct EJ_World55A010 { char pad_00[0x4c]; EJ_Types55A010** players_4c; char pad_50[0x74 - 0x50]; EJ_Res55A010* res_74; };
#endif

MATCH_FUNC(0x55A010)
void Init_55A010()
{
#ifndef MATCHED_NATIVE
    EJ_World55A010* w = (EJ_World55A010*)g_ej_741f70;
    EJ_Map559* r = w->res_74->M_487370(w->players_4c[0]->types_74[83]);
    Add_559DE0(r, 0, 10, 20, 2, 2);
    Add_559DE0(r, 1, 0x12, 0x1e, 3, 3);
#endif
}

MATCH_FUNC(0x55A060)
void SetPlayer_55A060(EJ_Player552* p)
{
#ifndef MATCHED_NATIVE
    g_ej_741f68 = p;
    g_ej_741f64 = (EJ_Ctx553*)(p->ai_1068 + 0x104);
    g_ej_741f60 = (EJ_Info553*)(p->ai_1068 + 0x1658);
    g_ej_741f5c = (int)(p->ai_1068 + 0x40e4);
    for (int i = 0; i < 11; i++) {
        g_ej_740b00[i].player = -1;
        g_ej_740b00[i].value = -1;
    }
#endif
}

#pragma intrinsic(memset)
class EJ_Ctx55A110;
class EJ_Obj411A40 {
public:
    EJ_Obj411A40(EJ_World552* w);   // 0x411A40
    char pad_00[0x144];
};
class EJ_Engine55A110 {
public:
    EJ_Engine55A110* Init_55A110(EJ_World552* w, EJ_Ctx552* ctx);
};
MATCH_FUNC(0x55A110)
EJ_Engine55A110* EJ_Engine55A110::Init_55A110(EJ_World552* w, EJ_Ctx552* ctx)
{
#ifndef MATCHED_NATIVE
    g_ej_741f9c = g_ej_62977c;
    g_ej_741f98 = g_ej_629780;
    g_ej_741f70 = w;
    g_ej_741f6c = ctx;
    g_ej_741f58 = (int)new EJ_Obj411A40(w);
    memset(g_ej_740b58, -1, sizeof(g_ej_740b58));
    memset(g_ej_741b58, 0, sizeof(g_ej_741b58));
    memset(g_ej_741758, 0, sizeof(g_ej_741758));
    memset(g_ej_740f58, 0, sizeof(g_ej_740f58));
#endif
    return this;
}
#pragma function(memset)

// 0x59F980 / 0x59FA60 — the per-player combat and rule-list checks. 59F980
// forwards to Can_59F7F0(id,0,f,b,0,0), then applies (amount * f) as a
// subtraction to the player's +0xA8 attribute array for each of the three
// cost records of the type object (type at +0x16C, amount +0x16E, flag +0x170)
// when the type is >= 0 and the flag is set. 59FA60 tail-jumps the +0x102C
// rule list.
struct EJ_Cost559 {
    short type;
    short amount;
    unsigned char flag;
    char pad;
};
struct EJ_Type559 {
    char pad_00[0x16c];
    EJ_Cost559 cost[3];
};

MATCH_FUNC(0x59F980)
char EJ_Player552::Can_59F980(int id, float f, int b)
{
#ifndef MATCHED_NATIVE
    if (Can_59F7F0(id, 0, f, b, 0, 0))
    {
        EJ_Type559* t = (EJ_Type559*)types_74[(short)id];
        char* c = (char*)t + 0x170;
        int n = 3;
        do
        {
            int idx = *(short*)(c - 4);
            if (idx >= 0 && *(unsigned char*)c)
                attrs[idx] = attrs[idx] - (float)*(short*)(c - 2) * f;
            c += 6;
        } while (--n);
        return 1;
    }
    return 0;
#else
    return 0;
#endif
}

MATCH_FUNC(0x59FA60)
char EJ_Player552::Can_59FA60(int id, int a, int b, int c)
{
#ifndef MATCHED_NATIVE
    return list_102c->M_590AFF(id, a, b, c);
#else
    return 0;
#endif
}

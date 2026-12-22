// tu_551480.cpp: TU228 of the original link order (0x551480-0x55A590), low confidence; name: placeholder.
// Classes: nv:0x553540 nv:0x5537D0 nv:0x553300 nv:0x551480
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_456360.cpp, Source/sim/C_cluster_551480.cpp, Source/sim/C_cluster_55A0D0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_cluster_456360.cpp
#include "C_cluster_456360.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_vt622368.hpp"
#include "sim/C_vt62B5A0.hpp"
#include "app/C_cluster_40F0C0.hpp"

// 0x551B90 / 0x552300 / 0x552AE0: cdecl free functions (AI rule engine) that expand a
// player wildcard (-101..-111 "any-*" -> remember the first player whose
// callback succeeds in g_ej_740b00[k]; -201..-205 "every-*") over the players
// of the world at 0x741F70, relative to the current player at 0x741F68.
// No owning class; kept here because 0x5532F0 directly follows them, and so do
// the rule-engine fact functions 0x553540..0x5569A0 (cdecl, reached only through
// the fact table, compare a player/AI value against an operand with op 0..5).

// The player (world players[] and the current player at 0x741F68).
class RGE_Master_Static_Object;
class EJ_Obj84 { public: int Get_4A2060(); };
class EJ_Player552 {
public:
    char pad_00[0x74];
    class RGE_Master_Static_Object** types_74; // +0x74 type-object pointer array
    char pad_78[0x84 - 0x78];
    EJ_Obj84* obj_84;        // +0x84
    char pad_88[0x9c - 0x88];
    int id;                  // +0x9c
    char pad_a0[0xa2 - 0xa0];
    unsigned char fa2;       // +0xa2
    unsigned char fa3;       // +0xa3
    char pad_a4[0xa8 - 0xa4];
    float* attrs;            // +0xa8 attribute/resource values
    char pad_ac[0x155 - 0xac];
    unsigned char b155;      // +0x155
    char pad_156[0x2d0 - 0x156];
    short counts_2d0[754];   // +0x2d0
    short total_8b4;         // +0x8b4
    char pad_8b6[0x974 - 0x8b6];
    short counts_974[754];   // +0x974
    short total_f58;         // +0xf58
    char pad_f5a[0x1018 - 0xf5a];
    short f1018;             // +0x1018
    short f101a;             // +0x101a
    short f101c;             // +0x101c
    short f101e;             // +0x101e
    char pad_1020[0x102c - 0x1020];
    class T59C600Tech* list_102c; // +0x102c
    char pad_1030[0x1068 - 0x1030];
    char* ai_1068;           // +0x1068 AI player object
    char pad_106c[0x1674 - 0x106c];
    class S539870* tbl_1674; // +0x1674
    int M_5A4D90(int id, int* out, int a, int b);
    int IsActive_48F970();
    char Stance_4AD440(int player);
    int Has_4AB180(int id);
    char Can_59F7F0(int id, int a, float f, int b, int c, int d);
    int Count_5A4E00(int id, int a);
    float Get50_4AECC0(int id);
    int Can_5A4D40(int id, int a, int b);
    int Can_59FA90(int a, int b);
};
struct EJ_Item552 { char pad_00[4]; short kind_4; char pad_06[0x10 - 6]; };
#include "types/sim/T59C600Tech.h"   // folded: EJ_List552, T449290Tree, T514980Tech, T514Tech, Tech52DD40
typedef EJ_Player552 EJ_Me552;
class EJ_World552 {
public:
    char pad_00[0x10];
    unsigned time_10;        // +0x10 world time (ms)
    char pad_14[0x48 - 0x14];
    short numPlayers;        // +0x48
    char pad_4a[2];
    EJ_Player552** players;  // +0x4c
    char pad_50[0x200 - 0x50];
    int f200;                // +0x200
    EJ_Player552* Player(int i)
    {
        if (i < numPlayers && i >= 0)
            return players[i];
        return 0;
    }
};
struct EJ_Match552 { int player; int value; };

extern EJ_Me552* g_ej_741f68;
extern TAIRuleEngine* g_ai_rule_engine_741f6c;   // the expert-system context (0x40F0C0 cluster)
extern EJ_World552* g_ej_741f70;
extern EJ_Match552 g_ej_740b00[11];

typedef int (*EJ_Cb2)(int, int);

// The +0x40E4 attribute block of the current AI player (0x741F5C).
#include "sim/C_vt629C5C.hpp"
class TribeTacticalAIModule;
extern TribeTacticalAIModule* g_ej_741f5c;

// 0x551480 — the same wildcard expansion with a one-argument callback.
typedef int (*EJ_Cb1)(int);

typedef int (*EJ_Cb3)(int, int, int);

typedef int (*EJ_Cb4)(int, int, int, int);

// The AI info object (TribeInformationAIModule, the AI player's +0x1658 sub-object) the
// fact functions below query through 0x741F60.
class EJ_Info553 {
public:
    char pad_00[0x19c];
    struct Rec { int a, b, c, d; };
    Rec rec_19c[8];          // +0x19c per-player
    Rec rec_21c[8];          // +0x21c per-player
    char pad_29c[0x11bc - 0x29c];
    int f11bc;               // +0x11bc
    int f11c0;               // +0x11c0
    int f11c4;               // +0x11c4
    int f11c8;               // +0x11c8
    char pad_11cc[0x130c - 0x11cc];
    unsigned char b130c[0x18]; // +0x130c per-player flags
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
    int Get_567BC0(int player);
    int Get_567BE0(int player);
    int Sum_5625F0(int index);
    struct EJ_Slot553* Open_5628D0(int index);
    int Find_562920(int index, int* a, int* b, int* c, int d);
    int Get_562550(int index);
    int Pct_562580(int index);
    int Ratio_5625B0(int index);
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
extern int g_ej_741f8c;
extern int g_ej_741758[256];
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

struct EJ_Slot553 { char pad_00[0x14]; int f14; };
struct EJ_Obj554 { char pad_00[8]; unsigned f8; };
#include "sim/S538660.hpp"   // folded: EJ_Tbl554
int Fact_553E50(int player, int op, int x);
int Fact_554040(int player, int op, int x);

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

extern int g_741f90;

#include "matched_mem.h"
extern int* g_741f68;

extern int g_741f78;

// sub_5548B0 (VA 0x5548B0) - cdecl: whether the dword at [global 0x741F60 +
// 0x104] equals the arg.
extern char* g_741F60;

class S5549A0Global {
public:
    char pad_00[0x2064];
    int field_2064;
};

extern S5549A0Global* g_741f60;

extern int g_741f80;
extern int g_741f84;

extern "C" int __cdecl sub_551480(int which, EJ_Cb1 cb);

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

// The per-player body of 0x555CB0 (inline helper: late ebp save, as 0x5551A0).
static inline int PlayerCount974_555CB0(int player, int id, int op, int x)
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
    int v;
    if (id == 0x53) {
        if (ally) {
            v = p->total_f58;
            EJ_CMP(v, op, x)
        }
        v = g_ej_741f60->Count_567B90(player, 0x53);
        EJ_CMP(v, op, x)
    }
    if (id < -270 && id > -300) {
        v = 0;
        for (int i = g_ej_741f60->Map_560BE0(id); i != -1; i = g_ej_741f60->Map_560E10(i)) {
            if (ally)
                v += p->counts_974[i];
            else
                v += g_ej_741f60->Count_567B90(player, i);
        }
    } else if (ally) {
        v = p->counts_974[id];
    } else {
        v = g_ej_741f60->Count_567B90(player, id);
    }
    EJ_CMP(v, op, x)
}

extern int g_741f7c;

// sub_5562A0 (VA 0x5562A0) - cdecl: whether global table 0x740B54[id]
// equals the second arg, for id in [1,0x100].
extern int g_740B54[];

// 0x5566D0 — AI script fact: entry (current player id +0x9C, b) of the
// 0x741F58 table (0x411B40).
#include "app/S411A40.hpp"   // folded: EJ_Obj55A440, S5566D0Table
extern TAIScriptTimers* g_741f58;

extern int* g_741f5c;

// 0x5575D0 — register the AI rule-script vocabulary with the script parser
// (cdecl, called from C_TribeWorld::InitScripts_5C9A50): logic words,
// comparison operators, player wildcards and constants (0x40ECA0), and the
// fact/action functions above (0x40ECE0: kind 1 = fact, 2 = action; argc).
// Entries newer than script version 0.04..0.26 are gated on the loaded
// version at 0x741F9C.
#include "../app/C_cluster_40F0C0.hpp"
extern float g_ej_ver_741f9c;
class TRIBE_World;
int __cdecl False_409A10();          // COMDAT-folded `return 0` body
extern "C" bool __cdecl sub_555010(int v); // sim/C_cluster_551480.cpp

// 0x556D50 — refresh the rule engine's game-setup symbols: cache the game
// settings in 0x741F78..0x741F94, then (unless skip) define each player's
// my-player-number / my-civ / unique-unit constants and civ flag, and the map
// size, map type, victory, starting age, difficulty, population cap,
// resources and lock flags. With useTable the player contexts come from
// table[] (a guest pointer, -1 = none), otherwise from each active AI player (+0x3F48).
#include "sim/C_vt62C1E0.hpp"
extern int g_741f78, g_741f7c, g_741f80, g_741f84, g_741f88, g_741f8c, g_741f90, g_741f94;
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#else
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif

extern int g_ej_741f58;
extern int g_ej_741f98;
extern int g_ej_741f9c;
extern int g_ej_629780;
extern int g_ej_62977c;
extern int g_ej_740b58[256];
extern int g_ej_740f58[512];
extern int g_ej_741b58[256];


// 0x559DE0 — offer a map position to the AI players: for up to six probe
// offsets around (x, y) (steps d1/d2), query the per-player hit lists
// (0x485620) and hand the first entry of kind > 3 with its flag set to that
// player's AI info (0x562620, once per player); stop when all have one.
struct EJ_Hit559 { int kind_0; unsigned char flag_4; char pad_05[0x18 - 5]; EJ_Hit559* next_18; };
struct EJ_HitList559 { int count; EJ_Hit559* head; };
class EJ_Map559 { public: EJ_HitList559* Query_485620(int x, int y, int a); };
class EJ_Info559 { public: void Init_562620(int id, EJ_HitList559* l); };

#ifndef MATCHED_NATIVE
struct EJ_Type55A010;
class EJ_Res55A010 { public: EJ_Map559* GetQuadtree_487370(EJ_Type55A010* t); };
#include "engine-late/C_vt62D238.hpp"   // folded: EJ_World55A010
#endif

extern int g_741b58[];

#pragma intrinsic(memset)
class EJ_Ctx55A110;
class EJ_Obj411A40 {
public:
    EJ_Obj411A40(EJ_World552* w);   // 0x411A40
    EJ_Obj411A40(int fd, EJ_World552* w);   // 0x411A60 (load)
    char pad_00[0x144];
};

// 0x55A1D0 — load constructor: read the rule-engine globals and fact tables
// (gated on the save version and the stored engine version 0x741F98).
extern float g_6611fc;
extern void __cdecl sub_4BE980(int fd, void* p, int n);
#define EJ_VER (*(float*)&g_ej_741f98)

// 0x55A440 — free the 0x411A40 object. Its dtor (`count = 0`) is COMDAT-folded
// with S43F8C0::Empty_43F9B0 (game/S43F8C0.hpp), the same 0x43F9B0 body.
#include "game/S43F8C0.hpp"

// 0x55A460 — save the rule-engine globals and fact tables.
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);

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
#include "ui/C_vt621200.hpp"   // folded: EJ_Type559

#undef EJ_CMP
#undef TBL_556D50
#undef EJ_VER
#pragma function(memset)

// ---- from Source/sim/C_cluster_551480.cpp
// C_cluster_551480 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>

// 0x554FC0 moved to C_cluster_456360.cpp (Fact_554FC0, with the other
// 0x554F20..0x5550C0 single-player rule facts).

// sub_555010 (VA 0x555010) - cdecl: whether the dword at [global 0x741F68 +
// 0x9c] equals the arg.
extern char* g_741F68;

// ---- from Source/sim/C_cluster_55A0D0.cpp
#include "C_cluster_55A0D0.hpp"

extern int gTab_741758[];


MATCH_FUNC(0x551480)
extern "C" int __cdecl sub_551480(int which, EJ_Cb1 cb)
{
    int i;
    switch (which) {
    case -101:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i)) {
                g_ej_740b00[0].player = i;
                g_ej_740b00[0].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -102:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && cb(i)) {
                g_ej_740b00[1].player = i;
                g_ej_740b00[1].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -103:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i)) {
                g_ej_740b00[2].player = i;
                g_ej_740b00[2].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -104:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i)) {
                g_ej_740b00[3].player = i;
                g_ej_740b00[3].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -105:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i)) {
                g_ej_740b00[4].player = i;
                g_ej_740b00[4].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -106:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && cb(i)) {
                g_ej_740b00[5].player = i;
                g_ej_740b00[5].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -107:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && cb(i)) {
                g_ej_740b00[6].player = i;
                g_ej_740b00[6].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -108:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && !g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i)) {
                g_ej_740b00[7].player = i;
                g_ej_740b00[7].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -109:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i)) {
                g_ej_740b00[8].player = i;
                g_ej_740b00[8].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -110:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i)) {
                g_ej_740b00[9].player = i;
                g_ej_740b00[9].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -111:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && cb(i)) {
                g_ej_740b00[10].player = i;
                g_ej_740b00[10].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -201:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f68->Stance_4AD440(i) == 0 && !cb(i))
                return 0;
        }
        return 1;
    case -202:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && !cb(i))
                return 0;
        }
        return 1;
    case -203:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && !cb(i))
                return 0;
        }
        return 1;
    case -204:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && !cb(i))
                return 0;
        }
        return 1;
    case -205:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && !cb(i))
                return 0;
        }
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x551B90)
int ForEachPlayer_551B90(int which, EJ_Cb2 cb, int a)
{
    int i;
    switch (which) {
    case -101:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a)) {
                g_ej_740b00[0].player = i;
                g_ej_740b00[0].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -102:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a)) {
                g_ej_740b00[1].player = i;
                g_ej_740b00[1].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -103:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a)) {
                g_ej_740b00[2].player = i;
                g_ej_740b00[2].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -104:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a)) {
                g_ej_740b00[3].player = i;
                g_ej_740b00[3].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -105:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a)) {
                g_ej_740b00[4].player = i;
                g_ej_740b00[4].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -106:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a)) {
                g_ej_740b00[5].player = i;
                g_ej_740b00[5].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -107:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a)) {
                g_ej_740b00[6].player = i;
                g_ej_740b00[6].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -108:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && !g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a)) {
                g_ej_740b00[7].player = i;
                g_ej_740b00[7].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -109:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a)) {
                g_ej_740b00[8].player = i;
                g_ej_740b00[8].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -110:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a)) {
                g_ej_740b00[9].player = i;
                g_ej_740b00[9].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -111:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a)) {
                g_ej_740b00[10].player = i;
                g_ej_740b00[10].value = g_ai_rule_engine_741f6c->Get_40E2A0();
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

MATCH_FUNC(0x552300)
int ForEachPlayer_552300(int which, EJ_Cb3 cb, int a, int b)
{
    int i;
    switch (which) {
    case -101:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b)) {
                g_ej_740b00[0].player = i;
                g_ej_740b00[0].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -102:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a, b)) {
                g_ej_740b00[1].player = i;
                g_ej_740b00[1].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -103:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b)) {
                g_ej_740b00[2].player = i;
                g_ej_740b00[2].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -104:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b)) {
                g_ej_740b00[3].player = i;
                g_ej_740b00[3].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -105:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b)) {
                g_ej_740b00[4].player = i;
                g_ej_740b00[4].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -106:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b)) {
                g_ej_740b00[5].player = i;
                g_ej_740b00[5].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -107:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a, b)) {
                g_ej_740b00[6].player = i;
                g_ej_740b00[6].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -108:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && !g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b)) {
                g_ej_740b00[7].player = i;
                g_ej_740b00[7].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -109:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b)) {
                g_ej_740b00[8].player = i;
                g_ej_740b00[8].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -110:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b)) {
                g_ej_740b00[9].player = i;
                g_ej_740b00[9].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -111:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b)) {
                g_ej_740b00[10].player = i;
                g_ej_740b00[10].value = g_ai_rule_engine_741f6c->Get_40E2A0();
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
                g_ej_740b00[0].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -102:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a, b, c)) {
                g_ej_740b00[1].player = i;
                g_ej_740b00[1].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -103:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b, c)) {
                g_ej_740b00[2].player = i;
                g_ej_740b00[2].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -104:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b, c)) {
                g_ej_740b00[3].player = i;
                g_ej_740b00[3].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -105:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b, c)) {
                g_ej_740b00[4].player = i;
                g_ej_740b00[4].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -106:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b, c)) {
                g_ej_740b00[5].player = i;
                g_ej_740b00[5].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -107:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && cb(i, a, b, c)) {
                g_ej_740b00[6].player = i;
                g_ej_740b00[6].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -108:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->id != i && !g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 0 && cb(i, a, b, c)) {
                g_ej_740b00[7].player = i;
                g_ej_740b00[7].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -109:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 3 && cb(i, a, b, c)) {
                g_ej_740b00[8].player = i;
                g_ej_740b00[8].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -110:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (!g_ej_741f70->players[i]->IsActive_48F970() && g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b, c)) {
                g_ej_740b00[9].player = i;
                g_ej_740b00[9].value = g_ai_rule_engine_741f6c->Get_40E2A0();
                return 1;
            }
        }
        break;
    case -111:
        for (i = 1; i < g_ej_741f70->numPlayers; i++) {
            if (g_ej_741f68->Stance_4AD440(i) == 1 && cb(i, a, b, c)) {
                g_ej_740b00[10].player = i;
                g_ej_740b00[10].value = g_ai_rule_engine_741f6c->Get_40E2A0();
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
MATCH_FUNC(0x553300)
int Fact_553300(int op, int x)
{
    int v = g_ej_741f5c->Sum_5812E0();
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x553380)
int Fact_553380(int op, int x)
{
    int v = g_ej_741f5c->Sum_581310();
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x553400)
int Fact_553400(int id)
{
    if (id < -397 && id > -400)
        return g_ej_741f60->Map_5612F0(id) != -1;
    return g_ej_741f68->Has_4AB180(id);
}
#undef EJ_CMP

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
MATCH_FUNC(0x553440)
int Fact_553440(int op, int x)
{
    int v = g_ej_741f68->f101e;
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x5534C0)
int Fact_5534C0(int op, int x)
{
    int v = g_ej_741f68->f101a;
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x5536E0)
int Fact_5536E0(int id)
{
    if (id < -397 && id > -400) {
        id = g_ej_741f60->Map_5612F0(id);
        if (id == -1)
            return 0;
    }
    return (unsigned char)g_ej_741f68->Can_59F7F0(id, 0, 1.0f, 1, 1, 1);
}
#undef EJ_CMP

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
MATCH_FUNC(0x553730)
int Fact_553730(int index, int id)
{
    index--;
    if (index < 0 || index >= 2)
        return 0;
    if (id != 0x48 && id != 0x75 && id != 0x9b && id != -399)
        return 0;
    if (id == -399) {
        id = g_ej_741f60->Map_5612F0(-399);
        if (id == -1)
            return 0;
    } else if (!g_ej_741f68->Has_4AB180(id)) {
        return 0;
    }
    return (unsigned char)g_ej_741f68->Can_59F7F0(id, 0, (float)g_ej_741f60->Sum_5625F0(index), 1, 1, 1);
}
#undef EJ_CMP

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
MATCH_FUNC(0x5537D0)
int Fact_5537D0(int id)
{
    return (unsigned char)((TRIBE_Player*)g_ej_741f68)->Can_59FA60(id, 0, 1, 1);
}
#undef EJ_CMP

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
MATCH_FUNC(0x5537F0)
int Fact_5537F0(int id)
{
    if (id < -270 && id > -300) {
        id = g_ej_741f60->Map_5612F0(id);
        if (id == -1)
            return 0;
    }
    return (unsigned char)g_ej_741f68->Can_59F7F0(id, 0, 1.0f, 1, 1, 1);
}
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x5538E0)
int Fact_5538E0(int index)
{
    int i = index - 1;
    if (i < 0 || i >= 2)
        return 0;
    if (!g_ej_741f68->Has_4AB180(0x1e7))
        return 0;
    if (!g_ej_741f68->Can_59F7F0(0x1e7, 0, 1.0f, 1, 1, 1))
        return 0;
    int a, b, c;
    return g_ej_741f60->Find_562920(i, &a, &b, &c, 0) != -1;
}
#undef EJ_CMP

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
MATCH_FUNC(0x553960)
int Fact_553960(int index)
{
    int i = index - 1;
    if (i < 0 || i >= 2)
        return 0;
    if (!g_ej_741f68->Has_4AB180(0x1e7))
        return 0;
    if (!g_ej_741f68->Can_59F7F0(0x1e7, 0, 1.0f, 1, 1, 0))
        return 0;
    int a, b, c;
    return g_ej_741f60->Find_562920(i, &a, &b, &c, 0) != -1;
}
#undef EJ_CMP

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
// Register-only diff: original keeps index-1 in edi and the id copy in esi (ours
// swap); tried index--, a separate id local, Map(t)/Has(t), switch, if-nesting.
// Also tried (W4-11): all 32 combos of definition order x Has(t|id) x compare
// t|id x Map(t|-399) x (t|id)==-399, id modified in place, permute.py 6 rounds
// (stuck at 13). The original also loads both args before the pushes.
// W8-5: ralog: i prio 18 > t prio 16 (i's def+test weigh +20 in blk0). Defining
// t after the index check gives the right esi/edi roles (10 diff) but then id is
// loaded after the test; inline `index - 1` (CSE temp) changed nothing.
// W12: `int t = id;` first (before i) loads both args up front like the original (8 diff,
// only esi/edi swapped): what-if says pure priority (t 16 needs >= 19, or i 18 <= 15).
// `index--; ... Open(index)` gives the right roles but dec/js instead of lea/test/jl.
// No t, id modified in place, Map(-399), noi CSE, split arms, permute: no change.
// 2026-12-21 wave 6 (6 -> 4, both twins): `int t = id;` first (both args loaded up front) plus the Can
// object in a local `g`: one more live range in the Can block raises t (prio 16 -> 18, ties i at 18 and
// wins on its later redefinition), so the roles are right. Left: g's load is scheduled before the pushes
// (orig: `mov ecx,[0x741f68]` right before the call). An inline Me() accessor, g before the s test, m/Map
// spellings: 8..13.
WIP_FUNC(0x5539E0)
int Fact_5539E0(int index, int id)
{
    int t = id;
    int i = index - 1;
    if (i < 0 || i >= 2)
        return 0;
    if (t != 0x48 && t != 0x75 && t != 0x9b && t != -399)
        return 0;
    if (t == -399) {
        t = g_ej_741f60->Map_5612F0(t);
        if (t == -1)
            return 0;
    } else if (!g_ej_741f68->Has_4AB180(t)) {
        return 0;
    }
    EJ_Slot553* s = g_ej_741f60->Open_5628D0(i);
    if (!s)
        return 0;
    EJ_Me552* g = g_ej_741f68;
    return (unsigned char)g->Can_59F7F0(t, 0, (float)s->f14, 1, 1, 1);
}
#undef EJ_CMP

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
// Same register swap as 0x5539E0 (wave 6: same fix, 6 -> 4, same g-load scheduling left).
WIP_FUNC(0x553A80)
int Fact_553A80(int index, int id)
{
    int t = id;
    int i = index - 1;
    if (i < 0 || i >= 2)
        return 0;
    if (t != 0x48 && t != 0x75 && t != 0x9b && t != -399)
        return 0;
    if (t == -399) {
        t = g_ej_741f60->Map_5612F0(t);
        if (t == -1)
            return 0;
    } else if (!g_ej_741f68->Has_4AB180(t)) {
        return 0;
    }
    EJ_Slot553* s = g_ej_741f60->Open_5628D0(i);
    if (!s)
        return 0;
    EJ_Me552* g = g_ej_741f68;
    return (unsigned char)g->Can_59F7F0(t, 0, (float)s->f14, 1, 1, 0);
}
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x553BC0)
int Fact_553BC0(int id)
{
    if (g_ej_741f68->counts_974[84] < 1)
        return 0;
    int r = 0;
    return g_ej_741f68->M_5A4D90(id, &r, 1, 1);
}
#undef EJ_CMP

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
MATCH_FUNC(0x553C00)
int Fact_553C00(int id)
{
    if (id >= 0 && id < g_ej_741f68->list_102c->count_04
        && g_ej_741f68->list_102c->table_00[id].kind_4 == 1
        && ((TRIBE_Player*)g_ej_741f68)->Can_59FA60(id, 0, 1, 1))
        return g_ej_741f60->Find_55F1B0(id) != -1;
    return 0;
}
#undef EJ_CMP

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
MATCH_FUNC(0x553C60)
int Fact_553C60(int id)
{
    if (id >= 0 && id < g_ej_741f68->list_102c->count_04
        && g_ej_741f68->list_102c->table_00[id].kind_4 == 1
        && ((TRIBE_Player*)g_ej_741f68)->Can_59FA60(id, 0, 1, 0))
        return g_ej_741f60->Find_55F1B0(id) != -1;
    return 0;
}
#undef EJ_CMP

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
MATCH_FUNC(0x553CC0)
int Fact_553CC0(int id)
{
    if (g_ej_741f68->counts_974[84] < 1)
        return 0;
    return g_ej_741f68->Can_5A4D40(id, 1, 1);
}
#undef EJ_CMP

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
MATCH_FUNC(0x553CF0)
int Fact_553CF0()
{
    if (g_ej_741f68->counts_974[82] < 1)
        return 0;
    return g_ej_741f68->Can_59FA90(1, 1) != 0;
}
#undef EJ_CMP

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
MATCH_FUNC(0x553D20)
int Fact_553D20()
{
    if (g_ej_741f68->counts_974[82] < 1)
        return 0;
    return g_ej_741f68->Can_59FA90(1, 0) != 0;
}
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x553DD0)
int Fact_553DD0(int id)
{
    if (id < -270 && id > -300) {
        id = g_ej_741f60->Map_5612F0(id);
        if (id == -1)
            return 0;
    } else if (!g_ej_741f68->Has_4AB180(id)) {
        return 0;
    }
    if (!g_ej_741f68->Can_59F7F0(id, 0, 1.0f, 0, 1, 0))
        return 0;
    return g_ej_741f60->Find_55F170(id) != -1;
}
#undef EJ_CMP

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
MATCH_FUNC(0x553E50)
int Fact_553E50(int player, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552300(player, Fact_553E50, op, x);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v = p->f101a;
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x553F20)
int Fact_553F20(int player, int id, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552AE0(player, Fact_553F20, id, op, x);
    return PlayerCount2d0_553F20(player, id, op, x);
}
#undef EJ_CMP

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
MATCH_FUNC(0x554040)
int Fact_554040(int player, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552300(player, Fact_554040, op, x);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v = p->f101c;
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554110)
int Fact_554110(int player, int id, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552AE0(player, Fact_554110, id, op, x);
    return PlayerCount974_554110(player, id, op, x);
}
#undef EJ_CMP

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
MATCH_FUNC(0x5542B0)
int Get_5542B0()
{
    return g_741f90;
}
#undef EJ_CMP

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
MATCH_FUNC(0x5542C0)
int Check_5542C0(int value)
{
    return *(unsigned char*)(((char*)ADDR(g_741f68)) + 0x155) == value;
}
#undef EJ_CMP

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
MATCH_FUNC(0x5542E0)
int Fact_5542E0(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[37];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554370)
int Fact_554370(int id, int op, int x)
{
    int v = g_ej_741f68->Count_5A4E00(id, 1);
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554400)
int Fact_554400(int id, int op, int x)
{
    int v = g_ej_741f68->Count_5A4E00(id, 2);
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x554550)
int Fact_554550(int op, int x)
{
    int v = g_ej_741f70->time_10 / 1000;
    EJ_Me552* me = g_ej_741f68;
    EJ_Obj554* o;
    switch ((int)me->attrs[6]) {
    case 1: o = ((EJ_Obj554*)me->tbl_1674->Find_539870(0)); goto have;
    case 2: o = ((EJ_Obj554*)me->tbl_1674->Find_539870(1)); goto have;
    case 3: o = ((EJ_Obj554*)me->tbl_1674->Find_539870(2));
    have:
        if (o)
            v -= o->f8 / 1000;
        break;
    }
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554630)
int Fact_554630(int op, int x)
{
    int v = g_ej_741f68->obj_84->Get_4A2060();
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x5546C0)
int Get_5546C0()
{
    return g_741f78;
}
#undef EJ_CMP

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
MATCH_FUNC(0x5546D0)
int Fact_5546D0(int op, int x)
{
    int a = g_ej_741f5c->Sum_5812E0();
    int v = g_ej_741f5c->Get_5795D0() - a;
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554770)
int Fact_554770(int op, int x)
{
    int a = g_ej_741f5c->Sum_581310();
    int v = g_ej_741f5c->Get_5795F0() - a;
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554810)
int Fact_554810(int op, int x)
{
    EJ_CMP(g_ej_741f94, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x5548B0)
extern "C" bool __cdecl sub_5548B0(int v)
{
    return *(int*)(g_741F60 + 0x104) == v;
}
#undef EJ_CMP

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
MATCH_FUNC(0x5548D0)
int Fact_5548D0(int which, int op, int x)
{
    int v = 0;
    switch (which) {
    case 0: v = g_ej_741f60->f11bc; break;
    case 3: v = g_ej_741f60->f11c8; break;
    case 2: v = g_ej_741f60->f11c4; break;
    case 1: v = g_ej_741f60->f11c0; break;
    }
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x5549A0)
bool Has_5549A0()
{
    return g_741f60->field_2064 > 0;
}
#undef EJ_CMP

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
MATCH_FUNC(0x5549C0)
int Fact_5549C0()
{
    for (int i = 1; i < g_ej_741f70->numPlayers; i++) {
        if ((g_ej_741f68->id == i || g_ej_741f68->Stance_4AD440(i)) && g_ej_741f60->b130c[i])
            return 1;
    }
    return 0;
}
#undef EJ_CMP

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
MATCH_FUNC(0x554A20)
int Fact_554A20(int id, int op, int x)
{
    int v = (int)g_ej_741f68->Get50_4AECC0(id);
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554AB0)
int Fact_554AB0(int unused, int i)
{
    if (i >= 0 && i <= 255)
        return g_ej_741758[i];
    return 0;
}
#undef EJ_CMP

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
MATCH_FUNC(0x554AD0)
int Fact_554AD0(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[0];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554B60)
int Fact_554B60(int op, int x)
{
    int v = g_ej_741f70->time_10 / 1000;
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554BF0)
int Fact_554BF0(int index, int op, int x)
{
    index--;
    if (index < 0 || index >= 2)
        return 0;
    int v = g_ej_741f60->Get_562550(index);
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554C80)
int Fact_554C80(int index, int v)
{
    return g_ej_741f60->Get_562EE0(index - 1) == v;
}
#undef EJ_CMP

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
MATCH_FUNC(0x554CA0)
int Fact_554CA0(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[3];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554D30)
int Fact_554D30(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[4];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554DC0)
int Fact_554DC0(int op, int x)
{
    EJ_Me552* me = g_ej_741f68;
    int v = me->counts_974[50] - me->counts_2d0[259] - me->counts_2d0[214];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554E50)
bool IsFirst_554E50(int value)
{
    return value == g_741f80;
}
#undef EJ_CMP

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
MATCH_FUNC(0x554E70)
bool IsSecond_554E70(int value)
{
    return value == g_741f84;
}
#undef EJ_CMP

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
MATCH_FUNC(0x554E90)
int Fact_554E90(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[40];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x554F20)
int Fact_554F20(int player)
{
    if (player < -100 && player > -206)
        return sub_551480(player, Fact_554F20);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    return p->IsActive_48F970();
}
#undef EJ_CMP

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
MATCH_FUNC(0x554F70)
int Fact_554F70(int player)
{
    if (player < -100 && player > -206)
        return sub_551480(player, Fact_554F70);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    return p->IsActive_48F970() == 0;
}
#undef EJ_CMP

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
MATCH_FUNC(0x554FC0)
int Fact_554FC0(int player)
{
    if (player < -100 && player > -206)
        return sub_551480(player, Fact_554FC0);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    return p->fa2 == 0;
}
#undef EJ_CMP

MATCH_FUNC(0x555010)
extern "C" bool __cdecl sub_555010(int v)
{
    return *(int*)(g_741F68 + 0x9c) == v;
}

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
MATCH_FUNC(0x555030)
int Fact_555030(int player)
{
    if (player < -100 && player > -206)
        return sub_551480(player, Fact_555030);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    return p->fa3;
}
#undef EJ_CMP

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
MATCH_FUNC(0x555080)
int Fact_555080(int player)
{
    if (player < -100 && player > -206)
        return sub_551480(player, Fact_555080);
    if (!g_ej_741f70->Player(player))
        return 0;
    return 1;
}
#undef EJ_CMP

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
MATCH_FUNC(0x5550D0)
int Fact_5550D0(int player, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552300(player, Fact_5550D0, op, x);
    if (!g_ej_741f70->Player(player))
        return 0;
    int v = g_ej_741f60->Get_567BC0(player);
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x5551A0)
int Fact_5551A0(int player, int id, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552AE0(player, Fact_5551A0, id, op, x);
    return PlayerCount_5551A0(player, id, op, x);
}
#undef EJ_CMP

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
MATCH_FUNC(0x555340)
int Fact_555340(int player, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_551B90(player, Fact_555340, x);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    return p->b155 == x;
}
#undef EJ_CMP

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
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x555570)
int Fact_555570(int player, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552300(player, Fact_555570, op, x);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v = g_ej_741f70->time_10 / 1000;
    EJ_Obj554* o;
    switch ((int)p->attrs[6]) {
    case 1: o = ((EJ_Obj554*)p->tbl_1674->Find_539870(0)); goto have;
    case 2: o = ((EJ_Obj554*)p->tbl_1674->Find_539870(1)); goto have;
    case 3: o = ((EJ_Obj554*)p->tbl_1674->Find_539870(2));
    have:
        if (o)
            v -= o->f8 / 1000;
        break;
    }
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x555760)
int Fact_555760(int player, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552300(player, Fact_555760, op, x);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v = (int)p->attrs[11];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x555830)
int Fact_555830(int player, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552300(player, Fact_555830, op, x);
    EJ_Player552* p = g_ej_741f70->Player(player);
    if (!p)
        return 0;
    int v = p->obj_84->Get_4A2060();
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x555980)
int Fact_555980(int player, int which, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552AE0(player, Fact_555980, which, op, x);
    if (!g_ej_741f70->Player(player))
        return 0;
    int v = 0;
    switch (which) {
    case 0: v = g_ej_741f60->rec_19c[player].a; break;
    case 3: v = g_ej_741f60->rec_19c[player].d; break;
    case 2: v = g_ej_741f60->rec_19c[player].c; break;
    case 1: v = g_ej_741f60->rec_19c[player].b; break;
    }
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x555AB0)
int Fact_555AB0(int player, int which, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552AE0(player, Fact_555AB0, which, op, x);
    if (!g_ej_741f70->Player(player))
        return 0;
    int v = 0;
    switch (which) {
    case 0: v = g_ej_741f60->rec_21c[player].a; break;
    case 3: v = g_ej_741f60->rec_21c[player].d; break;
    case 2: v = g_ej_741f60->rec_21c[player].c; break;
    case 1: v = g_ej_741f60->rec_21c[player].b; break;
    }
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x555BE0)
int Fact_555BE0(int player, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552300(player, Fact_555BE0, op, x);
    if (!g_ej_741f70->Player(player))
        return 0;
    int v = g_ej_741f60->Get_567BE0(player);
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x555CB0)
int Fact_555CB0(int player, int id, int op, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_552AE0(player, Fact_555CB0, id, op, x);
    return PlayerCount974_555CB0(player, id, op, x);
}
#undef EJ_CMP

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
MATCH_FUNC(0x555F80)
int Fact_555F80(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[11];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x556010)
int Fact_556010(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[32];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x5560A0)
int Fact_5560A0(int op, int x)
{
    float* a = g_ej_741f68->attrs;
    int v = (int)(a[32] - (a[11] + a[4]));
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x556130)
int Fact_556130(int op, int x)
{
    int v = g_ej_741f60->rec_19c[0].d;
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x5561B0)
int Get_5561B0()
{
    return g_741f7c;
}
#undef EJ_CMP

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
MATCH_FUNC(0x5561C0)
int Fact_5561C0(int id)
{
    if (id >= 0 && id < g_ej_741f68->list_102c->count_04)
        return g_ej_741f68->list_102c->table_00[id].kind_4 == 1;
    return 0;
}
#undef EJ_CMP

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
MATCH_FUNC(0x556200)
int Fact_556200(int id)
{
    if (id >= 0 && id < g_ej_741f68->list_102c->count_04)
        return g_ej_741f68->list_102c->table_00[id].kind_4 == 3;
    return 0;
}
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x5562A0)
extern "C" int __cdecl sub_5562A0(int id, int v)
{
    if (id < 1 || id > 0x100)
        return 0;
    return g_740B54[id] == v;
}
#undef EJ_CMP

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
MATCH_FUNC(0x5562D0)
int Get_5562D0()
{
    return *(int*)(((char*)ADDR(g_741f60)) + 0x1320);
}
#undef EJ_CMP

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
MATCH_FUNC(0x5562E0)
int Fact_5562E0(int op, int x)
{
    int v = g_ej_741f5c->Get_5795D0();
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x556360)
int Fact_556360(int player, int x)
{
    if (player < -100 && player > -206)
        return ForEachPlayer_551B90(player, Fact_556360, x);
    if (player >= g_ej_741f70->numPlayers)
        return 0;
    return (unsigned char)g_ej_741f68->Stance_4AD440(player) == x;
}
#undef EJ_CMP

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
MATCH_FUNC(0x5563C0)
int Fact_5563C0(int op, int x)
{
    int age = x;
    switch (age) {
    case 104: age = 2; break;
    case 101: age = 3; break;
    case 102: age = 4; break;
    case 103: age = 5; break;
    case 105: age = 6; break;
    }
    EJ_CMP(g_ej_741f8c, op, age)
}
#undef EJ_CMP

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
MATCH_FUNC(0x556490)
int Fact_556490(int op, int x)
{
    EJ_CMP(g_ej_741f88, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x556530)
int Fact_556530(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[2];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x5565C0)
int Fact_5565C0(int attr, int op, int x)
{
    int v = g_ej_741f5c->Get_579640(attr);
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x5566D0)
int Get_5566D0(int b)
{
#ifndef MATCHED_NATIVE
    return g_741f58->TimerTriggered_411B40(*(int*)((char*)g_741f68 + 0x9c), b);
#else
    return 0;
#endif
}
#undef EJ_CMP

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
MATCH_FUNC(0x5566F0)
int Get_5566F0()
{
    return *(int*)(((char*)ADDR(g_741f5c)) + 0x1074);
}
#undef EJ_CMP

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
MATCH_FUNC(0x556700)
int Fact_556700(int id)
{
    if (id < -270 && id > -300)
        return g_ej_741f60->Map_5612F0(id) != -1;
    return g_ej_741f68->Has_4AB180(id);
}
#undef EJ_CMP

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
MATCH_FUNC(0x556740)
int Fact_556740(int op, int x)
{
    int v = g_ej_741f68->f1018;
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x5567C0)
int Fact_5567C0(int op, int x)
{
    int v = g_ej_741f68->f101c;
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
#undef EJ_CMP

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
#undef EJ_CMP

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
MATCH_FUNC(0x556B00)
int Fact_556B00(int v)
{
    return v == g_ej_741f70->f200;
}
#undef EJ_CMP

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
MATCH_FUNC(0x556B20)
int Fact_556B20(int index, int op, int x)
{
    index--;
    if (index < 0 || index >= 2)
        return 0;
    int v = g_ej_741f60->Pct_562580(index);
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x556BB0)
int Fact_556BB0(int index, int op, int x)
{
    index--;
    if (index < 0 || index >= 2)
        return 0;
    int v = g_ej_741f60->Ratio_5625B0(index);
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x556C40)
int Fact_556C40(int op, int x)
{
    int v = g_ej_741f5c->Get_5795F0();
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
MATCH_FUNC(0x556CC0)
int Fact_556CC0(int op, int x)
{
    int v = (int)g_ej_741f68->attrs[1];
    EJ_CMP(v, op, x)
}
#undef EJ_CMP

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
// Symbol-number pad (docs/matching.md, "0x556D50 and the C1 symbol counter"):
// C2 orders this body's spill reloads by C1 symbol number mod 64 and only some
// offsets give the original's. Every name declared above (here or in an
// included header) shifts it. The enum costs enumerators + 1 numbers; size it
// so local `a` of sub_556D50 has number mod 64 == 34 (33..44 all match).
enum SymPad_556D50 { kSymPad556D50_0, kSymPad556D50_1, kSymPad556D50_2, kSymPad556D50_3, kSymPad556D50_4, kSymPad556D50_5, kSymPad556D50_6, kSymPad556D50_7, kSymPad556D50_8, kSymPad556D50_9, kSymPad556D50_10, kSymPad556D50_11, kSymPad556D50_12, kSymPad556D50_13, kSymPad556D50_14 };
MATCH_FUNC(0x556D50)
void __cdecl sub_556D50(int skip, int useTable, int table)
{
    int i;
    int val;
    g_741f78 = g_game_6645c4->Get_5BB140();
    g_741f7c = g_game_6645c4->Get_5BB150();
    g_741f80 = g_game_6645c4->Get_5BAD70();
    g_741f84 = g_game_6645c4->Get_5BAEA0();
    g_741f88 = g_game_6645c4->Get_5BB110();
    g_741f8c = g_game_6645c4->Get_5BB120();
    g_741f90 = g_game_6645c4->Get9AE_421800();
    g_741f94 = g_game_6645c4->Get9BE_4219E0();
    if (!g_741f8c)
        g_741f8c = 2;
    if (!g_741f88)
        g_741f88 = 1;
    if (skip)
        return;
    for (i = 1; i < g_ej_741f70->numPlayers; i++) {
        EJ_Player552* p = g_ej_741f70->players[i];
        if (!p)
            continue;
        if (useTable) {
            val = TBL_556D50(table)[i];
            if (val == -1)
                continue;
        } else {
            if (!p->IsActive_48F970())
                continue;
            if (!p->ai_1068)
                continue;
            val = *(int*)(p->ai_1068 + 0x3f48);
        }
        g_ai_rule_engine_741f6c->AddConst_40EC20(val, "my-player-number", (short)p->id);
        g_ai_rule_engine_741f6c->AddConst_40EC20(val, "my-civ", p->b155);
        int a = 0, b = 0, c = 0, d = 0;
        switch (p->b155) {
            case 1:
                a = 8;
                b = 360;
                c = 530;
                d = -278;
                break;
            case 7:
                a = 40;
                b = 361;
                c = 553;
                d = -282;
                break;
            case 13:
                a = 232;
                b = 370;
                c = 534;
                d = -271;
                break;
            case 6:
                a = 73;
                b = 362;
                c = 559;
                d = -281;
                break;
            case 2:
                a = 281;
                b = 363;
                c = 531;
                d = -273;
                break;
            case 3:
                a = 41;
                b = 365;
                c = 555;
                d = -280;
                break;
            case 5:
                a = 291;
                b = 366;
                c = 560;
                d = -275;
                break;
            case 12:
                a = 11;
                b = 371;
                c = 561;
                d = -276;
                break;
            case 8:
                a = 239;
                b = 367;
                c = 558;
                d = -272;
                break;
            case 9:
                a = 282;
                b = 368;
                c = 556;
                d = -277;
                break;
            case 4:
                a = 25;
                b = 364;
                c = 554;
                d = -274;
                break;
            case 10:
                a = 46;
                b = 369;
                c = 557;
                d = -279;
                break;
            case 11:
                a = 692;
                b = 398;
                c = 694;
                d = -283;
                break;
        }
        g_ai_rule_engine_741f6c->AddConst_40EC20(val, "my-unique-unit", a);
        g_ai_rule_engine_741f6c->AddConst_40EC20(val, "my-unique-unit-upgrade", b);
        g_ai_rule_engine_741f6c->AddConst_40EC20(val, "my-elite-unique-unit", c);
        g_ai_rule_engine_741f6c->AddConst_40EC20(val, "my-unique-unit-line", d);
    }
    if (g_741f78)
        g_ai_rule_engine_741f6c->AddFlag_40EC60("DEATH-MATCH");
    if (g_741f7c)
        g_ai_rule_engine_741f6c->AddFlag_40EC60("REGICIDE");
    for (i = 1; i < g_ej_741f70->numPlayers; i++) {
        EJ_Player552* p = g_ej_741f70->players[i];
        if (!p)
            continue;
        if (useTable) {
            val = TBL_556D50(table)[i];
            if (val == -1)
                continue;
        } else {
            if (!p->IsActive_48F970())
                continue;
            if (!p->ai_1068)
                continue;
            val = *(int*)(p->ai_1068 + 0x3f48);
        }
        switch (p->b155) {
        case 0:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "GAIA");
            break;
        case 1:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "BRITON-CIV");
            break;
        case 7:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "BYZANTINE-CIV");
            break;
        case 13:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "CELTIC-CIV");
            break;
        case 6:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "CHINESE-CIV");
            break;
        case 2:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "FRANKISH-CIV");
            break;
        case 3:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "GOTHIC-CIV");
            break;
        case 5:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "JAPANESE-CIV");
            break;
        case 12:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "MONGOL-CIV");
            break;
        case 8:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "PERSIAN-CIV");
            break;
        case 9:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "SARACEN-CIV");
            break;
        case 4:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "TEUTONIC-CIV");
            break;
        case 10:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "TURKISH-CIV");
            break;
        case 11:
            g_ai_rule_engine_741f6c->AddFlag_40EBE0(val, "VIKING-CIV");
            break;
        }
    }
    switch (g_741f80) {
    case 0:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("TINY-MAP");
        break;
    case 1:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("SMALL-MAP");
        break;
    case 2:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("MEDIUM-MAP");
        break;
    case 3:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("NORMAL-MAP");
        break;
    case 4:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("LARGE-MAP");
        break;
    case 5:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("GIANT-MAP");
        break;
    }
    switch (g_741f84) {
    case 9:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("ARABIA-MAP");
        break;
    case 10:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("ARCHIPELAGO-MAP");
        break;
    case 11:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("BALTIC-MAP");
        break;
    case 12:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("BLACK-FOREST-MAP");
        break;
    case 13:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("COASTAL-MAP");
        break;
    case 14:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("CONTINENTAL-MAP");
        break;
    case 15:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("CRATER-LAKE-MAP");
        break;
    case 16:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("FORTRESS-MAP");
        break;
    case 17:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("GOLD-RUSH-MAP");
        break;
    case 18:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("HIGHLAND-MAP");
        break;
    case 19:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("ISLANDS-MAP");
        break;
    case 20:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("MEDITERRANEAN-MAP");
        break;
    case 21:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("MIGRATION-MAP");
        break;
    case 22:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("RIVERS-MAP");
        break;
    case 23:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("TEAM-ISLANDS-MAP");
        break;
    default:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("SCENARIO-MAP");
        break;
    }
    switch (g_ej_741f70->f200) {
    case 0:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("VICTORY-STANDARD");
        break;
    case 1:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("VICTORY-CONQUEST");
        break;
    case 2:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("VICTORY-TIME-LIMIT");
        break;
    case 3:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("VICTORY-SCORE");
        break;
    case 4:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("VICTORY-CUSTOM");
        break;
    }
    switch (g_741f8c) {
    case 2:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("DARK-AGE-START");
        break;
    case 3:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("FEUDAL-AGE-START");
        break;
    case 4:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("CASTLE-AGE-START");
        break;
    case 5:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("IMPERIAL-AGE-START");
        break;
    case 6:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("POST-IMPERIAL-AGE-START");
        break;
    }
    switch (g_741f94) {
    case 4:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("DIFFICULTY-EASIEST");
        break;
    case 3:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("DIFFICULTY-EASY");
        break;
    case 2:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("DIFFICULTY-MODERATE");
        break;
    case 1:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("DIFFICULTY-HARD");
        break;
    case 0:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("DIFFICULTY-HARDEST");
        break;
    }
    switch (g_game_6645c4->Get_5BB160()) {
    case 25:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("POPULATION-CAP-25");
        break;
    case 50:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("POPULATION-CAP-50");
        break;
    case 75:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("POPULATION-CAP-75");
        break;
    case 100:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("POPULATION-CAP-100");
        break;
    case 125:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("POPULATION-CAP-125");
        break;
    case 150:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("POPULATION-CAP-150");
        break;
    case 175:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("POPULATION-CAP-175");
        break;
    case 200:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("POPULATION-CAP-200");
        break;
    }
    switch (g_741f88) {
    case 3:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("HIGH-RESOURCES-START");
        break;
    case 2:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("MEDIUM-RESOURCES-START");
        break;
    case 1:
        g_ai_rule_engine_741f6c->AddFlag_40EC60("LOW-RESOURCES-START");
        break;
    }
    if (g_game_6645c4->GetC9_421D50())
        g_ai_rule_engine_741f6c->AddFlag_40EC60("GAME-SPEED-LOCKED");
    if (g_game_6645c4->GetCA_421D60())
        g_ai_rule_engine_741f6c->AddFlag_40EC60("TEAMS-LOCKED");
}
#undef EJ_CMP
#undef TBL_556D50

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
MATCH_FUNC(0x5575D0)
void __cdecl Vocab_5575D0(TRIBE_World* w, TAIRuleEngine* s)
{
#ifndef MATCHED_NATIVE
    s->AddWord_40EBA0("not", 0);
    s->AddWord_40EBA0("and", 1);
    s->AddWord_40EBA0("xor", 2);
    s->AddWord_40EBA0("or", 3);
    s->AddWord_40EBA0("nor", 4);
    s->AddWord_40EBA0("xnor", 5);
    s->AddWord_40EBA0("nand", 6);
    s->AddConst_40ECA0("less-than", 0);
    s->AddConst_40ECA0("less-or-equal", 1);
    s->AddConst_40ECA0("greater-than", 2);
    s->AddConst_40ECA0("greater-or-equal", 3);
    s->AddConst_40ECA0("equal", 4);
    s->AddConst_40ECA0("not-equal", 5);
    s->AddConst_40ECA0("<", 0);
    s->AddConst_40ECA0("<=", 1);
    s->AddConst_40ECA0(">", 2);
    s->AddConst_40ECA0(">=", 3);
    s->AddConst_40ECA0("==", 4);
    s->AddConst_40ECA0("!=", 5);
    s->AddConst_40ECA0("any-ally", -101);
    s->AddConst_40ECA0("any-computer", -102);
    s->AddConst_40ECA0("any-computer-ally", -103);
    s->AddConst_40ECA0("any-computer-enemy", -104);
    s->AddConst_40ECA0("any-computer-neutral", -105);
    s->AddConst_40ECA0("any-enemy", -106);
    s->AddConst_40ECA0("any-human", -107);
    s->AddConst_40ECA0("any-human-ally", -108);
    s->AddConst_40ECA0("any-human-enemy", -109);
    s->AddConst_40ECA0("any-human-neutral", -110);
    s->AddConst_40ECA0("any-neutral", -111);
    s->AddConst_40ECA0("every-ally", -201);
    s->AddConst_40ECA0("every-computer", -202);
    s->AddConst_40ECA0("every-enemy", -203);
    s->AddConst_40ECA0("every-human", -204);
    s->AddConst_40ECA0("every-neutral", -205);
    s->AddConst_40ECA0("this-any-ally", 101);
    s->AddConst_40ECA0("this-any-computer", 102);
    s->AddConst_40ECA0("this-any-computer-ally", 103);
    s->AddConst_40ECA0("this-any-computer-enemy", 104);
    s->AddConst_40ECA0("this-any-computer-neutral", 105);
    s->AddConst_40ECA0("this-any-enemy", 106);
    s->AddConst_40ECA0("this-any-human", 107);
    s->AddConst_40ECA0("this-any-human-ally", 108);
    s->AddConst_40ECA0("this-any-human-enemy", 109);
    s->AddConst_40ECA0("this-any-human-neutral", 110);
    s->AddConst_40ECA0("this-any-neutral", 111);
    s->AddConst_40ECA0("trigger", 0);
    s->AddConst_40ECA0("dark-age", 104);
    s->AddConst_40ECA0("feudal-age", 101);
    s->AddConst_40ECA0("castle-age", 102);
    s->AddConst_40ECA0("imperial-age", 103);
    s->AddConst_40ECA0("post-imperial-age", 105);
    s->AddConst_40ECA0("food", 0);
    s->AddConst_40ECA0("gold", 3);
    s->AddConst_40ECA0("stone", 2);
    s->AddConst_40ECA0("wood", 1);
    s->AddConst_40ECA0("gaia", 0);
    s->AddConst_40ECA0("briton", 1);
    s->AddConst_40ECA0("byzantine", 7);
    s->AddConst_40ECA0("celtic", 13);
    s->AddConst_40ECA0("chinese", 6);
    s->AddConst_40ECA0("frankish", 2);
    s->AddConst_40ECA0("gothic", 3);
    s->AddConst_40ECA0("japanese", 5);
    s->AddConst_40ECA0("mongol", 12);
    s->AddConst_40ECA0("persian", 8);
    s->AddConst_40ECA0("saracen", 9);
    s->AddConst_40ECA0("teutonic", 4);
    s->AddConst_40ECA0("turkish", 10);
    s->AddConst_40ECA0("viking", 11);
    s->AddConst_40ECA0("ally", 0);
    s->AddConst_40ECA0("neutral", 1);
    s->AddConst_40ECA0("enemy", 3);
    s->AddConst_40ECA0("archery-range", 87);
    s->AddConst_40ECA0("barracks", 12);
    s->AddConst_40ECA0("blacksmith", 103);
    s->AddConst_40ECA0("bombard-tower", 236);
    s->AddConst_40ECA0("castle", 82);
    s->AddConst_40ECA0("monastery", 104);
    s->AddConst_40ECA0("dock", 45);
    s->AddConst_40ECA0("farm", 50);
    s->AddConst_40ECA0("fish-trap", 199);
    s->AddConst_40ECA0("fortified-wall", 155);
    s->AddConst_40ECA0("gate", 487);
    s->AddConst_40ECA0("guard-tower", 234);
    s->AddConst_40ECA0("house", 70);
    s->AddConst_40ECA0("keep", 235);
    s->AddConst_40ECA0("lumber-camp", 562);
    s->AddConst_40ECA0("market", 84);
    s->AddConst_40ECA0("mill", 68);
    s->AddConst_40ECA0("mining-camp", 584);
    s->AddConst_40ECA0("outpost", 598);
    s->AddConst_40ECA0("palisade-wall", 72);
    s->AddConst_40ECA0("siege-workshop", 49);
    s->AddConst_40ECA0("stable", 101);
    s->AddConst_40ECA0("stone-wall", 117);
    s->AddConst_40ECA0("town-center", 109);
    s->AddConst_40ECA0("university", 209);
    s->AddConst_40ECA0("watch-tower", 79);
    s->AddConst_40ECA0("wonder", 276);
    s->AddConst_40ECA0("arbalest", 492);
    s->AddConst_40ECA0("archer", 4);
    s->AddConst_40ECA0("cavalry-archer", 39);
    s->AddConst_40ECA0("crossbowman", 24);
    s->AddConst_40ECA0("elite-skirmisher", 6);
    s->AddConst_40ECA0("hand-cannoneer", 5);
    s->AddConst_40ECA0("heavy-cavalry-archer", 474);
    s->AddConst_40ECA0("skirmisher", 7);
    s->AddConst_40ECA0("champion", 567);
    s->AddConst_40ECA0("long-swordsman", 77);
    s->AddConst_40ECA0("man-at-arms", 75);
    s->AddConst_40ECA0("militiaman", 74);
    s->AddConst_40ECA0("pikeman", 358);
    s->AddConst_40ECA0("spearman", 93);
    s->AddConst_40ECA0("two-handed-swordsman", 473);
    s->AddConst_40ECA0("berserk", 692);
    s->AddConst_40ECA0("cataphract", 40);
    s->AddConst_40ECA0("chu-ko-nu", 73);
    s->AddConst_40ECA0("elite-berserk", 694);
    s->AddConst_40ECA0("elite-cataphract", 553);
    s->AddConst_40ECA0("elite-chu-ko-nu", 559);
    s->AddConst_40ECA0("elite-huskarl", 555);
    s->AddConst_40ECA0("elite-janissary", 557);
    s->AddConst_40ECA0("elite-longbowman", 530);
    s->AddConst_40ECA0("elite-mameluke", 556);
    s->AddConst_40ECA0("elite-mangudai", 561);
    s->AddConst_40ECA0("elite-samurai", 560);
    s->AddConst_40ECA0("elite-teutonic-knight", 554);
    s->AddConst_40ECA0("elite-throwing-axeman", 531);
    s->AddConst_40ECA0("elite-war-elephant", 558);
    s->AddConst_40ECA0("elite-woad-raider", 534);
    s->AddConst_40ECA0("huskarl", 41);
    s->AddConst_40ECA0("janissary", 46);
    s->AddConst_40ECA0("longbowman", 8);
    s->AddConst_40ECA0("mameluke", 282);
    s->AddConst_40ECA0("mangudai", 11);
    s->AddConst_40ECA0("samurai", 291);
    s->AddConst_40ECA0("teutonic-knight", 25);
    s->AddConst_40ECA0("throwing-axeman", 281);
    s->AddConst_40ECA0("trebuchet", 331);
    s->AddConst_40ECA0("war-elephant", 239);
    s->AddConst_40ECA0("woad-raider", 232);
    s->AddConst_40ECA0("monk", 125);
    s->AddConst_40ECA0("cannon-galleon", 420);
    s->AddConst_40ECA0("demolition-ship", 527);
    s->AddConst_40ECA0("elite-cannon-galleon", 691);
    s->AddConst_40ECA0("elite-longboat", 533);
    s->AddConst_40ECA0("fast-fire-ship", 532);
    s->AddConst_40ECA0("fire-ship", 529);
    s->AddConst_40ECA0("fishing-ship", 13);
    s->AddConst_40ECA0("galleon", 442);
    s->AddConst_40ECA0("galley", 539);
    s->AddConst_40ECA0("heavy-demolition-ship", 528);
    s->AddConst_40ECA0("longboat", 250);
    s->AddConst_40ECA0("trade-cog", 17);
    s->AddConst_40ECA0("transport-ship", 545);
    s->AddConst_40ECA0("war-galley", 21);
    s->AddConst_40ECA0("trade-cart", 128);
    s->AddConst_40ECA0("battering-ram", 35);
    s->AddConst_40ECA0("bombard-cannon", 36);
    s->AddConst_40ECA0("capped-ram", 422);
    s->AddConst_40ECA0("heavy-scorpion", 542);
    s->AddConst_40ECA0("mangonel", 280);
    s->AddConst_40ECA0("onager", 550);
    s->AddConst_40ECA0("scorpion", 279);
    s->AddConst_40ECA0("siege-ram", 548);
    s->AddConst_40ECA0("siege-onager", 588);
    s->AddConst_40ECA0("camel", 329);
    s->AddConst_40ECA0("cavalier", 283);
    s->AddConst_40ECA0("heavy-camel", 330);
    s->AddConst_40ECA0("knight", 38);
    s->AddConst_40ECA0("light-cavalry", 546);
    s->AddConst_40ECA0("paladin", 569);
    s->AddConst_40ECA0("scout-cavalry", 448);
    s->AddConst_40ECA0("villager", 83);
    s->AddConst_40ECA0("ri-arbalest", 237);
    s->AddConst_40ECA0("ri-crossbow", 100);
    s->AddConst_40ECA0("ri-elite-skirmisher", 98);
    s->AddConst_40ECA0("ri-hand-cannon", 85);
    s->AddConst_40ECA0("ri-heavy-cavalry-archer", 218);
    s->AddConst_40ECA0("ri-champion", 264);
    s->AddConst_40ECA0("ri-long-swordsman", 207);
    s->AddConst_40ECA0("ri-man-at-arms", 222);
    s->AddConst_40ECA0("ri-pikeman", 197);
    s->AddConst_40ECA0("ri-squires", 215);
    s->AddConst_40ECA0("ri-tracking", 90);
    s->AddConst_40ECA0("ri-two-handed-swordsman", 217);
    s->AddConst_40ECA0("ri-blast-furnace", 75);
    s->AddConst_40ECA0("ri-bodkin-arrow", 200);
    s->AddConst_40ECA0("ri-bracer", 201);
    s->AddConst_40ECA0("ri-chain-barding", 82);
    s->AddConst_40ECA0("ri-chain-mail", 76);
    s->AddConst_40ECA0("ri-fletching", 199);
    s->AddConst_40ECA0("ri-forging", 67);
    s->AddConst_40ECA0("ri-iron-casting", 68);
    s->AddConst_40ECA0("ri-leather-archer-armor", 212);
    s->AddConst_40ECA0("ri-padded-archer-armor", 211);
    s->AddConst_40ECA0("ri-plate-barding", 80);
    s->AddConst_40ECA0("ri-plate-mail", 77);
    s->AddConst_40ECA0("ri-ring-archer-armor", 219);
    s->AddConst_40ECA0("ri-scale-barding", 81);
    s->AddConst_40ECA0("ri-scale-mail", 74);
    s->AddConst_40ECA0("ri-conscription", 315);
    s->AddConst_40ECA0("ri-hoardings", 379);
    s->AddConst_40ECA0("ri-sappers", 321);
    s->AddConst_40ECA0("ri-elite-berserk", 398);
    s->AddConst_40ECA0("ri-elite-cataphract", 361);
    s->AddConst_40ECA0("ri-elite-chu-ko-nu", 362);
    s->AddConst_40ECA0("ri-elite-huskarl", 365);
    s->AddConst_40ECA0("ri-elite-janissary", 369);
    s->AddConst_40ECA0("ri-elite-longbowman", 360);
    s->AddConst_40ECA0("ri-elite-mameluke", 368);
    s->AddConst_40ECA0("ri-elite-mangudai", 371);
    s->AddConst_40ECA0("ri-elite-samurai", 366);
    s->AddConst_40ECA0("ri-elite-teutonic-knight", 364);
    s->AddConst_40ECA0("ri-elite-throwing-axeman", 363);
    s->AddConst_40ECA0("ri-elite-war-elephant", 367);
    s->AddConst_40ECA0("ri-elite-woad-raider", 370);
    s->AddConst_40ECA0("ri-atonement", 319);
    s->AddConst_40ECA0("ri-block-printing", 230);
    s->AddConst_40ECA0("ri-faith", 45);
    s->AddConst_40ECA0("ri-fervor", 252);
    s->AddConst_40ECA0("ri-illumination", 233);
    s->AddConst_40ECA0("ri-redemption", 316);
    s->AddConst_40ECA0("ri-sanctity", 231);
    s->AddConst_40ECA0("ri-cannon-galleon", 37);
    s->AddConst_40ECA0("ri-careening", 374);
    s->AddConst_40ECA0("ri-deck-guns", 376);
    s->AddConst_40ECA0("ri-dry-dock", 375);
    s->AddConst_40ECA0("ri-fast-fire-ship", 246);
    s->AddConst_40ECA0("ri-galleon", 35);
    s->AddConst_40ECA0("ri-heavy-demolition-ship", 244);
    s->AddConst_40ECA0("ri-shipwright", 373);
    s->AddConst_40ECA0("ri-war-galley", 34);
    s->AddConst_40ECA0("ri-elite-longboat", 372);
    s->AddConst_40ECA0("ri-bow-saw", 203);
    s->AddConst_40ECA0("ri-double-bit-axe", 202);
    s->AddConst_40ECA0("ri-two-man-saw", 221);
    s->AddConst_40ECA0("ri-banking", 17);
    s->AddConst_40ECA0("ri-cartography", 19);
    s->AddConst_40ECA0("ri-coinage", 23);
    s->AddConst_40ECA0("ri-guilds", 15);
    s->AddConst_40ECA0("ri-crop-rotation", 12);
    s->AddConst_40ECA0("ri-heavy-plow", 13);
    s->AddConst_40ECA0("ri-horse-collar", 14);
    s->AddConst_40ECA0("ri-gold-mining", 55);
    s->AddConst_40ECA0("ri-gold-shaft-mining", 182);
    s->AddConst_40ECA0("ri-stone-mining", 278);
    s->AddConst_40ECA0("ri-stone-shaft-mining", 279);
    s->AddConst_40ECA0("ri-bombard-cannon", 188);
    s->AddConst_40ECA0("ri-heavy-scorpion", 239);
    s->AddConst_40ECA0("ri-capped-ram", 96);
    s->AddConst_40ECA0("ri-onager", 257);
    s->AddConst_40ECA0("ri-scorpion", 94);
    s->AddConst_40ECA0("ri-siege-onager", 320);
    s->AddConst_40ECA0("ri-siege-ram", 255);
    s->AddConst_40ECA0("ri-cavalier", 209);
    s->AddConst_40ECA0("ri-heavy-camel", 236);
    s->AddConst_40ECA0("ri-husbandry", 39);
    s->AddConst_40ECA0("ri-light-cavalry", 254);
    s->AddConst_40ECA0("ri-paladin", 265);
    s->AddConst_40ECA0("ri-hand-cart", 249);
    s->AddConst_40ECA0("ri-loom", 22);
    s->AddConst_40ECA0("ri-town-patrol", 280);
    s->AddConst_40ECA0("ri-town-watch", 8);
    s->AddConst_40ECA0("ri-wheel-barrow", 213);
    s->AddConst_40ECA0("ri-architecture", 51);
    s->AddConst_40ECA0("ri-ballistics", 93);
    s->AddConst_40ECA0("ri-bombard-tower", 64);
    s->AddConst_40ECA0("ri-chemistry", 47);
    s->AddConst_40ECA0("ri-fortified-wall", 194);
    s->AddConst_40ECA0("ri-guard-tower", 140);
    s->AddConst_40ECA0("ri-heated-shot", 380);
    s->AddConst_40ECA0("ri-keep", 63);
    s->AddConst_40ECA0("ri-masonry", 50);
    s->AddConst_40ECA0("ri-murder-holes", 322);
    s->AddConst_40ECA0("ri-siege-engineers", 377);
    s->AddConst_40ECA0("ri-stonecutting", 54);
    s->AddConst_40ECA0("stone-wall-line", -399);
    s->AddConst_40ECA0("watch-tower-line", -398);
    s->AddConst_40ECA0("archer-line", -299);
    s->AddConst_40ECA0("cavalry-archer-line", -298);
    s->AddConst_40ECA0("skirmisher-line", -297);
    s->AddConst_40ECA0("militiaman-line", -296);
    s->AddConst_40ECA0("spearman-line", -295);
    s->AddConst_40ECA0("demolition-ship-line", -294);
    s->AddConst_40ECA0("fire-ship-line", -293);
    s->AddConst_40ECA0("galley-line", -292);
    s->AddConst_40ECA0("battering-ram-line", -291);
    s->AddConst_40ECA0("mangonel-line", -290);
    s->AddConst_40ECA0("scorpion-line", -289);
    s->AddConst_40ECA0("camel-line", -288);
    s->AddConst_40ECA0("knight-line", -287);
    s->AddConst_40ECA0("scout-cavalry-line", -286);
    s->AddConst_40ECA0("cannon-galleon-line", -285);
    s->AddConst_40ECA0("longboat-line", -284);
    s->AddConst_40ECA0("berserk-line", -283);
    s->AddConst_40ECA0("cataphract-line", -282);
    s->AddConst_40ECA0("chu-ko-nu-line", -281);
    s->AddConst_40ECA0("huskarl-line", -280);
    s->AddConst_40ECA0("janissary-line", -279);
    s->AddConst_40ECA0("longbowman-line", -278);
    s->AddConst_40ECA0("mameluke-line", -277);
    s->AddConst_40ECA0("mangudai-line", -276);
    s->AddConst_40ECA0("samurai-line", -275);
    s->AddConst_40ECA0("teutonic-knight-line", -274);
    s->AddConst_40ECA0("throwing-axeman-line", -273);
    s->AddConst_40ECA0("war-elephant-line", -272);
    s->AddConst_40ECA0("woad-raider-line", -271);
    s->AddConst_40ECA0("easiest", 4);
    s->AddConst_40ECA0("easy", 3);
    s->AddConst_40ECA0("moderate", 2);
    s->AddConst_40ECA0("hard", 1);
    s->AddConst_40ECA0("hardest", 0);
    s->AddConst_40ECA0("tiny", 0);
    s->AddConst_40ECA0("small", 1);
    s->AddConst_40ECA0("medium", 2);
    s->AddConst_40ECA0("normal", 3);
    s->AddConst_40ECA0("large", 4);
    s->AddConst_40ECA0("giant", 5);
    s->AddConst_40ECA0("arabia", 9);
    s->AddConst_40ECA0("archipelago", 10);
    s->AddConst_40ECA0("baltic", 11);
    s->AddConst_40ECA0("black-forest", 12);
    s->AddConst_40ECA0("coastal", 13);
    s->AddConst_40ECA0("continental", 14);
    s->AddConst_40ECA0("crater-lake", 15);
    s->AddConst_40ECA0("fortress", 16);
    s->AddConst_40ECA0("gold-rush", 17);
    s->AddConst_40ECA0("highland", 18);
    s->AddConst_40ECA0("islands", 19);
    s->AddConst_40ECA0("mediterranean", 20);
    s->AddConst_40ECA0("migration", 21);
    s->AddConst_40ECA0("rivers", 22);
    s->AddConst_40ECA0("team-islands", 23);
    s->AddConst_40ECA0("scenario-map", -1);
    s->AddConst_40ECA0("low-resources", 1);
    s->AddConst_40ECA0("medium-resources", 2);
    s->AddConst_40ECA0("high-resources", 3);
    s->AddConst_40ECA0("standard", 0);
    s->AddConst_40ECA0("conquest", 1);
    s->AddConst_40ECA0("time-limit", 2);
    s->AddConst_40ECA0("score", 3);
    s->AddConst_40ECA0("custom", 4);
    s->AddConst_40ECA0("ability-to-dodge-missiles", 0);
    s->AddConst_40ECA0("ability-to-maintain-distance", 1);
    s->AddConst_40ECA0("sn-percent-civilian-explorers", 0);
    s->AddConst_40ECA0("sn-percent-civilian-builders", 1);
    s->AddConst_40ECA0("sn-percent-civilian-gatherers", 2);
    s->AddConst_40ECA0("sn-cap-civilian-explorers", 3);
    s->AddConst_40ECA0("sn-cap-civilian-builders", 4);
    s->AddConst_40ECA0("sn-cap-civilian-gatherers", 5);
    s->AddConst_40ECA0("sn-minimum-attack-group-size", 16);
    s->AddConst_40ECA0("sn-total-number-explorers", 18);
    s->AddConst_40ECA0("sn-percent-enemy-sighted-response", 19);
    s->AddConst_40ECA0("sn-enemy-sighted-response-distance", 20);
    s->AddConst_40ECA0("sn-sentry-distance", 22);
    s->AddConst_40ECA0("sn-relic-return-distance", 23);
    s->AddConst_40ECA0("sn-minimum-defend-group-size", 25);
    s->AddConst_40ECA0("sn-maximum-attack-group-size", 26);
    s->AddConst_40ECA0("sn-maximum-defend-group-size", 28);
    s->AddConst_40ECA0("sn-minimum-peace-like-level", 29);
    s->AddConst_40ECA0("sn-percent-exploration-required", 32);
    s->AddConst_40ECA0("sn-zero-priority-distance", 34);
    s->AddConst_40ECA0("sn-minimum-civilian-explorers", 35);
    s->AddConst_40ECA0("sn-number-attack-groups", 36);
    s->AddConst_40ECA0("sn-number-defend-groups", 38);
    s->AddConst_40ECA0("sn-attack-group-gather-spacing", 41);
    s->AddConst_40ECA0("sn-number-explore-groups", 42);
    s->AddConst_40ECA0("sn-minimum-explore-group-size", 43);
    s->AddConst_40ECA0("sn-maximum-explore-group-size", 44);
    s->AddConst_40ECA0("sn-gold-defend-priority", 50);
    s->AddConst_40ECA0("sn-stone-defend-priority", 51);
    s->AddConst_40ECA0("sn-forage-defend-priority", 52);
    s->AddConst_40ECA0("sn-relic-defend-priority", 55);
    s->AddConst_40ECA0("sn-town-defend-priority", 56);
    s->AddConst_40ECA0("sn-defense-distance", 57);
    s->AddConst_40ECA0("sn-number-boat-attack-groups", 58);
    s->AddConst_40ECA0("sn-minimum-boat-attack-group-size", 59);
    s->AddConst_40ECA0("sn-maximum-boat-attack-group-size", 60);
    s->AddConst_40ECA0("sn-number-boat-explore-groups", 61);
    s->AddConst_40ECA0("sn-minimum-boat-explore-group-size", 62);
    s->AddConst_40ECA0("sn-maximum-boat-explore-group-size", 63);
    s->AddConst_40ECA0("sn-number-boat-defend-groups", 67);
    s->AddConst_40ECA0("sn-minimum-boat-defend-group-size", 68);
    s->AddConst_40ECA0("sn-maximum-boat-defend-group-size", 69);
    s->AddConst_40ECA0("sn-dock-defend-priority", 70);
    s->AddConst_40ECA0("sn-sentry-distance-variation", 72);
    s->AddConst_40ECA0("sn-minimum-town-size", 73);
    s->AddConst_40ECA0("sn-maximum-town-size", 74);
    s->AddConst_40ECA0("sn-group-commander-selection-method", 75);
    s->AddConst_40ECA0("sn-consecutive-idle-unit-limit", 76);
    s->AddConst_40ECA0("sn-target-evaluation-distance", 77);
    s->AddConst_40ECA0("sn-target-evaluation-hitpoints", 78);
    s->AddConst_40ECA0("sn-target-evaluation-damage-capability", 79);
    s->AddConst_40ECA0("sn-target-evaluation-kills", 80);
    s->AddConst_40ECA0("sn-target-evaluation-ally-proximity", 81);
    s->AddConst_40ECA0("sn-target-evaluation-rof", 82);
    s->AddConst_40ECA0("sn-target-evaluation-randomness", 83);
    s->AddConst_40ECA0("sn-camp-max-distance", 86);
    s->AddConst_40ECA0("sn-mill-max-distance", 87);
    s->AddConst_40ECA0("sn-target-evaluation-attack-attempts", 89);
    s->AddConst_40ECA0("sn-target-evaluation-range", 90);
    s->AddConst_40ECA0("sn-defend-overlap-distance", 92);
    s->AddConst_40ECA0("sn-scale-minimum-attack-group-size", 93);
    s->AddConst_40ECA0("sn-scale-maximum-attack-group-size", 94);
    s->AddConst_40ECA0("sn-attack-group-size-randomness", 98);
    s->AddConst_40ECA0("sn-scaling-frequency", 99);
    s->AddConst_40ECA0("sn-maximum-gaia-attack-response", 100);
    s->AddConst_40ECA0("sn-build-frequency", 101);
    s->AddConst_40ECA0("sn-attack-separation-time-randomness", 102);
    s->AddConst_40ECA0("sn-attack-intelligence", 103);
    s->AddConst_40ECA0("sn-initial-attack-delay", 104);
    s->AddConst_40ECA0("sn-save-scenario-information", 105);
    s->AddConst_40ECA0("sn-special-attack-type1", 106);
    s->AddConst_40ECA0("sn-special-attack-influence1", 109);
    s->AddConst_40ECA0("sn-minimum-water-body-size-for-dock", 112);
    s->AddConst_40ECA0("sn-number-build-attempts-before-skip", 114);
    s->AddConst_40ECA0("sn-max-skips-per-attempt", 115);
    s->AddConst_40ECA0("sn-food-gatherer-percentage", 117);
    s->AddConst_40ECA0("sn-gold-gatherer-percentage", 118);
    s->AddConst_40ECA0("sn-stone-gatherer-percentage", 119);
    s->AddConst_40ECA0("sn-wood-gatherer-percentage", 120);
    s->AddConst_40ECA0("sn-target-evaluation-continent", 122);
    s->AddConst_40ECA0("sn-target-evaluation-siege-weapon", 123);
    s->AddConst_40ECA0("sn-group-leader-defense-distance", 131);
    s->AddConst_40ECA0("sn-initial-attack-delay-type", 134);
    s->AddConst_40ECA0("sn-blot-exploration-map", 135);
    s->AddConst_40ECA0("sn-blot-size", 136);
    s->AddConst_40ECA0("sn-intelligent-gathering", 142);
    s->AddConst_40ECA0("sn-task-ungrouped-soldiers", 143);
    s->AddConst_40ECA0("sn-target-evaluation-boat", 144);
    s->AddConst_40ECA0("sn-number-enemy-objects-required", 145);
    s->AddConst_40ECA0("sn-number-max-skip-cycles", 146);
    s->AddConst_40ECA0("sn-retask-gather-amount", 148);
    s->AddConst_40ECA0("sn-max-retask-gather-amount", 149);
    s->AddConst_40ECA0("sn-max-build-plan-gatherer-percentage", 160);
    s->AddConst_40ECA0("sn-food-dropsite-distance", 163);
    s->AddConst_40ECA0("sn-wood-dropsite-distance", 164);
    s->AddConst_40ECA0("sn-stone-dropsite-distance", 165);
    s->AddConst_40ECA0("sn-gold-dropsite-distance", 166);
    s->AddConst_40ECA0("sn-initial-exploration-required", 167);
    s->AddConst_40ECA0("sn-random-placement-factor", 168);
    s->AddConst_40ECA0("sn-required-forest-tiles", 169);
    s->AddConst_40ECA0("sn-attack-diplomacy-impact", 178);
    s->AddConst_40ECA0("sn-percent-half-exploration", 179);
    s->AddConst_40ECA0("sn-target-evaluation-time-kill-ratio", 184);
    s->AddConst_40ECA0("sn-target-evaluation-in-progress", 185);
    s->AddConst_40ECA0("sn-attack-winning-player", 188);
    s->AddConst_40ECA0("sn-coop-share-information", 194);
    s->AddConst_40ECA0("sn-attack-winning-player-factor", 195);
    s->AddConst_40ECA0("sn-coop-share-attacking", 196);
    s->AddConst_40ECA0("sn-coop-share-attacking-interval", 197);
    s->AddConst_40ECA0("sn-percentage-explore-exterminators", 200);
    s->AddConst_40ECA0("sn-track-player-history", 201);
    s->AddConst_40ECA0("sn-minimum-dropsite-buffer", 202);
    s->AddConst_40ECA0("sn-use-by-type-max-gathering", 203);
    s->AddConst_40ECA0("sn-minimum-boar-hunt-group-size", 204);
    s->AddConst_40ECA0("sn-minimum-amount-for-trading", 216);
    s->AddConst_40ECA0("sn-easiest-reaction-percentage", 218);
    s->AddConst_40ECA0("sn-easier-reaction-percentage", 219);
    s->AddConst_40ECA0("sn-hits-before-alliance-change", 221);
    s->AddConst_40ECA0("sn-allow-civilian-defense", 225);
    s->AddConst_40ECA0("sn-number-forward-builders", 226);
    s->AddConst_40ECA0("sn-percent-attack-soldiers", 227);
    s->AddConst_40ECA0("sn-percent-attack-boats", 228);
    s->AddConst_40ECA0("sn-do-not-scale-for-difficulty-level", 229);
    s->AddConst_40ECA0("sn-group-form-distance", 230);
    s->AddConst_40ECA0("sn-ignore-attack-group-under-attack", 231);
    s->AddConst_40ECA0("sn-gather-defense-units", 232);
    s->AddConst_40ECA0("sn-maximum-wood-drop-distance", 233);
    s->AddConst_40ECA0("sn-maximum-food-drop-distance", 234);
    s->AddConst_40ECA0("sn-maximum-hunt-drop-distance", 235);
    s->AddConst_40ECA0("sn-maximum-fish-boat-drop-distance", 236);
    s->AddConst_40ECA0("sn-maximum-gold-drop-distance", 237);
    s->AddConst_40ECA0("sn-maximum-stone-drop-distance", 238);
    s->AddOp_40ECE0("true", 3, 0, (int)C_cluster_456360::Get_5532F0);
    s->AddOp_40ECE0("false", 3, 0, (int)False_409A10);
    if (g_ej_ver_741f9c >= 0.21f) {
        s->AddOp_40ECE0("trace-fact", 1, 1, (int)C_cluster_456360::Get_5532F0);
    }
    if (g_ej_ver_741f9c >= 0.06f) {
        s->AddOp_40ECE0("attack-soldier-count", 1, 2, (int)Fact_553300);
        if (g_ej_ver_741f9c >= 0.06f) {
            s->AddOp_40ECE0("attack-warboat-count", 1, 2, (int)Fact_553380);
        }
    }
    s->AddOp_40ECE0("building-available", 1, 1, (int)Fact_553400);
    s->AddOp_40ECE0("building-count", 1, 2, (int)Fact_553440);
    s->AddOp_40ECE0("building-count-total", 1, 2, (int)Fact_5534C0);
    s->AddOp_40ECE0("building-type-count", 1, 3, (int)Fact_553540);
    s->AddOp_40ECE0("building-type-count-total", 1, 3, (int)Fact_553610);
    s->AddOp_40ECE0("can-afford-building", 1, 1, (int)Fact_5536E0);
    if (g_ej_ver_741f9c >= 0.24f) {
        s->AddOp_40ECE0("can-afford-complete-wall", 1, 2, (int)Fact_553730);
    }
    s->AddOp_40ECE0("can-afford-research", 1, 1, (int)Fact_5537D0);
    s->AddOp_40ECE0("can-afford-unit", 1, 1, (int)Fact_5537F0);
    s->AddOp_40ECE0("can-build", 1, 1, (int)Fact_553840);
    if (g_ej_ver_741f9c >= 0.1f) {
        s->AddOp_40ECE0("can-build-gate", 1, 1, (int)Fact_5538E0);
        if (g_ej_ver_741f9c >= 0.1f) {
            s->AddOp_40ECE0("can-build-gate-with-escrow", 1, 1, (int)Fact_553960);
        }
    }
    if (g_ej_ver_741f9c >= 0.11f) {
        s->AddOp_40ECE0("can-build-wall", 1, 2, (int)Fact_5539E0);
        if (g_ej_ver_741f9c >= 0.11f) {
            s->AddOp_40ECE0("can-build-wall-with-escrow", 1, 2, (int)Fact_553A80);
        }
    }
    s->AddOp_40ECE0("can-build-with-escrow", 1, 1, (int)Fact_553B20);
    s->AddOp_40ECE0("can-buy-commodity", 1, 1, (int)Fact_553BC0);
    s->AddOp_40ECE0("can-research", 1, 1, (int)Fact_553C00);
    s->AddOp_40ECE0("can-research-with-escrow", 1, 1, (int)Fact_553C60);
    s->AddOp_40ECE0("can-sell-commodity", 1, 1, (int)Fact_553CC0);
    if (g_ej_ver_741f9c >= 0.04f) {
        s->AddOp_40ECE0("can-spy", 1, 0, (int)Fact_553CF0);
        if (g_ej_ver_741f9c >= 0.04f) {
            s->AddOp_40ECE0("can-spy-with-escrow", 1, 0, (int)Fact_553D20);
        }
    }
    s->AddOp_40ECE0("can-train", 1, 1, (int)Fact_553D50);
    s->AddOp_40ECE0("can-train-with-escrow", 1, 1, (int)Fact_553DD0);
    if (g_ej_ver_741f9c >= 0.17f) {
        s->AddOp_40ECE0("cc-players-building-count", 1, 3, (int)Fact_553E50);
        if (g_ej_ver_741f9c >= 0.17f) {
            s->AddOp_40ECE0("cc-players-building-type-count", 1, 4, (int)Fact_553F20);
            if (g_ej_ver_741f9c >= 0.17f) {
                s->AddOp_40ECE0("cc-players-unit-count", 1, 3, (int)Fact_554040);
                if (g_ej_ver_741f9c >= 0.17f) {
                    s->AddOp_40ECE0("cc-players-unit-type-count", 1, 4, (int)Fact_554110);
                }
            }
        }
    }
    s->AddOp_40ECE0("cheats-enabled", 3, 0, (int)Get_5542B0);
    s->AddOp_40ECE0("civ-selected", 1, 1, (int)Check_5542C0);
    s->AddOp_40ECE0("civilian-population", 1, 2, (int)Fact_5542E0);
    s->AddOp_40ECE0("commodity-buying-price", 1, 3, (int)Fact_554370);
    s->AddOp_40ECE0("commodity-selling-price", 1, 3, (int)Fact_554400);
    s->AddOp_40ECE0("current-age", 1, 2, (int)Fact_554490);
    s->AddOp_40ECE0("current-age-time", 1, 2, (int)Fact_554550);
    s->AddOp_40ECE0("current-score", 1, 2, (int)Fact_554630);
    if (g_ej_ver_741f9c >= 0.13f) {
        s->AddOp_40ECE0("death-match-game", 1, 0, (int)Get_5546C0);
    }
    if (g_ej_ver_741f9c >= 0.09f) {
        s->AddOp_40ECE0("defend-soldier-count", 1, 2, (int)Fact_5546D0);
        if (g_ej_ver_741f9c >= 0.09f) {
            s->AddOp_40ECE0("defend-warboat-count", 1, 2, (int)Fact_554770);
        }
    }
    s->AddOp_40ECE0("difficulty", 1, 2, (int)Fact_554810);
    s->AddOp_40ECE0("doctrine", 1, 1, (int)sub_5548B0);
    s->AddOp_40ECE0("dropsite-min-distance", 1, 3, (int)Fact_5548D0);
    if (g_ej_ver_741f9c >= 0.19f) {
        s->AddOp_40ECE0("enemy-buildings-in-town", 1, 0, (int)Has_5549A0);
    }
    if (g_ej_ver_741f9c >= 0.25f) {
        s->AddOp_40ECE0("enemy-captured-relics", 1, 0, (int)Fact_5549C0);
    }
    s->AddOp_40ECE0("escrow-amount", 1, 3, (int)Fact_554A20);
    s->AddOp_40ECE0("event-detected", 1, 2, (int)Fact_554AB0);
    s->AddOp_40ECE0("food-amount", 1, 2, (int)Fact_554AD0);
    s->AddOp_40ECE0("game-time", 1, 2, (int)Fact_554B60);
    if (g_ej_ver_741f9c >= 0.26f) {
        s->AddOp_40ECE0("gate-count", 1, 3, (int)Fact_554BF0);
    }
    s->AddOp_40ECE0("goal", 1, 2, (int)Fact_554C80);
    s->AddOp_40ECE0("gold-amount", 1, 2, (int)Fact_554CA0);
    s->AddOp_40ECE0("housing-headroom", 1, 2, (int)Fact_554D30);
    s->AddOp_40ECE0("idle-farm-count", 1, 2, (int)Fact_554DC0);
    s->AddOp_40ECE0("map-size", 1, 1, (int)IsFirst_554E50);
    s->AddOp_40ECE0("map-type", 1, 1, (int)IsSecond_554E70);
    s->AddOp_40ECE0("military-population", 1, 2, (int)Fact_554E90);
    s->AddOp_40ECE0("player-computer", 1, 1, (int)Fact_554F20);
    s->AddOp_40ECE0("player-human", 1, 1, (int)Fact_554F70);
    s->AddOp_40ECE0("player-in-game", 1, 1, (int)Fact_554FC0);
    s->AddOp_40ECE0("player-number", 1, 1, (int)sub_555010);
    s->AddOp_40ECE0("player-resigned", 1, 1, (int)Fact_555030);
    s->AddOp_40ECE0("player-valid", 1, 1, (int)Fact_555080);
    s->AddOp_40ECE0("players-achievements", 1, 4, (int)False_409A10);
    s->AddOp_40ECE0("players-building-count", 1, 3, (int)Fact_5550D0);
    s->AddOp_40ECE0("players-building-type-count", 1, 4, (int)Fact_5551A0);
    s->AddOp_40ECE0("players-civ", 1, 2, (int)Fact_555340);
    if (g_ej_ver_741f9c >= 0.04f) {
        s->AddOp_40ECE0("players-civilian-population", 1, 3, (int)Fact_5553A0);
    }
    s->AddOp_40ECE0("players-current-age", 1, 3, (int)Fact_555470);
    s->AddOp_40ECE0("players-current-age-time", 1, 3, (int)Fact_555570);
    if (g_ej_ver_741f9c >= 0.04f) {
        s->AddOp_40ECE0("players-military-population", 1, 3, (int)Fact_555690);
    }
    s->AddOp_40ECE0("players-population", 1, 3, (int)Fact_555760);
    s->AddOp_40ECE0("players-score", 1, 3, (int)Fact_555830);
    s->AddOp_40ECE0("players-stance", 1, 2, (int)Fact_555900);
    s->AddOp_40ECE0("players-tribute", 1, 4, (int)Fact_555980);
    s->AddOp_40ECE0("players-tribute-memory", 1, 4, (int)Fact_555AB0);
    s->AddOp_40ECE0("players-unit-count", 1, 3, (int)Fact_555BE0);
    s->AddOp_40ECE0("players-unit-type-count", 1, 4, (int)Fact_555CB0);
    s->AddOp_40ECE0("population", 1, 2, (int)Fact_555F80);
    s->AddOp_40ECE0("population-cap", 1, 2, (int)Fact_556010);
    s->AddOp_40ECE0("population-headroom", 1, 2, (int)Fact_5560A0);
    s->AddOp_40ECE0("random-number", 1, 2, (int)Fact_556130);
    if (g_ej_ver_741f9c >= 0.13f) {
        s->AddOp_40ECE0("regicide-game", 1, 0, (int)Get_5561B0);
    }
    s->AddOp_40ECE0("research-available", 1, 1, (int)Fact_5561C0);
    if (g_ej_ver_741f9c >= 0.05f) {
        s->AddOp_40ECE0("research-completed", 1, 1, (int)Fact_556200);
    }
    if (g_ej_ver_741f9c >= 0.14f) {
        s->AddOp_40ECE0("resource-found", 1, 1, (int)Fact_556240);
    }
    if (g_ej_ver_741f9c >= 0.09f) {
        s->AddOp_40ECE0("shared-goal", 1, 2, (int)sub_5562A0);
    }
    if (g_ej_ver_741f9c >= 0.15f) {
        s->AddOp_40ECE0("sheep-and-forage-too-far", 1, 0, (int)Get_5562D0);
    }
    if (g_ej_ver_741f9c >= 0.06f) {
        s->AddOp_40ECE0("soldier-count", 1, 2, (int)Fact_5562E0);
    }
    s->AddOp_40ECE0("stance-toward", 1, 2, (int)Fact_556360);
    s->AddOp_40ECE0("starting-age", 1, 2, (int)Fact_5563C0);
    s->AddOp_40ECE0("starting-resources", 1, 2, (int)Fact_556490);
    s->AddOp_40ECE0("stone-amount", 1, 2, (int)Fact_556530);
    s->AddOp_40ECE0("strategic-number", 1, 3, (int)Fact_5565C0);
    if (g_ej_ver_741f9c >= 0.08f) {
        s->AddOp_40ECE0("taunt-detected", 1, 2, (int)Fact_556650);
    }
    s->AddOp_40ECE0("timer-triggered", 1, 1, (int)Get_5566D0);
    if (g_ej_ver_741f9c >= 0.16f) {
        s->AddOp_40ECE0("town-under-attack", 1, 0, (int)Get_5566F0);
    }
    s->AddOp_40ECE0("unit-available", 1, 1, (int)Fact_556700);
    s->AddOp_40ECE0("unit-count", 1, 2, (int)Fact_5567C0);
    s->AddOp_40ECE0("unit-count-total", 1, 2, (int)Fact_556740);
    s->AddOp_40ECE0("unit-type-count", 1, 3, (int)Fact_556840);
    s->AddOp_40ECE0("unit-type-count-total", 1, 3, (int)Fact_5569A0);
    s->AddOp_40ECE0("victory-condition", 1, 1, (int)Fact_556B00);
    if (g_ej_ver_741f9c >= 0.23f) {
        s->AddOp_40ECE0("wall-completed-percentage", 1, 3, (int)Fact_556B20);
    }
    if (g_ej_ver_741f9c >= 0.24f) {
        s->AddOp_40ECE0("wall-invisible-percentage", 1, 3, (int)Fact_556BB0);
    }
    if (g_ej_ver_741f9c >= 0.06f) {
        s->AddOp_40ECE0("warboat-count", 1, 2, (int)Fact_556C40);
    }
    s->AddOp_40ECE0("wood-amount", 1, 2, (int)Fact_556CC0);
#endif
}
#undef EJ_CMP
#undef TBL_556D50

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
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
                        ((EJ_Info559*)(p->ai_1068 + 0x1658))->Init_562620(id, l);
                        flags[i] = 1;
                        done++;
                        break;
                    }
                    q = q->next_18;
                }
                q = l->head;
                for (k = 0; k < n && q; k++) {
                    EJ_Hit559* nx = q->next_18;
                    free_5F90B0(q);
                    q = nx;
                }
                l->head = 0;
            } else {
                flags[i] = 1;
                done++;
            }
        }
        free_5F90B0(lists);
        if (done >= g_ej_741f70->numPlayers - 1)
            break;
    }
#endif
}
#undef EJ_CMP
#undef TBL_556D50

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
MATCH_FUNC(0x55A010)
void Init_55A010()
{
#ifndef MATCHED_NATIVE
    RGE_Game_World* w = (RGE_Game_World*)g_ej_741f70;
    EJ_Map559* r = ((EJ_Res55A010*)w->obj_74)->GetQuadtree_487370(((EJ_Type55A010**)w->players_4c[0]->masters_74)[83]);
    Add_559DE0(r, 0, 10, 20, 2, 2);
    Add_559DE0(r, 1, 0x12, 0x1e, 3, 3);
#endif
}
#undef EJ_CMP
#undef TBL_556D50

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
MATCH_FUNC(0x55A060)
void SetPlayer_55A060(EJ_Player552* p)
{
#ifndef MATCHED_NATIVE
    g_ej_741f68 = p;
    g_ej_741f64 = (EJ_Ctx553*)(p->ai_1068 + 0x104);
    g_ej_741f60 = (EJ_Info553*)(p->ai_1068 + 0x1658);
    g_ej_741f5c = (TribeTacticalAIModule*)(int)(p->ai_1068 + 0x40e4);
    for (int i = 0; i < 11; i++) {
        g_ej_740b00[i].player = -1;
        g_ej_740b00[i].value = -1;
    }
#endif
}
#undef EJ_CMP
#undef TBL_556D50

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
MATCH_FUNC(0x55A0C0)
int Get_55A0C0(int index)
{
    return g_741b58[index];
}
#undef EJ_CMP
#undef TBL_556D50

MATCH_FUNC(0x55A0D0)
void __cdecl C_cluster_55A0D0::M_55A0D0(int index)
{
    gTab_741758[index] = 1;
}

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
// 0x55A0E0 — set player's bit in row's entry x (1..256) of the 0x740E58 table.
MATCH_FUNC(0x55A0E0)
void Set_55A0E0(int player, int row, int x)
{
    if (x < 1 || x > 256)
        return;
    g_ej_740e58[row][x - 1] |= (unsigned char)(1 << (player - 1));
}
#undef EJ_CMP
#undef TBL_556D50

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
#pragma intrinsic(memset)
MATCH_FUNC(0x55A110)
C_cluster_456360* C_cluster_456360::Init_55A110(EJ_World552* w, TAIRuleEngine* ctx)
{
#ifndef MATCHED_NATIVE
    g_ej_741f9c = g_ej_62977c;
    g_ej_741f98 = g_ej_629780;
    g_ej_741f70 = w;
    g_ai_rule_engine_741f6c = ctx;
    g_ej_741f58 = (int)new EJ_Obj411A40(w);
    memset(g_ej_740b58, -1, sizeof(g_ej_740b58));
    memset(g_ej_741b58, 0, sizeof(g_ej_741b58));
    memset(g_ej_741758, 0, sizeof(g_ej_741758));
    memset(g_ej_740f58, 0, sizeof(g_ej_740f58));
#endif
    return this;
}
#undef EJ_CMP
#undef TBL_556D50
#pragma function(memset)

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
#define EJ_VER (*(float*)&g_ej_741f98)
#pragma intrinsic(memset)
MATCH_FUNC(0x55A1D0)
C_cluster_456360* C_cluster_456360::Load_55A1D0(int fd, EJ_World552* w, TAIRuleEngine* ctx)
{
#ifndef MATCHED_NATIVE
    if (g_6611fc >= 10.82f) {
        sub_4BE980(fd, &g_ej_741f98, 4);
        if (EJ_VER >= 0.13f) {
            sub_4BE980(fd, &g_ej_741f9c, 4);
            goto done;
        }
    } else {
        EJ_VER = 0.02f;
    }
    g_ej_741f9c = g_ej_741f98;
done:
    if (EJ_VER >= 0.14f) {
        sub_4BE980(fd, &g_741f78, 4);
        sub_4BE980(fd, &g_741f7c, 4);
        sub_4BE980(fd, &g_741f80, 4);
        sub_4BE980(fd, &g_741f84, 4);
        sub_4BE980(fd, &g_ej_741f88, 4);
        sub_4BE980(fd, &g_ej_741f8c, 4);
        sub_4BE980(fd, &g_741f90, 4);
        sub_4BE980(fd, &g_ej_741f94, 4);
    }
    g_ej_741f70 = w;
    g_ai_rule_engine_741f6c = ctx;
    if (EJ_VER >= 0.12f)
        g_ej_741f58 = (int)new EJ_Obj411A40(fd, w);
    else
        g_ej_741f58 = (int)new EJ_Obj411A40(w);
    int i;
    if (EJ_VER >= 0.09f) {
        for (i = 0; i < 256; i++)
            sub_4BE980(fd, &g_ej_740b58[i], 4);
    } else {
        memset(g_ej_740b58, -1, sizeof(g_ej_740b58));
    }
    if (EJ_VER >= 0.08f) {
        for (i = 0; i < 256; i++)
            sub_4BE980(fd, &g_ej_741b58[i], 4);
        for (i = 0; i < 256; i++)
            sub_4BE980(fd, &g_ej_741758[i], 4);
        for (i = 0; i < 8; i++)
            for (int j = 0; j < 256; j++)
                sub_4BE980(fd, &((unsigned char (*)[256])g_ej_740f58)[i][j], 1);
    } else {
        memset(g_ej_741b58, 0, sizeof(g_ej_741b58));
        memset(g_ej_741758, 0, sizeof(g_ej_741758));
        memset(g_ej_740f58, 0, sizeof(g_ej_740f58));
    }
#endif
    return this;
}
#pragma function(memset)
#undef EJ_CMP
#undef TBL_556D50
#undef EJ_VER
#pragma function(memset)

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
#define EJ_VER (*(float*)&g_ej_741f98)
MATCH_FUNC(0x55A440)
void C_cluster_456360::Free_55A440()
{
#ifndef MATCHED_NATIVE
    TAIScriptTimers* o = (TAIScriptTimers*)g_ej_741f58;
    if (o) {
        ((S43F8C0*)o)->Empty_43F9B0();
        free_5F90B0(o);
    }
#endif
}
#undef EJ_CMP
#undef TBL_556D50
#undef EJ_VER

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
#ifdef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)ADDR(t))
#endif
#ifndef MATCHED_NATIVE
#define TBL_556D50(t) ((int*)(t))   // ADDR() here moves a reload
#endif
#define EJ_VER (*(float*)&g_ej_741f98)
MATCH_FUNC(0x55A460)
int C_cluster_456360::Save_55A460(int fd)
{
#ifndef MATCHED_NATIVE
    g_ej_741f98 = g_ej_629780;
    sub_4BEBD0(fd, &g_ej_741f98, 4);
    sub_4BEBD0(fd, &g_ej_741f9c, 4);
    sub_4BEBD0(fd, &g_741f78, 4);
    sub_4BEBD0(fd, &g_741f7c, 4);
    sub_4BEBD0(fd, &g_741f80, 4);
    sub_4BEBD0(fd, &g_741f84, 4);
    sub_4BEBD0(fd, &g_ej_741f88, 4);
    sub_4BEBD0(fd, &g_ej_741f8c, 4);
    sub_4BEBD0(fd, &g_741f90, 4);
    sub_4BEBD0(fd, &g_ej_741f94, 4);
    ((TAIScriptTimers*)g_ej_741f58)->Save_411AB0(fd);
    int i;
    for (i = 0; i < 256; i++)
        sub_4BEBD0(fd, &g_ej_740b58[i], 4);
    for (i = 0; i < 256; i++)
        sub_4BEBD0(fd, &g_ej_741b58[i], 4);
    for (i = 0; i < 256; i++)
        sub_4BEBD0(fd, &g_ej_741758[i], 4);
    for (i = 0; i < 8; i++)
        for (int j = 0; j < 256; j++)
            sub_4BEBD0(fd, &((unsigned char (*)[256])g_ej_740f58)[i][j], 1);
#endif
    return 1;
}
#undef EJ_CMP
#undef TBL_556D50
#undef EJ_VER

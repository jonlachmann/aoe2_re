#include "C_cluster_456360.hpp"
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
    struct EJ_Tbl554* tbl_1674; // +0x1674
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
struct EJ_Tbl554 { EJ_Obj554* Find_539870(int i); };
int Fact_553E50(int player, int op, int x);
int Fact_554040(int player, int op, int x);

int Fact_553E50(int player, int op, int x);   // moved to Source/sim/tu_551480.cpp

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

int Fact_553F20(int player, int id, int op, int x);   // moved to Source/sim/tu_551480.cpp

int Fact_554040(int player, int op, int x);   // moved to Source/sim/tu_551480.cpp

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

int Fact_554110(int player, int id, int op, int x);   // moved to Source/sim/tu_551480.cpp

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

// 0x554F20..0x5550C0 — single-player facts; the -101..-205 wildcard ids go
// through the 0x551480 player iterator with the fact itself as callback.
typedef int (*EJ_Cb1)(int);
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

int Fact_5551A0(int player, int id, int op, int x);   // moved to Source/sim/tu_551480.cpp

int Fact_5553A0(int player, int op, int x);   // moved to Source/sim/tu_551480.cpp

int Fact_555470(int player, int op, int x);   // moved to Source/sim/tu_551480.cpp

int Fact_555690(int player, int op, int x);   // moved to Source/sim/tu_551480.cpp

int Fact_555900(int player, int x);   // moved to Source/sim/tu_551480.cpp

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

int Fact_556360(int player, int x);   // moved to Source/sim/tu_551480.cpp

int Fact_556650(int player, int x);   // moved to Source/sim/tu_551480.cpp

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

// 0x55A010 — register two default entries (0x559DE0) for gaia's type 83.
// 0x55A060 — select the current AI player: cache its rule context (+0x104),
// info object (+0x1658) and +0x40E4 block; reset the wildcard matches.
// 0x55A110 — rule-engine constructor: bind world/context, allocate the
// 0x144-byte 0x411A40 object, clear the fact tables.
extern TribeTacticalAIModule* g_ej_741f5c;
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
extern int g_ej_740f58[512];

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

MATCH_FUNC(0x59F980)
char TRIBE_Player::Can_59F980(int id, float f, int b)
{
#ifndef MATCHED_NATIVE
    if (CanAfford_59F7F0(id, 0, f, b, 0, 0))
    {
        RGE_Master_Static_Object* t = (RGE_Master_Static_Object*)masters_74[(short)id];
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
char TRIBE_Player::Can_59FA60(int id, int a, int b, int c)
{
#ifndef MATCHED_NATIVE
    return ((EJ_Player552*)this)->list_102c->CanAfford_590AFF(id, a, b, c);   // TRIBE_Player +0x102C
#else
    return 0;
#endif
}

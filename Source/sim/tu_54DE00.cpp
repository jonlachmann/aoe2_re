// tu_54DE00.cpp: TU224 of the original link order (0x54DE00-0x54FD40), low confidence; name: placeholder.
// Classes: nv:0x54E260 nv:0x54D2C0 nv:0x54E420 nv:0x54E580 nv:0x54E750 nv:0x54EF20
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_54E420.cpp, Source/sim/C_cluster_54E580.cpp, Source/sim/C_cluster_54E750.cpp, Source/sim/C_global_7409EC.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_global_7409EC.cpp
// C_global_7409EC — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

// sub_54F160 (VA 0x54F160, 0x11 bytes) - cdecl: stores the arg at
// [global 0x7409E4 + 0x104].
extern char* g_7409E4;
extern char* g_player_7409ec;
extern char* g_7409E0;
class TAIRuleEngine;
extern TAIRuleEngine* g_ai_rule_engine_7409f0;   // the rule engine (app/C_cluster_40F0C0.hpp)
extern char* g_chat_log_664524;
extern char* g_7409E8;
extern int g_740AF8;

// AI rule globals as typed views (g_7409E4 = AI build/strategy object,
// g_player_7409ec = the AI player, g_7409E8 = AI build list).
#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
class T7409E4Ai {
public:
    int Find_55F170(int id);
    int Class_5606C0(int id);
    int Map_560BE0(int idx);
    int Upgrade_5612F0(int id);
    void SetSlot_562520(int a1);
    void M_562F00(int a1, int a2);
    class T5628D0Slot* Open_5628D0(int slot);
    int Pick_562920(int slot, int* v, int* x, int* y, int a5);
};
class T7409ECPlayer {
public:
    T7409_PAD10(a) T7409_PAD10(b) T7409_PAD10(c) T7409_PAD10(d) T7409_PAD10(e)
    T7409_PAD10(f) T7409_PAD10(g) T7409_PAD10(h)
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3();
    virtual void Set_150(int a, int b);                       // +0x150
    virtual void i5();
    virtual void Build_158(int a1, int id, int x, int y, int tag);   // +0x158
    virtual void Place_15C(int a1, int id, int x0, int y0, int x1, int y1, int a7); // +0x15C
    virtual void i8(); virtual void i9();
    virtual void Train_168(int id, int building, int a3);   // +0x168
    int M_4AB180(int id);
    char CanAfford_59F7F0(int id, int a2, float n, int a4, int a5, int a6);
    char Stance_4AD440(int player);  // diplomacy: 0 ally, 1 neutral, 3 enemy
    void Select_59EF50(class T54ED50Unit* u);
    char pad_04[0x78 - 0x04];
    class T54ED50List* units_78;  // +0x78
    char pad_7c[0x154 - 0x7c];
    unsigned char b154;           // +0x154
    char pad_155[0x974 - 0x155];
    short counts_974[1];          // +0x974
};
class T7409E8List {
public:
    void Add_550870(int id, int a2);
};
// Views for the 0x54E010..0x54ED50 rule actions.
extern char* g_world_7409f4;                // game world (players at +0x4C)
extern char* g_comm_handler_664520;                // comm object
extern char g_7409F8[];               // 256-byte chat string buffer
class T5628D0Slot {
public:
    char pad_00[4];
    int id_04;                    // +0x04
    char pad_08[0x18 - 0x08];
    int x0_18;                    // +0x18
    int y0_1c;                    // +0x1C
    int x1_20;                    // +0x20
    int y1_24;                    // +0x24
};
class T422A80Chat {
public:
    void Chat_422A80(int from, char* text, int a3, int a4);
};
#include "app/C_cluster_40E1C0.hpp"
#include "types/game/C_cluster_42A6A0.h"
#include "engine-late/C_vt62D238.hpp"   // folded: T7409F4World

#include "types/sim/C_cluster_57E250.h"

// 0x54E260 — AI rule action: player 0x59F750(a) when its +0xA1C count >= 1.
class T54E260Player {
public:
    void Cmd_59F750(int a);
    void Cmd_59F6B0(int a);
    void SetPct_4AECF0(int a, int b);
    int M_59FA90(int a, int b);
};

// 0x54E370 — AI chat: when the AI is the local player's, send string a
// (0x40E270 lookup) through the comm object as from its player +0x98.
class T40E270 {
public:
    int Item_40E270(int a1, int a2, int a3);
};
// The chat-log add 0x422A80 (Sr422A80::Add_422A80, 4 args) as this caller
// declares it: the original pushes only (from, text) here.
class T422A80Call2 {
public:
    void AddLine_422A80(int from, int text);
};

void __cdecl sub_54E9D0(int id, int v);   // defined below
// 0x54EB60 — AI rule action: 0x54E9D0(a, random b .. b+c-1).
extern void __cdecl sub_54E9D0(int a, int b);

// 0x54EBD0 — AI rule action: clear field kind (0..3) of goal id's record
// (16-byte records at AI +0x21C). Ids -101..-205 go through the 0x54D2C0
// group expander; 101..111 map to the 0x740B00 table (valid only for the
// current 0x40E2A0 value).
struct T740B00Rec { int value; int key; };
extern T740B00Rec g_740B00[11];
extern void __cdecl sub_54D2C0(int id, void (__cdecl* fn)(int, int), int kind);
struct T7409E4Goal { int f0; int f1; int f2; int f3; };
class T7409E4Goals {
public:
    char pad_000[0x21c];
    T7409E4Goal goals_21c[1];     // +0x21C
};

// 0x54DE00 — AI rule action: clear player id's bit in the AI player's
// 256-entry flag row (index v, 1..256). Ids expand as in 0x54EBD0.
extern unsigned char g_740E58[][0x100];

// 0x54ED50 — AI rule action: when the player owns at least one id, select a
// unit of type id (or of its 0x5606C0/0x560BE0 upgrade) via 0x59EF50.
#include "ui/C_vt621200.hpp"   // folded: T54ED50Master, T54EE00Master
class T54ED50Unit { public: char pad_00[8]; RGE_Master_Static_Object* master_08; };
class T54ED50List { public: char pad_00[4]; T54ED50Unit** items_04; int count_08; };

// 0x54EE00 — AI rule action: as 0x54ED50, but id 0x53 (+0xF58 count) picks
// the first class-4 unit whose vslot +0x164 says idle, else the last one.
class T54EE00Unit {
public:
    T7409_PAD10(a) T7409_PAD10(b) T7409_PAD10(c) T7409_PAD10(d) T7409_PAD10(e)
    T7409_PAD10(f) T7409_PAD10(g) T7409_PAD10(h)
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3(); virtual void i4();
    virtual void i5(); virtual void i6(); virtual void i7(); virtual void i8();
    virtual char Idle_164();                                  // +0x164
    char pad_04[8 - 4];
    class RGE_Master_Static_Object* master_08;                           // +0x08
};

#include "app/C_cluster_40E1C0.hpp"

// 0x54EF50 / 0x54EF90 — AI rule actions: disable / set timer a of the AI
// player in the 0x741F58 timer table.
#include "app/S411A40.hpp"
extern TAIScriptTimers* g_741f58;            // AI timer table

// 0x54F000 / 0x54F030 — AI rule actions: log string id / "Trace %d" to the
// AI log object at g_7409DC (0x4108A0).
extern char* g_7409DC;
extern void __cdecl sub_4108A0(char* log, char* fmt, ...);

// 0x54F050 — one-argument global-object forwarder.
class T4AED50 {
public:
    void Clear_4AED50(int a1);
};

// 0x54F070 — AI rule action: research tech id when it is available (record
// state 1), affordable (0x59FA60) and has a building (0x55F1B0): player
// vslot +0x174.
class T54F070Player {
public:
    T7409_PAD10(a) T7409_PAD10(b) T7409_PAD10(c) T7409_PAD10(d) T7409_PAD10(e)
    T7409_PAD10(f) T7409_PAD10(g) T7409_PAD10(h) T7409_PAD10(i)
    virtual void j0(); virtual void j1(); virtual void j2();
    virtual void Research_174(int id, int building, int a3);  // +0x174
    char M_59FA60(int id, int a2, int a3, int a4);
};
struct T54F070Tech { int f0; short state_4; char pad_06[0x10 - 6]; };
class T54F070Ai { public: int Find_55F1B0(int id); };

// 0x54F0D0 — AI rule action: player vslot +0xD8 (its own game player index, 0).
class T54F0D0Player {
public:
    T7409_PAD10(a) T7409_PAD10(b) T7409_PAD10(c) T7409_PAD10(d) T7409_PAD10(e)
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void Slot_D8(int player, int a2);                 // +0xD8
};

// 0x54F120 — AI rule action: forward (player id, 1/2, v) to the object at
// [[g_player_7409ec + 0x8C] + 0x68] for kind 0/1.
class T58E030 {
public:
    void SendAISettings_58E030(short player, int kind, int v);
};

extern int g_740b54[];

extern int g_741b58[];

// 0x54F200 — AI rule action: player vslot +0x28 (player id, v) for a valid
// player id; ids -101..-205 expand through 0x54D2C0, 101..111 through the
// 0x740B00 table (as 0x54EBD0).
class T54F200Player {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void Set_28(int player, int v);                   // +0x28
};

// 0x54F320 — AI rule action: kinds 0x8F/0xDA/0xDB go to 0x58E030 as 5/3/4,
// everything else to the AI object at g_7409E0 (0x579660).
#include "sim/C_vt629C5C.hpp"

// 0x54F380 — AI rule action: when the player's +0xA18 count >= 1 and
// 0x59FA90(1, 1) agrees, run its vslot +0x180.
class T54F380Player {
public:
    T7409_PAD10(a) T7409_PAD10(b) T7409_PAD10(c) T7409_PAD10(d) T7409_PAD10(e)
    T7409_PAD10(f) T7409_PAD10(g) T7409_PAD10(h) T7409_PAD10(i)
    virtual void j0(); virtual void j1(); virtual void j2(); virtual void j3();
    virtual void j4(); virtual void j5();
    virtual void Slot_180();                                  // +0x180
};

// 0x54F3B0 / 0x54F3F0 — AI chat: "%d" of v / of a random a .. a+b-1, sent
// from the empty name at 0x662BE0.
extern char g_662be0[];

// 0x54F4D0 — AI rule action: give `amount` of resource kind (0..3) to
// player id through player vslot +0x14C (with the +0xB8 resource) when the
// AI holds some of it and its +0xA1C count >= 1. Ids -101..-205 expand through
// 0x54D820, 101..111 through the 0x740B00 table (as 0x54F200).
class T54F4D0Player {
public:
    T7409_PAD10(a) T7409_PAD10(b) T7409_PAD10(c) T7409_PAD10(d) T7409_PAD10(e)
    T7409_PAD10(f) T7409_PAD10(g) T7409_PAD10(h)
    virtual void i0(); virtual void i1(); virtual void i2();
    virtual void Tribute_14C(int player, int kind, float amount, float v);   // +0x14C
};
extern void __cdecl sub_54D820(int group, void (__cdecl* fn)(int, int, int), int a, int b);

// 0x54F640 — register the AI rule-script actions with the script parser
// (cdecl, from C_TribeWorld 0x5C85D0): remember the world and parser, create
// the shared AI log (0x10D4 bytes, 0x410850) once and start it, then add each
// action (0x40ED40: name, argc, handler); entries newer than script version
// 0.03..0.22 are gated on the loaded version at 0x741F9C.
#include "app/C_cluster_40F0C0.hpp"
class TRIBE_World;
class T40E8D0;
class T54F640Log {
public:
    T54F640Log();                              // 0x410850
    void Open_440D40(char* name, int a2);      // 0x440D40
    void SetToFile_440B40(int on);                     // 0x440B40
    void SetToOutput_440B80(int on);                     // 0x440B80
    char pad[0x10d4];
};
#define LOG_54F640 (*(T54F640Log**)&g_7409DC)   // g_7409DC is declared char*
extern float g_ej_ver_741f9c;
void Zero_54DDE0(int unused, int index);
void __cdecl sub_54E490(int a1, int a2);   // defined below
void __cdecl sub_54E490(int a1, int a2);
void __cdecl sub_54E660(int a1, int a2);   // defined below
void __cdecl sub_54E660(int a1, int a2);
void __cdecl sub_54E830(int a1, int a2);   // defined below
void __cdecl sub_54E830(int a1, int a2);
void __cdecl Nop_4378C0();                     // COMDAT-folded empty body

#undef T7409_PAD10
#undef LOG_54F640

// ---- from Source/sim/C_cluster_54E420.cpp
// C_cluster_54E420 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>

// 0x54E490 — remainder plus first argument forwarded to the helper.
void __cdecl sub_54E420(int id);   // defined below
extern void __cdecl sub_54E420(int a1);

// ---- from Source/sim/C_cluster_54E580.cpp
// C_cluster_54E580 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>

void __cdecl sub_54E580(int id);   // defined below
// 0x54E660 — remainder plus first argument forwarded to the helper.
extern void __cdecl sub_54E580(int a1);

// ---- from Source/sim/C_cluster_54E750.cpp
// C_cluster_54E750 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>

void __cdecl sub_54E750(int id);   // defined below
// 0x54E830 — remainder plus first argument forwarded to the helper.
extern void __cdecl sub_54E750(int a1);


#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54DE00)
void __cdecl sub_54DE00(int id, int v)
{
#ifndef MATCHED_NATIVE
    if (id < -100 && id > -206) {
        sub_54D2C0(id, sub_54DE00, v);
        return;
    }
    if (id < 0x70 && id > 0x64) {
        int i;
        switch (id) {
        case 0x65: i = 0; break;
        case 0x66: i = 1; break;
        case 0x67: i = 2; break;
        case 0x68: i = 3; break;
        case 0x69: i = 4; break;
        case 0x6a: i = 5; break;
        case 0x6b: i = 6; break;
        case 0x6c: i = 7; break;
        case 0x6d: i = 8; break;
        case 0x6e: i = 9; break;
        case 0x6f: i = 10; break;
        default: return;
        }
        if (g_740B00[i].key == -1 || g_740B00[i].key != g_ai_rule_engine_7409f0->Get_40E2A0())
            return;
        id = g_740B00[i].value;
        if (id == -1)
            return;
    }
    if (v >= 1 && v <= 0x100)
        g_740E58[*(int*)(g_player_7409ec + 0x9c)][v - 1] &= ~(1 << (id - 1));
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54DF30)
void __cdecl sub_54DF30()
{
    (((C_cluster_57E250*)ADDR(g_7409E0)))->Form_581340();
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54DF40 — AI rule action (once per tick): queue id in the build list
// unless it is one of the excluded ids or not available/affordable.
MATCH_FUNC(0x54DF40)
void __cdecl sub_54DF40(int id)
{
#ifndef MATCHED_NATIVE
    int t = id;
    if (g_740AF8)
        return;
    g_740AF8 = 1;
    if (id == 0x48 || id == 0x75 || id == 0x9b || id == 0x1e7 || id == -399)
        return;
    if (id < -397 && id > -400) {
        t = ((T7409E4Ai*)g_7409E4)->Upgrade_5612F0(id);
        if (t == -1)
            return;
    } else if (!((T7409ECPlayer*)g_player_7409ec)->M_4AB180(id))
        return;
    if (!((T7409ECPlayer*)g_player_7409ec)->CanAfford_59F7F0(t, 0, 1.0f, 1, 1, 1))
        return;
    int r = ((T7409E4Ai*)g_7409E4)->Class_5606C0(t);
    if (r != -1)
        t = ((T7409E4Ai*)g_7409E4)->Map_560BE0(r);
    ((T7409E8List*)g_7409E8)->Add_550870(t, 0);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54E010 — AI rule action (once per tick): as 0x54DF40, but the build-list
// entry is queued with flag 1.
MATCH_FUNC(0x54E010)
void __cdecl sub_54E010(int id)
{
#ifndef MATCHED_NATIVE
    int t = id;
    if (g_740AF8)
        return;
    g_740AF8 = 1;
    if (id == 0x48 || id == 0x75 || id == 0x9b || id == 0x1e7 || id == -399)
        return;
    if (id < -397 && id > -400) {
        t = ((T7409E4Ai*)g_7409E4)->Upgrade_5612F0(id);
        if (t == -1)
            return;
    } else if (!((T7409ECPlayer*)g_player_7409ec)->M_4AB180(id))
        return;
    if (!((T7409ECPlayer*)g_player_7409ec)->CanAfford_59F7F0(t, 0, 1.0f, 1, 1, 1))
        return;
    int r = ((T7409E4Ai*)g_7409E4)->Class_5606C0(t);
    if (r != -1)
        t = ((T7409E4Ai*)g_7409E4)->Map_560BE0(r);
    ((T7409E8List*)g_7409E8)->Add_550870(t, 1);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54E0E0 — AI rule action: build unit 0x1E7 at a placement the AI picks
// for slot a1-1 (0x562920), tagged 10000*a1 + the returned value.
MATCH_FUNC(0x54E0E0)
void __cdecl sub_54E0E0(int a1)
{
#ifndef MATCHED_NATIVE
    int v;
    int x;
    int y;
    a1--;
    if (a1 < 0)
        return;
    if (a1 >= 2)
        return;
    if (!((T7409ECPlayer*)g_player_7409ec)->M_4AB180(0x1e7))
        return;
    if (!((T7409ECPlayer*)g_player_7409ec)->CanAfford_59F7F0(0x1e7, 0, 1.0f, 1, 1, 1))
        return;
    int r = ((T7409E4Ai*)g_7409E4)->Pick_562920(a1, &v, &x, &y, 1);
    if (r == -1)
        return;
    ((T7409ECPlayer*)g_player_7409ec)->Build_158(-1, r, x, y, v + (a1 + 1) * 10000);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54E190 — AI rule action: place building id (0x48/0x75/0x9B or the
// resolved -399 class) at the AI's slot a1-1 rectangle.
MATCH_FUNC(0x54E190)
void __cdecl sub_54E190(int a1, int id)
{
#ifndef MATCHED_NATIVE
    a1--;
    if (a1 < 0)
        return;
    if (a1 >= 2)
        return;
    if (id != 0x48 && id != 0x75 && id != 0x9b && id != -399)
        return;
    if (id == -399) {
        id = ((T7409E4Ai*)g_7409E4)->Upgrade_5612F0(-399);
        if (id == -1)
            return;
    } else if (!((T7409ECPlayer*)g_player_7409ec)->M_4AB180(id))
        return;
    T5628D0Slot* s = ((T7409E4Ai*)g_7409E4)->Open_5628D0(a1);
    if (!s)
        return;
    int r = ((T7409E4Ai*)g_7409E4)->Class_5606C0(id);
    if (r != -1)
        id = ((T7409E4Ai*)g_7409E4)->Map_560BE0(r);
    ((T7409ECPlayer*)g_player_7409ec)->Place_15C(-1, id, s->x0_18, s->y0_1c, s->x1_20, s->y1_24, -1);
    s->id_04 = id;
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54E260)
void __cdecl sub_54E260(int a)
{
#ifndef MATCHED_NATIVE
    if (*(short*)(g_player_7409ec + 0xa1c) >= 1)
        ((T54E260Player*)g_player_7409ec)->Cmd_59F750(a);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54E280 — AI rule action: player slot +0x150 (a, b) for a in 0..3.
MATCH_FUNC(0x54E280)
void __cdecl sub_54E280(int a, int b)
{
#ifndef MATCHED_NATIVE
    if (a < 0 || a > 3)
        return;
    ((T7409ECPlayer*)g_player_7409ec)->Set_150(a, b);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54E2B0 — AI chat: send language string id through the comm object.
MATCH_FUNC(0x54E2B0)
void __cdecl sub_54E2B0(int id)
{
#ifndef MATCHED_NATIVE
    ((T422A80Chat*)g_chat_log_664524)->Chat_422A80(*(int*)(g_player_7409ec + 0x98), g_ai_rule_engine_7409f0->Item_40E270(id), -1, 0);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54E2E0 — AI chat: send the game object's string id (vslot +0x24).
MATCH_FUNC(0x54E2E0)
void __cdecl sub_54E2E0(int id)
{
#ifndef MATCHED_NATIVE
    ((T422A80Chat*)g_chat_log_664524)->Chat_422A80(*(int*)(g_player_7409ec + 0x98),
        g_game_6645c4->GetString_41C920(id, g_7409F8, 0x100), -1, 0);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54E320 — AI chat: send a random string id in a .. a+b-1.
MATCH_FUNC(0x54E320)
void __cdecl sub_54E320(int a, int b)
{
#ifndef MATCHED_NATIVE
    int id = rand() % b + a;
    ((T422A80Chat*)g_chat_log_664524)->Chat_422A80(*(int*)(g_player_7409ec + 0x98),
        g_game_6645c4->GetString_41C920(id, g_7409F8, 0x100), -1, 0);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54E370)
void __cdecl sub_54E370(int a)
{
#ifndef MATCHED_NATIVE
    if ((char*)g_game_6645c4->CurrentPlayer_41F840() == g_player_7409ec)
        ((T422A80Call2*)g_chat_log_664524)->AddLine_422A80(*(int*)(g_player_7409ec + 0x98), ((T40E270*)g_ai_rule_engine_7409f0)->Item_40E270(a, -1, 0));
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54E3C0 — AI chat to all players: string id with every recipient flag set.
#pragma intrinsic(memset)
MATCH_FUNC(0x54E3C0)
void __cdecl sub_54E3C0(int id)
{
#ifndef MATCHED_NATIVE
    int me = g_game_6645c4->Find_41F880(*(int*)(g_player_7409ec + 0x9c));
    if (me == -1)
        return;
    char to[10];
    memset(to, 'Y', 10);
    ((C_cluster_42A6A0*)g_comm_handler_664520)->Send_42A6E0(me, to, g_ai_rule_engine_7409f0->Item_40E270(id));
#endif
}
#undef T7409_PAD10
#pragma function(memset)

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#pragma intrinsic(memset)
// 0x54E420 — AI chat to all players: the game object's string id (+0x24).
MATCH_FUNC(0x54E420)
void __cdecl sub_54E420(int id)
{
#ifndef MATCHED_NATIVE
    int me = g_game_6645c4->Find_41F880(*(int*)(g_player_7409ec + 0x9c));
    if (me == -1)
        return;
    char to[10];
    memset(to, 'Y', 10);
    ((C_cluster_42A6A0*)g_comm_handler_664520)->Send_42A6E0(me, to, g_game_6645c4->GetString_41C920(id, g_7409F8, 0x100));
#endif
}
#undef T7409_PAD10
#pragma function(memset)

MATCH_FUNC(0x54E490)
void __cdecl sub_54E490(int a1, int a2)
{
    sub_54E420(rand_5FCA45() % a2 + a1);
}

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#pragma intrinsic(memset)
// 0x54E4B0 — AI chat to allies: recipients are the players (1..8) allied
// both ways (stance 0), both with +0x154 == 1.
MATCH_FUNC(0x54E4B0)
void __cdecl sub_54E4B0(int id)
{
#ifndef MATCHED_NATIVE
    int me = g_game_6645c4->Find_41F880(*(int*)(g_player_7409ec + 0x9c));
    if (me == -1)
        return;
    char to[10];
    memset(to, 'N', 10);
    for (int i = 0; i < 9; i++) {
        int p = g_game_6645c4->Get_422210(i);
        if (p > 0) {
            T7409ECPlayer* pl = ((T7409ECPlayer**)((RGE_Game_World*)g_world_7409f4)->players_4c)[p];
            if (!((T7409ECPlayer*)g_player_7409ec)->Stance_4AD440(p)
                && !pl->Stance_4AD440(*(int*)(g_player_7409ec + 0x9c))
                && *(unsigned char*)(g_player_7409ec + 0x154) == 1
                && pl->b154 == 1)
                to[i] = 'Y';
        }
    }
    ((C_cluster_42A6A0*)g_comm_handler_664520)->Send_42A6E0(me, to, g_ai_rule_engine_7409f0->Item_40E270(id));
#endif
}
#undef T7409_PAD10
#pragma function(memset)

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#pragma intrinsic(memset)
// 0x54E580 — AI chat to allies with the game object's string id (as 0x54E4B0).
MATCH_FUNC(0x54E580)
void __cdecl sub_54E580(int id)
{
#ifndef MATCHED_NATIVE
    int me = g_game_6645c4->Find_41F880(*(int*)(g_player_7409ec + 0x9c));
    if (me == -1)
        return;
    char to[10];
    memset(to, 'N', 10);
    for (int i = 0; i < 9; i++) {
        int p = g_game_6645c4->Get_422210(i);
        if (p > 0) {
            T7409ECPlayer* pl = ((T7409ECPlayer**)((RGE_Game_World*)g_world_7409f4)->players_4c)[p];
            if (!((T7409ECPlayer*)g_player_7409ec)->Stance_4AD440(p)
                && !pl->Stance_4AD440(*(int*)(g_player_7409ec + 0x9c))
                && *(unsigned char*)(g_player_7409ec + 0x154) == 1
                && pl->b154 == 1)
                to[i] = 'Y';
        }
    }
    ((C_cluster_42A6A0*)g_comm_handler_664520)->Send_42A6E0(me, to, g_game_6645c4->GetString_41C920(id, g_7409F8, 0x100));
#endif
}
#undef T7409_PAD10
#pragma function(memset)

MATCH_FUNC(0x54E660)
void __cdecl sub_54E660(int a1, int a2)
{
    sub_54E580(rand_5FCA45() % a2 + a1);
}

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#pragma intrinsic(memset)
// 0x54E680 — AI chat to enemies: the complement of 0x54E4B0's test.
MATCH_FUNC(0x54E680)
void __cdecl sub_54E680(int id)
{
#ifndef MATCHED_NATIVE
    int me = g_game_6645c4->Find_41F880(*(int*)(g_player_7409ec + 0x9c));
    if (me == -1)
        return;
    char to[10];
    memset(to, 'N', 10);
    for (int i = 0; i < 9; i++) {
        int p = g_game_6645c4->Get_422210(i);
        if (p > 0) {
            T7409ECPlayer* pl = ((T7409ECPlayer**)((RGE_Game_World*)g_world_7409f4)->players_4c)[p];
            if (((T7409ECPlayer*)g_player_7409ec)->Stance_4AD440(p)
                || pl->Stance_4AD440(*(int*)(g_player_7409ec + 0x9c))
                || *(unsigned char*)(g_player_7409ec + 0x154) != 1
                || pl->b154 != 1)
                to[i] = 'Y';
        }
    }
    ((C_cluster_42A6A0*)g_comm_handler_664520)->Send_42A6E0(me, to, g_ai_rule_engine_7409f0->Item_40E270(id));
#endif
}
#undef T7409_PAD10
#pragma function(memset)

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#pragma intrinsic(memset)
// 0x54E750 — AI chat to enemies with the game object's string id (as 0x54E680).
MATCH_FUNC(0x54E750)
void __cdecl sub_54E750(int id)
{
#ifndef MATCHED_NATIVE
    int me = g_game_6645c4->Find_41F880(*(int*)(g_player_7409ec + 0x9c));
    if (me == -1)
        return;
    char to[10];
    memset(to, 'N', 10);
    for (int i = 0; i < 9; i++) {
        int p = g_game_6645c4->Get_422210(i);
        if (p > 0) {
            T7409ECPlayer* pl = ((T7409ECPlayer**)((RGE_Game_World*)g_world_7409f4)->players_4c)[p];
            if (((T7409ECPlayer*)g_player_7409ec)->Stance_4AD440(p)
                || pl->Stance_4AD440(*(int*)(g_player_7409ec + 0x9c))
                || *(unsigned char*)(g_player_7409ec + 0x154) != 1
                || pl->b154 != 1)
                to[i] = 'Y';
        }
    }
    ((C_cluster_42A6A0*)g_comm_handler_664520)->Send_42A6E0(me, to, g_game_6645c4->GetString_41C920(id, g_7409F8, 0x100));
#endif
}
#pragma function(memset)
#undef T7409_PAD10
#pragma function(memset)

MATCH_FUNC(0x54E830)
void __cdecl sub_54E830(int a1, int a2)
{
    sub_54E750(rand_5FCA45() % a2 + a1);
}

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54E850 / 0x54E9D0 — AI chat to player id (ids expand as in 0x54EBD0):
// string table text v / the game object's string id v (+0x24).
#pragma intrinsic(memset)
MATCH_FUNC(0x54E850)
void __cdecl sub_54E850(int id, int v)
{
#ifndef MATCHED_NATIVE
    if (id < -100 && id > -206) {
        sub_54D2C0(id, sub_54E850, v);
        return;
    }
    if (id < 0x70 && id > 0x64) {
        int i;
        switch (id) {
        case 0x65: i = 0; break;
        case 0x66: i = 1; break;
        case 0x67: i = 2; break;
        case 0x68: i = 3; break;
        case 0x69: i = 4; break;
        case 0x6a: i = 5; break;
        case 0x6b: i = 6; break;
        case 0x6c: i = 7; break;
        case 0x6d: i = 8; break;
        case 0x6e: i = 9; break;
        case 0x6f: i = 10; break;
        default: return;
        }
        if (g_740B00[i].key == -1 || g_740B00[i].key != g_ai_rule_engine_7409f0->Get_40E2A0())
            return;
        id = g_740B00[i].value;
        if (id == -1)
            return;
    }
    int me = g_game_6645c4->Find_41F880(*(int*)(g_player_7409ec + 0x9c));
    if (me == -1)
        return;
    char to[10];
    memset(to, 'N', 10);
    for (int j = 0; j < 9; j++)
        if (id > 0 && g_game_6645c4->Get_422210(j) == id)
            to[j] = 'Y';
    ((C_cluster_42A6A0*)g_comm_handler_664520)->Send_42A6E0(me, to, g_ai_rule_engine_7409f0->Item_40E270(v));
#endif
}
#undef T7409_PAD10
#pragma function(memset)

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#pragma intrinsic(memset)
MATCH_FUNC(0x54E9D0)
void __cdecl sub_54E9D0(int id, int v)
{
#ifndef MATCHED_NATIVE
    if (id < -100 && id > -206) {
        sub_54D2C0(id, sub_54E9D0, v);
        return;
    }
    if (id < 0x70 && id > 0x64) {
        int i;
        switch (id) {
        case 0x65: i = 0; break;
        case 0x66: i = 1; break;
        case 0x67: i = 2; break;
        case 0x68: i = 3; break;
        case 0x69: i = 4; break;
        case 0x6a: i = 5; break;
        case 0x6b: i = 6; break;
        case 0x6c: i = 7; break;
        case 0x6d: i = 8; break;
        case 0x6e: i = 9; break;
        case 0x6f: i = 10; break;
        default: return;
        }
        if (g_740B00[i].key == -1 || g_740B00[i].key != g_ai_rule_engine_7409f0->Get_40E2A0())
            return;
        id = g_740B00[i].value;
        if (id == -1)
            return;
    }
    int me = g_game_6645c4->Find_41F880(*(int*)(g_player_7409ec + 0x9c));
    if (me == -1)
        return;
    char to[10];
    memset(to, 'N', 10);
    for (int j = 0; j < 9; j++)
        if (id > 0 && g_game_6645c4->Get_422210(j) == id)
            to[j] = 'Y';
    ((C_cluster_42A6A0*)g_comm_handler_664520)->Send_42A6E0(me, to, g_game_6645c4->GetString_41C920(v, g_7409F8, 0x100));
#endif
}
#pragma function(memset)
#undef T7409_PAD10
#pragma function(memset)

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54EB60)
void __cdecl sub_54EB60(int a, int b, int c)
{
    sub_54E9D0(a, rand() % c + b);
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54EB80 — AI rule action: chat "Trace %d".
MATCH_FUNC(0x54EB80)
void __cdecl sub_54EB80(int v)
{
#ifndef MATCHED_NATIVE
    char buf[256];
    sprintf(buf, "Trace %d", v);
    ((T422A80Chat*)g_chat_log_664524)->Chat_422A80(*(int*)(g_player_7409ec + 0x98), buf, -1, 0);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54EBD0)
void __cdecl sub_54EBD0(int id, int kind)
{
#ifndef MATCHED_NATIVE
    if (id < -100 && id > -206) {
        sub_54D2C0(id, sub_54EBD0, kind);
        return;
    }
    if (id < 0x70 && id > 0x64) {
        int i;
        switch (id) {
        case 0x65: i = 0; break;
        case 0x66: i = 1; break;
        case 0x67: i = 2; break;
        case 0x68: i = 3; break;
        case 0x69: i = 4; break;
        case 0x6a: i = 5; break;
        case 0x6b: i = 6; break;
        case 0x6c: i = 7; break;
        case 0x6d: i = 8; break;
        case 0x6e: i = 9; break;
        case 0x6f: i = 10; break;
        default: id = -1; goto done;
        }
        if (g_740B00[i].key == -1 || g_740B00[i].key != g_ai_rule_engine_7409f0->Get_40E2A0())
            id = -1;
        else
            id = g_740B00[i].value;
    }
done:
    if (id < ((RGE_Game_World*)g_world_7409f4)->player_count_48 && id >= 0
        && ((T7409ECPlayer**)((RGE_Game_World*)g_world_7409f4)->players_4c)[id]) {
        switch (kind) {
        case 0:
            ((T7409E4Goals*)g_7409E4)->goals_21c[id].f0 = 0;
            break;
        case 3:
            ((T7409E4Goals*)g_7409E4)->goals_21c[id].f3 = 0;
            break;
        case 2:
            ((T7409E4Goals*)g_7409E4)->goals_21c[id].f2 = 0;
            break;
        case 1:
            ((T7409E4Goals*)g_7409E4)->goals_21c[id].f1 = 0;
            break;
        }
    }
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54ED50)
void __cdecl sub_54ED50(int id)
{
#ifndef MATCHED_NATIVE
    T54ED50List* list = ((T7409ECPlayer*)g_player_7409ec)->units_78;
    T54ED50Unit** items = list->items_04;
    int count = list->count_08;
    if (((T7409ECPlayer*)g_player_7409ec)->counts_974[id] < 1)
        return;
    int t = id;
    int r = ((T7409E4Ai*)g_7409E4)->Class_5606C0(id);
    if (r != -1)
        t = ((T7409E4Ai*)g_7409E4)->Map_560BE0(r);
    T54ED50Unit* u;
    int i;
    for (i = 0; i < count; i++) {
        u = items[i];
        if (u->master_08->id_10 == id) {
            ((T7409ECPlayer*)g_player_7409ec)->Select_59EF50(u);
            return;
        }
    }
    if (t == id)
        return;
    for (i = 0; i < count; i++) {
        u = items[i];
        if (u->master_08->id_10 == t) {
            ((T7409ECPlayer*)g_player_7409ec)->Select_59EF50(u);
            return;
        }
    }
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54EE00)
void __cdecl sub_54EE00(int id)
{
#ifndef MATCHED_NATIVE
    T54ED50List* list = ((T7409ECPlayer*)g_player_7409ec)->units_78;
    T54ED50Unit** items = list->items_04;
    int count = list->count_08;
    int i;
    if (id == 0x53) {
        if (*(short*)(g_player_7409ec + 0xf58) < 1)
            return;
        T54EE00Unit* last = 0;
        for (i = 0; i < count; i++) {
            T54EE00Unit* u = (T54EE00Unit*)items[i];
            if (u->master_08->cls_16 == 4) {
                if (u->Idle_164()) {
                    ((T7409ECPlayer*)g_player_7409ec)->Select_59EF50((T54ED50Unit*)u);
                    return;
                }
                last = u;
            }
        }
        if (last)
            ((T7409ECPlayer*)g_player_7409ec)->Select_59EF50((T54ED50Unit*)last);
        return;
    }
    if (((T7409ECPlayer*)g_player_7409ec)->counts_974[id] < 1)
        return;
    int t = id;
    int r = ((T7409E4Ai*)g_7409E4)->Class_5606C0(id);
    if (r != -1)
        t = ((T7409E4Ai*)g_7409E4)->Map_560BE0(r);
    T54ED50Unit* u;
    for (i = 0; i < count; i++) {
        u = items[i];
        if (u->master_08->id_10 == id) {
            ((T7409ECPlayer*)g_player_7409ec)->Select_59EF50(u);
            return;
        }
    }
    if (t == id)
        return;
    for (i = 0; i < count; i++) {
        u = items[i];
        if (u->master_08->id_10 == t) {
            ((T7409ECPlayer*)g_player_7409ec)->Select_59EF50(u);
            return;
        }
    }
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54EF20)
void __cdecl sub_54EF20(int a)
{
#ifndef MATCHED_NATIVE
    g_ai_rule_engine_7409f0->Disable_40E620(a);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54EF40 — global-object no-argument forwarder.
MATCH_FUNC(0x54EF40)
void __cdecl sub_54EF40()
{
    (((T40E600*)ADDR(g_ai_rule_engine_7409f0)))->Other_40E600();
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54EF50)
void __cdecl sub_54EF50(int a)
{
#ifndef MATCHED_NATIVE
    g_741f58->DisableTimer_411AF0(*(int*)(g_player_7409ec + 0x9c), a);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54EF70 — AI rule action: enable the rule chain a (0x40E680 on the rule engine).
MATCH_FUNC(0x54EF70)
void __cdecl sub_54EF70(int a)
{
#ifndef MATCHED_NATIVE
    g_ai_rule_engine_7409f0->Enable_40E680(a);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54EF90)
void __cdecl sub_54EF90(int a, int b)
{
#ifndef MATCHED_NATIVE
    g_741f58->EnableTimer_411B10(*(int*)(g_player_7409ec + 0x9c), a, b);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54EFC0 — AI rule action: for (a1-1) in 0..1, call the AI object's 0x562520.
MATCH_FUNC(0x54EFC0)
void __cdecl sub_54EFC0(int a1)
{
    a1--;
    if (a1 < 0)
        return;
    if (a1 >= 2)
        return;
    ((T7409E4Ai*)g_7409E4)->SetSlot_562520(a1);
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54EFE0 — AI rule action: [g_7409E4 + 0x1A8] = random 1..n.
MATCH_FUNC(0x54EFE0)
void __cdecl sub_54EFE0(int n)
{
#ifndef MATCHED_NATIVE
    char* g = g_7409E4;
    *(int*)(g + 0x1a8) = rand() % n + 1;
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F000)
void __cdecl sub_54F000(int id)
{
#ifndef MATCHED_NATIVE
    sub_4108A0(g_7409DC, "%s", g_ai_rule_engine_7409f0->Item_40E270(id));
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F030)
void __cdecl sub_54F030(int v)
{
#ifndef MATCHED_NATIVE
    sub_4108A0(g_7409DC, "Trace %d", v);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F050)
void __cdecl sub_54F050(int a1)
{
    (((T4AED50*)ADDR(g_player_7409ec)))->Clear_4AED50(a1);
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F070)
void __cdecl sub_54F070(int id)
{
#ifndef MATCHED_NATIVE
    T54F070Tech* t = **(T54F070Tech***)(g_player_7409ec + 0x102c);
    if (t[id].state_4 == 1 && ((T54F070Player*)g_player_7409ec)->M_59FA60(id, 0, 1, 1)) {
        int b = ((T54F070Ai*)g_7409E4)->Find_55F1B0(id);
        if (b != -1)
            ((T54F070Player*)g_player_7409ec)->Research_174(id, b, -1);
    }
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F0D0)
void __cdecl sub_54F0D0()
{
#ifndef MATCHED_NATIVE
    int me = g_game_6645c4->Find_41F880(*(int*)(g_player_7409ec + 0x9c));
    if (me != -1)
        ((T54F0D0Player*)g_player_7409ec)->Slot_D8(me, 0);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54F100 — AI rule action: player 0x59F6B0(a) when its +0xA1C count >= 1.
MATCH_FUNC(0x54F100)
void __cdecl sub_54F100(int a)
{
#ifndef MATCHED_NATIVE
    if (*(short*)(g_player_7409ec + 0xa1c) >= 1)
        ((T54E260Player*)g_player_7409ec)->Cmd_59F6B0(a);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F120)
void __cdecl sub_54F120(int kind, int v)
{
#ifndef MATCHED_NATIVE
    switch (kind) {
    case 1:
        (*(T58E030**)(*(char**)(g_player_7409ec + 0x8c) + 0x68))->SendAISettings_58E030(*(short*)(g_player_7409ec + 0x9c), 2, v);
        break;
    case 0:
        (*(T58E030**)(*(char**)(g_player_7409ec + 0x8c) + 0x68))->SendAISettings_58E030(*(short*)(g_player_7409ec + 0x9c), 1, v);
        break;
    }
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F160)
extern "C" void __cdecl sub_54F160(int v)
{
    *(int*)(g_7409E4 + 0x104) = v;
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54F180 — AI rule action: two-argument player forwarder (0x4AECF0).
MATCH_FUNC(0x54F180)
void __cdecl sub_54F180(int a, int b)
{
#ifndef MATCHED_NATIVE
    ((T54E260Player*)g_player_7409ec)->SetPct_4AECF0(a, b);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54F1A0 — AI rule action: forward (a1-1, a2) to the AI object's 0x562F00.
MATCH_FUNC(0x54F1A0)
void __cdecl sub_54F1A0(int a1, int a2)
{
    ((T7409E4Ai*)g_7409E4)->M_562F00(a1 - 1, a2);
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F1C0)
void Set_54F1C0(int index, int value)
{
    if (index >= 1 && index <= 0x100)
        g_740b54[index] = value;
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F1E0)
void Set_54F1E0(int index)
{
    if (index >= 0 && index < 0x100)
        g_741b58[index] = 1;
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F200)
void __cdecl sub_54F200(int id, int v)
{
#ifndef MATCHED_NATIVE
    if (id < -100 && id > -206) {
        sub_54D2C0(id, (void (__cdecl*)(int, int))sub_54F200, v);
        return;
    }
    if (id < 0x70 && id > 0x64) {
        int i;
        switch (id) {
        case 0x65: i = 0; break;
        case 0x66: i = 1; break;
        case 0x67: i = 2; break;
        case 0x68: i = 3; break;
        case 0x69: i = 4; break;
        case 0x6a: i = 5; break;
        case 0x6b: i = 6; break;
        case 0x6c: i = 7; break;
        case 0x6d: i = 8; break;
        case 0x6e: i = 9; break;
        case 0x6f: i = 10; break;
        default: id = -1; goto done;
        }
        if (g_740B00[i].key == -1 || g_740B00[i].key != g_ai_rule_engine_7409f0->Get_40E2A0())
            id = -1;
        else
            id = g_740B00[i].value;
    }
done:
    if (id < ((RGE_Game_World*)g_world_7409f4)->player_count_48 && id >= 0
        && ((T7409ECPlayer**)((RGE_Game_World*)g_world_7409f4)->players_4c)[id])
        ((T54F200Player*)g_player_7409ec)->Set_28(id, v);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F320)
void __cdecl sub_54F320(int kind, int v)
{
#ifndef MATCHED_NATIVE
    switch (kind) {
    default:
        ((TribeTacticalAIModule*)g_7409E0)->SetSn_579660(kind, v);
        break;
    case 0xdb:
        (*(T58E030**)(*(char**)(g_player_7409ec + 0x8c) + 0x68))->SendAISettings_58E030(*(short*)(g_player_7409ec + 0x9c), 4, v);
        break;
    case 0xda:
        (*(T58E030**)(*(char**)(g_player_7409ec + 0x8c) + 0x68))->SendAISettings_58E030(*(short*)(g_player_7409ec + 0x9c), 3, v);
        break;
    case 0x8f:
        (*(T58E030**)(*(char**)(g_player_7409ec + 0x8c) + 0x68))->SendAISettings_58E030(*(short*)(g_player_7409ec + 0x9c), 5, v);
        break;
    }
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F380)
void __cdecl sub_54F380()
{
#ifndef MATCHED_NATIVE
    if (*(short*)(g_player_7409ec + 0xa18) >= 1 && ((T54E260Player*)g_player_7409ec)->M_59FA90(1, 1))
        ((T54F380Player*)g_player_7409ec)->Slot_180();
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F3B0)
void __cdecl sub_54F3B0(int v)
{
#ifndef MATCHED_NATIVE
    sprintf(g_7409F8, "%d", v);
    ((T422A80Chat*)g_chat_log_664524)->Chat_422A80((int)g_662be0, g_7409F8, -1, 0);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F3F0)
void __cdecl sub_54F3F0(int a, int b)
{
#ifndef MATCHED_NATIVE
    sprintf(g_7409F8, "%d", rand() % b + a);
    ((T422A80Chat*)g_chat_log_664524)->Chat_422A80((int)g_662be0, g_7409F8, -1, 0);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// 0x54F430 — AI rule action: train id (or a resolved -299..-271 class id)
// at the building that makes it.
MATCH_FUNC(0x54F430)
void __cdecl sub_54F430(int id)
{
#ifndef MATCHED_NATIVE
    if (id < -270 && id > -300) {
        id = ((T7409E4Ai*)g_7409E4)->Upgrade_5612F0(id);
        if (id == -1)
            return;
    } else if (!((T7409ECPlayer*)g_player_7409ec)->M_4AB180(id))
        return;
    if (!((T7409ECPlayer*)g_player_7409ec)->CanAfford_59F7F0(id, 0, 1.0f, 0, 1, 1))
        return;
    int b = ((T7409E4Ai*)g_7409E4)->Find_55F170(id);
    if (b == -1)
        return;
    int r = ((T7409E4Ai*)g_7409E4)->Class_5606C0(id);
    if (r != -1)
        id = ((T7409E4Ai*)g_7409E4)->Map_560BE0(r);
    ((T7409ECPlayer*)g_player_7409ec)->Train_168(id, b, -1);
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
MATCH_FUNC(0x54F4D0)
void __cdecl sub_54F4D0(int id, int kind, int amount)
{
#ifndef MATCHED_NATIVE
    if (id < -100 && id > -206) {
        sub_54D820(id, sub_54F4D0, kind, amount);
        return;
    }
    if (id < 0x70 && id > 0x64) {
        int i;
        switch (id) {
        case 0x65: i = 0; break;
        case 0x66: i = 1; break;
        case 0x67: i = 2; break;
        case 0x68: i = 3; break;
        case 0x69: i = 4; break;
        case 0x6a: i = 5; break;
        case 0x6b: i = 6; break;
        case 0x6c: i = 7; break;
        case 0x6d: i = 8; break;
        case 0x6e: i = 9; break;
        case 0x6f: i = 10; break;
        default: id = -1; goto done;
        }
        if (g_740B00[i].key == -1 || g_740B00[i].key != g_ai_rule_engine_7409f0->Get_40E2A0())
            id = -1;
        else
            id = g_740B00[i].value;
    }
done:
    if (id < ((RGE_Game_World*)g_world_7409f4)->player_count_48 && id >= 0
        && ((T7409ECPlayer**)((RGE_Game_World*)g_world_7409f4)->players_4c)[id]
        && id != *(int*)(g_player_7409ec + 0x9c)) {
        float* res = *(float**)(g_player_7409ec + 0xa8);
        if (res[kind] > 0.0f && *(short*)(g_player_7409ec + 0xa1c) >= 1 && kind >= 0 && kind <= 3) {
            float v = res[0x2e];
            ((T54F4D0Player*)g_player_7409ec)->Tribute_14C(id, kind, (float)amount, v);
        }
    }
#endif
}
#undef T7409_PAD10

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define LOG_54F640 (*(T54F640Log**)&g_7409DC)   // g_7409DC is declared char*
MATCH_FUNC(0x54F640)
void __cdecl sub_54F640(TRIBE_World* w, T40E8D0* parser)
{
    g_world_7409f4 = (char*)w;
    g_ai_rule_engine_7409f0 = (TAIRuleEngine*)parser;
    if (!LOG_54F640)
        LOG_54F640 = new T54F640Log;
    LOG_54F640->Open_440D40("AILog", 1);
    LOG_54F640->SetToFile_440B40(1);
    LOG_54F640->SetToOutput_440B80(1);
    sub_4108A0(g_7409DC, "AILog LOGGING STARTED --------------------------------------------");
    TAIRuleEngine* s = (TAIRuleEngine*)parser;
    s->AddAction_40ED40("acknowledge-event", 2, (int)Zero_54DDE0);
    if (g_ej_ver_741f9c >= 0.08f) {
        s->AddAction_40ED40("acknowledge-taunt", 2, (int)sub_54DE00);
    }
    if (g_ej_ver_741f9c >= 0.06f) {
        s->AddAction_40ED40("attack-now", 0, (int)sub_54DF30);
    }
    s->AddAction_40ED40("build", 1, (int)sub_54DF40);
    if (g_ej_ver_741f9c >= 0.07f) {
        s->AddAction_40ED40("build-forward", 1, (int)sub_54E010);
    }
    s->AddAction_40ED40("build-gate", 1, (int)sub_54E0E0);
    s->AddAction_40ED40("build-wall", 2, (int)sub_54E190);
    s->AddAction_40ED40("buy-commodity", 1, (int)sub_54E260);
    if (g_ej_ver_741f9c >= 0.18f) {
        s->AddAction_40ED40("cc-add-resource", 2, (int)sub_54E280);
    }
    s->AddAction_40ED40("chat-local", 1, (int)sub_54E2B0);
    if (g_ej_ver_741f9c >= 0.03f) {
        s->AddAction_40ED40("chat-local-using-id", 1, (int)sub_54E2E0);
        if (g_ej_ver_741f9c >= 0.03f) {
            s->AddAction_40ED40("chat-local-using-range", 2, (int)sub_54E320);
        }
    }
    s->AddAction_40ED40("chat-local-to-self", 1, (int)sub_54E370);
    s->AddAction_40ED40("chat-to-all", 1, (int)sub_54E3C0);
    if (g_ej_ver_741f9c >= 0.03f) {
        s->AddAction_40ED40("chat-to-all-using-id", 1, (int)sub_54E420);
        if (g_ej_ver_741f9c >= 0.03f) {
            s->AddAction_40ED40("chat-to-all-using-range", 2, (int)sub_54E490);
        }
    }
    s->AddAction_40ED40("chat-to-allies", 1, (int)sub_54E4B0);
    if (g_ej_ver_741f9c >= 0.03f) {
        s->AddAction_40ED40("chat-to-allies-using-id", 1, (int)sub_54E580);
        if (g_ej_ver_741f9c >= 0.03f) {
            s->AddAction_40ED40("chat-to-allies-using-range", 2, (int)sub_54E660);
        }
    }
    s->AddAction_40ED40("chat-to-enemies", 1, (int)sub_54E680);
    if (g_ej_ver_741f9c >= 0.03f) {
        s->AddAction_40ED40("chat-to-enemies-using-id", 1, (int)sub_54E750);
        if (g_ej_ver_741f9c >= 0.03f) {
            s->AddAction_40ED40("chat-to-enemies-using-range", 2, (int)sub_54E830);
        }
    }
    s->AddAction_40ED40("chat-to-player", 2, (int)sub_54E850);
    if (g_ej_ver_741f9c >= 0.03f) {
        s->AddAction_40ED40("chat-to-player-using-id", 2, (int)sub_54E9D0);
        if (g_ej_ver_741f9c >= 0.03f) {
            s->AddAction_40ED40("chat-to-player-using-range", 3, (int)sub_54EB60);
        }
    }
    s->AddAction_40ED40("chat-trace", 1, (int)sub_54EB80);
    s->AddAction_40ED40("clear-tribute-memory", 2, (int)sub_54EBD0);
    s->AddAction_40ED40("delete-building", 1, (int)sub_54ED50);
    s->AddAction_40ED40("delete-unit", 1, (int)sub_54EE00);
    s->AddAction_40ED40("disable-rule", 1, (int)sub_54EF20);
    s->AddAction_40ED40("disable-self", 0, (int)sub_54EF40);
    s->AddAction_40ED40("disable-timer", 1, (int)sub_54EF50);
    s->AddAction_40ED40("do-nothing", 0, (int)Nop_4378C0);
    s->AddAction_40ED40("enable-rule", 1, (int)sub_54EF70);
    s->AddAction_40ED40("enable-timer", 2, (int)sub_54EF90);
    if (g_ej_ver_741f9c >= 0.22f) {
        s->AddAction_40ED40("enable-wall-placement", 1, (int)sub_54EFC0);
    }
    s->AddAction_40ED40("generate-random-number", 1, (int)sub_54EFE0);
    s->AddAction_40ED40("log", 1, (int)sub_54F000);
    s->AddAction_40ED40("log-trace", 1, (int)sub_54F030);
    s->AddAction_40ED40("release-escrow", 1, (int)sub_54F050);
    s->AddAction_40ED40("research", 1, (int)sub_54F070);
    s->AddAction_40ED40("resign", 0, (int)sub_54F0D0);
    s->AddAction_40ED40("sell-commodity", 1, (int)sub_54F100);
    if (g_ej_ver_741f9c >= 0.2f) {
        s->AddAction_40ED40("set-author-name", 1, (int)Nop_4378C0);
        if (g_ej_ver_741f9c >= 0.2f) {
            s->AddAction_40ED40("set-author-email", 1, (int)Nop_4378C0);
            if (g_ej_ver_741f9c >= 0.2f) {
                s->AddAction_40ED40("set-author-version", 1, (int)Nop_4378C0);
            }
        }
    }
    s->AddAction_40ED40("set-difficulty-parameter", 2, (int)sub_54F120);
    s->AddAction_40ED40("set-doctrine", 1, (int)sub_54F160);
    s->AddAction_40ED40("set-escrow-percentage", 2, (int)sub_54F180);
    s->AddAction_40ED40("set-goal", 2, (int)sub_54F1A0);
    if (g_ej_ver_741f9c >= 0.09f) {
        s->AddAction_40ED40("set-shared-goal", 2, (int)Set_54F1C0);
    }
    s->AddAction_40ED40("set-signal", 1, (int)Set_54F1E0);
    s->AddAction_40ED40("set-stance", 2, (int)sub_54F200);
    s->AddAction_40ED40("set-strategic-number", 2, (int)sub_54F320);
    if (g_ej_ver_741f9c >= 0.04f) {
        s->AddAction_40ED40("spy", 0, (int)sub_54F380);
    }
    s->AddAction_40ED40("taunt", 1, (int)sub_54F3B0);
    if (g_ej_ver_741f9c >= 0.03f) {
        s->AddAction_40ED40("taunt-using-range", 2, (int)sub_54F3F0);
    }
    s->AddAction_40ED40("train", 1, (int)sub_54F430);
    s->AddAction_40ED40("tribute-to-player", 3, (int)sub_54F4D0);
}
#undef T7409_PAD10
#undef LOG_54F640

#define T7409_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define LOG_54F640 (*(T54F640Log**)&g_7409DC)   // g_7409DC is declared char*
// 0x54FCF0 — bind the AI rule globals to AI player ai (+0x1068 = its AI).
MATCH_FUNC(0x54FCF0)
void __cdecl sub_54FCF0(char* ai)
{
#ifndef MATCHED_NATIVE
    g_player_7409ec = ai;
    g_7409E8 = *(char**)(ai + 0x1068) + 0x104;
    g_7409E4 = *(char**)(ai + 0x1068) + 0x1658;
    g_7409E0 = *(char**)(ai + 0x1068) + 0x40e4;
    g_740AF8 = 0;
#endif
}
#undef T7409_PAD10
#undef LOG_54F640

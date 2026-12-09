// C_vt629B74 — vtable class 0x629B74: "Strategy AI" module (id 0x3F0, base
// 0x411980 / vtable 0x61D6C8), embedded at AI player (C_vt6299CC) +0x3818.
// Owns the strategic-number table (C_vt629B70) at +0x368 and loads the
// player's .per script through the world rule engine (+0x72C, context +0x730).
#pragma once

#include "Function.hpp"
#include "sim/C_vt629B70.hpp"
#include "sim/C_cluster_55FA40.hpp"

// World rule engine (app/C_cluster_40F0C0), only the calls used here.
class Rules629B74 {
public:
    int New_40ED90(int kind);
    void Free_40EE00(int ctx);
    int Parse_40EEA0(int ctx, char* name, char* (__cdecl* fn)(char* out, char* name), void* a4);
};
struct World629B74 {
    char pad_00[0x1f8];
    Rules629B74* rules_1f8;       // +0x1F8
};
struct Player629B74 {
    char pad_00[0x8c];
    World629B74* world_8c;        // +0x8C
};
// C_vt629B70 calls used by 0x56F470.
class SN629B74 {
public:
    int Check_56CB60(Player629B74* player, int sn);
    int Apply_56CBD0(Player629B74* player, int arg, int sn);
};
struct Ai629B74 {
    char pad_00[0x5278];
    Player629B74* player_5278;    // +0x5278
};

class C_vt629B74 {
public:
    void* vtbl_00;                // +0x000
    char pad_04[0xf0 - 4];        // AI module base (0x61D6C8)
    Ai629B74* ai_f0;              // +0x0F0 owning AI player
    int f0f4;                     // +0x0F4
    char name_f8[0x101];          // +0x0F8 strategy name
    char file_1f9[0x101];         // +0x1F9 .per script name
    char pad_2fa[2];
    int f2fc[4];                  // +0x2FC
    float f30c[3];                // +0x30C
    int f318;                     // +0x318
    float f31c[3];                // +0x31C
    int f328;                     // +0x328
    int f32c;                     // +0x32C
    int f330;                     // +0x330
    int f334;                     // +0x334
    List55FA40 sns_338;           // +0x338 strategic numbers to check (dtor 0x40B4C0)
    List55FA40 set_348;           // +0x348 numbers 0x56CBD0 accepted (dtor 0x40B4C0)
    List55FA40 rest_358;          // +0x358 the others
    C_vt629B70 sn_368;            // +0x368 strategic numbers
    int f728;                     // +0x728
    Rules629B74* rules_72c;       // +0x72C
    int ctx_730;                  // +0x730 rule-engine context
    short f734;                   // +0x734
    short f736;                   // +0x736
    int f738;                     // +0x738
    int failed_73c;               // +0x73C script load failed
    char f740[4];                 // +0x740 parse state

    void SetAi_56EEF0(Ai629B74* ai, int noScript);
    static char* __cdecl Resolve_56F2E0(char* out, char* name);
    int SetNames_56F350(char* name, int setFile, char* file);
    int Load_56F3B0();
    void Refresh_56F470(int arg);
    C_vt629B74* D_56E010(int flags);   // 0x56E010 scalar deleting dtor (slot 0)
    char* Get_56F2D0();
};

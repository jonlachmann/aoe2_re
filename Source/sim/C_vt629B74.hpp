// TribeStrategyAIModule — vtable class 0x629B74: "Strategy AI" module (id 0x3F0, base
// 0x411980 / vtable 0x61D6C8), embedded at AI player (TribeMainDecisionAIModule) +0x3818.
// Owns the strategic-number table (C_vt629B70) at +0x368 and loads the
// player's .per script through the world rule engine (+0x72C, context +0x730).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/C_vt629B70.hpp"
#include "sim/C_cluster_55FA40.hpp"

// World rule engine (app/C_cluster_40F0C0), only the calls used here.
class Rules629B74 {
public:
    int New_40ED90(int kind);
    void Free_40EE00(int ctx);
    int Parse_40EEA0(int ctx, char* name, char* (__cdecl* fn)(char* out, char* name), void* a4);
    void Run_40E530(int ctx, short* state);   // evaluate the rules (0x56E5E0)
};
struct World629B74 {
    char pad_00[PAD(0x1f8, 688)];
    Rules629B74* rules_1f8;       // +0x1F8
};
struct Player629B74 {
    char pad_00[PAD(0x8c, 168)];
    World629B74* world_8c;        // +0x8C
    char pad_90[PAD(0x9c - 0x90, 24)];
    int id_9c;                    // +0x9C player number (0x56E5E0)
    char pad_a0[2];
    unsigned char state_a2;       // +0xA2 nonzero once out of the game (0x56E5E0)
    char pad_a3[PAD(0x1068 - 0xa3, 4249)];
    char* ai_1068;           // +0x1068 AI player (tactical module at +0x40E4)
};
class RGE_Player;
struct Ai629B74 {
    char pad_00[PAD(0xf0, 256)];
    RGE_Player* player_f0; // +0x0F0 (+0x84 victory conditions, 0x56E5E0)
    char pad_f4[PAD(0x5278 - 0xf4, 21544)];
    Player629B74* player_5278;    // +0x5278
};

// engine: TribeStrategyAIModule
// vtable 0x629B74 (was C_vt629B74)
class TribeStrategyAIModule {
public:
    void* vtbl_00;                // +0x000
    char pad_04[PAD(0xf0 - 4, 248)];        // AI module base (0x61D6C8)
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
    int amount_32c;                     // +0x32C
    int amount_330;                     // +0x330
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
    char error_file_740[0x104];             // +0x740 parse error: file name
    int line_844;                 // +0x844 parse error line (-1 none)
    char text_848[0x80];          // +0x848 parse error detail
    int err_8c8;                  // +0x8C8 parse error code (0..26)

    void SetAi_56EEF0(Ai629B74* ai, int noScript);
    int Save_56EF40(int fd);
    static char* __cdecl Resolve_56F2E0(char* out, char* name);
    int SetNames_56F350(char* name, PTRINT setFile, char* file);
    int Load_56F3B0();
    void Refresh_56F470(int arg);
    int Update_56E5E0(int a1);         // vtable +0x30
    TribeStrategyAIModule* D_56E010(int flags);   // 0x56E010 scalar deleting dtor (slot 0)
    char* GetName_56F2D0();
};

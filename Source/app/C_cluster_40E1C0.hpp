// C_cluster_40E1C0 — cluster anchored at 0x40E1C0 (app region).
// The rule-set runner: the same object as C_cluster_40F0C0 (app/
// C_cluster_40F0C0.hpp, operators at +0x10, Fire_40E830); this view carries
// the rule sets (+0x1C count, +0x20 16-byte entries) and the current-run
// pointers (+0x28..+0x30).
#pragma once

#include "Function.hpp"
#include "app/C_cluster_40F0C0.hpp"

// 16-byte rule set (+0x20 array): +0 enabled, +0xA rule count, +0xC rules.
struct C_cluster_40E1C0_Set {
    int used_0;                  // +0x0 (0x40E6E0 tests it)
    int index_4;                  // +0x4
    short capacity_8;                // +0x8
    short count_0a;               // +0xA
    C_cluster_40F0C0_RuleNodes* rules_0c; // +0xC, 0x190-byte rules
};

// Result of 0x40E530: rules in the set, rules that fired.
struct C_cluster_40E1C0_Result {
    short total;
    short fired;
};

class C_cluster_40E1C0 {
public:
    char pad_0[0x6];
    short count_6;   // +0x6
    char** items_8;   // +0x8
    char pad_c[0x2];
    short nops_0e;                // +0x0E operator count
    C_cluster_40F0C0_Op* ops_10;  // +0x10
    char pad_14[0x1C - 0x14];
    short nsets_1C;               // +0x1C
    char pad_1E[0x20 - 0x1E];
    C_cluster_40E1C0_Set* sets_20; // +0x20, stride 16 bytes
    int (*idtabs_24)[2];             // +0x24, stride 8 bytes
    C_cluster_40F0C0_RuleNodes* cur_28; // +0x28 rule being fired
    C_cluster_40E1C0_Set* cur_2c; // +0x2C set being run
    int* cur_30;                  // +0x30

    int AddId_40E1C0(int i);      // 0x40E1C0
    int AddSet_40E2E0(short n);
    int Reset_40E400(int i);      // 0x40E400   // 0x40E2E0 claim a free rule set
    int RunSet_40E530(int i, C_cluster_40E1C0_Result* out);
    int IsSetUsed_40E6E0(int i);
    int Disable_40E620(int idx);  // 0x40E620
    int Enable_40E680(int idx);   // 0x40E680
    int M_40E2A0();
    char* Item_40E270(int index);
};

// 0x40E600 view (body in app/C_cluster_40E1C0.cpp; also called from sim/C_global_7409EC.cpp).
class T40E600 {
public:
    int Other_40E600();
};

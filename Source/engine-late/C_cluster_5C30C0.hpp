// C_cluster_5C30C0 — cluster anchored at 0x5C30C0 (sim region).
// This TU carries the single byte-verified initializer (method 0x5D0370).
// vtbl_0 stores the vtable constant; owner_c is kept as a pointer field.
#pragma once

#include "Function.hpp"

// Score-item record the base class updates per category (0x5D07A0 switch).
struct ScoreItem5C30C0 {
    unsigned char type;           // +0x00 category 0..6
    unsigned char disabled;       // +0x01
    char pad_02[6];
    int attr;                     // +0x08 player attribute index
    int attr2;                    // +0x0C second attribute index
    int divisor;                  // +0x10 (category 4: best other player's value)
    int points;                   // +0x14
    int value;                    // +0x18 current points
    float best;                   // +0x1C
    float best2;                  // +0x20
    ScoreItem5C30C0* next_24;     // +0x24 next item of the +0x14 list (0x5D0700)
};

struct ScoreWorld5C30C0;

// Node of the +0x04 list walked by 0x5D0760.
struct ScoreNode5C30C0 {
    char pad_00[0x24];
    int attr_24;                  // +0x24
    int attr_28;                  // +0x28
    unsigned char group_2c;       // +0x2C group id (0x5D0620)
    char pad_2d;
    unsigned char kind_2e;        // +0x2E 1..3 (0x5D0620/0x5D0700)
    unsigned char mark_2f;        // +0x2F visited flag (0x5D0620)
    ScoreNode5C30C0* next_30;     // +0x30
};

// Player fields the score code reads.
struct ScorePlayer5C30C0 {
    char pad_00[0x8C];
    ScoreWorld5C30C0* world;      // +0x8C
    char pad_90[0x9C - 0x90];
    int id;                       // +0x9C
    char pad_a0[0xA8 - 0xA0];
    float* attributes;            // +0xA8
};

struct ScoreWorld5C30C0 {
    char pad_00[0x48];
    short num_players;            // +0x48
    char pad_4a[2];
    ScorePlayer5C30C0** players;  // +0x4C
};

class C_cluster_5C30C0 {
public:
    int vtbl_0;                   // +0x00
    struct ScoreNode5C30C0* head_4; // +0x04 node list (0x5D0760)
    int field_8;                  // +0x08
    ScorePlayer5C30C0* owner_C;   // +0x0C
    unsigned char field_10;       // +0x10
    char pad_11[0x14 - 0x11];
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1C;                 // +0x1C
    int field_20;                 // +0x20
    int field_24;                 // +0x24

    C_cluster_5C30C0* Init_5D0370(ScorePlayer5C30C0* owner);
    void Check_5D0620();
    unsigned char Refresh_5D0700();
    void Notify_5D0760(int attr);
    void Update_5D1540(ScoreNode5C30C0* n);
    void Update_5D07A0(ScoreItem5C30C0* it);
    void UpdateAttr_5D19D0(ScoreItem5C30C0* it);
    void UpdateDiff_5D1A30(ScoreItem5C30C0* it);
    void UpdateCat1_5D1AC0(ScoreItem5C30C0* it);
    void UpdateCat2_5D1B90(ScoreItem5C30C0* it);
    void UpdateCat3_5D1C80(ScoreItem5C30C0* it);
    void UpdateMost_5D1D70(ScoreItem5C30C0* it);
    void UpdateRatio_5D1E60(ScoreItem5C30C0* it);
};

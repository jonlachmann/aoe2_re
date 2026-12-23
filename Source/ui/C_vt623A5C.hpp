// RGE_RMM_Connection_Generator — vtable 0x623A5C (2 slots: 0x4C25F0 scalar dtor, 0x4C99D0).
// Derives from the 0x4BF5F0..0x4BF840 node grid (RGE_RANDOM_MAP_MODULE); the vptr
// is the grid's field_00. +0x350: groups of 0x59C bytes (count at +0), the
// number of groups at +0x22B8C.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_cluster_4BF6B0.hpp"

struct Group623A5C {
    int count;                   // +0x00
    int size_04[40];                // 0x4CACC0 defaults 1
    int size_var_a4[40];                // defaults 0
    int replace_144[40];               // defaults -1
    float cost_1e4[40];             // defaults 1.0f
    char pad_284[0x59c - 0x284];
};

// One group record as the class indexes it (stride 0x59C, base +0x38): the
// member positions come first, then the count and the per-terrain tables
// (Group623A5C above views the same bytes starting at the count).
struct GroupRec623A5C {
    struct { int x, y; } pos[99];  // +0x000
    int count;                     // +0x318
    int size_04[40];                  // +0x31C
    int size_var_a4[40];                  // +0x3BC
    int replace_144[40];                 // +0x45C
    float cost_1e4[40];               // +0x4FC
};

// Image of RGE_RMM_Connection_Generator +0x38..+0x22B90: the 0x4C9980 ctor's `src` block.
struct Init623A5C {
    struct { int x, y; } pos_00[99];   // +0x000 (class +0x38)
    Group623A5C groups[98];            // +0x318 (class +0x350)
    char pad_22880[0x22b54 - (0x318 + 98 * 0x59c)];
    int group_count;                   // +0x22B54 (class +0x22B8C)
};

// vtable 0x623A5C (was C_vt623A5C)
class RGE_RMM_Connection_Generator : public RGE_RANDOM_MAP_MODULE {
public:
    GroupRec623A5C recs[98];     // +0x38 (count of group g at +0x350 + g*0x59C)
    char pad_22640[0x22b8c - (0x38 + 98 * 0x59c)];
    int group_count;             // +0x22B8C

    char Build_4C99D0();
    void Dtor_4C99C0();
    bool IsWater_4C9A70(unsigned char terrain);
    void MarkShore_4C9AA0();
    void Connect_4C9C30(int group, int a, int b);
    RGE_RMM_Connection_Generator* Ctor_4C9980(PTRINT a1, PTRINT a2, void* src);
};

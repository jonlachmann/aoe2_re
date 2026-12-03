// C_cluster_524360 — the world's 0x10C-byte timed-entry wheel (new'd by the
// base world at 0x5E2C75, ctor 0x524360(world)). 60 one-second buckets at
// +0x0C (bucket index +0xFC), advanced from the world clock by 0x5248F0;
// entries also sit on a doubly linked list (+0x04 head, +0x08 tail).
#pragma once

#include "Function.hpp"

class C_vt62D238;

// One wheel entry (removed by 0x5246F0).
struct T524Node {
    char pad_00[4];
    int field_04;                 // +0x04 depth
    char pad_08[0x0c - 8];
    short field_0c;               // +0x0C facing
    char pad_0e[0x10 - 0x0e];
    int count_10;                 // +0x10 seconds left before expiry
    char pad_14[0x18 - 0x14];
    int slot_18;                  // +0x18 bucket index (-1 none)
    float x_1c;                   // +0x1C map position
    float y_20;                   // +0x20
    char pad_24[0x28 - 0x24];
    class C_cluster_525610* sprite_28; // +0x28 sprite record (sounds)
    char pad_2c[0x38 - 0x2c];
    T524Node* next_38;            // +0x38 bucket chain
    char pad_3c[0x40 - 0x3c];
    unsigned char flags_40;       // +0x40 (4 listed, 8 sound)
};

class C_cluster_524360 {
public:
    T524Node* field_00;           // +0x00
    T524Node* field_04;           // +0x04 list head
    T524Node* field_08;           // +0x08 list tail
    T524Node* slots_0c[60];       // +0x0C one-second buckets
    int slot_fc;                  // +0xFC current bucket
    C_vt62D238* world_100;        // +0x100 world (clock +0x10)
    unsigned time_104;            // +0x104 world time of the current bucket
    int field_108;                // +0x108
                                  // sizeof == 0x10C

    C_cluster_524360* Init_524360(C_vt62D238* w);
    void Grow_5243D0();           // 0x5243D0 add 100 free nodes
    void Remove_5246F0(T524Node* n);
    void Tick_5248F0();
    void Clear_5249A0();
    void Play_524F30(T524Node* n);
};

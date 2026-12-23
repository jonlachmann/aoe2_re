// C_cluster_524360 — the world's 0x10C-byte timed-entry wheel (new'd by the
// base world at 0x5E2C75, ctor 0x524360(world)). 60 one-second buckets at
// +0x0C (bucket index +0xFC), advanced from the world clock by 0x5248F0;
// entries also sit on a doubly linked list (+0x04 head, +0x08 tail).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class RGE_Game_World;

// One wheel entry (removed by 0x5246F0).
struct T524Owner;
struct T524Node {
    int x_00;                     // +0x00 screen x offset
    int field_04;                 // +0x04 depth / screen y offset
    unsigned time_08;             // +0x08 start time
    int field_0c;                 // +0x0C facing / frame
    int count_10;                 // +0x10 seconds left before expiry
    int period_14;                // +0x14 ms per frame (<=0: frame 0)
    int slot_18;                  // +0x18 bucket index (-1 none)
    float x_1c;                   // +0x1C map position
    float y_20;                   // +0x20
    int field_24;                 // +0x24
    class RGE_Sprite* sprite_28; // +0x28 sprite record (sounds)
    T524Owner* owner_2c;          // +0x2C owner (chain at its +0x18)
    T524Node* link_30;            // +0x30 next on the live/free list
    T524Node* prev_34;            // +0x34 previous on the live list
    T524Node* next_38;            // +0x38 bucket chain
    T524Node* chain_3c;           // +0x3C owner chain
    unsigned char flags_40;       // +0x40 (1 loop, 2 visible, 4 listed, 8 sound, 0x10 hidden, 0x20 real time)
};

// Owner of a chain of entries (+0x18 head, linked through +0x3C).
struct T524Owner {
    char pad_00[PAD(0x18, 32)];
    T524Node* list_18;            // +0x18
};

class C_cluster_524360 {
public:
    T524Node* field_00;           // +0x00
    T524Node* field_04;           // +0x04 list head
    T524Node* field_08;           // +0x08 list tail
    T524Node* slots_0c[60];       // +0x0C one-second buckets
    int slot_fc;                  // +0xFC current bucket
    RGE_Game_World* world_100;        // +0x100 world (clock +0x10)
    unsigned time_104;            // +0x104 world time of the current bucket
    int field_108;                // +0x108
                                  // sizeof == 0x10C

    C_cluster_524360* Init_524360(RGE_Game_World* w);
    void FreeBlocks_5243A0();
    void Grow_5243D0();           // 0x5243D0 add 100 free nodes
    T524Node* Add_524420(class RGE_Sprite* sprite, float x, float y, int a3, int a4, unsigned char flags, int a6);
    T524Node* AddId_524690(int id, float x, float y, int a3, int a4, unsigned char flags, int a6);
    void Place_524C10(T524Node* n); // 0x524C10 screen offset / owner chain
    void Remove_5246F0(T524Node* n);
    void Move_5247B0(T524Node* n, float x, float y, int a3);
    PTRINT Show_5247E0(PTRINT node, int on);  // 0x5247E0 (body sub_5247E0: ecx unused)
    void Draw_524810(T524Node* n, int x, int y, class TDrawArea* area, unsigned char vis);
    void Tick_5248F0();
    void Clear_5249A0();
    void Save_5249E0(int fd);
    void Load_524AB0(int fd);
    void Play_524F30(T524Node* n);
};

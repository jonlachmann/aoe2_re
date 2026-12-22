// RGE_RMM_Terrain_Generator — vtable 0x623B20 (2 slots: 0x4C25F0 shared scalar dtor that thunks
// to the base dtor 0x4BF2A0, 0x4CAE60). Derives from the 0x4BF5F0..0x4BF840 node
// grid (RGE_RANDOM_MAP_MODULE); the vptr is the grid's field_00. The constructor copies
// a 0x5CF-dword block (0x173C bytes) from +0x38, so the whole +0x38..+0x1774
// region is opaque payload; a dword at +0x1774 follows it (class size 0x1778).
#pragma once

#include "Function.hpp"
#include "ui/C_cluster_4BF6B0.hpp"

// One 0x2C-byte entry of the +0x38 payload, passed by value to 0x4CB4A0.
struct S4CB4A0Rec {
    int data[11];                // +0x00 .. +0x28
};

// One 0x10-byte scoring entry of the +0x1140 table read by 4CB2A0.
struct S4CB2A0Rec {
    int x;                       // +0x00
    int y;                       // +0x04
    int limit;                   // +0x08
    int weight;                  // +0x0C
};

// vtable 0x623B20 (was C_vt623B20)
class RGE_RMM_Terrain_Generator : public RGE_RANDOM_MAP_MODULE {
public:
    char pad_38[0x1104];         // +0x38..+0x113C, 99 entries of S4CB4A0Rec
    int terrain_count_113c;              // +0x113C entry count
    S4CB2A0Rec avoid_1140[99]; // +0x1140..+0x1770
    int avoid_count_1770;              // +0x1770 scoring entry count
    int field_1774;              // +0x1774 (after the copied payload)
    enum { kSizeof = 0x1778 };   // new(0x1778) before the ctor 0x4CAE20 in 0x4C56B0 / 0x4C13A0 (was a 4-byte tail pad)

    RGE_RMM_Terrain_Generator* Init_4CAE20(int a1, int a2, void* src);
    char Build_4CAE60();
    void GradeGrid_4CB2A0();
    void LinkNodes_4CB3C0(GridNode4BF6B0* head, int a2);
    char PlaceTerrain_4CB4A0(S4CB4A0Rec rec);
    unsigned char Check_4CB0E0_alias(int x, int y, S4CB4A0Rec rec);  // 0x4CB0E0, args as the by-value record
    float Scale4_4CB3A0_alias(int a1, int a2, int a3, int a4);  // 0x4CB3A0 called with ecx = this
    void MarkBeach_4CAF60();
    char IsWater_4C9A70(unsigned char a1);
    unsigned char Check_4CB0E0(int x, int y, int a2, int a3, int terr, int a5,
        int radius, int terr2, int a8, int a9, int lo, int hi, int noObj);
};

// C_vt623A5C — vtable 0x623A5C (2 slots: 0x4C25F0 scalar dtor, 0x4C99D0).
// Derives from the 0x4BF5F0..0x4BF840 node grid (C_cluster_4BF6B0); the vptr
// is the grid's field_00. +0x350: groups of 0x59C bytes (count at +0), the
// number of groups at +0x22B8C.
#pragma once

#include "Function.hpp"
#include "ui/C_cluster_4BF6B0.hpp"

struct Group623A5C {
    int count;                   // +0x00
    char pad_04[0x59c - 4];
};

class C_vt623A5C : public C_cluster_4BF6B0 {
public:
    char pad_38[0x350 - 0x38];
    Group623A5C groups[98];      // +0x350
    char pad_22608[0x22b8c - (0x350 + 98 * 0x59c)];
    int group_count;             // +0x22B8C

    char Build_4C99D0();
    bool IsWater_4C9A70(unsigned char terrain);
    void MarkShore_4C9AA0();
    void Link_4C9C30(int group, int a, int b);
    C_vt623A5C* Ctor_4C9980(int a1, int a2, void* src);
};

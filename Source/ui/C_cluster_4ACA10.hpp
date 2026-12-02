// C_cluster_4ACA10 — cluster anchored at 0x4ACA10 (ui region).
// This TU carries the single byte-verified word pair setter at +0x170/+0x172.
#pragma once

#include "Function.hpp"

struct S4ACA10Sub {
    char pad_00[0xa8];
    float rate;                   // +0xA8
};

class C_cluster_4ACA10 {
public:
    char pad_00[0x8c];
    S4ACA10Sub* field_8c;         // +0x8C
    char pad_90[0x168 - 0x90];
    float field_168;              // +0x168, current x
    float field_16c;              // +0x16C, current y
    unsigned short field_170;     // +0x170
    unsigned short field_172;     // +0x172
    float field_174;              // +0x174, delta x
    float field_178;              // +0x178, delta y
    float field_17c;              // +0x17C, end x
    float field_180;              // +0x180, end y
    float field_184;              // +0x184, start x
    float field_188;              // +0x188, start y
    float field_18c;              // +0x18C, duration
    float field_190;              // +0x190, elapsed

    void Set_4ACA10(unsigned short a, unsigned short b);
    void Step_4AEE80();
};

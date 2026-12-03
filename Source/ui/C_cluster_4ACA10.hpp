// C_cluster_4ACA10 — cluster anchored at 0x4ACA10 (ui region).
// This TU carries the single byte-verified word pair setter at +0x170/+0x172.
#pragma once

#include "Function.hpp"

struct S4ACA10Map { char pad_00[8]; int w; int h; };   // +0x08 width, +0x0C height

struct S4ACA10Sub {
    char pad_00[0x29];
    char field_29;                // +0x29
    char pad_2a[0x34 - 0x2a];
    S4ACA10Map* map_34;           // +0x34
    char pad_38[0x7c - 0x38];
    int* tab_7c;                  // +0x7C
    char pad_80[0xa8 - 0x80];
    float rate;                   // +0xA8
};

class C_cluster_4ACA10 {
public:
    char pad_00[0x8c];
    S4ACA10Sub* field_8c;         // +0x8C
    char pad_90[0x158 - 0x90];
    int field_158;                // +0x158
    char pad_15c[0x168 - 0x15c];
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
    void SetPos_4ACA30(float x, float y, int force);
    void SetTab_4ACB40(unsigned char i);
    void Step_4AEE80();
};

// 8-byte pair vector (0x4AEF90..0x4AF060): capacity, count, running total,
// a "shrink on reset" flag and the calloc'd data.
struct S4AF060Pair { int a, b; };
class S4AF060Vec {
public:
    int cap_00;                   // +0x00
    int count_04;                 // +0x04
    int total_08;                 // +0x08
    int dirty_0c;                 // +0x0C
    S4AF060Pair* data_10;         // +0x10

    void Add_4AEF90(int a, int b);
    void Reset_4AF020();
    S4AF060Vec* Init_4AF060(int n);
};

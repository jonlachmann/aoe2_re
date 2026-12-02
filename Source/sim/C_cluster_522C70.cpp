// C_cluster_522C70 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>

extern int __cdecl sub_5F8FF0(int a1, int a2);

// 0x522FF0 — sort the two coordinate pairs, clamp to +0x50/+0x54 and store.
class TClipSpan {
public:
    char pad_00[0x50];
    int field_50;                 // +0x50
    int field_54;                 // +0x54
    int field_58;                 // +0x58
    int field_5c;                 // +0x5C
    int field_60;                 // +0x60
    int field_64;                 // +0x64
    void SetRect_522FF0(int a1, int a2, int a3, int a4);
};


// 0x522C70 — initialise the +0x00..+0x28 block, run the interior reset, and,
// when a1 is positive, configure the +0x08 stride pair and dispatch a1.
class S522C70 {
public:
    int field_00;                   // +0x00
    int field_04;                   // +0x04
    int field_08;                   // +0x08
    int field_0c;                   // +0x0C
    int field_10;                   // +0x10
    int field_14;                   // +0x14
    int field_18;                   // +0x18
    int field_1c;                   // +0x1C
    int field_20;                   // +0x20
    int field_24;                   // +0x24
    int field_28;                   // +0x28
    void M_5DCC30();
    void M_5DC590(int a1);
    void M_522D20(int a1);
    S522C70* M_522C70(int a1, int a2, int a3);
    S522C70(int a1, int a2, int a3);
    ~S522C70();
};

class C_cluster_522EB0 : public S522C70 {
public:
    char pad_2c[0x3c - 0x2c];
    void* field_3c;               // +0x3C
    void* field_40;               // +0x40
    void* field_44;               // +0x44
    void* field_48;               // +0x48
    void* field_4c;               // +0x4C
    int field_50;                 // +0x50 height limit
    int field_54;                 // +0x54 width limit
    C_cluster_522EB0(int w, int h);
    ~C_cluster_522EB0();
};

// 0x522EB0 — constructor of the 0x68 clip-span object: base initializer
// (0x522C70) gets (ceil(w/32)*h, h*16, 0x10), then the +0x50/+0x54 limits
// are clamped to at least 16, SetRect_522FF0(0,0,w-1,h-1) runs, and five
// h-entry integer arrays (+0x3C..+0x4C) are allocated through 0x5F8FF0.
S522C70::S522C70(int a1, int a2, int a3)
{
    field_14 = -1;
    field_18 = -1;
    field_00 = 0;
    field_04 = 0;
    field_0c = 8;
    field_08 = 0;
    field_10 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = a2;
    field_28 = a3;
    M_5DCC30();
    if (a1 > 0)
    {
        M_5DC590(8);
        M_522D20(a1);
    }
}

MATCH_FUNC(0x522C70)
S522C70* S522C70::M_522C70(int a1, int a2, int a3)
{
    field_14 = -1;
    field_18 = -1;
    field_00 = 0;
    field_04 = 0;
    field_0c = 8;
    field_08 = 0;
    field_10 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = a2;
    field_28 = a3;
    M_5DCC30();
    if (a1 > 0)
    {
        M_5DC590(8);
        M_522D20(a1);
    }
    return this;
}

MATCH_FUNC(0x522EB0)
C_cluster_522EB0::C_cluster_522EB0(int w, int h)
    : S522C70((w + 0x1f) / 32 * h, h << 4, 0x10)
{
    field_50 = h;
    if (h < 0x10)
        field_50 = 0x10;
    field_54 = w;
    if (w < 0x10)
        field_54 = 0x10;
    ((TClipSpan*)this)->SetRect_522FF0(0, 0, field_54 - 1, field_50 - 1);
    field_3c = (void*)sub_5F8FF0(field_50, 4);
    field_40 = (void*)sub_5F8FF0(field_50, 4);
    field_44 = (void*)sub_5F8FF0(field_50, 4);
    field_48 = (void*)sub_5F8FF0(field_50, 4);
    field_4c = (void*)sub_5F8FF0(field_50, 4);
}

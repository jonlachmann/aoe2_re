// S5BE940 — scenario trigger effect (no vtable). +0x00 points at the
// trigger system's effect field table (S5BFCC0 +0x0C: 24 effect types x 23
// "field used" bytes, S5BEItem), +0x04 the effect type, then the int fields
// from +0x0C (+0x40 the target trigger index of types 8/9 activate /
// deactivate trigger, +0x44.. location, +0x4C..+0x58 area). Methods
// 0x5BE8D0..0x5BEC40; 0x5BE8D0 (type setter) is code-folded, and
// ui/C_cluster_49F630.cpp keeps a forwarding view of it.
#pragma once

#include "Function.hpp"

class S5BEItem {
public:
    char pad_00[4];
    unsigned char flag_4;
    char pad_05[0xa - 0x05];
    unsigned char flag_a;
    unsigned char flag_b;
    char pad_0c[0xe - 0xc];
    unsigned char flag_e;
    char pad_0f[0x10 - 0xf];
    unsigned char flag_10;
    unsigned char array_10[0x20];
};

class S5BE940 {
public:
    S5BEItem** array_0;
    int field_4;
    char pad_08[0x1c - 0x08];
    int field_1c;
    char pad_20[0x34 - 0x20];
    int field_34;
    int field_38;
    char gap_3c[4];
    int field_40;
    int field_44;
    int field_48;
    int field_4c;
    int field_50;
    int field_54;
    int field_58;
    char pad_5c[0x68 - 0x5c];
    int field_68;
    int field_6c;
    int field_70;

    void SetIndex_5BE8D0(int index);
    bool Set_5BE940(int a, int b);
    bool Read_5BEB10(int index, int* out);
    bool GetBoth_5BEB40(int* a, int* b);
    bool GetFlags_5BEBB0(int* a, int* b);
    bool GetFlag4_5BEC10(int* a, int* b);
    bool Set4_5BE970(int a, int b, int c, int d);
    bool Get4_5BEB70(int* a, int* b, int* c, int* d);
    bool Get2_5BEBE0(int* a, int* b);
    void Adjust_5BEC40(int limit);
};

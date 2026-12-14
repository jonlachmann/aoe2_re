// S7CE0 — type-0x46 base part (+0x000..+0x1B7) of the object-type record
// (the type-0x50 record built as T5961B0 by 0x59B8A0 is 0x214 bytes; see
// sim/C_vt62B0A8.hpp). Copy 0x474F00/0x597BB0, load 0x4750D0/0x597CE0
// (597BB0/597CE0 bodies now in sim/S7CE0.cpp).
#pragma once

struct S7CE0Cost {          // 6 bytes
    short type;
    short amount;
    short flag;
};
struct S7CE0Attr {          // 4 bytes
    short type;
    short value;
};
class S7CE0 {
public:
    void* vtbl;             // +0x00
    char type_4;            // +0x04
    char pad5[0x120 - 5];
    unsigned char f120;     // +0x120
    char pad121;
    short attr_count_122;   // +0x122
    S7CE0Attr* attrs_124;   // +0x124
    char pad128[0x15c - 0x128];
    short f15c;             // +0x15c
    char pad15e[0x16c - 0x15e];
    S7CE0Cost costs_16c[3]; // +0x16c
    short f17e;             // +0x17e
    short f180;             // +0x180
    char f182;              // +0x182
    char pad183;
    short f184;             // +0x184
    short pad186;
    float f188;             // +0x188
    int f18c;               // +0x18c
    char f190;              // +0x190
    char pad191[3];
    float f194;             // +0x194
    char f198;              // +0x198
    char pad199[3];
    float f19c;             // +0x19c
    float f1a0;             // +0x1a0
    float f1a4;             // +0x1a4
    int f1a8;               // +0x1a8
    int f1ac;               // +0x1ac
    char f1b0;              // +0x1b0
    char f1b1;              // +0x1b1
    short pad1b2;
    void* f1b4;             // +0x1b4

    int CopyBase_474F00(S7CE0* src);
    int Copy_597BB0(S7CE0* src);
    int LoadBase_4750D0(int fd, void** tbl2, void** tbl3);
    int Load_597CE0(int fd, void** tbl2, void** tbl3);
};

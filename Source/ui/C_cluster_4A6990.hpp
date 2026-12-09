// C_cluster_4A6990 - path object views (S4A69F0: +0x04 list, +0x10/+0x14; held at +0x108 by app/C_vt61CE24.cpp callers).
#pragma once

class S4A69F0 {
public:
    char pad_00[4];
    char* list_4;             // +0x04
    char pad_08[0x10 - 0x08];
    int field_10;             // +0x10
    int field_14;             // +0x14

    int M_4A69F0();
    int M_4A6A10();
};

class C_cluster_4A6990 {
public:
    char pad_0[0x4];
    char* list_4;   // +0x4
    char pad_8[0x14];
    int field_1c;   // +0x1C
    char pad_20[0xc];
    int field_2c;   // +0x2C
    int M_4A6B70();
    int M_4A6A90(int v);
};

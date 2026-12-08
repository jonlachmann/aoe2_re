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

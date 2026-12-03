// C_cluster_5942E0 — sim-region cluster anchored at 0x5942E0. It owns the
// linear table search 0x595420 over 0x7c-byte entries.
#pragma once

#include "Function.hpp"

class S595420 {
public:
    int field_0;                    // +0x00
    char pad_04[0x7c - 4];
};

class C_cluster_5942E0 {
public:
    char pad_00[0x10];
    unsigned char count_10;         // +0x10
    char pad_11[3];
    S595420* arr_14;                // +0x14

    S595420* Find_595420(int a1);
};

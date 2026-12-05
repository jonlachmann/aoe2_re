// C_cluster_5942E0 — sim-region cluster anchored at 0x5942E0. It owns the
// three linear table searches 0x595380/0x5953D0/0x595420 over different
// strides; the count bytes and base pointers sit at +0/+4, +8/+C and +10/+14.
#pragma once

#include "Function.hpp"

struct S595380Rec {            // 0x90-byte row (search 0x595380)
    int field_0;                    // +0x00
    char pad_04[0x90 - 4];
};

struct S5953D0Rec {            // 0x88-byte row (search 0x5953D0)
    int field_0;                    // +0x00
    char pad_04[0x88 - 4];
};

class S595420 {
public:
    int field_0;                    // +0x00
    char pad_04[0x7c - 4];
};

struct S595470Rec {            // 0x84-byte row (search 0x595470)
    int field_0;                    // +0x00
    char pad_04[0x84 - 4];
};

class C_cluster_5942E0 {
public:
    unsigned char count_0;          // +0x00
    char pad_01[3];
    S595380Rec* arr_4;              // +0x04
    unsigned char count_8;          // +0x08
    char pad_09[3];
    S5953D0Rec* arr_c;              // +0x0C
    unsigned char count_10;         // +0x10
    char pad_11[3];
    S595420* arr_14;                // +0x14
    unsigned char count_18;         // +0x18
    char pad_19[3];
    S595470Rec* arr_1c;             // +0x1C

    S595380Rec* Find_595380(int a1);
    S5953D0Rec* Find_5953D0(int a1);
    S595420* Find_595420(int a1);
    S595470Rec* Find_595470(int a1);
};

// C_cluster_522E90 — cluster anchored at 0x522E90 (sim region).
// This TU carries the single byte-verified three-field clear plus copy/increment
// (method 0x522E90).
#pragma once

#include "Function.hpp"

// Span node of a row list (0x10 bytes, from the 0x522D90 record pool).
struct T5230F0Span {
    T5230F0Span* next_0;          // +0x00
    T5230F0Span* prev_4;          // +0x04
    int x0_8;                     // +0x08 first column
    int x1_c;                     // +0x0C last column
};

class C_cluster_522E90 {
public:
    char pad_00[0x10];
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1C;                 // +0x1C
    int field_20;                 // +0x20
    char pad_24[0x38 - 0x24];
    int field_38;                 // +0x38
    T5230F0Span** field_3C;       // +0x3C per-row span list head
    T5230F0Span** field_40;       // +0x40 per-row span list tail
    int* field_44;                // +0x44 per-row min column
    int* field_48;                // +0x48 per-row max column
    int* field_4C;                // +0x4C per-row span count
    int field_50;                 // +0x50 row count
    int field_54;                 // +0x54
    int field_58;                 // +0x58 clip x min
    int field_5c;                 // +0x5C clip x max
    int field_60;                 // +0x60 clip y min
    int field_64;                 // +0x64 clip y max

    void M_522E90();
    void M_523060();
    int M_522E30(T5230F0Span* first, T5230F0Span* last);  // unresolved: free a chain to the pool
    void M_5230F0(int x0, int x1, int y);
    void M_5237A0(int x0, int x1, int y);
    void M_5239A0(C_cluster_522E90* a, C_cluster_522E90* b);
};

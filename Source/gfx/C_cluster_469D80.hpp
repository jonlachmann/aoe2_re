// C_cluster_469D80 — cluster anchored at 0x469D80 (gfx region).
// This TU carries the single byte-verified bounded dword-table search.
#pragma once

#include "Function.hpp"

class C_cluster_469D80 {
public:
    C_cluster_469D80* self_0;      // +0x00
    C_cluster_469D80* self_4;      // +0x04
    int field_8;                  // +0x08 (-1 after init)
    int count_C;                  // +0x0C
    int field_10;                 // +0x10
    int* arr_14;                  // +0x14
    int field_18;                 // +0x18
    int field_1C;                 // +0x1C
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int arr_28[50];               // +0x28
    int arr_F0[50];               // +0xF0

    ~C_cluster_469D80() { Clear_469CB0(); }
    float Radius() { return *(float*)&field_1C; }   // +0x1C as float

    C_cluster_469D80* Init_469C60();
    void Clear_469CB0();
    int Add_469CE0(int id);
    int Remove_469D80(int unused, int id);
    int M_469DE0(int v);
    int InRange_469E10(class C_vt61CE24* target, float range, float pad);
    void Update_469E90();
    void Save_469F30(int fd);
    void Load_469FE0(int fd);
    int Grow_46A100(int n);
    void M_46A190();
};

// C_cluster_4ACA10 — anchored at 0x4ACA10. The player/view methods at
// 0x4ACA10/4ACA30/4ACB40/4AEE80 now live in this TU as RGE_Player methods
// (the authoritative header is ui/C_vt622368.hpp); this header keeps only the
// separate 0x4AEF90..0x4AF060 pair-vector class.
#pragma once

#include "Function.hpp"

// 8-byte pair vector (0x4AEF90..0x4AF0D0): capacity, count, running total,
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
    void Free_4AF0A0();                                   // destructor body: free data_10
    void Get_4AF0B0(S4AF060Pair** data, int* count);
    int Take_4AF0D0();                                    // return and clear total_08
};

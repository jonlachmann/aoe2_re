// C_cluster_522D20 — appendable record container (sim, 0x522C70..0x522E90).
// Base class of the clip-span builder C_cluster_522EB0 (TClipSpan). Former
// views merged here: S522C70 (ctor 0x522C70), the base half of
// C_cluster_522CD0 (dtor 0x522CD0) and the reset 0x522E90.
// 0x522D20 stores an entry in the +0x00 pointer array and its size in the
// +0x04 count array, growing the +0x0C capacity through 0x5DC590 first.
// (S522E10 in sim/S522E10.hpp is still a separate view of +0x10/+0x20.)
#pragma once

#include "Function.hpp"

class C_cluster_522D20 {
public:
    int* field_0;                 // +0x00 record pointer array
    int* field_4;                 // +0x04 per-record size array
    int field_8;                  // +0x08 entry count
    int field_c;                  // +0x0C capacity
    int field_10;                 // +0x10 head node
    int field_14;                 // +0x14 current bucket, -1 when unset
    int field_18;                 // +0x18 bucket offset
    int field_1c;                 // +0x1C byte total
    int field_20;                 // +0x20 entry total
    int field_24;                 // +0x24 grow increment
    int field_28;                 // +0x28 record stride
    char pad_2c[0x34 - 0x2c];
    int field_34;                 // +0x34 appended counter
    int field_38;                 // +0x38 reset counter (0x522E90)
    // sizeof == 0x3C (derived C_cluster_522EB0 starts at +0x3C)

    C_cluster_522D20(int a1, int a2, int a3);           // 0x522C70
    C_cluster_522D20* M_522C70(int a1, int a2, int a3); // 0x522C70 same body, named
    ~C_cluster_522D20();                                // 0x522CD0
    void M_522CD0();                                    // 0x522CD0 same body, named
    void M_522D20(int a1);                              // 0x522D20
    void* M_522D90();                                   // 0x522D90
    void M_522E90();                                    // 0x522E90 reset
    void Hook_5DC590(int a1);                           // 0x5DC590 grow
    void M_5DCC30();                                    // 0x5DCC30
};

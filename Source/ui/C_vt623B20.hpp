// C_vt623B20 — vtable 0x623B20 (2 slots: 0x4C25F0 shared scalar dtor that thunks
// to the base dtor 0x4BF2A0, 0x4CAE60). Derives from the 0x4BF5F0..0x4BF840 node
// grid (C_cluster_4BF6B0); the vptr is the grid's field_00. The constructor copies
// a 0x5CF-dword block (0x173C bytes) from +0x38, so the whole +0x38..+0x1774
// region is opaque payload; a dword at +0x1774 follows it (class size 0x1778).
#pragma once

#include "Function.hpp"
#include "ui/C_cluster_4BF6B0.hpp"

// One 0x2C-byte entry of the +0x38 payload, passed by value to 0x4CB4A0.
struct S4CB4A0Rec {
    int data[11];                // +0x00 .. +0x28
};

class C_vt623B20 : public C_cluster_4BF6B0 {
public:
    char pad_38[0x1104];         // +0x38..+0x113C, 99 entries of S4CB4A0Rec
    int count_113c;              // +0x113C entry count
    char pad_1140[0x1774 - 0x1140];
    int field_1774;              // +0x1774 (after the copied payload)
    char pad_1778[4];            // +0x1778

    C_vt623B20* Init_4CAE20(int a1, int a2, void* src);
    char Build_4CAE60();
    void M_4CB2A0();
    void M_4CB4A0(S4CB4A0Rec rec);
    void M_4CAF60();
    unsigned char Check_4CB0E0(int x, int y, int a2, int a3, int terr, int a5,
        int radius, int terr2, int a8, int a9, int lo, int hi, int noObj);
};

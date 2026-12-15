// C_vt6236D0 — vtable-0x6236D0 raster object deriving from the grid
// C_cluster_4BF6B0 (width/height/tiles/pools/rows at +0x10..0x34). The
// constructor copies a 0x4C4-byte snapshot from +0x38 through +0x4FB: a
// start/range pair, then a 99-entry table of 3-int source triples, then the
// entry count at +0x4F8. The head node for 4BF700/4BF890 sits at +0x4FC.
#pragma once

#include "Function.hpp"
#include "C_cluster_4BF6B0.hpp"

// 0x4C02F0 ctor argument block: 0x131 dwords copied into the object.
struct T4C02F0Data {
    int d[0x131];
};

struct Src4C0380 {
    int a;                        // +0x00
    int b;                        // +0x04
    int c;                        // +0x08
};

class C_vt6236D0 : public C_cluster_4BF6B0 {
public:
    int f38;                      // +0x38 start
    int f3c;                      // +0x3C range end
    int f40;                      // +0x40 walk length min
    int f44;                      // +0x44 walk length max
    int f48;                      // +0x48 turn chance (percent)
    int f4c;                      // +0x4C source-merge argument
    int f50;                      // +0x50 walk clear radius
    Src4C0380 src_54[99];         // +0x54 .. +0x4F8 (99 0xC-byte triples)
    int count_4f8;                // +0x4F8 source-triple count
    GridNode4BF6B0 head_4fc;      // +0x4FC grid list head

    C_vt6236D0* Init_4C02F0(int a1, int a2, T4C02F0Data data);
    void M_4C0380();
    void M_4C09F0(int a1, int a2, int a3);
    void M_4C0630();
    char M_4C0910(int dir, int* px, int* py, int terr);
    char M_4C0330();
    C_vt6236D0* D_4C25F0(int flags);   // 0x4C25F0 scalar deleting dtor
};

// C_cluster_483790 — this-edge cluster (ui); a quadtree of "fully covered"
// cells over a w x h grid. Partial layout from sub_4837C0.
#pragma once

#include "Function.hpp"

struct C_cluster_483790_Cell {
    unsigned char a;     // +0x00
    unsigned char mask;  // +0x01 low nibble: covered quadrants
};

class C_cluster_483790 {
public:
    C_cluster_483790_Cell*** levels;  // +0x00 levels[level][x][y]
    char pad_04[0xE4 - 0x04];
    int width;                        // +0xE4
    int height;                       // +0xE8

    unsigned char Build_4837C0(unsigned char level, int x, int y);
};

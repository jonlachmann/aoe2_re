// C_cluster_46A700 — cluster anchored at 0x46A700 (gfx region). It owns the
// nested initializer 0x46A260, which embeds a C_cluster_469D80 at +4.
#pragma once

#include "Function.hpp"
#include "C_cluster_469D80.hpp"

class S46A260 {
public:
    int field_0;                  // +0x00
    C_cluster_469D80 sub_4;       // +0x04 (self_0/+4, self_4/+8)

    S46A260* Init_46A260();
};

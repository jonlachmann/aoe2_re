// C_cluster_456360 — cluster anchored at 0x456360 (gfx region).
// This TU carries the single byte-verified constant getter; a plain global
// entry point in the original, so it stays static.
#pragma once

#include "Function.hpp"

class C_cluster_40F0C0;   // the expert-system context (app/C_cluster_40F0C0.hpp)
class EJ_World552;   // TU-local view in sim/C_cluster_456360.cpp
class C_cluster_456360 {
public:
    static int Get_5532F0();
    C_cluster_456360* Init_55A110(EJ_World552* w, C_cluster_40F0C0* ctx);
    C_cluster_456360* Load_55A1D0(int fd, EJ_World552* w, C_cluster_40F0C0* ctx);
    void Free_55A440();
    int Save_55A460(int fd);
};

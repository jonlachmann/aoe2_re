// S4BEF50 — 0x2BC-byte timing/state object owned by game/S438120 (+0x100 /
// +0x104, new'd by 0x438120 with the ctor 0x4BEF50; 0x4382B0 runs 0x4BEFB0 on
// teardown). +0x2A4 is the timeGetTime baseline (0x4BF110 restamps it,
// 0x4BF020 returns the elapsed ms). Bodies: ui/C_cluster_4BEF50.cpp.
#pragma once
#include "ptrint.h"

class S4BEF50 {
public:
    char pad_00[0x100];           // 0x00..0x100
    int min_100;                // +0x100 sentinel
    int max_104;                // +0x104
    int last_frame_108;                // +0x108 last frame time (ms)
    int table_10c[0x65];          // +0x10C..+0x2A0
    int ring_pos_2a0;                // +0x2A0
    int baseline_2a4;                // +0x2A4
    int field_2a8;                // +0x2A8
    int field_2ac;                // +0x2AC
    PTRINT log_file_2b0;                // +0x2B0
    int field_2b4;                // +0x2B4
    int average_2b8;                // +0x2B8
    // sizeof == 0x2BC

    S4BEF50();                    // 0x4BEF50 as a ctor (gives `new` its EH frame)
    S4BEF50* Init_4BEF50();          // 0x4BEF50 body, named
    void Dtor_4BEFB0();           // 0x4BEFB0
    int Elapsed_4BF020();
    int Tick_4BF040();               // 0x4BF040 frame tick
    void Restamp_4BF110();
    PTRINT Stats_4BF130(int a1);
    int M_4BFD0(int a1);
    int Avg_4BEFD0(int n);        // 0x4BEFD0
};

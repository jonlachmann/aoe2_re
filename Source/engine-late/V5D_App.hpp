// V5D_App — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once

class V5D_App {
public:
    char pad_00[0x1d8];
    int f1d8;                     // +0x1d8
    int f1dc;                     // +0x1dc
    void Stat_41C800(int idx, unsigned v);
    void Stat_41C850();
    int Stat_41C8C0(int idx);
};

// V5D_Player — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once

class V5D_Player {
public:
    V5D_VT_PAD10(a) V5D_VT_PAD10(b) V5D_VT_PAD10(c) V5D_VT_PAD10(d)
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3();
    virtual void Pick_B0(int a1, int a2, int a3, int a4, int a5, int* a6, int* a7);  // +0xb0
    char pad_04[PAD(0x84, 152)];
    PTRINT f88;                      // +0x88
    char pad_8c[PAD(0x120 - 0x8c, 184)];
    int f120;                     // +0x120
    int f124;                     // +0x124
    char pad_128[PAD(0x24c - 0x128, 468)];
    int f24c;                     // +0x24c
};

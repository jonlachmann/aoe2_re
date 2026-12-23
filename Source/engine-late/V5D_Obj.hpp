// V5D_Obj — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "engine-late/V5D_Rect.hpp"

class V5D_Obj {
public:
    V5D_VT_PAD10(a) V5D_VT_PAD10(b) V5D_VT_PAD10(c) V5D_VT_PAD10(d) V5D_VT_PAD10(e)
    virtual void GetRect_C8(TRect* r);  // +0xc8
    char pad_04[PAD(0x34, 88)];
    int f38;                      // +0x38
    char pad_3c[PAD(0x30, 68)];
    PTRINT f6c;                      // +0x6c
    char pad_70[PAD(0x74, 128)];
    int fe4;                      // +0xe4
};

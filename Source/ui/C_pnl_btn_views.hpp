// C_pnl_btn_views — folded-name views of the button panel (TButtonPanel) that the
// 0x4AF2E0..0x4AF7D0 bodies are matched under: S4AF4B0 / S4AF3E0 / S4AF3A0
// (ui/C_cluster_4AF360.cpp), S4AF2E0 / S4AF7D0 (ui/C_pnl_btn.cpp).
// host/matched_pe_aliases.cpp forwards between these names natively.
#pragma once
#include "ptrint.h"

class S4AF4B0 {
public:
    char pad_00[0xf8];
    void SetNotifyIds_4AF4B0(short index, int a, int b);
};
struct VT4AF3E0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4AF3E0 {
public:
    char pad_00[0x1ec];
    int textX_1ec;                // +0x1ec
    int textY_1f0;                // +0x1f0
    void SetTextPos_4AF3E0(int a1, int a2);
};
class S4AF3A0 {
public:
    void SetTextPos_4AF3E0(int a1, int a2);
    void SetText_4AF510(int a1, PTRINT a2);
    void SetFont_4AF7D0(int a1, int a2, int a3);
    void Setup_4AF3A0(PTRINT a1, int a2, int a3, int a4, int a5, int a6);
};
class S4AF2E0 {
public:
    char pad_00[0x14c];
    int drawMode_14c;                  // +0x14C
    int field_150;                  // +0x150
    void Setup_4A0460(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7);
    void SetSound_4AF860(PTRINT a1);
    void SetNotifyIds_4AF4B0(short a1, int a2, int a3);
    int Setup_4AF2E0(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7,
                 PTRINT a8, int a9, int a10);
};
class S4AF7D0 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void SetRedraw_20(int v);
    char pad_04[0x1f4 - 0x04];
    int font_1f4;
    int f1;
    int textHeight_1fc;
    void SetFont_4AF7D0(int a, int b, int c);
};

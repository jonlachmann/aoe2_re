// T4A3DE0Button - the button panel as TEasy_Panel creates it (ctor 0x4AF0E0).
#pragma once
#include "ptrint.h"
#include "ui/C_pnl_btn.hpp"

class T4A3DE0Button {
public:
    PTRINT field_00;
#include "ui/tpanel_fields.inc"
    char pad_f8[sizeof(TButtonPanel) - sizeof(TPanel)];
    T4A3DE0Button();              // 0x4AF0E0
    int Setup_4AF2E0(TDrawArea* area, PTRINT parent, int x, int y, int w, int h,
                 int a7, PTRINT font, int a9, int id);
    void Sound_4B0EA0(int sound);
    void Setup_4AF3A0(PTRINT text, int c0, int c1, int c2, int a5, int a6);
    void SetText_4AF510_4AF510(int a1, PTRINT text2);
    void SetBevel_4AF930(int n, int c0, int c1, int c2, int c3, int c4, int c5);
    void SetTextColors_4AF800(int index, int a, int b);
    void SetHiTextColors_4AF830(int index, int a, int b);
    void SetMultiState_4AF490(int a1);        // used by 0x4A4010
    void SetInt_5AED50(int a1);        // used by 0x4A4010/0x4A4270
    void SetShape_4AF4D0(int index, PTRINT shape, int frame); // used by 0x4A4010/0x4A4270
};

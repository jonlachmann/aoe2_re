// Tc4BD7A0 — list panel as 0x4BD7A0 sees it: store +0x1A4 then call its own
// slot +0x20 with 1 (body ui/C_pnl_lst.cpp); also called through the +0x188
// field of the 0x45B520 owner (gfx/free_gfx.cpp).
#pragma once
#include "ptrint.h"

class Tc4BD7A0 {
public:
    virtual void Delete_00();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void SetPosSize_0C();
    virtual void Vt_4();
    virtual void SetActive_14();
    virtual void SetPositioning_18();
    virtual void Vt_7();
    virtual void SetRedraw_20(int v);
    char pad_04[PAD(0x1a4 - 4, 524)];
    int field_1a4;
    void Other_4BD7A0(int v);
};

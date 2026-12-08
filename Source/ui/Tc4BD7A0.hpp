// Tc4BD7A0 — list panel as 0x4BD7A0 sees it: store +0x1A4 then call its own
// slot +0x20 with 1 (body ui/C_pnl_lst.cpp); also called through the +0x188
// field of the 0x45B520 owner (gfx/free_gfx.cpp).
#pragma once

class Tc4BD7A0 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vat_20(int v);
    char pad_04[0x1a4 - 4];
    int field_1a4;
    void Other_4BD7A0(int v);
};

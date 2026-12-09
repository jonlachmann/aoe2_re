// C_vt622F54 — panel_ez screen, vtable 0x622F54 (was view S4B9BB0; 0x4B9BB0 palette redraw; +0x20 draw area, +0x78 active, +0x210 HPALETTE).
#pragma once

class T4B9BB0Area;   // ui/C_vt622F54.cpp

class C_vt622F54 {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();         // +0x54 redraw
    char pad_04[0x20 - 4];
    T4B9BB0Area* field_20;        // +0x20 draw area
    char pad_24[0x78 - 0x24];
    int field_78;                 // +0x78 active
    char pad_7c[0x210 - 0x7c];
    void* field_210;              // +0x210 palette (HPALETTE)
    void Other_4A5C10(int a1);
    void M_4B9BB0(int a1);
    C_vt622F54* D_4B9B10(int flags);   // 0x4B9B10 scalar deleting dtor (slot 0)
    C_vt622F54* Init_4B9B30(int a1);
    void M_4B9B50();
    int M_4B9B60(int a1, int a2, int a3, int a4);
    int M_4B9BA0();
};

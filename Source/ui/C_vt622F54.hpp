// TScreenPanel — panel_ez screen, vtable 0x622F54 (was view S4B9BB0; 0x4B9BB0 palette redraw; +0x20 draw area, +0x78 active, +0x210 HPALETTE).
#pragma once

class T4B9BB0Area;   // ui/C_vt622F54.cpp

// vtable 0x622F54 (was C_vt622F54)
class TScreenPanel {
public:
    virtual void Delete_00(); virtual void Vt_01(); virtual void SetRect_08(); virtual void SetPosSize_0C();
    virtual void Vt_04(); virtual void SetActive_14(); virtual void SetPositioning_18(); virtual void Vt_07();
    virtual void SetRedraw_20(); virtual void Vt_09(); virtual void PreDraw_28(); virtual void PostDraw_2C();
    virtual void Draw_30(); virtual void DrawBackground_34(); virtual void DrawOffset_38(); virtual void DrawBackground_3C();
    virtual void Vt_16(); virtual void Present_44(); virtual void Input_48(); virtual void Vt_19();
    virtual void Resize_50();
    virtual void Redraw_54();         // +0x54 redraw
    char pad_04[0x20 - 4];
    T4B9BB0Area* render_area_20;        // +0x20 draw area
    char pad_24[0x78 - 0x24];
    int active_78;                 // +0x78 active
    char pad_7c[0x210 - 0x7c];
    void* palette_210;              // +0x210 palette (HPALETTE)
    char pad_214[0x7e4 - 0x214];   // +0x214..+0x7E4: sizeof 0x7E4 (new(0x7E4) before the ctor 0x4B9B30 in 0x41EA60); +0x45C..+0x484 are TEasy_Panel base fields
    void Other_4A5C10(int a1);
    void SetActive_4B9BB0(int a1);
    TScreenPanel* D_4B9B10(int flags);   // 0x4B9B10 scalar deleting dtor (slot 0)
    TScreenPanel* Init_4B9B30(int a1);
    void Dtor_4B9B50();
    int Setup_4B9B60(int a1, int a2, int a3, int a4);
    int M_4B9BA0();
    void Draw_4B9B90();           // slot +0x30: the TEasy_Panel draw
};

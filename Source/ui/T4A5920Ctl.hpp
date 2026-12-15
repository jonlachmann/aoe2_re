// T4A5920Ctl - the 0x244-byte picture/value control built by
// C_vt622060::M_4A5920 / M_4A5A60 (ui/C_TRIBE_Screen_Options.cpp; ctor
// 0x4B7F20, setup 0x4B8040; the C_pnl_pic layout). The 0x4B8160..0x4B84A0
// bodies are matched on this class in ui/C_pnl_pic.cpp.
#pragma once

class T4A5920Shape;           // ui/C_pnl_pic.cpp (0x51EB40 frame size)
class T51E7F0Entry;           // ui/T51E7F0Entry.hpp

class T4A5920Ctl {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void SetPos_0C(int x, int y, int w, int h);   // +0x0C
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual int Redraw_20(int v);                          // +0x20
    T4A5920Ctl();                 // 0x4B7F20
    int Setup_4B8040(void* a1, int a2, int x, int y, int w, int h, int a7,
                     int a8, int a9, int a10);
    char pad_04[0x0c - 0x04];
    int field_0c;                 // +0x0C x
    int field_10;                 // +0x10 y
    char pad_14[0xdc - 0x14];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x1fc - 0xe0];
    int field_1fc;                // +0x1FC resource id
    int field_200;                // +0x200
    int field_204;                // +0x204
    int field_208;                // +0x208
    int field_20c;                // +0x20C shape valid
    void* field_210;              // +0x210
    T4A5920Shape* field_214;      // +0x214 shape
    int field_218;                // +0x218 current frame
    int field_21c;                // +0x21C animate gate
    int field_220;                // +0x220 first frame
    int field_224;                // +0x224 last frame
    int field_228;                // +0x228 frame interval
    int field_22c;                // +0x22C last tick
    char pad_230[0x23c - 0x230];
    unsigned char field_23c;      // +0x23C
    unsigned char field_23d;      // +0x23D
    char pad_23e[0x244 - 0x23e];
    void M_4B83D0();              // release (C_pnl_pic)
    void M_4B8160(int a1, int a2);
    void M_4B81A0(int a1, int a2);
    void M_4B8440(int a1);
    void M_4B84A0(int a1, int a2, int a3);
    void M_4B84F0(T51E7F0Entry* pic);
};

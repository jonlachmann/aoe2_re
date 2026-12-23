// T4A5920Ctl - the 0x244-byte picture/value control built by
// TEasy_Panel::M_4A5920 / M_4A5A60 (ui/C_TRIBE_Screen_Options.cpp; ctor
// 0x4B7F20, setup 0x4B8040; the TPicturePanel layout). The 0x4B8160..0x4B84A0
// bodies are matched on this class in ui/C_pnl_pic.cpp.
#pragma once
#include "ptrint.h"

class T4A5920Shape;           // ui/C_pnl_pic.cpp (0x51EB40 frame size)
class TShape;           // ui/T51E7F0Entry.hpp

class T4A5920Ctl {
public:
    virtual void Delete_00();
    virtual void Vt_01();
    virtual void SetRect_08();
    virtual void SetPosSize_0C(int x, int y, int w, int h);   // +0x0C
    virtual void Vt_04();
    virtual void SetActive_14();
    virtual void SetPositioning_18();
    virtual void Vt_07();
    virtual int SetRedraw_20(int v);                          // +0x20
    T4A5920Ctl();                 // 0x4B7F20
    int Setup_4B8040(void* a1, PTRINT a2, int x, int y, int w, int h, PTRINT a7,
                     int a8, int a9, int a10);
    char pad_04[0x0c - 0x04];
    int x_0c;                 // +0x0C x
    int y_10;                 // +0x10 y
    char pad_14[0xdc - 0x14];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x1fc - 0xe0];
    int resId_1fc;                // +0x1FC resource id
    int field_200;                // +0x200
    int field_204;                // +0x204
    int ownsPicture_208;                // +0x208
    int shape_valid_20c;                // +0x20C shape valid
    void* picture_210;              // +0x210
    T4A5920Shape* shape_214;      // +0x214 shape
    int frame_218;                // +0x218 current frame
    int animate_21c;                // +0x21C animate gate
    int first_frame_220;                // +0x220 first frame
    int frameCount_224;                // +0x224 last frame
    int frameDelay_228;                // +0x228 frame interval
    int lastTick_22c;                // +0x22C last tick
    char pad_230[0x23c - 0x230];
    unsigned char field_23c;      // +0x23C
    unsigned char field_23d;      // +0x23D
    char pad_23e[0x244 - 0x23e];
    void FreePicture_4B83D0();              // release (TPicturePanel)
    void M_4B8160(PTRINT a1, int a2);
    void M_4B81A0(int a1, int a2);
    void SetFrame_4B8440(int a1);
    void M_4B84A0(int a1, int a2, int a3);
    void M_4B84F0(TShape* pic);
};

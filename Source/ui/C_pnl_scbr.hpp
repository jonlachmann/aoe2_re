// TScrollBarPanel — pnl_scbr, vtable 0x622E60 (61 slots: no slots of its own).
// The ctor 0x4B8730 calls the panel-base ctor 0x4A0270: derives from
// TPanel. 0x4B8CC0 overrides slot 19 (+0x4C).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

class TShape;

// vtable 0x622E60 (was C_pnl_scbr)
class TScrollBarPanel : public TPanel {
public:
    PTRINT target_f8;      // +0xF8
    int range_fc;      // +0xFC
    int lineStep_100;     // +0x100
    int pageStep_104;     // +0x104
    int position_108;     // +0x108
    TShape* shape_10c;  // +0x10C arrow/thumb shape
    int bgFrame_110;     // +0x110 background frame (-1 = none)
    int field_114;     // +0x114
    int field_118;     // +0x118
    int field_11c;     // +0x11C
    int field_120;     // +0x120
    int thumbSize_124; // +0x124
    int thumbY_128;     // +0x128
    int thumbMinY_12c;     // +0x12C
    int thumbMaxY_130;     // +0x130
    int grabY_134;     // +0x134
    int thumbX_138;     // +0x138
    int thumbMinX_13c;     // +0x13C
    int thumbMaxX_140;     // +0x140
    int grabX_144;     // +0x144
    unsigned char pressedPart_148;      // +0x148 switch state
    char pad_149[0x14c - 0x149];
    int autoRepeat_14c;               // +0x14C active flag
    int lastX_150;               // +0x150
    int lastY_154;               // +0x154
    unsigned char tickMode_158;      // +0x158 mode byte
    char pad_159[0x15c - 0x159];
    int lastTick_15c;               // +0x15C last tick
    int firstDelay_160;               // +0x160 first interval
    int repeatDelay_164;               // +0x164 second interval
    int upRect_168[4];   // l, t, r, b         // +0x168 rectangle block
    int downRect_178[4];   // l, t, r, b         // +0x178 rectangle block
    int thumbRect_188[4];   // l, t, r, b         // +0x188 rectangle block
    int pageUpRect_198[4];   // l, t, r, b         // +0x198 rectangle block
    int pageDownRect_1a8[4];   // l, t, r, b         // +0x1A8 rectangle block
    int orientation_1b8;               // +0x1B8 orientation mode
    int bevelStyle_1bc;               // +0x1BC
    unsigned char bevelColor0_1c0, bevelColor1_1c1, bevelColor2_1c2, bevelColor3_1c3, bevelColor4_1c4, bevelColor5_1c5;  // +0x1C0..+0x1C5

    TScrollBarPanel* Init_4B8730();
    int Setup_4B88B0(PTRINT area, PTRINT parent, int x, int y, int w, int h, PTRINT a7,
                     PTRINT a8, PTRINT a9, PTRINT a10, int btn_w, int btn_h, PTRINT target,
                     int range, int orientation);
    void Layout_4B8910(int x, int y, int w, int h);   // rectangles of all the parts
    void UpdateGeometry_4B8A80();             // the thumb and page rectangles
    void SetRange_4B8C10(int range, int pos);
    void SetFrames_4B8C30(PTRINT shape, int b, int c, int d, int e);
    void SetBevel_4B8C70(int style, unsigned char b, unsigned char c, unsigned char d,
                         unsigned char e, unsigned char f, unsigned char g);
    void Scroll_4B93B0(int a1, int a2);       // unresolved callee at 0x4B93B0
    int Tick_4B8CC0();                      // slot 19 override
    void Draw_4B9470();                     // draw
    void BevelRect_4B9780(int a, int b, int* rect);  // unresolved callee (bevel)
    void DrawFrame_4B99C0();                     // background frame
    void DrawArrow_4B9A20(int id, int pressed, int* rect);  // arrow/thumb frame
    int MouseDown_4B8E20(int x, int y, int ctrl, int shift);
    int MouseMove_4B8FA0(int x, int y, int ctrl, int shift);
    int MouseUp_4B9360(int x, int y, int ctrl, int shift);
    void SetPos_4B8B20(int pos);              // 0x4B8B20 set position, place the thumb
    void DrawAll_4B9600();
    void Bevel_4B97B0(int a, int pressed, int x0, int y0, int x1, int y1);
    TScrollBarPanel* D_4B8880(int flags);   // 0x4B8880 scalar deleting dtor
};

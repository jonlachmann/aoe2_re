// TPicturePanel — pnl_pic, vtable 0x622D6C (61 slots: no slots of its own).
// The ctor 0x4B7F20 calls the panel-base ctor 0x4A0270: derives from
// TPanel (slots and fields to +0xF8); fields from +0xF8 are pnl_pic's.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/T51E7F0Entry.hpp"

// vtable 0x622D6C (was C_pnl_pic)
class TPicturePanel : public TPanel {
public:
    PTRINT fileName_f8;                  // +0xF8
    int field_fc;                  // +0xFC
    int field_100;                 // +0x100
    int field_104;                 // +0x104
    char pad_108[0x120 - 0x108];   // +0x108..+0x120
    int field_120;                 // +0x120
    int field_124;                 // +0x124
    int field_128;                 // +0x128
    char pad_12c[0x138 - 0x12c];   // +0x12C..+0x138
    int field_138;                 // +0x138
    char pad_13c[0x170 - 0x13c];   // +0x13C..+0x170
    int field_170;                 // +0x170
    int field_174;                 // +0x174
    int field_178;                 // +0x178
    int field_17c;                 // +0x17C
    char pad_180[0x188 - 0x180];   // +0x180..+0x188
    int field_188;                 // +0x188
    int field_18c;                 // +0x18C
    int field_190;                 // +0x190
    int field_194;                 // +0x194
    int field_198;                 // +0x198
    int field_19c;                 // +0x19C
    int field_1a0;                 // +0x1A0
    int field_1a4;                 // +0x1A4 (indexed pointer table base)
    int field_1a8;                 // +0x1A8
    int field_1ac;                 // +0x1AC
    int field_1b0;                 // +0x1B0
    int field_1b4;                 // +0x1B4
    int mode_1b8;                 // +0x1B8 mode
    char pad_1bc[0x1c8 - 0x1bc];   // +0x1BC..+0x1C8
    int field_1c8;                 // +0x1C8 (indexed pointer table base)
    int field_1cc;                 // +0x1CC
    char pad_1d0[0x1fc - 0x1d0];   // +0x1D0..+0x1FC
    int resId_1fc;                 // +0x1FC
    int field_200;                 // +0x200
    int field_204;                 // +0x204
    int ownsPicture_208;                 // +0x208 teardown gate
    int field_20c;                 // +0x20C
    class C_cluster_4A9AE0* picture_210;   // +0x210 owned bitmap (ui/C_cluster_4A9AE0.hpp)
    TShape* shape_214;       // +0x214 owned shape
    int frame_218;                // +0x218
    int animate_21c;                // +0x21C
    int field_220;                // +0x220
    int frameCount_224;                // +0x224
    int frameDelay_228;                // +0x228
    int lastTick_22c;                // +0x22C
    int field_230;                // +0x230
    int field_234;                // +0x234
    PTRINT shape_238;                // +0x238
    unsigned char field_23c;      // +0x23C
    unsigned char field_23d;      // +0x23D
    char pad_23e[0x240 - 0x23e];  // +0x23E..+0x240
    PTRINT field_240;                // +0x240

    TPicturePanel* Init_4B7F20();
    void Tick_4B8510();
    int Setup14_4B9D80(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, PTRINT a7,
                 PTRINT a8, int a9, int a10, int a11, int a12, int a13,
                 int a14);
    int Setup_4B88B0(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, PTRINT a7,
                 PTRINT a8, PTRINT a9, PTRINT a10, int a11, int a12, PTRINT a13,
                 int a14, int a15);
    void UpdateGeometry_4B8A80();
    int LoadPicture_4B81C0();
    void FreePicture_4B83D0();
    void Draw_4B8580();          // 0x4B8580 pnl_pic::draw (slot +0x30)
    int SetText_4AF510_4AF510(__int16 a2, char* Source);
    int SetTextId_4AF720_4AF720(__int16 a1, int stringId);
    TPicturePanel* D_4B7FD0(int flags);   // 0x4B7FD0 scalar deleting dtor
    void SetFrame_4B8440(int frame);    // 0x4B8440 show frame (resize to it)
    void M_4B84F0(PTRINT v);        // 0x4B84F0 set the +0x238 background shape, redraw
};

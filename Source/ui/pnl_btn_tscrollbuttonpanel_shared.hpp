// pnl_btn_tscrollbuttonpanel_shared.hpp: TU-local records the files ui/pnl_btn.cpp, ui/tscrollbuttonpanel.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// C_pnl_btn_4AF0E0 — the pnl_btn constructor at 0x4AF0E0. Derives from the
// 0x621F6C base object (base ctor 0x4A0270), extends the layout from +0xF8 to
// +0x2D4, installs the pnl_btn vtable 0x6224E4 at +0 and sets +0xF2 = 3. The
// class carries the ctor address in its name so the ctor symbol is comparable.
class C_pnl_btn_4AF0E0 : public C_vt621F6C_4A0270 {
public:
    int notifyId1_f8[9];              // +0xF8
    int notifyId2_11c[9];             // +0x11C
    int overrideId1_140;                // +0x140
    int overrideId2_144;                // +0x144
    int buttonType_148;                // +0x148 state
    int drawMode_14c;                // +0x14C display mode
    int field_150;                // +0x150
    int sound_154;                // +0x154
    void* shapes_158[9];           // +0x158 per-state shapes
    short shapeFrames_17c[9];           // +0x17C per-state shape frame
    short pad_18e;
    int centerShape_190;                // +0x190
    int shapeX_194;                // +0x194
    int shapeY_198;                // +0x198
    int field_19c;                // +0x19C
    int invertBevel_1a0;                // +0x1A0
    char* text1_1a4[9];           // +0x1A4 per-state text line 1
    char* text2_1c8[9];           // +0x1C8 per-state text line 2
    int textX_1ec;                // +0x1EC
    int textY_1f0;                // +0x1F0
    int font_1f4;                // +0x1F4
    int field_1f8;                // +0x1F8
    int textHeight_1fc;                // +0x1FC
    short stateCount_200;              // +0x200
    short curState_202;              // +0x202
    int isDown_204;                // +0x204
    int radioGroup_208;                // +0x208
    short radioCount_20c;              // +0x20C
    short pad_20e;
    int pressTime_210;                // +0x210
    int textColor_214[9];             // +0x214 text colour
    int shadowColor_238[9];             // +0x238 shadow colour
    int hiTextColor_25c[9];             // +0x25C highlight text colour
    int hiShadowColor_280[9];             // +0x280 highlight shadow colour
    int field_2a4;                // +0x2A4
    int hotkey_2a8;                // +0x2A8
    int hotkeyShift_2ac;                // +0x2AC
    int hotkeyCtrl_2b0;                // +0x2B0
    int hotkeyAlt_2b4;                // +0x2B4
    int bevelStyle_2b8;                // +0x2B8 bevel style
    unsigned char bevelColors_2bc[6];   // +0x2BC bevel colours
    short pad_2c2;
    int pressKey_2c4;                // +0x2C4
    int disabled_2c8;                // +0x2C8
    int soundId_2cc;                // +0x2CC
    unsigned char rightEnable_2d0;      // +0x2D0

    C_pnl_btn_4AF0E0();
};

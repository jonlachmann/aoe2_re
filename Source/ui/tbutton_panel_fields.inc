// TButtonPanel's own fields, +0xF8..+0x2D3, for the class, its constructor and the screens that create
// one. The includer declares TShape and TButtonPanel first.
    int notifyId1_f8[9];              // +0xF8 per-state notify id 1
    int notifyId2_11c[9];             // +0x11C per-state notify id 2
    int overrideId1_140;                // +0x140 override notify id 1
    int overrideId2_144;                // +0x144 override notify id 2
    int buttonType_148;                // +0x148 state
    int drawMode_14c;                // +0x14C display mode
    int field_150;                // +0x150
    PTRINT sound_154;                // +0x154 click sound (C_cluster_520720)
    TShape* shapes_158[9];   // +0x158 per-state shapes
    short shapeFrames_17c[9];           // +0x17C per-state shape frame
    char pad_18e[0x190 - 0x18e];
    int centerShape_190;                // +0x190 centre the shape
    int shapeX_194;                // +0x194 shape x offset
    int shapeY_198;                // +0x198 shape y offset
    int field_19c;   // +0x19C (rename.py move-method)
    int invertBevel_1a0;                // +0x1A0
    char* text1_1a4[9];           // +0x1A4 per-state text line 1
    char* text2_1c8[9];           // +0x1C8 per-state text line 2
    int textX_1ec;                // +0x1EC text centre x (-1 = width/2)
    int textY_1f0;                // +0x1F0 text centre y (-1 = height/2)
    int font_1f4;                // +0x1F4 font
    int field_1f8;                // +0x1F8 set with the font (0x4AF7D0)
    int textHeight_1fc;                // +0x1FC text height
    short stateCount_200;              // +0x200 state count
    short curState_202;              // +0x202
    int isDown_204;                // +0x204
    TButtonPanel** radioGroup_208;        // +0x208 radio group (0x4AF400), released by 0x4AF270
    short radioCount_20c;  // +0x20C aka field_20c, radioCount_20c
    short pad_20e;  // +0x20E aka pad_20e
    int pressTime_210;                // +0x210 press time
    int textColor_214[9];             // +0x214 text colour
    int shadowColor_238[9];             // +0x238 shadow colour
    int hiTextColor_25c[9];             // +0x25C highlight text colour
    int hiShadowColor_280[9];             // +0x280 highlight shadow colour
    int field_2a4;                // +0x2A4
    int hotkey_2a8;                // +0x2A8
    int hotkeyShift_2ac;                // +0x2AC hotkey modifier (shift)
    int hotkeyCtrl_2b0;                // +0x2B0 hotkey modifier (ctrl)
    int hotkeyAlt_2b4;                // +0x2B4 hotkey modifier (alt)
    int bevelStyle_2b8;                // +0x2B8 bevel style 1..4
    unsigned char bevelColors_2bc[6];   // +0x2BC bevel colours
    char pad_2c2[0x2c4 - 0x2c2];
    int pressKey_2c4;                // +0x2C4 active message object
    int disabled_2c8;                // +0x2C8
    int soundId_2cc;                // +0x2CC sound id (-1 = none)
    unsigned char rightEnable_2d0;      // +0x2D0 keyboard-press enable

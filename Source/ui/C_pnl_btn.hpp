// TButtonPanel — pnl_btn, 63-slot vtable 0x6224E4 (0x622838 for the 0x4B2C00
// subclass), 0x2D4 bytes. The ctor 0x4AF0E0 calls the panel-base ctor
// 0x4A0270: derives from TPanel (slots 0..60, fields to +0xF8); slots 61/62
// and the fields from +0xF8 are pnl_btn's own. Overrides of base slots are
// plain address-named members (slot 3: 0x4AF9D0, slot 12: 0x4AFAC0).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/T51E7F0Entry.hpp"

// vtable 0x622838 (was C_pnl_btn)
class TButtonPanel : public TPanel {
public:
    virtual void SetState_F4(short v);        // +0xF4 (slot 61)
    virtual int HitTest_F8(int x, int y);     // +0xF8 (slot 62)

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

    void SetPosition_4AF9D0(int a, int b, int c, int d); // slot 3 override
    void SetFont_4AF7D0(int a1, int a2, int a3);
    int SetTextId_4AF720(short state, int stringId);   // 0x4AF720 (body named TPicturePanel::SetTextId_4AF720)
    int Setup_4AF2E0(PTRINT area, PTRINT parent, int x, int y, int w, int h, int drawMode, PTRINT sound, int a9, int id);
    void Setup_4AF3A0(char* text, int font, int a3, int textHeight, int textX, int textY);
    void SetTextPos_4AF3E0(int x, int y);
    void SetPicture_4AF360(TShape* shape, int frame, int x, int y, int a5, int centre);   // state 0's shape and its place
    void Sound_4B0EA0(int id);                // sound id (-1 = none)
    void SetMultiState_4AF490(short n);       // entry count
    void SetNotifyIds_4AF4B0(short index, int a2, int a3);
    int SetText_4AF510(short index, char* text);
    void SetTextColors_4AF800(int index, int color, int shadow);   // text colours of state index
    void SetHiTextColors_4AF830(int index, int color, int shadow);   // highlight colours of state index
    void draw_4AFAC0();           // slot 12 override (pnl_btn::draw)
    void DrawSelf_4AFAA0();
    void SetText2_4AF620(short index, char* a2, char* a3);
    void SetTextIds_4AF760(int a1, int a2, int a3);
    void Fire_4B0C30(int a1);     // 0x4B0C30 notify parent / post WM_COMMAND
    void SelectRadio_4AF870();
    int MouseDown_4B0390(int a1, int a2, int a3, int a4, int a5);
    int LeftDown_4B0430(int a1, int a2, int a3, int a4);
    int LeftUp_4B0590(int a1, int a2, int a3, int a4);
    void Cancel_4B0E30();
    int LeftDblClick_4B03F0(int a1, int a2, int a3, int a4);
    int LeftMove_4B04D0(int x, int y, int a3, int a4);
    int RightDown_4B0620(int a1, int a2, int a3, int a4);
    int RightMove_4B06D0(int x, int y, int a3, int a4);
    int RightUp_4B0790(int a1, int a2, int a3, int a4);
    int HotKey_4B0820(int a1, int a2, int a3, int a4, int a5);
    int Key_4B0970(unsigned key, int a2, int alt, int ctrl, int shift);
    void RightFire_4B0D30(int a1);
    int LoadSound_4B0F00();
    void ForceCancel_4B0E70();

    void SetBevelStyle_4AF350(int v);    // bevel style (+0x2B8)
    void SetSound_4AF860(PTRINT v);    // +0x154
    void SetState_4AF8D0(short v);
    void Destroy_4AF270();              // 0x4AF270 release per-state text lines and +0x208
    int SelectById_4AF8F0(int v);
    int GetState_4AF9F0();
    void GetColors_4AFA60(short index, int* color, int* shadow);
    int GetText_4AFA20(short index, char** line1, char** line2);
    void SetDisabled_4AF980(int disabled);
    void SetRadioGroup_4AF400(TButtonPanel** group, short n);  // 0x4AF400 radio group
    void SetInt_5AED50(int v);         // 0x5AED50 (ret 4)
    void SetShape_4AF4D0(short index, TShape* shape, short frame);   // 0x4AF4D0 state shape
    void ReleaseSound_4B0EE0();
    int RightDblClick_5C6880(PTRINT a, int b, int c, PTRINT d);
    int HandleInput_4B0AE0(PTRINT a1, int a2, int a3, int a4);
    int HitTest_4B0BA0(int x, int y);   // 0x4B0BA0 hit test (body named TInputPanel::HitTest_4B0BA0)
    TButtonPanel* D_4AF250(int flags);   // 0x4AF250 scalar deleting dtor
    TButtonPanel* D_4B2C20(int flags);   // 0x4B2C20 scalar deleting dtor
    void SetBevel_4AF930(int a, unsigned char b, unsigned char c, unsigned char d, unsigned char e, unsigned char f, unsigned char g);
    int GetNotifyId1_4AFA00();
    int GetNotifyId2_4AFA10();
    int SetTextId_4AF720_4AF720(__int16 index, int stringId);
    int SetText_4AF510_4AF510(__int16 index, char* text);
};

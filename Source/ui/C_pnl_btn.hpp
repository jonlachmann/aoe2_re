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

#include "ui/tbutton_panel_fields.inc"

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

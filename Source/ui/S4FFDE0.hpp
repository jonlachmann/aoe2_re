// S4FFDE0 / S4FFE00 — the TRIBE_Screen_MP_Wait screen's forwarders 0x4FFDE0 / 0x4FFE00
// through the +0x7E4 text object (slots +0xFC / +0xF8), called by the game
// object (sim/C_vt62C1E0.cpp) with string ids. Bodies: ui/C_vt625A6C.cpp.
#pragma once
#include "ptrint.h"

class T4FFDE0 {
public:
    virtual void Delete_00();
    virtual void Setup_04();
    virtual void Vt_2();
    virtual void SetPosSize_0C();
    virtual void SetColor_10();
    virtual void SetActive_14();
    virtual void SetPositioning_18();
    virtual void SetFixedPos_1C();
    virtual void SetRedraw_20();
    virtual void RedrawOverlaps_24();
    virtual void BeginDraw_28();
    virtual void EndDraw_2C();
    virtual void Draw_30();
    virtual void DrawBackground_34();
    virtual void DrawOffset_38();
    virtual void DrawBackground_3C();
    virtual void DrawOffsetAlt_40();
    virtual void Present_44();
    virtual void Vt_18();
    virtual void Idle_4C();
    virtual void Resize_50();
    virtual void Paint_54();
    virtual void Key_58();
    virtual void Char_5C();
    virtual void Command_60();
    virtual void User_64();
    virtual void Timer_68();
    virtual void Scroll_6C();
    virtual void MouseDown_70();
    virtual void MouseMove_74();
    virtual void MouseUp_78();
    virtual void DblClick_7C();
    virtual void Wheel_80();
    virtual void OwnWheel_84();
    virtual void ExtraButton_88();
    virtual void OwnExtraButton_8C();
    virtual void Move_90();
    virtual void LeftDown_94();
    virtual void LeftHold_98();
    virtual void LeftDrag_9C();
    virtual void LeftUp_A0();
    virtual void LeftDblClick_A4();
    virtual void RightDown_A8();
    virtual void RightHold_AC();
    virtual void RightDrag_B0();
    virtual void RightUp_B4();
    virtual void RightDblClick_B8();
    virtual void OwnKey_BC();
    virtual void OwnChar_C0();
    virtual void Notify_C4();
    virtual void GetRect_C8();
    virtual void Contains_CC();
    virtual void SetFocus_D0();
    virtual void SetTabLinks_D4();
    virtual void Vt_54();
    virtual void HelpAt_DC();
    virtual void Vt_56();
    virtual void AllOk_E4();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void QueryPoint_F0();
    virtual void Vt_61();
    virtual void Vt_62();
    virtual void SetTextLines_FC(PTRINT a, PTRINT b);
};
class S4FFDE0 {
public:
    char pad_00[PAD(0x7e4, 2424)];
    T4FFDE0* text_7e4;
    void SetText_4FFDE0(PTRINT v);
};

class T4FFE00 {
public:
    virtual void Delete_00();
    virtual void Setup_04();
    virtual void Vt_2();
    virtual void SetPosSize_0C();
    virtual void SetColor_10();
    virtual void SetActive_14();
    virtual void SetPositioning_18();
    virtual void SetFixedPos_1C();
    virtual void SetRedraw_20();
    virtual void RedrawOverlaps_24();
    virtual void BeginDraw_28();
    virtual void EndDraw_2C();
    virtual void Draw_30();
    virtual void DrawBackground_34();
    virtual void DrawOffset_38();
    virtual void DrawBackground_3C();
    virtual void DrawOffsetAlt_40();
    virtual void Present_44();
    virtual void Vt_18();
    virtual void Idle_4C();
    virtual void Resize_50();
    virtual void Paint_54();
    virtual void Key_58();
    virtual void Char_5C();
    virtual void Command_60();
    virtual void User_64();
    virtual void Timer_68();
    virtual void Scroll_6C();
    virtual void MouseDown_70();
    virtual void MouseMove_74();
    virtual void MouseUp_78();
    virtual void DblClick_7C();
    virtual void Wheel_80();
    virtual void OwnWheel_84();
    virtual void ExtraButton_88();
    virtual void OwnExtraButton_8C();
    virtual void Move_90();
    virtual void LeftDown_94();
    virtual void LeftHold_98();
    virtual void LeftDrag_9C();
    virtual void LeftUp_A0();
    virtual void LeftDblClick_A4();
    virtual void RightDown_A8();
    virtual void RightHold_AC();
    virtual void RightDrag_B0();
    virtual void RightUp_B4();
    virtual void RightDblClick_B8();
    virtual void OwnKey_BC();
    virtual void OwnChar_C0();
    virtual void Notify_C4();
    virtual void GetRect_C8();
    virtual void Contains_CC();
    virtual void SetFocus_D0();
    virtual void SetTabLinks_D4();
    virtual void Vt_54();
    virtual void HelpAt_DC();
    virtual void Vt_56();
    virtual void AllOk_E4();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void QueryPoint_F0();
    virtual void Vt_61();
    virtual void SetTextId_F8(int v);
};
class S4FFE00 {
public:
    char pad_00[PAD(0x7e4, 2424)];
    T4FFE00* text_7e4;
    void SetTextId_4FFE00(int v);
};

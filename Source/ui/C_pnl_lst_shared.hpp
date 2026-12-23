// C_pnl_lst_shared.hpp: TU-local records the files ui/C_pnl_lst.cpp, ui/pnl_inp.cpp, ui/pnl_lst.cpp, ui/pnl_txt.cpp, ui/tpanel.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// The +0x40 owner/notify target of a list: slot +0xC4 takes (list, 1, row, 0).
class T4B60B0Owner {
public:
    virtual void Delete_00(); virtual void Setup_04(); virtual void Vt_02(); virtual void SetPosSize_0C();
    virtual void SetColor_10(); virtual void SetActive_14(); virtual void SetPositioning_18(); virtual void SetFixedPos_1C();
    virtual void SetRedraw_20(); virtual void RedrawOverlaps_24(); virtual void BeginDraw_28(); virtual void EndDraw_2C();
    virtual void Draw_30(); virtual void DrawBackground_34(); virtual void DrawOffset_38(); virtual void DrawBackground_3C();
    virtual void DrawOffsetAlt_40(); virtual void Present_44(); virtual void Vt_18(); virtual void Idle_4C();
    virtual void Resize_50(); virtual void Paint_54(); virtual void Key_58(); virtual void Char_5C();
    virtual void Command_60(); virtual void User_64(); virtual void Timer_68(); virtual void Scroll_6C();
    virtual void MouseDown_70(); virtual void MouseMove_74(); virtual void MouseUp_78(); virtual void DblClick_7C();
    virtual void Wheel_80(); virtual void OwnWheel_84(); virtual void ExtraButton_88(); virtual void OwnExtraButton_8C();
    virtual void Move_90(); virtual void LeftDown_94(); virtual void LeftHold_98(); virtual void LeftDrag_9C();
    virtual void LeftUp_A0(); virtual void LeftDblClick_A4(); virtual void RightDown_A8(); virtual void RightHold_AC();
    virtual void RightDrag_B0(); virtual void RightUp_B4(); virtual void RightDblClick_B8(); virtual void OwnKey_BC();
    virtual void OwnChar_C0();
    virtual __int16 Notify_C4(TListPanel* from, PTRINT a2, int row, PTRINT a4);  // +0xC4
};

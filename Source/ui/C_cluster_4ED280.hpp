// C_cluster_4ED280 — ui cluster anchored at 0x4ED280. The free entry is a
// thiscall gate over an object with a +0x978 word and a +0x97C pointer, plus
// the 0x664524 global. Virtual slots +0x10C (67) and +0x120 (72) are used on
// the object itself; the +0x97C object's +0xF4 slot (61) is used last.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// The +0x97C object.
class T4ED280Obj {
public:
    virtual void Delete_00();
    virtual void Setup_04();
    virtual void Vt_02();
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
    virtual void SetState_F4(int a1);  // +0xF4
};

// Button controls at +0x8A4.. (slot +0x14, 0x4BBA80 colour setter).
class T4ED280Ctl {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void SetActive_14(int a1);   // +0x14
    void SetTextColors_4BBA80(int color, int a2);
};

class T4ED280Self {
public:
    virtual void Delete_00();
    virtual void Setup_04();
    virtual void Vt_02();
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
    virtual void SetState_F4();
    virtual void Vt_62();
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual int Vt_67(PTRINT a1, int* a2, int a3, int a4, int a5, int a6, int a7, int a8);  // +0x10C
    virtual int Vt_68(__int16** a1, __int16** a2, int a3, int a4, int a5, int a6, int a7, int a8);  // +0x110
    virtual void Vt_69();
    virtual void Vt_70();
    virtual void Vt_71();
    virtual int Vt_72(__int16** a1, __int16** a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);  // +0x120
    char pad_04[0x8a4 - 4];
    T4ED280Ctl* buttons_8a4[11];    // +0x8A4 screen buttons
    char pad_8d0[0x938 - 0x8d0];
    int* resTitle_938;               // +0x938 resolution panel title
    int* resLabels_93c[3];            // +0x93C resolution row labels
    int* title_948;               // +0x948 panel title control
    int* row_labels_94c[3];            // +0x94C row label controls
    int* resRadios_958[3];            // +0x958
    int* row_buttons_964[3];            // +0x964 row button controls (S4AF400)
    char pad_970[0x978 - 0x970];
    int field_978[1];             // +0x978 address passed as an argument
    int* field_97c;               // +0x97C object pointer
    char pad_980[0x988 - 0x980];
    T4ED280Ctl* field_988;        // +0x988 (0x4ED310 enable group)
    int field_98c;                // +0x98C
    T4ED280Ctl* field_990;        // +0x990
    T4ED280Ctl* field_994;        // +0x994
    T4ED280Ctl* field_998;        // +0x998
    T4ED280Ctl* field_99c;        // +0x99C

    void BuildOptions_4ED280();
    void BuildPanel948_4ED180();
    void BuildResolutionPanel_4ED000();
    void ActivateGroup_4ED310(int a1);
    void ActivateButtons_4ED630(int a1);
    void EnableRowButton_4F22F0(int* ctl, int a2);
};
#include "game/C_cluster_422A40.hpp"

// Result of 0x422A70, with the 0x58A800 entry.
class T4ED280Bulk {
public:
    int M_58A800();
    int Get_580B20(int unused);   // 0x580B20 (sim/C_vt62B5A0.cpp)
};

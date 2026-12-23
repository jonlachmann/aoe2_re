// C_cluster_4AF360 — ui cluster anchored at 0x4AF360. This TU carries the
// byte-verified two-table setter (0x4AF4D0): int table +0x158, short table
// +0x17C, and the shared self-refresh slot +0x20.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class C_cluster_4AF360 {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void SetRedraw_20(int v);

    char pad_4[0x144];
    int buttonType_148;   // +0x148
    char pad_14c[0xc];
    PTRINT shapes_158[9];             // +0x158, int values
    short shapeFrames_17c[10];          // +0x17C, short flags
    int centerShape_190;                // +0x190
    int shapeX_194;                // +0x194
    int shapeY_198;                // +0x198
    int field_19c;                // +0x19C
    char pad_1a0[0x60];
    short stateCount_200;   // +0x200

    void M_4AF360(PTRINT a1, int a2, int a3, int a4, int a5, int a6);
    void SetShape_4AF4D0(short index, PTRINT value, short flag);
    void SetMultiState_4AF490(short v);
};

// 0x4AF400 view (body in ui/C_cluster_4AF360.cpp; callers in ui/C_cluster_4ED280.cpp, ui/C_scr_sed.cpp).
class S4AF400 {
public:
    virtual void Delete_00();
    virtual void Setup_04();
    virtual void slot_002();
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
    virtual void slot_018();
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
    virtual void slot_054();
    virtual void HelpAt_DC();
    virtual void slot_056();
    virtual void AllOk_E4();
    virtual void slot_058();
    virtual void slot_059();
    virtual void QueryPoint_F0();
    virtual void SetState_F4(int a1);

    char pad_04[0x148 - 0x04];
    int buttonType_148;                // +0x148
    char pad_14c[0x204 - 0x14c];
    int isDown_204;                // +0x204
    int* radioGroup_208;                // +0x208
    short radioCount_20c;              // +0x20C

    void SetRadioGroup_4AF400(int* a1, short a2);
};

// TListPanel — pnl_lst, 73-slot vtable 0x622B50. Its ctor 0x4B5950 calls the
// pnl_txt ctor 0x4B9F70, so the real base is TTextPanel; this header still
// mixes pnl_txt/pnl_edit-region methods with field views that disagree with
// TTextPanel at +0x158/+0x160, so it derives straight from the panel base
// TPanel (slots 0..60, fields to +0xF8) and declares slots 61..72 itself.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

class TShape;
#include "ui/text_line.hpp"

class TScrollBarPanel;
// vtable 0x622B50 (was C_pnl_lst)
class TListPanel : public TPanel {
public:
    virtual void SetTextArray_F4(PTRINT a1, int a2);  // slot +0x0F4
    virtual void slot_62();  // slot +0x0F8
    virtual void SetTextLines_FC(PTRINT a1, PTRINT runs);  // slot +0x0FC
    virtual void slot_64();  // slot +0x100
    virtual void slot_65();  // slot +0x104
    virtual void slot_66();  // slot +0x108
    virtual void SetBevel_10C(int mode, int c0, int c1, int c2, int c3, int c4, int c5);  // slot +0x10C colours
    virtual void slot_68();  // slot +0x110
    virtual void DrawRow_114(PTRINT dc, int a2, short row, int flag);  // slot +0x114 draw row
    virtual int InsertLine_118(int index, PTRINT text, PTRINT a3, int a4, PTRINT runs);  // slot +0x118 insert line
    virtual unsigned char* GetLineText_11C(int a1);  // slot +0x11C
    virtual void ClearLines_120();  // slot +0x120

#include "ui/ttext_panel_fields.inc"
    enum { kNames_158_0, kNames_158_1 };   // keeps the C1 name count of the old +0x158..+0x160 byte views
    int timerGate_1a8;                // +0x1A8 gate
    int lastTick_1ac;                // +0x1AC last tick
    int tickInterval_1b0;                // +0x1B0 tick interval
    int autoScrollUp_1b4;                // +0x1B4 one-shot mode
    PTRINT autoScrollDown_1b8;                // +0x1B8 one-shot gate
    PTRINT drawHighlight_1bc;                // +0x1BC draw the selection highlight
    PTRINT field_1c0;                // +0x1C0
    unsigned char separatorColor_1c4;      // +0x1C4 separator colour
    char pad_1c5[0x1c8 - 0x1c5];
    PTRINT alwaysHighlight_1c8;                // +0x1C8 always highlight the selection
    enum { kSizeof = 0x1CC };     // new(0x1CC) before the ctor 0x4B5950 in 0x4B1390 / 0x4A5230 (keeps the C1 name count of the dropped tail pad)

    int UpdateScroll_4BBD30(int v);
    void SetBevel_4BBC20(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void AddLine_4BCF90(PTRINT a1, int a2, PTRINT a3);

    int HasValue_4B6840(int v);
    int GetSelection_4BD3E0();
    void SelectByText_4BCED0(PTRINT a1);
    PTRINT GetCurLineValue_4BD490();
    void SetCurLine_4BCEB0(short v);
    int GetCurLine_4BCE60();
    PTRINT GetCurLineValueThunk_4BCE80();
    int InsertLineText_4BD000(int a, PTRINT b, int c, PTRINT d);
    int InsertLineId_4BD260(int a1, int a2, int a3, int a4);
    void SetTextArray_4BAE20(char** a1, short a2);
    __int16 MoveSelection_4B60B0(int a1, short a2, int a3); // unresolved callee at 0x4B60B0
    int SetTextLines_4BA5C0(PTRINT a1, PTRINT a2); // unresolved callee at 0x4BA5C0

    void ResyncLines_4B5690();
    void DrawHighlightBar_4B6560();
    void MeasureRow_4BCBC0(PTRINT dc, short line, short row, int* rect, PTRINT a5, int a6);
    int Notify_4B6090(PTRINT a1, int a2, int a3, int a4);
    int Notify_4BC0B0(PTRINT a1, int a2, int a3, int a4);
    void Scroll_4BBF20(int a1, short a2, int a3);
    int Key_4BBFE0(unsigned key, int a5, int alt, int ctrl, int shift); // slot +0x58
    void SetFont_4BB990(int* a1, PTRINT a2, PTRINT a3);
    void SetAlign_4BB9E0(int a1, int a2);
    void SetBackgroundShape_4BBAE0(PTRINT a1, int a2);
    void SetFrame_4BBBD0(int a1, unsigned char a2);
    int Setup16_4BA190(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int* a7,
                 PTRINT a8, PTRINT a9, PTRINT a10, int a11, int a12, int a13, int a14,
                 int a15, PTRINT a16);
    int Setup17_4BA250(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int* a7,
                     int a8, int a9, PTRINT a10, int a11, int a12, int a13,
                     int a14, int a15, PTRINT a16, int a17);
    int SetupColor16_4BA310(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, PTRINT a10, int a11, int a12, int a13,
                  int a14, int a15, PTRINT a16);
    int SetupColor17_4BA390(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, PTRINT a10, int a11, int a12, int a13,
                  int a14, int a15, PTRINT a16, int a17);
    int Tick_4B5AB0();
    void SetBevel_4B5A10(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    enum { kMoved_SetDisplay_4B3760_0, kMoved_SetDisplay_4B3760_1, kMoved_SetDisplay_4B3760_2, kMoved_SetDisplay_4B3760_3, kMoved_SetDisplay_4B3760_4, kMoved_SetDisplay_4B3760_5, kMoved_SetDisplay_4B3760_6 };   // keeps the C1 name count (rename.py: SetDisplay_4B3760 moved to TEditPanel)
    int M_4B5BA0(int a2, int a3, int a4, int a5);
    int Wheel_4B5B60(int a1, int a2, int a3);
    int LeftDown_4B5C10(int a2, int a3, int a4, int a5);
    __int16 RowAt_4B5DD0(int a2, int a3);
    __int16 SelectRowAt_4B5E30(int a2, int a3);
    int SetTextResetTimer_4D6A50(PTRINT a1);
    int FindValueIndex_4BCF50(int a2);
    void Clear_4BD5E0();              // clear (used by 0x4D47E0/0x4D4710)
    int GetLineCount_4BCE40();               // line count
    int WordWrapAppend_4BA810(char* text, void* a2, int a3);   // 0x4BA810 append text (pnl_txt::word_wrap_append)
    int AppendLine_4BCFB0(PTRINT text, PTRINT a2, int a3);   // append line
    int ReplaceLine_4BD2B0(int index, PTRINT text, PTRINT a3, int a4);  // replace line
    int RemoveLine_4BD310(int index);      // remove line
    int GetLineValue_4BD5B0(PTRINT index);      // line value (0x4BD5B0)
    void SetLineColors_4BD710(int row, int a1, int a2, int a3, int a4);  // line colours
    int FindText_4BD430(char* text);     // find line by text (-1 if absent)
    int FindValue_4BD400(int value);      // find line by value
    int GetSelectedValue_4BD5A0();               // selected line's value
    int MouseMove_4B5C40(int x, int y, int ctrl, int shift); // slot +0x74
    int MouseUp_4B5D10(int x, int y, int ctrl, int shift);   // slot +0x78 tail
    int DblClick_4B5D60(int x, int y, int ctrl, int shift);
    int Key_4B5E60(unsigned key, int a2, int alt, int ctrl, int shift); // slot +0xBC
    void Focus_4B67F0(int on);    // slot +0xD0
    int Char_4B5F60(int ch, int count); // slot +0x5C
    void Draw_4B6330();           // slot +0x30
    TListPanel* Ctor_4B5950();
    void Hook_4B9F70();           // the TTextPanel constructor
    TListPanel* D_4B59D0(int flags);   // 0x4B59D0 scalar deleting dtor
    void Destroy_4B59F0();
    void SetSeparator_4B6860(int a, unsigned char b);
    int GetVisibleLines_4BCE50();
    void Set_4BCE90(unsigned short v);   // last visible line
    void Set_4BCEA0(unsigned short v);   // first visible line
    PTRINT GetLineText2_4BD560(int index);
    int AppendLineId_4BCFE0(int id, int value);
    void Other_4A2140(PTRINT id, char* out, int size);
    void SetInt_4B5A00(int v);
    void SetInt_4B67D0(int v);
    PTRINT Get_4B67E0();
    void SetInt_4B6880(int v);
};

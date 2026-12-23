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

class C_cluster_4B8B20;
// vtable 0x622B50 (was C_pnl_lst)
class TListPanel : public TPanel {
public:
    virtual void SetTextArray_F4(PTRINT a1, int a2);  // slot +0x0F4
    virtual void slot_62();  // slot +0x0F8
    virtual void SetTextLines_FC(PTRINT a1, int a2);  // slot +0x0FC
    virtual void slot_64();  // slot +0x100
    virtual void slot_65();  // slot +0x104
    virtual void slot_66();  // slot +0x108
    virtual void SetBevel_10C(int mode, int c0, int c1, int c2, int c3, int c4, int c5);  // slot +0x10C colours
    virtual void slot_68();  // slot +0x110
    virtual void DrawRow_114(PTRINT dc, int a2, short row, int flag);  // slot +0x114 draw row
    virtual int InsertLine_118(int index, PTRINT text, PTRINT a3, int a4, int a5);  // slot +0x118 insert line
    virtual unsigned char* GetLineText_11C(int a1);  // slot +0x11C
    virtual void ClearLines_120();  // slot +0x120

    PTRINT lines_f8;                 // +0xF8 node chain head
    short lineCount_fc;               // +0xFC clamp bound
    short visibleLines_fe;               // +0xFE
    short topLine_100;              // +0x100
    short bottomLine_102;              // +0x102
    short curLine_104;              // +0x104
    char pad_106[0x108 - 0x106];  // +0x106..+0x108
    PTRINT font_108;                // +0x108 font (0x4D6B20)
    char pad_10c[0x11c - 0x10c];  // +0x10C..+0x11C
    int lineHeight_11c;                // +0x11C line height (0x4D6C00)
    char pad_120[0x138 - 0x120];  // +0x120..+0x138
    int textColor_138;                // +0x138 text colour (0x4D6B20)
    int shadowColor_13c;                // +0x13C shadow colour
    char pad_140_2[0x8];
    C_cluster_4B8B20 *f_148;  // +0x148
    int f_14c;  // +0x14C
    short field_150;              // +0x150
    char pad_152[0x154 - 0x152];  // +0x152..+0x154
    int field_154;                // +0x154
    int row_height_158;                // +0x158 (int: 0x4B5DD0/0x4B6330 read it as the row height, 0x4BBD30 stores it)
    TShape* bgShape_15c;    // +0x15C background shape (0x4BBAE0; pnl_txt's field)
    short bgTileW_160;            // +0x160 shape tile width
    short bgTileH_162;            // +0x162 shape tile height
    enum { kNames_158_0, kNames_158_1 };   // keeps the C1 name count of the old +0x158..+0x160 byte views
    int bgMode_164;                // +0x164
    unsigned char fillColor_168;      // +0x168
    char pad_169[0x16c - 0x169];  // +0x169..+0x16C
    int field_16c;                // +0x16C
    unsigned char frameColor_170;      // +0x170
    char pad_171[0x174 - 0x171];  // +0x171..+0x174
    int bulkAdd_174;                // +0x174 bulk-add (no redraw) flag
    char pad_178_2[0x4];
    int f_17c;  // +0x17C
    PTRINT f_180;  // +0x180
    int f_184;  // +0x184
    int bevelType_188;                // +0x188
    unsigned char bevelColor0_18c;      // +0x18C
    unsigned char bevelColor1_18d;      // +0x18D
    unsigned char bevelColor2_18e;      // +0x18E
    unsigned char bevelColor3_18f;      // +0x18F
    unsigned char bevelColor4_190;      // +0x190
    unsigned char bevelColor5_191;      // +0x191
    char pad_192[0x198 - 0x192];  // +0x192..+0x198
    int borderWidth_198;                // +0x198 active flag
    int mode_19c;                // +0x19C mode
    char pad_1a0[0x1a8 - 0x1a0];  // +0x1A0..+0x1A8
    int timerGate_1a8;                // +0x1A8 gate
    int lastTick_1ac;                // +0x1AC last tick
    int tickInterval_1b0;                // +0x1B0 tick interval
    int autoScrollUp_1b4;                // +0x1B4 one-shot mode
    int autoScrollDown_1b8;                // +0x1B8 one-shot gate
    int drawHighlight_1bc;                // +0x1BC draw the selection highlight
    int field_1c0;                // +0x1C0
    unsigned char separatorColor_1c4;      // +0x1C4 separator colour
    char pad_1c5[0x1c8 - 0x1c5];
    int alwaysHighlight_1c8;                // +0x1C8 always highlight the selection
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
    void SetTextArray_4BAE20(int* a1, short a2);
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
    void SetupColor16_4BA310(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, PTRINT a10, int a11, int a12, int a13,
                  int a14, int a15, PTRINT a16);
    void SetupColor17_4BA390(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7,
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
    TListPanel* D_4B59D0(int flags);   // 0x4B59D0 scalar deleting dtor
    void Destroy_4B59F0();
    void SetSeparator_4B6860(int a, unsigned char b);
};

// 0x4BCE40 view (body in ui/C_pnl_lst.cpp).
class S4BCE40 {
public:
    char pad_00[0xfc];
    int GetLineCount_4BCE40();
};

// 0x4BCE50 view (body in ui/C_pnl_lst.cpp).
class S4BCE50 {
public:
    char pad_00[0xfe];
    int GetVisibleLines_4BCE50();
};

// 0x4BCE90 view (body in ui/C_pnl_lst.cpp).
class S4BCE90 {
public:
    char pad_00[0x102];
    void Set_4BCE90(unsigned short v);
};

// 0x4BCEA0 view (body in ui/C_pnl_lst.cpp).
class S4BCEA0 {
public:
    char pad_00[0x100];
    void Set_4BCEA0(unsigned short v);
};

// S4BGetBulk - accessor views (bodies in ui/C_pnl_lst.cpp and ui/C_cluster_4B7720.cpp).
class S4BGetBulk {
public:
    int Get_4B67E0();
    int Get_4B7830();
};

// S4BSetBulk - accessor views (bodies in ui/C_pnl_lst.cpp and ui/C_cluster_4B7720.cpp).
class S4BSetBulk {
public:
    void SetInt_4B4600(int v);
    void SetInt_4B5A00(int v);
    void SetInt_4B67D0(int v);
    void SetInt_4B6880(int v);
    void SetInt_4B7840(int v);
};

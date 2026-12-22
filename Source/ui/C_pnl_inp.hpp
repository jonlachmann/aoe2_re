// TInputPanel — pnl_inp, 74-slot vtable 0x622A28. Its ctor 0x4B4570 calls the
// pnl_txt ctor 0x4B9F70, so the real base is TTextPanel; this header is still a
// mixed view (pnl_txt 0x4BA..0x4BD methods, pnl_edit 0x4B3160/0x4B36D0, pnl_btn
// 0x4B0BA0) whose +0x100 text buffer disagrees with TTextPanel's shorts, so it
// derives straight from the panel base TPanel and declares slots 61..72.
#pragma once

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

class TInputPanel;
class C_cluster_520720;         // sim/C_cluster_520720.hpp (sound)

// Indexed node chain reached from TInputPanel::lines_f8 (0x4BD4B0). Each node
// holds the result at +0x00 and the successor at +0x24.
class T4BD5F0Chain {
public:
    char pad_00[8];
    T4BD5F0Chain* next_8;         // +0x08
};

class T4BD4B0Node {
public:
    char* field_0;                // +0x00 output A
    void* field_4;                // +0x04 output A2
    char pad_08[0xc - 8];
    void* field_c;                // +0x0C output B
    unsigned char field_10;       // +0x10 optional geometry flag
    char pad_11[0x14 - 0x11];
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
    T4BD4B0Node* next_24;         // +0x24
};

// Subobject at [TInputPanel+0x148] used by 0x4BBCE0; it dispatches +0x14 (slot 5).
class T4BBCE0Sub {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vat_14(int v);        // slot +0x14 (index 5)
    virtual void Vt_05();              // slot +0x18 (index 6)
    virtual void Vat_1c(int a1, int a2, int a3, int a4);  // slot +0x1C (index 7)
};

// vtable 0x622A28 (was C_pnl_inp)
class TInputPanel : public TPanel {
public:
    virtual void SetTextArray_F4(int a, int b);
    virtual void Vat_f8();
    virtual void SetTextLines_FC(char* a1, int a2);
    virtual void slot_064();
    virtual void slot_065();
    virtual void SetMarkupText_108(char* a1, int a2, int a3);   // slot +0x108 (0x4BAE80)
    virtual void slot_067();
    virtual void slot_068();
    virtual void slot_069();
    virtual void slot_070();
    virtual char* GetLineText_11C(int row);   // slot +0x11C (index 71): row text (0x4BCBC0)
    virtual void ClearLines_120();       // slot +0x120 (index 72)
    virtual void SetText_124(int v);  // slot +0x124 (index 73, 0x4B5190)

    T4BD4B0Node* lines_f8;        // +0xF8 head of the indexed node chain
    short field_fc;               // +0xFC capacity
    char pad_fe[0x100 - 0xfe];    // +0xFE..+0x100
    union {
        char* field_100;          // +0x100 text buffer (pnl_edit-region view)
        struct {
            short topLine_100;     // +0x100 first visible line (pnl_txt view)
            short bottomLine_102;     // +0x102 last visible line
        };
    };
    union {
        int field_104;            // +0x104 text length (pnl_edit-region view)
        struct {
            short caretLine_104;     // +0x104 caret line (pnl_txt view)
            short caretColumn_106;     // +0x106 caret column
        };
    };
    int font_108;                // +0x108 font
    int f_10c;  // +0x10C
    char pad_110[0x10];
    int f_120;  // +0x120
    int f_124;  // +0x124
    int f_128;  // +0x128
    int f_12c;  // +0x12C
    int f_130;  // +0x130
    int f_134;  // +0x134
    int f_138;  // +0x138
    int f_13c;  // +0x13C
    int f_140;  // +0x140
    int f_144;  // +0x144
    T4BBCE0Sub* scrollbar_148;        // +0x148 subobject dispatched by 0x4BBCE0
    int field_14c;                // +0x14C gate
    int field_150;                // +0x150 text flag
    char pad_154[0x158 - 0x154];  // +0x154..+0x158
    int array_158[9];             // +0x158..+0x17B, int table
    short array_17c[4];           // +0x17C..+0x183, short table
    int field_184;                // +0x184
    int bevelType_188;                // +0x188
    unsigned char bevelColor0_18c;      // +0x18C
    unsigned char bevelColor1_18d;      // +0x18D
    unsigned char bevelColor2_18e;      // +0x18E
    unsigned char bevelColor3_18f;      // +0x18F
    unsigned char bevelColor4_190;      // +0x190
    unsigned char bevelColor5_191;      // +0x191
    char pad_192[0x194 - 0x192];  // +0x192..+0x194
    int field_194;                // +0x194
    int borderWidth_198;                // +0x198
    int field_19c;                // +0x19C
    char pad_1A0[0x4];
    int f_1a4;  // +0x1A4
    unsigned char field_1a8;      // +0x1A8 input setup flag (0x4B46C0 a15)
    char pad_1a9[0x1ac - 0x1a9];
    unsigned int blinkInterval_1ac;       // +0x1AC caret blink interval (ms)
    int editTime_1b0;                // +0x1B0 time of the last edit (timeGetTime)
    int edited_1b4;                // +0x1B4 edited since the last check
    C_cluster_520720* fullSound_1b8;  // +0x1B8 "full" sound (else MessageBeep)
    int inputMode_1bc;                // +0x1BC input mode (7 = no length limit)
    char* text_1c0;              // +0x1C0 current text buffer (+0x1C4 or +0x1C8)
    char* textA_1c4;              // +0x1C4 text buffer A
    char* textB_1c8;              // +0x1C8 text buffer B
    short textLen_1cc;              // +0x1CC text length
    short maxLen_1ce;              // +0x1CE maximum length
    int insertMode_1d0;                // +0x1D0 insert mode (toggled by Insert)
    short caret_1d4;              // +0x1D4 caret position
    char pad_1d6[0x1d8 - 0x1d6];  // +0x1D6..+0x1D8
    enum { kSizeof = 0x1D8 };     // new(0x1D8) in 0x4A4B20 (the +0x202 read was pnl_btn's 0x4B0BA0; keeps the C1 name count)

    void Other_4A2140(int a1, char* a2, int a3);
    void M_408050(int a, int b);
    void SetActive_4BBCE0(int a1);
    void SetPosition_4BA410(int a1, int a2, int a3, int a4);
    void SetTextLines_4BA5C0(char* a1, char* a2);
    int WordWrapAppendId_4BA7C0(int a1, void* a2, int a3);        // string-id word_wrap_append
    int WordWrapAppend_4BA810(void* a1, void* a2, int a3);   // pnl_txt::word_wrap_append
    int CharClass_4BA580(char* p);        // DBCS class of *p (body: free_ui sub_4BA580; original loads ecx)
    int SliceStyleRuns_4BA6E0(char* text, char* s, int n, int a2, int offset);
    void DrawRow_4BC750(int dc, int a2, short row, unsigned char flag);   // slot +0x114 draw row
    char* GetLineText2_4BD560(int index);    // body: free_ui S4BD560::GetLineText2_4BD560
    void MeasureRow_4BCBC0(int dc, short a2, short row, void* rect, int a5, int a6);
    void SetTextLinesId_4BADD0(int a1);
    char* GetLineText_4BD4B0(int index);
    void GetLineInfo_4BD4E0(int index, void* a2, void* a3, int* a4, int* a5, unsigned char flag);
    void SetInt_4B4600(int v);
    void UpdateScroll_4BBD30(int a1);
    void SetText_4B3160(char* a2);
    void SetBevel_4BBC20(int a1, char a2, char a3, char a4, char a5, char a6, char a7);
    void ClearLines_4BD5F0();
    void SetTextArrayFwd_4BAF60(int a, int b, int c, int d);
    void SetMarkupText_4BAE80(char* text, int id, int mode);
    void SetMarkupTextId_4BAF10(int a1, int a2, int a3);
    int ExpandMarkup_4BAFB0(char* src, char* dst, int id, int mode);
    int LeftDown_4BCE20(int a, int b, int c, int d);
    int SetCapacity_4B36D0(int a2);
    int InsertLine_4BD030(int index, char* text, char* text2, int a4, int a5);   // slot +0x118: insert row
    int Setup_4B46C0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13, int a14,
                     unsigned char a15, short maxlen, C_cluster_520720* sound,
                     int a18, int mode);
    int InsertChar_4B5210(char ch);
    int DeleteChar_4B5320();
    int Backspace_4B54B0();
    int Paste_4B54D0();
    void CaretFromLine_4B56F0();
    void LineFromCaret_4B5810();
    void ResyncLines_4B5690();
    int SetupColor16_4BA310(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                 int a8, int a9, int a10, int a11, int a12, int a13,
                 int a14, int a15, int a16);
    void SetAlign_4BB9E0(int a1, int a2);
    void M_4BBA20(int a1);
    void Scroll_4BBF20(int a1, short a2, int a3);
    void Focus_4B4820(int on);    // slot +0xD0
    int Tick_4B4850();            // slot +0x4C
    void SetText_4B5190(char* text); // slot +0x124
    int Notify_4BC0B0(TPanel* who, int code, int id1, int id2); // slot +0xC4
    int Wheel_4BD760(unsigned msg, unsigned w, int l); // slot +0x80
    int Char_4B48B0(int ch, short count); // slot +0x5C
    int Key_4B4B00(unsigned key, int a5, int alt, int ctrl, int shift); // slot +0xBC
    void Draw_4B5040();           // slot +0x30
    char* GetCurLineValue_4BD490();             // 0x4BD490 slot +0x11C on the caret line
    TInputPanel* D_4B4610(int flags);   // 0x4B4610 scalar deleting dtor
};

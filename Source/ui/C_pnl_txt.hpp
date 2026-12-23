// TTextPanel — pnl_txt, 73-slot vtable 0x623318, 0x1A8 bytes (ctor 0x4B9F70
// calls the panel-base ctor 0x4A0270). Derives from the panel base
// TPanel; slots from 61 and fields from +0xF8 are pnl_txt's own.
// pnl_lst (0x4B5950) and pnl_inp (0x4B4570) ctors call 0x4B9F70, so they are
// pnl_txt subclasses (their headers still mix edit/txt views; see there).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/T51E7F0Entry.hpp"


// vtable 0x623318 (was C_pnl_txt)
class TTextPanel : public TPanel {
public:
    virtual void SetTextArray_F4();
    virtual void SetTextId_F8(int id);           // +0xF8 set text by string id
    virtual void SetTextLines_FC(char* text, int a2);   // +0xFC set text (0x4BA5C0)
    virtual void slot_64();
    virtual void SetText_104(int id, int a2, int a3);   // +0x104 set text by string id
    virtual void SetMarkupText_108(char* text, int id, int mode);   // +0x108 set markup text (0x4BAE80)
    virtual void SetBevel_10C(int a1, int c0, int c1, int c2, int c3, int c4, int c5); // +0x10C (0x4BBC20)
    virtual void slot_68(int v);                 // +0x110 (0x4B4600)
    virtual void DrawRow_114(PTRINT dc, int a2, short row, int flag);   // +0x114 draw row (0x4BC750)
    virtual void InsertLine_118();
    virtual unsigned char* GetLineText_11C(int);   // slot +0x11C (line text; TListPanel/C_pnl_inp spell it so)
    virtual void ClearLines_120();

    PTRINT lines_f8;                 // +0xF8
    short lineCount_fc;               // +0xFC
    short visibleLines_fe;               // +0xFE
    short topLine_100;              // +0x100 start index
    short bottomLine_102;              // +0x102 end index
    short curLine_104;              // +0x104
    short field_106;              // +0x106
    PTRINT font_108;                // +0x108 font
    int field_10c;                // +0x10C
    int field_110;                // +0x110
    int field_114;                // +0x114
    PTRINT field_118;                // +0x118
    int lineHeight_11c;                // +0x11C
    int field_120;                // +0x120
    int field_124;                // +0x124
    int field_128;                // +0x128 (default 7)
    int field_12c;                // +0x12C
    int field_130;                // +0x130 (default 2)
    int field_134;                // +0x134 (default 2)
    int textColor_138;                // +0x138 (default 0xFFFFFF)
    int shadowColor_13c;                // +0x13C
    int field_140;                // +0x140 (default 0xFFFF)
    int field_144;                // +0x144
    void* scrollbar_148;              // +0x148 value source (S5C07A0, 0x4BA530)
    int field_14c;                // +0x14C
    short field_150;              // +0x150
    char pad_152[0x154 - 0x152];
    int field_154;                // +0x154
    int field_158;                // +0x158
    TShape* bgShape_15c;      // +0x15C background shape
    short bgTileW_160;              // +0x160 shape tile width
    short bgTileH_162;              // +0x162 shape tile height
    int bgMode_164;                // +0x164 background mode (1 = fill)
    unsigned char fillColor_168;      // +0x168 fill colour (default 0xFF)
    char pad_169[0x16c - 0x169];
    int field_16c;                // +0x16C
    unsigned char frameColor_170;      // +0x170 frame colour
    char pad_171[0x174 - 0x171];
    int field_174;                // +0x174
    int field_178;                // +0x178
    int field_17c;                // +0x17C
    PTRINT field_180;                // +0x180
    int field_184;                // +0x184
    int bevelType_188;                // +0x188 bevel type (0 none, 1..7)
    unsigned char bevelColor0_18c;      // +0x18C bevel colours 0x18C..0x191
    unsigned char bevelColor1_18d;
    unsigned char bevelColor2_18e;
    unsigned char bevelColor3_18f;
    unsigned char bevelColor4_190;
    unsigned char bevelColor5_191;
    char pad_192[0x194 - 0x192];
    PTRINT gdiObject_194;                // +0x194
    int borderWidth_198;                // +0x198
    int field_19c;                // +0x19C
    char pad_1a0[0x1a4 - 0x1a0];
    int field_1a4;                // +0x1A4
    // sizeof == 0x1A8 (operator new in 0x4A4600)

    void ForceDraw_4BC170();       // 0x4BC170 rows only (no background)
    void draw_4BC260();           // 0x4BC260 slot 12 override (pnl_txt::draw)
    void DrawBackground_4BC360();              // 0x4BC360 draw background
    void DrawBorder_4BC560();              // 0x4BC560 draw bevel/border
    void SetAlign_4BB9E0(int a1, int a2);
    void SetFrame_4BBBD0(int a1, unsigned char a2);
    void SetTextColors_4BBA80(int color, int shadow);  // 0x4BBA80 set text colours
    void SetFontId_4BB930(int index);     // 0x4BB930 colours from app colour record
    void SetFont_4BB990(int* colors, PTRINT a2, PTRINT a3);   // 0x4BB990 four +0x108 colours, +0x118/+0x11C
    void UpdateScroll_4BBD30(int a1);        // 0x4BBD30 (not matched yet)
    void M_4BBA40(int v);
    void SetBackground_4BBAC0(int a, unsigned char b);
    int GetLineCount_4BCE40();
    int GetVisibleLines_4BCE50();
    PTRINT GetCurLineValueThunk_4BCE80();
    TTextPanel* D_4BA0E0(int flags);   // 0x4BA0E0 scalar deleting dtor
    void M_4BBAA0(int a1, int a2);
    int Setup16_4BA190(void* area, PTRINT a2, int x, int y, int w, int h, int* fonts,
                 PTRINT m4, PTRINT m8, PTRINT a10, int a11, int a12, int a13, int a14,
                 int a15, PTRINT a16);   // 0x4BA190 setup (body in ui/C_pnl_lst.cpp)
    void M_4BBA20(int v);         // 0x4BBA20 (body in ui/C_pnl_txt.cpp, S4BBA00)
    // bodies in ui/C_pnl_inp.cpp:
    void SetScrollbar_4BA530(class S5C07A0* src, int a2);   // 0x4BA530 bind the +0x148 value source
    void MeasureRow_4BCBC0(PTRINT dc, short a2, short a3, void* a4, PTRINT a5, int a6);   // 0x4BCBC0 (body on TInputPanel, same signature)
    void M_4BD680(int v);         // 0x4BD680 set +0x178, redraw
    int GetTextRect_4BD6A0(PTRINT a1);         // 0x4BD6A0 draw through the +0x20 area's DC
};

// 0x4BB9E0 view (body in ui/C_pnl_txt.cpp).
class S4BB9E0 {
public:
    char pad_00[0x120];
    int field_120;                // +0x120
    int field_124;                // +0x124
    void SetAlign_4BB9E0(int a1, int a2);
};

// 0x4BBA00..0x4BBAC0 setter views (bodies in ui/C_pnl_txt.cpp).
class S4BBA00 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vat_20(int v);

    char pad_04[0x128 - 0x04];
    int field_128;
    int field_12c;
    int field_130;
    int field_134;
    int textColor_138;
    int shadowColor_13c;
    char pad_140[0x164 - 0x140];
    int bgMode_164;
    unsigned char fillColor_168;

    void M_4BBA00(int v);
    void M_4BBA20(int v);
    void M_4BBA40(int v);
    void M_4BBA60(int v);
    void SetBackground_4BBAC0(int a, unsigned char b);
    void SetTextColors_4BBA80(int a1, int a2);
};

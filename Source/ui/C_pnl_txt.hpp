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
#include "ui/text_line.hpp"
class TTextPanel : public TPanel {
public:
    virtual void SetTextArray_F4();
    virtual void SetTextId_F8(int id);           // +0xF8 set text by string id
    virtual void SetTextLines_FC(char* text, PTRINT runs);   // +0xFC set text (0x4BA5C0)
    virtual void slot_64();
    virtual void SetText_104(int id, int a2, int a3);   // +0x104 set text by string id
    virtual void SetMarkupText_108(char* text, int id, int mode);   // +0x108 set markup text (0x4BAE80)
    virtual void SetBevel_10C(int a1, int c0, int c1, int c2, int c3, int c4, int c5); // +0x10C (0x4BBC20)
    virtual void slot_68(int v);                 // +0x110 (0x4B4600)
    virtual void DrawRow_114(PTRINT dc, int a2, short row, int flag);   // +0x114 draw row (0x4BC750)
    virtual void InsertLine_118();
    virtual unsigned char* GetLineText_11C(int);   // slot +0x11C (line text; TListPanel/C_pnl_inp spell it so)
    virtual void ClearLines_120();

#include "ui/ttext_panel_fields.inc"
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
    void M_4BBA20(int v);
    void M_4BBA00(int v);
    void M_4BBA60(int v);
    // bodies in ui/C_pnl_inp.cpp:
    void SetScrollbar_4BA530(class S5C07A0* src, int a2);   // 0x4BA530 bind the +0x148 value source
    void MeasureRow_4BCBC0(PTRINT dc, short a2, short a3, void* a4, PTRINT a5, int a6);   // 0x4BCBC0 (body on TInputPanel, same signature)
    void M_4BD680(int v);         // 0x4BD680 set +0x178, redraw
    int GetTextRect_4BD6A0(PTRINT a1);         // 0x4BD6A0 draw through the +0x20 area's DC
};

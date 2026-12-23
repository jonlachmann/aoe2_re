// TEditPanel — pnl_edit, vtable 0x622934 (61 slots: no slots of its own).
// The ctor 0x4B2D50 calls the panel-base ctor 0x4A0270: derives from
// TPanel. Overrides of base slots are plain address-named members
// (slot 8: 0x4B3690, slot 28: 0x4B4520). 0x4378C0 is a plain static entry.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

// vtable 0x622934 (was C_pnl_edit)
class TEditPanel : public TPanel {
public:
    void* hwnd_f8;               // +0xF8
    short maxLen_fc;               // +0xFC
    char pad_fe[0x100 - 0xfe];
    char* text_100;              // +0x100 text buffer
    int textLen_104;                // +0x104 text length
    int field_108;                // +0x108
    PTRINT stock_object_10C;                // +0x10C
    char pad_110[0x114 - 0x110];
    int field_114[6];             // +0x114..+0x12C
    int editStyle_12c;                // +0x12C edit style (7 = multi-line)
    int font_130;                // +0x130 font (HFONT)
    char pad_134[0x138 - 0x134];
    int field_138;                // +0x138
    int field_13c;                // +0x13C
    int field_140;                // +0x140
    int field_144;                // +0x144
    int formatFlags_148;                // +0x148 text format flags
    int field_14c;                // +0x14C
    int field_150;                // +0x150
    int field_154;                // +0x154
    unsigned char array_158[6];   // +0x158..+0x15E
    char pad_15e[0x160 - 0x15e];
    int border_160;                // +0x160
    int field_164;                // +0x164
    int field_168;                // +0x168
    int field_16C;                // +0x16C
    int field_170;                // +0x170

    void Hide_4B3690(int a1);   // slot 8 override
    void MouseDown_4B4520(int a1, int a2, int a3, int a4, int a5); // slot 28 override
    static void M_4378C0();
    void ImmNotifyIME_5ED9F4();
    void ImmGetDefaultIMEWnd_5ED9FA();
    void SetActive_4B32F0(int a1);
    void Focus_4B3330(int on);   // 0x4B3330 slot +0xD0 override (focus)
    PTRINT HandleInput_4B3860(PTRINT a1, int a2, unsigned int a3, int a4);
    PTRINT WndProc_4B3950(void* hwnd, unsigned int msg, PTRINT wparam, unsigned int lparam);   // edit subclass proc
    int Split_4A1C10(int wparam, unsigned int lparam, int* pt, int* a4, int* a5);
    void ReadWindowText_4B3220();
    char* GetText_4B32E0();       // 0x4B32E0 current text
    int GetImeOpenStatus_4B4550();               // 0x4B4550 (body named C_cluster_4B4550::GetImeOpenStatus_4B4550)
    char* GetTrimmed_4B4400(char* out, int n);
    void SyncFocus_4B44F0();
    int FilterChar_4B3DB0(PTRINT ch);
    TEditPanel* Init_4B2D50();
    void SetText_4B3160(char* text);    // set text 0x4B3160
    PTRINT SetCapacity_4B36D0(int a2);   // 0x4B36D0 new text buffer
    int Setup_4B2F60(void* area, void* parent, int x, int y, int w, int h, int font,
                 short maxlen, char* text, int style, int a11);
    int SetPosition_4B3580(int a2, int a3, int a4, int a5);   // static-text window geometry
    TEditPanel* D_4B2E10(int flags);   // 0x4B2E10 scalar deleting dtor
    void M_4B3740(int a1, int a2);   // +0x118/+0x11C, redraw
    void M_4B3830(int a, int b, int c);
    void Draw_4B4030();          // 0x4B4030 pnl_edit::draw (slot +0x30)
    void SetDisplay_4B3760(int a1, unsigned char a2, unsigned char a3, unsigned char a4, unsigned char a5, unsigned char a6, unsigned char a7);   // moved from TListPanel (rename.py)
};

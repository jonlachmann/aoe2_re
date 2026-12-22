// pnl_lst.cpp: TU133 of the original link order (0x4B5950-0x4B6890), low confidence; name: stem.
// Classes: vt:0x622B50; pnl_lst (TListPanel)
// Assembled by Scripts/tu_move.py from Source/gfx/C_cluster_443970.cpp, Source/ui/C_pnl_lst.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/C_cluster_443970.cpp
#include "gfx/C_cluster_443970.hpp"

// 0x5C5330 — constructor of the 0x62C7CC main view (a TRIBE_Main_View game view):
// base ctor 0x5DEF00 (EH-protected), vtable 0x62C7CC, then the 0x5C53B0 reset.

// ---- from Source/ui/C_pnl_lst.cpp
#include "C_pnl_lst.hpp"
#include "ui/C_pnl_txt.hpp"
#include "C_cluster_4BAE20.hpp"
#include "C_cluster_4AF360.hpp"
#include "ui/C_cluster_49F630.hpp"

extern "C" int __stdcall sub_4BCF50(int v);
extern int (__stdcall *g_61C3C8)();

// TDropDownPanel — the 0x622744 panel object whose rows are rewritten by the
// 0x4F4Dxx loader. It shares the row geometry offsets with TListPanel but keeps
// a different +0x100/+0x168 layout (pointer and dword).
#include "ui/C_pnl_txt.hpp"
#include "ui/C_cluster_4B8B20.hpp"
#include "ui/S4BD5A0.hpp"
#include "ui/S4BD5E0.hpp"
// TDropDownPanel authoritative class lives in ui/C_vt6258F8.hpp now: its row
// bodies here use the class's fields and matched method signatures.
#include "ui/C_vt6258F8.hpp"
#include "ui/C_pnl_scbr.hpp"

extern char g_662be0[];

extern void __cdecl sub_5F90B0(void* p);

#include "ui/C_cluster_4BD5A0.hpp"

#include "ui/S4BD400.hpp"   // S4BD400 / Tc4BD400

// 0x4B6330 — draw (slot +0x30): background (0x4BC360), the visible rows
// (slot +0x114, highlighted when focused/held/+0x1C8 and the row is the
// selection), then a two-pixel separator (colour +0x1C4) under every empty
// row when +0x1C0 is set, the border (0x4BC560) and the selection frame.
extern void (__stdcall *cv_61c06c)(int a1, int a2);
extern int (__stdcall *cv_61C038)(void* a1, int a2);
extern void (__stdcall *cv_61C074)(int a1, int a2);

// S4BSetBulk: ui/C_pnl_lst.hpp

// S4BGetBulk: ui/C_pnl_lst.hpp

// S4BCE50: ui/C_pnl_lst.hpp

#include "ui/C_pnl_lst.hpp"

// 0x4B59F0 — install the vtable at 0x622B50 and forward to 0x4BA100.
class T4BA100 {
public:
    void Other_4BA100();
};

// 0x51E7F0's 0x1C entry object: the ctor (0x51E7F0) takes (char*, int), the
// accessor (matched 0x51EB90) fills four outputs from the +0x10 entry array at
// index 0, and the destructor (matched 0x51EAE0) releases the +0x0C/+0x08
// buffers.
#include "ui/T51E7F0Entry.hpp"

#include "ui/C_cluster_4B8B20.hpp"

#undef S16
#undef I32

#include "crt/win32_imports.hpp"

// 0x4B5F60 — char (slot +0x5C): type-ahead. Find the next line after the
// selection (else the first one before it) whose text starts with the
// character (case-insensitive), scroll it into view unless visible or the
// caret line already starts with it, and select it.
extern "C" int __cdecl toupper(int c);

// The +0x40 owner/notify target of a list: slot +0xC4 takes (list, 1, row, 0).
class T4B60B0Owner {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19();
    virtual void Vt_20(); virtual void Vt_21(); virtual void Vt_22(); virtual void Vt_23();
    virtual void Vt_24(); virtual void Vt_25(); virtual void Vt_26(); virtual void Vt_27();
    virtual void Vt_28(); virtual void Vt_29(); virtual void Vt_30(); virtual void Vt_31();
    virtual void Vt_32(); virtual void Vt_33(); virtual void Vt_34(); virtual void Vt_35();
    virtual void Vt_36(); virtual void Vt_37(); virtual void Vt_38(); virtual void Vt_39();
    virtual void Vt_40(); virtual void Vt_41(); virtual void Vt_42(); virtual void Vt_43();
    virtual void Vt_44(); virtual void Vt_45(); virtual void Vt_46(); virtual void Vt_47();
    virtual void Vt_48();
    virtual __int16 Vt_49(TListPanel* from, int a2, int row, int a4);  // +0xC4
};

// 0x4B60B0 — move the selected row (+0x104) by the low byte of a1: 1 = set to
// a2 (clamped to 0..+0xFC-1, scrolling the +0x100/+0x102 window into view),
// 2/3 = next/previous row, 4/5 = page down/up, 6/7 = home/end. The scroll
// itself goes through 0x4BBF20 with the same codes; then slot +0x20(1) and,
// when the row changed and is valid, the +0x40 owner's slot +0xC4, whose eax is
// returned on that path; otherwise the new row (`ret 0xc`). Matched with the
// 4/5 store duplicated in both arms and +0x40 read in the condition, not hoisted.
#define Owner40() (((T4B60B0Owner *)this->parent_40))
#undef Owner40

#include "ui/Tc4BD7A0.hpp"

// sub_4BD400 (VA 0x4BD400) - member: index of the +0xf8 list node whose +8
// dword equals the arg (following +0x24), or -1.

#undef Owner40

// 0x4B5950 — cluster reset: run the base 0x4B9F70 init, zero the +0xC4 and
// +0x1A8..+0x1C8 fields, write the 0x622B50 vtable pointer, set the +0xF2
// mode byte to 4, the +0x1B0 value to 0x32 and the +0x80/+0x188/+0x198/+0x19C/
// +0x1BC flags to 1, then return this. Matching needs the first 1-store ahead
// of the zero stores (VC6 then keeps 1 in ecx while 0 stays in eax).
MATCH_FUNC(0x4B5950)
C_cluster_443970* C_cluster_443970::Ctor_4B5950()
{
    this->Hook_4B9F70();
    field_1bc = 1;
    vtbl_0 = 0x622B50;
    field_c4 = 0;
    field_1ac = 0;
    field_1b4 = 0;
    field_1b8 = 0;
    field_1a8 = 0;
    field_1c0 = 0;
    field_1c4 = 0;
    field_1c8 = 0;
    field_f2 = 4;
    field_188 = 1;
    field_1b0 = 0x32;
    field_80 = 1;
    field_19c = 1;
    field_198 = 1;
    return this;
}

#pragma function(strcmp)
MATCH_FUNC(0x4B59D0)
TListPanel* TListPanel::D_4B59D0(int flags)
{
    (this)->Destroy_4B59F0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x4B59F0)
void TListPanel::Destroy_4B59F0()
{
    *(void**)this = (void*)0x622B50;
    ((T4BA100*)this)->Other_4BA100();
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x4B5A00)
void S4BSetBulk::SetInt_4B5A00(int v)
{
    *(int*)((char*)this + 0x1a8) = v;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5A10 — set the +0x19C display mode from the seven-case argument, forward
// all seven arguments to 0x4BBC20, then activate +0x198 once with 0x4BBD30.
MATCH_FUNC(0x4B5A10)
void TListPanel::SetBevel_4B5A10(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    switch (a1)
    {
    case 1:
    case 2:
    case 5:
        field_19c = 1;
        break;
    case 3:
    case 6:
        field_19c = 2;
        break;
    case 4:
    case 7:
        field_19c = 3;
        break;
    default:
        field_19c = 1;
        break;
    }
    SetBevel_4BBC20(a1, a2, a3, a4, a5, a6, a7);
    if (borderWidth_198 == 0)
    {
        borderWidth_198 = 1;
        UpdateScroll_4BBD30(1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5AB0 — tick gate: run the 0x4A1160 update, return 0 when both +0x1B4/
// +0x1B8 are clear or the unsigned elapsed time since +0x1AC is still below
// the +0x1B0 interval; on expiry record the current tick, then when +0x1B4 is
// set re-sync +0x104 from the +0x100 word and dispatch the 3-arg slot 3 call,
// otherwise re-sync from the +0x102 word and dispatch slot 2.
MATCH_FUNC(0x4B5AB0)
int TListPanel::Tick_4B5AB0()
{
    M_4A1160();
    if (autoScrollUp_1b4 == 0 && autoScrollDown_1b8 == 0)
        return 0;
    unsigned int now = (unsigned int)g_61C3C8();
    if ((now - (unsigned int)lastTick_1ac) < (unsigned int)tickInterval_1b0)
        return 0;
    lastTick_1ac = (int)now;
    if (autoScrollUp_1b4 != 0)
    {
        short v = topLine_100;
        if (curLine_104 != v)
            MoveSelection_4B60B0(1, v, 1);
        MoveSelection_4B60B0(3, 0, 1);
    }
    else
    {
        short v = bottomLine_102;
        if (curLine_104 != v)
            MoveSelection_4B60B0(1, v, 1);
        MoveSelection_4B60B0(2, 0, 1);
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5B60 — classify the high word of the second stack argument: a negative
// halfword forwards mode 2 to 0x4BBF20(2,0,1), a positive halfword forwards
// mode 3, and a zero halfword returns 0. Both nonzero paths return 1. The method
// keeps its three stack arguments (ret 0xC) and leaves ecx as this for the
// nested thiscall.
MATCH_FUNC(0x4B5B60)
int TListPanel::Wheel_4B5B60(int a1, int a2, int a3)
{
    __int16 hi = (__int16)((unsigned)a2 >> 16);
    if (hi < 0)
    {
        Scroll_4BBF20(2, 0, 1);
        return 1;
    }
    if (hi > 0)
    {
        Scroll_4BBF20(3, 0, 1);
        return 1;
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5BA0 — key/grid hit forwarding. When the +0x1A8 gate is zero return 0.
// Otherwise dispatch slot +0xCC (slot_051) with the first two stack arguments
// and return its zero unchanged on failure. On success compute the row through
// 0x4B5DD0(a2,a3) and, when the result is within the +0x100..+0x102 visible
// window, forward the same arguments to 0x4B5E30(a2,a3). Always return 1 on
// that path. The signature keeps its original four stack arguments so the tail
// is `ret 0x10`; the final two are unused.
MATCH_FUNC(0x4B5BA0)
int TListPanel::M_4B5BA0(int a2, int a3, int a4, int a5)
{
    if (timerGate_1a8 == 0)
        return 0;
    int result = Contains_CC(a2, a3);
    if (result == 0)
        return result;
    __int16 v7 = RowAt_4B5DD0(a2, a3);
    if (v7 >= topLine_100 && v7 <= bottomLine_102)
        SelectRowAt_4B5E30(a2, a3);
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5C10 — clear the object's transient state through the method at 0x4A1C70,
// then forward the first two of its four stack arguments to the row helper
// 0x4B5E30(a2,a3) and return 1. The two trailing arguments are unused but kept
// so the tail remains `ret 0x10`.
MATCH_FUNC(0x4B5C10)
int TListPanel::LeftDown_4B5C10(int a2, int a3, int a4, int a5)
{
    CaptureMouse_4A1C70();
    SelectRowAt_4B5E30(a2, a3);
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5C40 — mouse move while held: inside the list select the row under the
// point; above/below it arm the auto-scroll one-shot (+0x1B4 up / +0x1B8
// down) with the tick base backdated by +0x1B0.
MATCH_FUNC(0x4B5C40)
int TListPanel::MouseMove_4B5C40(int x, int y, int ctrl, int shift)
{
    if (y >= y_10 && y < height_18 + y_10)
    {
        autoScrollUp_1b4 = 0;
        autoScrollDown_1b8 = 0;
        SelectRowAt_4B5E30(x, y);
        return 1;
    }
    if (y < y_10)
    {
        autoScrollDown_1b8 = 0;
        if (autoScrollUp_1b4 == 0)
        {
            autoScrollUp_1b4 = 1;
            lastTick_1ac = timeGetTime() - tickInterval_1b0;
        }
        return 1;
    }
    if (y > height_18 + y_10 - 1)
    {
        autoScrollUp_1b4 = 0;
        if (autoScrollDown_1b8 == 0)
        {
            autoScrollDown_1b8 = 1;
            lastTick_1ac = timeGetTime() - tickInterval_1b0;
        }
        return 1;
    }
    autoScrollUp_1b4 = 0;
    autoScrollDown_1b8 = 0;
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5D10 — mouse up: release capture, stop auto-scroll, notify the parent
// (code 2) with the selected row.
MATCH_FUNC(0x4B5D10)
int TListPanel::MouseUp_4B5D10(int x, int y, int ctrl, int shift)
{
    Hook_4A1CD0();
    autoScrollUp_1b4 = 0;
    autoScrollDown_1b8 = 0;
    if (parent_40 != 0 && curLine_104 > -1 && curLine_104 < lineCount_fc)
        parent_40->Notify_C4(this, 2, curLine_104, 1);
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5D60 — double click: select the row under the point; when it was
// already selected, notify the parent (code 3).
MATCH_FUNC(0x4B5D60)
int TListPanel::DblClick_4B5D60(int x, int y, int ctrl, int shift)
{
    short row = RowAt_4B5DD0(x, y);
    if (row == -1)
        return 0;
    SelectRowAt_4B5E30(x, y);
    if (curLine_104 == row && parent_40 != 0 && curLine_104 > -1 && curLine_104 < lineCount_fc)
        parent_40->Notify_C4(this, 3, curLine_104, 0);
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5DD0 — compute the visible row from the third stack argument. The stride
// at +0x158 is enlarged by 2*(+0x19C)-1 when the +0x19C mode is set; the
// quotient of (a3 - +0x198 - +0x10 - +0x19C) by that stride is added to the
// +0x100 short row base. The +0x11C slot (slot_071) is then dispatched with the
// row and its returned pointer's first byte tested: nonzero returns the row,
// otherwise -1. Eight stack bytes are released (`ret 8`).
MATCH_FUNC(0x4B5DD0)
__int16 TListPanel::RowAt_4B5DD0(int a2, int a3)
{
    int v3 = this->field_19c;
    int v4;
    if (v3 == 0)
        v4 = this->field_158;
    else
        v4 = this->field_158 + 2 * v3 - 1;
    int v5 = this->topLine_100
        + (a3 - this->borderWidth_198 - this->y_10 - v3) / v4;
    if (*GetLineText_11C(v5) == 0)
        return -1;
    return (__int16)v5;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5E30 — re-run the row helper 0x4B5DD0(a2,a3) and, when the result is not
// -1, forward 0x4B60B0(1, result, 1) and return its value; on the -1 path return
// the row result unchanged. Releases eight stack bytes (`ret 8`).
MATCH_FUNC(0x4B5E30)
__int16 TListPanel::SelectRowAt_4B5E30(int a2, int a3)
{
    __int16 result = RowAt_4B5DD0(a2, a3);
    if (result != -1)
        result = MoveSelection_4B60B0(1, result, 1);
    return result;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B5E60 — key handler: arrows/Page/Home/End move the selection through
// 0x4B60B0 (notify code 2 on change); Enter notifies code 3.
MATCH_FUNC(0x4B5E60)
int TListPanel::Key_4B5E60(unsigned key, int a2, int alt, int ctrl, int shift)
{
    short old = curLine_104;
    switch (key)
    {
    case 0x28:
        MoveSelection_4B60B0(2, 0, 1);
        break;
    case 0x26:
        MoveSelection_4B60B0(3, 0, 1);
        break;
    case 0x22:
        MoveSelection_4B60B0(4, 0, 1);
        break;
    case 0x21:
        MoveSelection_4B60B0(5, 0, 1);
        break;
    case 0x24:
        MoveSelection_4B60B0(6, 0, 1);
        break;
    case 0x23:
        MoveSelection_4B60B0(7, 0, 1);
        break;
    case 0xD:
        if (parent_40 != 0 && old > -1 && old < lineCount_fc)
            parent_40->Notify_C4(this, 3, old, 0);
        return 1;
    default:
        return 0;
    }
    if (curLine_104 != old)
        parent_40->Notify_C4(this, 2, curLine_104, 2);
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x4B5F60)
int TListPanel::Char_4B5F60(int ch, int count)
{
    int up = toupper(ch);
    int i = 0;
    int n;
    for (n = lines_f8; n; n = *(int*)(n + 0x24), i++)
    {
        if (i > curLine_104 && toupper(**(char**)n) == up)
        {
            if (i < topLine_100 || i > bottomLine_102)
            {
                char* p = (char*)GetCurLineValue_4BD490();
                if (p == 0 || toupper(*p) != up)
                    Scroll_4BBF20(1, i, 1);
            }
            MoveSelection_4B60B0(1, i, 1);
            return 1;
        }
    }
    if (curLine_104 <= 0)
        return 0;
    i = 0;
    for (n = lines_f8; n; )
    {
        if (toupper(**(char**)n) == up)
        {
            if (i < topLine_100 || i > bottomLine_102)
            {
                char* p = (char*)GetCurLineValue_4BD490();
                if (p == 0 || toupper(*p) != up)
                    Scroll_4BBF20(1, i, 1);
            }
            MoveSelection_4B60B0(1, i, 1);
            return 1;
        }
        i++;
        if (i >= curLine_104)
            return 0;
        n = *(int*)(n + 0x24);
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4B6090 — four-argument forwarder to the row/scroll dispatcher 4BC0B0.
MATCH_FUNC(0x4B6090)
int TListPanel::Notify_4B6090(int a1, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    return Notify_4BC0B0(a1, a2, a3, a4);
#endif
}
#pragma intrinsic(strcmp)

#define Owner40() (((T4B60B0Owner *)this->parent_40))
#pragma function(strcmp)
MATCH_FUNC(0x4B60B0)
__int16 TListPanel::MoveSelection_4B60B0(int a1, short a2, int a3)
{
    short old = curLine_104;
    switch (a1 & 0xff)
    {
    case 1:
        curLine_104 = a2;
        if (a2 < 0)
            curLine_104 = 0;
        else if (a2 > lineCount_fc - 1)
            curLine_104 = lineCount_fc - 1;
        if (curLine_104 < topLine_100)
            Scroll_4BBF20(1, curLine_104, a3);
        else if (curLine_104 > bottomLine_102)
            Scroll_4BBF20(0, curLine_104 - bottomLine_102, a3);
        break;
    case 2:
        if (curLine_104 < topLine_100 || curLine_104 > bottomLine_102)
            curLine_104 = bottomLine_102;
        if (curLine_104 < bottomLine_102)
            curLine_104++;
        else if (curLine_104 < lineCount_fc - 1) {
            curLine_104++;
            Scroll_4BBF20(2, 0, a3);
        }
        break;
    case 3:
        if (curLine_104 < topLine_100 || curLine_104 > bottomLine_102)
            curLine_104 = topLine_100;
        if (curLine_104 > topLine_100)
            curLine_104--;
        else if (curLine_104 > 0) {
            curLine_104--;
            Scroll_4BBF20(3, 0, a3);
        }
        break;
    case 4:
        if (curLine_104 < topLine_100 || curLine_104 > bottomLine_102)
            curLine_104 = bottomLine_102;
        if (curLine_104 == bottomLine_102) {
            Scroll_4BBF20(4, 0, a3);
            curLine_104 = bottomLine_102;
        } else
            curLine_104 = bottomLine_102;
        break;
    case 5:
        if (curLine_104 < topLine_100 || curLine_104 > bottomLine_102)
            curLine_104 = topLine_100;
        if (curLine_104 == topLine_100) {
            Scroll_4BBF20(5, 0, a3);
            curLine_104 = topLine_100;
        } else
            curLine_104 = topLine_100;
        break;
    case 6:
        Scroll_4BBF20(6, 0, a3);
        curLine_104 = topLine_100;
        break;
    case 7:
        Scroll_4BBF20(7, 0, a3);
        curLine_104 = bottomLine_102;
        break;
    }
    SetRedraw_20(1);
    short cur = curLine_104;
    if (cur != old && Owner40() && cur > -1 && cur < lineCount_fc)
        return Owner40()->Vt_49(this, 1, cur, 0);
    return cur;
}
#undef Owner40
#pragma intrinsic(strcmp)

MATCH_FUNC(0x4B6330)
void TListPanel::Draw_4B6330()
{
    int i = 0;
    need_redraw_38 = 0;
    if (render_area_20 == 0 || visible_70 == 0 || active_6c == 0)
        return;
    ((TTextPanel*)this)->DrawBackground_4BC360();
    BeginDraw_28(i);
    int dc = render_area_20->GetDC_45FE50("pnl_lst::draw");
    if (dc != 0)
    {
        cv_61c06c(dc, clip_rgn_8c);
        int saved = cv_61C038((void*)dc, font_108);
        cv_61C074(dc, 1);
        short bx = topLine_100;
        while (bx <= bottomLine_102)
        {
            if ((have_focus_78 != 0 || mouse_captured_68 != 0 || alwaysHighlight_1c8 != 0)
                && topLine_100 + (short)i == curLine_104)
                DrawRow_114(dc, i, bx, 1);
            else
                DrawRow_114(dc, i, bx, 0);
            bx++;
            i++;
        }
        cv_61C038((void*)dc, saved);
        cv_61c06c(dc, 0);
        render_area_20->ReleaseDC_45FEA0("pnl_lst::draw");
    }
    if (field_1c0 != 0)
    {
        int locked = 0;
        short row = topLine_100;
        short n = 0;
        for (; row <= bottomLine_102; row++, n++)
        {
            if (*GetLineText_11C(row) != 0)
                continue;
            if (!locked)
            {
                if (!render_area_20->Lock_45FD90("pnl_lst::draw", 1))
                    goto done;
                locked = 1;
            }
            int h = field_158;
            if (field_19c > 0)
                h += field_19c * 2 - 1;
            int x = x_0c + 4;
            int y = n * h + borderWidth_198 + h / 2 + y_10 + field_19c - 4;
            int len = width_14 - 8;
            render_area_20->HLine_461370(x, y, len, separatorColor_1c4);
            y++;
            render_area_20->HLine_461370(x, y, len, separatorColor_1c4);
        }
        if (locked)
            render_area_20->Unlock_45FE10("pnl_lst::draw");
    }
done:
    ((TTextPanel*)this)->DrawBorder_4BC560();
    DrawHighlightBar_4B6560();
    EndDraw_2C();
}

// 0x4B6560 — pnl_lst::draw_highlight: when enabled (+0x1BC) and the current
// row (+0x104) is visible (+0x100..+0x102), measure its rect through 0x4BCBC0
// on a DC, then lock the draw area and frame the row (inset by +0x198
// horizontally, grown by +0x19C vertically) in the +0x188 style with the
// +0x18C..+0x191 colours, the pnl_txt border styles inverted (sunken).
// Matched with the body inside `if (enabled && visible) { ... Unlock; }` and
// every case `break`ing to the one Unlock: the per-case Unlock + pops in the
// original are dupB copies of that 20-byte exit block, so ebp/edi are saved
// only inside the if (late push).
MATCH_FUNC(0x4B6560)
void TListPanel::DrawHighlightBar_4B6560()
{
    int rect[4];
    if (drawHighlight_1bc && curLine_104 >= topLine_100 && curLine_104 <= bottomLine_102)
    {
        int dc = render_area_20->GetDC_45FE50("pnl_lst::draw_highlight_bar");
        if (dc)
        {
            MeasureRow_4BCBC0(dc, curLine_104 - topLine_100, curLine_104, rect, 0, 0);
            render_area_20->ReleaseDC_45FEA0("pnl_lst::draw_highlight_bar");
            if (render_area_20->Lock_45FD90("pnl_lst::draw_highlight_bar", 1))
            {
                int x0 = x_0c + borderWidth_198;
                int x1 = width_14 - borderWidth_198 + x_0c - 1;
                int y0 = rect[1] - field_19c;
                int y1 = field_19c + rect[3];
                switch (bevelType_188)
                {
                case 0:
                case 1:
                    render_area_20->FrameRect_461130(x0, y0, x1, y1, 0xff);
                    break;
                case 5:
                    render_area_20->Bevel2_461590(x0, y0, x1, y1, bevelColor5_191, bevelColor0_18c);
                    break;
                case 6:
                    render_area_20->Bevel4_461640(x0, y0, x1, y1, bevelColor5_191, bevelColor4_190, bevelColor1_18d, bevelColor0_18c);
                    break;
                case 7:
                    render_area_20->Bevel6_461760(x0, y0, x1, y1, bevelColor5_191, bevelColor4_190, bevelColor3_18f, bevelColor2_18e,
                                            bevelColor1_18d, bevelColor0_18c);
                    break;
                case 2:
                    render_area_20->Bevel2_461590(x0, y0, x1, y1, bevelColor0_18c, bevelColor5_191);
                    break;
                case 3:
                    render_area_20->Bevel4_461640(x0, y0, x1, y1, bevelColor0_18c, bevelColor1_18d, bevelColor4_190, bevelColor5_191);
                    break;
                case 4:
                    render_area_20->Bevel6_461760(x0, y0, x1, y1, bevelColor0_18c, bevelColor1_18d, bevelColor2_18e, bevelColor3_18f,
                                            bevelColor4_190, bevelColor5_191);
                    break;
                }
            }
        }
        render_area_20->Unlock_45FE10("pnl_lst::draw_highlight_bar");
    }
}

MATCH_FUNC(0x4B67D0)
void S4BSetBulk::SetInt_4B67D0(int v)
{
    *(int*)((char*)this + 0x1bc) = v;
}

MATCH_FUNC(0x4B67E0)
int S4BGetBulk::Get_4B67E0()
{
    return *(int*)((char*)this + 0x1bc);
}

// 0x4B67F0 — focus (slot +0xD0): base focus, then tell the parent (code 1)
// the selected row when focused.
MATCH_FUNC(0x4B67F0)
void TListPanel::Focus_4B67F0(int on)
{
    Focus_4A1E20(on);
    if (have_focus_78 != 0 && parent_40 != 0 && curLine_104 > -1 && curLine_104 < lineCount_fc)
        parent_40->Notify_C4(this, 1, curLine_104, 0);
}

MATCH_FUNC(0x4B6840)
int TListPanel::HasValue_4B6840(int v)
{
    return sub_4BCF50(v) >= 0;
}

#pragma function(strcmp)
MATCH_FUNC(0x4B6860)
void TListPanel::SetSeparator_4B6860(int a, unsigned char b)
{
    field_1c0 = a;
    separatorColor_1c4 = b;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x4B6880)
void S4BSetBulk::SetInt_4B6880(int v)
{
    *(int*)((char*)this + 0x1c8) = v;
}
#pragma intrinsic(strcmp)

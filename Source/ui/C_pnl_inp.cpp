#include "C_pnl_inp.hpp"

extern void __cdecl Free_5F90B0(void* p);
extern void __cdecl sub_5F90B0(void* p);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);

extern unsigned char g_73e355;
extern void (__stdcall *g_61C318)(int a1, char* a2);
extern "C" char* __cdecl Hook_5FCB40(char* dst, char* src, int n);

#include "ui/T51E7F0Entry.hpp"

#include "ui/S5C07A0.hpp"

class Td4b4630 {
public:
    void Other_4b4630();
};

// 0x4BA580 — classify a string's first byte: 2 when the 0x61C0D0 predicate
// accepts it, 1 in the 0xA1..0xDF range, otherwise 0.
extern int (__stdcall *g_pfn_61c0d0)(char a1);


#include "ui/C_pnl_inp_views.hpp"   // T4BD6A0Registry / TPnlInpParent49F620
extern int (__stdcall *g_61C038)(void* a1, int a2);

#ifndef MATCHED_NATIVE
// 0x4B4570 — pnl_inp constructor: pnl_txt ctor 0x4B9F70, caret blink time,
// empty text state, then the 0x622A28 vtable word, panel kind 7 and +0x124 = 5.
// The class name carries the address for the ctor symbol.
extern "C" __declspec(dllimport) unsigned int __stdcall GetCaretBlinkTime();
class C_pnl_inp_4B4570 : public C_pnl_txt_4B9F70 {
public:
    unsigned char field_1a8;      // +0x1A8
    char pad_1a9[0x1ac - 0x1a9];
    unsigned int field_1ac;       // +0x1AC
    int field_1b0;                // +0x1B0
    int field_1b4;                // +0x1B4
    int field_1b8;                // +0x1B8
    int field_1bc;                // +0x1BC
    int field_1c0;                // +0x1C0
    int field_1c4;                // +0x1C4
    int field_1c8;                // +0x1C8
    short field_1cc;              // +0x1CC
    short field_1ce;              // +0x1CE
    int field_1d0;                // +0x1D0
    short field_1d4;              // +0x1D4
    C_pnl_inp_4B4570();
};
MATCH_FUNC(0x4B4570)
C_pnl_inp_4B4570::C_pnl_inp_4B4570()
{
    field_1a8 = 0;
    field_1ac = GetCaretBlinkTime();
    field_1b4 = 1;
    field_1d0 = 1;
    handle_mouse_80 = 1;
    field_188 = 1;
    field_1b0 = 0;
    field_1b8 = 0;
    field_1c0 = 0;
    field_1c4 = 0;
    field_1c8 = 0;
    field_1cc = 0;
    field_1ce = 0;
    field_1d4 = 0;
    this->field_00 = 0x622A28;
    panel_type_f2 = 7;
    field_124 = 5;
}
#endif

MATCH_FUNC(0x4B4610)
TInputPanel* TInputPanel::D_4B4610(int flags)
{
    ((Td4b4630*)this)->Other_4b4630();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4B4630 — pnl_inp destructor: reinstall the 0x622A28 vtable, free both text
// buffers (+0x1C4/+0x1C8), clear the current-buffer pointer, re-enable the
// mouse (+0x80 = 1), then the pnl_txt dtor 0x4BA100 (shadow base B4B4630).
#ifndef MATCHED_NATIVE
class B4B4630 {
public:
    virtual void vslot_00(int a1);
    ~B4B4630();                   // 0x4BA100
    char pad_04[0x80 - 4];
    int field_80;                 // +0x80 mouse enable
    char pad_84[0x1c0 - 0x84];
};
class C_pnl_inp_4B4630 : public B4B4630 {
public:
    char* field_1c0;              // +0x1C0
    char* field_1c4;              // +0x1C4
    char* field_1c8;              // +0x1C8
    virtual void vslot_00(int a1);
    ~C_pnl_inp_4B4630();
};
MATCH_FUNC(0x4B4630)
C_pnl_inp_4B4630::~C_pnl_inp_4B4630()
{
    if (field_1c4)
    {
        sub_5F90B0(field_1c4);
        field_1c4 = 0;
    }
    if (field_1c8)
    {
        sub_5F90B0(field_1c8);
        field_1c8 = 0;
    }
    field_1c0 = 0;
    field_80 = 1;
}
#endif

#include "sim/C_cluster_520720.hpp"
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) int __stdcall MessageBeep(unsigned int type);
extern "C" __declspec(dllimport) int __stdcall IsClipboardFormatAvailable(unsigned int fmt);
extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void* hwnd);
extern "C" __declspec(dllimport) void* __stdcall GetClipboardData(unsigned int fmt);
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* h);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* h);
extern "C" char* __cdecl Mbsnbcpy_5FF645(char* dst, const char* src, unsigned int n);
extern "C" char* __cdecl Mbsninc_5FD7A5(const char* p, unsigned int n);
extern "C" char* __cdecl Mbsdec_5FF5FD(const char* start, const char* p);
extern "C" unsigned int __cdecl Mbslen_5FF6C5(const char* s);
extern "C" char* __cdecl Mbsinc_5FF5E6(const char* p);
extern "C" int __cdecl Mbscmp_5FF55F(const char* a, const char* b);
extern "C" char* __cdecl Mbschr_5FF4EC(const char* s, unsigned int c);
extern char s_10_653700[];                                  // "10"
#include "ui/C_pnl_txt.hpp"

// 0x4B46C0 — set the input panel up: the pnl_txt setup 0x4BA310 (a1..a14, the
// line count is 0 in mode 7, else maxlen), then record the a15 flag and mode,
// stamp the edit time when +0x78 is set, keep the "full" sound only with a
// maxlen, pick the mode-7 (3,1 + 0x4BBA20(1)) or default (0,5) text style,
// allocate the two 2*maxlen+1 text buffers, apply a18 through slot +0x124,
// record maxlen and refresh the line view (0x4B5690). 1 on success.
MATCH_FUNC(0x4B46C0)
int TInputPanel::Setup_4B46C0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                            int a8, int a9, int a10, int a11, int a12, int a13, int a14,
                            unsigned char a15, short maxlen, C_cluster_520720* sound,
                            int a18, int mode)
{
    if (!SetupColor16_4BA310(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14,
                  mode == 7 ? 0 : maxlen, 0))
        return 0;
    field_1a8 = a15;
    inputMode_1bc = mode;
    if (have_focus_78)
    {
        edited_1b4 = 1;
        editTime_1b0 = timeGetTime();
    }
    if (maxlen)
        fullSound_1b8 = sound;
    else
        fullSound_1b8 = 0;
    if (inputMode_1bc == 7)
    {
        SetAlign_4BB9E0(3, 1);
        M_4BBA20(1);
    }
    else
        SetAlign_4BB9E0(0, 5);
    textA_1c4 = (char*)sub_5F8FF0(maxlen * 2 + 1, 1);
    if (!textA_1c4)
        return 0;
    textB_1c8 = (char*)sub_5F8FF0(maxlen * 2 + 1, 1);
    if (!textB_1c8)
        return 0;
    text_1c0 = textA_1c4;
    SetText_124(a18);
    maxLen_1ce = maxlen;
    ResyncLines_4B5690();
    return 1;
}

// 0x4B4820 — focus (slot +0xD0): base focus, then restart the caret blink.
MATCH_FUNC(0x4B4820)
void TInputPanel::Focus_4B4820(int on)
{
    Focus_4A1E20(on);
    if (have_focus_78)
    {
        edited_1b4 = 1;
        editTime_1b0 = timeGetTime();
    }
}

// 0x4B4850 — tick: toggle the caret every +0x1AC ms while focused, then the
// base hold-repeat tick 0x4A1160.
MATCH_FUNC(0x4B4850)
int TInputPanel::Tick_4B4850()
{
    if (have_focus_78)
    {
        if (timeGetTime() - editTime_1b0 >= blinkInterval_1ac)
        {
            edited_1b4 = edited_1b4 == 0;
            SetRedraw_20(1);
            editTime_1b0 = timeGetTime();
        }
    }
    return M_4A1160();
}

// 0x4B48B0 — char input (slot +0x5C): ignore control characters; insert the
// character `count` times (at least once), filtered per input mode: 8 = two
// digits or "10", 1..3 = numbers (sign unless 3, a '.' only in mode 1), 4/5 =
// file names (a single '.' in mode 4), 6 = paths (':' as the second char).
// A refused character plays the "full" sound (else MessageBeep).
MATCH_FUNC(0x4B48B0)
int TInputPanel::Char_4B48B0(int ch, short count)
{
    if (ch == 8 || ch == 9 || ch == 10 || ch == 13 || ch == 27 || ch < 27)
        return 1;
    if (count == 0)
        count = 1;
    short i = 0;
    if (count <= 0)
        return 1;
    for (;;)
    {
        switch (inputMode_1bc)
        {
        case 8:
            if (Mbslen_5FF6C5(GetCurLineValue_4BD490()) < 2 && ch >= '0' && ch <= '9')
                break;
            if (Mbslen_5FF6C5(GetCurLineValue_4BD490()) != 2 || ch != '0')
                goto reject;
            if (Mbscmp_5FF55F(s_10_653700, GetCurLineValue_4BD490()) != 0)
                goto reject;
            break;
        case 1:
        case 2:
        case 3:
            if (ch >= '0' && ch <= '9')
                break;
            if (ch == '-')
            {
                if (*text_1c0 != 0 || inputMode_1bc == 3)
                    goto reject;
                break;
            }
            if (ch != '.')
                goto reject;
            if (Mbschr_5FF4EC(text_1c0, ch) == 0 || inputMode_1bc != 1)
                goto reject;
            break;
        case 4:
        case 5:
            if (ch == '.')
            {
                if (inputMode_1bc != 4 || Mbschr_5FF4EC(text_1c0, ch) != 0)
                    goto reject;
                break;
            }
            if (ch == '\\' || ch == ':' || ch == '/' || ch == '"' || ch == '*' ||
                ch == '?' || ch == '>' || ch == '<' || ch == '|')
                goto reject;
            break;
        case 6:
            if (ch == ':')
            {
                if (textLen_1cc != 1)
                    goto reject6;
                break;
            }
            if (ch == '/' || ch == '"' || ch == '*' || ch == '?' || ch == '>' ||
                ch == '<' || ch == '|')
                goto reject6;
            break;
        }
        if (!InsertChar_4B5210(ch))
            return 1;
        i++;
        if (i >= count)
            return 1;
        continue;
    reject:
        if (fullSound_1b8)
        {
            fullSound_1b8->Play_520A80(1);
            return 1;
        }
        MessageBeep(0xffffffff);
        return 1;
    reject6:
        if (fullSound_1b8)
        {
            fullSound_1b8->Play_520A80(1);
            return 1;
        }
        MessageBeep(0xffffffff);
        return 1;
    }
    return 1;
}

// 0x4B4B00 — key handler (slot +0xBC): caret movement over the text lines
// (Left/Right/Up/Down, Home/End with Ctrl for the whole text, PgUp/PgDn by a
// visible page, scrolling through 0x4BBF20 at the edge), Delete, Backspace,
// Shift+Ins / Ctrl+V paste, Ins toggles the insert mode (+0x1D0), Enter inserts
// a newline in mode 7 else notifies the parent (code 0), Esc notifies code 1.
// Returns 0 only for unhandled keys. Matched with the End case's Ctrl arm
// ending in its own redraw/return (one extra round-robin pick), PgUp/PgDn
// keeping the first/last visible line in a local across the scroll call.
MATCH_FUNC(0x4B4B00)
int TInputPanel::Key_4B4B00(unsigned key, int a5, int alt, int ctrl, int shift)
{
    switch (key)
    {
    case 0x25:
        if (field_fc < 1)
            return 1;
        if (caretColumn_106 > 0)
            caretColumn_106--;
        else
        {
            if (caretLine_104 <= 0)
                return 1;
            caretLine_104--;
            caretColumn_106 = Mbslen_5FF6C5(GetLineText_11C(caretLine_104));
        }
        CaretFromLine_4B56F0();
        SetRedraw_20(1);
        return 1;
    case 0x27:
    {
        if (field_fc < 1)
            return 1;
        short col = caretColumn_106;
        if (col < (short)Mbslen_5FF6C5(GetLineText_11C(caretLine_104)))
        {
            caretColumn_106 = col + 1;
            CaretFromLine_4B56F0();
            SetRedraw_20(1);
        }
        else if (caretLine_104 < field_fc - 1)
        {
            caretLine_104++;
            caretColumn_106 = 0;
            CaretFromLine_4B56F0();
            SetRedraw_20(1);
        }
        return 1;
    }
    case 0x26:
        if (field_fc < 1)
            return 1;
        if (caretLine_104 <= 0)
            return 1;
        caretLine_104--;
        if (caretColumn_106 > (short)Mbslen_5FF6C5(GetLineText_11C(caretLine_104)))
            caretColumn_106 = Mbslen_5FF6C5(GetLineText_11C(caretLine_104));
        CaretFromLine_4B56F0();
        SetRedraw_20(1);
        return 1;
    case 0x28:
        if (field_fc < 1)
            return 1;
        if (caretLine_104 >= field_fc - 1)
            return 1;
        caretLine_104++;
        if (caretColumn_106 > (short)Mbslen_5FF6C5(GetLineText_11C(caretLine_104)))
            caretColumn_106 = Mbslen_5FF6C5(GetLineText_11C(caretLine_104));
        CaretFromLine_4B56F0();
        SetRedraw_20(1);
        return 1;
    case 0x24:
        if (field_fc < 1)
            return 1;
        if (ctrl)
        {
            if (caretColumn_106 == 0 && caretLine_104 == 0)
                return 1;
            caretColumn_106 = 0;
            caretLine_104 = 0;
            CaretFromLine_4B56F0();
            SetRedraw_20(1);
            return 1;
        }
        if (caretColumn_106 == 0)
            return 1;
        caretColumn_106 = 0;
        SetRedraw_20(1);
        CaretFromLine_4B56F0();
        return 1;
    case 0x23:
        if (field_fc < 1)
            return 1;
        if (ctrl)
        {
            if (caretLine_104 == field_fc - 1
                && caretColumn_106 == (short)Mbslen_5FF6C5(GetLineText_11C(caretLine_104)))
                return 1;
            caretLine_104 = field_fc - 1;
            caretColumn_106 = Mbslen_5FF6C5(GetLineText_11C(caretLine_104));
            SetRedraw_20(1);
            CaretFromLine_4B56F0();
            return 1;
        }
        if (caretColumn_106 == (short)Mbslen_5FF6C5(GetLineText_11C(caretLine_104)))
            return 1;
        caretColumn_106 = Mbslen_5FF6C5(GetLineText_11C(caretLine_104));
        SetRedraw_20(1);
        CaretFromLine_4B56F0();
        return 1;
    case 0x21:
    {
        if (field_fc < 1)
            return 1;
        short cur = caretLine_104;
        if (cur <= 0)
            return 1;
        short top = topLine_100;
        if (cur < top || cur > bottomLine_102)
            caretLine_104 = top;
        if (caretLine_104 == top)
        {
            Scroll_4BBF20(5, 0, 1);
            top = topLine_100;
        }
        caretLine_104 = top;
        if (caretColumn_106 > (short)Mbslen_5FF6C5(GetLineText_11C(caretLine_104)))
            caretColumn_106 = Mbslen_5FF6C5(GetLineText_11C(caretLine_104));
        CaretFromLine_4B56F0();
        SetRedraw_20(1);
        return 1;
    }
    case 0x22:
        if (field_fc < 1)
            return 1;
        if (caretLine_104 < field_fc - 1)
        {
            if (caretLine_104 < topLine_100 || caretLine_104 > bottomLine_102)
                caretLine_104 = bottomLine_102;
            short bot = bottomLine_102;
            if (caretLine_104 == bot)
            {
                Scroll_4BBF20(4, 0, 1);
                bot = bottomLine_102;
            }
            caretLine_104 = bot;
            if (caretColumn_106 > (short)Mbslen_5FF6C5(GetLineText_11C(caretLine_104)))
                caretColumn_106 = Mbslen_5FF6C5(GetLineText_11C(caretLine_104));
            CaretFromLine_4B56F0();
            SetRedraw_20(1);
        }
        return 1;
    case 0x2e:
        DeleteChar_4B5320();
        return 1;
    case 0x2d:
        if (shift)
        {
            Paste_4B54D0();
            return 1;
        }
        if (!ctrl)
            insertMode_1d0 = insertMode_1d0 == 0;
        return 1;
    case 8:
        Backspace_4B54B0();
        return 1;
    case 0xd:
        if (inputMode_1bc == 7)
        {
            InsertChar_4B5210(10);
            return 1;
        }
        if (parent_40)
            parent_40->Notify_C4(this, 0, 0, 0);
        return 1;
    case 0x1b:
        if (parent_40)
            parent_40->Notify_C4(this, 1, 0, 0);
        return 1;
    case 0x56:
        if (ctrl)
        {
            Paste_4B54D0();
            return 1;
        }
        break;
    }
    return 0;
}

// 0x4B5190 — set text (slot +0x124): copy (or clear) into the current
// buffer, reset length/caret/view, put the caret at the end unless mode 7,
// refresh the line view.
#pragma function(strcpy)
MATCH_FUNC(0x4B5190)
void TInputPanel::SetText_4B5190(char* text)
{
    if (text_1c0)
    {
        if (text == 0)
            *text_1c0 = 0;
        else
            strcpy(text_1c0, text);
        short len = Mbslen_5FF6C5(text_1c0);
        textLen_1cc = len;
        caret_1d4 = 0;
        caretLine_104 = 0;
        caretColumn_106 = 0;
        if (inputMode_1bc != 7 && len > 0)
        {
            caret_1d4 = len;
            caretColumn_106 = len;
        }
        ResyncLines_4B5690();
    }
}
#pragma intrinsic(strcpy)

// 0x4B5040 — draw (slot +0x30): pnl_txt draw, then the blinking caret: when
// focused, blink-on and the caret line visible, measure the line up to the
// caret (0x4BCBC0, font +0x108) and draw a two-pixel vertical bar in the
// +0x1A8 colour.
MATCH_FUNC(0x4B5040)
void TInputPanel::Draw_4B5040()
{
    int w;
    int rect[4];
    ((TTextPanel*)this)->draw_4BC260();
    if (render_area_20 && visible_70 && active_6c && have_focus_78 && edited_1b4
        && caretLine_104 >= topLine_100 && caretLine_104 <= bottomLine_102)
    {
        BeginDraw_28(0);
        int dc = render_area_20->GetDC_45FE50(0x653714);
        if (dc)
        {
            int (__stdcall *fn)(void*, int) = g_61C038;
            int old = fn((void*)dc, (int)&font_108);
            MeasureRow_4BCBC0(dc, caretLine_104 - topLine_100, caretLine_104, rect, (int)&w, 0);
            fn((void*)dc, old);
            render_area_20->ReleaseDC_45FEA0(0x653714);
            if (render_area_20->Lock_45FD90(0x653714, 1))
            {
                int x = rect[0] + w;
                int y = rect[1];
                int len = rect[3] - y + 1;
                if (x < rect_r_98)
                {
                    render_area_20->VLine_461400(x, y, len, field_1a8);
                    render_area_20->VLine_461400(x + 1, y, len, field_1a8);
                }
                render_area_20->Unlock_45FE10(0x653714);
            }
        }
        EndDraw_2C();
    }
}

// 0x4B5210 — insert one character at the caret: refuse (sound or MessageBeep,
// 0) when full; otherwise rebuild the text into the other buffer as
// prefix + ch + rest, advance length and caret, refresh the line view and
// caret line (0x4B5690, 0x4B5810) and stamp the edit time. 1 on success.
MATCH_FUNC(0x4B5210)
int TInputPanel::InsertChar_4B5210(char ch)
{
    if (textLen_1cc >= maxLen_1ce)
    {
        if (fullSound_1b8)
        {
            fullSound_1b8->Play_520A80(1);
            return 0;
        }
        MessageBeep(0xffffffff);
        return 0;
    }
    char* src;
    char* dst = textA_1c4;
    if (text_1c0 == dst)
    {
        src = dst;
        dst = textB_1c8;
    }
    else
        src = textB_1c8;
    text_1c0 = dst;
    *dst = 0;
    if (caret_1d4 > 0)
    {
        Mbsnbcpy_5FF645(dst, src, caret_1d4);
        src = Mbsninc_5FD7A5(src, caret_1d4);
        dst = Mbsninc_5FD7A5(dst, caret_1d4);
    }
    Mbsnbcpy_5FF645(dst, &ch, 1);
    char* rest = Mbsinc_5FF5E6(dst);
    Mbsnbcpy_5FF645(rest, src, textLen_1cc - caret_1d4 + 1);
    textLen_1cc++;
    caret_1d4++;
    ResyncLines_4B5690();
    LineFromCaret_4B5810();
    edited_1b4 = 1;
    editTime_1b0 = timeGetTime();
    return 1;
}

// 0x4B5320 — delete the character at the caret (a CR/LF pair as one; a LF
// preceded by CR also removes the CR and steps the caret back). 0 when the
// caret is at the end.
// WIP: register allocation only: the original keeps the old-buffer start
// (src) in ebx and the moving pointer (s) in ebp, ours swaps them (one byte
// longer through [ebp] addressing); reusing src/s for prev, declaration order
// and an 8-round permute.py climb did not move it.
// W4-04 ralog: s (prio 59) is coloured before src (56) and takes ebx. A
// `src = field_1c8;` default before the `== dst` test flips them (src ebx) but
// then the selection is no longer the original's if/else (27 lines); a single
// `char c = *s;` read (as the orig `mov al,[ebp]`) leaves both prios as is.
// W5-06: `src = Mbsdec(src, s)` (src reused as prev) keeps 36 lines; prev is
// coalesced into the dead register either way.
// W8-6: `src < s` (21, wrong cmp order), s/d defaults in an else arm (35),
// src reused as prev (22: a new web, still ebx). SymPad scan not tried.
// 2026-12-17 prio hits: s (59) vs src (56); s/d both arms 53/46, s only 49/41 (src falls more), the src
// default form keeps 59/56 at blk 12; s != src, Mbsdec into s, s/d before text_1c0: no move.
// wave 5 2026-12-21 (parked, blk 12 -> MATCH): every caret_1d4 read through an inline accessor (accx
// sweep; any single site alone 12). The accessor results change the src/s colouring order.
static inline short Caret_4B5320(TInputPanel* p) { return p->caret_1d4; }
MATCH_FUNC(0x4B5320)
int TInputPanel::DeleteChar_4B5320()
{
    if (Caret_4B5320(this) >= textLen_1cc)
        return 0;
    int back = 0;
    char* src;
    char* dst = textA_1c4;
    if (text_1c0 == dst)
    {
        src = dst;
        dst = textB_1c8;
    }
    else
        src = textB_1c8;
    text_1c0 = dst;
    *dst = 0;
    char* s = src;
    char* d = dst;
    if (Caret_4B5320(this) > 0)
    {
        Mbsnbcpy_5FF645(dst, src, Caret_4B5320(this));
        s = Mbsninc_5FD7A5(src, Caret_4B5320(this));
        d = Mbsninc_5FD7A5(dst, Caret_4B5320(this));
    }
    int n;
    char* next;
    if (*s == '\r')
    {
        next = Mbsinc_5FF5E6(s);
        n = 1;
        if (*next == '\n')
        {
            next = Mbsinc_5FF5E6(next);
            n = 2;
        }
    }
    else if (*s == '\n' && s > src)
    {
        char* prev = Mbsdec_5FF5FD(src, s);
        if (*prev == '\r')
        {
            d = Mbsdec_5FF5FD(dst, d);
            next = Mbsninc_5FD7A5(prev, 2);
            n = 2;
            back = 1;
        }
        else
        {
            next = Mbsninc_5FD7A5(prev, 2);
            n = 1;
        }
    }
    else
    {
        next = Mbsinc_5FF5E6(s);
        n = 1;
    }
    Mbsnbcpy_5FF645(d, next, textLen_1cc - Caret_4B5320(this) + 1);
    if (back)
        caret_1d4--;
    textLen_1cc -= n;
    ResyncLines_4B5690();
    LineFromCaret_4B5810();
    edited_1b4 = 1;
    editTime_1b0 = timeGetTime();
    return 1;
}

// 0x4B54B0 — backspace: step the caret back and delete there (0x4B5320).
MATCH_FUNC(0x4B54B0)
int TInputPanel::Backspace_4B54B0()
{
    if (caret_1d4 > 0)
    {
        caret_1d4--;
        return DeleteChar_4B5320();
    }
    return 0;
}

// 0x4B54D0 — paste CF_TEXT from the clipboard (at most 0xFFF bytes) at the
// caret; refuse (sound or MessageBeep, 0) when it would not fit.
#pragma intrinsic(memset)
MATCH_FUNC(0x4B54D0)
int TInputPanel::Paste_4B54D0()
{
    char buf[0x1000];
    int len = 0;
    buf[0] = 0;
    if (!IsClipboardFormatAvailable(1))
        return 0;
    if (!OpenClipboard(render_area_20->Wnd_4))
        return 0;
    void* h = GetClipboardData(1);
    if (h)
    {
        char* p = (char*)GlobalLock(h);
        if (p)
        {
            len = Mbslen_5FF6C5(p);
            if (len > 0xfff)
                len = 0xfff;
            memset(buf, 0, sizeof(buf));
            Mbsnbcpy_5FF645(buf, p, len);
            GlobalUnlock(h);
        }
    }
    CloseClipboard();
    if (textLen_1cc + len >= maxLen_1ce)
    {
        if (fullSound_1b8)
        {
            fullSound_1b8->Play_520A80(1);
            return 0;
        }
        MessageBeep(0xffffffff);
        return 0;
    }
    char* src;
    char* dst = textA_1c4;
    if (text_1c0 == dst)
    {
        src = dst;
        dst = textB_1c8;
    }
    else
        src = textB_1c8;
    text_1c0 = dst;
    *dst = 0;
    Mbsnbcpy_5FF645(dst, src, caret_1d4);
    src = Mbsninc_5FD7A5(src, caret_1d4);
    dst = Mbsninc_5FD7A5(dst, caret_1d4);
    Mbsnbcpy_5FF645(dst, buf, len);
    char* rest = Mbsninc_5FD7A5(dst, len);
    Mbsnbcpy_5FF645(rest, src, textLen_1cc - caret_1d4 + 1);
    textLen_1cc += len;
    caret_1d4 += len;
    ResyncLines_4B5690();
    LineFromCaret_4B5810();
    edited_1b4 = 1;
    editTime_1b0 = timeGetTime();
    return 1;
}

#pragma function(memset)

// 0x4B56F0 — caret position from the caret line/column: sum the lengths of
// the lines before +0x104, add the +0x106 column, step back over a line end's
// LF and CR, then scroll the view (0x4BBF20 3/2) until the caret line is
// between +0x100 and +0x102.
MATCH_FUNC(0x4B56F0)
void TInputPanel::CaretFromLine_4B56F0()
{
    T4BD4B0Node* n = lines_f8;
    caret_1d4 = 0;
    for (short i = 0; n && i < caretLine_104; i++)
    {
        caret_1d4 += Mbslen_5FF6C5(n->field_0);
        n = n->next_24;
    }
    short col = caretColumn_106;
    caret_1d4 += col;
    short pos = caret_1d4;
    if (col > 0 && pos > 0 && text_1c0[pos - 1] == '\n')
    {
        caret_1d4 = pos - 1;
        caretColumn_106 = col - 1;
    }
    col = caretColumn_106;
    if (col > 0)
    {
        pos = caret_1d4;
        if (pos > 0 && text_1c0[pos - 1] == '\r')
        {
            caret_1d4 = pos - 1;
            caretColumn_106 = col - 1;
        }
    }
    while (caretLine_104 < topLine_100)
        Scroll_4BBF20(3, 1, 1);
    while (caretLine_104 > bottomLine_102)
        Scroll_4BBF20(2, 1, 1);
}

// 0x4B5810 — caret line/column from the caret position: walk the lines while
// their running length stays within +0x1D4 (never past line +0xFC-1), the
// rest is the column; step back over a LF and CR before the caret, then
// scroll the view like 0x4B56F0.
MATCH_FUNC(0x4B5810)
void TInputPanel::LineFromCaret_4B5810()
{
    caretLine_104 = 0;
    caretColumn_106 = 0;
    short total = 0;
    T4BD4B0Node* n = lines_f8;
    while (n && caretLine_104 != field_fc - 1)
    {
        short len = Mbslen_5FF6C5(n->field_0);
        if (len + total > caret_1d4)
            break;
        total += len;
        caretLine_104++;
        n = n->next_24;
    }
    caretColumn_106 = caret_1d4 - total;
    if (caretColumn_106 > 0 && caret_1d4 > 0 && text_1c0[caret_1d4 - 1] == '\n')
    {
        caret_1d4--;
        caretColumn_106--;
    }
    if (caretColumn_106 > 0 && caret_1d4 > 0 && text_1c0[caret_1d4 - 1] == '\r')
    {
        caret_1d4--;
        caretColumn_106--;
    }
    while (caretLine_104 < topLine_100)
        Scroll_4BBF20(3, 1, 1);
    while (caretLine_104 > bottomLine_102)
        Scroll_4BBF20(2, 1, 1);
}

// 0x4BA530 (pnl_txt) — bind an optional source at +0x148 and its value at +0x14C;
// when the source exists, cache its result at +0x180 and notify slot +0x0C.
MATCH_FUNC(0x4BA530)
void TTextPanel::SetScrollbar_4BA530(S5C07A0* a1, int a2)
{
    scrollbar_148 = a1;
    field_14c = a2;
    if (a1)
    {
        field_180 = a1->Get_5C07A0();
        this->SetPosSize_0C(x_0c, y_10, width_14, height_18);
    }
}
MATCH_FUNC(0x4BA580)
int __stdcall sub_4BA580(unsigned char* a1)
{
    if (a1 != 0)
    {
        if (*a1 != 0)
        {
            if (g_pfn_61c0d0(*a1))
                return 2;
            if (*a1 >= 0xa1 && *a1 <= 0xdf)
                return 1;
        }
    }
    return 0;
}

// 0x4BD680 (pnl_txt) — store the arg at +0x178, then redraw (slot +0x20, 1).
MATCH_FUNC(0x4BD680)
void TTextPanel::M_4BD680(int v)
{
    field_178 = v;
    SetRedraw_20(1);
}

// 0x4BD6A0 (pnl_txt) — get the +0x20 area's DC (0x6538D4), select the +0x108 font,
// run the 0x4BCBC0 row draw with six arguments, then restore and release.
MATCH_FUNC(0x4BD6A0)
int TTextPanel::GetTextRect_4BD6A0(int a1)
{
    void* found = ((T4BD6A0Registry*)render_area_20)->GetDC_45FE50(0x6538d4);
    if (found != 0)
    {
        int (__stdcall *fn)(void*, int) = g_61C038;
        int saved = fn(found, font_108);
        MeasureRow_4BCBC0((int)found, 0, 0, (void*)a1, 0, 0);
        fn(found, saved);
        render_area_20->ReleaseDC_45FEA0(0x6538d4);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x4BBCE0)
void TInputPanel::SetActive_4BBCE0(int a1)
{
    this->SetActive_4A07A0(a1);
    if (field_14c != 0 && scrollbar_148 != 0) {
        TPanel* sub = scrollbar_148;
        if (active_6c != 0)
            sub->SetActive_14(field_184);
        else
            sub->SetActive_14(0);
    }
}

// 0x4BC0B0 — child notify (slot +0xC4): messages from the +0x148 scrollbar
// scroll the view (codes 0..3 step, 4 jumps to id1); else 0x4A1BE0.
MATCH_FUNC(0x4BC0B0)
int TInputPanel::Notify_4BC0B0(TPanel* who, int code, int id1, int id2)
{
    if (scrollbar_148 != 0 && who == scrollbar_148)
    {
        switch (code)
        {
        case 0:
            Scroll_4BBF20(3, 0, 1);
            return 1;
        case 1:
            Scroll_4BBF20(2, 0, 1);
            return 1;
        case 2:
            Scroll_4BBF20(5, 0, 1);
            return 1;
        case 3:
            Scroll_4BBF20(4, 0, 1);
            return 1;
        case 4:
            Scroll_4BBF20(1, id1, 0);
            return 1;
        }
    }
    return Forward_4A1BE0(who, code, id1, id2);
}

MATCH_FUNC(0x4BD4B0)
char* TInputPanel::GetLineText_4BD4B0(int index)
{
    int i = 0;
    for (T4BD4B0Node* node = lines_f8; node; node = node->next_24)
    {
        if (i == index)
            return node->field_0;
        i++;
    }
    g_73e355 = 0;
    return (char*)&g_73e355;
}

MATCH_FUNC(0x408050)
void TInputPanel::M_408050(int a, int b)
{
    (void)a; (void)b;
}

MATCH_FUNC(0x4B4600)
void TInputPanel::SetInt_4B4600(int v)
{
    this->bevelType_188 = v;
}

MATCH_FUNC(0x4BAF60)
void TInputPanel::SetTextArrayFwd_4BAF60(int a, int b, int c, int d)
{
    (void)c; (void)d;
    SetTextArray_F4(a, b);
}

// 0x4BAF80 — append s at the cursor *out (_mbscat) and advance the cursor by
// its character count (_mbslen / _mbsninc); a null s is ignored.
extern int __cdecl sub_5FF6C5(char* s);                             // _mbslen
extern char* __cdecl sub_5FF710(char* d, char* s);                  // _mbscat-like
extern char* __cdecl sub_5FD7A5(char* a1, int a2);                  // _mbsninc
MATCH_FUNC(0x4BAF80)
void __cdecl Append_4BAF80(char** out, char* s)
{
    if (s)
    {
        sub_5FF710(*out, s);
        *out = sub_5FD7A5(*out, sub_5FF6C5(s));
    }
}

MATCH_FUNC(0x4BCE20)
int TInputPanel::LeftDown_4BCE20(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    TPanel* s = parent_40;
    if (s)
        s->Notify_C4(this, 1, 0, 0);
    return 0;
}

// 0x4BA7C0 — string-table id variant of word_wrap_append (0x4BA810): fetch
// string a1 into a 0x1000-byte stack buffer and append it with a2/a3.
MATCH_FUNC(0x4BA7C0)
int TInputPanel::WordWrapAppendId_4BA7C0(int a1, void* a2, int a3)
{
    char buffer[0x1000];
    Other_4A2140(a1, buffer, 0x1000);
    return WordWrapAppend_4BA810(buffer, a2, a3);
}

// 0x4BADD0 — build a 0x1000-byte stack buffer, pass it through the 0x4A2140
// capture helper, then hand it to vtable slot 0xFC with the zero mode.
MATCH_FUNC(0x4BADD0)
void TInputPanel::SetTextLinesId_4BADD0(int a1)
{
    char buffer[0x1000];
    Other_4A2140(a1, buffer, 0x1000);
    SetTextLines_FC(buffer, 0);
}

// 0x4BAE80 — slot +0x108: expand the <tag> markup of `text` (0x4BAFB0) into
// the shared 0x73E358 buffer, or a heap buffer of twice the length when that
// would not fit, and hand the result plus its style-run list to slot +0xFC.
extern char g_73E358[];
extern void* __cdecl New_5F8F60_inp(unsigned int n);
MATCH_FUNC(0x4BAE80)
void TInputPanel::SetMarkupText_4BAE80(char* text, int id, int mode)
{
    int len = strlen(text) * 2;
    if (len < 0x1000)
    {
        int runs = ExpandMarkup_4BAFB0(text, g_73E358, id, mode);
        SetTextLines_FC(g_73E358, runs);
        return;
    }
    char* buf = (char*)New_5F8F60_inp(len);
    if (buf != 0)
    {
        int runs = ExpandMarkup_4BAFB0(text, buf, id, mode);
        SetTextLines_FC(buf, runs);
        Free_5F90B0(buf);
    }
}

// 0x4BAF10 — string-table id variant of slot +0x108.
MATCH_FUNC(0x4BAF10)
void TInputPanel::SetMarkupTextId_4BAF10(int a1, int a2, int a3)
{
    char buffer[0x1000];
    Other_4A2140(a1, buffer, 0x1000);
    SetMarkupText_108(buffer, a2, a3);
}

// 0x4BAFB0 — tooltip markup expander. Copies `src` into `dst`, replacing
// <cost>, <hp>, <attack>, <range>, <armor>, <piercearmor>, <garrison> with the
// unit/tech values (mode 1: tech costs by id; else the player's object id) and
// turning <b>/<i> into a 12-byte style-run list {pos, style, next}. Returns the
// list head, or 0 when no style run was added.
struct T4BAFB0Run {
    int pos;
    int style;
    T4BAFB0Run* next;
};
struct T4BAFB0Obj {
    char pad_00[4];
    char type_04;
    char pad_05[0x2a - 5];
    short hp_2a;
    char pad_2c[0x30 - 0x2c];
    unsigned char garrison_30;
    char pad_31[0x15c - 0x31];
    short armor_15c;
    short attack_15e;
    float range_160;
    char pad_164[0x16c - 0x164];
    struct { short type; short amount; short flag; } cost_16c[3];
    char pad_17e[0x184 - 0x17e];
    short piercearmor_184;
};
#include "types/sim/T59C600Tech.h"
struct T4BAFB0ObjList {
    char pad_00[0x18];
    short count_18;
    char pad_1a[0x1c - 0x1a];
    T4BAFB0Obj** objs_1c;
};
struct T4BAFB0Master {
    char pad_00[0x54];
    T4BAFB0ObjList** lists_54;
    char pad_58[0x1f4 - 0x58];
    T59C600Tech* techs_1f4;
};
struct T4BAFB0Player {
    char pad_00[0x70];
    int count_70;
    T4BAFB0Obj** objs_74;
    char pad_78[0x102c - 0x78];
    T59C600Tech* techs_102c;
};
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern "C" int __cdecl Mbscmp_5FF828(const char* a, const char* b);
extern "C" unsigned int __cdecl Mbslen_5FF6C5(const char* s);
extern "C" char* __cdecl Mbsinc_5FF5E6(const char* p);
extern "C" int __cdecl Mbscmp_5FF55F(const char* a, const char* b);
extern "C" char* __cdecl Mbschr_5FF4EC(const char* s, unsigned int c);
extern char s_10_653700[];                                  // "10"
#include "ui/C_pnl_txt.hpp"
extern "C" char* __cdecl Mbsncat_5FD66E(char* dst, const char* src, unsigned int n);
extern "C" long __cdecl Ftol_5FCA14_inp(float v);
extern void __cdecl Append_4BAF80(char** out, char* s);
typedef int (__cdecl *Sprintf1_4BAFB0)(char* dst, const char* fmt, int v);
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);

// WIP: full body, same block structure; remaining diff is register allocation.
// The parse loop walks its own cursor `p` (two defs, so not coalesced with src):
// src's cold entry range then outranks style/this and takes ebp like the
// original (style ebx, this spilled; 573 -> 159). The tech paths are else-arms
// (not `goto parse`), so the first one jumps to the second one's store block
// like the original (-> 156). Left, root cause: VC6 threads `o == 0` (init and
// the two range-fail `o = 0`) straight to the parse code; the original keeps
// o in esi from the init (xor esi,esi) and tests it on every path, so o is a
// long esi range there, which pushes the accumulators to food/wood memory +
// stone/gold ebx/edi and orders the frame slots (obj,this,wood,food,head).
// An opaque o test (out-of-line call) gave 107; no source form that keeps the
// inline test unthreaded was found (ternary, goto-shared `o = 0`, inline
// helper, nested ifs, bool flag, register, copy init, SP3 c2: all threaded).
// The tag-branch cross-jumps (hp/piercearmor tails merge in ours) follow the
// round-robin from there.
// Batch 28: the catalog size (496) stopped at 0x4BB1A0, which is this body's
// tail (now data/not_functions.json; real size 2343 in size_overrides.json), so
// the whole body is compared now: 975 diff lines. Original homes differ from
// the prologue on: tech-path accumulators food/wood/stone/gold = esi/edx/ebx/edi
// (stored to +0x28/+0x24/+0x38/+0x3C), obj-cost loop walks a pointer from
// o+0x16E with a 3-count (food/wood in memory). permute --pragmas: best 794 ("a",on).
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// WIP: 139 instructions differ (was 156; permute: swapped wood=0/food=0 init, split reassigned wood into wood_s1/wood_s2 in two loops, pre/post ++ i, field ptr fp1; cleaned/inlined fp1). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 67/65 = codegen: two `sprintf; 0x4BAF80` tails the original keeps inline are cross-jumped in ours (0x4BAF80 25/24, 0x5FCE14 8/7)
WIP_FUNC(0x4BAFB0)
int TInputPanel::ExpandMarkup_4BAFB0(char* src, char* dst, int id, int mode)
{
    char* out;
    short amount[3];
    T4BAFB0Obj* obj;
    short wood;
    short food;
    T4BAFB0Run* head;
    short type[3];
    short stone;
    short gold;
    T4BAFB0Run* cur;
    char tag[0x200];
    char num[0x1000];
    int inTag;
    int style;
    int i;
    int v;

    if (src == 0 || dst == 0)
        return 0;
    obj = 0;
    wood = 0;
    food = 0;
    stone = 0;
    gold = 0;
    T4BAFB0Obj* o = 0;
    T4BAFB0Player* player = (T4BAFB0Player*)g_game_6645c4->CurrentPlayer_41F840();
    if (player == 0)
    {
        if (mode == 1)
        {
            if (g_game_6645c4->world_41C != 0 && ((T4BAFB0Master*)g_game_6645c4->world_41C)->techs_1f4 != 0 &&
                id >= 0 && id < ((T4BAFB0Master*)g_game_6645c4->world_41C)->techs_1f4->count_04)
            {
                ((T4BAFB0Master*)g_game_6645c4->world_41C)->techs_1f4->GetCosts_58FFB4(id, &type[0], &amount[0],
                    &type[1], &amount[1], &type[2], &amount[2]);
                short wood_s2 = wood;
                for (i = 0; i < 3; i++)
                {
                    switch (type[i])
                    {
                    case 0: food += amount[i]; break;
                    case 1: wood_s2 += amount[i]; break;
                    case 2: stone += amount[i]; break;
                    case 3: gold += amount[i]; break;
                    }
                }
                wood = wood_s2;
            }
        }
        else if (g_game_6645c4->world_41C != 0)
        {
            T4BAFB0ObjList* l = *((T4BAFB0Master*)g_game_6645c4->world_41C)->lists_54;
            if (id >= 0 && id < l->count_18)
                o = l->objs_1c[id];
            else
                o = 0;
        }
    }
    else
    {
        if (mode == 1)
        {
            if (player->techs_102c != 0 && id >= 0 && id < player->techs_102c->count_04)
            {
                player->techs_102c->Costs_59088F(id, &type[0], &amount[0], &type[1], &amount[1],
                            &type[2], &amount[2]);
                short wood_s1 = wood;
                for (i = 0; i < 3; i++)
                {
                    switch (type[i])
                    {
                    case 0: food += amount[i]; break;
                    case 1: wood_s1 += amount[i]; break;
                    case 2: stone += amount[i]; break;
                    case 3: gold += amount[i]; break;
                    }
                }
                wood = wood_s1;
            }
        }
        else if (id >= 0 && id < player->count_70)
            o = player->objs_74[id];
        else
            o = 0;
    }
    if (o != 0 && (o->type_04 == 0x46 || o->type_04 == 0x50))
    {
        obj = o;
        for (i = 0; i < 3; i++)
        {
            switch (o->cost_16c[i].type)
            {
            case 0: food += o->cost_16c[i].amount; break;
            case 1: wood += o->cost_16c[i].amount; break;
            case 2: stone += o->cost_16c[i].amount; break;
            case 3: gold += o->cost_16c[i].amount; break;
            }
        }
    }

    for (i = 0; i < 0x80; ++i)
        ((int*)tag)[i] = 0;
    out = dst;
    inTag = 0;
    *out = 0;
    head = (T4BAFB0Run*)New_5F8F60_inp(12);
    if (head == 0)
        return 0;
    style = 0;
    cur = head;
    head->pos = 0;
    head->style = 0;
    head->next = 0;
    char* p = src;
    while (*p != 0)
    {
        if (*p == '<')
        {
            for (i = 0; i < 0x80; i++)
                ((int*)tag)[i] = 0;
            inTag = 1;
        }
        else if (*p == '>')
        {
            if (Mbscmp_5FF828(tag, "cost") == 0)
            {
                bool any;
                Append_4BAF80(&out, GetString_4A2180(0x4ee8));
                any = false;
                if (food > 0)
                {
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d ", food);
                    Append_4BAF80(&out, num);
                    char* s = GetString_4A2180(0x10cd);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    any = true;
                }
                if (wood > 0)
                {
                    if (any)
                        Append_4BAF80(&out, ", ");
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d ", wood);
                    Append_4BAF80(&out, num);
                    char* s = GetString_4A2180(0x10ce);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    any = true;
                }
                if (stone > 0)
                {
                    if (any)
                        Append_4BAF80(&out, ", ");
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d ", stone);
                    Append_4BAF80(&out, num);
                    char* s = GetString_4A2180(0x10cf);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    any = true;
                }
                if (gold > 0)
                {
                    if (any)
                        Append_4BAF80(&out, ", ");
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d ", gold);
                    Append_4BAF80(&out, num);
                    char* s = GetString_4A2180(0x10d0);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                }
            }
            else if (Mbscmp_5FF828(tag, "hp") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4ee9);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", obj->hp_2a);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (Mbscmp_5FF828(tag, "attack") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4eea);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", obj->attack_15e);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (Mbscmp_5FF828(tag, "range") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4eeb);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", (int)obj->range_160);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (Mbscmp_5FF828(tag, "armor") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4eec);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", obj->armor_15c);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (Mbscmp_5FF828(tag, "piercearmor") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4eed);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", obj->piercearmor_184);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (Mbscmp_5FF828(tag, "garrison") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4eee);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", obj->garrison_30);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (Mbscmp_5FF828(tag, "b") == 0)
            {
                switch (style)
                {
                case 0: style = 1; break;
                case 1: style = 0; break;
                case 2: style = 3; break;
                case 3: style = 2; break;
                }
            addRun:
                cur->next = (T4BAFB0Run*)New_5F8F60_inp(12);
                if (cur->next == 0)
                    return 0;
                cur->next->pos = Mbslen_5FF6C5(dst) - 1;
                cur->next->style = style;
                cur->next->next = 0;
                cur = cur->next;
            }
            else if (Mbscmp_5FF828(tag, "i") == 0)
            {
                switch (style)
                {
                case 0: style = 2; break;
                case 1: style = 3; break;
                case 2: style = 0; break;
                case 3: style = 1; break;
                }
                goto addRun;
            }
            else
                Append_4BAF80(&out, "<unknown tag>");
            inTag = 0;
        }
        else if (inTag == 0)
        {
            Mbsncat_5FD66E(out, p, 1);
            out = Mbsinc_5FF5E6(out);
        }
        else if (inTag == 1)
        {
            if (Mbslen_5FF6C5(tag) < 0xfe)
                Mbsncat_5FD66E(tag, p, inTag);
        }
        p = Mbsinc_5FF5E6(p);
    }
    if (head->next == 0)
    {
        Free_5F90B0(head);
        head = 0;
    }
    return (int)head;
}

// 0x4BD4E0 — walk the +0xF8 indexed node chain to the matching index and copy
// the +0x00/+0x0C results; when the +0x10 flag is set and both optional output
// pointers exist, copy one of the two +0x14/+0x18 or +0x1C/+0x20 pairs.
MATCH_FUNC(0x4BD4E0)
void TInputPanel::GetLineInfo_4BD4E0(int index, void* a2, void* a3, int* a4, int* a5,
                         unsigned char flag)
{
    *(void**)a2 = 0;
    *(void**)a3 = 0;
    int i = 0;
    for (T4BD4B0Node* node = lines_f8; node; node = node->next_24)
    {
        if (i == index)
        {
            *(void**)a2 = node->field_0;
            *(void**)a3 = node->field_c;
            if (node->field_10 != 0 && a4 != 0 && a5 != 0)
            {
                if (flag != 0)
                {
                    *a4 = node->field_1c;
                    *a5 = node->field_20;
                }
                else
                {
                    *a4 = node->field_14;
                    *a5 = node->field_18;
                }
            }
        }
        i++;
    }
}

// 0x4BD5F0 — tear down the +0xF8 indexed node chain: free each node's +0x00
// and +0x04 pointers, unlink and free the +0x0C chain through +0x08, then
// release the node itself and continue through +0x24; finally clear +0xF8 and
// the +0xFC word, reset the +0x00 list through 0x4BBD30 and notify slot +0x20.
// The +0xF8 store is `field_f8 = 0` (VC6 stores the loop's zero esi): the
// constant 0 is the extra register candidate that pushes `this` into ebp.
MATCH_FUNC(0x4BD5F0)
void TInputPanel::ClearLines_4BD5F0()
{
    if (lines_f8 != 0)
    {
        T4BD4B0Node* n = lines_f8;
        while (n != 0)
        {
            if (n->field_0 != 0)
                Free_5F90B0(n->field_0);
            if (n->field_4 != 0)
                Free_5F90B0(n->field_4);
            while (n->field_c != 0)
            {
                T4BD5F0Chain* c = (T4BD5F0Chain*)n->field_c;
                void* next = c->next_8;
                Free_5F90B0(n->field_c);
                n->field_c = next;
            }
            T4BD4B0Node* old = n;
            n = n->next_24;
            Free_5F90B0(old);
        }
        lines_f8 = 0;
    }
    field_fc = 0;
    UpdateScroll_4BBD30(1);
    SetRedraw_20(1);
}

// 0x4BD760 — mouse wheel (slot +0x80): scroll the view up/down by one step.
MATCH_FUNC(0x4BD760)
int TInputPanel::Wheel_4BD760(unsigned msg, unsigned w, int l)
{
    short delta = (short)(unsigned short)(w >> 16);
    if (delta > 0)
    {
        Scroll_4BBF20(3, 0, 1);
        return 1;
    }
    if (delta < 0)
    {
        Scroll_4BBF20(2, 0, 1);
        return 1;
    }
    return 0;
}

// 0x4BBC20 — store the first argument at +0x188, the six byte arguments at
// +0x18C/+0x18D/+0x18E/+0x18F/+0x190/+0x191, then select +0x198 from the
// (a1-1) switch: 1 for indices 0/1/4, 2 for 2/5, 3 for 3/6 and 0 otherwise;
// finish by pushing 1 through 0x4BBD30.
MATCH_FUNC(0x4BBC20)
void TInputPanel::SetBevel_4BBC20(int a1, char a2, char a3, char a4, char a5, char a6, char a7)
{
    bevelType_188 = a1;
    bevelColor0_18c = a2;
    bevelColor1_18d = a3;
    bevelColor2_18e = a4;
    bevelColor3_18f = a5;
    bevelColor4_190 = a6;
    bevelColor5_191 = a7;
    switch (a1 - 1)
    {
    case 0:
    case 1:
    case 4:
        borderWidth_198 = 1;
        break;
    case 2:
    case 5:
        borderWidth_198 = 2;
        break;
    case 3:
    case 6:
        borderWidth_198 = 3;
        break;
    default:
        borderWidth_198 = 0;
        break;
    }
    UpdateScroll_4BBD30(1);
}

#pragma intrinsic(memset)

// 0x4B3160 — string setter: when +0xF8 is set, clear the +0x100 buffer of the
// signed +0xFC capacity, copy up to capacity-1 bytes from the argument through
// 0x5FCB40, terminate, store the measured length at +0x104; a null argument
// clears the first byte and length. Then notify 61C318(+0xF8, buffer), clear
// +0x150 and always dispatch slot +0x20 with 1.
MATCH_FUNC(0x4B3160)
void TInputPanel::SetText_4B3160(char* a2)
{
    if (lines_f8 != 0)
    {
        if (a2 != 0)
        {
            memset(field_100, 0, field_fc);
            Hook_5FCB40(field_100, a2, field_fc - 1);
            field_100[field_fc - 1] = 0;
            field_104 = strlen(field_100);
        }
        else
        {
            *field_100 = 0;
            field_104 = 0;
        }
        g_61C318((int)lines_f8, field_100);
        field_150 = 0;
    }
    SetRedraw_20(1);
}

#pragma function(memset)

// Callee owners reached from the +0x40 subobject (duplicated as minimal class
// declarations so the mangled symbols resolve to the matched bodies).
#include "ui/C_cluster_47DA00.hpp"
// 0x49F620 is a linker-folded "return [this+0x10]" body: here it reads the
// parent panel's +0x10 (y) word, not the 0x66EA48 panel system that owns the
// name (TPanelSystem::GetCurrentPanel_49F620). View TPnlInpParent49F620 in
// ui/C_pnl_inp_views.hpp; host/matched_pe_aliases.cpp forwards it to the matched body.

extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);
extern int (__stdcall *g_61C098)(void* a1);

extern void __cdecl Free_5F90B0(void* p);

// 0x4BA410 — panel-input update. Seed +0x0C/+0x10/+0x14/+0x18 through
// SetPosSize_4A0630, copy +0x14 into +0x17C (unconditionally: the store sits before
// the +0x14C test). When +0x14C and the +0x148 subobject are set, notify its
// slot +0x14 with 0 and clear +0x184; compute the +0xC and +0x10 deltas
// through the +0x40 subobject when present (else use the raw values), then
// dispatch the +0x148 slot +0x1C with (span, delta10, +0x180, +0x18).
// Afterwards call 0x4BBD30(1). When +0x178 is set, release +0x194 through
// 0x61C098 and clear it; with +0x70 set, copy the +0x24 rect into a local
// (the copy keeps the dead stack store of .r), set .r = +0x90 + +0x178 - 0xA
// clamped to the original .r, and allocate it through 0x61C088 into +0x194.
struct R4BA410 { int l, t, r, b; };

MATCH_FUNC(0x4BA410)
void TInputPanel::SetPosition_4BA410(int a1, int a2, int a3, int a4)
{
    SetPosSize_4A0630(a1, a2, a3, a4);
    *(int*)((char*)this + 0x17c) = this->width_14;
    if (field_14c != 0 && scrollbar_148 != 0)
    {
        scrollbar_148->SetActive_14(0);
        this->field_184 = 0;
        int d0c;
        int d10;
        if (parent_40 != 0)
        {
            d0c = this->x_0c -
                  parent_40->GetX_47DA00();
            d10 = this->y_10 -
                  parent_40->GetY_49F620();
        }
        else
        {
            d0c = this->x_0c;
            d10 = this->y_10;
        }
        int base = *(int*)((char*)this + 0x180);
        scrollbar_148->slot_07(*(int*)((char*)this + 0x17c) - base + d0c, d10, base,
                          this->height_18);
    }
    UpdateScroll_4BBD30(1);
    if (this->array_158[8] != 0)
    {
        if (this->field_194 != 0)
        {
            g_61C098((void*)this->field_194);
            this->field_194 = 0;
        }
        if (this->visible_70 != 0)
        {
            R4BA410 r = *(R4BA410*)((char*)this + 0x24);
            r.r = this->rect_l_90 + this->array_158[8] - 0xa;
            if (r.r > this->clip_rect_24[2])
                r.r = this->clip_rect_24[2];
            this->field_194 = g_61C088(r.l, r.t, r.r, r.b);
        }
    }
}


#include "ui/C_cluster_4BAE20.hpp"

extern char* __cdecl sub_5FF4EC(char* a1, int a2);   // CRT strchr-like (exempt band)

// 0x4BA5C0 — text splitter over the input buffer. Bump +0xE4, notify the +0x40
// subobject slot 8 with 1, then dispatch slot +0x120. With a null a1 it returns
// when the +0x150 word is zero, else feeds (0x662BE0, 0, 0) to 0x4BCF90; with an
// empty a1 it feeds the same. Otherwise, when +0x12C is clear and +0x124 is not
// 6, it splits a1 on '\n' (sub_5FF4EC): each segment is copied into a 0x100
// buffer (Hook_5FCB40), terminated, and fed to 0x4BCF90(buffer, 0, 0); after the
// last segment it feeds (remainder, 0, a2). When +0x12C is set or +0x124 is 6,
// it word-wraps a1 through Hook_4BA810(a1, a2, 0) and frees a2's +0x08 chain.
MATCH_FUNC(0x4BA5C0)
void TInputPanel::SetTextLines_4BA5C0(char* a1, char* a2)
{
    char buf[0x100];
    this->field_e4 = this->field_e4 + 1;
    if (parent_40 != 0)
        parent_40->SetRedraw_20(1);
    ClearLines_120();
    if (a1 == 0)
    {
        if (*(short*)((char*)this + 0x150) == 0)
            return;
        ((C_cluster_4BAE20*)this)->AddLine_4BCF90(0x662be0, 0, 0);
        return;
    }
    if (*a1 == 0)
    {
        ((C_cluster_4BAE20*)this)->AddLine_4BCF90(0x662be0, 0, 0);
        return;
    }
    if (this->f_12c == 0 &&
        this->f_124 != 6)
    {
        // while (1) + if (!nl) break keeps the top-tested loop with the
        // jmp back; for (;;)/while ((nl = ...)) rotate it into a guarded
        // do-while, and an int n flips the register assignment.
        while (1)
        {
            char* nl = sub_5FF4EC(a1, 0xa);
            if (!nl)
                break;
            short n = (short)(nl - a1);
            Hook_5FCB40(buf, a1, n);
            buf[n] = 0;
            ((C_cluster_4BAE20*)this)->AddLine_4BCF90((int)buf, 0, 0);
            a1 = nl + 1;
        }
        ((C_cluster_4BAE20*)this)->AddLine_4BCF90((int)a1, 0, (int)a2);
        return;
    }
    WordWrapAppend_4BA810(a1, a2, 0);
    while (a2 != 0)
    {
        char* next = *(char**)(a2 + 8);
        Free_5F90B0(a2);
        a2 = next;
    }
}

// 0x4BA6E0 — slice the a2 style-run list (T4BAFB0Run) to the n-character line
// at offset: copy the last run at or before offset and every later run that
// starts before offset + n - 1, rebased to the line. Returns the new list.
// WIP (20 diff lines): the two identical "p->pos > offset / else" prev==0
// guards after the scan are merged by VC6 (orig keeps both, else-block inline
// before the copy), and the append loop writes through the new node in eax
// instead of the tail in edi. Tried while/for/do scans, goto/if forms,
// nn/tail->next variants; batch 12: swapped if/else arms, a `start` local
// (ternary or if/else), explicit `goto copy`, else-inline free+return, and
// `if (nn == 0)` / pos-before-tail store orders -- all 23+ diff lines.
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W3-H: jumps.sh shows no cross-jump merge; ours places the else-arm guard
// after the returns (`jle 0xc7`, `test; jne copy`). The `if (p && pos >
// offset) {..} if (!prev) goto fail;` forms, `offset < pos`, `<=` with arms
// swapped, a `copy:` label and per-arm free+return (38) all compile the same
// or worse; `tail = tail->next` / `if (nn == 0)` keep the eax stores (or
// switch to a &tail->next IV, 29).
// W5-06: the orig is plain if/else layout (`jle else; test; je fail; jmp copy;
// else: test; je fail; copy:`); ours moves the else arm next to fail. Not fixed.
// W8-6: an inline SetRun(tail, q, off) helper for the loop stores: same 20.
WIP_FUNC(0x4BA6E0)
int TInputPanel::SliceStyleRuns_4BA6E0(char* text, char* s, int n, int a2, int offset)
{
    T4BAFB0Run* src = (T4BAFB0Run*)a2;
    if (src != 0)
    {
        int end = n + offset - 1;
        T4BAFB0Run* head = (T4BAFB0Run*)New_5F8F60_inp(0xc);
        if (head != 0)
        {
            T4BAFB0Run* prev = 0;
            T4BAFB0Run* p = src;
            while (p != 0 && p->pos <= offset)
            {
                prev = p;
                p = p->next;
            }
            if (p == 0 && prev == 0)
            {
                Free_5F90B0(head);
                head = 0;
            }
            else
            {
                if (p != 0)
                {
                    if (p->pos > offset) { if (prev == 0) goto fail; }
                    else { if (prev == 0) goto fail; }
                }
                T4BAFB0Run* tail = head;
                head->pos = prev->pos - offset;
                head->style = prev->style;
                head->next = 0;
                for (T4BAFB0Run* q = prev->next; q != 0 && q->pos < end; q = q->next)
                {
                    T4BAFB0Run* nn = (T4BAFB0Run*)New_5F8F60_inp(0xc);
                    tail->next = nn;
                    if (tail->next == 0)
                        goto out;
                    tail = nn;
                    tail->pos = q->pos - offset;
                    tail->style = q->style;
                    tail->next = 0;
                }
            }
            return (int)head;
fail:
            Free_5F90B0(head);
        }
    }
out:
    return 0;
}

// 0x4BA810 — pnl_txt::word_wrap_append (Hook_ name kept for the existing
// callers). Time the whole call into 0x73F35C (0x73F360 accumulates the 0x4BA6E0
// share). Take the +0x20 surface DC (else a screen DC), select the +0x108 font,
// read the metrics (charset 0x80 = DBCS) and, with a2, select the +0x10C/+0x108
// font. Then split a1 into lines no wider than (+0x14C ? +0x17C - +0x180 : +0x14)
// - 10: grow the line char by char until it would not fit or a '\n' ends it
// ('\r' marks the line for the space fix-up); a line that does not fit scans back
// (_mbsdec) to a break point: a space, or with DBCS a 0x4BA580 class boundary.
// Each line is copied into a 0x100 buffer and fed to 0x4BA6E0, then appended
// through 0x4BD000 (a3: indexed by the running counter) or 0x4BCF90. The last
// line goes out unbuffered; restore the font and release the DC.
// WIP: control flow, frame size, stack contents and every call match; VC6 picks
// a rotated register set (orig: s=esi p=edi i=ebx prev=ebp, timeGetTime cached
// in ebx; ours: s=ebp p=esi i=edi prev=ebx) and a different slot order for the
// spilled locals. Declaration order, scoping, for/while, text copies, nested
// early-out and brk/i splitting do not move it.
// timeGetTime now goes through the dllimport prototype: the original caches
// the IAT slot in ebx (mov ebx,[__imp_timeGetTime]; call ebx), ours caches it
// in edi under the same rotation. `?: - 10` gives add -10 vs orig sub 10, but
// the if/else form worsens the allocation (batch 12).
struct T4BA810Metrics {           // TEXTMETRICA (0x38 bytes)
    int l[11];
    unsigned char ch[4];
    unsigned char italic, underlined, struck, pitch, charset;   // charset +0x34
    unsigned char pad[3];
};

extern int (__stdcall *g_61C3C8)();                                 // timeGetTime
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern int (__stdcall *cv_61C038)(void* a1, int a2);                // SelectObject
extern void* (__stdcall *g_61C2B0)(void* a1);                       // GetDC
extern void (__stdcall *g_61C2B4)(void* a1, void* a2);              // ReleaseDC
extern int (__stdcall *g_61C0A0)(int hdc, T4BA810Metrics* tm);      // GetTextMetricsA
extern void (__stdcall *cv_61C080)(int hdc, char* text, int len, int* size);  // GetTextExtentPoint32A
extern void (__stdcall *cv_61c06c)(int a1, int a2);                 // SelectClipRgn
extern void (__stdcall *cv_61C07C)(int a1, int a2);                 // SetTextColor
extern void (__stdcall *cv_61C078)(int hdc, int x, int y, char* text, int len);  // TextOutA
extern int g_73F360;
extern int g_73F35C;
extern char g_64DB20;                                               // " "
extern int __cdecl sub_5FF6C5(char* s);                             // _mbslen
char* Skip_5FF5E6(char* p);                                         // _mbsinc
extern char* __cdecl sub_5FF5FD(char* s, char* p);                  // _mbsdec
extern char* __cdecl sub_5FF645(char* d, char* s, int n);           // _mbsnbcpy-like
extern char* __cdecl sub_5FF710(char* d, char* s);                  // _mbscat-like
extern char* __cdecl sub_5FD7A5(char* a1, int a2);                  // _mbsninc
extern int __cdecl sub_5FD716(unsigned int a1);                     // _ismbcspace

#define I32(o) (*(int*)((char*)this + o))

// Guest-only for now: the bodies need lifted-only callees (0x4BA6E0, 0x4BCBC0)
// and CRT entries the native link lacks; natively Hook_4BA810 stays the weak
// stub it was, and nothing native calls DrawRow_4BC750.
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W3-H ralog: p web 1/2 (prio 200) is coloured before s (191) and takes esi;
// s then gets ebp. The orig needs s first (s=esi, p=edi): raise s or cut p's
// web-1 weight by ~10 (ebx carries +600 from ownDC's only-ebx term).
// wave 6 2026-12-21 (blk 196 -> 106): the "too long" width sentinel `width + 1` as one named local of the
// measuring block (C5 namesub2.py; any one of the three later sites alone also 106, the first alone 196).
// The j-loop as `while (1) { if (!(j < n)) break; ..}` gives 108 alone and 112 together with it.
// Left: the frame slots of this/hdc and the hdc register (ebx vs ebp), `sub eax,0xa` for the width - 10
// (ours `add eax,-0xa`), and the original caches SelectObject in esi (a dllimport call); a local
// `__declspec(dllimport) SelectObject` for the three calls here gives that but 134.
WIP_FUNC(0x4BA810)
int TInputPanel::WordWrapAppend_4BA810(void* a1, void* a2, int a3)
{
    int t0 = (int)timeGetTime();
    int offset = 0;
    int cnt = 0;
    g_73F360 = 0;
    if (a1 == 0)
    {
        g_73F35C = (int)timeGetTime() - t0;
        return 1;
    }
    if (*(char*)a1 == 0)
    {
        g_73F35C = (int)timeGetTime() - t0;
        return 1;
    }
    int width = (I32(0x14c) ? I32(0x17c) - I32(0x180) : I32(0x14)) - 10;
    char ownDC = 0;
    int hdc = ((TDrawArea*)I32(0x20))->GetDC_45FE50(0x6537e0);
    if (hdc == 0)
    {
        hdc = (int)g_61C2B0(0);
        if (hdc == 0)
            return 0;
        ownDC = 1;
    }
    int oldFont = cv_61C038((void*)hdc, I32(0x108));
    T4BA810Metrics tm;
    g_61C0A0(hdc, &tm);
    int dbcs = tm.charset == 0x80;
    if (a2)
    {
        if (I32(0x1a4))
            cv_61C038((void*)hdc, I32(0x10c));
        else
            cv_61C038((void*)hdc, I32(0x108));
    }
    char* s = (char*)a1;
    int size[2];
    char buf[0x100];
    short n;
    short i;
    int nl;
    int cr;
    int hasCR;
    short len;
    short j;
    char* prev;
    while (1)
    {
        i = 0;
        n = sub_5FF6C5(s);
        nl = 0;
        cr = 0;
        hasCR = 0;
        char* p = s;
        if (*s == '\n')
        {
            n = 0;
            nl = 1;
            goto copy;
        }
        {
        int limit = width + 1;
        i = 1;
        len = Skip_5FF5E6(s) - s;
        if (len > 0x100)
            size[0] = limit;
        else
            cv_61C080(hdc, s, len, size);
        prev = 0;
        while (i <= n && size[0] >= 0 && size[0] < width)
        {
            if (*p == '\n')
                goto found_nl;
            if (*p == '\r')
                hasCR = 1;
            prev = p;
            p = Skip_5FF5E6(p);
            i++;
            if (*p == '\n')
                goto found_nl;
            if (*p == '\r')
                hasCR = 1;
            len = Skip_5FF5E6(p) - s;
            if (len > 0x100)
                size[0] = limit;
            else
                cv_61C080(hdc, s, len, size);
        }
        len = strlen(s);
        if (len > 0x100)
            size[0] = limit;
        else
            cv_61C080(hdc, s, len, size);
        if (size[0] >= 0 && size[0] <= width)
            break;
        i = 1;
        p = s;
        j = 1;
        while (j < n)
        {
            len = Skip_5FF5E6(p) - s;
            if (len > 0x100)
                size[0] = limit;
            else
                cv_61C080(hdc, s, len, size);
            if (size[0] < 0 || size[0] > width)
                break;
            i = j - 1;
            p = Skip_5FF5E6(p);
            j++;
        }
        if (j > 1)
        {
            n = j;
            do
            {
                char* next = p;
                p = sub_5FF5FD(s, p);
                n--;
                if (dbcs)
                {
                    int k1 = CharClass_4BA580(p);
                    int k2 = CharClass_4BA580(next);
                    if (k1 == 0)
                    {
                        if (k2 == 0)
                        {
                            if (sub_5FD716((unsigned char)*p))
                                goto copy;
                        }
                        else if (k2 == 2 || k2 == 1)
                            goto copy;
                    }
                    else if (k1 == 2)
                    {
                        if (k2 == k1 || k2 == 0)
                            goto copy;
                    }
                    else if (k1 == 1)
                    {
                        if (k2 == k1 || k2 == 0)
                            goto copy;
                    }
                }
                else if (sub_5FD716((unsigned char)*p))
                    goto copy;
            } while (n > 1);
        }
        n = i;
        goto copy;
found_nl:
        nl = 1;
        n = --i;
        if (prev != 0 && *prev == '\r')
        {
            cr = 1;
            n = --i;
        }
        }
copy:
        {
        int k = n;
        memset(buf, 0, sizeof(buf));
        sub_5FF645(buf, s, k);
        if (hasCR)
            sub_5FF710(buf, &g_64DB20);
        if (nl)
            sub_5FF710(buf, &g_64DB20);
        if (hasCR)
        {
            char* q = buf;
            if (*q != 0)
            {
                do
                {
                    if (*q == '\r')
                        *q = ' ';
                    q = Skip_5FF5E6(q);
                } while (*q != 0);
            }
        }
        int t = (int)timeGetTime();
        int r = SliceStyleRuns_4BA6E0((char*)a1, s, k, (int)a2, offset);
        g_73F360 += (int)timeGetTime() - t;
        if (a3)
        {
            ((C_cluster_4BAE20*)this)->InsertLineText_4BD000(cnt, (int)buf, 0, r);
            cnt++;
        }
        else
            ((C_cluster_4BAE20*)this)->AddLine_4BCF90((int)buf, 0, r);
        s = sub_5FD7A5(s, k);
        offset += k;
        if (cr)
        {
            s = Skip_5FF5E6(s);
            offset++;
        }
        if (nl)
        {
            s = Skip_5FF5E6(s);
            offset++;
        }
        }
    }
    int t = (int)timeGetTime();
    int r = SliceStyleRuns_4BA6E0((char*)a1, s, n, (int)a2, offset);
    g_73F360 += (int)timeGetTime() - t;
    if (a3)
        ((C_cluster_4BAE20*)this)->InsertLineText_4BD000(cnt, (int)s, 0, r);
    else
        ((C_cluster_4BAE20*)this)->AddLine_4BCF90((int)s, 0, r);
    cv_61C038((void*)hdc, oldFont);
    if (ownDC)
        g_61C2B4(0, (void*)hdc);
    else
        ((TDrawArea*)I32(0x20))->ReleaseDC_45FEA0(0x6537e0);
    g_73F35C = (int)timeGetTime() - t0;
    return 1;
}
#pragma function(memset)

// 0x4BC750 — slot +0x114: draw one row (a3) on DC a1. Fetch the row's text and
// font-run list through 0x4BD4E0 (colours seeded from +0x140/+0x144/+0x134 when
// a4 is set, else +0x138/+0x13C/+0x130) and the second-column text through
// 0x4BD560; return when both are empty. Place the row through 0x4BCBC0 into a
// rect (+5 when +0x124 is neither 0 nor 6), clip to +0x194 when present, then
// draw the first column run by run: each run selects its +0x108 font, is drawn in
// style 0..3 (plain / shadow c1 under c2 / shadow c2 under c1 / two-sided c2
// outline) and advances x by its extent; the tail without a run is drawn whole.
// The second column sits at +0x178 + x, or at its own 0x4BCBC0 rect (a6 = 1) when
// +0x128 is not 7, and is drawn the same way after restoring the +0x8C clip.
// WIP: frame, slot layout, calls and flow match; x and y swap roles (orig: y in
// ebx, x spilled to the a1 slot; ours the reverse) and the prologue keeps this
// in ebx (orig ebp). A single x (no inner copy) fixes the prologue but breaks the
// slot order.
struct T4BC750Run {
    int end_0;                    // +0x00 last character index of the run
    int font_4;                   // +0x04 font table index (+0x108)
    T4BC750Run* next_8;           // +0x08
};
struct R4BC750 { int l, t, r, b; };

// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W3-H ralog (277 diff lines): dc esi (452), p ebp (290), cnt edi, x ebx
// (136), `this` split piece ebx (127), y ebp (76): ebx is the "only" choice
// of a dozen low-prio neighbours (+26200), so x/this/y order decides it.
// WIP: 208 instructions differ (was 210; permute: swapped len2/style decls, moved run=0 declaration earlier, pre/post --n, comm swap 0==str2, parens y+1; rejected candidate that moved x2=pt.l before MeasureRow_4BCBC0 (reads stale pt.l), restored order; cleaned y paren). Left: register/scheduling differences.
// big-WIP 2026-12-17 (no change, 208): the original has one x (x0 in the dc home,
// [esp+0x5C]; `simple` in the flag home; y in ebx); single x gives the right slots
// for x but x0 (prio 140) still beats y (131) for ebx: 298, permuter 280. Colour
// pass, not rr (pickwhatif finds no single shift).
// wave 6 2026-12-21 (blk 112 -> 108): the character-skip loop with its exit test at the top of an
// endless `while (1)` (A5 loopx.py; `for (;;)` with the same test stays at 112).
WIP_FUNC(0x4BC750)
void TInputPanel::DrawRow_4BC750(int dc, int a2, short row, unsigned char flag)
{
    int c1;
    int c2;
    short len2 = 0;
    int style;
    int size[2];
    if (flag)
    {
        c1 = I32(0x140);
        c2 = I32(0x144);
        style = I32(0x134);
    }
    else
    {
        c1 = I32(0x138);
        c2 = I32(0x13c);
        style = I32(0x130);
    }
    char* str1;
    T4BC750Run* runs;
    GetLineInfo_4BD4E0(row, &str1, &runs, &c1, &c2, flag);
    char* str2 = GetLineText2_4BD560(row);
    if (str1 == 0 && str2 == 0)
        return;
    if (str2 != 0)
        len2 = strlen(str2);
    R4BC750 pt;
    MeasureRow_4BCBC0(dc, a2, row, &pt, 0, 0);
    int x0 = pt.l;
    if (I32(0x124) != 0 && I32(0x124) != 6)
        x0 += 5;
    int x2 = I32(0x178) + x0;
    int y = pt.t;
    if (I32(0x194) != 0)
        cv_61c06c(dc, I32(0x194));
    if (str1 != 0)
    {
        char* p = str1;
        T4BC750Run* run = 0;
        int x = x0;
        int off = 0;
        if (runs != 0)
        {
            cv_61C038((void*)dc, I32(0x108 + runs->font_4 * 4));
            run = runs->next_8;
        }
        char simple = 0;
        while (1)
        {
            int n;
            int cnt;
            if (run == 0)
            {
                n = sub_5FF6C5(p);
                simple = 1;
                cnt = strlen(p);
            }
            else
            {
                n = run->end_0 - off + 1;
                char* q = p;
                for (int k = n; k != 0; k--)
                    q = Skip_5FF5E6(q);
                cnt = q - p + 1;
            }
            switch (style)
            {
            case 0:
                cv_61C07C(dc, c1);
                cv_61C078(dc, x, y, p, cnt);
                break;
            case 1:
                cv_61C07C(dc, c1);
                cv_61C078(dc, x - 1, y + 1, p, cnt);
                cv_61C07C(dc, c2);
                cv_61C078(dc, x, y, p, cnt);
                break;
            case 2:
                cv_61C07C(dc, c2);
                cv_61C078(dc, x - 1, y + 1, p, cnt);
                cv_61C07C(dc, c1);
                cv_61C078(dc, x, y, p, cnt);
                break;
            case 3:
                cv_61C07C(dc, c2);
                cv_61C078(dc, x - 1, y + 1, p, cnt);
                cv_61C078(dc, x + 1, y - 1, p, cnt);
                cv_61C07C(dc, c1);
                cv_61C078(dc, x, y, p, cnt);
                break;
            }
            if (simple)
                break;
            off += n;
            char* start = p;
            while (1)
            {
                if (n == 0)
                    break;
                p = Skip_5FF5E6(p);
                --n;
            }
            cv_61C080(dc, start, p - start, size);
            x += size[0];
            if (run != 0)
            {
                cv_61C038((void*)dc, I32(0x108 + run->font_4 * 4));
                run = run->next_8;
            }
        }
    }
    if (I32(0x128) != 7)
    {
        MeasureRow_4BCBC0(dc, a2, row, &pt, 0, 1);
        x2 = pt.l;
        if (I32(0x128) != 0 && I32(0x128) != 6)
            x2 += 5;
    }
    if (0 == str2)
        return;
    if (I32(0x194) != 0)
        cv_61c06c(dc, I32(0x8c));
    switch (style)
    {
    case 0:
        cv_61C07C(dc, c1);
        cv_61C078(dc, x2, y, str2, len2);
        break;
    case 1:
        cv_61C07C(dc, c1);
        cv_61C078(dc, x2 - 1, y + 1, str2, len2);
        cv_61C07C(dc, c2);
        cv_61C078(dc, x2, y, str2, len2);
        break;
    case 2:
        cv_61C07C(dc, c2);
        cv_61C078(dc, x2 - 1, y + 1, str2, len2);
        cv_61C07C(dc, c1);
        cv_61C078(dc, x2, y, str2, len2);
        break;
    case 3:
        cv_61C07C(dc, c2);
        cv_61C078(dc, x2 - 1, y + 1, str2, len2);
        cv_61C078(dc, x2 + 1, y - 1, str2, len2);
        cv_61C07C(dc, c1);
        cv_61C078(dc, x2, y, str2, len2);
        break;
    }
}

// 0x4BCBC0 — place row `row` (a2 = visible slot index) into the 16-byte rect
// a4. Column 2 (a6) takes the +0x128 alignment and the 0x4BD560 text, column 1
// the +0x124 alignment and the slot +0x11C text (both picked by ternaries:
// an if/else pair schedules the mode load differently). When +0x106 limits the
// width, measure the clipped prefix (copied through 0x5FF645) into *a5 (+5 for
// alignments other than 0/6); the rect width is the whole string's extent.
// x follows the alignment (1 left, 2 right, 5 left with overflow pull-back,
// else centred), y the +0x120 vertical mode (3 top, 4 bottom, else centred on
// the +0xFC row count) with a row pitch of +0x158 (+2*+0x19C-1 when set).
// The unused second _mbslen result is kept as a local (the original calls it).
#pragma intrinsic(memset)
MATCH_FUNC(0x4BCBC0)
void TInputPanel::MeasureRow_4BCBC0(int dc, short a2, short row, void* rect, int a5, int a6)
{
    int mode;
    char* str;
    int w1;
    int w2;
    int x;
    int y;
    int h;
    int size[2];
    char buf[256];
    mode = (char)a6 ? I32(0x128) : I32(0x124);
    str = (char)a6 ? GetLineText2_4BD560(row) : GetLineText_11C(row);
    if (str != 0)
    {
        if (*(short*)((char*)this + 0x106) != 0)
        {
            short n = sub_5FF6C5(str);
            if (*(short*)((char*)this + 0x106) > n)
                cv_61C080(dc, str, (short)strlen(str), size);
            else
            {
                memset(buf, 0, sizeof(buf));
                sub_5FF645(buf, str, *(short*)((char*)this + 0x106));
                cv_61C080(dc, str, (short)strlen(buf), size);
            }
            w1 = size[0];
        }
        else
            w1 = 0;
        short n2 = sub_5FF6C5(str);
        cv_61C080(dc, str, (short)strlen(str), size);
        w2 = size[0];
    }
    else
    {
        w1 = 0;
        w2 = 0;
    }
    if (mode != 0 && mode != 6)
        w1 += 5;
    switch (mode)
    {
    case 1:
        x = I32(0x198) + I32(0xc);
        break;
    case 2:
        x = I32(0x14) - I32(0x198) + I32(0xc) - w2 - 7;
        break;
    case 5:
        x = I32(0x198) + I32(0xc);
        if (w1 + 1 >= I32(0x14))
            x += I32(0x14) - w1 - 2;
        break;
    default:
        x = I32(0x14) / 2 - w2 / 2 + I32(0xc);
        break;
    }
    if (I32(0x19c) == 0)
        h = I32(0x158);
    else
        h = I32(0x158) + I32(0x19c) * 2 - 1;
    switch (I32(0x120))
    {
    case 3:
        y = (short)a2 * h + I32(0x198) + I32(0x10) + I32(0x19c);
        break;
    case 4:
        y = I32(0x18) - (field_fc - (short)a2) * h - I32(0x198) + I32(0x10) - I32(0x19c) - 1;
        break;
    default:
        y = (short)a2 * h - field_fc * h / 2 + I32(0x18) / 2 + I32(0x10);
        break;
    }
    R4BC750* r = (R4BC750*)rect;
    r->l = x;
    r->t = y;
    r->r = x + w2 - 1;
    r->b = I32(0x158) + y;
    if (a5)
        *(int*)a5 = w1;
}
#pragma function(memset)

// 0x4BD030 — slot +0x118: insert a row. Allocate a 0x28-byte node, copy the
// row text (clipped to the +0x150 width when set, else whole; an empty string
// when null) and the optional second-column text, store a4/a5 at +0x08/+0x0C
// and link it into the +0xF8 chain: as head when empty, by CompareStringA
// order when +0x174 (sorted) is set, else at `index` (0 = head, >= +0xFC =
// tail). Bump the +0xFC row count, refresh through 0x4BBD30 and slot +0x20.
// Returns 0 when an allocation fails (freeing what was taken), else 1.
// The sorted walk restarts from field_f8 (a reload VC6 CSEs) so the loop keeps
// its own null test; the tail/index walks are top-tested `while (1)` loops.
struct T4BD030Node {
    char* text_0;                 // +0x00
    char* text_4;                 // +0x04
    int value_8;                  // +0x08
    int value_c;                  // +0x0C
    unsigned char flag_10;        // +0x10
    char pad_11[0x24 - 0x11];
    T4BD030Node* next_24;         // +0x24
};
extern "C" __declspec(dllimport) int __stdcall CompareStringA(unsigned long lcid, unsigned long flags,
                                                              const char* s1, int n1, const char* s2, int n2);

MATCH_FUNC(0x4BD030)
int TInputPanel::InsertLine_4BD030(int index, char* text, char* text2, int a4, int a5)
{
    T4BD030Node* node = (T4BD030Node*)sub_5F8FF0(1, 0x28);
    if (node == 0)
        return 0;
    if (*(short*)&field_150 != 0)
        node->text_0 = (char*)sub_5F8FF0(*(short*)&field_150 + 1, 1);
    else if (text == 0)
        node->text_0 = (char*)sub_5F8FF0(1, 1);
    else
        node->text_0 = (char*)sub_5F8FF0(strlen(text) + 1, 1);
    if (node->text_0 == 0)
    {
        Free_5F90B0(node);
        return 0;
    }
    if (text2 != 0)
    {
        node->text_4 = (char*)sub_5F8FF0(strlen(text2) + 1, 1);
        if (node->text_4 == 0)
        {
            Free_5F90B0(node->text_0);
            Free_5F90B0(node);
            return 0;
        }
    }
    if (text == 0)
        *node->text_0 = 0;
    else if (*(short*)&field_150 != 0)
    {
        Hook_5FCB40(node->text_0, text, *(short*)&field_150);
        node->text_0[*(short*)&field_150] = 0;
    }
    else
        strcpy(node->text_0, text);
    if (text2 != 0)
        strcpy(node->text_4, text2);
    node->value_8 = a4;
    node->next_24 = 0;
    node->value_c = a5;
    node->flag_10 = 0;
    T4BD030Node* p = (T4BD030Node*)lines_f8;
    if (p == 0)
        lines_f8 = (T4BD4B0Node*)node;
    else if (I32(0x174) != 0)
    {
        T4BD030Node* prev = 0;
        for (p = (T4BD030Node*)lines_f8; p; prev = p, p = p->next_24)
        {
            if (CompareStringA(0x400, 1, node->text_0, -1, p->text_0, -1) == 1)
            {
                node->next_24 = p;
                if (prev)
                    prev->next_24 = node;
                else
                    lines_f8 = (T4BD4B0Node*)node;
                break;
            }
        }
        if (p == 0)
            prev->next_24 = node;
    }
    else if (index == 0)
    {
        node->next_24 = p;
        lines_f8 = (T4BD4B0Node*)node;
    }
    else if (index >= field_fc)
    {
        while (1)
        {
            T4BD030Node* n = p->next_24;
            if (n == 0)
                break;
            p = n;
        }
        p->next_24 = node;
    }
    else
    {
        int i = 0;
        while (1)
        {
            if (i == index - 1)
                break;
            p = p->next_24;
            i++;
        }
        node->next_24 = p->next_24;
        p->next_24 = node;
    }
    field_fc++;
    UpdateScroll_4BBD30(1);
    SetRedraw_20(1);
    return 1;
}

#endif  // MATCHED_NATIVE

#undef I32


// 0x4B36D0 — replace the +0x100 text buffer for a requested capacity a2.
// Non-positive a2 returns 0. Otherwise free the old +0x100 pointer through
// 0x5F90B0, clear it, allocate (a2+2, 1) through 0x5F8FF0, store the result at
// +0x100, and when allocation failed return its zero. On success store the
// a2 capacity at +0xFC, write a terminator at the new buffer start, clear the
// +0x104 measured length, and return 1.
MATCH_FUNC(0x4B36D0)
int TInputPanel::SetCapacity_4B36D0(int a2)
{
    if (a2 <= 0)
        return 0;
    sub_5F90B0(field_100);
    field_100 = 0;
    char* result = (char*)sub_5F8FF0(a2 + 2, 1);
    field_100 = result;
    if (result == 0)
        return (int)result;
    field_fc = (short)a2;
    *result = 0;
    field_104 = 0;
    return 1;
}

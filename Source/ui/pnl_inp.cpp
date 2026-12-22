// pnl_inp.cpp: TU132 of the original link order (0x4B4570-0x4B5950), low confidence; name: stem.
// Classes: vt:0x622A28; pnl_inp (TInputPanel)
// Assembled by Scripts/tu_move.py from Source/ui/C_pnl_inp.cpp, Source/ui/C_pnl_lst.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_pnl_inp.cpp
#include "C_pnl_inp.hpp"

extern void __cdecl sub_5F90B0(void* p);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);

extern unsigned char g_73e355;
extern void (__stdcall *g_61C318)(int a1, char* a2);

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
#endif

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

#pragma function(memset)

// 0x4BAE80 — slot +0x108: expand the <tag> markup of `text` (0x4BAFB0) into
// the shared 0x73E358 buffer, or a heap buffer of twice the length when that
// would not fit, and hand the result plus its style-run list to slot +0xFC.
extern char g_73E358[];

#include "types/sim/T59C600Tech.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_pnl_txt.hpp"
typedef int (__cdecl *Sprintf1_4BAFB0)(char* dst, const char* fmt, int v);

#pragma intrinsic(memset)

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

#include "ui/C_cluster_4BAE20.hpp"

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

#define I32(o) (*(int*)((char*)this + o))

// Guest-only for now: the bodies need lifted-only callees (0x4BA6E0, 0x4BCBC0)
// and CRT entries the native link lacks; natively Hook_4BA810 stays the weak
// stub it was, and nothing native calls DrawRow_4BC750.

#undef I32

#undef I32
#pragma function(memset)

// ---- from Source/ui/C_pnl_lst.cpp
#include "C_pnl_lst.hpp"
#include "ui/C_pnl_txt.hpp"
#include "C_cluster_4BAE20.hpp"
#include "C_cluster_4AF360.hpp"
#include "ui/C_cluster_49F630.hpp"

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

#include "ui/C_cluster_4BD5A0.hpp"

#include "ui/S4BD400.hpp"   // S4BD400 / Tc4BD400

extern void (__stdcall *cv_61C074)(int a1, int a2);

// S4BSetBulk: ui/C_pnl_lst.hpp

// S4BGetBulk: ui/C_pnl_lst.hpp

// S4BCE50: ui/C_pnl_lst.hpp

#include "ui/C_pnl_lst.hpp"

// 0x51E7F0's 0x1C entry object: the ctor (0x51E7F0) takes (char*, int), the
// accessor (matched 0x51EB90) fills four outputs from the +0x10 entry array at
// index 0, and the destructor (matched 0x51EAE0) releases the +0x0C/+0x08
// buffers.
#include "ui/T51E7F0Entry.hpp"

#include "ui/C_cluster_4B8B20.hpp"

#undef S16
#undef I32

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

#ifndef MATCHED_NATIVE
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

MATCH_FUNC(0x4B4600)
void TInputPanel::SetInt_4B4600(int v)
{
    this->bevelType_188 = v;
}

MATCH_FUNC(0x4B4610)
TInputPanel* TInputPanel::D_4B4610(int flags)
{
    ((Td4b4630*)this)->Other_4b4630();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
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
#pragma intrinsic(strcpy)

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

#pragma function(strcmp)
// 0x4B5690 — flush the +0x1C0 subobject through 0x4BA5C0, clamp both captured
// +0x100/+0x104 shorts against +0xFC-1, store the clamped +0x104, dispatch the
// short-argument 0x4BBF20 setter with the original +0x100 word, then notify
// slot +0x20 with 1.
MATCH_FUNC(0x4B5690)
void TListPanel::ResyncLines_4B5690()
{
    short old100 = topLine_100;
    short old104 = curLine_104;
    SetTextLines_4BA5C0(field_1c0, 0);
    short lim = lineCount_fc;
    if (old104 >= lim)
        old104 = lim - 1;
    curLine_104 = old104;
    if (old100 >= lim)
        topLine_100 = lim - 1;
    Scroll_4BBF20(1, old100, 1);
    SetRedraw_20(1);
}
#pragma intrinsic(strcmp)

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

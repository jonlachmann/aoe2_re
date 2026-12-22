// pnl_edit.cpp: TU131 of the original link order (0x4B2D50-0x4B4570), medium confidence; name: stem.
// Classes: vt:0x622934 nv:0x4B3220; pnl_edit (TEditPanel)
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4B3220.cpp, Source/ui/C_cluster_4B4550.cpp, Source/ui/C_pnl_edit.cpp, Source/ui/C_pnl_inp.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_pnl_edit.cpp
#include "C_pnl_edit.hpp"

extern void (*g_pfn_61c0b8)();
extern void (*g_pfn_61c0bc)();
extern void (__stdcall *g_61C2FC)(void* a1, int a2);

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4b2e30 {
public:
    void Other_4b2e30();
};

// 0x4B2E30 — pnl_edit destructor: reinstall the 0x622934 vtable, hide the
// edit window (+0xF8) unless +0x108 already did, free the +0x100 text buffer,
// then release the +0x164 input context (0x5ED9F4/0x4B2F30, and 0x5ED9EE when
// +0x168 says it was associated), destroy the window if it still exists and
// let the panel-base destructor 0x4A03B0 finish. Same compiler-emitted vptr
// trick as 0x4B7FF0 under VC6; natively the raw-store form is kept.
extern int (__stdcall *g_61C30C)(void* a1);
extern void (__stdcall *g_61C2EC)(void* a1);
extern void __stdcall sub_5ED9F4(int a1, int a2, int a3, int a4);
extern void __stdcall sub_5ED9EE(void* a1, int a2);
extern void __cdecl sub_4B2F30(void* a1, int a2);
#ifndef MATCHED_NATIVE
class B4B2E30 {
public:
    virtual void vslot_00(int a1);
    ~B4B2E30();                    // 0x4A03B0
};
class C_pnl_edit_4B2E30 : public B4B2E30 {
public:
    virtual void vslot_00(int a1);
    ~C_pnl_edit_4B2E30();
    char pad_04[0xf8 - 4];
#else
#include "ui/T4A03B0.hpp"
class C_pnl_edit_4B2E30 {
public:
    ~C_pnl_edit_4B2E30();
    char pad_00[0xf8];
#endif
    void* field_f8;               // +0xF8 edit HWND
    char pad_fc[0x100 - 0xfc];
    int field_100;                // +0x100 text buffer
    char pad_104[0x108 - 0x104];
    int field_108;                // +0x108
    char pad_10c[0x164 - 0x10c];
    int field_164;                // +0x164 input context
    int field_168;                // +0x168
};

// 0x4B3120 — allocate a -0x15 record then configure it with four arguments.
extern void* (__stdcall *g_61C370)(int a1, int a2);
class T4B3120Target {
public:
    void* WndProc_4B3950(int a1, int a2, int a3, int a4);
};

#ifndef MATCHED_NATIVE
// 0x4B3220 — pull the window text into the +0x100 buffer (at most +0xFC
// chars; an overlong text is written back truncated with a beep) and keep the
// selection length at +0x150.
extern int (__stdcall *g_61C280)(void* hwnd, int buf, int n);
extern void (__stdcall *g_61C318)(int a1, char* a2);
extern int (__stdcall *g_61C2F4_e)(void* hwnd, int msg, int* w, int* l);
extern "C" __declspec(dllimport) int __stdcall MessageBeep(unsigned int type);
#endif

extern void (__stdcall *g_61C278)(void* a1, int a2, int a3);
extern void (__stdcall *cv_61C084)(int a1, int a2);
extern void (__stdcall *cv_61C074)(int a1, int a2);
extern void (__stdcall *cv_61C07C)(int a1, int a2);

// 0x4B2F60 — panel-edit setup (11 args): record the edit style (+0x12C), max
// length (+0xFC, +1 for the terminator when positive), font (+0x130) and
// +0x14C, run the panel setup 0x4A0460 (colour 0xFF), then create the child
// EDIT control one pixel inside the panel (style 0x40200044 for style 7 else
// 0x40000080, menu id 1), stash `this` in GWL_USERDATA and subclass it with
// 0x4B3120 (old proc at +0x114). Allocate the +0xFC+2 text buffer (+0x100),
// load the initial text through 0x4B3160, take the BLACK_BRUSH for +0x10C, set
// the white +0x118/+0x120 colours, apply the font (WM_SETFONT) and pick the
// +0x148 format flags (0x2010 for style 7 else 0x2020; the dead 0x2000 store
// stays because the if/else assigns in both arms). Returns 1, 0 on failure.
// Guest-only: the USER32/GDI32 imports are not in the native link.
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) void* __stdcall CreateWindowExA(unsigned long ex, const char* cls,
    const char* name, unsigned long style, int x, int y, int w, int h, void* parent, void* menu,
    void* inst, void* param);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(void* hwnd, int index, long v);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(void* hwnd, int index);
extern "C" __declspec(dllimport) void* __stdcall GetStockObject(int i);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(void* hwnd, unsigned msg, unsigned w, long l);
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);   // calloc
extern char s_edit_6536F8[];                                 // "edit"
extern long __stdcall WndProc_4B3120(void* hwnd, unsigned msg, unsigned w, long l);

extern "C" __declspec(dllimport) int __stdcall MoveWindow(void* hwnd, int x, int y, int w,
    int h, int repaint);
extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics(int index);

// 0x4B4400 — copy the window text (0x4B3220) into out (n bytes, cleared)
// without leading and trailing (multi-byte) spaces; returns out.
// Matched with the trailing-space loop as `while (1) { ...; if (space)
// continue; return out; }` (top-tested header kept, no rotation).
extern "C" int __cdecl Ismbcspace_5FD716(unsigned int c);
extern "C" char* __cdecl Mbsinc_5FF5E6(const char* p);
extern "C" char* __cdecl Mbsdec_5FF5FD(const char* start, const char* p);
extern "C" char* __cdecl Mbsnbcpy_5FF645(char* dst, const char* src, unsigned int n);

// 0x4B44F0 — give the edit window the keyboard focus when this panel has it.
extern "C" __declspec(dllimport) void* __stdcall GetFocus(void);
extern "C" __declspec(dllimport) void* __stdcall SetFocus(void* hwnd);

#endif

// 0x4B3550 — when the id argument is 0xF029, cancel the timer on the object
// and re-run the 4B2F30 cleanup.
extern int (__stdcall *g_61C314)(void* a1, int a2);

// 0x4B2F30 — free helper: look the input up through 0x5ED9FA and, when it is
// non-null, notify the 0x61C2F4 callback with kind 0x282 and count
// (a2 != 0) + 1.
extern int __stdcall sub_5ED9FA(int a1);
extern int (__stdcall *g_61C2F4)(void* hwnd, int msg, void* w, void* l);  // SendMessageA

// 0x4B3330 — slot +0xD0 (focus): remember the IME open state when losing
// focus, run the base 0x4A1E20, then move the Win32 focus to the edit window
// (attaching/opening its IME context and arming the 0xF029 timer 0x4B3550)
// or back to the draw area's window; pull the text when focus was lost,
// select all on gain (+0x14C), hide the window when unfocused (+0x108), and
// notify the parent (slot +0xC4, code 3 gained / 4 lost).
extern int __stdcall sub_5ED9E8(int himc);                  // ImmGetOpenStatus
extern int __stdcall sub_5ED9E2(void* hwnd);                // ImmGetContext
extern int __stdcall sub_5ED9D6(int hwnd, int himc);        // ImmAssociateContext
extern int __stdcall sub_5ED9DC(int himc, int open);        // ImmSetOpenStatus
extern void __stdcall sub_4B3550(void* a1, int a2, int a3, int a4);
extern void* (__stdcall *g_61C39C)();                       // GetFocus
extern int (__stdcall *g_61C300)(void* hwnd);               // SetFocus
extern int (__stdcall *g_61C304)(void* hwnd, int id, int ms, void* proc); // SetTimer
extern int g_73E344;
extern int g_73E348;
extern int g_73E34C;

// sub_4B3830 (VA 0x4B3830) - member: stores three args at +0x168, +360, +364.

// 0x4B3950 — subclassed edit-control window procedure (hwnd, msg, wParam,
// lParam). While the control (+0xF8) is live, focused (+0x6C, +0x70) and not
// suspended (+0x108):
//   WM_KEYDOWN   -> offer the key to the +0x40 parent (slot +0x48) first; Tab
//                   reports Alt/Ctrl/Shift through slot +0x58 under the
//                   0x73E348 flag, Enter/Esc go to parent slot +0xC4 (Esc
//                   falls back to EM_UNDO), all returning 0;
//   WM_KEYUP Tab -> swallowed; WM_PAINT -> invalidate then default;
//   WM_ERASEBKGND -> fill the client rect with the +0x10C brush, return 1;
//   WM_CHAR      -> 0x4B3DB0 filter, 0 swallows it;
//   WM_SYSKEYDOWN -> unless +0x164/+0x168 are both set, refocus and repost it to
//                   the owner window (+0x20 -> +0x04); return 0;
//   WM_MOUSEMOVE -> app cursor bookkeeping, then forward the panel-relative
//                   point to parent slot +0x74.
// Everything else (and the fall-throughs) goes to the original proc at +0x114,
// repainting when EM_GETSEL changed across the call; WM_PASTE then runs
// 0x4B3220 and hides the cursor, mouse buttons are re-sent to the 0x66EA48
// manager's current target (slot +0x48) in owner coordinates.
// The catalog splits this function at 0x4B3C30 (0x4B3C30..0x4B3DAE is its
// tail); data/size_overrides.json gives match.py the whole 1118-byte body, so
// the 0x4B3C30 catalog entry is covered here.
// Guest-only: the callees (0x4A1C10 as thiscall, 0x4B3220, 0x4B3DB0) and the
// USER32 slots are not in the native link, and nothing native calls it.
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int g_664508;
extern int g_73E348;
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int vk);
extern int (__stdcall *g_61C2F4)(void* hwnd, int msg, void* w, void* l);  // SendMessageA
extern int (__stdcall *cv_61C038)(int dc, int obj);                    // SelectObject
extern int (__stdcall *g_61C2C4)(void* hwnd, TRect* r);                 // GetClientRect
extern int (__stdcall *g_61C294)(int dc, TRect* r, int brush);          // FillRect
extern int (__stdcall *g_61C300)(void* hwnd);                                 // SetFocus
extern int (__stdcall *g_61C32C)(void* hwnd, int msg, int w, unsigned int l); // PostMessageA
extern int (__stdcall *g_61C364)(int proc, void* hwnd, int msg, int w, unsigned int l);  // CallWindowProcA
extern int (__stdcall *g_61C2CC)(void* hwnd);                                 // UpdateWindow
extern int (__stdcall *g_61C284)(void* cursor);                               // SetCursor

#endif  // MATCHED_NATIVE

#ifndef MATCHED_NATIVE  // guest-only like 0x4B3950 (USER32 imports, 0x73E34C)
// 0x4B3DB0 — WM_CHAR filter for the edit control (returns 1 to let the key
// through, 0 to swallow it). The second byte of a refused DBCS lead byte
// (flag 0x73E34C) is swallowed silently; Tab is swallowed, Enter only passes
// in the multi-line style 7, Backspace always passes. Otherwise refresh the
// text copy (0x4B3220) and refuse (MessageBeep) when the buffer is full (one
// byte short for a DBCS lead byte). Then filter by the +0x12C style: 1..3
// numeric (digits, a leading '-' unless style 3, '.' only in style 1), 4..5
// file name ('.' only in style 4; no \ : / " * ? > < |), 6 path (':' only
// as the second character; no / " * ? > < |), 8 a number 0..10. Every
// refusal beeps.
// WIP: semantics and layout are right (case order = body order, 8 first); VC6
// cross-jumps the style-3 '-' refusal into the shared "jne accept; beep" tail of
// the 4/5/6 lists, and loads the accept value 1 into eax for the "+0x12C == 1"
// and "+0x104 == 1" compares (original: cmp mem,1 into one shared accept
// block). Break/goto-reject variants moved the merging elsewhere.
// W8: the original has ONE accept block (inside case 6, after the ':' test;
// case 4/5 jumps into case 6's '|' test) but keeps four in-switch beep/return-0
// copies unmerged. A single `accept:` label there (117) cross-jumps those beeps;
// an inline Beep0() helper for them: identical code (63).
extern int g_73E34C;
extern "C" __declspec(dllimport) int __stdcall IsDBCSLeadByte(unsigned char c);
extern "C" int __cdecl Mbscmp_5FF55F(const char* a, const char* b);
extern "C" char* __cdecl Mbschr_5FF4EC(const char* s, unsigned int c);
extern char s_10_653700[];                                  // "10"
#endif  // MATCHED_NATIVE

// 0x4B4030 — pnl_edit::draw: clear +0x38; when visible, pre-draw (slot +0x28)
// and paint the background (focused +0x10C: the +0x128 colour's palette
// index; else the parent's background, slot +0x3C for frame styles 2..7 or
// +0x34 when the parent has no +0x84; else colour +0xF3), then the +0x154
// frame style (1 frame, 2/5 two-colour, 3/6 four-colour, 4/7 six-colour
// bevels from +0x158..+0x15D). When the edit window is active: focused it is
// shown and invalidated; unfocused it is hidden and
// its text drawn on the area's DC (shadow +0x11C offset by one, text +0x118).
// VC6 tail-duplicates the final post-draw into the show-window branch.
#ifndef MATCHED_NATIVE
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
extern "C" __declspec(dllimport) unsigned int __stdcall GetNearestPaletteIndex(int pal, unsigned int color);
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(int dc, int rgn);
extern "C" __declspec(dllimport) int __stdcall SelectObject(int dc, int obj);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(int dc, int mode);
extern "C" __declspec(dllimport) unsigned int __stdcall SetTextColor(int dc, unsigned int color);
extern "C" __declspec(dllimport) int __stdcall DrawTextExA(int dc, char* text, int n, TRect* r,
                                                           unsigned int fmt, void* params);
#endif  // MATCHED_NATIVE

// ---- from Source/ui/C_pnl_inp.cpp
#include "C_pnl_inp.hpp"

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
extern char s_10_653700[];                                  // "10"
#include "ui/C_pnl_txt.hpp"

// 0x4BAE80 — slot +0x108: expand the <tag> markup of `text` (0x4BAFB0) into
// the shared 0x73E358 buffer, or a heap buffer of twice the length when that
// would not fit, and hand the result plus its style-run list to slot +0xFC.
extern char g_73E358[];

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
#include "ui/C_pnl_txt.hpp"
typedef int (__cdecl *Sprintf1_4BAFB0)(char* dst, const char* fmt, int v);

// Callee owners reached from the +0x40 subobject (duplicated as minimal class
// declarations so the mangled symbols resolve to the matched bodies).
#include "ui/C_cluster_47DA00.hpp"
// 0x49F620 is a linker-folded "return [this+0x10]" body: here it reads the
// parent panel's +0x10 (y) word, not the 0x66EA48 panel system that owns the
// name (TPanelSystem::GetCurrentPanel_49F620). View TPnlInpParent49F620 in
// ui/C_pnl_inp_views.hpp; host/matched_pe_aliases.cpp forwards it to the matched body.

extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);
extern int (__stdcall *g_61C098)(void* a1);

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
extern int (__stdcall *cv_61C038)(void* a1, int a2);                // SelectObject
extern void* (__stdcall *g_61C2B0)(void* a1);                       // GetDC
extern void (__stdcall *g_61C2B4)(void* a1, void* a2);              // ReleaseDC
extern int (__stdcall *g_61C0A0)(int hdc, T4BA810Metrics* tm);      // GetTextMetricsA
extern void (__stdcall *cv_61C080)(int hdc, char* text, int len, int* size);  // GetTextExtentPoint32A
extern void (__stdcall *cv_61c06c)(int a1, int a2);                 // SelectClipRgn
extern void (__stdcall *cv_61C078)(int hdc, int x, int y, char* text, int len);  // TextOutA
extern int g_73F360;
extern int g_73F35C;
extern char g_64DB20;                                               // " "

#define I32(o) (*(int*)((char*)this + o))

// Guest-only for now: the bodies need lifted-only callees (0x4BA6E0, 0x4BCBC0)
// and CRT entries the native link lacks; natively Hook_4BA810 stays the weak
// stub it was, and nothing native calls DrawRow_4BC750.
#ifndef MATCHED_NATIVE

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

#endif  // MATCHED_NATIVE

#undef I32

#undef I32

// ---- from Source/ui/C_cluster_4B3220.cpp
// C_cluster_4B3220 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_4B3220.hpp"
#include "matched_mem.h"

// 0x4B32E0 — run the setup helper and return the dword at +0x100.
class T4B3220 {
public:
    void ReadWindowText_4B3220();
};

// ---- from Source/ui/C_cluster_4B4550.cpp
#include "C_cluster_4B4550.hpp"

extern "C" int __stdcall ImmGetOpenStatus(void*);
extern void (*g_pfn_61c0b0)();


// 0x4B2D50 — panel-edit reset constructor: run the base 0x4A0270 init and
// zero the +0xF8/+0x100/+0xFC/+0x10C/+0x114..+0x128/+0x150/+0x158..+0x15D/
// +0x160..+0x170 block, set the +0x108/+0x154 flags to 1, the +0xF2 mode
// byte to 0xA and return this. Source order is ctor-shaped: the vtable store
// and +0x80 = 1 come first (VC6 sinks them below the zero stores); putting
// them at the end hoists the vtable store above the zeros instead.
MATCH_FUNC(0x4B2D50)
TEditPanel* TEditPanel::Init_4B2D50()
{
    this->Hook_4A0270();
    *(int*)((char*)this) = 0x622934;
    handle_mouse_80 = 1;
    hwnd_f8 = 0;
    text_100 = 0;
    maxLen_fc = 0;
    field_10C = 0;
    field_114[0] = 0;
    field_114[1] = 0;
    field_114[2] = 0;
    field_114[3] = 0;
    field_114[4] = 0;
    field_114[5] = 0;
    field_150 = 0;
    array_158[0] = 0;
    array_158[1] = 0;
    array_158[2] = 0;
    array_158[3] = 0;
    array_158[4] = 0;
    array_158[5] = 0;
    border_160 = 0;
    field_164 = 0;
    field_168 = 0;
    field_16C = 0;
    field_170 = 0;
    field_108 = 1;
    field_154 = 1;
    panel_type_f2 = 0xA;
    return this;
}

MATCH_FUNC(0x4B2E10)
TEditPanel* TEditPanel::D_4B2E10(int flags)
{
    ((Td4b2e30*)this)->Other_4b2e30();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4B2E30)
C_pnl_edit_4B2E30::~C_pnl_edit_4B2E30()
{
#ifdef MATCHED_NATIVE
    *(int*)this = 0x622934;
#endif
    if (field_f8 != 0 && field_108 == 0)
    {
        g_61C2FC(field_f8, 0);
        field_108 = 1;
    }
    if (field_100 != 0)
    {
        sub_5F90B0((void*)field_100);
        field_100 = 0;
    }
    if (field_f8 != 0)
    {
        if (field_164 != 0)
        {
            sub_5ED9F4(field_164, 0x15, 4, 0);
            sub_4B2F30(field_f8, 0);
            if (field_168 != 0)
                sub_5ED9EE(field_f8, field_164);
            field_164 = 0;
        }
        if (g_61C30C(field_f8))
            g_61C2EC(field_f8);
        field_f8 = 0;
    }
#ifdef MATCHED_NATIVE
    ((T4A03B0*)this)->Other_4A03B0();
#endif
}

#pragma function(strcpy)
MATCH_FUNC(0x4B2F30)
void __cdecl sub_4B2F30(void* a1, int a2)
{
    void* p = (void*)sub_5ED9FA((int)a1);
    if (p != 0)
        g_61C2F4(p, 0x282, (void*)((a2 != 0) + 1), 0);
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4B2F60)
int TEditPanel::Setup_4B2F60(void* area, void* parent, int x, int y, int w, int h, int font,
                         short maxlen, char* text, int style, int a11)
{
    editStyle_12c = style;
    if (maxlen > 0)
        maxlen++;
    maxLen_fc = maxlen;
    font_130 = font;
    field_14c = a11;
    if (!Setup_4A0460((int)area, (int)parent, x, y, w, h, 0xff))
        return 0;
    unsigned long ws = (editStyle_12c == 7) ? 0x40200044 : 0x40000080;
    hwnd_f8 = CreateWindowExA(0, s_edit_6536F8, 0, ws, x + 1, y + 1, w - 2, h - 2,
        ((TDrawArea*)area)->Wnd_4, (void*)1, **(void***)render_area_20, 0);
    if (hwnd_f8 == 0)
        return 0;
    SetWindowLongA(hwnd_f8, -21, (long)this);
    field_114[0] = GetWindowLongA(hwnd_f8, -4);
    SetWindowLongA(hwnd_f8, -4, (long)WndProc_4B3120);
    text_100 = (char*)sub_5F8FF0(maxLen_fc + 2, 1);
    if (text_100 == 0)
        return 0;
    *text_100 = 0;
    textLen_104 = 0;
    if (text != 0 && *text != 0)
        SetText_4B3160(text);
    field_10C = (int)GetStockObject(4);
    field_114[1] = 0xffffff;
    field_114[3] = 0xffffff;
    field_114[5] = 0;
    field_114[2] = 0;
    field_114[4] = 0;
    if (font_130 != 0)
        SendMessageA(hwnd_f8, 0x30, font_130, 0);
    formatFlags_148 = 0x2000;
    if (editStyle_12c == 7)
        formatFlags_148 = 0x2010;
    else
        formatFlags_148 = 0x2020;
    return 1;
}
#endif
#pragma intrinsic(strcpy)

MATCH_FUNC(0x4B3120)
void* __stdcall sub_4B3120(int a1, int a2, int a3, int a4)
{
    void* p = g_61C370(a1, -0x15);
    if (p)
        return ((T4B3120Target*)p)->WndProc_4B3950(a1, a2, a3, a4);
    return 0;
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

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4B3220)
void TEditPanel::ReadWindowText_4B3220()
{
    int end;
    int start;
    if (hwnd_f8)
    {
        g_61C280(hwnd_f8, (int)text_100, maxLen_fc + 1);
        textLen_104 = strlen(text_100);
        text_100[maxLen_fc - 1] = 0;
        if (textLen_104 > maxLen_fc - 1)
        {
            g_61C318((int)hwnd_f8, text_100);
            MessageBeep(0xffffffff);
        }
        start = 0;
        end = 0;
        g_61C2F4_e(hwnd_f8, 0xb0, &start, &end);
        field_150 = end - start;
    }
}
#endif

MATCH_FUNC(0x4B32E0)
int C_cluster_4B3220::M_4B32E0()
{
    ((T4B3220*)this)->ReadWindowText_4B3220();
    return field_100;
}

MATCH_FUNC(0x4B32F0)
void TEditPanel::SetActive_4B32F0(int a1)
{
    this->SetActive_4A07A0(a1);
    if (hwnd_f8 != 0 && active_6c == 0) {
        g_61C2FC(hwnd_f8, 0);
        field_108 = 1;
    }
}

#pragma function(strcpy)
MATCH_FUNC(0x4B3330)
void TEditPanel::Focus_4B3330(int on)
{
    int had = have_focus_78;
    if (!on && field_164 && field_168 && field_170)
        field_16C = sub_5ED9E8(field_164);
    Focus_4A1E20(on);
    if (hwnd_f8) {
        void* f = g_61C39C();
        if (have_focus_78) {
            if (f != hwnd_f8)
                g_61C300(hwnd_f8);
            if (!field_164) {
                if (field_168)
                    field_164 = sub_5ED9E2(hwnd_f8);
                else
                    field_164 = sub_5ED9D6((int)hwnd_f8, 0);
            }
            if (field_164 && field_168) {
                if (field_16C)
                    g_73E344 = sub_5ED9DC(field_164, 1);
                else
                    g_73E344 = sub_5ED9DC(field_164, 0);
                g_61C304(hwnd_f8, 0xF029, 1, (void*)sub_4B3550);
                sub_5ED9F4(field_164, 0x15, 4, 0);
            }
        } else if (f == hwnd_f8 && f != render_area_20->Wnd_4) {
            if (field_164 && field_168) {
                sub_5ED9F4(field_164, 0x15, 4, 0);
                sub_4B2F30(hwnd_f8, 0);
            }
            g_61C300(render_area_20->Wnd_4);
        }
    }
    if (had && !have_focus_78) {
        ReadWindowText_4B3220();
        SetRedraw_20(1);
    }
    if (hwnd_f8 && have_focus_78 && !had && field_14c)
        g_61C2F4(hwnd_f8, 0xB1, 0, (void*)-1);
    if (!g_73E348 && hwnd_f8 && !have_focus_78 && !field_108) {
        g_61C2FC(hwnd_f8, 0);
        field_108 = 1;
    }
    if (have_focus_78) {
        g_73E34C = 0;
        parent_40->Notify_C4(this, 3, 0, 0);
    } else
        parent_40->Notify_C4(this, 4, 0, 0);
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
MATCH_FUNC(0x4B3550)
void __stdcall sub_4B3550(void* a1, int a2, int a3, int a4)
{
    if (a3 == 0xF029)
    {
        g_61C314(a1, 0xF029);
        sub_4B2F30(a1, 1);
    }
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
#ifndef MATCHED_NATIVE
// 0x4B3580 — geometry for the static-text edit: forward the four origin/size
// words to the matched 4A0630, then if the +0xF8 window exists move it into
// the panel box (+0x160 border, +0x0C/+0x10 origin, +0x14/+0x18 extent) with
// repaint only when +0x108 is clear and +0x70/+0x6C are set. Then update the
// +0x138/+0x13C/+0x140/+0x144 text rectangle against +0x90/+0x94/+0x98/+0x9C
// and the +0x160 border: style 7 adds the +0x15 metric and one-pixel lead,
// otherwise it uses the 8-pixel lead. Returns +0x160 normally, or the
// +0x9C-derived height in style 7.
// Matched with Scripts/permute (inlined temporaries b = border_160 and
// v8 = rect_l_90; re-read border_160/rect_l_90 directly).
MATCH_FUNC(0x4B3580)
int TEditPanel::SetPosition_4B3580(int a2, int a3, int a4, int a5)
{
    SetPosSize_4A0630(a2, a3, a4, a5);
    if (hwnd_f8 != 0)
    {
        int repaint;
        if (field_108 == 0 && visible_70 != 0 && active_6c != 0)
            repaint = 1;
        else
            repaint = 0;
        MoveWindow(hwnd_f8, x_0c + border_160, y_10 + border_160,
                   width_14 - border_160 * 2 - 1, height_18 - border_160 * 2 - 1, repaint);
    }
    if (editStyle_12c == 7)
    {
        field_138 = rect_l_90 + border_160 + 1;
        field_13c = border_160 + rect_t_94;
        field_140 = rect_r_98 - border_160 - GetSystemMetrics(21) - 1;
        field_144 = rect_b_9c - border_160;
        return field_144;
    }
    field_138 = rect_l_90 + border_160 + 8;
    field_13c = border_160 + rect_t_94;
    field_140 = rect_r_98 - border_160;
    field_144 = rect_b_9c - border_160;
    return border_160;
}
#endif
#pragma intrinsic(strcpy)

// 0x4B3690 — slot 8: clear the +0x6c flag then free the +0xf8 block.
MATCH_FUNC(0x4B3690)
void TEditPanel::Hide_4B3690(int a1)
{
    this->Hook_4A08C0(1);
    if (active_6c != 0 && a1 != 0 && hwnd_f8 != 0 && field_108 == 0)
        g_61C278(hwnd_f8, 0, 1);
}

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

// 0x4B3740 — store two arguments then vtable call with constant one.
MATCH_FUNC(0x4B3740)
void TEditPanel::M_4B3740(int a1, int a2)
{
    this->field_114[1] = a1;      // +0x118
    this->field_114[2] = a2;      // +0x11C
    SetRedraw_20(1);
}

// 0x4B3760 — seven-argument display configuration: store +0x154 and the six
// +0x158..+0x15D bytes, map the first argument to +0x160 (1/2/5 -> 1,
// 3/6 -> 2, 4/7 -> 3, otherwise 0 — the 0x4B3808 table groups a1-1 values
// 0/1/4 -> 1, 2/5 -> 2 and 3/6 -> 3), propagate the four +0x0C..+0x18 values
// through slot +0x0C, then notify through slot +0x20 with 1.
MATCH_FUNC(0x4B3760)
void TEditPanel::SetDisplay_4B3760(int a1, unsigned char a2, unsigned char a3, unsigned char a4,
                         unsigned char a5, unsigned char a6, unsigned char a7)
{
    field_154 = a1;
    array_158[0] = a2;
    array_158[1] = a3;
    array_158[2] = a4;
    array_158[3] = a5;
    array_158[4] = a6;
    array_158[5] = a7;
    switch (a1 - 1)
    {
    case 0:
    case 1:
    case 4:
        border_160 = 1;
        break;
    case 2:
    case 5:
        border_160 = 2;
        break;
    case 3:
    case 6:
        border_160 = 3;
        break;
    default:
        border_160 = 0;
        break;
    }
    SetPosSize_0C(x_0c, y_10, width_14, height_18);
    SetRedraw_20(1);
}

#pragma function(strcpy)
MATCH_FUNC(0x4B3830)
void TEditPanel::M_4B3830(int a, int b, int c)
{
    field_168 = a;
    field_16C = b;
    field_170 = c;
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
// 0x4B3860 — four-argument panel-edit dispatcher. When the guard chain
// (+0xF8, +0x6C, +0x70 set, +0x108 clear) passes, switch on a2:
//   7     -> return M_4A0CD0(a1, 7, a3, a4);
//   0x111 -> when a4 equals +0xF8 and HIWORD(a3) is 0x400 (the WORD cast
//            keeps shr+cmp; a bare (a3>>16)==0x400 folds to and/cmp), replay
//            g_61C278(+0xF8, 0, 1) and fall through to the default;
//   0x133 -> when +0x10C is set and a4 equals +0xF8, replay the
//            g_61C084(+0x128, a3), g_61C074(a3, 2), g_61C07C(a3, +0x120)
//            triple and return +0x10C;
// default -> M_4A0CD0(a1, a2, a3, a4).
MATCH_FUNC(0x4B3860)
int TEditPanel::HandleInput_4B3860(int a1, int a2, unsigned int a3, int a4)
{
    if (hwnd_f8 != 0 && active_6c != 0 && visible_70 != 0 && field_108 == 0)
    {
        switch (a2)
        {
        case 7:
            return TPanel::M_4A0CD0(a1, 7, a3, a4);
        case 0x111:
            if (a4 == (int)hwnd_f8 && (unsigned short)(a3 >> 16) == 0x400)
                g_61C278(hwnd_f8, 0, 1);
            break;
        case 0x133:
            if (field_10C != 0 && a4 == (int)hwnd_f8)
            {
                cv_61C084(a3, field_114[5]);
                cv_61C074(a3, 2);
                cv_61C07C(a3, field_114[3]);
                return field_10C;
            }
            break;
        }
    }
    return TPanel::M_4A0CD0(a1, a2, a3, a4);
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4B3950)
int TEditPanel::WndProc_4B3950(void* hwnd, unsigned int msg, int wparam, unsigned int lparam)
{
    int pt[2];
    int a4;
    TRect rc;
    if (hwnd_f8 != 0 && active_6c != 0 && visible_70 != 0 && field_108 == 0)
    {
        switch (msg)
        {
        case 0x100:
            if (parent_40 != 0)
            {
                if (parent_40->M_4A0CD0((int)hwnd, msg, wparam, lparam))
                    return 0;
                if (wparam == 9)
                {
                    int alt = GetKeyState(0x12) < 0;
                    int ctrl = GetKeyState(0x11) < 0;
                    int shift = GetKeyState(0x10) < 0;
                    g_73E348 = 1;
                    Key_58(9, lparam, alt, ctrl, shift);
                    g_73E348 = 0;
                    return 0;
                }
                if (wparam == 0xd)
                {
                    parent_40->Notify_C4(this, 0, 0, 0);
                    return 0;
                }
                if (wparam == 0x1b)
                {
                    if (parent_40->Notify_C4(this, 1, 0, 0) == 0)
                        g_61C2F4(hwnd_f8, 0xc7, 0, 0);
                    return 0;
                }
            }
            else if (wparam == 0x1b)
            {
                g_61C2F4(hwnd_f8, 0xc7, 0, 0);
                return 0;
            }
            break;
        case 0x101:
            if (wparam == 9)
                return 0;
            break;
        case 0xf:
            g_61C278(hwnd, 0, 1);
            break;
        case 0x14:
            if (field_10C != 0)
            {
                cv_61C038(wparam, field_10C);
                g_61C2C4(hwnd, &rc);
                g_61C294(wparam, &rc, field_10C);
                return 1;
            }
            break;
        case 0x102:
            if (FilterChar_4B3DB0(wparam) == 0)
                return 0;
            break;
        case 0x104:
            if (field_164 == 0 || field_168 == 0)
            {
                g_61C300(render_area_20->Wnd_4);
                g_61C32C(render_area_20->Wnd_4, 0x104, wparam, lparam);
            }
            return 0;
        case 0x200:
            if (g_game_6645c4->field_1f8 == 0)
            {
                g_664508 = 1;
                g_game_6645c4->M_41F920();
            }
            if (parent_40 != 0)
            {
                int a5;
                M_4A1C10(wparam, lparam, pt, &a4, &a5);
                parent_40->MouseMove_74(x_0c + pt[0], y_10 + pt[1], a4, a5);
            }
            break;
        }
    }
    int sel = 0;
    int s1 = 0;
    int e1 = 0;
    int s2 = 0;
    int e2 = 0;
    if (hwnd_f8 != 0 && msg != 0xb0)
    {
        sel = 1;
        g_61C2F4(hwnd_f8, 0xb0, &s1, &e1);
    }
    int r = g_61C364(field_114[0], hwnd, msg, wparam, lparam);
    if (sel)
    {
        g_61C2F4(hwnd_f8, 0xb0, &s2, &e2);
        if (s2 != s1 || e2 != e1)
        {
            g_61C278(hwnd_f8, 0, 1);
            g_61C2CC(hwnd_f8);
        }
    }
    if (msg == 0x302)
    {
        ReadWindowText_4B3220();
        if (g_game_6645c4->field_1f8 == 0 && g_664508 == 0)
            g_61C284(0);
    }
    else if (msg == 0x201 || msg == 0x202 || msg == 0x204 || msg == 0x205)
    {
        int x = (unsigned short)lparam + x_0c;
        int y = (unsigned short)(lparam >> 16) + y_10;
        TPanel* t = (TPanel*)g_panel_system_66ea48.GetCurrentPanel_49F620();
        r = t->M_4A0CD0((int)render_area_20->Wnd_4, msg, wparam,
                      (unsigned short)x | ((unsigned long)(unsigned short)y << 16));
    }
    return r;
}
#endif
#pragma intrinsic(strcpy)

#pragma function(strcpy)
#ifndef MATCHED_NATIVE
WIP_FUNC(0x4B3DB0)
int TEditPanel::FilterChar_4B3DB0(int ch)
{
    if (g_73E34C)
    {
        g_73E34C = 0;
        return 0;
    }
    if (ch == 9)
        return 0;
    if (ch == 13)
    {
        if (editStyle_12c != 7)
            return 0;
    }
    else if (ch == 8)
        return 1;
    ReadWindowText_4B3220();
    if (!field_150 && textLen_104 >= maxLen_fc - 1)
    {
        MessageBeep(0xffffffff);
        return 0;
    }
    if (!field_150 && textLen_104 >= maxLen_fc - 2 && IsDBCSLeadByte(ch))
    {
        g_73E34C = 1;
        MessageBeep(0xffffffff);
        return 0;
    }
    switch (editStyle_12c)
    {
    case 8:
        if (textLen_104 < 2 && ch >= '0' && ch <= '9')
            return 1;
        if (textLen_104 != 2 || ch != '0')
            break;
        if (Mbscmp_5FF55F(s_10_653700, text_100) == 0)
            return 1;
        MessageBeep(0xffffffff);
        return 0;
    case 1:
    case 2:
    case 3:
        ReadWindowText_4B3220();
        if (ch >= '0' && ch <= '9')
            return 1;
        if (ch == '-')
        {
            if (*text_100 != 0)
                break;
            if (editStyle_12c != 3)
                return 1;
            MessageBeep(0xffffffff);
            return 0;
        }
        if (ch != '.')
            break;
        if (!Mbschr_5FF4EC(text_100, ch))
            break;
        if (editStyle_12c == 1)
            return 1;
        MessageBeep(0xffffffff);
        return 0;
    case 4:
    case 5:
        ReadWindowText_4B3220();
        if (ch == '.')
        {
            if (editStyle_12c != 4)
                break;
            if (!Mbschr_5FF4EC(text_100, ch))
                return 1;
            MessageBeep(0xffffffff);
            return 0;
        }
        if (ch == '\\' || ch == ':' || ch == '/' || ch == '"' || ch == '*' ||
            ch == '?' || ch == '>' || ch == '<' || ch == '|')
            break;
        return 1;
    case 6:
        ReadWindowText_4B3220();
        if (ch == ':')
        {
            if (textLen_104 != 1)
                break;
            return 1;
        }
        if (ch == '/' || ch == '"' || ch == '*' || ch == '?' || ch == '>' ||
            ch == '<' || ch == '|')
            break;
        return 1;
    case 7:
        return 1;
    default:
        return 1;
    }
    MessageBeep(0xffffffff);
    return 0;
}
#endif
#pragma intrinsic(strcpy)

#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4B4030)
void TEditPanel::Draw_4B4030()
{
    need_redraw_38 = 0;
    if (!visible_70)
        return;
    BeginDraw_28(0);
    if (field_10C && active_6c && have_focus_78)
    {
        unsigned char c = (unsigned char)GetNearestPaletteIndex(
            ((int*)render_area_20->DrawSystem_0)[2], field_114[5]);
        render_area_20->Fill_460180(clip_rect_24, c);
    }
    else if (parent_40)
    {
        if (field_154 >= 2 && field_154 <= 7)
            parent_40->DrawBackground_3C(clip_rect_24);
        else if (!parent_40->just_drawn_84)
            parent_40->DrawBackground_34(clip_rect_24);
    }
    else
        render_area_20->Fill_460180(clip_rect_24, color_f3);
    if (field_154)
    {
        if (render_area_20->Lock_45FD90(0x653704, 1))
        {
            switch (field_154)
            {
            case 1:
                render_area_20->FrameRect_461130(x_0c, y_10, x_0c + width_14 - 1,
                                           y_10 + height_18 - 1, array_158[0]);
                break;
            case 2:
                render_area_20->Bevel2_461590(x_0c, y_10, x_0c + width_14 - 1,
                                        y_10 + height_18 - 1, array_158[5], array_158[0]);
                break;
            case 3:
                render_area_20->Bevel4_461640(x_0c, y_10, x_0c + width_14 - 1,
                                        y_10 + height_18 - 1, array_158[5], array_158[4],
                                        array_158[1], array_158[0]);
                break;
            case 4:
                render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1,
                                        y_10 + height_18 - 1, array_158[5], array_158[4],
                                        array_158[3], array_158[2], array_158[1], array_158[0]);
                break;
            case 5:
                render_area_20->Bevel2_461590(x_0c, y_10, x_0c + width_14 - 1,
                                        y_10 + height_18 - 1, array_158[0], array_158[5]);
                break;
            case 6:
                render_area_20->Bevel4_461640(x_0c, y_10, x_0c + width_14 - 1,
                                        y_10 + height_18 - 1, array_158[0], array_158[1],
                                        array_158[4], array_158[5]);
                break;
            case 7:
                render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1,
                                        y_10 + height_18 - 1, array_158[0], array_158[1],
                                        array_158[2], array_158[3], array_158[4], array_158[5]);
                break;
            }
        }
        render_area_20->Unlock_45FE10(0x653704);
    }
    if (hwnd_f8 && active_6c)
    {
        if (have_focus_78)
        {
            if (field_108)
            {
                g_61C2FC(hwnd_f8, 5);
                g_61C278(hwnd_f8, 0, 1);
                field_108 = 0;
            }
        }
        else
        {
            if (!field_108)
            {
                g_61C2FC(hwnd_f8, 0);
                field_108 = 1;
            }
            int dc = render_area_20->GetDC_45FE50(0x653704);
            if (dc)
            {
                SelectClipRgn(dc, clip_rgn_8c);
                int old = SelectObject(dc, font_130);
                SetBkMode(dc, 1);
                SetTextColor(dc, field_114[2]);
                TRect r;
                r.left = field_138 - 1;
                r.top = field_13c + 1;
                r.right = field_140 - 1;
                r.bottom = field_144 + 1;
                DrawTextExA(dc, text_100, -1, &r, formatFlags_148, 0);
                SetTextColor(dc, field_114[1]);
                DrawTextExA(dc, text_100, -1, (TRect*)&field_138, formatFlags_148, 0);
                SelectObject(dc, old);
                SelectClipRgn(dc, 0);
                render_area_20->ReleaseDC_45FEA0(0x653704);
            }
        }
    }
    EndDraw_2C();
}
#endif
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#pragma intrinsic(memset, strcpy)
MATCH_FUNC(0x4B4400)
char* TEditPanel::GetTrimmed_4B4400(char* out, int n)
{
    char buf[256];
    ReadWindowText_4B3220();
    memset(buf, 0, sizeof(buf));
    strcpy(buf, text_100);
    memset(out, 0, n);
    char* p = buf;
    char* q = out;
    while (Ismbcspace_5FD716((unsigned char)*p))
        p = Mbsinc_5FF5E6(p);
    while (*p)
    {
        Mbsnbcpy_5FF645(q, p, 1);
        q = Mbsinc_5FF5E6(q);
        p = Mbsinc_5FF5E6(p);
    }
    while (1)
    {
        *q = 0;
        if (q == out)
            break;
        q = Mbsdec_5FF5FD(out, q);
        if (Ismbcspace_5FD716((unsigned char)*q))
            continue;
        return out;
    }
    return out;
}
#pragma function(memset, strcpy)
#endif

#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4B44F0)
void TEditPanel::SyncFocus_4B44F0()
{
    if (hwnd_f8 && have_focus_78)
    {
        void* h = GetFocus();
        void* w = hwnd_f8;
        if (h != w)
            SetFocus(w);
    }
}
#endif
#pragma intrinsic(strcpy)

#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4B4520)
void TEditPanel::MouseDown_4B4520(int a1, int a2, int a3, int a4, int a5)
{
    MouseDown_4A16C0(a1, a2, a3, a4, a5);
}
#endif
#pragma intrinsic(strcpy)

MATCH_FUNC(0x4B4550)
int C_cluster_4B4550::GetImeOpenStatus_4B4550()
{
    void* h = himc_164;
    if (h != 0)
        return ImmGetOpenStatus(h);
    return 0;
}

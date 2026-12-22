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

MATCH_FUNC(0x4378C0)
void TEditPanel::M_4378C0()
{
}

MATCH_FUNC(0x5ED9F4)
void TEditPanel::ImmNotifyIME_5ED9F4()
{
    g_pfn_61c0b8();
}

MATCH_FUNC(0x5ED9FA)
void TEditPanel::ImmGetDefaultIMEWnd_5ED9FA()
{
    g_pfn_61c0bc();
}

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
void __stdcall sub_4B3550(void* a1, int a2, int a3, int a4);   // moved to Source/ui/pnl_edit.cpp

// 0x4B2F30 — free helper: look the input up through 0x5ED9FA and, when it is
// non-null, notify the 0x61C2F4 callback with kind 0x282 and count
// (a2 != 0) + 1.
extern int __stdcall sub_5ED9FA(int a1);
extern int (__stdcall *g_61C2F4)(void* hwnd, int msg, void* w, void* l);  // SendMessageA
void __cdecl sub_4B2F30(void* a1, int a2);   // moved to Source/ui/pnl_edit.cpp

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
extern "C" __declspec(dllimport) int __stdcall MessageBeep(unsigned int type);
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

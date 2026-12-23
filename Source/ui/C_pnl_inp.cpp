#include "ptrint.h"
#include "C_pnl_inp.hpp"
#include "crt/crt_callees.hpp"

extern unsigned char g_str_empty_73e355;

#include "ui/T51E7F0Entry.hpp"

#include "ui/S5C07A0.hpp"

// 0x4BA580 — classify a string's first byte: 2 when the 0x61C0D0 predicate
// accepts it, 1 in the 0xA1..0xDF range, otherwise 0.
extern int (__stdcall *g_pfn_61c0d0)(char a1);

#include "ui/C_pnl_inp_views.hpp"   // T4BD6A0Registry / TPnlInpParent49F620

#ifndef MATCHED_NATIVE
// 0x4B4570 — pnl_inp constructor: pnl_txt ctor 0x4B9F70, caret blink time,
// empty text state, then the 0x622A28 vtable word, panel kind 7 and +0x124 = 5.
// The class name carries the address for the ctor symbol.
#endif

// 0x4B4630 — pnl_inp destructor: reinstall the 0x622A28 vtable, free both text
// buffers (+0x1C4/+0x1C8), clear the current-buffer pointer, re-enable the
// mouse (+0x80 = 1), then the pnl_txt dtor 0x4BA100 (shadow base B4B4630).

#include "sim/C_cluster_520720.hpp"
extern char s_10_653700[];                                  // "10"
#include "ui/C_pnl_txt.hpp"
#include "crt/win32_imports.hpp"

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

void __cdecl Append_4BAF80(char** out, char* s);   // moved to Source/ui/pnl_txt.cpp

// 0x4BAE80 — slot +0x108: expand the <tag> markup of `text` (0x4BAFB0) into
// the shared 0x73E358 buffer, or a heap buffer of twice the length when that
// would not fit, and hand the result plus its style-run list to slot +0xFC.
extern char g_markup_buf_73E358[];
extern void* __cdecl New_5F8F60_inp(unsigned int n);

#include "types/sim/T59C600Tech.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_pnl_txt.hpp"
extern "C" long __cdecl Ftol_5FCA14_inp(float v);
extern void __cdecl Append_4BAF80(char** out, char* s);
typedef int (__cdecl *Sprintf1_4BAFB0)(char* dst, const char* fmt, int v);
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);

#pragma intrinsic(memset)

#pragma function(memset)

// Callee owners reached from the +0x40 subobject (duplicated as minimal class
// declarations so the mangled symbols resolve to the matched bodies).
#include "ui/C_cluster_47DA00.hpp"
// 0x49F620 is a linker-folded "return [this+0x10]" body: here it reads the
// parent panel's +0x10 (y) word, not the 0x66EA48 panel system that owns the
// name (TPanelSystem::GetCurrentPanel_49F620). View TPnlInpParent49F620 in
// ui/C_pnl_inp_views.hpp; host/matched_pe_aliases.cpp forwards it to the matched body.

#include "ui/C_cluster_4BAE20.hpp"

extern int g_wrap_time_sum_73F360;
extern int g_wrap_time_73F35C;
#include "globals.hpp"

#define I32(o) (*(int*)((char*)this + o))

// Guest-only for now: the bodies need lifted-only callees (0x4BA6E0, 0x4BCBC0)
// and CRT entries the native link lacks; natively Hook_4BA810 stays the weak
// stub it was, and nothing native calls DrawRow_4BC750.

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
                free_5F90B0(n->field_0);
            if (n->field_4 != 0)
                free_5F90B0(n->field_4);
            while (n->field_c != 0)
            {
                T4BD5F0Chain* c = (T4BD5F0Chain*)n->field_c;
                void* next = c->next_8;
                free_5F90B0(n->field_c);
                n->field_c = next;
            }
            T4BD4B0Node* old = n;
            n = n->next_24;
            free_5F90B0(old);
        }
        lines_f8 = 0;
    }
    capacity_fc = 0;
    UpdateScroll_4BBD30(1);
    SetRedraw_20(1);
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
int TTextPanel::GetTextRect_4BD6A0(PTRINT a1)
{
    void* found = ((T4BD6A0Registry*)render_area_20)->GetDC_45FE50("pnl_txt::get_text_rect");
    if (found != 0)
    {
        int (__stdcall *fn)(void*, int) = g_iat_SelectObject_61C038;
        int saved = fn(found, font_108);
        MeasureRow_4BCBC0((PTRINT)found, 0, 0, (void*)a1, 0, 0);
        fn(found, saved);
        render_area_20->ReleaseDC_45FEA0("pnl_txt::get_text_rect");
        return 1;
    }
    return 0;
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

#include "C_pnl_inp.hpp"
#include "crt/crt_callees.hpp"

extern unsigned char g_73e355;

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
    void* found = ((T4BD6A0Registry*)render_area_20)->GetDC_45FE50("pnl_txt::get_text_rect");
    if (found != 0)
    {
        int (__stdcall *fn)(void*, int) = g_61C038;
        int saved = fn(found, font_108);
        MeasureRow_4BCBC0((int)found, 0, 0, (void*)a1, 0, 0);
        fn(found, saved);
        render_area_20->ReleaseDC_45FEA0("pnl_txt::get_text_rect");
        return 1;
    }
    return 0;
}

void __cdecl Append_4BAF80(char** out, char* s);   // moved to Source/ui/pnl_txt.cpp

// 0x4BAE80 — slot +0x108: expand the <tag> markup of `text` (0x4BAFB0) into
// the shared 0x73E358 buffer, or a heap buffer of twice the length when that
// would not fit, and hand the result plus its style-run list to slot +0xFC.
extern char g_73E358[];
extern void* __cdecl New_5F8F60_inp(unsigned int n);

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
extern char s_10_653700[];                                  // "10"
#include "ui/C_pnl_txt.hpp"
extern "C" long __cdecl Ftol_5FCA14_inp(float v);
extern void __cdecl Append_4BAF80(char** out, char* s);
typedef int (__cdecl *Sprintf1_4BAFB0)(char* dst, const char* fmt, int v);
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);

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

#pragma intrinsic(memset)

#pragma function(memset)

// Callee owners reached from the +0x40 subobject (duplicated as minimal class
// declarations so the mangled symbols resolve to the matched bodies).
#include "ui/C_cluster_47DA00.hpp"
// 0x49F620 is a linker-folded "return [this+0x10]" body: here it reads the
// parent panel's +0x10 (y) word, not the 0x66EA48 panel system that owns the
// name (TPanelSystem::GetCurrentPanel_49F620). View TPnlInpParent49F620 in
// ui/C_pnl_inp_views.hpp; host/matched_pe_aliases.cpp forwards it to the matched body.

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

extern int g_73F360;
extern int g_73F35C;
#include "globals.hpp"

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

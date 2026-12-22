// tribetechhelpscreen.cpp: TU077 of the original link order (0x44F1D0-0x45B600), low confidence; name: inferred: 55 of 75 functions are TribeTechHelpScreen.
// Classes: vt:0x620090 vt:0x620274 nv:0x456B10 nv:0x455930; TribePopUpHelp
// Assembled by Scripts/tu_move.py from Source/gfx/C_TribeTechHelpScreen.cpp, Source/gfx/free_gfx.cpp, Source/ui/C_TribePopUpHelp.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/C_TribeTechHelpScreen.cpp
#include "C_TribeTechHelpScreen.hpp"
#include "sim/C_cluster_456360.hpp"
#include <stdlib.h>
#include "ui/C_vt621F6C.hpp"
#ifdef MATCHED_NATIVE
#include "engine-late/C_vt62C9CC.hpp"   // C_TribeWorld (0x453FC0 reads its +0x1F4); the guest build includes it below
#endif
#ifdef _MSC_VER
#pragma intrinsic(abs)
#endif

extern void __cdecl sub_5F90B0(void* p);
extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);
extern float g_61e690;   // 0x456840 line-height factor
extern float g_61c584;   // 0x456840 top margin

// 0x44F1D0 — constructor ("One Button Tech Tree Screen", vtable 0x620090,
// background "scr6"/0xC357) for the parent screen, a player (or none) and a
// civ: copy the civ's tech tree (+0x80C), the close / scroll buttons and
// their draw areas, the age and legend labels, the civ drop-down, the hover
// popup, the tech shapes, the resolution-dependent layout, then build the
// tree (0x451DE0). Written as the ctor of an address-suffixed view over a
// local screen base, like the other screen ctors.
// WIP: 8112 vs 8110 bytes, same block structure up to scratch-register
// rotation: from the popup's slot +0xF4 call on, the original loads the six
// colour args through edx (ours eax), then the 0x41F6A0 font lookup, the tab
// list, the g_game_6645c4+0x149C load (ours `mov eax,[g]`, one byte shorter) and
// the layout block's Size_51EB40 arguments follow suit; the 600-line block
// also computes +0xF08 as `mov ecx,eax; add ecx,edx`. Tried: x locals for the
// button / draw-area args (fixed the first two), pointer locals, literal vs
// field args, store orders.
#ifndef MATCHED_NATIVE
#include "gfx/TDrawArea.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_scr_game.hpp"
#include "ui/C_vt6258F8.hpp"
#include "ui/C_TribePopUpHelp.hpp"
#include "ui/C_pnl_lst.hpp"
#include "engine-late/C_vt62C9CC.hpp"
extern char g_662be0[];
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);   // sprintf
typedef int (__cdecl* TSprintf44)(char* buf, const char* fmt, char* a, char* b);
typedef int (__cdecl* TSprintf44i)(char* buf, const char* fmt, int a);
extern "C" __declspec(dllimport) unsigned int __stdcall GetNearestPaletteIndex(void* pal,
    unsigned long color);
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(void* dc, void* rgn);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
static inline RGE_Game_World* W() { return g_game_6645c4->world_41C; }
struct TTechPal { char pad_00[8]; void* pal_08; };   // [draw area + 0] palette owner
class TScr44F1D0 {               // local view kept: real screen base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    TScr44F1D0(char* name);
    ~TScr44F1D0();
    char pad_00[0x7f8];
};
class C_TribeTechHelpScreen_44F1D0 : public TScr44F1D0 {   // local view kept: address-named ctor
public:
    C_TribeTechHelpScreen_44F1D0(TPanel* parent, TTechPlayer* player, int civ);
    char pad_7f8[0x1d98 - 0x7f8];
};
extern char g_vt_620090;
#endif

class Td4511a0 {
public:
    void Other_4511a0();
};

// 0x4511A0 — destructor body: hand the view position (+0xE10/+0xE14, when
// both >= 0) back to the player, free the column/row tables, the tech data,
// the close-button area, both node lists and the four shapes, drop every
// child panel (0x4A2120), then the screen base dtor 0x4B9B50.
#ifndef MATCHED_NATIVE
class TScrBase_4511A0 {           // local view: screen base (dtor 0x4B9B50) with its vptr
public:
    virtual void vslot_00();
    ~TScrBase_4511A0();
    char pad_04[0x7f8 - 4];
};
// The view's virtual makes the compiler store the vptr at entry, before the
// EH state store (an explicit store was scheduled after it).
class C_TribeTechHelpScreen_4511A0 : public TScrBase_4511A0 {   // local view kept: EH dtor over the real base
public:
    virtual void vslot_00();
    ~C_TribeTechHelpScreen_4511A0();
    char pad_7f8[0x1d98 - 0x7f8];
};
#endif

#ifndef MATCHED_NATIVE
// 0x451440 — child notify: the close-program dialog going away (unpausing
// unless it said "cancel") returns to this screen; the close button goes
// back to the +0x808 panel; the scroll buttons scroll by 16x the speed
// (capped at 512) and re-lay the view; a civ picked in the drop-down
// copies that civ's tech tree (the player's own, researched, for its civ)
// and rebuilds (0x451DE0). Everything else goes to the panel base.
// WIP: 1040 vs 1050 B; all arms match except the civ block's layout: the
// orig places "+0xF10 = 0x451DE0()" + the panel-base forward right after the
// own-civ arm and the two other-civ arms (merged from the SetAll tail on) after
// it, with a second 0x451DE0 copy jumping back; ours puts the shared call
// last. Tried per-arm 0x451DE0 calls, `player && civ == pc`, goto layouts
// (an early return there pushes the constant code 2).
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt621F6C_views.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include <string.h>
#endif

// 0x451970 — key: the tech-tree hotkey (0x2B) or Esc closes the screen back
// to the +0x808 panel (unpausing first).
#include "sim/C_vt62C1E0.hpp"
#include "game/C_global_6645C4.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt621F6C_views.hpp"

#ifndef MATCHED_NATIVE
// 0x451A60 — idle tick: refresh (0x459400), arrow-key scroll (0x451BA0),
// then the hover timer: a cursor resting 500 ms on a tree item opens its
// popup; finally the panel base tick and the +0x808 panel's slot 19.
// local view kept: the app's +0x24 config object is kept as an int.
#include <string.h>
struct T451A60Point { int x, y; };
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(T451A60Point* pt);
extern "C" __declspec(dllimport) void* __stdcall GetForegroundWindow();
extern "C" __declspec(dllimport) int __stdcall GetKeyboardState(unsigned char* keys);
extern "C" int __cdecl sub_5FCA14();

#endif

// 0x4522D0 — first layout pass: the town centre column (0x6D, tech list 1)
// then two fixed chains of buildings, each building's node-A boxes linked
// after the previous one (0x456470) and marked placed (0x4567F0). Returns
// the box count (-1 when the tech list or the town centre is missing).
// Batch 46 (ralog): prev is one web from `prev = 0` to the end (prio 80, tie
// from its last chain-2 def) and is coloured before the chain-1 rec webs
// (prio 52 each, one per step) and takes ebx, so the recs get ebp. The original
// colours the chain-1 recs first (or prev avoids ebx); passing a literal 0 in
// the first chain-1 call left prev at 80. Batch 48 (priolog): prev = 8 in the
// first block, -4/-5 for each of the ~30 chain-1 blocks it is live through,
// +20 -8 per chain-2 step; it needs <= 67 to lose to the rec webs (68, lower
// tie). A separate `first` local (first = BuildBoxes_456470(..); st.first = first;
// cur = first; block 2 passes first) reproduces block 2's `mov ecx,edi; push
// ecx` and the next block's `mov ecx,[rec]` rotation, but `first` takes a
// stack slot (frame 0xc vs 8); passing st.first reloads it from memory.
#define TT4522(r, v, id) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(id); \
        } \
    }
#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
#define TT4522_0(r, v, id) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, 0, r, (int)cr); \
            Add_4567F0(id); \
        } \
    }
#define TT4522_LAST(r, v, id) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(id); \
        } \
    }
#undef TT4522
#undef TT4522_0
#undef TT4522_LAST

// 0x452CE0 — second layout pass: one node-B per node-A (0x456650), clear the
// placed-id tables, then for each run of node-Bs of one building place the
// building's fixed units/techs (switch on the building id), then every unit
// and tech of the building that belongs to each column; finally place the
// remaining nodes' entries and mark each node-B's first free cell. Returns
// the node count.
#define TT452_U(q, id) \
    r470 = tech_80c->Find_595470(id); \
    cr = tech_80c->Find_595380(tech_80c->M_595500((S5953D0Rec*)r470)); \
    if (CanPlaceUnit_457460(0, 0, -1, 0, q, (int*)bld, (int*)cr, r470) == 1) \
        PlaceUnit_456FD0(0, 0, -1, 0, q, last, 0, (int*)bld, (int*)cr, r470);
#define TT452_T(q, id) \
    r420 = tech_80c->Find_595420(id); \
    cr = tech_80c->Find_595380(tech_80c->M_5954C0(r420)); \
    if (CanPlaceTech_4575E0(0, 0, -1, 0, q, (int*)bld, (int*)cr, r420) == 1) \
        PlaceTech_456B60(0, 0, -1, 0, q, last, 0, (int*)bld, (int*)cr, r420);
#undef TT452_U
#undef TT452_T

// 0x453FC0 — third layout pass: build the column table (+0x7FC, one per
// node-A: ids, names from the civ's unit table or the string table) and the
// row table (+0x804, one per node-B: 5x5 cells, unit/tech names, colours),
// numbering columns then cells with one running index; then fill the cells'
// and columns' requirement links (0x595780/0x595600/0x5958F0 + 0x459C90).
// local view kept: the base world's per-civ unit table (+0x54 entries).
#include "engine-late/C_vt62D238.hpp"
#include "sim/C_cluster_58F260.hpp"
struct T453FC0Unit {
    char pad_00[8];
    char* name_8;                 // +0x08
    short s0c;                    // +0x0C name string id
    short s0e;                    // +0x0E
    char pad_10[0x54 - 0x10];
    short s54;                    // +0x54
    char pad_56[0xa4 - 0x56];
    int ia4;                      // +0xA4
    int ia8;                      // +0xA8
    char pad_ac[0x1c2 - 0xac];
    short s1c2;                   // +0x1C2
};
struct T453FC0Civ {
    char pad_00[0x18];
    short count_18;               // +0x18
    char pad_1a[2];
    T453FC0Unit** units_1c;       // +0x1C
};
#define TT453_CIV(c) ((T453FC0Civ*)g_game_6645c4->world_41C->entries_54[c])
#undef TT453_CIV

// 0x4556E0 — split every "line1\nline2" label of the columns (+0x9C) and of
// the row cells (+0x84) into its two line buffers.
// logic-check 2026-12-17: callee flag was a real logic bug; original calls
// strncat (0x5FED10) twice for the p != 0 line1 copies, ours called strncpy
// (0x5FCB40); fixed to strncat (obj now relocates _strncat at both calls).
// WIP: 85 instructions differ: logic/layout right; orig keeps this in ebx and
// the cell offset in ebp with extra induction vars.
// 2026-12-21 wave 5 (83 -> MATCH): one rows_804 read through an inline accessor (the strncat
// destination; the source or the `p - name` operand alone match too): accx sweep.
static inline TTechRow* Rows4556E0(TribeTechHelpScreen* p) { return p->rows_804; }

// 0x455930 — place the boxes: column x (0x14 gap per new record id plus
// (width + 3) per column), row cell x (row slot * (width + 3) + sub slot *
// cell width), then the y of every marked column / unit-tech cell from its
// age band (0x456B10) and depth, and each row's first used cell.
// Left: ~79 diff lines; loops 1-3 and 5 exact apart from the frame. In the
// cell-y loop the original keeps r and r*0xCD0 (the loop test) in memory, the
// k counter counting down in memory, and two cell induction variables (edi
// for the reads, ebx + ebp for the f284 store); ours has one and keeps r/k in
// registers (frame 0x10 vs 0x18). Index shapes (cell[0][r*5+k], cell pointer)
// canonicalise to the same code. The `c < 0 ? 0.0 : (float)...` ternaries
// reproduce the fld/fild join.
// WIP: 51 instructions differ (was 53; permute: split reassigned loop counters i and k into i_s1/k_s1).
// logic-check 2026-12-16: imm 0x18 = codegen: the frame size (sub esp,0x18 vs ours 0x10, r/k kept in memory as noted above)
// blk-near 2026-12-18: 2 tries + guided_search (no improvement), best blk 47 (baseline), no drop.
// Tried hoist off/kind declarations to function scope (47), scoped TTechCell* cell local in inner cell-y loop (52);
// guided_search 47 -> 47.
// 2026-12-21 wave 5 (47 -> MATCH): fdd8 through an inline accessor in the cell-y loop (accx sweep,
// 47 -> 2), then the first-used-cell search's r loop as a do-while (the original's `jge exit; jmp top`
// back edge; for/while/top-exit/goto shapes all 2).
static inline float Scale455930(TribeTechHelpScreen* p) { return p->fdd8; }

#ifndef MATCHED_NATIVE
// 0x457760 — TribeTechHelpScreen::draw (slot +0x30): clip to the tree view
// (when scrolling, blit the old view over by +0xE04 and redraw only the
// uncovered strip), draw the background, then the node pictures (pass 1,
// locked surface) and texts (pass 2, DC) of every visible column and row
// cell, the connector lines, the visible text children, and the buttons.
#include "gfx/TDrawArea.hpp"
#include "sim/C_vt62C1E0.hpp"
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long color);
extern "C" void __cdecl sub_619860(int a1);

#endif

// 0x459310 — TribeTechHelpScreen::draw_node_text: the cell's two label lines
// (white, set up by the caller) below the node box.
// WIP: 24 diff lines: ours keeps the first-tested +0x284 in a register (ecx)
// for y; the original re-reads it and loads +0xE64 before the clip test (as in
// 0x459090). Tried x/right/y locals and orders, h before the test; permute.py
// no gain. W8: ralog: the f284 param range (prio 10) gets ecx; the original
// leaves it unallocated. h early, h-=2 early, wrapping ifs, y inlined: no gain.
// W9: ralog shows h's only def as `h -= 2` (the fe64 load is folded past the
// clip test); the orig loads it into ebp before the test, which leaves no free
// register for f284. Array/pointer spellings of f280/f284 compile identically.
// close2: `h - 2` written in both calls (37), an `hh = h - 2` local (16),
// `h = h - 2`, h declared before w / x0 / y / after the check (16..34): the
// load still folds into the post-check sub whenever h has one use.
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall TextOutA(void* dc, int x, int y, const char* s, int n);
#endif

// 0x459400 — mouse-edge scrolling (option +0x8C0 of the app's +0x24 config):
// while this window is in front, this screen holds the mouse (or nobody does),
// no arrow-key scroll runs and the close-program dialog is not up, a cursor
// within +0x8C8 px of the left/right panel edge (no mouse button held)
// scrolls by elapsed time (capped at 128) through 0x456A10; a scroll drops the
// hover popup and re-lays the view (0x45A1D0). Returns the scrolling flag.
// VC6 calls the two pure getters of `width - edge + x` in the other order
// (check_calls KNOWN, like 0x44B500); forcing the order swaps cfg/IAT regs.
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(void* hwnd, int* rect);
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
#endif

#ifndef MATCHED_NATIVE
#include "ui/C_vt622368.hpp"
extern "C" __declspec(dllimport) int __stdcall SetCursorPos(int x, int y);
#endif

#undef TT4522
#undef TT4522P
#undef TT4522_0
#undef TT4522_LAST
#undef TT452_U
#undef TT452_T
#undef TT453_CIV
#pragma intrinsic(abs)

// ---- from Source/ui/C_TribePopUpHelp.cpp
#include "ui/C_TribePopUpHelp.hpp"
#include "matched_mem.h"
#include "ui/C_pnl_txt.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int (__stdcall *g_61C2A0)(int a1);

// 0x4A0C10 — release the +0x20 subtree's +0x38 buffer through its +0x8C size,
// append the +0x24 node, then optionally replay it with the +0xF3 byte.
extern void (__stdcall *g_61c06c)(int a1, int a2);
class T4A0C20 {
public:
    void SetClipRect_460660(void* a1);
    void Fill_460180(void* a1, int a2);
};
#include "ui/S4A0C10.hpp"   // S4A0C10 / T4A0C10

class Td45a5e0 {
public:
    void Other_45a5e0();
};

#ifndef MATCHED_NATIVE
// 0x45A510 — init: panel base 0x4A0270, clear the help state, border style 3
// and the four (-1, 0, 0, -1, -1) hot-spot records at +0x100.
// 0x45A5E0 — destructor body: drop the text panel (0x4A2120), clear the
// layout fields, then the panel base dtor 0x4A03B0.
// local view kept: an EH dtor needs a real base class with the 0x4A03B0 dtor.
class B45A5E0_4A03B0 {
public:
    virtual void vslot_00();
    ~B45A5E0_4A03B0();            // 0x4A03B0
    void Destroy_4A2120(void* slot);
    char pad_04[0x150 - 4];
};
class C_TribePopUpHelp_45A5E0 : public B45A5E0_4A03B0 {
public:
    int f_150, f_154, f_158, f_15c;
    char pad_160[0x178 - 0x160];
    int f_178, f_17c, f_180, f_184;
    void* txt_188;
    virtual void vslot_00();
    ~C_TribePopUpHelp_45A5E0();
};
#endif

// 0x45A670 — setup: panel base setup (0x4A0460), no border, then new the
// text panel inside a (28, 13) margin (8 px on the right, 13 at the bottom;
// the full size when too small) with fonts 10/0x11/0x12/0x13.
#ifndef MATCHED_NATIVE
#include "gfx/S45SetBulk.hpp"
#endif

// 0x45A820 — panel_ez-style creator: new a popup (0x19C, ctor 0x45A510) into
// *out, read string 0x65 (atoi, result unused), take the font record (font,
// else 10) and its line height (GetTextMetrics: height + external leading,
// at least 1), set it up (0x45A670) with the font, the icon geometry
// (64x64, 36x36, 14, 3) and a8..a11. Failure sets this +0xDC and returns 0.
// Note: the original calls it with ecx = the (still empty) out slot.
// The first branch's `ext + h` add: C2 orders a commutative add by symbol id
// (larger first); a named h defined before ext makes ext the first operand
// (`add eax,edx` into ext), which also lines up every later scratch register.
#ifndef MATCHED_NATIVE
extern "C" int __cdecl sub_5FD067(const char* s);   // atoi
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(void* dc, void* tm);
struct T45A820Metrics {           // TEXTMETRICA (0x38 bytes)
    int tmHeight;
    int tmAscent;
    int tmDescent;
    int tmInternalLeading;
    int tmExternalLeading;
    int rest[9];
};
class T45A820Pop : public TribePopUpHelp {   // ctor 0x45A510
public:
    T45A820Pop();
};
struct T45A820Err { char pad_00[0xdc]; int err_dc; };   // panel_ez +0xDC error flag
#endif

// 0x45AB50 — slot +0x1C: lay out the panel, then place the text panel
// inside the border (x = border + 25, y = border + 10, or 0 when too small).
// WIP: register roles only (orig border in eax, y base in ebx kept for the
// final lea; ours edx/eax). ralog: yb (prio 46) is coloured before y (prio 28)
// and takes eax; the original needs y first (edx) so yb lands in ebx. Tried
// 9 local/expression forms and permute.py --climb 10: no change.
// W5-02: h-(b+10)*2 / 2*(..) / -yb-yb CSE forms, th local, h -= yb*2, a lim
// local, compare on yb: same 22-line miss (orig `lea esi,[ebx+ebx]` keeps yb).
// W8-7: y-first copy, `h-b-10 < y`, compare on yb: 19..20.
// W9-9: inline helpers (y as copied param, clamp in helper, whole body in
// helper), ternary arg: 19..59, never better. Recommend park.
// Parked 2026-12-16: 19 diff, yb(prio46)->eax before y(prio28) need y first; 9 local/expr forms + permute climb 10 tried.

// 0x45ABD0 — lay out up to four help icons (rows of 64 px cells) above the
// text, store them as hot spots, then place the text panel; no icons ->
// plain slot +0x1C layout.

// 0x45AFE0 — TribePopUpHelp::draw (slot +0x30): the panel base draw, then
// for each hot spot holding a tree item: its "technode" frame (state and
// colour steps like 0x459090) and its icon (picture +0x150/+0x154/+0x158 by
// kind 1/3/4, offset +0x170/+0x174) when it fits inside the border, then
// (DC pass) its two label lines in white, and finally the border (0x45B330).
// Matched (W9-9): every colour case written out (raises step's ref count so
// its frame slot sorts first, which also fixed the 0/1 constant registers),
// and a `DrawSpot& sp` reference in the DC loop (moves the y-address temp id
// so ty sorts before sp.y in both text-y sums).
#ifndef MATCHED_NATIVE
#include <string.h>
struct TPopCell_45AFE0 {          // tree cell shown in a hot spot (TechHelp TTechCell)
    char pad_00[0x10];
    int frame_10;                 // +0x10 icon frame
    char pad_14[0x104 - 0x14];
    char line1_104[120];          // +0x104
    char line2_17c[120];          // +0x17C
    char pad_1f4[0x1fc - 0x1f4];
    int state_1fc;                // +0x1FC
    int colour_200;               // +0x200
};
class TPopDraw_45AFE0 {           // local view: panel base fields + the popup's hot spots
public:
    char pad_00[0xc];
    int field_0c;                 // +0x0C x
    int field_10;                 // +0x10 y
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    char pad_1c[4];
    TDrawArea* field_20;        // +0x20 draw area
    char pad_24[0x6c - 0x24];
    int field_6c;                 // +0x6C
    int field_70;                 // +0x70
    char pad_74[0xf8 - 0x74];
    int field_f8;                 // +0xF8 hot spots valid
    int field_fc;                 // +0xFC hot spot count
    struct DrawSpot { int a; int kind; TPopCell_45AFE0* cell; int x; int y; } spot_100[4];   // +0x100 = Spot, typed
    TShape* pic_150;        // +0x150 kind 1 picture
    TShape* pic_154;        // +0x154 kind 3
    TShape* pic_158;        // +0x158 kind 4
    TShape* node_15c;       // +0x15C node frames
    int h_160;                    // +0x160
    int w_164;                    // +0x164
    int f168;
    int f16c;
    int ox_170;                   // +0x170 icon offset
    int oy_174;                   // +0x174
    int f178;
    int lineh_17c;                // +0x17C line height
    int font_180;                 // +0x180
    char pad_184[0x198 - 0x184];
    int border_198;               // +0x198
    void Draw_45AFE0();
};
#endif

// 0x45B520 — forward a1 to the +0x188 panel's 0x4BD7A0 (list-panel view).
#include "ui/Tc4BD7A0.hpp"

// ---- from Source/gfx/free_gfx.cpp
// free_gfx — gfx-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "app/C_vt61DA40.hpp"
#include "ui/C_TribePopUpHelp.hpp"
#include "Function.hpp"
#include "matched_mem.h"

extern int g_66d4b0;
extern int g_66d4b4;
extern int g_66d4b8;

// 0x4654A0 — clear 0x28 records of three dwords (stride 12) at 0x66d7e8.
struct S4654A0 {
public:
    int field_00;                 // +0
    int field_04;                 // +4
    int field_08;                 // +8
};
extern S4654A0 g_66d7e8[0x28];

// 0x4654F0 — dominant 0x190 category (< 9) over `n` units' 0x52BDA0 records;
// categories 0/1/2 (and an empty list) report 2.
struct S4654F0Rec {
    char pad_000[0x190];
    unsigned char cat_190;        // +0x190
};
#include "sim/C_vt627094.hpp"   // folded: S4654F0Unit

// 0x4655B0 — clamp a world point (x at +0, y at +8) into the game map
// (y is clamped against the map width too, as in the original).
#include "ui/C_vt6213C0.hpp"   // folded: S4655B0Map
#include "engine-late/C_vt62D238.hpp"   // folded: S4655B0World, T440760World
#include "sim/C_vt62C1E0.hpp"   // folded: S4655B0Game, SGApp_4E3960, T509F70Game, T5CD1C0App, TSedGame
class TRIBE_Game;
extern TRIBE_Game* g_game_6645c4;

// 0x465770 — formation rank of a unit by its type class (+0x16): 3 front,
// 2/1 middle, 0 rear, -1 none; type-70 units with +0x1B1 go front, and
// class-13 ids 0x23/0x1A6/0x224 against a target with +0x4E == 0x50 go rear.
// Case groups are in this order so the bodies land like the original's.
struct S465770Type {
    char pad_00[4];
    char kind_4;                  // +0x04
    char pad_05[0x10 - 0x05];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x34 - 0x18];
    float f_34;                   // +0x34
    char pad_38[0x1b1 - 0x38];
    unsigned char b_1b1;          // +0x1B1
};
class S465770Sub {
public:
    int Get_48F970();
};
struct S465770Unit {
    char pad_00[8];
    S465770Type* type_8;          // +0x08
    S465770Sub* sub_c;            // +0x0C
};
struct S465770Target {
    char pad_00[0x4e];
    char b_4e;                    // +0x4E
};

struct TPalFix446D50 {
    int index;
    unsigned char r, g, b, pad;
};
extern TPalFix446D50 g_6521d8_446D50[];   // = g_6521d8 (typed TPalFix44 further down)

// 0x445850..0x446090: 8-bit DIB blit helpers (bitmap header: +4 width,
// +8 height, negative = top-down; 0x446050 gives stride/height/direction).
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

// Per-row opaque span of an 8-bit mask image (built by 0x446090).
struct Span446090 {
    int empty;                    // +0x00 no opaque pixel in the row
    int solid;                    // +0x04 no hole between first and last
    int first;                    // +0x08 first opaque pixel (width when empty)
    int last;                     // +0x0C last opaque pixel
};
struct Mask446090 {
    int any_clear;                // +0x00 some pixel is 0
    char pad_04[0x14 - 4];
    Span446090* rows;             // +0x14 one span per row
};
#ifndef MATCHED_NATIVE
extern int g_66a9a4[];            // per-column source x of a scaled blit

#endif

#include "gfx/PaletteEntry.hpp"   // folded: T45F5C0Entry, TPalEntry446840, DAPalEntry, PalEntry422FF0, T4B9BB0Rgb, TPalEntry44, TPalEntry49
struct TLogPal44 {
    unsigned short version;
    unsigned short count;
    PaletteEntry entries[1];
};
struct TPalFix44 {
    int index;
    unsigned char r, g, b, pad;
};
extern TPalFix44 g_6521d8[];
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

class S44GetBulk {
public:
    int Get_440730();
    int GetDesignH_4474F0();
    int GetDesignW_447500();
    int Get_44B9E0();
};

#include "gfx/S45SetBulk.hpp"

class S440720 {
public:
    char pad_00[0x1c];
    int Get_440720();
};

// Scalar deleting destructor wrappers.

#ifndef MATCHED_NATIVE
// 0x440760 — stdcall combat estimate between two unit-id lists (called from
// the AI at 0x581BA9): for each side, total hit points of the other side over
// the summed damage rate (unit +0x120 attack value / target +0x11C, or 0.1*hp
// when the attacker's AI +0xC0 check passes); FLT_MAX when nothing hits.
// Local views: unit AI object (+0x6C via 0x52BDA0), unit, world lookup.
class T440760AI {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void
    s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08();
    virtual void s09(); virtual void s0A(); virtual void s0B(); virtual void s0C(); virtual void
    s0D(); virtual void s0E(); virtual void s0F(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void
    s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1A();
    virtual void s1B(); virtual void s1C(); virtual void s1D(); virtual void s1E(); virtual void
    s1F(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void
    s28(); virtual void s29(); virtual void s2A(); virtual void s2B(); virtual void s2C();
    virtual void s2D(); virtual void s2E(); virtual void s2F();
    virtual int Check_C0(int player, int a2);   // +0xC0
};
class T440760Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void
    s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08();
    virtual void s09(); virtual void s0A(); virtual void s0B(); virtual void s0C(); virtual void
    s0D(); virtual void s0E(); virtual void s0F(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void
    s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1A();
    virtual void s1B(); virtual void s1C(); virtual void s1D(); virtual void s1E(); virtual void
    s1F(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void
    s28(); virtual void s29(); virtual void s2A(); virtual void s2B(); virtual void s2C();
    virtual void s2D(); virtual void s2E(); virtual void s2F(); virtual void s30(); virtual void
    s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void
    s3A(); virtual void s3B(); virtual void s3C(); virtual void s3D(); virtual void s3E();
    virtual void s3F(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void
    s43(); virtual void s44(); virtual void s45(); virtual void s46();
    virtual float Get_11C();                    // +0x11C
    virtual float Get_120(T440760Unit* other);  // +0x120
    int field_04;                 // +0x04 owning player
    char pad_08[0x30 - 0x08];
    float field_30;               // +0x30 hit points
    T440760AI* AI_52BDA0();       // 0x52BDA0: returns +0x6C
};
class T440760Game {
public:
    char pad_000[0x41C];
    RGE_Game_World* world_41c;      // +0x41C
};

#endif

// 0x440A20 — growable pointer array: reallocate the +0x00 table to hold n
// entries (or 32 more than now when n only just outgrows it), keeping the
// old entries. Returns 0 when the allocation fails.
// WIP: only diff is a register swap (original: count in ebx, new table in edi;
// ours the reverse). Tried ternary/||/&&/nested-if forms, reassigning n, local
// declaration orders, while loop, operator new, delete[], swapped loop tests.
#include "gfx/S440A20.hpp"


#ifndef MATCHED_NATIVE
// 0x44F1D0 — tech tree screen ctor. Matched 2026-12-17 (big-WIP wave, 118 -> 0): the five
// resolution blocks are one uniform if/else shape (the permuter's ternaries were difflib
// alignment gains), `ff08 = fe78; ff08 += fe74` gives the original's `mov ecx,eax; add ecx,edx`,
// the popup fill_bg store through a block-scoped `p = *pp` drops one round-robin pick
// (pickwhatif: one pick fewer at L518 -> 37), and Set_45AE80 takes the literal 0x24 sizes.
MATCH_FUNC(0x44F1D0)
C_TribeTechHelpScreen_44F1D0::C_TribeTechHelpScreen_44F1D0(TPanel* parent, TTechPlayer* player, int civ)
    : TScr44F1D0("One Button Tech Tree Screen")
{
    TribeTechHelpScreen* s = (TribeTechHelpScreen*)this;
    int w;
    int h;
    int x;
    int y;
    int n;
    int i;
    int j;
    TPanel* tab[10];
    char ally[0x80];
    char line[0x80];
    char civName[0x80];
    char name[0x80];
    TShape* shp;
    C_cluster_5942E0* t;
    int pw;
    int ph;
    TButtonPanel* b;
    TDropDownPanel** pc;
    TPanel* p104;
    TribePopUpHelp** pp;
    int* e;
    TRIBE_Screen_Game* game;
    TDrawArea* da;

    s->colCount_7f8 = 0;
    s->cols_7fc = 0;
    s->rowCount_800 = 0;
    s->rows_804 = 0;
    s->tech_80c = 0;
    s->f810 = 0;
    s->player_814 = 0;
    s->civ_818 = -1;
    s->headA_81c = 0;
    s->tailA_820 = 0;
    s->headB_824 = 0;
    s->tailB_828 = 0;
    s->area_82c = 0;
    s->area_830 = 0;
    s->area_834 = 0;
    s->f838 = 0;
    s->f83c = 0;
    s->fdb8 = 0;
    s->fdbc = 0;
    s->fdc0 = 0;
    s->fdc4 = 0;
    s->fdc8 = 0;
    s->fdcc = 0;
    s->fdd0 = 0;
    s->fdd4 = 0;
    s->fdd8 = 0;
    s->fddc = 0;
    s->fde0 = 0;
    s->fde4 = 0;
    s->fde8 = 0;
    s->fdec = 0;
    s->fdf0 = 0;
    s->fdf4 = 0;
    s->fdf8 = 0;
    s->fdfc = 0;
    s->fe00 = 0;
    s->fe04 = 0;
    s->fe08 = 0;
    s->fe0c = 0;
    s->fe10 = -1.0f;
    s->fe14 = -1.0f;
    s->fe18 = 0;
    s->fe1c = 0;
    s->fe20 = 0;
    s->fe24 = 0;
    s->fe28 = 0;
    s->fe2c = 0x113;
    s->fe30 = 0x28;
    s->fe34 = 0;
    s->fe38 = 0;
    s->fe3c = 0;
    s->fe40 = 0;
    s->fe44 = 0;
    s->fe48 = 0;
    s->fe4c = 0;
    s->fe50 = 0;
    s->fe54 = 0;
    s->fe58 = 0;
    s->fe5c = 0;
    s->fe60 = 0;
    s->fe64 = 0;
    s->fe68 = 0;
    s->fe6c = 0;
    s->fe70 = 0;
    s->fe74 = 0;
    s->fe78 = 0;
    s->fe7c = 0;
    s->fe80 = 0;
    s->fe84 = 0;
    s->fe88 = 0;
    s->fe8c = 0;
    s->fe90 = 0;
    s->fe94 = 0;
    s->fe98 = 0;
    s->fe9c = 0;
    s->fea0 = 0;
    s->fea4 = 0;
    s->fea8 = 0;
    s->feac = 0;
    s->feb0 = 0;
    s->feb4 = 0;
    s->feb8 = 0;
    s->febc = 0;
    s->fec0 = 0;
    s->fec4 = 0;
    s->fec8 = 0;
    s->fecc = 0;
    s->fed0 = 0;
    s->fed4 = 0;
    s->fed8 = 0;
    s->fedc = 0;
    s->fee4 = 0;
    s->fee8 = 0;
    s->ff04 = 0;
    s->ff08 = 0;
    s->ff0c = 0;
    s->ff10 = 0;
    s->f1c3c = -1;
    s->font_1c48 = 0xc;
    s->shp_1c4c = 0;
    s->shp_1c50 = 0;
    s->shp_1c54 = 0;
    s->shp_1c58 = 0;
    s->shp_1c5c = 0;
    s->shp_1c60 = 0;
    s->shp_1c64 = 0;
    s->shp_1c68 = 0;
    s->btn_1c6c = 0;
    s->btn_1c70 = 0;
    s->btn_1c74 = 0;
    s->text_1c78 = 0;
    s->popup_1c7c = 0;
    s->txt_1cd0 = 0;
    s->civs_1cd4 = 0;
    *(void**)this = &g_vt_620090;
    n = 0;
    name[0] = 0;
    s->panel_808 = (TPanel*)(int)parent;
    pw = parent->GetWidth_5C07A0();
    ph = parent->GetHeight_5C05A0();
    if (!s->M_451DC0((int)parent->GetRenderArea_460650(), (int)parent, pw, ph, (int)"scr6", 0xc357, 1)) {
        s->error_dc = 1;
        goto fail_1;
    }
    if (player) {
        s->player_814 = player;
        if (civ < 0) {
            s->tech_80c = t = (C_cluster_5942E0*)((TRIBE_World*)W())->Copy29C_5CF620(player->civ_155);
            if (!t) {
                s->error_dc = 1;
                goto fail_2;
            }
        } else {
            s->tech_80c = t = (C_cluster_5942E0*)((TRIBE_World*)W())->Copy29C_5CF620(player->civ_155);
            if (!t) {
                s->error_dc = 1;
                goto fail_3;
            }
        }
        t->Apply_5940C0(s->player_814);
        s->civ_818 = s->player_814->civ_155;
    } else {
        if (civ < 0) {
            if (!W()) {
                s->error_dc = 1;
                goto fail_4;
            }
            s->tech_80c = t = (C_cluster_5942E0*)((TRIBE_World*)W())->Copy29C_5CF620(1);
            if (!t) {
                s->error_dc = 1;
                goto fail_5;
            }
        } else {
            s->tech_80c = t = (C_cluster_5942E0*)((TRIBE_World*)W())->Copy29C_5CF620(civ);
            if (!t) {
                s->error_dc = 1;
                goto fail_6;
            }
        }
        t->SetAll_5946C0(5, 3);
        s->civ_818 = civ;
    }
    s->f810 = 0;
    for (i = 0; i < 50; i++)
        s->vals_840[i] = 0;
    for (i = 0; i < 150; i++)
        s->arr_908[i] = 0;
    for (i = 0; i < 150; i++)
        s->arr_b60[i] = 0;
    for (i = 0; i < 6; i++)
        s->feec[i] = 0;
    for (i = 0; i < 5; i++) {
        s->str_f14[i][0] = 0;
        s->str_11e4[i][0] = 0;
    }
    s->str_116c[0] = 0;
    s->text_143c[0] = 0;
    for (i = 0; i < 5; i++)
        for (j = 0; j < 2; j++) {
            s->txt_1c80[i][j] = 0;
            s->txt_1ca8[i][j] = 0;
        }
    for (i = 0; i < 4; i++)
        s->txt_1cd8[i] = 0;
    for (i = 0; i < 2; ++i)
        s->txt_1ce8[i] = 0;
    s->color_1cf0[0] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xde9c84);
    s->color_1cf0[1] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xefceb5);
    s->color_1cf0[2] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x8c8cff);
    s->color_1cf0[3] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xc0cce3);
    s->color_1cf0[4] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x6badff);
    s->color_1cf0[5] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xbde79c);
    s->color_1cf0[6] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xff6beb);
    s->color_1cf0[8] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xff73ce);
    s->color_1cf0[9] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x6badff);
    s->color_1cf0[10] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x1acc);
    s->color_1cf0[11] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xe7e7);
    s->color_1cf0[12] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x8000);
    s->color_1cf0[15] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0);
    s->color_1cf0[13] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xffffff);
    s->color_1cf0[14] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xf0fbff);
    s->color_1cf0[16] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x1baff);
    s->color_1cf0[17] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xcfcfcf);
    s->color_1cf0[18] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xb9b9b9);
    s->color_1cf0[19] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0xa3a3a3);
    s->color_1cf0[20] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x8c8c8c);
    s->color_1cf0[21] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x767676);
    s->color_1cf0[22] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x606060);
    s->color_1cf0[23] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x7b94ac);
    s->color_1cf0[24] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x6b8299);
    s->color_1cf0[25] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x607b95);
    s->color_1cf0[26] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x55708e);
    s->color_1cf0[27] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x485c73);
    s->color_1cf0[28] = GetNearestPaletteIndex(((TTechPal*)s->render_area_20->DrawSystem_0)->pal_08, 0x444c5c);
    s->color_1d64[0] = s->color_1cf0[10];
    s->color_1d64[1] = s->color_1cf0[18];
    s->color_1d64[3] = s->color_1cf0[11];
    s->color_1d64[2] = s->color_1cf0[12];
    s->color_1d64[4] = s->color_1cf0[13];
    s->color_1d64[5] = s->color_1cf0[0];
    s->color_1d64[6] = s->color_1cf0[1];
    s->color_1d64[7] = s->color_1cf0[4];
    s->color_1d64[8] = s->color_1cf0[2];
    s->color_1d64[9] = s->color_1cf0[6];
    s->color_1d64[10] = s->color_1cf0[5];
    s->color_1d64[11] = s->color_1cf0[15];
    s->color_1d64[12] = s->color_1cf0[13];

    x = s->GetWidth_5C07A0() - 0x69;
    y = s->GetHeight_5C05A0() - 0x16;
    if (!s->Button_4A3D40(s, &s->btn_1c6c, 0x4e85, 0, x, y, 0x64, 0x14, 9, 0, 0)) {
        s->error_dc = 1;
        goto fail_7;
    }
    s->btn_1c6c->SetHelp_4A21B0(0x4e85, -1);
    s->btn_1c6c->SetActive_14(1);
    ((S4A1E50*)s->btn_1c6c)->M_4A1E50(1, 0);
    b = s->btn_1c6c;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    x = s->GetWidth_5C07A0() - 0x118;
    y = s->GetHeight_5C05A0() - 0x16;
    if (!s->CreateButton_4A3DE0((int)s, (T4A3DE0Button**)&s->btn_1c70, (int)"<-", 0, x, y, 0x32, 0x14, 9, 0, 0)) {
        s->error_dc = 1;
        goto fail_8;
    }
    s->btn_1c70->SetActive_14(1);
    ((S4A1E50*)s->btn_1c70)->M_4A1E50(1, 0);
    x = s->GetWidth_5C07A0() - 0xdc;
    y = s->GetHeight_5C05A0() - 0x16;
    if (!s->CreateButton_4A3DE0((int)s, (T4A3DE0Button**)&s->btn_1c74, (int)"->", 0, x, y, 0x32, 0x14, 9, 0, 0)) {
        s->error_dc = 1;
        goto fail_9;
    }
    s->btn_1c74->SetActive_14(1);
    ((S4A1E50*)s->btn_1c74)->M_4A1E50(1, 0);

    s->area_82c = da = new TDrawArea("Close Button Main", 1);
    if (!da) {
        s->error_dc = 1;
        goto fail_10;
    }
    x = (int)g_game_6645c4->drawSystem_68;
    if (!da->Attach_45FB60(x, 0x64, 0x14, 0, 0)) {
        s->error_dc = 1;
        goto fail_11;
    }
    s->area_82c->SetClipBounds_460740(0, 0, 0x64, 0x14);
    s->area_830 = da = new TDrawArea("Scroll Left Button Main", 1);
    if (!da) {
        s->error_dc = 1;
        goto fail_12;
    }
    x = (int)g_game_6645c4->drawSystem_68;
    if (!da->Attach_45FB60(x, 0x32, 0x14, 0, 0)) {
        s->error_dc = 1;
        goto fail_13;
    }
    s->area_830->SetClipBounds_460740(0, 0, 0x32, 0x14);
    s->area_834 = da = new TDrawArea("Scroll Right Button Main", 1);
    if (!da) {
        s->error_dc = 1;
        goto fail_14;
    }
    x = (int)g_game_6645c4->drawSystem_68;
    if (!da->Attach_45FB60(x, 0x32, 0x14, 0, 0)) {
        s->error_dc = 1;
        goto fail_15;
    }
    s->area_834->SetClipBounds_460740(0, 0, 0x32, 0x14);

    s->M_4A2140(0x4e93, s->str_11e4[0], 0x78);
    s->M_4A2140(0x4e94, s->str_11e4[1], 0x78);
    s->M_4A2140(0x4e95, s->str_11e4[2], 0x78);
    s->M_4A2140(0x4e96, s->str_11e4[3], 0x78);

    for (i = 0; i < 5; i++)
        for (j = 0; j < 2; j++) {
            if (!s->Text_4A4570(s, &s->txt_1c80[i][j], 0, 2, 2, 0x96, 0x19, 0xb, 1, 0, 1)) {
                s->error_dc = 1;
                return;
            }
            s->txt_1c80[i][j]->SetActive_14(0);
            ((S4A1E50*)s->txt_1c80[i][j])->M_4A1E50(1, 0);
            s->txt_1c80[i][j]->SetTextColors_4BBA80(0, 0);
            s->txt_1c80[i][j]->M_4BBA40(0);
            if (!s->Text_4A4570(s, &s->txt_1ca8[i][j], 0, 2, 2, 0x96, 0x19, 0xb, 1, 0, 1)) {
                s->error_dc = 1;
                return;
            }
            s->txt_1ca8[i][j]->SetActive_14(0);
            ((S4A1E50*)s->txt_1ca8[i][j])->M_4A1E50(1, 0);
            s->txt_1ca8[i][j]->SetTextColors_4BBA80(0, 0);
            s->txt_1ca8[i][j]->M_4BBA40(0);
        }
    s->txt_1c80[0][0]->SetTextId_F8(0x4e8e);
    s->txt_1c80[1][0]->SetTextId_F8(0x4e8f);
    s->txt_1c80[2][0]->SetTextId_F8(0x4e90);
    s->txt_1c80[3][0]->SetTextId_F8(0x4e91);
    s->txt_1c80[0][1]->SetTextId_F8(0x4e92);
    s->txt_1c80[1][1]->SetTextId_F8(0x4e92);
    s->txt_1c80[2][1]->SetTextId_F8(0x4e92);
    s->txt_1c80[3][1]->SetTextId_F8(0x4e92);
    s->txt_1ca8[0][0]->SetTextId_F8(0x4e8e);
    s->txt_1ca8[1][0]->SetTextId_F8(0x4e8f);
    s->txt_1ca8[2][0]->SetTextId_F8(0x4e90);
    s->txt_1ca8[3][0]->SetTextId_F8(0x4e91);
    s->txt_1ca8[0][1]->SetTextId_F8(0x4e92);
    s->txt_1ca8[1][1]->SetTextId_F8(0x4e92);
    s->txt_1ca8[2][1]->SetTextId_F8(0x4e92);
    s->txt_1ca8[3][1]->SetTextId_F8(0x4e92);
    for (i = 0; i < 4; i++) {
        if (!s->Text_4A4570(s, &s->txt_1cd8[i], 0, 2, 2, 0xa0, 0x19, 0xd, 0, 0, 0)) {
            s->error_dc = 1;
            return;
        }
        s->txt_1cd8[i]->SetActive_14(0);
        ((S4A1E50*)s->txt_1cd8[i])->M_4A1E50(1, 0);
        s->txt_1cd8[i]->M_4BBA40(0);
        s->txt_1cd8[i]->SetTextColors_4BBA80(0, 0);
    }
    s->txt_1cd8[0]->SetTextId_F8(0x4e99);
    s->txt_1cd8[1]->SetTextId_F8(0x4e9a);
    s->txt_1cd8[2]->SetTextId_F8(0x4e98);
    s->txt_1cd8[3]->SetTextId_F8(0x4e97);
    for (i = 0; i < 2; i++) {
        if (!s->Text_4A4570(s, &s->txt_1ce8[i], 0, 2, 2, 0xa0, 0x19, 0xd, 0, 0, 0)) {
            s->error_dc = 1;
            return;
        }
        s->txt_1ce8[i]->SetActive_14(0);
        ((S4A1E50*)s->txt_1ce8[i])->M_4A1E50(1, 0);
        s->txt_1ce8[i]->M_4BBA40(0);
        s->txt_1ce8[i]->SetTextColors_4BBA80(0, 0);
    }
    s->txt_1ce8[0]->SetText_104(0x4e9c, 0, 0);
    s->txt_1ce8[1]->SetText_104(0x4ea0, 0, 0);

    if (!s->Text_4A4570(s, &s->text_1c78, 0, 2, 0x14, 0x64, 0x14, 0xa, 0, 0, 1)) {
        s->error_dc = 1;
        goto fail_16;
    }
    ((TTextPanel*)s->text_1c78)->SetActive_14(0);
    ((TTextPanel*)s->text_1c78)->SetTextColors_4BBA80(0, 0);
    ((S4A1E50*)s->text_1c78)->M_4A1E50(1, 0);
    ((TTextPanel*)s->text_1c78)->M_4BBA40(0);
    if (!s->Text_4A4570(s, &s->txt_1cd0, 0, 2, 0x14, 0xc8, 0x19, 0xa, 0, 0, 1)) {
        s->error_dc = 1;
        goto fail_17;
    }
    s->txt_1cd0->SetActive_14(0);
    s->txt_1cd0->SetTextColors_4BBA80(0, 0);
    ((S4A1E50*)s->txt_1cd0)->M_4A1E50(1, 0);
    s->txt_1cd0->M_4BBA40(0);
    s->txt_1cd0->SetTextId_F8(0x4e9d);
    if (!s->CreateDropDown_4A4ED0((int)s, (T4A4ED0Drop**)&s->civs_1cd4, 0xe6, 0, 2, 0x14, 0xc8, 0x19, 0xa)) {
        s->error_dc = 1;
        goto fail_18;
    }
    pc = (TDropDownPanel**)&s->civs_1cd4;
    (*pc)->SetActive_14(1);
    (*pc)->M_4B27F0(1);
    ((S4A1E50*)*pc)->M_4A1E50(1, 1);
    ((TTextPanel*)(*pc)->list_100)->SetTextColors_4BBA80(0, 0);
    ((TTextPanel*)(*pc)->list_100)->M_4BBA40(0);
    (*pc)->text_f8->SetTextColors_4BBA80(0, 0);
    (*pc)->text_f8->M_4BBA40(0);
    ((TTextPanel*)(*pc)->list_100)->SetBackground_4BBAC0(1, 0x83);
    (*pc)->text_f8->SetBackground_4BBAC0(1, 0x83);
    p104 = (TPanel*)(*pc)->scrollbar_104;
    p104->fill_bg_f4 = 0xff;
    for (i = 1; i < W()->entry_count_50; i++) {
        civName[0] = 0;
        ally[0] = 0;
        line[0] = 0;
        if (s->player_814) {
            if (s->player_814->civ_155 == i) {
                g_game_6645c4->GetString_41C920(0x4e9e, ally, 0x80);
            } else {
                for (j = 1; j < W()->player_count_48 && j < 9; j++) {
                    if (s->player_814->stance_16c6[j] == 4
                        && W()->players_4c[j]->b155 == i) {
                        g_game_6645c4->GetString_41C920(0x4e9f, ally, 0x80);
                        break;
                    }
                }
            }
        }
        g_game_6645c4->GetMessageText_028(0x69, i, 0, (int)civName, 0x80);
        ((TSprintf44)sub_5FCE14)(line, "%s%s", civName, ally);
        (*pc)->AddText_4B2910(line, i);
    }
    (*pc)->SelectByValue_4B2810(0);

    s->fe2c = 0x154;
    s->fe30 = 0x32;
    ((TribePopUpHelp*)s->popup_1c7c)->Create_45A820((int)s, (int)&s->popup_1c7c, 0, 0, s->fe2c, s->fe30, 0xc, 0, 0, 0, 0, 0xa, 0xa);
    pp = (TribePopUpHelp**)&s->popup_1c7c;
    (*pp)->SetActive_14(0);
    s->fe40 = 0;
    ((S4A1E50*)*pp)->M_4A1E50(1, 0);
    (*pp)->slot_04((unsigned char)s->color_1cf0[13]);
    (*pp)->SetColor_45AF40(0, 0xe7e7);
    { TribePopUpHelp* p = *pp; p->fill_bg_f4 = 1; }
    (*pp)->SetStyle_F4(0, s->color_1cf0[17], s->color_1cf0[18], s->color_1cf0[19],
                       s->color_1cf0[20], s->color_1cf0[21], s->color_1cf0[22]);
    (*pp)->SetStyle_45AF70(7);
    (*pp)->M_45B520(1);

    e = (int*)g_game_6645c4->Font_41F6A0(s->font_1c48);
    if (!e) {
        s->font_1c48 = 0xa;
        e = (int*)g_game_6645c4->Font_41F6A0(0xa);
    }
    s->f1c40 = e[1];
    s->f1c44 = e[2];
    if (s->GetString_4A2180(0x62) && *s->GetString_4A2180(0x62) == '1')
        s->f1c44 -= 2;

    s->SetCurrChild_4A1DD0(s->btn_1c6c);
    if (s->btn_1c6c) {
        tab[0] = s->btn_1c6c;
        n = 1;
    }
    if (s->btn_1c70 && n < 9)
        tab[n++] = s->btn_1c70;
    if (s->btn_1c74 && n < 9)
        tab[n++] = s->btn_1c74;
    if (s->civs_1cd4 && n < 9)
        tab[n++] = (TPanel*)s->civs_1cd4;
    s->TPanel::slot54_4A1FF0(tab, n);
    if (s->player_814) {
        s->fe10 = s->player_814->f168;
        s->fe14 = s->player_814->f16c;
    }

    game = g_game_6645c4->screen_game_149c;
    if (!game) {
        shp = new TShape("btntech.shp", 0xc629);
        s->shp_1c4c = shp;
        if (shp && !shp->valid_14) {
            delete shp;
            s->shp_1c4c = 0;
            s->error_dc = 1;
            goto fail_19;
        }
        shp = new TShape("ico_unit.shp", 0xc62a);
        s->shp_1c50 = shp;
        if (shp && !shp->valid_14) {
            delete shp;
            s->shp_1c50 = 0;
            s->error_dc = 1;
            goto fail_20;
        }
        ((TSprintf44i)sub_5FCE14)(name, "ico_bld%d.shp", 1);
        shp = new TShape(name, 0xc611);
        s->shp_1c54 = shp;
        if (shp && !shp->valid_14) {
            delete shp;
            s->shp_1c54 = 0;
            s->error_dc = 1;
            goto fail_21;
        }
    } else {
        s->shp_1c4c = (TShape*)game->Get_4E8530();
        if (!s->shp_1c4c) {
            s->error_dc = 1;
            goto fail_22;
        }
        s->shp_1c50 = (TShape*)game->Get_4E8540();
        if (!s->shp_1c50) {
            s->error_dc = 1;
            goto fail_23;
        }
        s->shp_1c54 = (TShape*)game->M_4E8510();
        if (!s->shp_1c54) {
            s->error_dc = 1;
            goto fail_24;
        }
    }
    shp = new TShape("arrows.slp", 0xcf0c);
    s->shp_1c68 = shp;
    if (shp && !shp->valid_14) {
        delete shp;
        s->shp_1c68 = 0;
    }
    if (s->shp_1c68 && s->shp_1c68->valid_14 == 1) {
        s->btn_1c70->SetShape_4AF4D0(0, s->shp_1c68, 1);
        s->btn_1c70->SetInt_5AED50(9);
        s->btn_1c70->SetText_4AF510(0, g_662be0);
        s->btn_1c74->SetShape_4AF4D0(0, s->shp_1c68, 0);
        s->btn_1c74->SetInt_5AED50(9);
        s->btn_1c74->SetText_4AF510(0, g_662be0);
    }
    shp = new TShape("technode.slp", 0xc4a3);
    s->shp_1c58 = shp;
    if (shp && !shp->valid_14) {
        delete shp;
        s->shp_1c58 = 0;
    }
    shp = new TShape("techback.slp", 0xc4a5);
    s->shp_1c5c = shp;
    if (shp && !shp->valid_14) {
        delete shp;
        s->shp_1c5c = 0;
        s->error_dc = 1;
        goto fail_25;
    }
    shp = new TShape("techages.slp", 0xc4a6);
    s->shp_1c60 = shp;
    if (shp && !shp->valid_14) {
        delete shp;
        s->shp_1c60 = 0;
        s->error_dc = 1;
        goto fail_26;
    }
    shp = new TShape("tech_tile.slp", 0xc4a7);
    s->shp_1c64 = shp;
    if (shp && !shp->valid_14) {
        delete shp;
        s->shp_1c64 = 0;
    }
    if (s->shp_1c64 && s->shp_1c64->valid_14 == 1) {
        (*pc)->list_100->SetBackgroundShape_4BBAE0((int)"tech_tile.slp", 0xc4a7);
        ((TListPanel*)(*pc)->text_f8)->SetBackgroundShape_4BBAE0((int)"tech_tile.slp", 0xc4a7);
        ((TPanel*)(*pc)->scrollbar_104)->fill_bg_f4 = 0xff;
    }

    s->fe6c = 0x96;
    s->feb4 = 0xe6;
    s->feb8 = 0x19;
    s->fec4 = 0xe6;
    s->fec8 = 0x19;
    if (parent->GetHeight_5C05A0() <= 600) {
        s->fe68 = 2;
        s->fe70 = 2;
        if (s->shp_1c5c->Size_51EB40(s->fe68, &w, &h) == 1)
            s->fe6c = w;
        if (s->shp_1c60->Size_51EB40(s->fe70, &w, &h) == 1)
            s->fe74 = w;
        else
            s->fe74 = 300;
        if (s->shp_1c60->Size_51EB40(s->fe70 * 5 + 3, &w, &h) == 1)
            s->fe78 = w;
        else
            s->fe78 = 0x85;
        s->ff08 = s->fe78; s->ff08 += s->fe74;
        s->ff0c = s->fe78;
        s->fe7c = 0xa7;
        s->fe80 = 0x1d6;
        s->fe84 = 0x16;
        s->fe88 = 0x23;
        s->fe8c = 0x1ae;
        s->fe90 = 0x50;
        s->fe94 = 0x28;
        s->fe98 = 0x50;
        s->fea0 = -30;
        s->fe9c = 3;
        s->fea4 = 0x10e;
        s->fea8 = 300;
        s->feac = 0x1e;
        s->feb0 = 0x73;
        s->febc = 0x37;
        s->fec0 = 0x3c;
        s->fecc = 0x37;
        s->fed0 = 0x50;
        s->fed4 = 0x154;
        s->fed8 = 0x96;
        s->fedc = 0x21;
    } else if (parent->GetHeight_5C05A0() <= 0x300) {
        s->fe68 = 0;
        s->fe70 = 0;
        if (s->shp_1c5c->Size_51EB40(s->fe68, &w, &h) == 1)
            s->fe6c = w;
        if (s->shp_1c60->Size_51EB40(s->fe70, &w, &h) == 1)
            s->fe74 = w;
        else
            s->fe74 = 0x1c2;
        if (s->shp_1c60->Size_51EB40(s->fe70 * 5 + 3, &w, &h) == 1)
            s->fe78 = w;
        else
            s->fe78 = 0x93;
        s->ff08 = s->fe78; s->ff08 += s->fe74;
        s->ff0c = s->fe78;
        s->fe94 = 0x28;
        s->feac = 0x28;
        s->fe7c = 0xbc;
        s->fe80 = 0x251;
        s->fe84 = 0x16;
        s->fe88 = 0x2d;
        s->fe8c = 0x226;
        s->fe98 = 0x5a;
        s->fe90 = 0x50;
        s->fea0 = -40;
        s->fe9c = 0xf;
        s->fea4 = 0x118;
        s->fea8 = 0x1ae;
        s->feb0 = 0x78;
        s->febc = 0x41;
        s->fec0 = 0x41;
        s->fecc = 0x41;
        s->fed0 = 0x55;
        s->fed4 = 0x159;
        s->fed8 = 0x98;
        s->fedc = 0x21;
    } else if (parent->GetHeight_5C05A0() <= 0x400) {
        s->fe68 = 1;
        s->fe70 = 1;
        if (s->shp_1c5c->Size_51EB40(s->fe68, &w, &h) == 1)
            s->fe6c = w;
        if (s->shp_1c60->Size_51EB40(s->fe70, &w, &h) == 1)
            s->fe74 = w;
        else
            s->fe74 = 300;
        if (s->shp_1c60->Size_51EB40(s->fe70 * 5 + 3, &w, &h) == 1)
            s->fe78 = w;
        else
            s->fe78 = 0x88;
        s->ff08 = s->fe78; s->ff08 += s->fe74;
        s->ff0c = s->fe78;
        s->fe94 = 0x28;
        s->feac = 0x28;
        s->fe7c = 0xc8;
        s->fe80 = 0x357;
        s->fe84 = 0x17;
        s->fe88 = 0x32;
        s->fe8c = 0x32e;
        s->fe98 = 0x64;
        s->fe90 = 0x50;
        s->fea0 = -45;
        s->fe9c = 0xf;
        s->fea4 = 0x122;
        s->fea8 = 0x294;
        s->feb0 = 0x7d;
        s->febc = 0x46;
        s->fec0 = 0x46;
        s->fecc = 0x46;
        s->fed0 = 0x5a;
        s->fed4 = 0x1c2;
        s->fed8 = 0x96;
        s->fedc = 0x19;
    } else if (parent->GetHeight_5C05A0() <= 0x4b0) {
        s->fe68 = 1;
        s->fe70 = 1;
        if (s->shp_1c5c->Size_51EB40(s->fe68, &w, &h) == 1)
            s->fe6c = w;
        if (s->shp_1c60->Size_51EB40(s->fe70, &w, &h) == 1)
            s->fe74 = w;
        else
            s->fe74 = 300;
        if (s->shp_1c60->Size_51EB40(s->fe70 * 5 + 3, &w, &h) == 1)
            s->fe78 = w;
        else
            s->fe78 = 0x88;
        s->ff08 = s->fe78; s->ff08 += s->fe74;
        s->ff0c = s->fe78;
        s->fe94 = 0x28;
        s->feac = 0x28;
        s->fe7c = 0xc8;
        s->fe80 = 0x357;
        s->fe84 = 0x17;
        s->fe88 = 0x32;
        s->fe8c = 0x32e;
        s->fe98 = 0x64;
        s->fe90 = 0x50;
        s->fea0 = -45;
        s->fe9c = 0xf;
        s->fea4 = 0x122;
        s->fea8 = 0x294;
        s->feb0 = 0x7d;
        s->febc = 0x46;
        s->fec0 = 0x46;
        s->fecc = 0x46;
        s->fed0 = 0x5a;
        s->fed4 = 0x1c2;
        s->fed8 = 0x96;
        s->fedc = 0x19;
    } else {
        s->fe68 = 0;
        s->fe70 = 0;
        if (s->shp_1c5c->Size_51EB40(s->fe68, &w, &h) == 1)
            s->fe6c = w;
        if (s->shp_1c60->Size_51EB40(s->fe70, &w, &h) == 1)
            s->fe74 = w;
        else
            s->fe74 = 0x1c2;
        if (s->shp_1c60->Size_51EB40(s->fe70 * 5 + 3, &w, &h) == 1)
            s->fe78 = w;
        else
            s->fe78 = 0x93;
        s->ff08 = s->fe78; s->ff08 += s->fe74;
        s->ff0c = s->fe78;
        s->fe94 = 0x28;
        s->feac = 0x28;
        s->fe7c = 0xbc;
        s->fe80 = 0x251;
        s->fe84 = 0x16;
        s->fe88 = 0x2d;
        s->fe8c = 0x226;
        s->fe98 = 0x5a;
        s->fe90 = 0x50;
        s->fea0 = -40;
        s->fe9c = 0xf;
        s->fea4 = 0x118;
        s->fea8 = 0x1ae;
        s->feb0 = 0x78;
        s->febc = 0x41;
        s->fec0 = 0x41;
        s->fecc = 0x41;
        s->fed0 = 0x55;
        s->fed4 = 0x159;
        s->fed8 = 0x98;
        s->fedc = 0x21;
    }
    s->fe48 = 0x40;
    s->fe4c = 0x40;
    s->fe50 = 0x40;
    s->fe54 = 0x40;
    s->fe58 = 0x24;
    s->fe5c = 0x24;
    s->fe60 = 0xe;
    s->fe64 = 3;
    (*pp)->Set_45AE80((int)s->shp_1c54, (int)s->shp_1c4c, (int)s->shp_1c50, (int)s->shp_1c58, 0x24, 0x24);
    s->fdb8 = pw;
    s->fdbc = ph;
    s->fdc0 = s->GetX_47DA00();
    s->fdc4 = s->GetY_49F620();
    if (parent->GetHeight_5C05A0() <= 600)
        s->fdd8 = 1.0f;
    else if (parent->GetHeight_5C05A0() <= 0x300)
        s->fdd8 = 1.28f;
    else if (parent->GetHeight_5C05A0() <= 0x400)
        s->fdd8 = 1.7066667f;
    else if (parent->GetHeight_5C05A0() <= 0x640)
        s->fdd8 = 2.0f;
    else
        s->fdd8 = 1.0f;
    SelectClipRgn(s->render_area_20->DC_38, (void*)s->clip_rgn_8c);
    s->fdf4 = 32.0f;
    s->fdf8 = 32.0f;
    s->fdfc = 27.0f;
    s->ff10 = s->SelectCiv_451DE0();
    if (!s->ff10) {
        s->error_dc = 1;
        return;
    }
    s->fe3c = timeGetTime();
    s->fddc = 0;

    // Each failure exit has its own label: VC6 cross-jumps identical
    // "field_dc = 1; return;" blocks into one, the original keeps them apart.
fail_1: fail_2: fail_3: fail_4: fail_5: fail_6: fail_7: fail_8: fail_9:
fail_10: fail_11: fail_12: fail_13: fail_14: fail_15: fail_16: fail_17: fail_18:
fail_19: fail_20: fail_21: fail_22: fail_23: fail_24: fail_25: fail_26:;
}
#endif

MATCH_FUNC(0x451180)
TribeTechHelpScreen* TribeTechHelpScreen::D_451180(int flags)
{
    ((Td4511a0*)this)->Other_4511a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4511A0)
C_TribeTechHelpScreen_4511A0::~C_TribeTechHelpScreen_4511A0()
{
    TribeTechHelpScreen* s = (TribeTechHelpScreen*)this;
    if (s->player_814) {
        float vx = s->fe10;
        if (vx >= g_61c584) {
            float vy = s->fe14;
            if (vy >= g_61c584)
                ((SGPlayer*)s->player_814)->SetPos_4ACA30(vx, vy, 0);
        }
    }
    if (s->cols_7fc) {
        sub_5F90B0(s->cols_7fc);
        s->cols_7fc = 0;
    }
    if (s->rows_804) {
        sub_5F90B0(s->rows_804);
        s->rows_804 = 0;
    }
    if (s->tech_80c) {
        C_cluster_5942E0* t = s->tech_80c;
        t->Free_592960();
        sub_5F90B0(t);
        s->tech_80c = 0;
    }
    if (s->area_82c) {
        TDrawArea* a = s->area_82c;
        a->Destroy_45FA20();
        sub_5F90B0(a);
        s->area_82c = 0;
    }
    TTechNodeA* na = s->headA_81c;
    while (na) {
        TTechNodeA* n = na;
        na = na->next;
        sub_5F90B0(n);
    }
    s->headA_81c = 0;
    TTechNodeB* nb = s->headB_824;
    while (nb) {
        TTechNodeB* n = nb;
        nb = nb->next;
        sub_5F90B0(n);
    }
    s->headB_824 = 0;
    if (s->shp_1c58) {
        TShape* e = s->shp_1c58;
        e->Dtor_51EAE0();
        sub_5F90B0(e);
        s->shp_1c58 = 0;
    }
    if (s->shp_1c5c) {
        TShape* e = s->shp_1c5c;
        e->Dtor_51EAE0();
        sub_5F90B0(e);
        s->shp_1c5c = 0;
    }
    if (s->shp_1c60) {
        TShape* e = s->shp_1c60;
        e->Dtor_51EAE0();
        sub_5F90B0(e);
        s->shp_1c60 = 0;
    }
    if (s->shp_1c64) {
        TShape* e = s->shp_1c64;
        e->Dtor_51EAE0();
        sub_5F90B0(e);
        s->shp_1c64 = 0;
    }
    RGE_Base_Game* d = (RGE_Base_Game*)this;
    d->Destroy_4A2120(&s->btn_1c6c);
    d->Destroy_4A2120(&s->btn_1c70);
    d->Destroy_4A2120(&s->btn_1c74);
    d->Destroy_4A2120(&s->text_1c78);
    d->Destroy_4A2120(&s->txt_1cd0);
    d->Destroy_4A2120(&s->civs_1cd4);
    d->Destroy_4A2120(&s->popup_1c7c);
    int i;
    for (i = 0; i < 5; i++)
        for (int j = 0; j < 2; j++) {
            d->Destroy_4A2120(&s->txt_1c80[i][j]);
            d->Destroy_4A2120(&s->txt_1ca8[i][j]);
        }
    for (i = 0; i < 4; i++)
        d->Destroy_4A2120(&s->txt_1cd8[i]);
    for (i = 0; i < 2; i++)
        d->Destroy_4A2120(&s->txt_1ce8[i]);
    s->panel_808 = 0;
}
#endif

#ifndef MATCHED_NATIVE
// W11: own-civ arm in place, the two other-civ arms after the final return
// (goto other/noplayer, goto back to the SelectCiv label): 129, worse.
// logic-check 2026-12-16: calls 35/34 = codegen: the original duplicates the +0xF10 = 0x451DE0() call into the other-civ arms' tail (jumps back), ours shares one copy (the layout described above)
// blk-near 2026-12-17: 3 tries + guided_search, best blk 8 (baseline), no drop.
// Left: own-civ arm SelectCiv+panel-base forward before the other arms, second SelectCiv copy jumps back.
// Tried per-arm SelectCiv calls (8, compiler still tail-merges), own arm early return (37, constant push 2), own arm call+goto forward (8).
// close-WIP 2026-12-18: the orig's shape is reproduced byte for byte except one cross-jump direction by
// `ff10 = SelectCiv_451DE0(); goto fwd;` at the end of both other-civ `if (f810)` arms, `fwd:` on the final return
// (1056 vs 1050 B, blk 26: ours keeps the pc!=civ copy and noplayer jumps back; orig keeps noplayer's). Swapping
// two stores in one arm 28, return instead of goto 47, arm order swaps 25/28. Not applied (blk worse than 8).
// 2026-12-21 (wave 4, 8): 36-way script over the two other-civ tails (none / copy+goto inside if(f810) /
// after it) x player-test polarity x pc==civ polarity: best 8 (the copies-in-both form 26-28 keeps the
// pc!=civ copy in every polarity).
WIP_FUNC(0x451440)
int TribeTechHelpScreen::Notify_451440(TPanel* who, int code, int a3, int a4)
{
    if (!who)
        return Forward_4A1BE0(0, code, a3, a4);
    if (who->Get_4A2060()
        && !strcmp((char*)who->Get_4A2060(), "CloseProgramDialog")) {
        if (g_game_6645c4->soundManager_90)
            g_game_6645c4->soundManager_90->StopAll_520F10();
        g_panel_system_66ea48.SetCurrentPanel_49F770("One Button Tech Tree Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("CloseProgramDialog");
        if (code == 0)
            g_game_6645c4->M_41F5F0();
        else {
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            fde0 = 0;
        }
        return 1;
    }
    if (code == 1) {
        if (who == btn_1c6c) {
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            g_panel_system_66ea48.SetCurrentPanel_49F770((char*)(panel_808)->Get_4A2060(), 0);
            g_panel_system_66ea48.DestroyPanel_49F960("One Button Tech Tree Screen");
            return 1;
        }
        if (who == btn_1c70) {
            int step = (int)(fdf8 * 16.0f);
            if (step > 0x200)
                step = 0x200;
            int r = ScrollX_456A10(step);
            fe08 = 1;
            if (r > 0) {
                fe28 = 0;
                fe18 = 0;
                fe40 = 0;
                fe44 = 0;
                fe34 = 0;
                fe38 = 0;
                if (fe20 == 1) {
                    popup_1c7c->SetActive_14(0);
                    fddc = 0;
                    fe20 = 0;
                } else
                    fddc = 1;
                fddc = 0;
                fe1c = 0;
                M_45A1D0();
            }
            SetRedraw_20(2);
            return 1;
        }
        if (who == btn_1c74) {
            int step = (int)(fdf8 * 16.0f);
            if (step > 0x200)
                step = 0x200;
            int r = ScrollX_456A10(-step);
            fe08 = 2;
            if (r > 0) {
                fe28 = 0;
                fe18 = 0;
                fe40 = 0;
                fe44 = 0;
                fe34 = 0;
                fe38 = 0;
                if (fe20 == 1) {
                    popup_1c7c->SetActive_14(0);
                    fddc = 0;
                    fe20 = 0;
                } else
                    fddc = 1;
                fddc = 0;
                fe1c = 0;
                M_45A1D0();
            }
            SetRedraw_20(2);
            return 1;
        }
    } else if (code == 2 && who == (TPanel*)civs_1cd4) {
        int civ = civs_1cd4->M_4B2A90();
        if (civ_818 != civ) {
            C_cluster_5942E0* t;
            if (player_814) {
                int pc = player_814->civ_155;
                if (pc == civ) {
                    f810 = (C_cluster_5942E0*)(int)((TRIBE_World*)W())->Copy29C_5CF620(pc);
                    if (f810) {
                        if (tech_80c) {
                            t = tech_80c;
                            t->Free_592960();
                            sub_5F90B0(t);
                            tech_80c = 0;
                        }
                        civ_818 = player_814->civ_155;
                        tech_80c = f810;
                        f810->Apply_5940C0(player_814);
                        f810 = 0;
                    }
                } else {
                    f810 = (C_cluster_5942E0*)(int)((TRIBE_World*)W())->Copy29C_5CF620(civ);
                    if (f810) {
                        if (tech_80c) {
                            t = tech_80c;
                            t->Free_592960();
                            sub_5F90B0(t);
                            tech_80c = 0;
                        }
                        civ_818 = civ;
                        tech_80c = f810;
                        f810->SetAll_5946C0(5, 3);
                        f810 = 0;
                    }
                }
            } else {
                f810 = (C_cluster_5942E0*)(int)((TRIBE_World*)W())->Copy29C_5CF620(civ);
                if (f810) {
                    if (tech_80c) {
                        t = tech_80c;
                        t->Free_592960();
                        sub_5F90B0(t);
                        tech_80c = 0;
                    }
                    civ_818 = civ;
                    tech_80c = f810;
                    f810->SetAll_5946C0(5, 3);
                    f810 = 0;
                }
            }
            ff10 = SelectCiv_451DE0();
        }
    }
    return Forward_4A1BE0(who, code, a3, a4);
}
#endif

// 0x451860 — mouse press: over a tree item (0x4598F0) arm the hover popup
// for it, show the popup panel and redraw; then the panel_ez handler.
MATCH_FUNC(0x451860)
int TribeTechHelpScreen::Mouse_451860(int a1, int x, int y, int a4, int a5)
{
    if (M_4598F0(x, y) == 1) {
        fe20 = 1;
        fe40 = 1;
        fe44 = (TTechCell*)fe18;
        fe28 = 0;
        popup_1c7c->SetActive_14(1);
        fddc = 0;
        SetRedraw_20(1);
    }
    return M_4A3370(a1, x, y, a4, a5);
}

// 0x4518E0 — mouse move: leaving the armed item (0x4596A0) drops the hover
// state and hides the popup; then the panel_ez handler 0x4A6570.
MATCH_FUNC(0x4518E0)
int TribeTechHelpScreen::Move_4518E0(int x, int y, int a3, int a4)
{
    fe28 = 0;
    if (fe20 == 1 && HitTest_4596A0(x, y) != fe18) {
        fe40 = 0;
        fe44 = 0;
        fe18 = 0;
        fe20 = 0;
        fe28 = 0;
        fe34 = 0;
        fe38 = 0;
        popup_1c7c->SetActive_14(0);
        fddc = 0;
        SetRedraw_20(1);
    }
    return M_4A6570(x, y, a3, a4);
}

MATCH_FUNC(0x451970)
int TribeTechHelpScreen::Key_451970(int key, int a2, int alt, int ctrl, int shift)
{
    int cmd = ((THotkeyTable*)g_game_6645c4->Get_5BC9B0())->Find_472FB0(1, key, ctrl, alt, shift);
    if (cmd == 0x2b) {
        if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
            g_game_6645c4->Hook_41F730(0, 0);
        g_panel_system_66ea48.SetCurrentPanel_49F770((char*)(panel_808)->Get_4A2060(), 0);
        g_panel_system_66ea48.DestroyPanel_49F960("One Button Tech Tree Screen");
    }
    if (key == 0x1b && cmd != 0x2b) {
        if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
            g_game_6645c4->Hook_41F730(0, 0);
        g_panel_system_66ea48.SetCurrentPanel_49F770((char*)(panel_808)->Get_4A2060(), 0);
        g_panel_system_66ea48.DestroyPanel_49F960("One Button Tech Tree Screen");
    }
    return 0;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x451A60)
int TribeTechHelpScreen::Idle_451A60()
{
    T451A60Point pt;
    EdgeScroll_459400();
    Scroll_451BA0();
    GetCursorPos(&pt);
    int x = pt.x - g_game_6645c4->progInfo_24->border_8c8;
    int y = pt.y;
    if (fe28 == 0) {
        if (fe34 == x && fe38 == y) {
            if (fe20 != 1 && HitTest_4596A0(x, y)) {
                fe24 = timeGetTime();
                fe28 = 1;
            }
        } else {
            fe34 = x;
            fe38 = y;
        }
    } else if (fe28 == 1 && timeGetTime() - fe24 >= 500) {
        M_4598F0(x, y);
        fe20 = 1;
        fe40 = 1;
        fe44 = (TTechCell*)fe18;
        fe28 = 0;
        fe34 = x;
        fe38 = y;
        popup_1c7c->SetActive_14(1);
        fddc = 0;
        SetRedraw_20(1);
    }
    int r = M_4A1160();
    if (panel_808)
        panel_808->slot_19();
    return r;
}
#endif

#ifndef MATCHED_NATIVE
// 0x451BA0 — arrow-key scrolling while this window is in front (and the
// close-program dialog is not up): left/right held scroll by elapsed time
// (capped at 128) through 0x456A10; a scroll drops the hover popup and
// re-lays the view (0x45A1D0).
// Matched (wave 11): the no-key arm is `goto clear;` into the `if (!dir) fde4 = 0;`
// body, and one shared `fde8 = now; moved = 1;` after the dir arms (VC6 duplicates
// it into the -1 arm); fewer moved defs let the 0 constant win ebx.
MATCH_FUNC(0x451BA0)
int TribeTechHelpScreen::Scroll_451BA0()
{
    unsigned char keys[256];
    short dir;
    int moved;
    if (GetForegroundWindow() != render_area_20->Wnd_4 || !have_focus_78) {
        fde4 = 0;
        return 0;
    }
    if (curr_child_3c && curr_child_3c->Get_4A2060()
        && !strcmp((char*)curr_child_3c->Get_4A2060(), "CloseProgramDialog")) {
        fde4 = 0;
        return 0;
    }
    GetKeyboardState(keys);
    moved = 0;
    if (keys[0x25] > 1)
        dir = -1;
    else if (keys[0x27] > 1)
        dir = 1;
    else
        goto clear;
    {
        unsigned long now = timeGetTime();
        unsigned long el = now - fde8;
        if (!fde4 || el >= 0x1b) {
            int step = (int)((float)el / fdfc * fdf8);
            if (step > 0x80)
                step = 0x80;
            if (!fde4)
                fde4 = 1;
            fe04 = 0;
            fe00 = 0;
            if (dir == -1) {
                fe04 = ScrollX_456A10(step);
                fe08 = 1;
            } else if (dir == 1) {
                fe04 = ScrollX_456A10(-step);
                fe08 = 2;
            }
            fde8 = now;
            moved = 1;
        }
    }
    if (!dir)
clear:
        fde4 = 0;
    if (moved && fe04 > 0) {
        fe28 = 0;
        fe18 = 0;
        fe40 = 0;
        fe44 = 0;
        fe34 = 0;
        fe38 = 0;
        if (fe20 == 1) {
            popup_1c7c->SetActive_14(0);
            fddc = 0;
            fe20 = 0;
        } else {
            fddc = 1;
        }
        fe1c = 0;
        M_45A1D0();
        SetRedraw_20(1);
    }
    return moved;
}
#endif

// 0x451DC0 — forward (a1, a5, a6, a7) to the panel_ez 0x4B9B60 setup.
MATCH_FUNC(0x451DC0)
int TribeTechHelpScreen::M_451DC0(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    return M_4B9B60(a1, a5, a6, a7);
}

// 0x451DE0 — select civ civ_818 (1..13): load its civ text string, show it,
// select it in the civ list, note the player's age when the player is that
// civ, then rebuild the tree.
MATCH_FUNC(0x451DE0)
int TribeTechHelpScreen::SelectCiv_451DE0()
{
    if (tech_80c == 0)
        return 0;
    if (civ_818 < 0)
        return 0;
    Reset_4521E0();
    switch (civ_818) {
    case 7:
        M_4A2140(0x4ebc, text_143c, 0x800);
        stringId_ee0 = 0x4ebc;
        break;
    case 6:
        M_4A2140(0x4ebb, text_143c, 0x800);
        stringId_ee0 = 0x4ebb;
        break;
    case 3:
        M_4A2140(0x4eb8, text_143c, 0x800);
        stringId_ee0 = 0x4eb8;
        break;
    case 5:
        M_4A2140(0x4eba, text_143c, 0x800);
        stringId_ee0 = 0x4eba;
        break;
    case 8:
        M_4A2140(0x4ebd, text_143c, 0x800);
        stringId_ee0 = 0x4ebd;
        break;
    case 9:
        M_4A2140(0x4ebe, text_143c, 0x800);
        stringId_ee0 = 0x4ebe;
        break;
    case 4:
        M_4A2140(0x4eb9, text_143c, 0x800);
        stringId_ee0 = 0x4eb9;
        break;
    case 10:
        M_4A2140(0x4ebf, text_143c, 0x800);
        stringId_ee0 = 0x4ebf;
        break;
    case 12:
        M_4A2140(0x4ec1, text_143c, 0x800);
        stringId_ee0 = 0x4ec1;
        break;
    case 13:
        M_4A2140(0x4ec2, text_143c, 0x800);
        stringId_ee0 = 0x4ec2;
        break;
    case 11:
        M_4A2140(0x4ec0, text_143c, 0x800);
        stringId_ee0 = 0x4ec0;
        break;
    case 2:
        M_4A2140(0x4eb7, text_143c, 0x800);
        stringId_ee0 = 0x4eb7;
        break;
    case 1:
        M_4A2140(0x4eb6, text_143c, 0x800);
        stringId_ee0 = 0x4eb6;
        break;
    default:
        M_4A2140(0x4eb6, text_143c, 0x800);
        stringId_ee0 = 0x4eb6;
        break;
    }
    text_1c78->SetText_108(text_143c, 0, 0);
    civs_1cd4->M_4B28B0(civ_818);
    if (player_814 != 0 && player_814->civ_155 == civ_818)
        f1c3c = (int)player_814->attrs_a8[6];
    else
        f1c3c = -1;
    if (Rebuild_4520E0() == 0)
        return 0;
    M_459E20(1);
    fddc = 0;
    this->SetRedraw_20(2);
    return 1;
}

// 0x4520E0 — rebuild the tree: run the three layout passes, place columns,
// compute the content extent, draw, then free both node lists.
MATCH_FUNC(0x4520E0)
int TribeTechHelpScreen::Rebuild_4520E0()
{
    if (tech_80c == 0)
        return 0;
    if (M_4522D0() <= 0)
        return 0;
    if (M_452CE0() <= 0)
        return 0;
    if (M_453FC0() == 0)
        return 0;
    MarkDoneRows_455590();
    SplitLabels_4556E0();
    M_455930();
    fdd4 = feec[tech_80c->count_0];
    fdd0 = (fe4c + 3) * colCount_7f8 + ff0c + ff08 + ff04 + 3;
    AlignColumns_455D00();
    TTechNodeA* a = headA_81c;
    while (a != 0) {
        TTechNodeA* p = a;
        a = a->next;
        sub_5F90B0(p);
    }
    headA_81c = 0;
    TTechNodeB* b = headB_824;
    while (b != 0) {
        TTechNodeB* p = b;
        b = b->next;
        sub_5F90B0(p);
    }
    headB_824 = 0;
    return 1;
}

// 0x4521E0 — reset: clear the id tables, free the column/row tables and both
// node lists.
MATCH_FUNC(0x4521E0)
int TribeTechHelpScreen::Reset_4521E0()
{
    int i;
    for (i = 0; i < 50; i++)
        vals_840[i] = 0;
    for (i = 0; i < 150; i++)
        arr_908[i] = 0;
    for (i = 0; i < 150; i++)
        arr_b60[i] = 0;
    for (i = 0; i < 6; i++)
        feec[i] = 0;
    fdd0 = 0;
    fdd4 = 0;
    f838 = 0;
    f83c = 0;
    fe04 = 0;
    fe00 = 0;
    if (cols_7fc != 0) {
        sub_5F90B0(cols_7fc);
        cols_7fc = 0;
    }
    if (rows_804 != 0) {
        sub_5F90B0(rows_804);
        rows_804 = 0;
    }
    TTechNodeA* a = headA_81c;
    while (a != 0) {
        TTechNodeA* p = a;
        a = a->next;
        sub_5F90B0(p);
    }
    headA_81c = 0;
    tailA_820 = 0;
    TTechNodeB* b = headB_824;
    while (b != 0) {
        TTechNodeB* p = b;
        b = b->next;
        sub_5F90B0(p);
    }
    headB_824 = 0;
    tailB_828 = 0;
    return 1;
}

#define TT4522(r, v, id) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(id); \
        } \
    }
#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
#define TT4522_0(r, v, id) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, 0, r, (int)cr); \
            Add_4567F0(id); \
        } \
    }
#define TT4522_LAST(r, v, id) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(id); \
        } \
    }
// logic-check 2026-12-16: fields +0xc/+0x7c, imms 2/6 = bug fixed: chain-2 blocks 0x256..0x9b set rec->fc = 6 before BoxCount, 0xEC also rec->b7c = 2, and the 0x75 block marks 0xEC placed (original-game copy-paste bug, kept); ours had none of it (306 -> 315: the 6 sits in ebp, not ebx, same role swap as above)
// big-WIP wave 2026-12-17: pickwhatif --at 4 --shift 1 (one more rr pick in the first TT4522 block) -> 111: the missing pick is the original's `mov ecx,edi; push ecx` copy of cur per block; no spelling found (`{ pv = v; f(pv) }`, `(T*)(int)v`: no change). The rest is the ebx/ebp role swap.
// 2026-12-21 wave 6 (315 -> MATCH): the frame is a `count` and a `first` local, not a {count, first}
// struct: the original's store of the first node ([esp+0x14]) is `first`'s home, and block 2 passes
// `first` (the `mov ecx,edi; push ecx` copy), with `cur = first;` after the 0x6D BoxCount. The old
// `st.first = cur` was a stand-in for that store (BuildBoxes only touches *a2).
MATCH_FUNC(0x4522D0)
int TribeTechHelpScreen::M_4522D0()
{
    S5953D0Rec* rec;
    S5953D0Rec* rec2;
    S595380Rec* cr;
    TTechNodeA* prev = 0;
    TTechNodeA* cur;
    int count = 0;
    cr = tech_80c->Find_595380(1);
    if (!cr)
        return -1;
    SumBoxes_456310((TTechReqList*)cr);
    rec = tech_80c->Find_5953D0(0x6d);
    if (!rec)
        return -1;
    TTechNodeA* first = BuildBoxes_456470(rec->field_0, &count, prev, rec, (int)cr);
    Add_4567F0(0x6d);
    BoxCount_456360(rec->field_0);
    cur = first;
    rec = tech_80c->Find_5953D0(0x26d);
    if (rec) {
        BoxCount_456360(rec->field_0);
        cr = tech_80c->Find_595380(tech_80c->M_595500(rec));
        if (cr) {
            cur = BuildBoxes_456470(rec->field_0, &count, first, rec, (int)cr);
            Add_4567F0(0x26d);
        }
    }
    TT4522(rec, cur, 0x31)
    TT4522(rec, cur, 0x67)
    TT4522(rec, cur, 0xd1)
    TT4522(rec, cur, 0x248)
    TT4522(rec, cur, 0x232)
    TT4522(rec, cur, 0x54)
    TT4522(rec, cur, 0x44)
    TT4522_LAST(rec, cur, 0x32)
    TT4522_0(rec2, prev, 0x57)
    TT4522(rec2, prev, 0xc)
    TT4522(rec2, prev, 0x65)
    TT4522(rec2, prev, 0x114)
    TT4522(rec2, prev, 0x2d)
    TT4522(rec2, prev, 0xc7)
    TT4522P(rec2, prev, 0x256, 0x256, rec2->fc = 6;)
    TT4522P(rec2, prev, 0x4f, 0x4f, rec2->fc = 6;)
    TT4522P(rec2, prev, 0xea, 0xea, rec2->fc = 6;)
    TT4522P(rec2, prev, 0xeb, 0xeb, rec2->fc = 6;)
    TT4522P(rec2, prev, 0xec, 0xec, rec2->b7c = 2; rec2->fc = 6;)
    TT4522P(rec2, prev, 0x48, 0x48, rec2->fc = 6;)
    TT4522P(rec2, prev, 0x1e7, 0x1e7, rec2->fc = 6;)
    TT4522P(rec2, prev, 0x75, 0xec, rec2->fc = 6;)  // original marks 0xEC placed here, not 0x75
    TT4522P(rec2, prev, 0x9b, 0x9b, rec2->fc = 6;)
    TT4522(rec2, prev, 0x68)
    TT4522(rec2, prev, 0x52)
    TT4522_LAST(rec2, prev, 0x46)
    return count;
}
#undef TT4522
#undef TT4522P
#undef TT4522_0
#undef TT4522_LAST

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
#define TT452_U(q, id) \
    r470 = tech_80c->Find_595470(id); \
    cr = tech_80c->Find_595380(tech_80c->M_595500((S5953D0Rec*)r470)); \
    if (CanPlaceUnit_457460(0, 0, -1, 0, q, (int*)bld, (int*)cr, r470) == 1) \
        PlaceUnit_456FD0(0, 0, -1, 0, q, last, 0, (int*)bld, (int*)cr, r470);
#define TT452_T(q, id) \
    r420 = tech_80c->Find_595420(id); \
    cr = tech_80c->Find_595380(tech_80c->M_5954C0(r420)); \
    if (CanPlaceTech_4575E0(0, 0, -1, 0, q, (int*)bld, (int*)cr, r420) == 1) \
        PlaceTech_456B60(0, 0, -1, 0, q, last, 0, (int*)bld, (int*)cr, r420);
#pragma intrinsic(memset)
// MATCH 2026-12-18: W11 named rid in first pass; blk-near added named int rid
// in the final unit loop and final tech loop req checks (52 -> 17 -> 2), then
// rewrote the mark loop's outer k loop as k=0; do {...} while (++k < 5) to
// match the original's jge-next/jmp-top exit (last 1 instruction).
MATCH_FUNC(0x452CE0)
int TribeTechHelpScreen::M_452CE0()
{
    int count;
    TTechNodeA* a;
    TTechNodeB* first;
    TTechNodeB* last;
    TTechNodeB* cur;
    TTechNodeB* n;
    TTechNodeB* q;
    S5953D0Rec* bld;
    S595380Rec* cr;
    S595420* r420;
    S595420* r2;
    S595470Rec* r470;
    S595470Rec* r3;
    int k;
    int m;
    int t;
    int id;

    count = 0;
    for (a = headA_81c; a; a = a->next) {
        bld = tech_80c->Find_5953D0(a->f4);
        q = NewNodeB_456650(count, bld, a, 0);
        count++;
        InsertNodeB_456410(tailB_828, q);
    }
    memset(arr_b60, 0, sizeof(arr_b60));
    memset(arr_908, 0, sizeof(arr_908));
    first = headB_824;
    last = first;
    for (cur = headB_824; cur; cur = cur->next) {
        if (cur->fc == first->fc) {
            last = cur;
            continue;
        }
        bld = tech_80c->Find_5953D0(first->fc);
        if (bld == 0)
            continue;
        n = first;
        q = first;
        switch (bld->field_0) {
        case 0x54:
            TT452_U(q, 0x13)
            TT452_U(q, 0xf)
            q = q->next;
            TT452_U(q, 0x17)
            q = q->next;
            TT452_T(q, 0x80)
            break;
        case 0x31:
            TT452_T(q, 0x118)
            q = q->next;
            TT452_T(q, 0x23)
            q = q->next;
            TT452_T(q, 0x117)
            break;
        case 0x2d:
            TT452_T(q, 0xd)
            TT452_T(q, 0x11)
            TT452_T(q, 0x211)
            q = q->next;
            TT452_T(q, 0x221)
            TT452_T(q, 0x20f)
            q = q->next;
            TT452_T(q, 0x21b)
            if (civ_818 == 0xb) {
                q = q->next;
                TT452_T(q, 0xfa)
            }
            break;
        case 0x65:
            TT452_T(q, 0x149)
            q = q->next;
            TT452_T(q, 0x26)
            q = q->next;
            TT452_T(q, 0x1c0)
            break;
        case 0x248:
            TT452_U(q, 0x116)
            q = q->next;
            TT452_U(q, 0x37)
            break;
        case 0x68:
            TT452_U(q, 0x13c)
            TT452_U(q, 0xe6)
            q = q->next;
            TT452_U(q, 0xfc)
            TT452_U(q, 0xe9)
            q = q->next;
            TT452_U(q, 0xe7)
            TT452_U(q, 0x2d)
            q = q->next;
            TT452_U(q, 0x13f)
            q = q->next;
            TT452_T(q, 0x7d)
            break;
        }
        if (first) {
            do {
                for (k = 0; k < tech_80c->count_0; k++) {
                    cr = &tech_80c->arr_4[k];
                    if (cr) {
                        for (m = 0; m < bld->count_18; m++) {
                            id = bld->list_1c[m];
                            r420 = tech_80c->Find_595420(id);
                            if (r420 && InTable908_456730(id) != 1 && cr->field_0 == tech_80c->M_5954C0(r420)) {
                                if (bld->field_0 == 0x52 && r420->f8 == 3 && r420->field_0 != 0x14b)
                                    continue;
                                if (bld->field_0 == 0x2d && (r420->field_0 == 0xfa || r420->field_0 == 0x215)
                                    && civ_818 != 0xb)
                                    continue;
                                for (t = 0; t < r420->nReq_20; t++) {
                                    if (r420->reqKind_4c[t] == 2) {
                                        r2 = tech_80c->Find_595420(r420->reqId_24[t]);
                                        if (r2 && tech_80c->Count_595540(r2) == tech_80c->Count_595540(r420))
                                            goto next_t1;
                                    }
                                }
                                if (CanPlaceTech_4575E0(0, 0, -1, 0, n, (int*)bld, (int*)cr, r420) == 1)
                                    PlaceTech_456B60(0, 0, -1, 0, n, last, 0, (int*)bld, (int*)cr, r420);
                            }
                        next_t1:;
                        }
                        for (m = 0; m < bld->count_20; m++) {
                            id = bld->list_24[m];
                            r470 = tech_80c->Find_595470(id);
                            if (r470 && InTableB60_456760(id) != 1 && id != 0x68 && id != 0x66 && id != 0x67
                                && cr->field_0 == tech_80c->M_595500((S5953D0Rec*)r470)) {
                                for (t = 0; t < r470->nReq_28; t++) {
                                    if (r470->reqKind_54[t] == 3) {
                                        int rid = r470->reqId_2c[t];
                                        r3 = tech_80c->Find_595470(rid);
                                        if (r3 && tech_80c->Count_595560(r3) == tech_80c->Count_595560(r470))
                                            goto next_u1;
                                    }
                                }
                                if (CanPlaceUnit_457460(0, 0, -1, 0, n, (int*)bld, (int*)cr, r470) == 1)
                                    PlaceUnit_456FD0(0, 0, -1, 0, n, last, 0, (int*)bld, (int*)cr, r470);
                            }
                        next_u1:;
                        }
                    }
                }
            } while (n != last && (n = n->next) != 0);
        }
        first = cur;
        last = cur;
    }
    for (n = first; n; n = n->next) {
        bld = tech_80c->Find_5953D0(n->fc);
        for (k = 0; k < tech_80c->count_0; k++) {
            cr = &tech_80c->arr_4[k];
            if (cr) {
                for (m = 0; m < bld->count_18; m++) {
                    id = bld->list_1c[m];
                    r420 = tech_80c->Find_595420(id);
                    if (r420 && InTable908_456730(id) != 1 && cr->field_0 == tech_80c->M_5954C0(r420)) {
                        for (t = 0; t < r420->nReq_20; t++) {
                            if (r420->reqKind_4c[t] == 2) {
                                int rid = r420->reqId_24[t];
                                r2 = tech_80c->Find_595420(rid);
                                if (r2 && tech_80c->Count_595540(r2) == tech_80c->Count_595540(r420))
                                    goto next_t2;
                            }
                        }
                        if (CanPlaceTech_4575E0(0, 0, -1, 0, n, (int*)bld, (int*)cr, r420) == 1)
                            PlaceTech_456B60(0, 0, -1, 0, n, 0, 0, (int*)bld, (int*)cr, r420);
                    }
                next_t2:;
                }
                for (m = 0; m < bld->count_20; m++) {
                    id = bld->list_24[m];
                    r470 = tech_80c->Find_595470(id);
                    if (r470 && InTableB60_456760(id) != 1 && id != 0x68 && id != 0x66 && id != 0x67
                        && cr->field_0 == tech_80c->M_595500((S5953D0Rec*)r470)) {
                        for (t = 0; t < r470->nReq_28; t++) {
                            if (r470->reqKind_54[t] == 3) {
                                int rid = r470->reqId_2c[t];
                                r3 = tech_80c->Find_595470(rid);
                                if (r3 && tech_80c->Count_595560(r3) == tech_80c->Count_595560(r470))
                                    goto next_u2;
                            }
                        }
                        if (CanPlaceUnit_457460(0, 0, -1, 0, n, (int*)bld, (int*)cr, r470) == 1)
                            PlaceUnit_456FD0(0, 0, -1, 0, n, 0, 0, (int*)bld, (int*)cr, r470);
                    }
                next_u2:;
                }
            }
        }
    }
    for (n = headB_824; n; n = n->next) {
        k = 0;
        do {
            for (m = 0; m < 5; m++)
                if (n->t18[k][m] >= 0)
                    goto found;
        } while (++k < 5);
        continue;
    found:
        n->t400[k][m] = 1;
        n->t464[k][m] = n->fc;
        n->t4c8[k][m] = n->f10;
    }
    return count;
}
#pragma function(memset)
#undef TT4522P
#undef TT452_U
#undef TT452_T
#pragma function(memset)

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
#define TT453_CIV(c) ((T453FC0Civ*)g_game_6645c4->world_41C->entries_54[c])
// WIP: 197 instructions differ (was 305; permute: field ptr fp1=&cp->units_1c, temp tmp1 obj_1f4, swapped p1/p2 reads; cleaned tmp1, kept fp1 for gain). Left: register/scheduling differences.
// 2026-12-21 wave 6 (182 -> 176): the Find_5953D0 result as a local before the Deps_5958F0 call (argloc).
WIP_FUNC(0x453FC0) // 5456 vs 5582 B, ~300 diff lines: column pass and the two link passes match up to stack slots; the orig frame has one more dword: in the cell pass it keeps a separate cell-offset IV ([esp+0x10], g*0xCD0+k*0x290; outer loop `cmp goff,0x4010`) beside ebx=row+cell offset and rebuilds rows+roff+celloff in the kind-3 block, ours folds it into ebx and counts g down (tried cell[0][g*5+k], store orders, permute.py)
int TribeTechHelpScreen::M_453FC0()
{
    int civ;
    int i = 0;
    int r;
    int g;
    int k;
    int j;
    int v;
    int p1;
    int p2;
    char* s;
    TTechNodeA* a;
    TTechNodeB* b;
    T453FC0Civ* cp;
    S595470Rec* r470;
    S595420* r420;
    C_cluster_58F260* tbl;
    C_cluster_58F260_Rec* recs;
    T595600Out out;
    char buf[0x200];

    if (headA_81c == 0)
        return 0;
    if (headB_824 == 0)
        return 0;
    if (player_814 == 0)
        civ = civ_818;
    else
        civ = player_814->civ_155;
    colCount_7f8 = 0;
    for (a = headA_81c; a; a = a->next)
        colCount_7f8++;
    if (colCount_7f8 <= 0)
        return 0;
    cols_7fc = (TTechCol*)sub_5F8FF0(colCount_7f8, 0x2e8);
    if (cols_7fc == 0)
        return 0;
    for (a = headA_81c; a && i < colCount_7f8; a = a->next, i++) {
        cols_7fc[i].f0 = i;
        cols_7fc[i].id_4 = a->f4;
        cols_7fc[i].f8 = a->f8;
        cols_7fc[i].fc = a->f10;
        cols_7fc[i].f2a4 = a->f20;
        for (k = 0; k < 5; k++)
            cols_7fc[i].f2a8[k] = a->prereq[k];
        cols_7fc[i].f2bc = 0;
        cols_7fc[i].f2a0 = a->f14;
        cols_7fc[i].f2e4 = a->f44;
        cols_7fc[i].f2d8 = -1;
        cols_7fc[i].f2e0 = -1;
        cols_7fc[i].f2dc = -1;
        cols_7fc[i].f10 = i;
        cols_7fc[i].f14 = i;
        cols_7fc[i].f18 = a->f4;
        cols_7fc[i].f204 = a->f10;
        cols_7fc[i].f208 = a->f8;
        cols_7fc[i].f210 = a->f1c;
        cols_7fc[i].f214 = a->f14;
        cols_7fc[i].f218 = 1;
        cols_7fc[i].b21c = 0;
        cols_7fc[i].f25c = a->f38;
        cols_7fc[i].f268 = a->f40;
        cols_7fc[i].f260 = -1;
        cols_7fc[i].f264 = a->f3c;
        cols_7fc[i].f26c = 0;
        cols_7fc[i].f270 = -1;
        cols_7fc[i].f274 = -1;
        cols_7fc[i].f278 = -1;
        cols_7fc[i].f27c = 0;
        cols_7fc[i].f294 = -1;
        cols_7fc[i].f290 = -1;
        cols_7fc[i].f298 = -1;
        cols_7fc[i].f29c = -1;
        cols_7fc[i].f280 = -1;
        cols_7fc[i].f280 = -1;
        cols_7fc[i].f288 = -1;
        cols_7fc[i].f28c = -1;
        cols_7fc[i].f20 = -1;
        cols_7fc[i].name_24[0] = 0;
        cols_7fc[i].name_9c[0] = 0;
        cols_7fc[i].line1_114[0] = 0;
        cols_7fc[i].line2_18c[0] = 0;
        cols_7fc[i].f1c = cols_7fc[i].id_4;
        cols_7fc[i].f20c = a->f18;
        if (cols_7fc[i].f18 >= 0 && cols_7fc[i].f18 < (cp = TT453_CIV(civ))->count_18 && cp->units_1c[cols_7fc[i].f18]) {
            v = cp->units_1c[cols_7fc[i].f18]->s1c2 + cp->units_1c[cols_7fc[i].f18]->s54;
            if (cols_7fc[i].f1c == 0x9b) {
                cols_7fc[i].f20 = 0x2e;
                if (player_814 && player_814->civ_155 == civ_818
                    && player_814->Tree()->M_5903AB(0xc2) == 3)
                    cols_7fc[i].f20c = 5;
            } else if (cols_7fc[i].id_4 == 0xea) {
                cols_7fc[i].f20 = 0x4c;
                if (player_814 && player_814->civ_155 == civ_818
                    && player_814->Tree()->M_5903AB(0x8c) == 3)
                    cols_7fc[i].f20c = 5;
            } else if (cols_7fc[i].id_4 == 0xeb) {
                cols_7fc[i].f20 = 0x10;
                if (player_814 && player_814->civ_155 == civ_818
                    && player_814->Tree()->M_5903AB(0x3f) == 3)
                    cols_7fc[i].f20c = 5;
            } else if (cols_7fc[i].id_4 == 0xec) {
                cols_7fc[i].f20 = 0x2a;
                if (player_814 && player_814->civ_155 == civ_818
                    && player_814->Tree()->M_5903AB(0x40) == 3)
                    cols_7fc[i].f20c = 5;
            } else
                cols_7fc[i].f20 = v;
            cols_7fc[i].f280 = TT453_CIV(civ)->units_1c[cols_7fc[i].f18]->s0c;
            cols_7fc[i].f284 = TT453_CIV(civ)->units_1c[cols_7fc[i].f18]->s0e;
            cols_7fc[i].f288 = TT453_CIV(civ)->units_1c[cols_7fc[i].f18]->ia4;
            cols_7fc[i].f28c = TT453_CIV(civ)->units_1c[cols_7fc[i].f18]->ia8;
            if (cols_7fc[i].f280 > 0)
                g_game_6645c4->GetString_41C920(cols_7fc[i].f280, cols_7fc[i].name_24, 0x78);
            if (cols_7fc[i].name_24[0] == 0)
                strcpy(cols_7fc[i].name_24, TT453_CIV(civ)->units_1c[cols_7fc[i].f18]->name_8);
            if (cols_7fc[i].f280 > 0)
                g_game_6645c4->GetString_41C920(cols_7fc[i].f280 + 9000, cols_7fc[i].name_9c, 0x78);
            if (cols_7fc[i].name_9c[0] == 0)
                strcpy(cols_7fc[i].name_9c, TT453_CIV(civ)->units_1c[cols_7fc[i].f18]->name_8);
        }
        for (k = 0; k < 5; k++) {
            if (a->child[k] == 0)
                break;
            a->child[k]->f8 = i;
        }
    }
    rowCount_800 = 0;
    for (b = headB_824; b; b = b->next)
        rowCount_800++;
    if (rowCount_800 <= 0)
        return 0;
    rows_804 = (TTechRow*)sub_5F8FF0(rowCount_800, 0x405c);
    if (rows_804 == 0)
        return 0;
    for (r = 0, b = headB_824; b && r < rowCount_800; b = b->next, r++) {
        rows_804[r].f0 = r;
        rows_804[r].f4 = b->f8;
        rows_804[r].f8 = 0;
        rows_804[r].fc = b->fc;
        rows_804[r].f10 = b->f10;
        rows_804[r].f14 = b->f14;
        rows_804[r].f4034 = b->f52c;
        rows_804[r].f4050 = -1;
        rows_804[r].f4054 = -1;
        rows_804[r].f4058 = -1;
        for (g = 0; g < 5; g++) {
            for (k = 0; k < 5; k++) {
                p1 = -1;
                p2 = -1;
                if (b->te0[g][k] == 4) {
                    r470 = tech_80c->Find_595470(b->t18[g][k]);
                    if (r470) {
                        p1 = r470->f80;
                        p2 = tech_80c->M_595500((S5953D0Rec*)r470);
                    }
                } else if (b->te0[g][k] == 3) {
                    r420 = tech_80c->Find_595420(b->t18[g][k]);
                    if (r420) {
                        p1 = r420->f78;
                        p2 = tech_80c->M_5954C0(r420);
                    }
                }
                rows_804[r].cell[g][k].f0 = r;
                rows_804[r].cell[g][k].f4 = i;
                rows_804[r].cell[g][k].id_8 = b->t18[g][k];
                rows_804[r].cell[g][k].f1f4 = p1;
                rows_804[r].cell[g][k].f1f8 = p2;
                rows_804[r].cell[g][k].f1fc = b->t7c[g][k];
                if (b->t18[g][k] == 5 && civ_818 == 4) {
                    if (player_814) {
                        if (player_814->civ_155 == 4) {
                            if (b->t7c[g][k] != 5)
                                rows_804[r].cell[g][k].f1fc = 2;
                        } else
                            rows_804[r].cell[g][k].f1fc = 5;
                    } else
                        rows_804[r].cell[g][k].f1fc = 5;
                }
                if (g_game_6645c4 && b->te0[g][k] == 4 && b->t18[g][k] == 0x198 && g_game_6645c4->Get_5BB140() == 1)
                    rows_804[r].cell[g][k].f1fc = 3;
                rows_804[r].cell[g][k].kind_204 = b->te0[g][k];
                rows_804[r].cell[g][k].f200 = b->t20c[g][k];
                rows_804[r].cell[g][k].f208 = 2;
                rows_804[r].cell[g][k].f268 = b->t1a8[g][k];
                rows_804[r].cell[g][k].f254 = b->t338[g][k];
                rows_804[r].cell[g][k].f250 = b->t39c[g][k];
                rows_804[r].cell[g][k].f258 = b->t2d4[g][k];
                rows_804[r].cell[g][k].f24c = b->t270[g][k];
                rows_804[r].cell[g][k].f26c = 0;
                rows_804[r].cell[g][k].f25c = b->t400[g][k];
                rows_804[r].cell[g][k].f260 = b->t464[g][k];
                rows_804[r].cell[g][k].f264 = b->t4c8[g][k];
                rows_804[r].cell[g][k].f284 = -1;
                rows_804[r].cell[g][k].f280 = -1;
                rows_804[r].cell[g][k].f288 = -1;
                rows_804[r].cell[g][k].f28c = -1;
                rows_804[r].cell[g][k].f270 = -1;
                rows_804[r].cell[g][k].f270 = -1;
                rows_804[r].cell[g][k].f278 = -1;
                rows_804[r].cell[g][k].f27c = -1;
                rows_804[r].cell[g][k].f10 = -1;
                rows_804[r].cell[g][k].name_14[0] = 0;
                rows_804[r].cell[g][k].name_8c[0] = 0;
                rows_804[r].cell[g][k].line1_104[0] = 0;
                rows_804[r].cell[g][k].line2_17c[0] = 0;
                rows_804[r].cell[g][k].fc = rows_804[r].fc;
                if (rows_804[r].cell[g][k].kind_204 == 3) {
                    if (rows_804[r].cell[g][k].id_8 >= 0
                        && rows_804[r].cell[g][k].id_8 < (cp = TT453_CIV(civ))->count_18
                        && cp->units_1c[rows_804[r].cell[g][k].id_8]) {
                        T453FC0Unit*** fp1 = &cp->units_1c;
                        rows_804[r].cell[g][k].f10 = (*fp1)[rows_804[r].cell[g][k].id_8]->s54;
                        rows_804[r].cell[g][k].f270 = TT453_CIV(civ)->units_1c[rows_804[r].cell[g][k].id_8]->s0c;
                        rows_804[r].cell[g][k].f274 = TT453_CIV(civ)->units_1c[rows_804[r].cell[g][k].id_8]->s0e;
                        rows_804[r].cell[g][k].f278 = TT453_CIV(civ)->units_1c[rows_804[r].cell[g][k].id_8]->ia4;
                        rows_804[r].cell[g][k].f27c = TT453_CIV(civ)->units_1c[rows_804[r].cell[g][k].id_8]->ia8;
                        if (rows_804[r].cell[g][k].f270 > 0)
                            g_game_6645c4->GetString_41C920(rows_804[r].cell[g][k].f270, rows_804[r].cell[g][k].name_14, 0x78);
                        if (rows_804[r].cell[g][k].name_14[0] == 0)
                            strcpy(rows_804[r].cell[g][k].name_14,
                                   TT453_CIV(civ)->units_1c[rows_804[r].cell[g][k].id_8]->name_8);
                        if (rows_804[r].cell[g][k].f270 > 0)
                            g_game_6645c4->GetString_41C920(rows_804[r].cell[g][k].f270 + 9000, rows_804[r].cell[g][k].name_8c, 0x78);
                        if (rows_804[r].cell[g][k].name_8c[0] == 0)
                            strcpy(rows_804[r].cell[g][k].name_8c,
                                   TT453_CIV(civ)->units_1c[rows_804[r].cell[g][k].id_8]->name_8);
                    }
                } else if (rows_804[r].cell[g][k].kind_204 == 4) {
                    tbl = (C_cluster_58F260*)((TRIBE_World*)g_game_6645c4->world_41C)->obj_1f4;
                    recs = tbl->recs_0;
                    buf[0] = 0;
                    if (rows_804[r].cell[g][k].id_8 >= 0 && rows_804[r].cell[g][k].id_8 < tbl->count_4) {
                        rows_804[r].cell[g][k].f270 = tbl->M_58FF79((short)rows_804[r].cell[g][k].id_8);
                        rows_804[r].cell[g][k].f274 = tbl->M_58FF79((short)rows_804[r].cell[g][k].id_8);
                        rows_804[r].cell[g][k].f278 = tbl->M_58FE5A((short)rows_804[r].cell[g][k].id_8);
                        rows_804[r].cell[g][k].f27c = tbl->M_58FE93((short)rows_804[r].cell[g][k].id_8);
                        rows_804[r].cell[g][k].f10 = recs[rows_804[r].cell[g][k].id_8].w2c;
                        buf[0] = 0;
                        if (rows_804[r].cell[g][k].f270 > 0)
                            g_game_6645c4->GetString_41C920(rows_804[r].cell[g][k].f270, buf, 0x200);
                        if (buf[0] == 0)
                            s = tbl->GetName_58FF3F((short)rows_804[r].cell[g][k].id_8);
                        if (buf[0])
                            strcpy(rows_804[r].cell[g][k].name_14, buf);
                        else if (s)
                            strcpy(rows_804[r].cell[g][k].name_14, s);
                        buf[0] = 0;
                        if (rows_804[r].cell[g][k].f270 > 0)
                            g_game_6645c4->GetString_41C920(rows_804[r].cell[g][k].f270 + 10000, buf, 0x200);
                        if (buf[0] == 0)
                            s = tbl->GetName_58FF3F((short)rows_804[r].cell[g][k].id_8);
                        if (buf[0])
                            strcpy(rows_804[r].cell[g][k].name_8c, buf);
                        else if (s)
                            strcpy(rows_804[r].cell[g][k].name_8c, s);
                    }
                }
                i++;
            }
        }
    }
    for (r = 0; r < rowCount_800; r++) {
        for (g = 0; g < 5; g++) {
            for (k = 0; k < 5; k++) {
                if (rows_804[r].cell[g][k].id_8 < 0)
                    continue;
                if (rows_804[r].cell[g][k].kind_204 == 4) {
                    if (tech_80c->Deps_595780(&out, tech_80c->Find_595470(rows_804[r].cell[g][k].id_8)) == 1) {
                        rows_804[r].cell[g][k].b20c = out.count_0;
                        for (j = 0; j < out.count_0; j++) {
                            rows_804[r].cell[g][k].ids_210[j] = out.id_4[j];
                            rows_804[r].cell[g][k].res_238[j] = 0;
                            switch (out.kind_2c[j]) {
                            default:
                                rows_804[r].cell[g][k].res_238[j] = FindItem_459C90(-1, 0);
                                rows_804[r].cell[g][k].kinds_224[j] = 0;
                                break;
                            case 3:
                                rows_804[r].cell[g][k].res_238[j] = FindItem_459C90(out.id_4[j], 4);
                                rows_804[r].cell[g][k].kinds_224[j] = 4;
                                break;
                            case 2:
                                rows_804[r].cell[g][k].res_238[j] = FindItem_459C90(out.id_4[j], 3);
                                rows_804[r].cell[g][k].kinds_224[j] = 3;
                                break;
                            case 1:
                                rows_804[r].cell[g][k].res_238[j] = FindItem_459C90(out.id_4[j], 1);
                                rows_804[r].cell[g][k].kinds_224[j] = 1;
                                break;
                            }
                        }
                    }
                } else if (rows_804[r].cell[g][k].kind_204 == 3) {
                    r420 = tech_80c->Find_595420(rows_804[r].cell[g][k].id_8);
                    if (tech_80c->Deps_595600(&out, r420) == 1) {
                        rows_804[r].cell[g][k].b20c = out.count_0;
                        for (j = 0; j < out.count_0; j++) {
                            rows_804[r].cell[g][k].ids_210[j] = out.id_4[j];
                            rows_804[r].cell[g][k].res_238[j] = 0;
                            switch (out.kind_2c[j]) {
                            default:
                                rows_804[r].cell[g][k].res_238[j] = FindItem_459C90(-1, 0);
                                rows_804[r].cell[g][k].kinds_224[j] = 0;
                                break;
                            case 3:
                                rows_804[r].cell[g][k].res_238[j] = FindItem_459C90(out.id_4[j], 4);
                                rows_804[r].cell[g][k].kinds_224[j] = 4;
                                break;
                            case 2:
                                rows_804[r].cell[g][k].res_238[j] = FindItem_459C90(out.id_4[j], 3);
                                rows_804[r].cell[g][k].kinds_224[j] = 3;
                                break;
                            case 1:
                                rows_804[r].cell[g][k].res_238[j] = FindItem_459C90(out.id_4[j], 1);
                                rows_804[r].cell[g][k].kinds_224[j] = 1;
                                break;
                            }
                        }
                    } else if (r420->field_0 == 0x218 || r420->field_0 == 0x210 || r420->field_0 == 0x214) {
                        rows_804[r].cell[g][k].ids_210[0] = 0x15;
                        rows_804[r].cell[g][k].kinds_224[0] = 3;
                        rows_804[r].cell[g][k].res_238[0] = FindItem_459C90(0x15, 3);
                        rows_804[r].cell[g][k].b20c = 1;
                    }
                }
            }
        }
    }
    for (r = 0; r < colCount_7f8; r++) {
        if (cols_7fc[r].f18 < 0 || cols_7fc[r].f214 != 1)
            continue;
        S5953D0Rec* rec = tech_80c->Find_5953D0(cols_7fc[r].f18);
        if (tech_80c->Deps_5958F0(&out, rec) != 1)
            continue;
        cols_7fc[r].b21c = out.count_0;
        for (j = 0; j < out.count_0; j++) {
            cols_7fc[r].ids_220[j] = out.id_4[j];
            cols_7fc[r].res_248[j] = 0;
            switch (out.kind_2c[j]) {
            default:
                cols_7fc[r].res_248[j] = FindItem_459C90(-1, 0);
                cols_7fc[r].kinds_234[j] = 0;
                break;
            case 3:
                cols_7fc[r].res_248[j] = FindItem_459C90(out.id_4[j], 4);
                cols_7fc[r].kinds_234[j] = 4;
                break;
            case 2:
                cols_7fc[r].res_248[j] = FindItem_459C90(out.id_4[j], 3);
                cols_7fc[r].kinds_234[j] = 3;
                break;
            }
        }
    }
    return 1;
}
#undef TT4522P
#undef TT453_CIV

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x455590 — mark rows whose 25 cells are all done (+0x18), then flag the
// columns of each id run (+0x2BC) that follow a fully-done row.
MATCH_FUNC(0x455590) // 20 diff lines: `flag == 0` arm first reproduces the original's block polarity; only the two register roles remain swapped (orig cols-7fc ptr esi / column id edx; ours edx / esi). permute.py no gain. W8: ralog: cols temp and start tie at prio 254, the temp's tie (90 > 73) colours it first; def-order swaps (id first, arm order, cols[start] in the flag arm) no gain.
void TribeTechHelpScreen::MarkDoneRows_455590()
{
    int r, g, k;
    for (r = 0; r < rowCount_800; r++) {
        int all = 1;
        for (g = 0; g < 5; g++)
            for (k = 0; k < 5; k++)
                if (rows_804[r].cell[g][k].f24c == 0 && rows_804[r].cell[g][k].id_8 >= 0)
                    all = 0;
        if (all == 1)
            rows_804[r].f18 = all;
    }
    int start = 0;
    int flag = 1;
    int id = cols_7fc[0].id_4;
    for (int c = 0; c < colCount_7f8; c++) {
        if (id != cols_7fc[c].id_4) {
            if (flag == 0) {
                start = c;
                id = cols_7fc[c].id_4;
            } else {
                // own variable for the hot redefinition (docs/matching.md "split a hot
                // redefinition"): s outranks the cols temp in the colour pass
                int s = start;
                while (id == cols_7fc[s].id_4) {
                    cols_7fc[s].f2bc = 1;
                    s = c;
                }
                start = s;
                id = cols_7fc[s].id_4;
            }
            flag = 1;
        }
        if (rows_804[c].f18 == 0)
            flag = 0;
    }
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
MATCH_FUNC(0x4556E0)
void TribeTechHelpScreen::SplitLabels_4556E0()
{
    int i;
    for (i = 0; i < colCount_7f8; i++) {
        if (cols_7fc[i].f214 == 1) {
            char* p = strchr(cols_7fc[i].name_9c, '\n');
            if (p == 0) {
                strcpy(cols_7fc[i].line1_114, cols_7fc[i].name_9c);
            } else {
                strncat(cols_7fc[i].line1_114, cols_7fc[i].name_9c, p - cols_7fc[i].name_9c);
                strcpy(cols_7fc[i].line2_18c, p + 1);
            }
        }
    }
    for (i = 0; i < rowCount_800; i++) {
        for (int g = 0; g < 5; g++) {
            for (int k = 0; k < 5; k++) {
                if (rows_804[i].cell[g][k].kind_204 != 0) {
                    char* p = strchr(rows_804[i].cell[g][k].name_8c, '\n');
                    if (p == 0) {
                        strcpy(rows_804[i].cell[g][k].line1_104, rows_804[i].cell[g][k].name_8c);
                    } else {
                        strncat(Rows4556E0(this)[i].cell[g][k].line1_104, rows_804[i].cell[g][k].name_8c, p - rows_804[i].cell[g][k].name_8c);
                        strcpy(rows_804[i].cell[g][k].line2_17c, p + 1);
                    }
                }
            }
        }
    }
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
MATCH_FUNC(0x455930)
void TribeTechHelpScreen::M_455930()
{
    int i;
    int r;
    int k;
    M_456840();
    int last = cols_7fc[0].id_4;
    ff04 = 0x14;
    int i_s1 = i;
    for (i_s1 = 0; i_s1 < colCount_7f8; i_s1++) {
        if (last != cols_7fc[i_s1].id_4) {
            ff04 += 0x14;
            last = cols_7fc[i_s1].id_4;
        }
        cols_7fc[i_s1].f290 = (fe4c + 3) * i_s1 + ff04 + ff08;
    }
    i = i_s1;
    int lastB = rows_804[0].fc;
    ff04 = 0x14;
    for (i = 0; i < rowCount_800; i++) {
        if (lastB != rows_804[i].fc) {
            ff04 += 0x14;
            lastB = rows_804[i].fc;
        }
        int x = rows_804[i].f4 * (fe4c + 3) + rows_804[i].f8 * fe54 + ff04 + ff08;
        for (r = 0; r < 5; r++)
            for (k = 0; k < 5; k++)
                rows_804[i].cell[r][k].f280 = x;
    }
    for (i = 0; i < colCount_7f8; i++) {
        if (cols_7fc[i].f2a0 == 1) {
            int c = ColumnOf_456B10((int*)tech_80c->Find_595380(cols_7fc[i].f8));
            cols_7fc[i].f294 = (int)(((c < 0 ? g_61c584 : (float)((cols_7fc[i].f204 - 1) * (fe48 + 8))) + g_61e690) * fdd8 + feec[c]);
        }
    }
    for (i = 0; i < rowCount_800; i++) {
        for (r = 0; r < 5; r++) {
            int off;
            int c = ColumnOf_456B10((int*)tech_80c->Find_595380(rows_804[i].f10));
            if (c == r)
                off = rows_804[i].f14 * (fe48 + 8);
            else
                off = 0;
            int k_s1 = k;
            for (k_s1 = 0; k_s1 < 5; k_s1++) {
                int kind = rows_804[i].cell[r][k_s1].kind_204;
                if (kind == 4 || kind == 3 || kind == 5) {
                    int c2 = ColumnOf_456B10((int*)tech_80c->Find_595380(rows_804[i].cell[r][k_s1].f1f8));
                    rows_804[i].cell[r][k_s1].f284 = (int)(((c2 < 0 ? g_61c584 : (float)((rows_804[i].cell[r][k_s1].f1f4 - 1) * (fe50 + 8)) + off) + g_61e690) * Scale455930(this) + feec[c2]);
                }
            }
            k = k_s1;
        }
    }
    for (i = 0; i < rowCount_800; i++) {
        r = 0;
        do {
            for (k = 0; k < 5; k++)
                if (rows_804[i].cell[r][k].kind_204 != 0) {
                    rows_804[i].f1c = r;
                    rows_804[i].f20 = k;
                    goto next;
                }
            r++;
        } while (r < 5);
    next:;
    }
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x455D00 — final column/row layout pass: centre every marked column whose
// 0x456360 box count is even by half a box; number the column groups (+0x2E4
// changes) into +0x2D8 / row +0x4050; per column store the top of its group's
// marked column (+0x2DC / row +0x4058; the bottom for unmarked columns) and the
// lowest box bottom (+0x2E0 / row +0x4054); then close the gap between the
// 0x256..0xEC and the 0x48..0x9B column pairs (shift the later columns and
// their row cells left, shrink the tree width +0xDD0).
// WIP: 1536 vs 1540 B, ~78 diff lines (mostly shifted jumps); logic and block
// layout right. Left: (1) frame slots of h and i swapped ([0x1C]/[0x18]: ours h
// reaches its 4th memory ref first, a slot-list tie); (2) the original copies k
// into ebp for the search's entry test (`mov ebp,ecx; cmp ebp,eax`); (3) found
// block: the original computes h + t (lea) before the t < 0 test and keeps two
// -1 copies (loop exit and t < 0), ours sinks h + t into the else arm and
// cross-jumps the -1 arms; (4) the original reloads ch into ebp inside the
// inner max loop, ours hoists it. Fixed so far: re-reading +0x2A0 in both
// tests (a cached `marked` let VC6 thread the f210 == 6 path past the second
// test), a separate `first` for loop 3 (puts the id spill store after the
// loop), declaration order h/group first (permute.py). Tried: direct top/bot
// forms, ternaries, b = h; b += t, a block-scoped search counter, k = i guard
// shapes, a named max-loop temp.
// W9: block map of the search: the zero-trip test and the id-mismatch exit
// jump into the t < 0 arm (-1 block after the found block), only the loop's
// fall-through exit has its own -1 block. A goto shape (none:/found:/set:)
// merges all -1 blocks (95; reordered stores 101). The entry test on an ebp
// copy of k hints at a separate guard variable.
// blk-near 2026-12-18: 2 tries + guided_search (no improvement), best blk 23 (baseline), no drop.
// Tried moving int i declaration before h/group (23), split int h declaration/assignment (23); guided_search 23 -> 23 (20 -> 20).
// 2026-12-20: `top = -1; bot = -1;` (top first) in the t < 0 arm keeps both -1 blocks like the original
// (ours had cross-jumped it into the found arm's top store) but blk stays 23: the zero-trip and id-mismatch
// exits still go to the !ok copy (orig: to the t < 0 copy; jumps.sh: the two 13-byte -1 blocks are under the
// cross-jump cost, so the original routes them there in the source). goto none/found shapes 28-34, while 102.
// 2026-12-21: the found block written inside the search loop (`t = ..; b = h + t; if (t < 0) break;
// bot = b; top = t; goto join;` then the -1 pair after the loop) reproduces the original's entry
// test (`mov ebp,ecx; cmp ebp,eax`, the rotated for's guard) but VC6 moves the found block after the
// max computation (24); goto none/found shapes 26. Not committed.
// 2026-12-21 wave 5 (23 -> 20): top before bot in both t arms (`top = t; bot = b;`, `top = -1; bot = -1;`;
// adjacent-statement swap sweep).
WIP_FUNC(0x455D00)
void TribeTechHelpScreen::AlignColumns_455D00()
{
    int h = fe48;
    int group = 1;
    int i;
    int k;
    int ch = fe50;
    for (i = 0; i < colCount_7f8; i++) {
        if (cols_7fc[i].f2a0 == 1 && cols_7fc[i].f18 >= 0 && BoxCount_456360(cols_7fc[i].f18) % 2 == 0)
            cols_7fc[i].f290 += (fe4c + 3) / 2;
    }
    int last = cols_7fc[0].f2e4;
    for (i = 0; i < colCount_7f8; i++) {
        if (last != cols_7fc[i].f2e4) {
            group++;
            last = cols_7fc[i].f2e4;
        }
        cols_7fc[i].f2d8 = group;
        rows_804[i].f4050 = group;
    }
    int top = -1;
    int bot = -1;
    int t;
    int b;
    int first = cols_7fc[0].id_4;
    for (k = 0; k < colCount_7f8; k++) {
        if (first != cols_7fc[k].id_4)
            break;
        if (cols_7fc[k].f2a0 == 1) {
            top = cols_7fc[k].f294;
            bot = h + top;
        }
    }
    int id = first;
    for (i = 0; i < colCount_7f8; i++) {
        int cur = cols_7fc[i].id_4;
        if (id != cur) {
            int ok = 0;
            for (k = i; k < colCount_7f8; k++) {
                if (cur != cols_7fc[k].id_4)
                    break;
                if (cols_7fc[k].f2a0 == 1) {
                    ok = 1;
                    break;
                }
            }
            if (!ok) {
                top = -1;
                bot = -1;
            } else {
                t = cols_7fc[k].f294;
                b = h + t;
                if (t < 0) {
                    top = -1;
                    bot = -1;
                } else {
                    top = t;
                    bot = b;
                }
            }
            id = cur;
        }
        int max;
        if (cols_7fc[i].f2a0 == 1 && cols_7fc[i].f210 == 6) {
            max = cols_7fc[i].f294 + h;
        } else {
            max = -1;
            for (int r = 0; r < 5; r++)
                for (int c = 0; c < 5; c++)
                    if (max < rows_804[i].cell[r][c].f284 + ch)
                        max = rows_804[i].cell[r][c].f284 + ch;
        }
        if (cols_7fc[i].f2a0 == 1) {
            cols_7fc[i].f2dc = top;
            cols_7fc[i].f2e0 = max;
            rows_804[i].f4058 = top;
        } else {
            cols_7fc[i].f2dc = bot;
            cols_7fc[i].f2e0 = max;
            rows_804[i].f4058 = bot;
        }
        rows_804[i].f4054 = max;
    }
    int p = -1;
    int q = -1;
    for (i = 0; i < colCount_7f8; i++) {
        if (cols_7fc[i].f1c == 0x256)
            p = i;
        if (cols_7fc[i].f1c == 0xec)
            q = i;
        if (p >= 0 && q >= 0)
            break;
    }
    if (p >= 0 && q >= 0) {
        int x0 = cols_7fc[p].f290;
        int d = cols_7fc[q].f290 - x0;
        if (d > 0) {
            for (k = p; k <= q; k++)
                cols_7fc[k].f290 = x0;
            for (k = q + 1; k < colCount_7f8; k++) {
                cols_7fc[k].f290 -= d;
                for (int r = 0; r < 5; r++)
                    for (int c = 0; c < 5; c++) {
                        int kind = rows_804[k].cell[r][c].kind_204;
                        if (kind == 4 || kind == 3 || kind == 5)
                            rows_804[k].cell[r][c].f280 -= d;
                    }
            }
            fdd0 += 0x14 - d;
        }
    }
    p = -1;
    q = -1;
    for (i = 0; i < colCount_7f8; i++) {
        if (cols_7fc[i].f1c == 0x48)
            p = i;
        if (cols_7fc[i].f1c == 0x9b)
            q = i;
        if (p >= 0 && q >= 0)
            break;
    }
    if (p >= 0 && q >= 0) {
        int x0 = cols_7fc[p].f290;
        int d = cols_7fc[q].f290 - x0;
        if (d > 0) {
            for (k = p; k <= q; k++)
                cols_7fc[k].f290 = x0;
            for (k = q + 1; k < colCount_7f8; k++) {
                cols_7fc[k].f290 -= d;
                for (int r = 0; r < 5; r++)
                    for (int c = 0; c < 5; c++) {
                        int kind = rows_804[k].cell[r][c].kind_204;
                        if (kind == 4 || kind == 3 || kind == 5)
                            rows_804[k].cell[r][c].f280 -= d;
                    }
            }
            fdd0 += 0x14 - d;
        }
    }
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456310 — sum 0x456360 over a prerequisite list.
MATCH_FUNC(0x456310)
int TribeTechHelpScreen::SumBoxes_456310(TTechReqList* list)
{
    int sum = 0;
    if (list == 0)
        return 0;
    for (int i = 0; i < list->count_c; i++) {
        int id = list->ids_10[i];
        sum += BoxCount_456360(id);
    }
    return sum;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456360 — boxes a tech needs: its column span (0x594E10) over the per-box
// width (0x5532F0), rounded up, at least 1; 0 when the record is missing.
// A tech-data local for the first lookup gives `this` the priority over the
// width (esi/edi roles).
MATCH_FUNC(0x456360)
int TribeTechHelpScreen::BoxCount_456360(int id)
{
    int per = C_cluster_456360::Get_5532F0();
    C_cluster_5942E0* t = tech_80c;
    S5953D0Rec* rec = t->Find_5953D0(id);
    if (rec == 0)
        return 0;
    int n = tech_80c->Column_594E10(rec);
    int d = n / per;
    int q = n % per > 0 ? d + 1 : d;
    if (q <= 0)
        q = 1;
    return q;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x4563C0 — insert a node-A after prev (or at the head).
MATCH_FUNC(0x4563C0)
void TribeTechHelpScreen::InsertNodeA_4563C0(TTechNodeA* prev, TTechNodeA* node)
{
    if (node == 0)
        return;
    if (prev == 0) {
        if (headA_81c == 0) {
            headA_81c = node;
            tailA_820 = node;
            return;
        }
        node->next = headA_81c;
        headA_81c = node;
        return;
    }
    node->next = prev->next;
    prev->next = node;
    if (node->next == 0)
        tailA_820 = node;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456410 — insert a node-B after prev (or at the head).
MATCH_FUNC(0x456410)
void TribeTechHelpScreen::InsertNodeB_456410(TTechNodeB* prev, TTechNodeB* node)
{
    if (node == 0)
        return;
    if (prev == 0) {
        if (headB_824 == 0) {
            headB_824 = node;
            tailB_828 = node;
            return;
        }
        node->next = headB_824;
        headB_824 = node;
        return;
    }
    node->next = prev->next;
    prev->next = node;
    if (node->next == 0)
        tailB_828 = node;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456470 — build the 0x456360(rec) node-A boxes for one record after prev;
// the middle one gets kind 1, the rest kind 2. Returns the last node.
// W11: a guarded do/while and `half == ++i`: no change (58). Recommend park.
// 2026-12-21 wave 6 (40): prioscan: i forced above n (or n down to 23) gives 4, the pair i=35/a2=130 too;
// guided_search --prio found no spelling; for 1..n, while, `++i == half`, `i++ < n`: 40..43.
WIP_FUNC(0x456470) // ~69 diff lines: orig pushes ebp/edi before the 0x456360 call and keeps the count in edi first; if/else duplicated so the calls cross-jump like the original (a plain if/else merges into one call)
// W9 (59 -> 58): a `last = prev` local loads ebp before the loop guard and gives i prev's
// dead home [esp+0x24] as in the orig. Left: orig colours i's entry piece first (ecx, kept
// into the loop head from the bottom `cmp ecx(i),eax(n)`), so n goes to edi; ours: n piece
// prio 35 > i piece 23, n -> ecx, i reloaded at the head. n > i, ++i == half, i at top: no gain.
TTechNodeA* TribeTechHelpScreen::BuildBoxes_456470(int a1, int* a2, TTechNodeA* prev, S5953D0Rec* rec, int a5)
{
    TTechNodeA* node = 0;
    if (rec == 0)
        return 0;
    int n = BoxCount_456360(rec->field_0);
    int half = n - n / 2;
    if (half <= 0)
        half = 1;
    TTechNodeA* last = prev;
    for (int i = 0; i < n;) {
        i++;
        if (i == half) {
            node = NewNodeA_456540(a1, *a2, rec, 1, a5);
            (*a2)++;
            InsertNodeA_4563C0(last, node);
            last = node;
        } else {
            node = NewNodeA_456540(a1, *a2, rec, 2, a5);
            (*a2)++;
            InsertNodeA_4563C0(last, node);
            last = node;
        }
    }
    return node;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456540 — allocate and fill a node-A for record rec.
MATCH_FUNC(0x456540)
TTechNodeA* TribeTechHelpScreen::NewNodeA_456540(int a1, int a2, S5953D0Rec* rec, int kind, int a5)
{
    TTechNodeA* n = (TTechNodeA*)sub_5F8FF0(1, 0x60);
    n->f0 = a2;
    n->f4 = rec->field_0;
    n->f18 = rec->f8;
    n->f1c = rec->fc;
    if (rec->count_10 <= 0)
        n->f20 = 0;
    else
        n->f20 = 1;
    int i;
    for (i = 0; i < 5; i++)
        n->prereq[i] = -1;
    for (i = 0; i < 5; i++) {
        if (i >= rec->count_10)
            break;
        n->prereq[i] = rec->list_14[i];
    }
    int idx = tech_80c->M_595580(rec);
    if (idx >= 0) {
        n->f38 = 1;
        n->f40 = idx;
        S5953D0Rec* r = tech_80c->Find_5953D0(idx);
        if (r != 0)
            n->f3c = tech_80c->M_595500(r);
        else
            n->f3c = -1;
    } else {
        n->f38 = 0;
        n->f40 = -1;
        n->f3c = -1;
    }
    n->childCount = 0;
    n->f44 = a1;
    n->f10 = rec->b7c;
    n->f14 = kind;
    n->f8 = tech_80c->M_595500(rec);
    for (i = 0; i < 5; i++)
        n->child[i] = 0;
    n->next = 0;
    return n;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456650 — allocate and fill a node-B under parent.
MATCH_FUNC(0x456650)
TTechNodeB* TribeTechHelpScreen::NewNodeB_456650(int a1, S5953D0Rec* rec, TTechNodeA* parent, int a4)
{
    TTechNodeB* n = (TTechNodeB*)sub_5F8FF0(1, 0x538);
    n->f0 = a1;
    n->f4 = parent->f0;
    n->fc = rec->field_0;
    n->f52c = a4;
    n->parent = parent;
    n->f10 = tech_80c->M_595500(rec);
    n->f14 = rec->b7c;
    n->f8 = -1;
    AddChild_456820(parent, n);
    parent->childCount++;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            n->t7c[i][j] = 1;
            n->te0[i][j] = 0;
            n->t144[i][j] = -1;
            n->t1a8[i][j] = -1;
            n->t18[i][j] = -1;
            n->t20c[i][j] = 0;
            n->t270[i][j] = 0;
            n->t2d4[i][j] = -1;
            n->t338[i][j] = -1;
            n->t39c[i][j] = -1;
            n->t400[i][j] = 0;
            n->t464[i][j] = -1;
            n->t4c8[i][j] = -1;
        }
    }
    n->next = 0;
    return n;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456730 — is v in the +0x908 table?
MATCH_FUNC(0x456730)
int TribeTechHelpScreen::InTable908_456730(int v)
{
    int r = 0;
    for (int i = 0; i < 150; i++)
        if (arr_908[i] == v) {
            r = 1;
            break;
        }
    return r;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456760 — is v in the +0xB60 table?
MATCH_FUNC(0x456760)
int TribeTechHelpScreen::InTableB60_456760(int v)
{
    int r = 0;
    for (int i = 0; i < 150; i++)
        if (arr_b60[i] == v) {
            r = 1;
            break;
        }
    return r;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456790 / 0x4567C0 — put v in the first free (<= 0) slot of the +0xB60 /
// +0x908 table.
MATCH_FUNC(0x456790)
void TribeTechHelpScreen::AddTableB60_456790(int v)
{
    for (int i = 0; i < 0x96; i++)
        if (arr_b60[i] <= 0) {
            arr_b60[i] = v;
            return;
        }
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
MATCH_FUNC(0x4567C0)
void TribeTechHelpScreen::AddTable908_4567C0(int v)
{
    for (int i = 0; i < 0x96; i++)
        if (arr_908[i] <= 0) {
            arr_908[i] = v;
            return;
        }
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x4567F0 — put v in the first free (<= 0) slot of the +0x840 table;
// returns that index (50 when full).
MATCH_FUNC(0x4567F0)
int TribeTechHelpScreen::Add_4567F0(int v)
{
    int i;
    for (i = 0; i < 50; i++) {
        if (this->vals_840[i] <= 0) {
            this->vals_840[i] = v;
            break;
        }
    }
    return i;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456820 — store child in node->child[node->childCount] (bounds 0..4).
MATCH_FUNC(0x456820)
void TribeTechHelpScreen::AddChild_456820(TTechNodeA* node, TTechNodeB* child)
{
    if (node != 0 && node->childCount >= 0 && node->childCount < 5)
        node->child[node->childCount] = child;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456840 — per tech-row box height -> cumulative y offsets in feec.
// logic-check 2026-12-17: +0xef0 immediate flag was a real logic bug; feec is
// at +0xEEC, so the original loop stores feec[idx+1] (ours stored feec[idx]);
// fixed.
// WIP: 26 instructions differ (was 28; logic fix made 29, then moving y/o before
// the count guard removed the repeated count test: 26; ours 288 vs original 305).
// Left: x87 fused step and rematerialised scale field read (no scale store), sum
// computed before the branch, zero register edx vs ecx. Tried: step from scale,
// sum operand order, --, step-first order, const scale, double intermediate,
// volatile field read, address-taking, direct `scale + scale*g`, static inline
// getters, SVals struct, /Od and #pragma optimize("g", off) (all 320+ or unchanged).
// 2026-12-21 wave 5 (21 -> 5): no early `count <= 0` return (the loop guard jumps to the original's
// own feec[0] epilogue), `idx * 0x90` record index instead of an `o += 0x90` counter (C2 builds the IV
// after the guard), `step + scale + y` in the loop (C2 hoists step + scale), `scale = (fdd8)` gives the
// original's fld/fstp copy. Left: the guard loads the count byte into dl (orig `cmp byte [eax],0`) and
// one rr pick in the row loop. Idx types/orders, endless-for/while exits, early-exit layouts: 5..60.
// 2026-12-21 wave 6 (5 -> 2): the row argument as a local (`TTechRow* r = &rows_804[i];`, argloc) fixes
// the row-loop pick. Left: Riscify splits the guard's `cmp byte [eax],0` into dl (busy eax/ecx/esi, edx
// free); the original keeps the memory compare. for-init/while/do-while/top-exit, unsigned idx, an
// `if (count)` wrapper (29), early returns (4..19): no change.
WIP_FUNC(0x456840)
void TribeTechHelpScreen::M_456840()
{
    float scale = (fdd8);
    int idx = 0;
    float step = fdd8;
    step *= g_61e690;
    double y = g_61c584;
    for (; idx < tech_80c->count_0; idx++) {
        float base = step + scale + y;
        int* rec = (int*)&tech_80c->arr_4[idx];
        float max = 0;
        for (int i = 0; i < rowCount_800; i++) {
            TTechRow* r = &rows_804[i];
            float h = (unsigned short)RowHeight_456980(rec, r);
            if (h > max)
                max = h;
        }
        y = max * fdd8 + base;
        feec[idx + 1] = (int)y;
    }
    feec[0] = 0;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456980 — height of a row box: base part when the row matches *a1, plus
// one line per cell of the matching column whose kind is 3, 4 or 5.
MATCH_FUNC(0x456980)
short TribeTechHelpScreen::RowHeight_456980(int* a1, TTechRow* row)
{
    int h = 0;
    int cnt = 0;
    if (row->f10 == *a1)
        h = (fe48 + 8) * row->f14;
    int col = ColumnOf_456B10(a1);
    if (col < 0)
        return h;
    for (int i = 0; i < 5; i++) {
        int k = row->cell[col][i].kind_204;
        if (k == 4 || k == 3 || k == 5)
            cnt++;
    }
    return (fe50 + 8) * cnt + h;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456A10 — scroll x by d, clamped to [content-extent, 0]; returns |moved|.
MATCH_FUNC(0x456A10)
int TribeTechHelpScreen::ScrollX_456A10(int d)
{
    int old = fee4;
    fee4 += d;
    if (fdd0 - fdb8 < -fee4)
        fee4 = fdb8 - fdd0;
    if (fee4 > 0)
        fee4 = 0;
    return abs(old - fee4);
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456A70 — set the x scroll, clamped to [content-extent, 0].
MATCH_FUNC(0x456A70)
int TribeTechHelpScreen::SetScrollX_456A70(int v)
{
    fee4 = v;
    if (fdd0 - fdb8 < -v)
        fee4 = fdb8 - fdd0;
    if (fee4 > 0)
        fee4 = 0;
    return fee4;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456AC0 — set the y scroll, clamped to [content-extent, 0].
MATCH_FUNC(0x456AC0)
int TribeTechHelpScreen::SetScrollY_456AC0(int v)
{
    fee8 = v;
    if (fdd4 - fdbc < -v)
        fee8 = fdbc - fdd4;
    if (fee8 > 0)
        fee8 = 0;
    return fee8;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456B10 — column (0..4) of the tech-data 0x90-row whose id is *id, or -1.
MATCH_FUNC(0x456B10)
int TribeTechHelpScreen::ColumnOf_456B10(int* id)
{
    int r = -1;
    if (!id)
        return -1;
    int i;
    for (i = 0; i < 5; i++) {
        if (tech_80c->arr_4[i].field_0 == *id) {
            r = i;
            break;
        }
    }
    if (r >= 5)
        r = -1;
    return r;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456B60 — place tech a10 in cell (col of a9, row a4) of node a7 (or of the
// first free node from a5 up to a6), then recurse over its children.
MATCH_FUNC(0x456B60)
int TribeTechHelpScreen::PlaceTech_456B60(int a1, int a2, int a3, int a4, TTechNodeB* a5, TTechNodeB* a6,
                                    TTechNodeB* a7, int* a8, int* a9, S595420* a10)
{
    int result = 0;
    if (a5 == 0 || a8 == 0 || a9 == 0 || a10 == 0)
        return 0;
    if (a4 < 0 || a4 >= 5)
        return 0;
    int col = ColumnOf_456B10(a9);
    if (col < 0)
        return 0;
    if (a5->fc != *a8)
        return 0;
    if (InTable908_456730(a10->field_0) == 1)
        return 0;
    TTechNodeB* nb = a7;
    if (nb != 0) {
        if (nb->t18[col][a4] <= 0) {
            if (nb->f52c == 0)
                nb->f52c = 3;
            else if (nb->f52c != 3)
                nb->f52c = 5;
            nb->t18[col][a4] = a10->field_0;
            nb->t7c[col][a4] = a10->f8;
            nb->t20c[col][a4] = a10->fc;
            nb->te0[col][a4] = 3;
            nb->t1a8[col][a4] = a10->f14;
            nb->t270[col][a4] = 1;
            nb->t2d4[col][a4] = a3;
            nb->t338[col][a4] = a1;
            nb->t39c[col][a4] = a2;
            AddTable908_4567C0(a10->field_0);
            result = 1;
            if (a10->field_0 == 0x53)
                nb->t20c[col][a4] = 2;
            for (int k = a1 + 1; k < col; k++)
                for (int m = 0; m < 5; m++)
                    nb->te0[k][m] = 6;
        }
    } else {
        for (nb = a5; nb != 0; nb = nb->next) {
            if (nb->t18[col][a4] <= 0 && nb->te0[col][a4] == 0)
                goto found;
            if (nb == a6)
                break;
        }
        goto tail;
found:
        if (nb->f52c == 0)
            nb->f52c = 3;
        else if (nb->f52c != 3)
            nb->f52c = 5;
        nb->t18[col][a4] = a10->field_0;
        nb->t7c[col][a4] = a10->f8;
        nb->t20c[col][a4] = a10->fc;
        nb->te0[col][a4] = 3;
        nb->t1a8[col][a4] = a10->f14;
        nb->t270[col][a4] = 0;
        nb->t2d4[col][a4] = -1;
        nb->t338[col][a4] = -1;
        nb->t39c[col][a4] = -1;
        AddTable908_4567C0(a10->field_0);
        result = 1;
        if (a10->field_0 == 0x53)
            nb->t20c[col][a4] = 2;
    }
tail:
    if (a10->count_18 < 1)
        return result;
    if (nb == 0)
        return result;
    int first = 0;
    for (int i = 0; i < a10->count_18; i++) {
        int id = a10->list_1c[i];
        S595420* ch = tech_80c->Find_595420(id);
        if (ch == 0)
            continue;
        S5953D0Rec* r = tech_80c->Find_5953D0(tech_80c->Count_595540(ch));
        if (r == 0)
            continue;
        if (r->field_0 != *a8)
            continue;
        if (first == 0) {
            nb->t270[col][a4] = 1;
            int v = tech_80c->M_5954C0(ch);
            if (*a9 == v) {
                result = PlaceTech_456B60(ColumnOf_456B10(a9), a4, a10->field_0, a4 + 1, a5, a6, nb, a8, a9, ch);
            } else {
                S595380Rec* r2 = tech_80c->Find_595380(v);
                if (r2 != 0)
                    result = PlaceTech_456B60(ColumnOf_456B10(a9), 0, a10->field_0, 0, a5, a6, nb, a8, (int*)r2, ch);
            }
            first = 1;
        } else {
            if (a5 == a6 || a6 == 0)
                continue;
            int v = tech_80c->M_5954C0(ch);
            if (*a9 == v) {
                result = PlaceTech_456B60(ColumnOf_456B10(a9), a4, a10->field_0, a4 + 1, a5->next, a6, 0, a8, a9, ch);
            } else {
                S595380Rec* r2 = tech_80c->Find_595380(v);
                if (r2 != 0)
                    result = PlaceTech_456B60(ColumnOf_456B10(a9), 0, a10->field_0, 0, a5->next, a6, 0, a8, (int*)r2, ch);
            }
        }
    }
    return result;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x456FD0 — the unit twin of 0x456B60: place unit a10 in cell (col of a9,
// row a4) of node a7 (or of the first free node from a5 up to a6), then
// recurse over its child units (a child with id 0x65..0x68 only under a
// parent in that set). No 0x53 special case, unlike the tech version.
MATCH_FUNC(0x456FD0)
int TribeTechHelpScreen::PlaceUnit_456FD0(int a1, int a2, int a3, int a4, TTechNodeB* a5, TTechNodeB* a6,
                                    TTechNodeB* a7, int* a8, int* a9, S595470Rec* a10)
{
    int result = 0;
    if (a5 == 0 || a8 == 0 || a9 == 0 || a10 == 0)
        return 0;
    if (a4 < 0 || a4 >= 5)
        return 0;
    int col = ColumnOf_456B10(a9);
    if (col < 0)
        return 0;
    if (a5->fc != *a8)
        return 0;
    if (InTableB60_456760(a10->field_0) == 1)
        return 0;
    TTechNodeB* nb;
    if (a7 != 0) {
        nb = a7;
        if (nb->t18[col][a4] <= 0) {
            if (nb->f52c == 0)
                nb->f52c = 4;
            else if (nb->f52c != 4)
                nb->f52c = 5;
            nb->t18[col][a4] = a10->field_0;
            nb->t7c[col][a4] = a10->f4;
            nb->t20c[col][a4] = a10->f8;
            nb->te0[col][a4] = 4;
            nb->t1a8[col][a4] = -1;
            nb->t270[col][a4] = 1;
            nb->t2d4[col][a4] = a3;
            nb->t338[col][a4] = a1;
            nb->t39c[col][a4] = a2;
            AddTableB60_456790(a10->field_0);
            result = 1;
            for (int k = a1 + 1; k < col; k++)
                for (int m = 0; m < 5; m++)
                    nb->te0[k][m] = 6;
        }
    } else {
        for (nb = a5; nb != 0; nb = nb->next) {
            if (nb->t18[col][a4] <= 0 && nb->te0[col][a4] == 0)
                goto found;
            if (nb == a6)
                break;
        }
        goto tail;
found:
        if (nb->f52c == 0)
            nb->f52c = 4;
        else if (nb->f52c != 4)
            nb->f52c = 5;
        nb->t18[col][a4] = a10->field_0;
        nb->t7c[col][a4] = a10->f4;
        nb->t20c[col][a4] = a10->f8;
        nb->te0[col][a4] = 4;
        nb->t1a8[col][a4] = -1;
        nb->t270[col][a4] = 0;
        nb->t2d4[col][a4] = -1;
        nb->t338[col][a4] = -1;
        nb->t39c[col][a4] = -1;
        AddTableB60_456790(a10->field_0);
        result = 1;
    }
tail:
    if (a10->count_20 < 1)
        return result;
    if (nb == 0)
        return result;
    int first = 0;
    for (int i = 0; i < a10->count_20; i++) {
        int id = a10->list_24[i];
        S595470Rec* ch = tech_80c->Find_595470(id);
        if (ch == 0)
            continue;
        S5953D0Rec* r = tech_80c->Find_5953D0(tech_80c->Count_595560(ch));
        if (r == 0)
            continue;
        if ((a10->field_0 == 0x68 || a10->field_0 == 0x65 || a10->field_0 == 0x66 || a10->field_0 == 0x67) &&
            id != 0x68 && id != 0x65 && id != 0x66 && id != 0x67)
            continue;
        if (r->field_0 != *a8)
            continue;
        if (first == 0) {
            nb->t270[col][a4] = 1;
            int v = tech_80c->M_595500((S5953D0Rec*)ch);
            if (*a9 == v) {
                result = PlaceUnit_456FD0(ColumnOf_456B10(a9), a4, a10->field_0, a4 + 1, a5, a6, nb, a8, a9, ch);
            } else {
                S595380Rec* r2 = tech_80c->Find_595380(v);
                if (r2 != 0)
                    result = PlaceUnit_456FD0(ColumnOf_456B10(a9), 0, a10->field_0, 0, a5, a6, nb, a8, (int*)r2, ch);
            }
            first = 1;
        } else {
            if (a5 == a6 || a6 == 0)
                continue;
            int v = tech_80c->M_595500((S5953D0Rec*)ch);
            if (*a9 == v) {
                result = PlaceUnit_456FD0(ColumnOf_456B10(a9), a4, a10->field_0, a4 + 1, a5->next, a6, 0, a8, a9, ch);
            } else {
                S595380Rec* r2 = tech_80c->Find_595380(v);
                if (r2 != 0)
                    result = PlaceUnit_456FD0(ColumnOf_456B10(a9), 0, a10->field_0, 0, a5->next, a6, 0, a8, (int*)r2, ch);
            }
        }
    }
    return result;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x457460 — can the unit chain of rec be placed from cell (col of colRec,
// row) of node (prevRow/id: the caller's cell, unused): 1 when that cell is free, else recurse into the first child
// whose parent is *parent (same column: next row; other column: row 0).
// WIP: ~30 diff lines: the zero-trip loop exit picks a later return block and the
// recursive call loads row late (ours early); goto/break/return shapes all compile alike.
// blk-near 2026-12-18: 1 try + cached guided_search (no improvement), best blk 24 (baseline), no drop.
// Tried splitting q && q->field_0 == *parent into nested if q / if field_0 (24); guided_search 24 -> 24.
// 2026-12-20: found code inside the loop (break / return result), continue form, i == count test after a
// break, `if (count >= 1) {loop}`, do-while: 24..32, the zero-trip jbe still targets the final return.
// 2026-12-21 (24 -> 1): `int id = list[i]` named as in the matched sibling 0x456FD0 fixes every
// register and the row load order. Left: the zero-trip `jbe` targets the found path's return copy
// (the real exit block is laid out last in ours, right after the loop in the original); loop/ret/break
// /goto/continue shapes and early-check spellings (`== 0`, `!`, `>= 1 {loop}`, none) all 1 or worse.
// 2026-12-21 wave 5 (1 -> MATCH): the exit test at the top of an endless for (`if (i >= count)
// return result;`): the rotated loop's guard then targets the block after the loop.
MATCH_FUNC(0x457460)
int TribeTechHelpScreen::CanPlaceUnit_457460(int col, int prevRow, int id, int row, TTechNodeB* node,
                                   int* parent, int* colRec, S595470Rec* rec)
{
    int result = 0;
    if (!node || !parent || !colRec || !rec || row < 0 || row >= 5)
        return 0;
    int c = ColumnOf_456B10(colRec);
    if (c < 0)
        return 0;
    if (node->fc != *parent)
        return 0;
    if (!node->te0[c][row])
        result = 1;
    if (rec->count_20 < 1)
        return result;
    S595470Rec* ch;
    for (int i = 0; ; i++) {
        if (i >= rec->count_20)
            return result;
        int id = rec->list_24[i];
        ch = tech_80c->Find_595470(id);
        if (ch) {
            S5953D0Rec* q = tech_80c->Find_5953D0(tech_80c->Count_595560(ch));
            if (q && q->field_0 == *parent)
                goto found;
        }
    }
found:
    int v = tech_80c->M_595500((S5953D0Rec*)ch);
    if (*colRec == v) {
        result = CanPlaceUnit_457460(ColumnOf_456B10(colRec), row, rec->field_0, row + 1, node, parent, colRec, ch);
    } else {
        S595380Rec* r2 = tech_80c->Find_595380(v);
        if (r2)
            result = CanPlaceUnit_457460(ColumnOf_456B10(colRec), 0, rec->field_0, 0, node, parent, (int*)r2, ch);
    }
    return result;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x4575E0 — can the tech chain of rec be placed from cell (col of colRec,
// row) of node (prevRow/id: the caller's cell, unused): 1 when that cell is free, else recurse into the first child
// whose parent is *parent (same column: next row; other column: row 0).
// WIP: ~30 diff lines: the zero-trip loop exit picks a later return block and the
// recursive call loads row late (ours early); goto/break/return shapes all compile alike.
// W9: found block inlined in the loop, `*parent == q->field_0`: no gain (57/58).
// W11: found block inside the loop ending in its own `return result`: no change (57).
// Recommend park.
// 2026-12-21 (24 -> 1): `int id = list[i]` named as in the matched sibling 0x456FD0 fixes every
// register and the row load order. Left: the zero-trip `jbe` targets the found path's return copy
// (the real exit block is laid out last in ours, right after the loop in the original); loop/ret/break
// /goto/continue shapes and early-check spellings (`== 0`, `!`, `>= 1 {loop}`, none) all 1 or worse.
// 2026-12-21 wave 5 (1 -> MATCH): the exit test at the top of an endless for (`if (i >= count)
// return result;`): the rotated loop's guard then targets the block after the loop.
MATCH_FUNC(0x4575E0)
int TribeTechHelpScreen::CanPlaceTech_4575E0(int col, int prevRow, int id, int row, TTechNodeB* node,
                                   int* parent, int* colRec, S595420* rec)
{
    int result = 0;
    if (!node || !parent || !colRec || !rec || row < 0 || row >= 5)
        return 0;
    int c = ColumnOf_456B10(colRec);
    if (c < 0)
        return 0;
    if (node->fc != *parent)
        return 0;
    if (!node->te0[c][row])
        result = 1;
    if (rec->count_18 < 1)
        return result;
    S595420* ch;
    for (int i = 0; ; i++) {
        if (i >= rec->count_18)
            return result;
        int id = rec->list_1c[i];
        ch = tech_80c->Find_595420(id);
        if (ch) {
            S5953D0Rec* q = tech_80c->Find_5953D0(tech_80c->Count_595540(ch));
            if (q && q->field_0 == *parent)
                goto found;
        }
    }
found:
    int v = tech_80c->M_5954C0(ch);
    if (*colRec == v) {
        result = CanPlaceTech_4575E0(ColumnOf_456B10(colRec), row, rec->field_0, row + 1, node, parent, colRec, ch);
    } else {
        S595380Rec* r2 = tech_80c->Find_595380(v);
        if (r2)
            result = CanPlaceTech_4575E0(ColumnOf_456B10(colRec), 0, rec->field_0, 0, node, parent, (int*)r2, ch);
    }
    return result;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x457760)
void TribeTechHelpScreen::Draw_457760()
{
    int x = 0;
    int w = 0;
    int y = 0;
    int h = 0;
    TRect r;
    render_area_20->SetClipBounds_460740(x_0c, y_10, width_14 + x_0c - 1, height_18 + y_10 - 1);
    if (ff10 == 0)
        return;
    switch (fddc) {
    case 1: {
        r = *(TRect*)btn_1c6c->clip_rect_24;
        area_82c->Blt_460880(render_area_20, r.left, r.top, 0, 0);
        r = *(TRect*)btn_1c70->clip_rect_24;
        area_830->Blt_460880(render_area_20, r.left, r.top, 0, 0);
        r = *(TRect*)btn_1c74->clip_rect_24;
        area_834->Blt_460880(render_area_20, r.left, r.top, 0, 0);
        TRect s;
        if (fe08 == 2) {
            s.top = fdc4;
            s.bottom = fdbc + fdc4;
            s.left = fe04 + fdc0;
            s.right = fe04 + s.left;
            while (s.left < fdc0 + fdb8) {
                render_area_20->Blt_460880(render_area_20, s.left - fe04, s.top, &s.left, 0);
                s.left += fe04;
                s.right += fe04;
            }
            w = fe04;
            x = fdc0 + fdb8 - w;
            y = fdc4;
            h = fdbc;
        } else if (fe08 == 1) {
            s.top = fdc4;
            s.right = fdb8 - fe04 + fdc0;
            s.bottom = fdbc + fdc4;
            s.left = s.right - fe04;
            while (s.right > 0) {
                render_area_20->Blt_460880(render_area_20, s.right, s.top, &s.left, 0);
                s.left -= fe04;
                s.right -= fe04;
            }
            x = fdc0;
            y = fdc4;
            w = fe04;
            h = fdbc;
        }
        break;
    }
    default:
        x = fdc0;
        y = fdc4;
        w = fdb8;
        h = fdbc;
        break;
    }
    render_area_20->SetClipBounds_460740(x, y, x + w, y + h);
    DrawBackgroundArt_457EC0();
    if (player_814)
        sub_619860(player_814->civ_158->f_0C);
    else
        sub_619860(color_1cf0[0]);
    void* oldFont = 0;
    int pass;
    for (pass = 1; pass < 3; pass++) {
        if (pass == 1) {
            if (!render_area_20->Lock_45FD90("TribeTechHelpScreen::draw_node_pic", 1))
                continue;
        } else if (pass == 2) {
            if (!render_area_20->GetDC_45FE50("TribeTechHelpScreen::draw_node_text"))
                continue;
            int* font = (int*)g_game_6645c4->Font_41F6A0(font_1c48);
            SetBkMode(render_area_20->DC_38, 1);
            oldFont = SelectObject(render_area_20->DC_38, (void*)*font);
            SetTextColor(render_area_20->DC_38, 0xffffff);
        }
        int i;
        for (i = 0; i < colCount_7f8; i++) {
            TTechCol col = cols_7fc[i];
            if (col.f2a0 == 1 &&
                col.f290 + fee4 + fe4c >= x && col.f290 + fee4 <= x + w &&
                col.f294 + fee8 + fe48 >= y && col.f294 + fee8 <= y + h) {
                if (pass == 1)
                    DrawNodePic_459090(*(TTechCell*)&col.f10);
                else
                    DrawNodeText_459310(*(TTechCell*)&col.f10);
            }
        }
        for (i = 0; i < rowCount_800; i++) {
            TTechRow* rp = &rows_804[i];
            TTechRow row = *rp;
            for (int r = 0; r < 5; r++) {
                for (int k = 0; k < 5; k++) {
                    if (row.cell[r][k].kind_204 != 0 && row.cell[r][k].kind_204 != 6 &&
                        row.cell[r][k].f280 + fee4 + fe54 >= x && row.cell[r][k].f280 + fee4 <= x + w &&
                        row.cell[r][k].f284 + fee8 + fe50 >= y && row.cell[r][k].f284 + fee8 <= y + h) {
                        if (pass == 1)
                            DrawNodePic_459090(row.cell[r][k]);
                        else
                            DrawNodeText_459310(row.cell[r][k]);
                    }
                }
            }
        }
        if (pass == 1) {
            render_area_20->Unlock_45FE10("TribeTechHelpScreen::draw_node_pic");
        } else if (pass == 2) {
            SelectObject(render_area_20->DC_38, oldFont);
            render_area_20->ReleaseDC_45FEA0("TribeTechHelpScreen::draw_node_text");
        }
    }
    DrawLines_458120();
    DrawHighlight_458960();
    for (T4A2280Node* n = first_child_58; n; n = n->field_8) {
        int cx = n->field_0->GetX_47DA00();
        int cy = n->field_0->GetY_49F620();
        int ch = n->field_0->GetHeight_5C05A0();
        int cw = n->field_0->GetWidth_5C07A0();
        if (n->field_0->panel_type_f2 == 1 && cy + ch >= fdc4 && cy <= fdbc + fdc4 &&
            cx + cw >= fdc0 && cx <= fdb8 + fdc0)
            ((TTextPanel*)n->field_0)->ForceDraw_4BC170();
    }
    render_area_20->SetClipBounds_460740(fdc0, fdc4, fdb8 + fdc0, fdbc + fdc4);
    r = *(TRect*)btn_1c6c->clip_rect_24;
    render_area_20->Blt_460880(area_82c, 0, 0, &r.left, 0);
    r = *(TRect*)btn_1c70->clip_rect_24;
    render_area_20->Blt_460880(area_830, 0, 0, &r.left, 0);
    r = *(TRect*)btn_1c74->clip_rect_24;
    render_area_20->Blt_460880(area_834, 0, 0, &r.left, 0);
    civs_1cd4->Redraw_4B1710();
    btn_1c6c->DrawSelf_4AFAA0();
    btn_1c70->DrawSelf_4AFAA0();
    btn_1c74->DrawSelf_4AFAA0();
    fddc = 0;
    fe08 = 0;
    fe0c = 0;
}
#endif
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x457EC0 — TribeTechHelpScreen::draw_background_art: without
// "techback.slp" fill one colour band per age (colour_1cf0[24..27], else
// [23]; the last band runs to the view bottom), else tile techback frame
// +0xE68 across the tree width; then the "techages.slp" header frames (the
// player's age, 4 when none).
// Explicit `case 0` keeps the 0-based jump table. Matched 2026-12-17
// (Scripts/guided_search.py, blk 8 -> 0): `right = fdc0; right += fdb8;` gives the
// original's copy-then-add (+0xDC0, +0xDB8 loaded before feec[]); `fdc0 + fdb8`
// in one expression was canonicalised and scheduled after feec[i+1].
MATCH_FUNC(0x457EC0)
void TribeTechHelpScreen::DrawBackgroundArt_457EC0()
{
    if (!render_area_20->Lock_45FD90("TribeTechHelpScreen::draw_background_art", 1))
        return;
    int i;
    if (shp_1c5c == 0) {
        for (i = 0; i < tech_80c->count_0; i++) {
            int right = fdc0;
            right += fdb8;
            int bot = feec[i + 1] + fdc4 + fee8;
            int top = feec[i] + fdc4 + fee8;
            if (i == tech_80c->count_0 - 1)
                bot = fdbc + fdc4;
            unsigned char c;
            switch (i) {
            case 1:
                c = (unsigned char)color_1cf0[24];
                break;
            case 2:
                c = (unsigned char)color_1cf0[25];
                break;
            case 3:
                c = (unsigned char)color_1cf0[26];
                break;
            case 4:
                c = (unsigned char)color_1cf0[27];
                break;
            case 0:
                c = (unsigned char)color_1cf0[23];
                break;
            default:
                c = (unsigned char)color_1cf0[23];
                break;
            }
            render_area_20->FillRect_461490(fdc0, top, right, bot, c);
        }
    } else {
        int n = fdd0 / fe6c + 1;
        int x0 = fee4 + fdc0;
        int y = fee8 + fdc4;
        for (i = 0; i < n; i++)
            shp_1c5c->Draw_51EFF0(render_area_20, fe6c * i + x0, y, fe68, 0);
    }
    if (shp_1c60) {
        int age = f1c3c;
        if (age < 0)
            age = 4;
        shp_1c60->Draw_51EFF0(render_area_20, fdc0 + fee4, fdc4 + fee8, fe70, 0);
        shp_1c60->Draw_51EFF0(render_area_20, fe74 + fdc0 + fee4, fdc4 + fee8, fe70 + age + fe70 * 4 + 3, 0);
        shp_1c60->Draw_51EFF0(render_area_20, fdd0 - fe78 + fdc0 + fee4, fdc4 + fee8, fe70 + age + fe70 * 4 + 3, 0);
    }
    render_area_20->Unlock_45FE10("TribeTechHelpScreen::draw_background_art");
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x458120 — TribeTechHelpScreen::draw_lines: the tree's connector lines in
// colour color_1d64[11]: per row cell linked to another cell of its row, a
// vertical stub; per run of columns with the same id_4, a stub down from the
// anchor column a, a bar across the run's rows and a stub down to each row;
// per marked column, the links to its prerequisite columns.
// WIP: full size (2096 vs 2110 B, ~240 normalized diff lines): structure and
// block order match; the rest is register/slot choice. The original keeps the
// post-increment y in ebp and spills the range-loop down-counter ([esp+0x38]);
// ours enregisters the counter (edi) and spills y; stack slots are shifted by one
// ([esp+0x28..0x34] vs ours [0x24..0x30]) in the row loop.
// WIP: 226 instructions differ (was 234; permute: comm swap fee4 addition, swapped start/curId stores, reordered start/end/curId declarations). Left: register/scheduling differences.
// 2026-12-21 wave 6 (227 -> 162): FillRect arguments as locals before the call (argloc sweep, three rounds):
// the vertical drop's bottom `yb` in both j loops (189), the horizontal bar's `xs`/`xe` in the second
// start/end block (166) and `xs`/`xe`/`c` in the first (162); single arguments 167..355.
WIP_FUNC(0x458120)
void TribeTechHelpScreen::DrawLines_458120()
{
    int a = 0;
    int b = 0;
    if (!render_area_20->Lock_45FD90("TribeTechHelpScreen::draw_lines", 1))
        return;
    int i;
    for (i = 0; i < rowCount_800; i++) {
        for (int r = 0; r < 5; r++) {
            for (int k = 0; k < 5; k++) {
                if (rows_804[i].cell[r][k].f24c == 1 && rows_804[i].cell[r][k].f258 >= 0) {
                    TTechRow* row = &rows_804[i];
                    int x = row->cell[rows_804[i].cell[r][k].f254][rows_804[i].cell[r][k].f250].f280 + fe54 / 2 + fee4 + fdc0;
                    render_area_20->FillRect_461490(x,
                        rows_804[i].cell[rows_804[i].cell[r][k].f254][rows_804[i].cell[r][k].f250].f284 + fe50 + fdc4 + fee8 + 1,
                        x + 1, row->cell[r][k].f284 + fdc4 + fee8 - 1,
                        (unsigned char)color_1d64[11]);
                }
            }
        }
    }
    int end = 0;
    int curId = cols_7fc[0].id_4;
    int start = 0;
    int y;
    for (i = 0; i < colCount_7f8; i++) {
        end = i;
        if (cols_7fc[i].f2a0 == 1) {
            if (curId != cols_7fc[i].id_4) {
                a = b;
                b = i;
            } else {
                a = i;
                b = i;
            }
        }
        if (curId != cols_7fc[i].id_4) {
            if (cols_7fc[a].f210 == 5) {
                if (i > start)
                    end = i - 1;
                int x = cols_7fc[a].f290 + fe54 / 2 + fee4 + fdc0;
                y = cols_7fc[a].f294 + fe50 + fee8 + fdc4;
                render_area_20->FillRect_461490(x, y + 1, x + 1, y + 4, (unsigned char)color_1d64[11]);
                y += 4;
                int xs = rows_804[start].cell[rows_804[start].f1c][rows_804[start].f20].f280 + fdc0 + fee4 + fe54 / 2;
                int xe = fee4 + rows_804[end].cell[rows_804[end].f1c][rows_804[end].f20].f280 + fdc0 + fe54 / 2 + 1;
                unsigned char c = (unsigned char)color_1d64[11];
                render_area_20->FillRect_461490(xs, y, xe, y + 1, c);
                y++;
                for (int j = start; j <= end; j++) {
                    int x2 = rows_804[j].cell[rows_804[j].f1c][rows_804[j].f20].f280 + fee4 + fdc0 + 0x20;
                    int yb = rows_804[j].cell[rows_804[j].f1c][rows_804[j].f20].f284 + fee8 + fdc4 - 1;
                    render_area_20->FillRect_461490(x2, y, x2 + 1, yb, (unsigned char)color_1d64[11]);
                }
            }
            if (a != b)
                a = b;
            curId = cols_7fc[i].id_4;
            start = i;
            end = i;
        }
    }
    if (cols_7fc[a].f210 == 5) {
        int x = cols_7fc[a].f290 + fe54 / 2 + fee4 + fdc0;
        y = cols_7fc[a].f294 + fe50 + fee8 + fdc4;
        render_area_20->FillRect_461490(x, y + 1, x + 1, y + 4, (unsigned char)color_1d64[11]);
        y += 4;
        int xs = rows_804[start].cell[rows_804[start].f1c][rows_804[start].f20].f280 + fdc0 + fee4 + fe54 / 2;
        int xe = rows_804[end].cell[rows_804[end].f1c][rows_804[end].f20].f280 + fdc0 + fee4 + fe54 / 2 + 1;
        render_area_20->FillRect_461490(xs, y, xe, y + 1, (unsigned char)color_1d64[11]);
        y++;
        for (int j = start; j <= end; j++) {
            int x2 = rows_804[j].cell[rows_804[j].f1c][rows_804[j].f20].f280 + fee4 + fdc0 + 0x20;
            int yb = rows_804[j].cell[rows_804[j].f1c][rows_804[j].f20].f284 + fee8 + fdc4 - 1;
            render_area_20->FillRect_461490(x2, y, x2 + 1, yb, (unsigned char)color_1d64[11]);
        }
    }
    for (i = 0; i < colCount_7f8; i++) {
        if (cols_7fc[i].f214 == 1 && cols_7fc[i].f2a4 == 1) {
            int id = cols_7fc[i].id_4;
            if (id != 0x48 && id != 0x256 && id != 0x1e7 && id != 0xeb) {
                for (int k = 0; k < 5; k++) {
                    int p = cols_7fc[i].f2a8[k];
                    if (p < 0)
                        break;
                    int found = -1;
                    for (int j = 0; j < colCount_7f8; j++) {
                        if (cols_7fc[j].id_4 == p && cols_7fc[j].f2a0 == 1) {
                            found = j;
                            break;
                        }
                    }
                    if (found >= 0) {
                        int x = cols_7fc[i].f290 + fe54 / 2 + fee4 + fdc0;
                        y = cols_7fc[i].f294 + fe50 + fee8 + fdc4;
                        render_area_20->FillRect_461490(x, y + 1, x + 1, y + 4, (unsigned char)color_1d64[11]);
                        y += 4;
                        render_area_20->FillRect_461490(cols_7fc[i].f290 + fdc0 + fee4 + fe54 / 2, y,
                            cols_7fc[found].f290 + fdc0 + fee4 + fe54 / 2 + 1, y + 1,
                            (unsigned char)color_1d64[11]);
                        y++;
                        int x3 = cols_7fc[found].f290 + fe54 / 2 + fee4 + fdc0;
                        render_area_20->FillRect_461490(x3, y, x3 + 1,
                            cols_7fc[found].f294 + fee8 + fdc4 - 1, (unsigned char)color_1d64[11]);
                    }
                }
            }
        }
    }
    render_area_20->Unlock_45FE10("TribeTechHelpScreen::draw_lines");
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x458960 — TribeTechHelpScreen::draw_highlight: with the hover highlight
// on (+0xE40) and a placed hovered item (+0xE44, a TTechCell or a column's
// cell view), frame it in color_1d64[12] and walk up its chain (0x459C90 by
// +0x258/+0x204, or the column +0x260 when +0x25C is set), framing each item
// and drawing the connector to it (not to the 0x256/0xEB/0x48/0x1E7 columns);
// for a tech/unit cell with +0x25C clear, also frame its building column
// (+0x0C, kind 1) and that column's chain with a 1-px wider frame.
// Catalog size 1388 is short: 0x458D80 (catalog entry, size override 784) is
// this function's second half (real size 0x730 = 1840 B); data/not_functions
// and data/size_overrides need that fix.
// WIP: 1840 B (exact size), ~630 diff lines, register roles only: section 1
// keeps the cell (old/next) in edi, x in ebx and w in ebp at the loop head in
// the original (ours: cell ebx, x edi); section 2 keeps w in ebp and the item
// in ebx with y/ny spilled (ours: y ebx, item ebp, w spilled); so the two
// Find(+0x260, 1) arms (one block in the original) and the connector tails
// don't cross-jump like the original. Tried: next vs old/item per section
// (old/item in section 1 fixed the size), inline w / 2 vs a half local,
// renamed section-2 locals, declaration orders, for vs while.
// WIP: 496 instructions differ (was 508; permute: swapped w/h else init stores, decl reorder old/ny, swapped nx/ny and x/y assignments in while loops; cleaned pads). Left: register/scheduling differences.
// WIP: 493 instructions differ (was 496; permute: swapped h/w else init stores and x/y loop assignments kept for gain; restored neutral comm swap ny expression; canceled parens). Left: register/scheduling differences.
// 2026-12-21 wave 6 (423 -> 420): `bottom = y + h;` after the top edge's FillRect (swap sweep; the
// FillRect-order swaps it also found change the drawing order and were rejected).
WIP_FUNC(0x458960)
void TribeTechHelpScreen::DrawHighlight_458960()
{
    if (!fe40 || !fe44 || fe44->f284 < 0 || fe44->f280 < 0)
        return;
    if (!render_area_20->Lock_45FD90("TribeTechHelpScreen::draw_highlight", 1))
        return;
    TTechCell* item = fe44;
    int w;
    int h;
    if (item->kind_204 == 1) {
        h = fe48;
        w = fe4c;
    } else {
        h = fe50;
        w = fe54;
    }
    int x;
    int y;
    int bottom;
    int nx;
    TTechCell* old;
    int ny;
    TTechCell* next;
    while (item) {
        y = item->f284 + fdc4 + fee8;
        x = item->f280 + fdc0 + fee4;
        render_area_20->FillRect_461490(x - 2, y - 2, x + w + 1, y - 1, (unsigned char)color_1d64[12]);
        bottom = y + h;
        render_area_20->FillRect_461490(x - 2, bottom, x + w + 1, bottom + 1, (unsigned char)color_1d64[12]);
        render_area_20->FillRect_461490(x - 2, y - 2, x - 1, bottom + 1, (unsigned char)color_1d64[12]);
        render_area_20->FillRect_461490(x + w, y - 2, x + w + 1, bottom + 1, (unsigned char)color_1d64[12]);
        old = item;
        if (item->f24c == 1) {
            if (item->f25c == 1 && (item->kind_204 == 4 || item->kind_204 == 3)) {
                item = (TTechCell*)FindItem_459C90(item->f260, 1);
            } else {
                item = (TTechCell*)FindItem_459C90(item->f258, item->kind_204);
                if (item && item->kind_204 == 1 &&
                    (item->fc == 0x256 || item->fc == 0xeb || item->fc == 0x48 || item->fc == 0x1e7))
                    item = 0;
            }
        } else if (item->f25c == 1 && (item->kind_204 == 4 || item->kind_204 == 3)) {
            item = (TTechCell*)FindItem_459C90(item->f260, 1);
        } else {
            item = 0;
        }
        if (old && item) {
            if (!(item->kind_204 == 1 && item->fc == 0x256) && !(item->kind_204 == 1 && item->fc == 0xeb) &&
                !(item->kind_204 == 1 && item->fc == 0x48) && !(item->kind_204 == 1 && item->fc == 0x1e7)) {
                ny = item->f284 + fdc4 + fee8;
                nx = item->f280 + fdc0 + fee4;
                if (x == nx) {
                    if (y < ny)
                        render_area_20->FillRect_461490(x + w / 2, bottom + 2, x + w / 2 + 1, ny - 2,
                                                        (unsigned char)color_1d64[12]);
                    else
                        render_area_20->FillRect_461490(x + w / 2, ny + h + 2, x + w / 2 + 1, y - 2,
                                                        (unsigned char)color_1d64[12]);
                } else if (y < ny) {
                    render_area_20->FillRect_461490(x + w / 2, bottom + 2, x + w / 2 + 1, bottom + 4,
                                                    (unsigned char)color_1d64[12]);
                    render_area_20->FillRect_461490(x + w / 2, bottom + 4, nx + w / 2 + 1, bottom + 5,
                                                    (unsigned char)color_1d64[12]);
                    render_area_20->FillRect_461490(nx + w / 2, bottom + 4, nx + w / 2 + 1, ny - 2,
                                                    (unsigned char)color_1d64[12]);
                } else {
                    render_area_20->FillRect_461490(nx + w / 2, ny + h + 2, nx + w / 2 + 1, ny + h + 4,
                                                    (unsigned char)color_1d64[12]);
                    render_area_20->FillRect_461490(nx + w / 2, ny + h + 4, x + w / 2 + 1, ny + h + 5,
                                                    (unsigned char)color_1d64[12]);
                    render_area_20->FillRect_461490(x + w / 2, ny + h + 4, x + w / 2 + 1, y - 2,
                                                    (unsigned char)color_1d64[12]);
                }
            }
        }
    }
    item = fe44;
    if ((item->kind_204 == 3 || item->kind_204 == 4) && item->f25c == 0) {
        item = (TTechCell*)FindItem_459C90(item->fc, 1);
        while (item) {
            y = item->f284 + fdc4 + fee8;
            x = item->f280 + fdc0 + fee4;
            bottom = y + h;
            render_area_20->FillRect_461490(x - 2, y - 2, x + w + 2, y - 1, (unsigned char)color_1d64[12]);
            render_area_20->FillRect_461490(x - 2, bottom + 1, x + w + 2, bottom + 2, (unsigned char)color_1d64[12]);
            render_area_20->FillRect_461490(x - 2, y - 2, x - 1, bottom + 2, (unsigned char)color_1d64[12]);
            render_area_20->FillRect_461490(x + w + 1, y - 2, x + w + 2, bottom + 2, (unsigned char)color_1d64[12]);
            if (item->f24c == 1)
                next = (TTechCell*)FindItem_459C90(item->f258, item->kind_204);
            else
                next = 0;
            if (item && next) {
                nx = next->f280 + fdc0 + fee4;
                ny = next->f284 + fdc4 + fee8;
                if (x == nx) {
                    if (y < ny)
                        render_area_20->FillRect_461490(x + w / 2, bottom + 2, x + w / 2 + 1, ny - 2,
                                                        (unsigned char)color_1d64[12]);
                    else
                        render_area_20->FillRect_461490(x + w / 2, ny + h + 2, x + w / 2 + 1, y - 2,
                                                        (unsigned char)color_1d64[12]);
                } else if (y < ny) {
                    render_area_20->FillRect_461490(x + w / 2, bottom + 2, x + w / 2 + 1, bottom + 4,
                                                    (unsigned char)color_1d64[12]);
                    render_area_20->FillRect_461490(x + w / 2, bottom + 4, nx + w / 2 + 1, bottom + 5,
                                                    (unsigned char)color_1d64[12]);
                    render_area_20->FillRect_461490(nx + w / 2, bottom + 4, nx + w / 2 + 1, ny - 2,
                                                    (unsigned char)color_1d64[12]);
                } else {
                    render_area_20->FillRect_461490(nx + w / 2, ny + h + 2, nx + w / 2 + 1, ny + h + 4,
                                                    (unsigned char)color_1d64[12]);
                    render_area_20->FillRect_461490(nx + w / 2, ny + h + 4, x + w / 2 + 1, ny + h + 5,
                                                    (unsigned char)color_1d64[12]);
                    render_area_20->FillRect_461490(x + w / 2, ny + h + 4, x + w / 2 + 1, y - 2,
                                                    (unsigned char)color_1d64[12]);
                }
            }
            item = next;
        }
    }
    render_area_20->Unlock_45FE10("TribeTechHelpScreen::draw_highlight");
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x459090 — TribeTechHelpScreen::draw_node_pic: the cell's node frame
// ("technode.slp": state 2..4 = available, +2 per colour step of +0x200;
// state 3 adds the researched overlay frame 6) or, without the shape, a box
// filled with the +0x200 colour; then the unit/building/button icon
// (frame +0x10) at the icon offset (+0xE60, +0xE64).
// WIP: same block layout; the +0x1FC switch needs separate case bodies for
// its jump table. Register allocation differs from the start: the original
// re-reads the first-tested +0x284 (ours keeps it in ebp) and spills the icon
// offsets/bottom differently (see 0x459310).
// WIP: 57 instructions differ (was 107; permute: inlined iy = fe64 reads, reordered pic/ix/y declarations; cleaned blank line). Left: register/scheduling differences.
// logic-check 2026-12-16: imm 0x10 = codegen: the frame size (ours sub/add esp,0x10, original 0x14)
// blk-near 2026-12-18: 3 tries + guided_search baseline --force no gain (blk 57);
// added iy local (66), moved ix decl earlier (63), moved y/b before clip test (108).
// 2026-12-21 wave 5 (57 -> 51): `step = k;` before the colour in the +0x200 switch cases.
// 2026-12-21 wave 6 (51 -> 45): the icon y `fe64 + y` named once (`int py`, namesub2) before the
// +0x1FC switch; the original reads +0xE64 early too (before the clip test, into a frame slot).
// An early `iy = fe64` (60), y before the clip test (97..107), px = ix + x as well (70): worse.
WIP_FUNC(0x459090)
void TribeTechHelpScreen::DrawNodePic_459090(TTechCell cell)
{
    if (cell.f284 < 0 || cell.f280 < 0)
        return;
    int w;
    int h;
    if (cell.kind_204 == 1) {
        w = fe4c;
        h = fe48;
    } else if (cell.kind_204 == 3) {
        w = fe54;
        h = fe50;
    } else {
        w = fe54;
        h = fe50;
    }
    TShape* pic;
    int x0 = fee4 + fdc0;
    int x = x0 + cell.f280;
    int ix = fe60;
    int y0 = fee8 + fdc4;
    int r = x0 + w + cell.f280;
    int b = y0 + h + cell.f284;
    if (r < 0 || x >= width_14)
        return;
    int y = cell.f284 + y0;
    if (cell.kind_204 == 1) {
        if (cell.id_8 == 0x9b)
            pic = shp_1c4c;
        else if (cell.id_8 == 0xea)
            pic = shp_1c4c;
        else if (cell.id_8 == 0xeb)
            pic = shp_1c4c;
        else
            pic = shp_1c54;
    } else if (cell.kind_204 == 4)
        pic = shp_1c4c;
    else
        pic = shp_1c50;
    int py = fe64 + y;
    int sel;
    switch (cell.f1fc) {
    case 2:
        sel = 1;
        break;
    case 3:
        sel = 1;
        break;
    case 4:
        sel = 1;
        break;
    case 5:
        sel = 0;
        break;
    default:
        sel = 0;
        break;
    }
    int step = 0;
    unsigned char c;
    switch (cell.f200) {
    case 2:
        step = 1;
        c = (unsigned char)color_1d64[5];
        break;
    case 3:
        step = 1;
        c = (unsigned char)color_1d64[6];
        break;
    case 4:
        step = 2;
        c = (unsigned char)color_1d64[7];
        break;
    case 5:
        c = (unsigned char)color_1d64[8];
        break;
    case 6:
        c = (unsigned char)color_1d64[9];
        break;
    default:
        c = 0;
        break;
    }
    if (shp_1c58) {
        shp_1c58->Draw_51EFF0(render_area_20, x, y, sel + step * 2, 0);
        if (pic && cell.f10 >= 0)
            pic->Draw_51EFF0(render_area_20, ix + x, py, cell.f10, 0);
        if (cell.f1fc == 3)
            shp_1c58->Draw_51EFF0(render_area_20, x, y, 6, 0);
    } else {
        render_area_20->FillRect_461490(x, y, r, b, c);
        if (pic && cell.f10 >= 0)
            pic->Draw_51EFF0(render_area_20, ix + x, py, cell.f10, 0);
    }
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
#ifndef MATCHED_NATIVE
// 2026-12-21 (wave 4, 14): h through int* / an inline accessor / a self pointer, f284 through a slot
// pointer: no change (the load still folds into the post-test sub).
WIP_FUNC(0x459310)
void TribeTechHelpScreen::DrawNodeText_459310(TTechCell cell)
{
    if (cell.f284 < 0 || cell.f280 < 0)
        return;
    int w;
    if (cell.kind_204 == 1)
        w = fe4c;
    else if (cell.kind_204 == 3)
        w = fe54;
    else
        w = fe54;
    int x0 = fee4 + fdc0;
    int y = fee8 + fdc4 + cell.f284;
    int h = fe64;
    int x = x0 + cell.f280;
    if (x0 + w + cell.f280 < 0 || x >= width_14)
        return;
    h -= 2;
    TextOutA(render_area_20->DC_38, x + 2, y + h + 0x21, cell.line1_104, strlen(cell.line1_104));
    TextOutA(render_area_20->DC_38, x + 2, y + f1c44 + h + 0x21, cell.line2_17c, strlen(cell.line2_17c));
}
#endif
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x459400)
int TribeTechHelpScreen::EdgeScroll_459400()
{
    int moved = 0;
    short dir = 0;
    T451A60Point pt;
    int rc[4];
    if (GetForegroundWindow() != render_area_20->Wnd_4
        || g_game_6645c4->progInfo_24->scroll_8c0 == 0 || !have_focus_78
        || (g_panel_system_66ea48.GetCapturePanel_48F970() && g_panel_system_66ea48.GetCapturePanel_48F970() != (int)this)
        || fde4
        || (curr_child_3c && curr_child_3c->Get_4A2060()
            && !strcmp((char*)curr_child_3c->Get_4A2060(), "CloseProgramDialog"))) {
        fdf0 = 0;
        return 0;
    }
    GetWindowRect(render_area_20->Wnd_4, rc);
    GetCursorPos(&pt);
    ProgInfo* cfg = g_game_6645c4->progInfo_24;
    if (GetAsyncKeyState(1) < 0 || GetAsyncKeyState(2) < 0)
        goto done;
    if (pt.x < GetX_47DA00() + cfg->border_8c8)
        dir = -1;
    else if (pt.x > GetWidth_5C07A0() - cfg->border_8c8 + GetX_47DA00())
        dir = 1;
    else
        goto done;
    {
        unsigned long now = timeGetTime();
        unsigned long el = now - fdec;
        if (!fdf0 || el >= 0x1b) {
            int step = (int)((float)el / fdfc * fdf8);
            if (step > 0x80)
                step = 0x80;
            moved = 1;
            if (!fdf0)
                fdf0 = 1;
            fe04 = 0;
            fe00 = 0;
            if (dir == -1) {
                fe04 = ScrollX_456A10(step);
                fe08 = 1;
            } else if (dir == 1) {
                fe04 = ScrollX_456A10(-step);
                fe08 = 2;
            }
            fdec = now;
        }
    }
    if (!dir)
done:
        fdf0 = 0;
    if (moved && fe04 > 0) {
        fe18 = 0;
        fe40 = 0;
        fe44 = 0;
        fe28 = 0;
        fe34 = 0;
        fe38 = 0;
        if (fe20 == 1) {
            fddc = 0;
            popup_1c7c->SetActive_14(0);
            fe20 = 0;
        } else {
            fddc = 1;
        }
        M_45A1D0();
        SetRedraw_20(1);
    }
    return fdf0;
}
#endif
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x4596A0 — hit test: the marked column (cell view at +0x10) or row cell
// whose box contains (x, y); 0 if none. VC6 reproduces the original's odd
// row return (row offset IV + i * 0x405C, without the rows base) from this
// plain source; callers only compare the result.
// WIP: register roles: orig column-x hit in edi, the shared hit flag in ebx,
// the row-y hit in memory; ours differ (shared flag tried; block-scoped hx/hy).
// WIP: 99 instructions differ (was 150; permute: split reassigned hit into hit_s1 in loop, reordered x0/hx and y1/x0 declarations; cleaned pad). Left: register/scheduling differences.
WIP_FUNC(0x4596A0)
int TribeTechHelpScreen::HitTest_4596A0(int x, int y)
{
    int hit = 0;
    int i;
    for (i = 0; i < colCount_7f8; i++) {
        if (cols_7fc[i].f2a0 == 1) {
            int y0 = cols_7fc[i].f294 + fee8 + fdc4;
            int y1 = fe48 + y0;
            int hx = 0;
            int x0 = cols_7fc[i].f290 + fee4 + fdc0;
            if (x0 <= x && x <= x0 + fe4c)
                hx = 1;
            if (y0 <= y && y <= y1)
                hit = 1;
            if (hx == 1 && hit == 1)
                return (int)&cols_7fc[i].f10;
            hit = 0;
        }
    }
    for (i = 0; i < rowCount_800; i++) {
        for (int r = 0; r < 5; r++) {
            int hit_s1 = hit;
            for (int k = 0; k < 5; k++) {
                int hy = 0;
                if (rows_804[i].cell[r][k].kind_204 != 0) {
                    int y0 = rows_804[i].cell[r][k].f284 + fee8 + fdc4;
                    int x0 = rows_804[i].cell[r][k].f280 + fee4 + fdc0;
                    int y1 = y0 + fe50;
                    if (x0 <= x && x <= x0 + fe54)
                        hit_s1 = 1;
                    if (y0 <= y && y <= y1)
                        hy = 1;
                    if (hit_s1 == 1 && hy == 1)
                        return (int)&rows_804[i].cell[r][k];
                    hit_s1 = 0;
                }
            }
            hit = hit_s1;
        }
    }
    return 0;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
#ifndef MATCHED_NATIVE
// 0x4598F0 — hover popup: hit-test (x, y); on a new item fill the popup with
// its name (split before "(<cost>"), the link caption when it has link icons,
// size it to the text and icons and place it next to the item, clamped to the
// screen. 1 while an item is shown, 0 otherwise.
// WIP: ~98 diff lines. The original keeps cnt (cell->b20c re-read after
// Lines_45AF20) in its own dword slot; ours reloads it through the cell, so
// the frame packs differently: the volatile read below is a WIP stand-in
// (132 lines without it). Also the original shrink-wraps the ebx save past
// the popup null test (separate esi/edi-only exit); ours merges that return 0
// with the fe1c = 0 exit. Tried: cnt as char/int-init/HelpIcons count, moving
// the cnt read, named maxh/minh clamps, goto exits.
// W11: (left = original) the original pushes ebx after the popup test. An early
// `if (!cell) { fe1c = 0; return 0; }` gives the popup return its own epilogue but
// ebx stays an entry push and the exit layout moves (101).
// blk-near 2026-12-18: 4 tries + guided_search (no improvement), best blk 38 (baseline), no drop.
// Tried explicit else arm for cell null (38), positive outer popup if with trailing return0 (38),
// full if/else popup arms (38), declare/init cell at HitTest after popup check (38); guided_search 38 -> 38.
// 2026-12-21 wave 6 (38): a slot pointer to cnt (`unsigned char* pc = &cnt;` at the def, either test or
// both) is copy-propagated like the plain local (69); the volatile stand-in stays.
WIP_FUNC(0x4598F0)
int TribeTechHelpScreen::M_4598F0(int x, int y)
{
    int w = 0;
    int h = 0;
    TTechCell* cell;
    int hgt;
    char title[0x80];
    char text[0x800];
    char full[0x800];
    char a[0x800];
    char b[0x800];
    char* p;
    int bw;
    int lines;
    unsigned char cnt;
    int ht;
    int cx;
    int cy;
    if (popup_1c7c == 0)
        return 0;
    cell = (TTechCell*)HitTest_4596A0(x, y);
    if (cell != 0) {
    if (cell->kind_204 == 1)
        hgt = fe48;
    else
        hgt = fe50;
    if (fe1c == 1 && (int)cell == fe18)
        return 1;
    text[0] = 0;
    a[0] = 0;
    b[0] = 0;
    if (cell->kind_204 == 4)
        M_4A2140(cell->f270 + 0x5208, text, 0x800);
    else
        M_4A2140(cell->f270 + 0x5208, text, 0x800);
    p = strstr(text, "(<cost>");
    if (p) {
        int n = p - text;
        strncpy(a, text, n);
        a[n] = 0;
        strncpy(b, p, 0x800 - n);
        text[0] = 0;
        ((TSprintf44)sub_5FCE14)(text, "%s\n%s", a, b);
    }
    title[0] = 0;
    full[0] = 0;
    if (cell->b20c > 0)
        M_4A2140(0x697b, title, 0x80);
    ((TSprintf44)sub_5FCE14)(full, "%s%s", text, title);
    if (cell->id_8 == 0x26d)
        ((TribePopUpHelp*)popup_1c7c)->SetMarkupText_45AEF0((int)full, 0x6d, cell->kind_204 == 4);
    else
        ((TribePopUpHelp*)popup_1c7c)->SetMarkupText_45AEF0((int)full, cell->id_8, cell->kind_204 == 4);
    if (cell->b20c > 0)
        ((TribePopUpHelp*)popup_1c7c)->Compute_45AB10(0x40, 0x40, cell->b20c, &w, &h);
    bw = fe2c;
    lines = cell->b20c > 0;
    lines += ((TribePopUpHelp*)popup_1c7c)->Lines_45AF20();
    cnt = *(volatile unsigned char*)&cell->b20c;
    ht = (((TribePopUpHelp*)popup_1c7c)->field_17c + 3) * lines + 0x19;
    if (cnt > 0)
        ht = (int)((float)ht + h - 30.0f);
    if (ht > fdbc)
        ht = (int)(float)fdbc;
    if (ht < fe30)
        ht = (int)(float)fe30;
    cx = fee4 + cell->f280 - bw + fdc0 - 2;
    cy = fee8 + cell->f284 + fdc4 + hgt + 2;
    if (cx + bw > fdb8 + fdc0)
        cx = fdb8 + fdc0 - bw;
    if (cx < fdc0)
        cx = fdc0;
    if (cy + ht > fdbc + fdc4)
        cy = cell->f284 - ht - 2;
    if (cy < fdc4)
        cy = fdc4 + 2;
    if (cnt > 0)
        ((TribePopUpHelp*)popup_1c7c)->SetIcons_45ABD0(cx, cy, bw, ht, (HelpIcons_45ABD0*)&cell->b20c);
    else
        ((TribePopUpHelp*)popup_1c7c)->SetIcons_45ABD0(cx, cy, bw, ht, 0);
    fe18 = (int)cell;
    fe1c = 1;
    return 1;
    }
    fe1c = 0;
    return 0;
}
#endif
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x459C90 — find the item drawn for id: kind 4 (unit) / 3 (tech) search
// the row cells (the last match wins), kind 1 the marked columns (cell
// view at +0x10); 0 if none.
MATCH_FUNC(0x459C90)
int TribeTechHelpScreen::FindItem_459C90(int id, int kind)
{
    TTechCell* ret = 0;
    int i;
    int r;
    int k;
    switch (kind) {
    case 4:
        for (i = 0; i < rowCount_800; i++)
            for (r = 0; r < 5; r++)
                for (k = 0; k < 5; k++)
                    if (rows_804[i].cell[r][k].kind_204 == 4 && rows_804[i].cell[r][k].id_8 == id) {
                        ret = &rows_804[i].cell[r][k];
                        break;
                    }
        break;
    case 3:
        for (i = 0; i < rowCount_800; i++)
            for (r = 0; r < 5; r++)
                for (k = 0; k < 5; k++)
                    if (rows_804[i].cell[r][k].kind_204 == 3 && rows_804[i].cell[r][k].id_8 == id) {
                        ret = &rows_804[i].cell[r][k];
                        break;
                    }
        break;
    case 1:
        for (i = 0; i < colCount_7f8; i++)
            if (cols_7fc[i].f2a0 == 1 && cols_7fc[i].f1c == id) {
                ret = (TTechCell*)&cols_7fc[i].f10;
                break;
            }
        break;
    }
    return (int)ret;
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
#ifndef MATCHED_NATIVE
// 0x459E20 — scroll to the selected object: 1 resets the scroll; otherwise
// centre the view on the selected object's box (a building's column, a unit's
// row cell; the 0x6D column when nothing matches) and move the cursor onto it
// when it is inside the screen; then re-layout the children (0x45A1D0).
// WIP: 23 diff lines, layout and shrink-wrap exact: the a1 == 1 arm shares the
// cursor test (x = -1 threads past it) and the 0x45A1D0 tail. Left: the
// shared column-scroll tail's temps: the original loads cols[k].f294 after
// `mov ebx,eax` (ours before, into edx) and adds fee4 before fe4c/2 for x.
// Operand orders, goto layouts, a found flag: no gain; pad scan flat.
// W8 (18 lines): the x sum is canonicalised (fe4c/2 first) whatever the
// source order, split `x +=` statements included; one shared col block via
// goto: 104. The original's fee4-first order needs a different IL shape.
// 2026-12-21: the x/y sums are in both copies (cols-id arm and the 0x6D loop are cross-jumped);
// edited in both: split `x +=` statements, `self->fee4`, an h2 local, inline ColX helpers: all 17.
// 2026-12-21 wave 5 (17 -> MATCH): fe4c read as `self->fe4c` in the two SetScrollX arguments (accx
// MODE=self sweep; either site alone matches too): the named base changes the sum's operand keys.
MATCH_FUNC(0x459E20)
void TribeTechHelpScreen::M_459E20(int a1)
{
    TribeTechHelpScreen* self = this;
    int y = -1;
    int x = -1;
    int found = 0;
    int i;
    int r;
    int k;
    if (a1 == 1) {
        SetScrollX_456A70(0);
        SetScrollY_456AC0(0);
    } else {
    if (player_814 != 0) {
        S622368Ent* sel = (S622368Ent*)((RGE_Player*)player_814)->selected_1a4;
        if (sel != 0) {
            RGE_Master_Static_Object* rec = sel->rec_8;
            int id = rec->id_10;
            if (rec->interface_kind_97 != 2 && rec->interface_kind_97 != 10) {
                for (i = 0; i < rowCount_800; i++) {
                    for (r = 0; r < 5; r++) {
                        for (k = 0; k < 5; k++) {
                            if (rows_804[i].cell[r][k].id_8 == id && rows_804[i].cell[r][k].kind_204 == 3) {
                                SetScrollX_456A70(fdb8 / 2 - rows_804[i].cell[r][k].f280 - fe54 / 2 - fdc0);
                                SetScrollY_456AC0(fdbc / 2 - rows_804[i].cell[r][k].f284 - fe50 / 2 - fdc4);
                                x = rows_804[i].cell[r][k].f280 + fe54 / 2 + fee4 + fdc0;
                                y = rows_804[i].cell[r][k].f284 + fee8 + fe50 + fdc4;
                                found = 1;
                                break;
                            }
                        }
                    }
                }
                if (found == 1)
                    goto done;
            } else {
                for (k = 0; k < colCount_7f8; k++) {
                    if (cols_7fc[k].f1c == id && cols_7fc[k].f2a0 == 1) {
                        SetScrollX_456A70(fdb8 / 2 - cols_7fc[k].f290 - self->fe4c / 2 - fdc0);
                        SetScrollY_456AC0(fdbc / 2 - cols_7fc[k].f294 - fe48 / 2 - fdc4);
                        x = cols_7fc[k].f290 + fee4 + fe4c / 2 + fdc0;
                        y = cols_7fc[k].f294 + fee8 + fe48 + fdc4;
                        goto done;
                    }
                }
            }
        }
    }
    for (k = 0; k < colCount_7f8; k++) {
        if (cols_7fc[k].f1c == 0x6d && cols_7fc[k].f2a0 == 1) {
            SetScrollX_456A70(fdb8 / 2 - cols_7fc[k].f290 - self->fe4c / 2 - fdc0);
            SetScrollY_456AC0(fdbc / 2 - cols_7fc[k].f294 - fe48 / 2 - fdc4);
            x = cols_7fc[k].f290 + fee4 + fe4c / 2 + fdc0;
            y = cols_7fc[k].f294 + fee8 + fe48 + fdc4;
            break;
        }
    }
    }
done:
    if (x >= 0 && y >= 0 && x >= fdc0 && x <= fdb8 + fdc0 && y >= fdc4 && y <= fdbc + fdc4)
        SetCursorPos(x, y);
    M_45A1D0();
}
#endif
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x45A1D0 — lay out the child panels (slot +0x1C): the civ text, the civ
// name, the civ selector, the per-age name pairs (centred between the age
// bands) and the legend / button rows, then reload the civ text.
// logic-check 2026-12-17: fields +0x24/+0x28 and imms +4/+8 flags are false
// positives from strength reduction; ours pointer walks hit the same slots as
// original scaled indices (ebx*8 + 0x1ca8/+0x1cac, ebx*4 + 0xeec/+0xef0).
// WIP: ~100 diff lines, logic verified. The original indexes the age loop
// with i*4 / i*8 (no strength reduction; `short i` reproduces that but adds
// movsx: 59 lines) and loads every second field operand into a free
// callee-saved register (`mov ebp,[fed4]; add eax,ebp`) where ours folds
// `add eax,[mem]`. Operand-order swaps and an inline per-age helper: no change.
// 2026-12-21 MATCH (84 -> 0): per-row locals in the age loop (`int* ag = feec;` and the two text
// tables as `TTextPanel* (*t0)[2] = txt_1c80;` / t1 = txt_1ca8, set inside the loop body) keep
// `this` out of the induction variables, so VC6 indexes [esi+ebx*4+0xeec] / [esi+ebx*8+0x1c80]
// without strength reduction like the original (84 -> 31); then the legend/button rows read the
// scroll offsets through a `self = this` pointer (fee4/fee8 get the other value-number hash, so
// the operand that lands in the callee-saved register flips back to the original's, 31 -> 0).
MATCH_FUNC(0x45A1D0)
void TribeTechHelpScreen::M_45A1D0()
{
    ((TPanel*)text_1c78)->slot_07(feac + fee4, fee8 + feb0, fea4, fea8);
    txt_1cd0->slot_07(febc + fee4, fee8 + fec0, feb4, feb8);
    ((TPanel*)civs_1cd4)->slot_07(fecc + fee4, fee8 + fed0, fec4, fec8);
    for (int i = 0; i < tech_80c->count_0; i++) {
        int* ag = feec;
        TTextPanel* (*t0)[2] = txt_1c80;
        TTextPanel* (*t1)[2] = txt_1ca8;
        int y = (ag[i + 1] - ag[i]) / 2 + ag[i] + fedc;
        t0[i][0]->slot_07(fed4 + fee4, fee8 + y, 0x96, 0x19);
        t0[i][1]->slot_07(fed4 + fee4, y + fee8 + 0x11, 0x96, 0x19);
        t1[i][0]->slot_07(fee4 - fed8 + fdd0, fee8 + y, 0x96, 0x19);
        t1[i][1]->slot_07(fee4 - fed8 + fdd0, y + fee8 + 0x11, 0x96, 0x19);
    }
    TribeTechHelpScreen* self = this;
    txt_1cd8[0]->slot_07(fe7c + self->fee4, self->fee8 + fe80, 0xa0, 0x19);
    txt_1cd8[1]->slot_07(fe7c + self->fee4, self->fee8 + fe80 + fe84, 0xa0, 0x19);
    txt_1cd8[2]->slot_07(fe7c + self->fee4, self->fee8 + fe80 + fe84 * 2, 0xa0, 0x19);
    txt_1cd8[3]->slot_07(fe7c + self->fee4 + fea0, self->fee8 + fe80 + fe9c + fe84 * 3, 0xa0, 0x19);
    txt_1ce8[0]->slot_07(fe88 + self->fee4, fe8c + self->fee8, fe90, fe94);
    txt_1ce8[1]->slot_07(fe88 + self->fee4 + fe98, fe8c + self->fee8, fe90, fe94);
    text_1c78->SetText_108(text_143c, 0, 0);
}
#undef TT4522P

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45A510)
TribePopUpHelp* TribePopUpHelp::Init_45A510()
{
    this->Hook_4A0270();
    field_180 = 0xc;
    field_f8 = 0;
    field_fc = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    field_160[0] = 0;
    field_160[1] = 0;
    field_160[2] = 0;
    field_160[3] = 0;
    field_160[4] = 0;
    field_160[5] = 0;
    width_184 = 0;
    txt_188 = 0;
    style_18c = 0;
    field_196 = 0;
    border_198 = 3;
    *(void**)this = (void*)0x620274;
    for (int i = 0; i < 4; i++) {
        spot_100[i].a = -1;
        spot_100[i].b = 0;
        spot_100[i].c = 0;
        spot_100[i].d = -1;
        spot_100[i].e = -1;
    }
    return this;
}
#endif

MATCH_FUNC(0x45A5C0)
TribePopUpHelp* TribePopUpHelp::D_45A5C0(int flags)
{
    ((Td45a5e0*)this)->Other_45a5e0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45A5E0)
C_TribePopUpHelp_45A5E0::~C_TribePopUpHelp_45A5E0()
{
    Destroy_4A2120(&txt_188);
    f_150 = 0;
    f_154 = 0;
    f_158 = 0;
    f_15c = 0;
    f_180 = 0xc;
    f_178 = 0;
    f_17c = 0;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45A670)
int TribePopUpHelp::Setup_45A670(int a1, int a2, int a3, int a4, int w, int h, int a7,
                                    int a8, int a9, int a10, int a11, int a12, int a13,
                                    int a14)
{
    int fonts[4];
    this->Setup_4A0460(a1, a2, a3, a4, w, h, 0);
    SetStyle_F4(0, 0, 0, 0, 0, 0, 0);
    ((S45SetBulk*)this)->SetByte_45AF60(0);
    txt_188 = (TTextPanel*)new C_pnl_txt_4B9F70;
    if (!txt_188)
        return 0;
    int x = 0x1c;
    if (w - 0x1c < x)
        x = 0;
    int r = w - 8;
    if (r < x)
        r = w;
    int y = 0xd;
    if (h - 0xd < y)
        y = 0;
    int b = h - 0xd;
    if (b < y)
        b = h;
    fonts[0] = *(int*)g_game_6645c4->Font_41F6A0(10);
    fonts[1] = *(int*)g_game_6645c4->Font_41F6A0(0x11);
    fonts[2] = *(int*)g_game_6645c4->Font_41F6A0(0x12);
    fonts[3] = *(int*)g_game_6645c4->Font_41F6A0(0x13);
    if (!txt_188->Setup16_4BA190((void*)a1, (int)this, x, y, r, b, fonts, a8, a9, 0, 0, 0, 0, 0, 0, a14))
        return 0;
    width_184 = r - x;
    txt_188->SetAlign_4BB9E0(3, 1);
    txt_188->M_4BBA20(1);
    txt_188->M_4BBA40(0);
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45A820)
int TribePopUpHelp::Create_45A820(int parent, int out, int a3, int a4, int w, int h, int font,
                                    int a8, int a9, int a10, int a11, int a12, int a13)
{
    TribePopUpHelp** o = (TribePopUpHelp**)out;
    char buf[12];
    T45A820Metrics tm;
    *o = new T45A820Pop;
    if (!*o || (*o)->error_dc) {
        this->error_dc = 1;
        return 0;
    }
    buf[0] = 0;
    g_game_6645c4->GetString_41C920(0x65, buf, 10);
    if (buf[0])
        sub_5FD067(buf);
    for (int i = 0; i < 14; i++)
        ((int*)&tm)[i] = 0;
    int* f = (int*)g_game_6645c4->Font_41F6A0(font);
    if (f) {
        (*o)->field_180 = font;
        (*o)->field_178 = f[1];
        (*o)->field_17c = f[2];
        void* dc = (void*)((TDrawArea*)((TPanel*)parent)->GetRenderArea_460650())->GetDC_45FE50((const char*)0x652724);
        if (dc) {
            SelectObject(dc, (void*)f[0]);
            if (GetTextMetricsA(dc, &tm) == 1) {
                int h = tm.tmHeight;      // named first: ext gets the larger C2 id
                int ext = tm.tmExternalLeading;
                if (!ext)
                    ext = 1;
                (*o)->field_17c = ext + h;
            }
            ((TDrawArea*)((TPanel*)parent)->GetRenderArea_460650())->ReleaseDC_45FEA0((const char*)0x652724);
        }
    } else {
        f = (int*)g_game_6645c4->Font_41F6A0(10);
        (*o)->field_180 = 10;
        (*o)->field_178 = f[1];
        (*o)->field_17c = f[2];
        void* dc = (void*)((TDrawArea*)((TPanel*)parent)->GetRenderArea_460650())->GetDC_45FE50((const char*)0x652724);
        if (dc) {
            SelectObject(dc, (void*)f[0]);
            if (GetTextMetricsA(dc, &tm) == 1) {
                int ext = tm.tmExternalLeading;
                if (!ext)
                    ext = 1;
                (*o)->field_17c = ext + tm.tmHeight;
            }
            ((TDrawArea*)((TPanel*)parent)->GetRenderArea_460650())->ReleaseDC_45FEA0((const char*)0);
        }
    }
    if (!(*o)->Setup_45A670((int)((TPanel*)parent)->GetRenderArea_460650(), parent, a3, a4, w, h, f[0], f[1], f[2],
                            0, 0, 0, 0, 0)) {
        this->error_dc = 1;
        return 0;
    }
    (*o)->field_150 = a8;
    (*o)->field_154 = a11;
    (*o)->field_158 = a9;
    (*o)->field_15c = a10;
    (*o)->field_160[0] = 0x40;
    (*o)->field_160[1] = 0x40;
    (*o)->field_160[2] = 0x24;
    (*o)->field_160[3] = 0x24;
    (*o)->field_160[4] = 0xe;
    (*o)->field_160[5] = 3;
    return 1;
}
#endif

// 0x45AB10 — outer size for a w x h text area: *a5 = a4 * (a2 + 30) plus
// both borders + 30, *a6 = a3 plus both borders + 8.
MATCH_FUNC(0x45AB10)
int* TribePopUpHelp::Compute_45AB10(int a2, int a3, int a4, int* a5, int* a6)
{
    *a5 = a4 * (a2 + 30) + 2 * this->border_198 + 30;
    int* result = a6;
    *a6 = a3 + 2 * this->border_198 + 8;
    return result;
}

#ifndef MATCHED_NATIVE
// 2026-12-20: scripted 6 y/yb forms x 4 tw positions x 3 arg spellings, with and without a `b` local
// (border_198 re-read): all 18.
// 2026-12-21 wave 5: no `yb` local: `y = b + 10` and the height written as h - ((b + 10) + (b + 10))
// (the original CSEs the three b + 10 itself; scripted unname.py): MATCH.
MATCH_FUNC(0x45AB50)
void TribePopUpHelp::SetRect_45AB50(int a1, int a2, int w, int h)
{
    this->M_4A0890(a1, a2, w, h);
    field_f8 = 0;
    if (txt_188)
    {
        int b = border_198;
        int x = b + 0x19;
        if (x > w - b - 0x19)
            x = 0;
        int tw = width_184;
        int y = b + 10;
        if (y > h - b - 10)
            y = 0;
        txt_188->slot_07(x, y, tw, h - ((b + 10) + (b + 10)));
    }
}
#endif

#ifndef MATCHED_NATIVE
// Left: register roles. Original: this esi, w ebx, per ebp, cx edi, rows in
// ecx/[esp+0x10] (not enregistered), top in the dead y slot; ours gives rows
// ebp and cx ecx. Spot anchors (&spot.c / icons->c) and the frame match.
// Tried n local, if(count>0) around the loop, store orders; permute.py
// --climb 8: 178 -> 169 (cnt++/col moves only).
// W9-9: 174 -> 77. `y +=` as the row top (lands in y's slot like the
// original), per computed from border before cx (icons walk now ecx). Left:
// per edi / cx ebp swapped (cx prio 88 < per 96; cx-first gives cx ecx),
// cnt=i=0 via a zero register (orig immediates), y add not sunk past the
// count>0 guard.
// WIP: 49 instructions differ (was 63; permute: swapped cx/col and y +=/col/i declaration order; cleaned pad).
// blk-near 2026-12-18: 2 tries + guided_search (no improvement), best blk 49 (baseline), no drop.
// Tried swap i/cx declaration order (49), move y += before i/cx declarations (54); guided_search 49 -> 49.
WIP_FUNC(0x45ABD0)
void TribePopUpHelp::SetIcons_45ABD0(int x, int y, int w, int h, HelpIcons_45ABD0* icons)
{
    field_f8 = 0;
    if (icons && icons->count > 0)
    {
        this->SetPositioning_18(0, x, y, 0, 0, w, w, h, h, 0, 0, 0, 0);
        int per = (w - (border_198 + 0x1e) * 2) / 64;
        int col = 1;
        int rows = icons->count / per;
        if (rows <= 0)
            rows = 1;
        else if (icons->count % per > 0)
            rows++;
        int i = 0;
        int cx = border_198 + 0x1e;
        y += h - rows * 0x44 - border_198;
        int cnt = 0;
        for (; i < icons->count; i++)
        {
            if (i >= 4)
                break;
            spot_100[i].a = icons->a[i];
            spot_100[i].c = icons->c[i];
            spot_100[i].b = icons->b[i];
            spot_100[i].d = x + cx;
            spot_100[i].e = y;
            cnt++;
            if (++col > per)
            {
                cx = border_198 + 0x1e;
                y += 0x44;
            }
            else
                cx += 0x5e;
        }
        field_fc = cnt;
        field_f8 = 1;
        int tx = border_198 + 0x19;
        if (tx > w - border_198 - 0x19)
            tx = 0;
        int ty = border_198 + 10;
        int th = h - rows * 40 - border_198;
        if (th < ty)
            th = h;
        txt_188->M_4A0890(tx, ty, width_184, th);
        return;
    }
    field_fc = 0;
    this->slot_07(x, y, w, h);
}
#endif

// 0x45ADD0 / 0x45AF70 — border style (and colours): styles 1/2/5 draw a
// 1-pixel border, 3/6 two pixels, 4/7 three; anything else none.
MATCH_FUNC(0x45ADD0)
void TribePopUpHelp::SetStyle_45ADD0(int style, unsigned char c0, unsigned char c1, unsigned char c2,
                                       unsigned char c3, unsigned char c4, unsigned char c5)
{
    style_18c = style;
    col_190[0] = c0;
    col_190[1] = c1;
    col_190[2] = c2;
    col_190[3] = c3;
    col_190[4] = c4;
    col_190[5] = c5;
    switch (style)
    {
    case 1:
    case 2:
    case 5:
        border_198 = 1;
        return;
    case 3:
    case 6:
        border_198 = 2;
        return;
    case 4:
    case 7:
        border_198 = 3;
        return;
    default:
        border_198 = 0;
        return;
    }
}

MATCH_FUNC(0x45AE80)
void TribePopUpHelp::Set_45AE80(int a, int b, int c, int d, int unused1, int unused2)
{
    field_150 = a;
    field_154 = c;
    field_158 = b;
    field_160[0] = 0x40;
    field_160[1] = 0x40;
    field_15c = d;
    field_160[2] = 0x24;
    field_160[3] = 0x24;
    field_160[4] = 0xe;
    field_160[5] = 3;
}

// 0x45AEF0 — forward to the text panel's slot +0x108 when there is one.
MATCH_FUNC(0x45AEF0)
void TribePopUpHelp::SetMarkupText_45AEF0(int a, int b, int c)
{
    if (txt_188 != 0)
        txt_188->SetMarkupText_108((char*)a, b, c);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45AF20)
int TribePopUpHelp::Lines_45AF20()
{
    int r = 0;
    if (txt_188)
        r = txt_188->GetLineCount_4BCE40();
    return r;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45AF40)
void TribePopUpHelp::SetColor_45AF40(int color, int shadow)
{
    if (txt_188)
        txt_188->SetTextColors_4BBA80(color, shadow);
}
#endif

MATCH_FUNC(0x45AF60)
void S45SetBulk::SetByte_45AF60(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x196) = v;
}

MATCH_FUNC(0x45AF70)
void TribePopUpHelp::SetStyle_45AF70(int style)
{
    style_18c = style;
    switch (style)
    {
    case 1:
    case 2:
    case 5:
        border_198 = 1;
        return;
    case 3:
    case 6:
        border_198 = 2;
        return;
    case 4:
    case 7:
        border_198 = 3;
        return;
    default:
        border_198 = 0;
        return;
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x45AFE0)
void TPopDraw_45AFE0::Draw_45AFE0()
{
    int ty = 0;
    if (!field_20 || !field_70 || !field_6c)
        return;
    ((TPanel*)this)->Draw_4A0A50();
    int ox = ox_170;
    int oy = oy_174;
    int i;
    if (field_20->Lock_45FD90("TribePopUpHelp::draw", 1)) {
        if (field_f8 == 1) {
            for (i = 0; i < field_fc; i++) {
                if (!spot_100[i].cell)
                    continue;
                int sel;
                switch (spot_100[i].cell->state_1fc) {
                case 2:
                    sel = 1;
                    break;
                case 3:
                    sel = 1;
                    break;
                case 4:
                    sel = 1;
                    break;
                case 5:
                    sel = 0;
                    break;
                default:
                    sel = 0;
                    break;
                }
                int step;
                switch (spot_100[i].cell->colour_200) {
                case 2:
                    step = 1;
                    break;
                case 3:
                    step = 1;
                    break;
                case 4:
                    step = 2;
                    break;
                case 5:
                    step = 0;
                    break;
                case 6:
                    step = 0;
                    break;
                default:
                    step = 0;
                    break;
                }
                TShape* pic;
                switch (spot_100[i].kind) {
                case 1:
                    ty = oy_174;
                    pic = pic_150;
                    break;
                case 3:
                    ty = oy_174;
                    pic = pic_154;
                    break;
                case 4:
                    ty = oy_174;
                    pic = pic_158;
                    break;
                default:
                    ty = oy_174;
                    continue;
                }
                if (pic && node_15c && w_164 + spot_100[i].x < field_14 + field_0c - border_198
                    && h_160 + spot_100[i].y < field_18 + field_10 - border_198) {
                    node_15c->Draw_51EFF0(field_20, spot_100[i].x, spot_100[i].y, sel + step * 2, 0);
                    pic->Draw_51EFF0(field_20, spot_100[i].x + ox, spot_100[i].y + oy, spot_100[i].cell->frame_10, 0);
                }
            }
        }
        field_20->Unlock_45FE10("TribePopUpHelp::draw");
    }
    if (field_20->GetDC_45FE50("TribePopUpHelp::draw_node")) {
        if (field_f8 == 1) {
            for (i = 0; i < field_fc; i++) {
                DrawSpot& sp = spot_100[i];
                if (!sp.cell)
                    continue;
                int* font = (int*)g_game_6645c4->Font_41F6A0(font_180);
                SetBkMode(field_20->DC_38, 1);
                void* old = SelectObject(field_20->DC_38, (void*)*font);
                SetTextColor(field_20->DC_38, 0xffffff);
                TextOutA(field_20->DC_38, sp.x + 2, ty + sp.y + 0x21,
                         sp.cell->line1_104, strlen(sp.cell->line1_104));
                TextOutA(field_20->DC_38, sp.x + 2, lineh_17c + ty + sp.y + 0x1d,
                         sp.cell->line2_17c, strlen(sp.cell->line2_17c));
                SelectObject(field_20->DC_38, old);
            }
        }
        field_20->ReleaseDC_45FEA0("TribePopUpHelp::draw_node");
    }
    ((TribePopUpHelp*)this)->DrawBorder_45B330();
}
#endif

// 0x45B330 — TribePopUpHelp::draw_border: style +0x18C (0 = none) picks the
// draw-area primitive like pnl_txt's 0x4BC560: 1 frame (+0x196), 2/5
// two-colour, 3/6 four-colour, 4/7 six-colour bevels from +0x190..+0x195.
// Unlock runs even when Lock fails.
MATCH_FUNC(0x45B330)
void TribePopUpHelp::DrawBorder_45B330()
{
    if (style_18c == 0)
        return;
    if (render_area_20->Lock_45FD90("TribePopUpHelp::draw_border", 1))
    {
        switch (style_18c)
        {
        case 1:
            render_area_20->FrameRect_461130(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, field_196);
            render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
            return;
        case 2:
            render_area_20->Bevel2_461590(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[5], col_190[0]);
            render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
            return;
        case 3:
            render_area_20->Bevel4_461640(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[5], col_190[4], col_190[1], col_190[0]);
            render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
            return;
        case 4:
            render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[5], col_190[4], col_190[3], col_190[2], col_190[1], col_190[0]);
            break;
        case 5:
            render_area_20->Bevel2_461590(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[0], col_190[5]);
            render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
            return;
        case 6:
            render_area_20->Bevel4_461640(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[0], col_190[1], col_190[4], col_190[5]);
            render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
            return;
        case 7:
            render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, col_190[0], col_190[1], col_190[2], col_190[3], col_190[4], col_190[5]);
            break;
        }
    }
    render_area_20->Unlock_45FE10("TribePopUpHelp::draw_border");
}

MATCH_FUNC(0x45B520)
void TribePopUpHelp::M_45B520(int a1)
{
    if (this->txt_188)
        ((Tc4BD7A0*)this->txt_188)->Other_4BD7A0(a1);
}

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x45B540 — slot +0x64 (WM_USER): message 0x17D2 closes the screen back to
// the +0x808 panel; the message goes to that panel first, else to the
// screen base handler.
MATCH_FUNC(0x45B540)
int TribeTechHelpScreen::User_45B540(unsigned msg, int a2)
{
    if (msg == 0x17d2) {
        g_panel_system_66ea48.SetCurrentPanel_49F770((char*)(panel_808)->Get_4A2060(), 0);
        g_panel_system_66ea48.DestroyPanel_49F960("One Button Tech Tree Screen");
    }
    if (panel_808) {
        int r = panel_808->User_64(msg, a2);
        if (r)
            return r;
    }
    return M_4364F0(msg, a2);
}
#undef TT4522P

#define TT4522P(r, v, id, aid, pre) \
    r = tech_80c->Find_5953D0(id); \
    if (r) { \
        pre \
        BoxCount_456360(r->field_0); \
        cr = tech_80c->Find_595380(tech_80c->M_595500(r)); \
        if (cr) { \
            v = BuildBoxes_456470(r->field_0, &count, v, r, (int)cr); \
            Add_4567F0(aid); \
        } \
    }
// 0x45B5A0 — slot +0x48 input: WM_CLOSE (0x10) during a game opens the
// "CloseProgramDialog" quit box once; else the panel base dispatcher.
MATCH_FUNC(0x45B5A0)
int TribeTechHelpScreen::Input_45B5A0(int a1, unsigned msg, unsigned a3, int a4)
{
    if (msg == 0x10 && player_814 && fde0 != 1) {
        fde0 = 1;
        YesNoBoxId_4A5E50(0xc1d, "CloseProgramDialog", 0x1c2, 0x64);
        return 1;
    }
    return TPanel::M_4A0CD0(a1, msg, a3, a4);
}
#undef TT4522P

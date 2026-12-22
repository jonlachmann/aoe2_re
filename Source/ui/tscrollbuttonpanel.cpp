// tscrollbuttonpanel.cpp: TU130 of the original link order (0x4B2C00-0x4B2D50), low confidence; name: inferred: core vt:0x622838 TScrollButtonPanel.
// Classes: vt:0x622838 nv:0x4B2C20; scroll-bar arrow button (pnl_btn derived)
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4B2C20.cpp, Source/ui/C_pnl_btn.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_pnl_btn.cpp
#include "C_pnl_btn.hpp"
#include "C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_47DA00.hpp"

extern void (__stdcall *g_61C2F4)(int a1, int a2, int a3, int a4);
extern short (__stdcall *g_61C2C0)(int a1);
extern void __cdecl sub_5F90B0(void* p);
#include "ui/T4A03B0.hpp"

#include "types/ui/C_cluster_4B2C20.h"

// C_pnl_btn_4AF0E0 — the pnl_btn constructor at 0x4AF0E0. Derives from the
// 0x621F6C base object (base ctor 0x4A0270), extends the layout from +0xF8 to
// +0x2D4, installs the pnl_btn vtable 0x6224E4 at +0 and sets +0xF2 = 3. The
// class carries the ctor address in its name so the ctor symbol is comparable.
class C_pnl_btn_4AF0E0 : public C_vt621F6C_4A0270 {
public:
    int field_f8[9];              // +0xF8
    int field_11c[9];             // +0x11C
    int field_140;                // +0x140
    int field_144;                // +0x144
    int field_148;                // +0x148 state
    int field_14c;                // +0x14C display mode
    int field_150;                // +0x150
    int field_154;                // +0x154
    void* field_158[9];           // +0x158 per-state shapes
    short field_17c[9];           // +0x17C per-state shape frame
    short pad_18e;
    int field_190;                // +0x190
    int field_194;                // +0x194
    int field_198;                // +0x198
    int field_19c;                // +0x19C
    int field_1a0;                // +0x1A0
    char* field_1a4[9];           // +0x1A4 per-state text line 1
    char* field_1c8[9];           // +0x1C8 per-state text line 2
    int field_1ec;                // +0x1EC
    int field_1f0;                // +0x1F0
    int field_1f4;                // +0x1F4
    int field_1f8;                // +0x1F8
    int field_1fc;                // +0x1FC
    short field_200;              // +0x200
    short field_202;              // +0x202
    int field_204;                // +0x204
    int field_208;                // +0x208
    short field_20c;              // +0x20C
    short pad_20e;
    int field_210;                // +0x210
    int field_214[9];             // +0x214 text colour
    int field_238[9];             // +0x238 shadow colour
    int field_25c[9];             // +0x25C highlight text colour
    int field_280[9];             // +0x280 highlight shadow colour
    int field_2a4;                // +0x2A4
    int field_2a8;                // +0x2A8
    int field_2ac;                // +0x2AC
    int field_2b0;                // +0x2B0
    int field_2b4;                // +0x2B4
    int field_2b8;                // +0x2B8 bevel style
    unsigned char field_2bc[6];   // +0x2BC bevel colours
    short pad_2c2;
    int field_2c4;                // +0x2C4
    int field_2c8;                // +0x2C8
    int field_2cc;                // +0x2CC
    unsigned char field_2d0;      // +0x2D0

    C_pnl_btn_4AF0E0();
};

// C_pnl_btn_4B2C00 — the 0x622838-vtable button constructor at 0x4B2C00. It
// runs the 0x4AF0E0 pnl_btn ctor, installs the derived vtable and stores its
// argument at the extra +0x2D4 slot. The class carries the ctor address so
// the VC6 constructor symbol is byte-comparable.
class C_pnl_btn_4B2C00 : public C_pnl_btn_4AF0E0 {
public:
    int field_2d4;                // +0x2D4
    C_pnl_btn_4B2C00(int a1);
};

// 0x4B2C50 — mouse move of the 0x622838 button (the scrollbar arrow): while
// held (+0x68), dragging onto the +0x2D4 owner's +0x100 panel releases this
// button and presses that panel; onto the +0x104 panel, it presses the +0x100
// panel at its right edge. Otherwise the base mouse-move 0x4A1830.
class C_pnl_btn_4B2C50Owner {
public:
    char pad_00[0x100];
    TPanel* field_100;        // +0x100
    TPanel* field_104;        // +0x104
};
#include "ui/C_vt622838.hpp"

// 0x4AF2E0 — ten-argument initialiser: dispatch the seven-argument base setup
// 0x4A0460, store the +0x150/+0x14C pair from a9/a7, run 0x4AF860 with a8, and
// fill nine entries through 0x4AF4B0 with a10 and zero.
#include "ui/C_pnl_btn_views.hpp"   // S4AF4B0 / S4AF3E0 / S4AF3A0 / S4AF2E0 / S4AF7D0

// sub_4AF7D0 (VA 0x4AF7D0) - member: stores three args at +0x1f4/+0x1f44/+0x1f48 then calls
// virtual slot 0x20 with 1.

// Callees of pnl_btn::draw. The draw-area methods are matched in
// Source/gfx/draw_area.cpp (Lock/Unlock/FrameRect/HLine/VLine) and
// Source/ui/C_pnl_txt.cpp (GetDC/ReleaseDC); the bevel colours are pushed as
// bytes, so the colour parameters here are unsigned char.

extern void (__stdcall *cv_61c06c)(int a1, int a2);
extern int (__stdcall *cv_61C038)(void* a1, int a2);
extern void (__stdcall *cv_61C074)(int a1, int a2);
extern void (__stdcall *cv_61C07C)(int a1, int a2);
extern void (__stdcall *cv_61C078)(int hdc, int x, int y, char* text, int len);
extern void (__stdcall *cv_61C080)(int hdc, char* text, int len, int* size);

#include <string.h>

// 0x4AF760 — build two 0x100-byte strings through 0x4A2140 for a2/a3, then hand
// them with a1 to 0x4AF620.
#include "types/ui/C_cluster_4A2140.h"

// 0x4AFAC0 — pnl_btn::draw (slot 12). Clear +0x38 and return when the +0x20
// draw area, +0x70/+0x6C gates are clear or mode +0x14C is 1. Otherwise draw
// the background (mode 5: fill +0x24 with +0xF3; else ask the parent), run
// slot 10, blit the per-state shape (modes 2,4,6,7,8,9,10), draw the one/two
// text lines with optional shadow (modes 3,4,5,10), then the bevel (modes
// 3,4,5,6,9,10; sunken when exactly one of +0x1A0/+0x204 is set) and slot 11.
// WIP (2208/2209 bytes, ~280 diff lines, all register allocation): the split
// early-out (two `field_38 = 0` exits) is what makes VC6 keep 0 in ebp.
// Remaining: (1) the original keeps that zero in ebp through the line-1 text
// null checks; ours hands ebp to cx, so cx is held in a register instead of being
// reloaded from [esp+0x1C]. (2) For line 2 the original keeps x/y in edi/ebp and
// text in [esp+0x10]; ours puts text2 in ebp, which also changes how the colour
// arms tail-merge. (3) The not-sunken case-1 VLine/HLine load f14/f18 before
// f0c/f10 (operand order). Batch 12: `cx = f1ec; if (cx == -1) cx = f14/2`
// instead of the ternaries is worse (292 vs 282 diff lines).
// logic-check 2026-12-16: imm -1 = codegen, fixed: the original inlines strlen (`or ecx,-1; repne scasb`); the `#pragma function(strlen)` after 0x4AF620 made ours call _strlen. Local `#pragma intrinsic(strlen)`: 254 -> 103
#pragma intrinsic(strlen)

#include "sim/C_cluster_520720.hpp"   // the +0x154 sound

#pragma intrinsic(strlen)

// ---- from Source/ui/C_cluster_4B2C20.cpp
// C_cluster_4B2C20 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"

// 0x4B2C40 — tail-call forwarder to 0x4AF270.
extern void sub_4AF270();


MATCH_FUNC(0x4B2C00)
C_pnl_btn_4B2C00::C_pnl_btn_4B2C00(int a1)
{
    int v = a1;
    field_00 = 0x622838;
    field_2d4 = v;
}

MATCH_FUNC(0x4B2C20)
TButtonPanel* TButtonPanel::D_4B2C20(int flags)
{
    ((C_cluster_4B2C20*)this)->Other_4b2c40();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4B2C40)
void __cdecl sub_4B2C40()
{
    sub_4AF270();
}

MATCH_FUNC(0x4B2C50)
int TScrollButtonPanel::MouseMove_4B2C50(int x, int y, int ctrl, int shift)
{
    if (mouse_captured_68 != 0)
    {
        if (owner_2d4->field_100->Contains_CC(x, y))
        {
            MouseUp_78(1, x, y, ctrl, shift);
            return owner_2d4->field_100->MouseDown_70(1, x, y, ctrl, shift);
        }
        if (owner_2d4->field_104->Contains_CC(x, y))
        {
            MouseUp_78(1, x, y, ctrl, shift);
            x = owner_2d4->field_100->GetWidth_5C07A0();
            x = x + owner_2d4->field_100->GetX_47DA00() - 1;
            return owner_2d4->field_100->MouseDown_70(1, x, y, ctrl, shift);
        }
    }
    return MouseMove_4A1830(x, y, ctrl, shift);
}

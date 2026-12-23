// tscrollbuttonpanel.cpp: TU130 of the original link order (0x4B2C00-0x4B2D50), low confidence; name: inferred: core vt:0x622838 TScrollButtonPanel.
// Classes: vt:0x622838 nv:0x4B2C20; scroll-bar arrow button (pnl_btn derived)
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4B2C20.cpp, Source/ui/C_pnl_btn.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_pnl_btn.cpp
#include "ptrint.h"
#include "C_pnl_btn.hpp"
#include "crt/win32_imports.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_47DA00.hpp"

#include "ui/T4A03B0.hpp"

#include "types/ui/C_cluster_4B2C20.h"

#include "ui/pnl_btn_tscrollbuttonpanel_shared.hpp"   // C_pnl_btn_4AF0E0

// C_pnl_btn_4B2C00 — the 0x622838-vtable button constructor at 0x4B2C00. It
// runs the 0x4AF0E0 pnl_btn ctor, installs the derived vtable and stores its
// argument at the extra +0x2D4 slot. The class carries the ctor address so
// the VC6 constructor symbol is byte-comparable.
class C_pnl_btn_4B2C00 : public C_pnl_btn_4AF0E0 {
public:
    PTRINT owner_2d4;                // +0x2D4
    C_pnl_btn_4B2C00(PTRINT a1);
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
#include "vtable.h"

// 0x4B2C40 — tail-call forwarder to 0x4AF270.
extern void sub_4AF270();

MATCH_FUNC(0x4B2C00)
C_pnl_btn_4B2C00::C_pnl_btn_4B2C00(PTRINT a1)
{
    PTRINT v = a1;
    SET_VTABLE(this, 622838);
    owner_2d4 = v;
}

MATCH_FUNC(0x4B2C20)
TButtonPanel* TButtonPanel::D_4B2C20(int flags)
{
    ((C_cluster_4B2C20*)this)->Other_4b2c40();
    if (flags & 1)
        free_5F90B0(this);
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

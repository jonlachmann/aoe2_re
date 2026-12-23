// tu_4B9D20.cpp: TU138 of the original link order (0x4B9D20-0x4B9F70), medium confidence; name: placeholder.
// Classes: vt:0x6230B0 vt:0x6231A4 nv:0x443970
// Assembled by Scripts/tu_move.py from Source/gfx/C_cluster_443970.cpp, Source/ui/C_pnl_pic.cpp, Source/ui/C_vt6230B0.cpp, Source/ui/C_vt6231A4.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt6230B0.cpp
#include "ptrint.h"
#include "C_vt6230B0.hpp"
#include "crt/crt_callees.hpp"

// Callee identities for the rectangle layout: the origin setter is the matched
// 4A0630 on the screen-options base, and the rectangle fixup is the matched
// 4B8A80 on the picture shape this object shares.
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "ui/C_pnl_pic.hpp"

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.

// 0x4B9F60 — tail-call forwarder to 0x4B9600.
#include "ui/C_pnl_scbr.hpp"

// 0x4B9D70 — install the vtable at 0x6230B0 and forward to 0x4B88A0.
#include "ui/S4B88A0.hpp"   // S4B88A0 / T4B88A0 / S4B9D70 / T4B9D70

class Td4b9d70 {
public:
    void Other_4b9d70();
};

// 0x4B9E70 — setup of the 0x1D0-byte 0x6231A4 scroll panel (ctor 0x4B9E20,
// created by TEasy_Panel::CreateScrollbar_4A57B0): record the +0x1C8/+0x1CC pair from the
// last two arguments, run the shared 0x4B88B0 initialiser with mode 1 and
// zeros in the unused slots; on success store the +0x100/+0x104 pair from
// a11/a12 and return 1. Named after the caller's view so its call binds here.
#include "ui/T4A57B0Scroll.hpp"

// ---- from Source/ui/C_pnl_pic.cpp
#include "C_pnl_pic.hpp"

#include "ui/T4A5920Ctl.hpp"

// 0x4B83D0 — release the owned +0x210/+0x214 objects when the +0x208 gate is
// set, then clear all three.
#include "ui/C_cluster_4A9AE0.hpp"   // the 0x24-byte bitmap object at +0x210
#include "ui/S4A9F20.hpp"

// 0x4A9F30 — blit the whole bitmap to dst at (x, y) through the software
// blitters: 0x445AC0 when the +0x0C detail record exists, else 0x445850.
#include "gfx/TDrawArea.hpp"

// 0x4B7FF0 — pnl_pic destructor: reinstall the 0x622D6C vtable, release the
// owned picture objects (0x4B83D0) and let the panel-base destructor 0x4A03B0
// finish. Like 0x4A2C00 the vtable store must be compiler-emitted (before the
// EH state = 0 store), so under VC6 the dtor uses a local vptr-carrying base
// (B4B7FF0, dtor = 0x4A03B0); natively the raw-store form is kept.
#ifndef MATCHED_NATIVE
#else
#include "ui/T4A03B0.hpp"
#endif

// ---- from Source/gfx/C_cluster_443970.cpp
#include "gfx/C_cluster_443970.hpp"

// 0x4B9E20 — run the base initializer, install the vtable, and return this.

// 0x5C5330 — constructor of the 0x62C7CC main view (a TRIBE_Main_View game view):
// base ctor 0x5DEF00 (EH-protected), vtable 0x62C7CC, then the 0x5C53B0 reset.

// ---- from Source/ui/C_vt6231A4.cpp
// C_vt6231A4 — panel class with vtable 0x6231A4 (61 slots): deleting dtor
// 0x4B9E40 (slot 0) and dtor body 0x4B9E60 (reinstalls the vtable, then the
// base dtor 0x4B9D70 in ui/C_vt6230B0.cpp's run).
#include "Function.hpp"
#include "C_vt6231A4.hpp"

#include "ui/C_vt6231A4.hpp"

// 0x4B9E60 — install the vtable at 0x6231A4 and forward to 0x4B9D70.
#include "ui/S4B88A0.hpp"   // S4B88A0 / T4B88A0 / S4B9D70 / T4B9D70
#include "vtable.h"

MATCH_FUNC(0x4B9D20)
C_vt6230B0* C_vt6230B0::Init_4B9D20()
{
    this->Init_4B8730();
    field_1c8 = 1;
    field_1cc = 0;
    SET_VTABLE(this, 6230B0);
    return this;
}

MATCH_FUNC(0x4B9D50)
C_vt6230B0* C_vt6230B0::D_4B9D50(int flags)
{
    ((Td4b9d70*)this)->Other_4b9d70();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4B9D70)
void S4B9D70::M_4B9D70()
{
    SET_VTABLE(this, 6230B0);
    ((T4B88A0*)this)->Other_4B88A0();
}

// 0x4B9D80 — setter forwarding 14 arguments to 0x4B88B0: record the +0x1C8/
// +0x1CC pair from the last two arguments, forward the rest with five zeros
// inserted at positions 8, 9, 11, 13 and 15; on success store the +0x100/
// +0x104 pair from the middle arguments and return 1, otherwise return 0.
MATCH_FUNC(0x4B9D80)
int C_vt6230B0::Setup14_4B9D80(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6,
                        PTRINT a7, PTRINT a8, int a9, int a10, int a11, int a12,
                        int a13, int a14)
{
    field_1c8 = a13;
    field_1cc = a14;
    if (Setup_4B88B0(a1, a2, a3, a4, a5, a6, a7, 0, 0, a8, 0, a9, 0, a10, 0) == 0)
        return 0;
    lineStep_100 = a11;
    pageStep_104 = a12;
    return 1;
}

MATCH_FUNC(0x4B9E00)
void C_vt6230B0::SetPos_4B9E00(int a1, int a2, int a3, int a4)
{
    this->Layout_4B8910(a1, a2, a3, a4);
}

MATCH_FUNC(0x4B9E20)
C_vt6231A4* C_vt6231A4::Ctor_4B9E20()
{
    Init_4B9D20();
    SET_VTABLE(this, 6231A4);
    return this;
}

MATCH_FUNC(0x4B9E40)
C_vt6231A4* C_vt6231A4::D_4B9E40(int flags)
{
    (this)->Dtor_4B9E60();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4B9E60)
void C_vt6231A4::Dtor_4B9E60()
{
    SET_VTABLE(this, 6231A4);
    ((T4B9D70*)this)->Other_4B9D70();
}

MATCH_FUNC(0x4B9E70)
int T4A57B0Scroll::Setup_4B9E70(void* a1, PTRINT a2, int x, int y, int w, int h,
                                PTRINT a7, PTRINT a8, int a9, int a10, int a11,
                                int a12, int a13, int a14)
{
    field_1c8 = a13;
    field_1cc = a14;
    if (((TScrollBarPanel*)this)->Setup_4B88B0((PTRINT)a1, a2, x, y, w, h, a7, 0, 0, a8, 0,
                                     a9, 0, a10, 1) == 0)
        return 0;
    ((TScrollBarPanel*)this)->lineStep_100 = a11;
    ((TScrollBarPanel*)this)->pageStep_104 = a12;
    return 1;
}

// 0x4B9EF0 — slot +0x0C: the base rectangle layout 0x4B8910, then pin the
// +0x168..+0x180 x range and the +0x138..+0x140 block to the new left/width
// and refresh through 0x4B8A80.
MATCH_FUNC(0x4B9EF0)
void C_vt6231A4::SetPos_4B9EF0(int a1, int a2, int a3, int a4)
{
    Layout_4B8910(a1, a2, a3, a4);
    upRect_168[0] = x_0c;
    upRect_168[2] = x_0c;
    int r = width_14 + x_0c - 1;
    downRect_178[0] = r;
    downRect_178[2] = r;
    thumbMinX_13c = x_0c + 1;
    thumbMaxX_140 = r - height_18 + 2;
    thumbX_138 = x_0c + 1;
    UpdateGeometry_4B8A80();
}

MATCH_FUNC(0x4B9F60)
void C_vt6230B0::Draw_4B9F60()
{
    ((TScrollBarPanel*)this)->DrawAll_4B9600();
}

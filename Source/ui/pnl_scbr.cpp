// pnl_scbr.cpp: TU136 of the original link order (0x4B8730-0x4B9B30), low confidence; name: stem.
// Classes: vt:0x622E60 nv:0x4B8B20 nv:0x4B9780; pnl_scbr (view)
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4B8B20.cpp, Source/ui/C_pnl_pic.cpp, Source/ui/C_pnl_scbr.cpp, Source/ui/C_vt622F54.cpp, Source/ui/C_vt6230B0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_pnl_scbr.cpp
#include "C_pnl_scbr.hpp"
#include "ui/T51E7F0Entry.hpp"

extern int (__stdcall *g_61C3C8)();   // timeGetTime

// 0x4B8730 — scrollbar constructor: run the base 0x4A0270 init, clear the
// +0xF8..+0x15C state (intervals +0x160 = 100, +0x164 = 250 ms), set mode
// +0x1BC = 1, install vtable 0x622E60 with panel kind 5 at +0xF2, and empty the
// five rectangles at +0x168..+0x1A8 through SetRect.
extern "C" __declspec(dllimport) int __stdcall SetRect(void* rc, int l, int t, int r, int b);

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
#include "ui/T4A03B0.hpp"
#include "ui/S4B88A0.hpp"   // S4B88A0 / T4B88A0 / S4B9D70 / T4B9D70

class Td4b88a0 {
public:
    void Other_4b88a0();
};

// 0x4B8FA0 — mouse move: on a pressed arrow/page part (+0x148 1,2,4,5)
// re-arm the auto-repeat when the pointer is back over it (first step at
// once) or drop it when it left; on the thumb (3) drag it along the
// orientation axis, clamped to its track, map it to a position (0x4B93B0
// case 4) and keep the grab point; record the pointer while pressed.
#include "ui/C_pnl_pic.hpp"   // 0x4B8A80 (thumb placement, filed under TPicturePanel)

#define R168 ((int*)upRect_168)
#define R178 ((int*)downRect_178)
#define R188 ((int*)thumbRect_188)

// 0x4B99C0 — draw frame +0x110 of the +0x10C shape at the panel origin.
#undef R168
#undef R178
#undef R188

#undef R168
#undef R178
#undef R188

// ---- from Source/ui/C_pnl_pic.cpp
#include "C_pnl_pic.hpp"

class T4B81C0Bitmap {
public:
    int field_00;
    char pad_04[0x24 - 0x04];
    T4B81C0Bitmap(char* name, int a2, int a3, int a4, int a5);
    ~T4B81C0Bitmap();
};

// 0x244-byte picture/value control built by TEasy_Panel::M_4A5920/M_4A5A60
// (ctor 0x4B7F20; the TPicturePanel layout). Named after the caller's view in
// ui/C_TRIBE_Screen_Options.cpp so those calls bind to these bodies.
class T4A5920Shape {
public:
    char Size_51EB40(int frame, int* w, int* h);   // 0x51EB40 frame size
};
#include "ui/T4A5920Ctl.hpp"

// 0x4B83D0 — release the owned +0x210/+0x214 objects when the +0x208 gate is
// set, then clear all three.
#include "ui/C_cluster_4A9AE0.hpp"   // the 0x24-byte bitmap object at +0x210
#include "ui/S4A9F20.hpp"

// 0x4A9F30 — blit the whole bitmap to dst at (x, y) through the software
// blitters: 0x445AC0 when the +0x0C detail record exists, else 0x445850.
#include "gfx/TDrawArea.hpp"

// 0x4B8580 — pnl_pic::draw: with a draw area, visible and active, pre-draw
// (slot +0x28), load the picture on demand (0x4B81C0), lock the area, paint
// the background (+0x23C mode 0: the +0x238 shape or the parent's background;
// mode 1: fill with colour +0x23D), then the picture at +0x230/+0x234 by its
// +0x20C kind (0 bitmap, 1 SLP frame +0x218, 2 sprite +0x240); unlock, drop
// an on-demand picture again (0x4B83D0) and post-draw (slot +0x2C).
class T4B8580Sprite {
public:
    int Draw_525D20(int frame, int a2, int x1, int y1, int x0, int y0, int pal,
                    TDrawArea* area, int a9);
};

// 0x4B7FF0 — pnl_pic destructor: reinstall the 0x622D6C vtable, release the
// owned picture objects (0x4B83D0) and let the panel-base destructor 0x4A03B0
// finish. Like 0x4A2C00 the vtable store must be compiler-emitted (before the
// EH state = 0 store), so under VC6 the dtor uses a local vptr-carrying base
// (B4B7FF0, dtor = 0x4A03B0); natively the raw-store form is kept.
#ifndef MATCHED_NATIVE
class B4B7FF0 {
public:
    virtual void vslot_00(int a1);
    ~B4B7FF0();                    // 0x4A03B0
};
class C_pnl_pic_4B7FF0 : public B4B7FF0 {
public:
    virtual void vslot_00(int a1);
    ~C_pnl_pic_4B7FF0();
};
#else
#include "ui/T4A03B0.hpp"
class C_pnl_pic_4B7FF0 {
public:
    ~C_pnl_pic_4B7FF0();
};
#endif
class Td4b7ff0 {
public:
    void Other_4b7ff0();
};

// ---- from Source/ui/C_vt6230B0.cpp
#include "C_vt6230B0.hpp"

// Callee identities for the rectangle layout: the origin setter is the matched
// 4A0630 on the screen-options base, and the rectangle fixup is the matched
// 4B8A80 on the picture shape this object shares.
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "ui/C_pnl_pic.hpp"

// 0x4B9F60 — tail-call forwarder to 0x4B9600.
extern void sub_4B9600();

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

// ---- from Source/ui/C_cluster_4B8B20.cpp
#include "C_cluster_4B8B20.hpp"

// ---- from Source/ui/C_vt622F54.cpp
// TScreenPanel — panel_ez screen base with vtable 0x622F54 (87 slots): ctor
// 0x4B9B30 runs the panel_ez ctor 0x4A2370 and installs the vtable, dtor body
// 0x4B9B50 reinstalls it and runs the panel_ez dtor 0x4A2C00, deleting dtor
// 0x4B9B10 (slot 0). The remaining bodies 0x4B9B60..0x4B9BB0 sit in the same
// address run; 0x4B9B90/0x4B9BA0/0x4B9BB0 are slots that many later screens
// inherit (0x4B9BB0 is slot 52, the fading set-active override).
#include "Function.hpp"
#include "C_vt622F54.hpp"
#include "ui/C_vt622060.hpp"   // panel_ez TEasy_Panel (0x4B9B60 forwards to M_4A23E0)

class Td4b9b50 {
public:
    void Other_4b9b50();
};

// 0x4B9B30 — construct via helper then install vtable 0x622F54.
extern char g_vt_622F54;
class Tc4A2370 {
public:
    void Other_4A2370(int a1);
};

class T4A2C00 {
public:
    void Other_4A2C00();
};

// 0x4B9B90 — tail-call forwarder to 0x4A2F40.
extern void sub_4A2F40();

// 0x4B9BA0 — run the cleanup helper and report success.
#include "ui/C_TribePopUpHelp.hpp"   // folded: T4A1160, T4A1440

// 0x4B9BB0 — panel_ez (vtable 0x622F54) slot 52 (+0xD0), the set-active
// override around the base 0x4A5C10. When the panel is not the current
// g_screen_panel_73e350 one, a1 is set and the +0x20 draw area's surface is in mode
// +0x3D == 2 (or +0x3C == 1), fade it out first: snapshot the palette (the
// +0x210 HPALETTE through GetPaletteEntries, else the area's own 0x461C70
// copy), 0x422FF0(black, 0.13) then clear (0x460180) and release (0x45EF10).
// After the base call, fade back in: 0x422FF0(mode 2 with the snapshot),
// redraw through slot +0x54, 0x422FF0(mode 1), release, 0x422FF0(mode 2, 0.13).
// Finally, when a1 differs from the old +0x78 and +0x78 is now set, record
// this panel in g_screen_panel_73e350. Locals are written colour-first, then the
// not-current flag, then the old +0x78 (that order fixes the prologue).
// Guest-only: GetPaletteEntries is a GDI32 import.
#ifndef MATCHED_NATIVE
#include "gfx/PaletteEntry.hpp"   // folded: T45F5C0Entry, TPalEntry446840, DAPalEntry, PalEntry422FF0, T4B9BB0Rgb, TPalEntry44, TPalEntry49
class T4B9BB0Surf {
public:
    char pad_00[0x3c];
    unsigned char field_3c;       // +0x3C
    unsigned char field_3d;       // +0x3D
    void Present_45EF10(int a1);
};
class T4B9BB0Area {
public:
    T4B9BB0Surf* field_0;         // +0x00
    void CopyPalette_461C70(void* dest);
    void Fill_460180(int a1, int a2);
};
extern void __cdecl sub_422FF0(T4B9BB0Area* area, PaletteEntry c, float f, int mode, void* pal, int a6, int a7);
extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(void* pal, unsigned int start, unsigned int n, void* out);
class TScreenPanel;
extern TScreenPanel* g_screen_panel_73e350;
#endif


MATCH_FUNC(0x4B8730)
TScrollBarPanel* TScrollBarPanel::Init_4B8730()
{
    this->Hook_4A0270();
    target_f8 = 0;
    range_fc = 0;
    lineStep_100 = 0;
    pageStep_104 = 0;
    position_108 = 0;
    shape_10c = 0;
    bgFrame_110 = 0;
    field_114 = 0;
    field_118 = 0;
    field_11c = 0;
    field_120 = 0;
    field_124 = 0;
    thumbY_128 = 0;
    thumbMinY_12c = 0;
    thumbMaxY_130 = 0;
    grabY_134 = 0;
    thumbX_138 = 0;
    thumbMinX_13c = 0;
    thumbMaxX_140 = 0;
    grabX_144 = 0;
    pressedPart_148 = 0;
    autoRepeat_14c = 0;
    lastX_150 = 0;
    lastY_154 = 0;
    tickMode_158 = 0;
    lastTick_15c = 0;
    firstDelay_160 = 100;
    repeatDelay_164 = 250;
    orientation_1b8 = 0;
    bevelStyle_1bc = 1;
    bevelColor0_1c0 = 0;
    bevelColor1_1c1 = 0;
    bevelColor2_1c2 = 0;
    bevelColor3_1c3 = 0;
    bevelColor4_1c4 = 0;
    bevelColor5_1c5 = 0;
    *(int*)this = 0x622E60;
    panel_type_f2 = 5;
    move_tolerance_c4 = 0;
    SetRect(upRect_168, 0, 0, 0, 0);
    SetRect(downRect_178, 0, 0, 0, 0);
    SetRect(thumbRect_188, 0, 0, 0, 0);
    SetRect(pageUpRect_198, 0, 0, 0, 0);
    SetRect(pageDownRect_1a8, 0, 0, 0, 0);
    return this;
}

MATCH_FUNC(0x4B8880)
TScrollBarPanel* TScrollBarPanel::D_4B8880(int flags)
{
    ((Td4b88a0*)this)->Other_4b88a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4B88A0)
void S4B88A0::M_4B88A0()
{
    *(void**)this = (void*)0x622E60;
    ((T4A03B0*)this)->Other_4A03B0();
}

// 0x4B88B0 — configure the display geometry: the +0x1B8 mode, the +0x120/
// +0x124 slot pair, the +0xF8/+0xFC range pair, then dispatch the seven
// plus-zero arguments to the +0x00 base initialiser 0x4A0460.
MATCH_FUNC(0x4B88B0)
int TPicturePanel::Setup_4B88B0(int a1, int a2, int a3, int a4, int a5, int a6,
                        int a7, int a8, int a9, int a10, int a11, int a12,
                        int a13, int a14, int a15)
{
    field_1b8 = a15;
    field_120 = a11;
    field_124 = a12;
    fileName_f8 = a13;
    field_fc = a14;
    Setup_4A0460(a1, a2, a3, a4, a5, a6, 0);
    return 1;
}

// 0x4B8910 — recompute the scrollbar rectangles after forwarding the four
// origin/size words to 4A0630. Mode +0x1B8 == 1 lays the vertical arrangement
// (origin +0x10/+0x18, extent +0x0C/+0x14) across +0x128..+0x1B4; any other mode
// lays the horizontal arrangement, then runs the matched 4B8A80 (void: the
// original tail-calls it in both branches and returns nothing). The statement
// order inside each branch was found by search against VC6's scheduler.
MATCH_FUNC(0x4B8910)
void C_vt6230B0::Layout_4B8910(int a2, int a3, int a4, int a5)
{
    ((TRIBE_Screen_Options*)this)->SetPosSize_4A0630(a2, a3, a4, a5);
    if (field_1b8 == 1)
    {
        int v6 = y_10;
        int v8 = v6 + 2;
        int v7 = height_18;
        int v9 = v7 + v6 - 5;
        int v10 = x_0c;
        int v12 = v10 + 2;
        field_174 = v9;
        int v11 = width_14 - v7;
        field_168 = v12;
        int v13 = v10 + v11 + 2;
        int v14 = v12 + v7 - 5;
        field_16c = v8;
        field_170 = v14;
        field_178 = v13;
        field_184 = v9;
        field_17c = v8;
        field_180 = v13 + v7 - 5;
        field_194 = v9;
        field_1a4 = v9;
        field_1b4 = v9;
        field_18c = v8;
        field_19c = v8;
        field_1ac = v8;
        field_13c = v14 + 1;
        field_140 = v13 - v7 + 4;
        field_138 = v14 + 1;
    }
    else
    {
        int v17 = y_10;
        int v19 = x_0c + 2;
        field_168 = v19;
        int v20 = v17 + 2;
        int v16 = width_14;
        int v23 = v16 + v19 - 5;
        field_16c = v20;
        int v18 = height_18 - v16;
        field_170 = v23;
        field_178 = v19;
        int v21 = v17 + v18 + 2;
        int v22 = v16 + v20 - 5;
        field_188 = v19;
        field_174 = v22;
        field_180 = v23;
        field_17c = v21;
        field_184 = v21 + v16 - 5;
        field_198 = v19;
        field_1a8 = v19;
        field_190 = v23;
        field_1a0 = v23;
        field_1b0 = v23;
        field_12c = v22 + 1;
        field_128 = v22 + 1;
        field_130 = v21 - v16 + 4;
    }
    FixPictureRects_4B8A80();
}

// 0x4B8A80 — recompute the display geometry slots from the current +0x1B8 mode
// (1 uses +0x138/+0x18/+0x170/+0x178, otherwise +0x128/+0x14/+0x174/+0x17C).
MATCH_FUNC(0x4B8A80)
void TPicturePanel::UpdateGeometry_4B8A80()
{
    if (field_1b8 == 1)
    {
        field_188 = field_138;
        field_190 = height_18 + field_138 - 5;
        field_198 = field_170 + 1;
        field_1a0 = field_138 - 1;
        field_1a8 = field_190 + 1;
        field_1b0 = field_178 - 1;
        return;
    }
    field_18c = field_128;
    field_194 = width_14 + field_128 - 5;
    field_19c = field_174 + 1;
    field_1a4 = field_128 - 1;
    field_1ac = field_194 + 1;
    field_1b4 = field_17c - 1;
}

// 0x4B8B20 — one-argument position setter. Store the input at +0x108, then:
// when +0x1B8 is 1, scale the primary position +0x138 by a1 when +0xFC > 0
// (element extent +0x124 / 2 plus the +0x140/+0x13C span, multiplied by a1,
// divided by +0xFC, added to +0x13C) and clamp it into [+0x13C, +0x140];
// otherwise, when +0xFC > 0, use +0x130 directly if a1 is +0xFC-1, else scale
// +0x128 the same way with the +0x130/+0x12C span, and clamp it into
// [+0x12C, +0x130]. Finally run 0x4B8A80 and dispatch slot 8 (+0x20) with 1.
MATCH_FUNC(0x4B8B20)
void C_cluster_4B8B20::SetPos_4B8B20(int a1)
{
    position_108 = a1;
    if (orientation_1b8 == 1)
    {
        if (range_fc > 0)
        {
            thumbX_138 = (thumbSize_124 / 2 + thumbMaxX_140 - thumbMinX_13c) * a1 /
                        range_fc + thumbMinX_13c;
        }
        if (thumbX_138 < thumbMinX_13c)
            thumbX_138 = thumbMinX_13c;
        else if (thumbX_138 > thumbMaxX_140)
            thumbX_138 = thumbMaxX_140;
    }
    else
    {
        if (range_fc > 0)
        {
            if (a1 == range_fc - 1)
                thumbY_128 = thumbMaxY_130;
            else
                thumbY_128 = (thumbSize_124 / 2 + thumbMaxY_130 - thumbMinY_12c) * a1 /
                            range_fc + thumbMinY_12c;
        }
        if (thumbY_128 < thumbMinY_12c)
            thumbY_128 = thumbMinY_12c;
        else if (thumbY_128 > thumbMaxY_130)
            thumbY_128 = thumbMaxY_130;
    }
    UpdateGeometry_4B8A80();
    SetRedraw_20(1);
}

MATCH_FUNC(0x4B8C10)
void C_cluster_4B8B20::SetRange_4B8C10(int a1, int a2)
{
    range_fc = a1;
    this->SetPos_4B8B20(a2);
}

// S4B8C30: ui/C_cluster_4B8B20.hpp
MATCH_FUNC(0x4B8C30)
void S4B8C30::SetFrames_4B8C30(int a, int b, int c, int d, int e)
{
    *(int*)((char*)this + 0x10c) = a;
    *(int*)((char*)this + 0x110) = b;
    *(int*)((char*)this + 0x114) = c;
    *(int*)((char*)this + 0x118) = d;
    *(int*)((char*)this + 0x11c) = e;
}

MATCH_FUNC(0x4B8C70)
void C_cluster_4B8B20::SetBevel_4B8C70(int a, unsigned char b, unsigned char c,
                          unsigned char d, unsigned char e, unsigned char f,
                          unsigned char g)
{
    *(int*)((char*)this + 0x1bc) = a;
    *(unsigned char*)((char*)this + 0x1c0) = b;
    *(unsigned char*)((char*)this + 0x1c1) = c;
    *(unsigned char*)((char*)this + 0x1c2) = d;
    *(unsigned char*)((char*)this + 0x1c3) = e;
    *(unsigned char*)((char*)this + 0x1c4) = f;
    *(unsigned char*)((char*)this + 0x1c5) = g;
}

// 0x4B8CC0 — slot +0x4C scrollbar tick dispatcher. Read the +0x158 mode:
// mode 1 jumps to the one-shot handler at the end; any other mode but 2
// returns 0. In mode 2, bail when +0x14C is clear, then compare the tick delta
// since +0x15C against +0x160 (unsigned) and store the new tick. Switch on
// (+0x148 - 1): case 0 and 1 run the 0x4B93B0 service with (0,0)/(1,0); case 3
// maps the +0x198 rectangle (M_4A1D50(+0x150,+0x154,&+0x198)) and runs
// 0x4B93B0(2,0) on success, else clears +0x14C/+0x158 and dispatches slot 8;
// case 4 does the same for +0x1A8 with 0x4B93B0(3,0). All cases return 0; the
// mode-1 handler compares the delta since +0x15C against +0x164, sets mode 2
// and +0x15C = tick - +0x160, then falls into the shared return.
MATCH_FUNC(0x4B8CC0)
int TScrollBarPanel::Tick_4B8CC0()
{
    int state = tickMode_158;
    switch (state)
    {
    case 2:
        {
            int z = 0;
            if (autoRepeat_14c == 0)
                break;
            int t = g_61C3C8();
            if ((unsigned int)(t - lastTick_15c) < (unsigned int)firstDelay_160)
                break;
            lastTick_15c = t;
            switch (pressedPart_148 - 1)
            {
            case 0:
                Scroll_4B93B0(z, z);
                return 0;
            case 1:
                Scroll_4B93B0(1, z);
                return 0;
            case 3:
                if (M_4A1D50(lastX_150, lastY_154, pageUpRect_198) == 0)
                {
                    autoRepeat_14c = z;
                    tickMode_158 = (unsigned char)z;
                    SetRedraw_20(1);
                }
                else
                    Scroll_4B93B0(2, z);
                return 0;
            case 4:
                if (M_4A1D50(lastX_150, lastY_154, pageDownRect_1a8) == 0)
                {
                    autoRepeat_14c = z;
                    tickMode_158 = (unsigned char)z;
                    SetRedraw_20(1);
                }
                else
                    Scroll_4B93B0(3, z);
                return 0;
            }
        }
        break;
    case 1:
        {
            int t = g_61C3C8();
            if ((unsigned int)(t - lastTick_15c) < (unsigned int)repeatDelay_164)
                break;
            int span = firstDelay_160;
            tickMode_158 = 2;
            lastTick_15c = t - span;
        }
        break;
    }
    return 0;
}

// 0x4B8E20 — mouse down: capture, hit-test the up/down arrows (step 0/1),
// the thumb (remember the grab offset along the orientation axis) and the
// page areas before/after it (page 2/3); on a hit, focus the target panel,
// record the point and arm the auto-repeat.
MATCH_FUNC(0x4B8E20)
int TScrollBarPanel::MouseDown_4B8E20(int x, int y, int ctrl, int shift)
{
    CaptureMouse_4A1C70();
    if (M_4A1D50(x, y, upRect_168))
    {
        pressedPart_148 = 1;
        autoRepeat_14c = 1;
        Scroll_4B93B0(0, 0);
    }
    else if (M_4A1D50(x, y, downRect_178))
    {
        pressedPart_148 = 2;
        autoRepeat_14c = 1;
        Scroll_4B93B0(1, 0);
    }
    else if (M_4A1D50(x, y, thumbRect_188))
    {
        pressedPart_148 = 3;
        if (orientation_1b8 == 1)
            grabX_144 = x - thumbX_138;
        else
            grabY_134 = y - thumbY_128;
    }
    else if (M_4A1D50(x, y, pageUpRect_198))
    {
        pressedPart_148 = 4;
        autoRepeat_14c = 1;
        Scroll_4B93B0(2, 0);
    }
    else if (M_4A1D50(x, y, pageDownRect_1a8))
    {
        pressedPart_148 = 5;
        autoRepeat_14c = 1;
        Scroll_4B93B0(3, 0);
    }
    else
        pressedPart_148 = 0;
    if (pressedPart_148)
    {
        TPanel* target = (TPanel*)target_f8;
        if (target && target->tab_stop_74 && target->parent_40)
            target->parent_40->SetCurrChild_4A1DD0(target);
        lastX_150 = x;
        lastY_154 = y;
        tickMode_158 = 1;
        lastTick_15c = g_61C3C8();
        SetRedraw_20(1);
    }
    return 0;
}

// WIP: x/y register swap only: the original keeps x in ebp and y in ebx (ours
// the reverse; ralog: y's tie 333 > x's 332 at equal prio -21, so y is coloured
// first and takes ebp). The original also has a dead `if (d > 0) mov ecx,[+0x13C]`
// (resp. +0x12C) before the thumb tests; a plain C form is optimised away, so the
// volatile read stands in for it (natural form: 111 diff lines, this: 47).
// Tried: condition order/nesting, ternary/unused locals, end-store order,
// if (orientation != 1) arm order, compare spelling, permute.py (10 rounds).
// 2026-12-17 prio hits: y vs x tie only (-21, tie 333/332 from the right-to-left pushes of M_4A1D50(x, y));
// end store order and guided_search --prio (29 compiles) move neither. Note the volatile dead load above.
// wave 3 2026-12-21 (blk 35 -> 8): without the x arm's volatile read (y arm keeps it) x/y get the
// original's ebp/ebx; volatile in both arms 35, in neither 50, plain `if (d > 0) thumbMinX_13c;`,
// `lim = thumbMinX_13c` forms are all dropped by C2 (8). Left: only the x arm's dead `mov ecx,[+0x13C]`.
WIP_FUNC(0x4B8FA0)
int TScrollBarPanel::MouseMove_4B8FA0(int x, int y, int ctrl, int shift)
{
    switch (pressedPart_148)
    {
    case 1:
        if (M_4A1D50(x, y, upRect_168))
        {
            if (!autoRepeat_14c)
            {
                autoRepeat_14c = 1;
                tickMode_158 = 2;
                lastTick_15c = g_61C3C8();
                Scroll_4B93B0(0, 0);
                SetRedraw_20(1);
            }
        }
        else if (autoRepeat_14c)
        {
            autoRepeat_14c = 0;
            tickMode_158 = 0;
            SetRedraw_20(1);
        }
        break;
    case 2:
        if (M_4A1D50(x, y, downRect_178))
        {
            if (!autoRepeat_14c)
            {
                autoRepeat_14c = 1;
                tickMode_158 = 2;
                lastTick_15c = g_61C3C8();
                Scroll_4B93B0(1, 0);
                SetRedraw_20(1);
            }
        }
        else if (autoRepeat_14c)
        {
            autoRepeat_14c = 0;
            tickMode_158 = 0;
            SetRedraw_20(1);
        }
        break;
    case 4:
        if (M_4A1D50(x, y, pageUpRect_198))
        {
            if (!autoRepeat_14c)
            {
                autoRepeat_14c = 1;
                tickMode_158 = 2;
                lastTick_15c = g_61C3C8();
                Scroll_4B93B0(2, 0);
                SetRedraw_20(1);
            }
        }
        else if (autoRepeat_14c)
        {
            autoRepeat_14c = 0;
            tickMode_158 = 0;
            SetRedraw_20(1);
        }
        break;
    case 5:
        if (M_4A1D50(x, y, pageDownRect_1a8))
        {
            if (!autoRepeat_14c)
            {
                autoRepeat_14c = 1;
                tickMode_158 = 2;
                lastTick_15c = g_61C3C8();
                Scroll_4B93B0(3, 0);
                SetRedraw_20(1);
            }
        }
        else if (autoRepeat_14c)
        {
            autoRepeat_14c = 0;
            tickMode_158 = 0;
            SetRedraw_20(1);
        }
        break;
    case 3:
        if (orientation_1b8 == 1)
        {
            int d = x - lastX_150;
            if (thumbX_138 == thumbMinX_13c && d > 0 && x < grabX_144 + thumbX_138)
                break;
            if (thumbX_138 == thumbMaxX_140 && d < 0 && x >= grabX_144 + thumbX_138)
                break;
            if (d == 0)
                break;
            thumbX_138 = d + thumbX_138;
            if (thumbX_138 < thumbMinX_13c)
                thumbX_138 = thumbMinX_13c;
            else if (thumbX_138 > thumbMaxX_140)
                thumbX_138 = thumbMaxX_140;
            ((TPicturePanel*)this)->UpdateGeometry_4B8A80();
            SetRedraw_20(1);
            int v;
            if (thumbMinX_13c == thumbMaxX_140)
                v = 0;
            else
            {
                v = (thumbX_138 - thumbMinX_13c) * range_fc / (thumbMaxX_140 - thumbMinX_13c);
                if (v < 0)
                    v = 0;
                else if (v > range_fc - 1)
                    v = range_fc - 1;
            }
            int before = thumbX_138;
            Scroll_4B93B0(4, v);
            x += thumbX_138 - before;
        }
        else
        {
            int d = y - lastY_154;
            if (d > 0)
                *(volatile int*)&thumbMinY_12c;
            if (thumbY_128 == thumbMinY_12c && d > 0 && y < grabY_134 + thumbY_128)
                break;
            if (thumbY_128 == thumbMaxY_130 && d < 0 && y >= grabY_134 + thumbY_128)
                break;
            if (d == 0)
                break;
            thumbY_128 = d + thumbY_128;
            if (thumbY_128 < thumbMinY_12c)
                thumbY_128 = thumbMinY_12c;
            else if (thumbY_128 > thumbMaxY_130)
                thumbY_128 = thumbMaxY_130;
            ((TPicturePanel*)this)->UpdateGeometry_4B8A80();
            SetRedraw_20(1);
            int v;
            if (thumbMinY_12c == thumbMaxY_130)
                v = 0;
            else
            {
                v = (thumbY_128 - thumbMinY_12c) * range_fc / (thumbMaxY_130 - thumbMinY_12c);
                if (v < 0)
                    v = 0;
                else if (v > range_fc - 1)
                    v = range_fc - 1;
            }
            int before = thumbY_128;
            Scroll_4B93B0(4, v);
            y += thumbY_128 - before;
        }
        break;
    }
    if (pressedPart_148)
    {
        lastX_150 = x;
        lastY_154 = y;
    }
    return 0;
}

#define R168 ((int*)upRect_168)
#define R178 ((int*)downRect_178)
#define R188 ((int*)thumbRect_188)
// 0x4B9360 — mouse up: tell the parent the final position (code 5), drop
// capture, clear the pressed part and auto-repeat, redraw.
MATCH_FUNC(0x4B9360)
int TScrollBarPanel::MouseUp_4B9360(int x, int y, int ctrl, int shift)
{
    if (parent_40)
        parent_40->Notify_C4(this, 5, position_108, 0);
    Hook_4A1CD0();
    pressedPart_148 = 0;
    tickMode_158 = 0;
    autoRepeat_14c = 0;
    SetRedraw_20(1);
    return 0;
}
#undef R168
#undef R178
#undef R188

#define R168 ((int*)upRect_168)
#define R178 ((int*)downRect_178)
#define R188 ((int*)thumbRect_188)
// 0x4B93B0 — scroll: forward to the target panel (+0xF8) when there is one;
// else step (0/1 by +0x100, 2/3 by the page +0x104) or jump (4) the position,
// clamp it to 0..+0xFC-1 and on change move the thumb (0x4B8B20) and notify
// the parent (code 4).
MATCH_FUNC(0x4B93B0)
void TScrollBarPanel::Scroll_4B93B0(int a1, int a2)
{
    if (target_f8)
    {
        ((TPanel*)target_f8)->Notify_C4(this, a1, a2, 0);
        return;
    }
    int v = position_108;
    switch (a1)
    {
    case 0:
        v -= lineStep_100;
        break;
    case 1:
        v += lineStep_100;
        break;
    case 2:
        v -= pageStep_104;
        break;
    case 3:
        v += pageStep_104;
        break;
    case 4:
        v = a2;
        break;
    default:
        return;
    }
    if (v < 0)
        v = 0;
    else if (v > range_fc - 1)
        v = range_fc - 1;
    if (v != position_108)
    {
        SetPos_4B8B20(v);
        if (parent_40)
            parent_40->Notify_C4(this, 4, v, 0);
    }
}
#undef R168
#undef R178
#undef R188

#define R168 ((int*)upRect_168)
#define R178 ((int*)downRect_178)
#define R188 ((int*)thumbRect_188)
// 0x4B9470 — draw the scrollbar: clear +0x38; when it has a draw area and is
// visible and active, pre-draw (slot +0x28), lock the area, draw the
// background frame (0x4B99C0) and the +0x90 bevel, then the two arrow
// rectangles (+0x168 / +0x178, pressed when +0x148 names them and +0x14C is
// set) and the thumb (+0x188) with their frames +0x114/+0x118/+0x11C and
// bevels (0x4B9780); unlock and post-draw (slot +0x2C).
MATCH_FUNC(0x4B9470)
void TScrollBarPanel::Draw_4B9470()
{
    need_redraw_38 = 0;
    if (render_area_20 && visible_70 && active_6c)
    {
        BeginDraw_28(0);
        if (render_area_20->Lock_45FD90(0x6537d0, 1))
        {
            DrawFrame_4B99C0();
            BevelRect_4B9780(0, 1, &rect_l_90);
            if (R168[1] != R168[3] && R168[0] != R168[2])
            {
                DrawArrow_4B9A20(field_114, (pressedPart_148 == 1 && autoRepeat_14c) ? 1 : 0, R168);
                BevelRect_4B9780(1, (pressedPart_148 == 1 && autoRepeat_14c) ? 1 : 0, R168);
            }
            if (R178[1] != R178[3] && R178[0] != R178[2])
            {
                DrawArrow_4B9A20(field_118, (pressedPart_148 == 2 && autoRepeat_14c) ? 1 : 0, R178);
                BevelRect_4B9780(1, (pressedPart_148 == 2 && autoRepeat_14c) ? 1 : 0, R178);
            }
            DrawArrow_4B9A20(field_11c, 0, R188);
            BevelRect_4B9780(1, 0, R188);
            render_area_20->Unlock_45FE10(0x6537d0);
        }
        EndDraw_2C();
    }
}
#undef R168
#undef R178
#undef R188

#define R168 ((int*)upRect_168)
#define R178 ((int*)downRect_178)
#define R188 ((int*)thumbRect_188)
// 0x4B9600 — the unconditional draw: let the parent repaint the panel rect,
// then the same frame/arrow/thumb passes as 0x4B9470.
MATCH_FUNC(0x4B9600)
void TScrollBarPanel::DrawAll_4B9600()
{
    if (parent_40)
        parent_40->DrawBackground_3C(clip_rect_24);
    BeginDraw_28(0);
    if (render_area_20->Lock_45FD90(0x6537d0, 1))
    {
        DrawFrame_4B99C0();
        BevelRect_4B9780(0, 1, &rect_l_90);
        if (R168[1] != R168[3] && R168[0] != R168[2])
        {
            DrawArrow_4B9A20(field_114, (pressedPart_148 == 1 && autoRepeat_14c) ? 1 : 0, R168);
            BevelRect_4B9780(1, (pressedPart_148 == 1 && autoRepeat_14c) ? 1 : 0, R168);
        }
        if (R178[1] != R178[3] && R178[0] != R178[2])
        {
            DrawArrow_4B9A20(field_118, (pressedPart_148 == 2 && autoRepeat_14c) ? 1 : 0, R178);
            BevelRect_4B9780(1, (pressedPart_148 == 2 && autoRepeat_14c) ? 1 : 0, R178);
        }
        DrawArrow_4B9A20(field_11c, 0, R188);
        BevelRect_4B9780(1, 0, R188);
        render_area_20->Unlock_45FE10(0x6537d0);
    }
    EndDraw_2C();
}
#undef R168
#undef R178
#undef R188

#define R168 ((int*)upRect_168)
#define R178 ((int*)downRect_178)
#define R188 ((int*)thumbRect_188)
// 0x4B9780 — bevel a rect: 0x4B97B0 with its four corners.
MATCH_FUNC(0x4B9780)
void TScrollBarPanel::BevelRect_4B9780(int a, int b, int* rect)
{
    Bevel_4B97B0(a, b, rect[0], rect[1], rect[2], rect[3]);
}
#undef R168
#undef R178
#undef R188

#define R168 ((int*)upRect_168)
#define R178 ((int*)downRect_178)
#define R188 ((int*)thumbRect_188)
// 0x4B97B0 — bevel (x0,y0)-(x1,y1) in the +0x1BC style: 1 = plain frame
// (inner/outer when a), 2..4 = two/three/six-colour bevels from the
// +0x1C0..+0x1C5 colours, reversed when pressed.
MATCH_FUNC(0x4B97B0)
void TScrollBarPanel::Bevel_4B97B0(int a, int pressed, int x0, int y0, int x1, int y1)
{
    if (x0 == x1 || y0 == y1)
        return;
    if (pressed)
    {
        switch (bevelStyle_1bc)
        {
        case 1:
            if (a)
                render_area_20->FrameRect_461130(x0 + 1, y0 + 1, x1, y1, 0xff);
            else
                render_area_20->FrameRect_461130(x0, y0, x1 - 1, y1, 0xff);
            return;
        case 2:
            render_area_20->Bevel2_461590(x0, y0, x1, y1, bevelColor5_1c5, bevelColor0_1c0);
            return;
        case 3:
            render_area_20->Bevel4_461640(x0, y0, x1, y1, bevelColor5_1c5, bevelColor4_1c4, bevelColor1_1c1, bevelColor0_1c0);
            return;
        case 4:
            render_area_20->Bevel6_461760(x0, y0, x1, y1, bevelColor5_1c5, bevelColor4_1c4, bevelColor3_1c3,
                                    bevelColor2_1c2, bevelColor1_1c1, bevelColor0_1c0);
            return;
        }
        return;
    }
    switch (bevelStyle_1bc)
    {
    case 1:
        if (a)
        {
            render_area_20->VLine_461400(x1, y0 + 1, y1 - y0, 0);
            render_area_20->HLine_461370(x0 + 1, y0, x1 - x0, 0);
            render_area_20->FrameRect_461130(x0, y0, x1 - 1, y0 - 1, 0xff);
        }
        else
            render_area_20->FrameRect_461130(x0, y0, x1 - 1, y1, 0);
        return;
    case 2:
        render_area_20->Bevel2_461590(x0, y0, x1, y1, bevelColor0_1c0, bevelColor5_1c5);
        return;
    case 3:
        render_area_20->Bevel4_461640(x0, y0, x1, y1, bevelColor0_1c0, bevelColor1_1c1, bevelColor4_1c4, bevelColor5_1c5);
        return;
    case 4:
        render_area_20->Bevel6_461760(x0, y0, x1, y1, bevelColor0_1c0, bevelColor1_1c1, bevelColor2_1c2,
                                bevelColor3_1c3, bevelColor4_1c4, bevelColor5_1c5);
        return;
    }
}
#undef R168
#undef R178
#undef R188

MATCH_FUNC(0x4B99C0)
void TScrollBarPanel::DrawFrame_4B99C0()
{
    int x0, y0, x1, y1;
    if (shape_10c && bgFrame_110 != -1)
    {
        shape_10c->FrameRect_51EB90(&x0, &y0, &x1, &y1, bgFrame_110);
        shape_10c->Draw_51EFF0(render_area_20, x_0c, y_10, bgFrame_110, 0);
    }
}

// 0x4B9A20 — draw frame id (id + 1 when pressed, nudged one pixel right/up)
// of the +0x10C shape centred in rect; with no shape or id -1 let the parent
// redraw the background of rect (slot +0x3C).
MATCH_FUNC(0x4B9A20)
void TScrollBarPanel::DrawArrow_4B9A20(int id, int pressed, int* rect)
{
    int x0, y0, x1, y1;
    if (shape_10c == 0 || id == -1)
    {
        parent_40->DrawBackground_3C(rect);
        return;
    }
    render_area_20->SetClipRect_460660(rect);
    shape_10c->FrameRect_51EB90(&x0, &y0, &x1, &y1, id);
    int x = (rect[2] - rect[0] + 1) / 2 - (x1 - x0 + 1) / 2 - x0 + rect[0];
    int y = (rect[3] - rect[1] + 1) / 2 - (y1 - y0 + 1) / 2 - y0 + rect[1];
    if (pressed)
    {
        x++;
        y--;
    }
    shape_10c->Draw_51EFF0(render_area_20, x, y, id + (pressed != 0), 0);
}

MATCH_FUNC(0x4B9B10)
TScreenPanel* TScreenPanel::D_4B9B10(int flags)
{
    this->Dtor_4B9B50();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

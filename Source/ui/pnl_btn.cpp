// pnl_btn.cpp: TU127 of the original link order (0x4AF0E0-0x4B0F30), low confidence; name: stem.
// Classes: vt:0x6224E4 nv:0x4AF360 nv:0x4AF870; pnl_btn (views)
// Assembled by Scripts/tu_move.py from Source/game/C_global_6645C4.cpp, Source/ui/C_cluster_4AF360.cpp, Source/ui/C_cluster_4AF870.cpp, Source/ui/C_pnl_btn.cpp, Source/ui/C_pnl_pic.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_pnl_btn.cpp
#include "C_pnl_btn.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_47DA00.hpp"

extern void (__stdcall *g_61C2F4)(int a1, int a2, int a3, int a4);
extern short (__stdcall *g_61C2C0)(int a1);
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

// 0x4AF620 — replace the two per-state text-line pointers for one index:
// release the old +0x1A4/+0x1C8 entries, allocate and copy each non-empty new
// string through 0x5F8FF0(count,1), then redraw through slot 8.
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
// big-WIP wave 2026-12-17: autowhatif: forcing the text `x` range's priority 123 -> 119 gives 47 (pure colour order; no source lever found yet: block-scoped x/y for line 2, if/else cx/cy, reusing text/len for line 2 all 103-117).
// 2026-12-21 wave 4 (101 -> 21): parent_40 read through an inline accessor at either DrawBackground call
// (accx.py; the test sites alone: no change). Left: line 1 text: the original keeps the zero in ebp through
// the null checks, ours gives ebp to cx.
static inline TPanel* Par4AFAC0(TButtonPanel* p) { return p->parent_40; }

#include "sim/C_cluster_520720.hpp"   // the +0x154 sound

#include "crt/win32_imports.hpp"

#pragma intrinsic(strlen)

// ---- from Source/ui/C_cluster_4AF360.cpp
#include "C_cluster_4AF360.hpp"
#include "crt/crt_callees.hpp"

// 0x499C40 — replace a heap string: free the existing pointer, then allocate
// strlen(source)+1 and inline-copy the source into it.

// 0x4AF400 — reset the +0x148/+0x204 fields, dispatch slot +0xF4 with 0,
// release and clear +0x208, then when the short argument is non-zero allocate
// a +0x208 array through 0x5F8FF0(count, 4), record the +0x20C length and copy
// the argument words into it.
// S4AF400: ui/C_cluster_4AF360.hpp

#include "ui/C_pnl_btn_views.hpp"   // S4AF4B0 / S4AF3E0 / S4AF3A0 / S4AF2E0 / S4AF7D0

// sub_4AF490 (VA 0x4AF490) - member: field_148 = 3, then the word arg at +0x200.

// 0x4AF3E0 — store two arguments then vtable call with constant one.

// 0x4AF3A0 — six-argument orchestrator on the shared 0x4AFxxx object: sets
// the +0x1EC/+0x1F0 pair, then the +0x1A4 indexed entry, then the
// +0x1F4/+0x1F44/+0x1F48 triple.

// ---- from Source/ui/C_pnl_pic.cpp
#include "C_pnl_pic.hpp"
#include "crt/crt_callees.hpp"

extern int (__stdcall *g_61C3C8)();   // timeGetTime

// 0x4B81C0 — (re)load the picture named at +0xF8 with resource id +0x1FC.
// Release the old objects (4B83D0); a ".slp" name loads "%s", any other
// "%s.shp", as a 0x1C shape (51E7F0); with no name the id alone is tried.
// A valid shape (+0x14) sets +0x208/+0x20C. Otherwise the shape is deleted and
// "%s.bmp" is loaded as a 0x24 bitmap (4A9AE0) into +0x210: valid (+0x00)
// sets +0x208 and clears +0x20C, else it is deleted. Returns 1 on success.
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

#include "ui/T4A5920Ctl.hpp"

// 0x4B83D0 — release the owned +0x210/+0x214 objects when the +0x208 gate is
// set, then clear all three.
#include "ui/C_cluster_4A9AE0.hpp"   // the 0x24-byte bitmap object at +0x210
extern void __cdecl sub_4BE980(int a1, void* dst, int n);
extern void __cdecl sub_446090(void* a1, void* a2, void* a3);
#include "ui/S4A9F20.hpp"
extern void __cdecl FreeGlobal_446E70(void* p);
extern void* __cdecl sub_4464E0(void* p);
extern void __cdecl sub_446840(void* a1, int a2, int a3, int a4);
#include "ui/tu_4BE0F0.hpp"

// 0x4A9D00 — save counterpart of 0x4A9B30: mode, width, height, sign word,
// then the 0x428-byte header/palette and the rows when the size is positive.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);

// 0x4A9F30 — blit the whole bitmap to dst at (x, y) through the software
// blitters: 0x445AC0 when the +0x0C detail record exists, else 0x445850.
#include "gfx/TDrawArea.hpp"
extern "C" void sub_445AC0(int* dblk, unsigned char* dbits, int* dclip, int x, int y,
                           int w, int h, int* sblk, unsigned char* sbits, int a10,
                           int sl, int st, int sw, int sh, int a15, int a16, int a17,
                           int a18);
extern "C" void sub_445850(int* dblk, unsigned char* dbits, int* dclip, int x, int y,
                           int w, int h, int* sblk, unsigned char* sbits,
                           int sl, int st, int sw, int sh, int a14, int a15, int a16);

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

// ---- from Source/ui/C_cluster_4AF870.cpp
// C_cluster_4AF870 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"

// 0x4AF870 — iterate the +0x208 item-pointer array up to the +0x20C short
// count, clear each item's +0x204 flag and drive its vtable slot 0xF4 with
// zero, then set the owner's own flag and drive its slot 0xF4 with one.
class T4AF870Item {
public:
    virtual void Vat_00();
    virtual void Vat_01();
    virtual void Vat_02();
    virtual void Vat_03();
    virtual void Vat_04();
    virtual void Vat_05();
    virtual void Vat_06();
    virtual void Vat_07();
    virtual void Vat_08();
    virtual void Vat_09();
    virtual void Vat_10();
    virtual void Vat_11();
    virtual void Vat_12();
    virtual void Vat_13();
    virtual void Vat_14();
    virtual void Vat_15();
    virtual void Vat_16();
    virtual void Vat_17();
    virtual void Vat_18();
    virtual void Vat_19();
    virtual void Vat_20();
    virtual void Vat_21();
    virtual void Vat_22();
    virtual void Vat_23();
    virtual void Vat_24();
    virtual void Vat_25();
    virtual void Vat_26();
    virtual void Vat_27();
    virtual void Vat_28();
    virtual void Vat_29();
    virtual void Vat_30();
    virtual void Vat_31();
    virtual void Vat_32();
    virtual void Vat_33();
    virtual void Vat_34();
    virtual void Vat_35();
    virtual void Vat_36();
    virtual void Vat_37();
    virtual void Vat_38();
    virtual void Vat_39();
    virtual void Vat_40();
    virtual void Vat_41();
    virtual void Vat_42();
    virtual void Vat_43();
    virtual void Vat_44();
    virtual void Vat_45();
    virtual void Vat_46();
    virtual void Vat_47();
    virtual void Vat_48();
    virtual void Vat_49();
    virtual void Vat_50();
    virtual void Vat_51();
    virtual void Vat_52();
    virtual void Vat_53();
    virtual void Vat_54();
    virtual void Vat_55();
    virtual void Vat_56();
    virtual void Vat_57();
    virtual void Vat_58();
    virtual void Vat_59();
    virtual void Vat_60();
    virtual int Dispatch_f4(int a1);

    char pad_04[0x204 - 0x04];    // +0x04..+0x204
    int field_204;                // +0x204 clear flag
};
#include "ui/C_cluster_4AF870.hpp"

// ---- from Source/game/C_global_6645C4.cpp
#include "game/C_global_6645C4.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_cluster_472E50.hpp"  // hotkey grid view (0x53B9E0)

// 0x4731E0 — bounded pointer-table lookup, 0 for invalid/missing.

// 0x472EF0 — seven-argument grid setter. Call sites pass the +0x83C grid
// object as `this` (not the 0x6645C4 global): reject a1/a2 outside +8 count and
// the +0x10 per-row counts, then fill a 0x20-byte buffer through the global
// 0x6645C4 object's vtable slot +0x24, parse it with 0x5FCFDC, and write the
// 12-byte row selected by a1/a2 (value, then the three byte fields).


// Scalars in declaration order (VC6's scheduler sinks the zero stores below
// the non-zero ones), the vtable word, +0xF2, then the nine per-state slots.
MATCH_FUNC(0x4AF0E0)
C_pnl_btn_4AF0E0::C_pnl_btn_4AF0E0()
{
    field_140 = 0;
    field_144 = 0;
    field_148 = 1;
    field_14c = 1;
    field_150 = 1;
    field_154 = 0;
    field_190 = 1;
    field_194 = 0;
    field_198 = 0;
    field_19c = 1;
    field_1a0 = 0;
    field_1ec = -1;
    field_1f0 = -1;
    field_1f4 = 0;
    field_1f8 = 0;
    field_1fc = 0;
    field_200 = 1;
    field_202 = 0;
    field_204 = 0;
    field_208 = 0;
    field_20c = 0;
    field_210 = 0;
    field_2a8 = 0;
    field_2ac = 0;
    field_2b0 = 0;
    field_2b4 = 0;
    field_2b8 = 1;
    field_2bc[0] = 0;
    field_2bc[1] = 0;
    field_2bc[2] = 0;
    field_2bc[3] = 0;
    field_2bc[4] = 0;
    field_2bc[5] = 0;
    field_2c4 = 0;
    field_2c8 = 0;
    field_2cc = -1;
    field_2d0 = 0;
    field_00 = 0x6224e4;
    panel_type_f2 = 3;
    for (int i = 0; i < 9; i++) {
        field_f8[i] = 0;
        field_11c[i] = 0;
        field_158[i] = 0;
        field_17c[i] = -1;
        field_1a4[i] = 0;
        field_1c8[i] = 0;
        field_214[i] = 0xffffff;
        field_238[i] = 0;
        field_25c[i] = 0xffff;
        field_280[i] = 0;
    }
    field_2a4 = 2;
}

MATCH_FUNC(0x4AF250)
TButtonPanel* TButtonPanel::D_4AF250(int flags)
{
    Destroy_4AF270();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x4AF270 — release the 9 per-state text-line 1 and 2 pointers at +0x1A4/
// +0x1C8, then the +0x208 owned block, reinstalling the 0x6224E4 vtable and
// forwarding to the 0x4A03B0 base destructor.
MATCH_FUNC(0x4AF270)
void TButtonPanel::Destroy_4AF270()
{
    *(int*)this = 0x6224E4;
    for (int i = 0; i < 9; i++)
    {
        if (text1_1a4[i] != 0)
        {
            free_5F90B0(text1_1a4[i]);
            text1_1a4[i] = 0;
        }
        if (text2_1c8[i] != 0)
        {
            free_5F90B0(text2_1c8[i]);
            text2_1c8[i] = 0;
        }
    }
    if (radioGroup_208 != 0)
    {
        free_5F90B0(radioGroup_208);
        radioGroup_208 = 0;
    }
    ((T4A03B0*)this)->Other_4A03B0();
}

MATCH_FUNC(0x4AF2E0)
int S4AF2E0::Setup_4AF2E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                      int a8, int a9, int a10)
{
    M_4A0460(a1, a2, a3, a4, a5, a6, 0);
    drawMode_14c = a7;
    field_150 = a9;
    SetSound_4AF860(a8);
    for (int i = 0; i < 9; i++)
        SetNotifyIds_4AF4B0(i, a10, 0);
    return 1;
}

MATCH_FUNC(0x4AF350)
void TButtonPanel::SetBevelStyle_4AF350(int v)
{
    bevelStyle_2b8 = v;
}

MATCH_FUNC(0x4AF360)
void C_cluster_4AF360::M_4AF360(int a1, int a2, int a3, int a4, int a5, int a6)
{
    shapeX_194 = a3;
    shapeY_198 = a4;
    field_19c = a5;
    centerShape_190 = a6;
    SetShape_4AF4D0(0, a1, a2);
}

MATCH_FUNC(0x4AF3A0)
void S4AF3A0::Setup_4AF3A0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    SetTextPos_4AF3E0(a5, a6);
    SetText_4AF510(0, a1);
    SetFont_4AF7D0(a2, a3, a4);
}

MATCH_FUNC(0x4AF3E0)
void S4AF3E0::SetTextPos_4AF3E0(int a1, int a2)
{
    this->textX_1ec = a1;
    this->textY_1f0 = a2;
    ((VT4AF3E0*)*(void**)this)->slot_20(1);
}

MATCH_FUNC(0x4AF400)
void S4AF400::SetRadioGroup_4AF400(int* a1, short a2)
{
    buttonType_148 = 2;
    isDown_204 = 0;
    SetState_F4(0);
    if (radioGroup_208)
    {
        free_5F90B0(radioGroup_208);
        radioGroup_208 = 0;
    }
    if (a2)
    {
        radioCount_20c = a2;
        radioGroup_208 = (int*)calloc_5F8FF0(a2, 4);
        for (short i = 0; i < a2; i++)
            radioGroup_208[i] = a1[i];
    }
}

MATCH_FUNC(0x4AF490)
void C_cluster_4AF360::SetMultiState_4AF490(short v)
{
    buttonType_148 = 3;
    stateCount_200 = v;
}

MATCH_FUNC(0x4AF4B0)
void S4AF4B0::SetNotifyIds_4AF4B0(short index, int a, int b)
{
    *(int*)((char*)this + 0xf8 + index * 4) = a;
    *(int*)((char*)this + 0x11c + index * 4) = b;
}

MATCH_FUNC(0x4AF4D0)
void C_cluster_4AF360::SetShape_4AF4D0(short index, int value, short flag)
{
    if (shapes_158[index] != value || shapeFrames_17c[index] != flag) {
        shapes_158[index] = value;
        shapeFrames_17c[index] = flag;
        SetRedraw_20(1);
    }
}

// 0x4AF510 — free and rebuild the a2-indexed +0x1A4/+0x1C8 string pair. Release
// both current pointers through 0x5F90B0 and clear them, then when a non-empty
// Source is present split it at the first newline: the +0x1A4 buffer gets the
// prefix (newline-terminated; or the whole string when no newline), and, only
// when a newline exists, the +0x1C8 buffer gets the suffix after it including
// its terminator. Allocation is through 0x5F8FF0 as (len+1, 1), prefix copy
// through 0x5FCB40 and suffix inline-copy via strcpy. Always finish by
// dispatching vtable slot +0x20 with 1 and returning its result.
MATCH_FUNC(0x4AF510)
#pragma intrinsic(strlen)
#pragma intrinsic(strcpy)
int TPicturePanel::SetText_4AF510_4AF510(__int16 a2, char* Source)
{
    if (((int*)this)[a2 + 105])
    {
        free_5F90B0((void*)((int*)this)[a2 + 105]);
        ((int*)this)[a2 + 105] = 0;
    }
    if (((int*)this)[a2 + 114])
    {
        free_5F90B0((void*)((int*)this)[a2 + 114]);
        ((int*)this)[a2 + 114] = 0;
    }
    if (Source != 0 && *Source != 0)
    {
        char* v4 = strchr_5FEE50(Source, 10);
        char* v5 = v4;
        __int16 v6;
        if (v4 != 0)
            v6 = (__int16)(v4 - Source);
        else
            v6 = (__int16)strlen(Source);
        size_t v7 = v6;
        char* v8 = (char*)calloc_5F8FF0(v6 + 1, 1);
        ((int*)this)[a2 + 105] = (int)v8;
        if (v8 != 0)
        {
            strncpy_5FCB40(v8, Source, (int)v7);
            ((char*)((int*)this)[a2 + 105])[v7] = 0;
            if (v5 != 0)
            {
                char* v9 = v5 + 1;
                char* v10 = (char*)calloc_5F8FF0(strlen(v9) + 1, 1);
                ((int*)this)[a2 + 114] = (int)v10;
                if (v10 != 0)
                    strcpy(v10, v9);
            }
        }
    }
    return SetRedraw_20(1);
}
#pragma function(strcpy)
#pragma function(strlen)
#pragma function(strlen)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma intrinsic(strlen)
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4AF620)
void TButtonPanel::SetText2_4AF620(short index, char* a2, char* a3)
{
    if (text1_1a4[index] != 0)
    {
        free_5F90B0(text1_1a4[index]);
        text1_1a4[index] = 0;
    }
    if (text2_1c8[index] != 0)
    {
        free_5F90B0(text2_1c8[index]);
        text2_1c8[index] = 0;
    }
    if (a2 != 0 && *a2 != 0)
    {
        int len = strlen(a2) + 1;
        char* p = (char*)calloc_5F8FF0(len, 1);
        text1_1a4[index] = p;
        if (p != 0)
        {
            strcpy(p, a2);
            if (a3 != 0 && *a3 != 0)
            {
                int len2 = strlen(a3) + 1;
                char* p2 = (char*)calloc_5F8FF0(len2, 1);
                text2_1c8[index] = p2;
                if (p2 != 0)
                    strcpy(p2, a3);
            }
        }
    }
    SetRedraw_20(1);
}
#pragma function(strcpy)
#pragma function(strlen)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4AF720 — set state a1's text from string-table id stringId: look it up
// into a 256-byte buffer through 0x4A2140, then hand it to 0x4AF510.
MATCH_FUNC(0x4AF720)
int TPicturePanel::SetTextId_4AF720_4AF720(__int16 a1, int stringId)
{
    char buf[256];
    Hook_4A2140(stringId, buf, 256);
    return SetText_4AF510_4AF510(a1, buf);
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x4AF760)
void TButtonPanel::SetTextIds_4AF760(int a1, int a2, int a3)
{
    char bufA[0x100];
    char bufB[0x100];
    ((C_cluster_4A2140*)this)->M_4A2140(a2, bufA, 0x100);
    ((C_cluster_4A2140*)this)->M_4A2140(a3, bufB, 0x100);
    SetText2_4AF620((short)a1, bufA, bufB);
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

MATCH_FUNC(0x4AF7D0)
void S4AF7D0::SetFont_4AF7D0(int a, int b, int c)
{
    font_1f4 = a;
    f1 = b;
    textHeight_1fc = c;
    SetRedraw_20(1);
}

// 0x4AF800/0x4AF830 — bounded two-table setters on the +0x20 refresh slot.
MATCH_FUNC(0x4AF800)
void TButtonPanel::SetTextColors_4AF800(int index, int a, int b)
{
    if (index < 0 || index > 8)
        return;
    textColor_214[index] = a;
    shadowColor_238[index] = b;
    SetRedraw_20(1);
}

MATCH_FUNC(0x4AF830)
void TButtonPanel::SetHiTextColors_4AF830(int index, int a, int b)
{
    if (index < 0 || index > 8)
        return;
    hiTextColor_25c[index] = a;
    hiShadowColor_280[index] = b;
    SetRedraw_20(1);
}

MATCH_FUNC(0x4AF860)
void TButtonPanel::SetSound_4AF860(int v)
{
    sound_154 = v;
}

MATCH_FUNC(0x4AF870)
int C_cluster_4AF870::SelectRadio_4AF870()
{
    for (int i = 0; i < radioCount_20c; i++)
    {
        radioGroup_208[i]->field_204 = 0;
        radioGroup_208[i]->Dispatch_f4(0);
    }
    isDown_204 = 1;
    return SetState_F4(1);
}

MATCH_FUNC(0x4AF8D0)
void TButtonPanel::SetState_4AF8D0(short v)
{
    curState_202 = v;
    SetRedraw_20(1);
}

// 0x4AF8F0 — find the per-state notification id in the +0xF8 table (up to
// the +0x200 state count), select its index into +0x202 and redraw; 0 when
// no entry matches.
MATCH_FUNC(0x4AF8F0)
int TButtonPanel::SelectById_4AF8F0(int v)
{
    int i;
    int count = stateCount_200;
    for (i = 0; i < count; i++)
    {
        if (notifyId1_f8[i] == v)
        {
            curState_202 = i;
            return SetRedraw_20(1);
        }
    }
    return i;
}

MATCH_FUNC(0x4AF930)
void TButtonPanel::SetBevel_4AF930(int a, unsigned char b, unsigned char c,
                          unsigned char d, unsigned char e, unsigned char f,
                          unsigned char g)
{
    this->bevelStyle_2b8 = a;
    this->bevelColors_2bc[0] = b;
    this->bevelColors_2bc[1] = c;
    this->bevelColors_2bc[2] = d;
    this->bevelColors_2bc[3] = e;
    this->bevelColors_2bc[4] = f;
    this->bevelColors_2bc[5] = g;
}

// 0x4AF980 — set the +0x2C8 disabled flag. On a change redraw (slot +0x20);
// disabling cancels any press (0x4B0E30) and clears +0x80 (accepts input),
// enabling sets +0x80 back to 1.
MATCH_FUNC(0x4AF980)
void TButtonPanel::SetDisabled_4AF980(int disabled)
{
    if (disabled_2c8 == disabled)
        return;
    disabled_2c8 = disabled;
    SetRedraw_20(1);
    if (disabled_2c8) {
        Cancel_4B0E30();
        this->handle_mouse_80 = 0;
    } else {
        this->handle_mouse_80 = 1;
    }
}

MATCH_FUNC(0x4AF9D0)
void TButtonPanel::SetPosition_4AF9D0(int a, int b, int c, int d)
{
    this->SetPosSize_4A0630(a, b, c, d);
}

MATCH_FUNC(0x4AF9F0)
int TButtonPanel::GetState_4AF9F0()
{
    return this->curState_202;
}

MATCH_FUNC(0x4AFA00)
int TButtonPanel::GetNotifyId1_4AFA00()
{
    int index = this->curState_202;
    return *(int*)((char*)this + 0xf8 + index * 4);
}

MATCH_FUNC(0x4AFA10)
int TButtonPanel::GetNotifyId2_4AFA10()
{
    int index = this->curState_202;
    return *(int*)((char*)this + 0x11c + index * 4);
}

// 0x4AFA20 — report the two per-state text lines and return whether line 1
// is present; index -1 means the selected +0x202 state.
MATCH_FUNC(0x4AFA20)
int TButtonPanel::GetText_4AFA20(short index, char** line1, char** line2)
{
    if (index == -1)
        index = curState_202;
    *line1 = text1_1a4[index];
    *line2 = text2_1c8[index];
    return *line1 != 0;
}

// 0x4AFA60 — read the per-state text colour (+0x214) and shadow colour
// (+0x238); index -1 means the selected +0x202 state.
MATCH_FUNC(0x4AFA60)
void TButtonPanel::GetColors_4AFA60(short index, int* color, int* shadow)
{
    if (index == -1)
        index = curState_202;
    *color = textColor_214[index];
    *shadow = shadowColor_238[index];
}

#pragma function(strcpy)
#pragma function(strlen)
// 0x4AFAA0 — redraw with the parent temporarily cleared: save +0x40, clear it,
// set the +0x38 redraw state to 1, call the vtable draw slot (+0x30), restore
// +0x40.
MATCH_FUNC(0x4AFAA0)
void TButtonPanel::DrawSelf_4AFAA0()
{
    TPanel* saved = parent_40;
    parent_40 = 0;
    need_redraw_38 = 1;
    Draw_30();
    parent_40 = saved;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
WIP_FUNC(0x4AFAC0)
void TButtonPanel::draw_4AFAC0()
{
    int len;
    char* text;
    int cy;
    int cx;
    int x1;
    int x0;
    int y1;
    int y0;
    int oldFont;
    char* text2;
    int len2;
    int size[2];

    if (render_area_20 == 0 || visible_70 == 0)
    {
        need_redraw_38 = 0;
        return;
    }
    if (active_6c == 0 || drawMode_14c == 1)
    {
        need_redraw_38 = 0;
        return;
    }
    if (drawMode_14c == 5)
        render_area_20->Fill_460180(clip_rect_24, color_f3);
    else if (drawMode_14c != 7 && parent_40 != 0)
    {
        if (bevelStyle_2b8 >= 2 && bevelStyle_2b8 <= 4)
            Par4AFAC0(this)->DrawBackground_3C(clip_rect_24);
        else if (parent_40->just_drawn_84 == 0)
            Par4AFAC0(this)->DrawBackground_34(clip_rect_24);
    }
    BeginDraw_28(0);

    if (drawMode_14c == 2 || drawMode_14c == 7 || drawMode_14c == 4 || drawMode_14c == 6 ||
        drawMode_14c == 9 || drawMode_14c == 8 || drawMode_14c == 10)
    {
        if (render_area_20->Lock_45FD90("pnl_btn::draw", 1))
        {
            if (shapes_158[curState_202] != 0)
            {
                if (centerShape_190 != 0)
                {
                    shapes_158[curState_202]->FrameRect_51EB90(&x0, &y0, &x1, &y1, shapeFrames_17c[curState_202]);
                    shapeX_194 = (short)(width_14 / 2 - (x1 - x0 + 1) / 2 - x0);
                    shapeY_198 = (short)(height_18 / 2 - (y1 - y0 + 1) / 2 - y0);
                }
                int x = shapeX_194 + x_0c;
                int y = shapeY_198 + y_10;
                if (drawMode_14c != 7 &&
                    ((invertBevel_1a0 == 0 && isDown_204 != 0) || (invertBevel_1a0 != 0 && isDown_204 == 0)))
                {
                    x++;
                    y--;
                }
                if (((invertBevel_1a0 == 0 && isDown_204 != 0) || (invertBevel_1a0 != 0 && isDown_204 == 0)) &&
                    drawMode_14c != 8 && drawMode_14c != 9 && drawMode_14c != 10)
                    shapes_158[curState_202]->Draw_51EFF0(render_area_20, x, y, shapeFrames_17c[curState_202] + 1, 0);
                else
                    shapes_158[curState_202]->Draw_51EFF0(render_area_20, x, y, shapeFrames_17c[curState_202], 0);
            }
            render_area_20->Unlock_45FE10("pnl_btn::draw");
        }
    }

    if (drawMode_14c == 3 || drawMode_14c == 4 || drawMode_14c == 5 || drawMode_14c == 10)
    {
        int dc = render_area_20->GetDC_45FE50("pnl_btn::draw");
        if (dc != 0)
        {
            cv_61c06c(dc, clip_rgn_8c);
            oldFont = cv_61C038((void*)dc, font_1f4);
            cv_61C074(dc, 1);
            cx = textX_1ec == -1 ? width_14 / 2 : textX_1ec;
            cy = textY_1f0 == -1 ? height_18 / 2 : textY_1f0;
            text = text1_1a4[curState_202];
            if (text == 0)
                text = text1_1a4[0];
            if (text != 0)
            {
                len = (short)strlen(text);
                cv_61C080(dc, text, len, size);
                int x = x_0c - size[0] / 2 + cx;
                int y;
                if (text2_1c8[curState_202] != 0)
                    y = y_10 - textHeight_1fc + cy;
                else
                    y = y_10 - textHeight_1fc / 2 + cy;
                if ((invertBevel_1a0 == 0 && isDown_204 != 0) || (invertBevel_1a0 != 0 && isDown_204 == 0))
                {
                    x++;
                    y--;
                }
                if (disabled_2c8 != 0)
                {
                    cv_61C07C(dc, textColor_214[curState_202]);
                    cv_61C078(dc, x, y, text, len);
                }
                else if (have_focus_78 != 0)
                {
                    cv_61C07C(dc, hiShadowColor_280[curState_202]);
                    cv_61C078(dc, x - 1, y + 1, text, len);
                    cv_61C07C(dc, hiTextColor_25c[curState_202]);
                    cv_61C078(dc, x, y, text, len);
                }
                else
                {
                    if (field_2a4 == 2)
                    {
                        cv_61C07C(dc, shadowColor_238[curState_202]);
                        cv_61C078(dc, x - 1, y + 1, text, len);
                    }
                    cv_61C07C(dc, textColor_214[curState_202]);
                    cv_61C078(dc, x, y, text, len);
                }

                text2 = text2_1c8[curState_202];
                if (text2 == 0)
                    text2 = text2_1c8[0];
                if (text2 != 0)
                {
                    len2 = (short)strlen(text2);
                    cv_61C080(dc, text2, len2, size);
                    x = x_0c - size[0] / 2 + cx;
                    y = y_10 + cy;
                    if ((invertBevel_1a0 == 0 && isDown_204 != 0) || (invertBevel_1a0 != 0 && isDown_204 == 0))
                    {
                        x++;
                        y--;
                    }
                    if (disabled_2c8 != 0)
                    {
                        cv_61C07C(dc, textColor_214[curState_202]);
                        cv_61C078(dc, x, y, text2, len2);
                    }
                    else if (have_focus_78 != 0)
                    {
                        cv_61C07C(dc, hiShadowColor_280[curState_202]);
                        cv_61C078(dc, x - 1, y + 1, text2, len2);
                        cv_61C07C(dc, hiTextColor_25c[curState_202]);
                        cv_61C078(dc, x, y, text2, len2);
                    }
                    else
                    {
                        if (field_2a4 == 2)
                        {
                            cv_61C07C(dc, shadowColor_238[curState_202]);
                            cv_61C078(dc, x - 1, y + 1, text2, len2);
                        }
                        cv_61C07C(dc, textColor_214[curState_202]);
                        cv_61C078(dc, x, y, text2, len2);
                    }
                }
            }
            cv_61C038((void*)dc, oldFont);
            cv_61c06c(dc, 0);
            render_area_20->ReleaseDC_45FEA0("pnl_btn::draw");
        }
    }

    if (drawMode_14c == 3 || drawMode_14c == 4 || drawMode_14c == 5 || drawMode_14c == 6 ||
        drawMode_14c == 9 || drawMode_14c == 10)
    {
        if (render_area_20->Lock_45FD90("pnl_btn::draw2", 1))
        {
            if (disabled_2c8 != 0)
            {
                render_area_20->FrameRect_461130(x_0c, y_10,
                    width_14 + x_0c - 1, height_18 + y_10 - 1, bevelColors_2bc[5]);
                render_area_20->FrameRect_461130(x_0c + 1, y_10 + 1,
                    width_14 + x_0c - 2, height_18 + y_10 - 2, bevelColors_2bc[0]);
            }
            else if ((invertBevel_1a0 == 0 && isDown_204 != 0) || (invertBevel_1a0 != 0 && isDown_204 == 0))
            {
                switch (bevelStyle_2b8)
                {
                case 1:
                    render_area_20->FrameRect_461130(x_0c + 1, y_10 + 1,
                        width_14 + x_0c - 2, height_18 + y_10 - 2, 0xff);
                    break;
                case 2:
                    render_area_20->Bevel2_461590(x_0c, y_10,
                        width_14 + x_0c - 1, height_18 + y_10 - 1,
                        bevelColors_2bc[5], bevelColors_2bc[0]);
                    break;
                case 3:
                    render_area_20->Bevel3_461900(x_0c, y_10,
                        width_14 + x_0c - 1, height_18 + y_10 - 1,
                        bevelColors_2bc[5], bevelColors_2bc[4], bevelColors_2bc[1], bevelColors_2bc[0]);
                    break;
                case 4:
                    render_area_20->Bevel5_4619E0(x_0c, y_10,
                        width_14 + x_0c - 1, height_18 + y_10 - 1,
                        bevelColors_2bc[5], bevelColors_2bc[4], bevelColors_2bc[3], bevelColors_2bc[2],
                        bevelColors_2bc[1], bevelColors_2bc[0]);
                    break;
                }
            }
            else
            {
                switch (bevelStyle_2b8)
                {
                case 1:
                    render_area_20->VLine_461400(x_0c + width_14 - 1, y_10 + 1,
                        height_18 - 1, 0);
                    render_area_20->HLine_461370(x_0c + 1, y_10 + height_18 - 1,
                        width_14 - 1, 0);
                    render_area_20->FrameRect_461130(x_0c, y_10,
                        width_14 + x_0c - 2, height_18 + y_10 - 2, 0xff);
                    break;
                case 2:
                    render_area_20->Bevel2_461590(x_0c, y_10,
                        width_14 + x_0c - 1, height_18 + y_10 - 1,
                        bevelColors_2bc[0], bevelColors_2bc[5]);
                    break;
                case 3:
                    render_area_20->Bevel4_461640(x_0c, y_10,
                        width_14 + x_0c - 1, height_18 + y_10 - 1,
                        bevelColors_2bc[0], bevelColors_2bc[1], bevelColors_2bc[4], bevelColors_2bc[5]);
                    break;
                case 4:
                    render_area_20->Bevel6_461760(x_0c, y_10,
                        width_14 + x_0c - 1, height_18 + y_10 - 1,
                        bevelColors_2bc[0], bevelColors_2bc[1], bevelColors_2bc[2], bevelColors_2bc[3],
                        bevelColors_2bc[4], bevelColors_2bc[5]);
                    break;
                }
            }
            render_area_20->Unlock_45FE10("pnl_btn::draw2");
        }
    }
    EndDraw_2C();
}
#pragma function(strlen)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0390 — mouse-down style handler: ignored when hidden (+0x6C clear) or
// disabled (+0x68 set) or when the hit test (slot +0xF8) misses; otherwise the
// base-panel handler 0x4A16C0.
MATCH_FUNC(0x4B0390)
int TButtonPanel::MouseDown_4B0390(int a1, int a2, int a3, int a4, int a5)
{
    if (active_6c == 0)
        return 0;
    if (mouse_captured_68 != 0)
        return 0;
    if (!HitTest_F8(a2, a3))
        return 0;
    return MouseDown_4A16C0(a1, a2, a3, a4, a5);
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B03F0 — tell the parent (code 7) with the current state's notify ids.
MATCH_FUNC(0x4B03F0)
int TButtonPanel::LeftDblClick_4B03F0(int a1, int a2, int a3, int a4)
{
    if (parent_40 != 0)
        return parent_40->Notify_C4(this, 7, notifyId1_f8[curState_202], notifyId2_11c[curState_202]);
    return 0;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0430 — press: unless +0x2C8, restart the +0x154 sound, capture (0x4A1C70),
// mark pressed with the time, redraw, notify the parent with code 2.
MATCH_FUNC(0x4B0430)
int TButtonPanel::LeftDown_4B0430(int a1, int a2, int a3, int a4)
{
    if (disabled_2c8 != 0)
        return 0;
    if (sound_154 != 0)
    {
        if (((C_cluster_520720*)sound_154)->IsPlaying_520C40())
            ((C_cluster_520720*)sound_154)->Stop_520BA0();
        ((C_cluster_520720*)sound_154)->Play_520A80(1);
    }
    CaptureMouse_4A1C70();
    isDown_204 = 1;
    pressTime_210 = timeGetTime();
    SetRedraw_20(1);
    if (parent_40 != 0)
        parent_40->Notify_C4(this, 2, notifyId1_f8[curState_202], notifyId2_11c[curState_202]);
    return 1;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B04D0 — drag over a pressed button: track whether the point is inside
// (slot +0xCC), redraw on change and notify the parent (2 in, 3 out).
MATCH_FUNC(0x4B04D0)
int TButtonPanel::LeftMove_4B04D0(int x, int y, int a3, int a4)
{
    int in = Contains_CC(x, y) != 0;
    if (isDown_204 != in)
    {
        isDown_204 = in;
        if (in)
            pressTime_210 = timeGetTime();
        SetRedraw_20(1);
        if (isDown_204 != 0)
        {
            if (parent_40 != 0)
                parent_40->Notify_C4(this, 2, notifyId1_f8[curState_202], notifyId2_11c[curState_202]);
        }
        else if (parent_40 != 0)
            parent_40->Notify_C4(this, 3, notifyId1_f8[curState_202], notifyId2_11c[curState_202]);
    }
    return 1;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0590 — release: drop capture; when pressed, unpress (unless sticky
// state 2), redraw, poke the window and fire 0x4B0C30; a sticky button in
// sub-state 1 re-presses.
MATCH_FUNC(0x4B0590)
int TButtonPanel::LeftUp_4B0590(int a1, int a2, int a3, int a4)
{
    Hook_4A1CD0();
    if (isDown_204 != 0)
    {
        if (buttonType_148 != 2)
            isDown_204 = 0;
        SetRedraw_20(1);
        int* sub = (int*)render_area_20;
        g_61C2F4(sub[1], 0xF, 0, 0);
        Fire_4B0C30(a4);
        return 1;
    }
    if (buttonType_148 == 2 && curState_202 == 1)
    {
        isDown_204 = 1;
        SetRedraw_20(1);
    }
    return 1;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0620 — right-press: like 0x4B0430 but gated on +0x2D0, notify code 5.
MATCH_FUNC(0x4B0620)
int TButtonPanel::RightDown_4B0620(int a1, int a2, int a3, int a4)
{
    if (disabled_2c8 == 0 && rightEnable_2d0 != 0)
    {
        if (sound_154 != 0)
        {
            if (((C_cluster_520720*)sound_154)->IsPlaying_520C40())
                ((C_cluster_520720*)sound_154)->Stop_520BA0();
            ((C_cluster_520720*)sound_154)->Play_520A80(1);
        }
        CaptureMouse_4A1C70();
        isDown_204 = 1;
        pressTime_210 = timeGetTime();
        SetRedraw_20(1);
        if (parent_40 != 0)
            parent_40->Notify_C4(this, 5, notifyId1_f8[curState_202], notifyId2_11c[curState_202]);
        return 1;
    }
    return 0;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B06D0 — right-drag: 0x4B04D0 with notify codes 5 (in) / 6 (out).
MATCH_FUNC(0x4B06D0)
int TButtonPanel::RightMove_4B06D0(int x, int y, int a3, int a4)
{
    int in = Contains_CC(x, y) != 0;
    if (isDown_204 != in)
    {
        isDown_204 = in;
        if (in)
            pressTime_210 = timeGetTime();
        SetRedraw_20(1);
        if (isDown_204 != 0)
        {
            if (parent_40 != 0)
                parent_40->Notify_C4(this, 5, notifyId1_f8[curState_202], notifyId2_11c[curState_202]);
        }
        else if (parent_40 != 0)
            parent_40->Notify_C4(this, 6, notifyId1_f8[curState_202], notifyId2_11c[curState_202]);
    }
    return 1;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0790 — right-release: 0x4B0590 firing 0x4B0D30.
MATCH_FUNC(0x4B0790)
int TButtonPanel::RightUp_4B0790(int a1, int a2, int a3, int a4)
{
    Hook_4A1CD0();
    if (isDown_204 != 0)
    {
        if (buttonType_148 != 2)
            isDown_204 = 0;
        SetRedraw_20(1);
        int* sub = (int*)render_area_20;
        g_61C2F4(sub[1], 0xF, 0, 0);
        RightFire_4B0D30(a4);
        return 1;
    }
    if (buttonType_148 == 2 && curState_202 == 1)
    {
        isDown_204 = 1;
        SetRedraw_20(1);
    }
    return 1;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0820 — hotkey: a key matching +0x2A8 with the +0x2B4/+0x2B0/+0x2AC
// modifiers presses the button (focus to it, sound, notify 2); else 0x4A1500.
MATCH_FUNC(0x4B0820)
int TButtonPanel::HotKey_4B0820(int a1, int a2, int a3, int a4, int a5)
{
    if (active_6c != 0 && disabled_2c8 == 0 && a3 == hotkeyAlt_2b4 && a4 == hotkeyCtrl_2b0
        && hotkey_2a8 != 0 && a1 == hotkey_2a8 && pressKey_2c4 == 0
        && (a5 == hotkeyShift_2ac || (a5 != 0 && (overrideId1_140 != 0 || overrideId2_144 != 0))))
    {
        if (tab_stop_74 != 0 && parent_40 != 0 && have_focus_78 == 0)
            parent_40->SetCurrChild_4A1DD0(this);
        if (sound_154 != 0)
        {
            if (((C_cluster_520720*)sound_154)->IsPlaying_520C40())
                ((C_cluster_520720*)sound_154)->Stop_520BA0();
            ((C_cluster_520720*)sound_154)->Play_520A80(1);
        }
        pressKey_2c4 = a1;
        isDown_204 = 1;
        pressTime_210 = timeGetTime();
        SetRedraw_20(1);
        if (parent_40 != 0)
            parent_40->Notify_C4(this, 2, notifyId1_f8[curState_202], notifyId2_11c[curState_202]);
        return 1;
    }
    return Key_4A1500(a1, a2, a3, a4, a5);
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0970 — own key handler: Down/Up move focus to the +0x64/+0x60 tab
// neighbour; Enter/Space press the button.
MATCH_FUNC(0x4B0970)
int TButtonPanel::Key_4B0970(unsigned key, int a2, int alt, int ctrl, int shift)
{
    TPanel* next;
    if (pressKey_2c4 != 0)
        return 0;
    switch (key)
    {
    case 0x28:
        if (alt == 0 && ctrl == 0 && tab_stop_74 != 0 && parent_40 != 0)
        {
            next = (TPanel*)tab_next_64;
            if (next != 0)
                parent_40->SetCurrChild_4A1DD0(next);
        }
        return 1;
    case 0x26:
        if (alt == 0 && ctrl == 0 && tab_stop_74 != 0 && parent_40 != 0)
        {
            next = (TPanel*)tab_prev_60;
            if (next != 0)
                parent_40->SetCurrChild_4A1DD0(next);
        }
        return 1;
    case 0xD:
    case 0x20:
        if (disabled_2c8 != 0)
            return 0;
        if (alt != 0 || ctrl != 0)
            return 0;
        if (sound_154 != 0)
        {
            if (((C_cluster_520720*)sound_154)->IsPlaying_520C40())
                ((C_cluster_520720*)sound_154)->Stop_520BA0();
            ((C_cluster_520720*)sound_154)->Play_520A80(1);
        }
        pressKey_2c4 = key;
        isDown_204 = 1;
        pressTime_210 = timeGetTime();
        SetRedraw_20(1);
        if (parent_40 != 0)
            parent_40->Notify_C4(this, 2, notifyId1_f8[curState_202], notifyId2_11c[curState_202]);
        return 1;
    }
    return 0;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0AE0 — for message ids 0x101/0x105 with a live +0x2C4 object matching
// the third argument (and either equal/zero +0x2A8, 0xD or 0x20), clear +0x2C4,
// reset +0x204 unless +0x148 is 2, notify slot +0x20, poll the +0x20 subobject's
// second word through the 0x61C2F4 callback, read 0x61C2C0(0x10) into the signed
// comparison and forward that to 0x4B0C30, returning 1. Otherwise forward all
// four arguments to 0x4A0CD0 and return its result.
MATCH_FUNC(0x4B0AE0)
int TButtonPanel::HandleInput_4B0AE0(int a1, int a2, int a3, int a4)
{
    if (a2 == 0x101 || a2 == 0x105)
    {
        int cur = pressKey_2c4;
        if (cur != 0 && a3 == cur)
        {
            int other = hotkey_2a8;
            if (cur == other || other == 0 || cur == 0xD || cur == 0x20)
            {
                int state = buttonType_148;
                pressKey_2c4 = 0;
                if (state != 2)
                    isDown_204 = 0;
                SetRedraw_20(1);
                int* sub = (int*)render_area_20;
                g_61C2F4(sub[1], 0xF, 0, 0);
                int less = g_61C2C0(0x10) < 0;
                Fire_4B0C30(less);
                return 1;
            }
        }
    }
    return TPanel::M_4A0CD0(a1, a2, a3, a4);
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x4B0BA0)
int TButtonPanel::HitTest_4B0BA0(int x, int y)
{
    if (!Contains_CC(x, y))
        return 0;
    if (field_19c == 0)
    {
        short idx = curState_202;
        TShape* p = *(TShape**)((char*)this + idx * 4 + 0x158);
        if (p)
        {
            return p->Hit_51EC30(x - shapeX_194 - x_0c, y - shapeY_198 - y_10,
                                 *(short*)((char*)this + idx * 2 + 0x17c),
                                 0, 0, 1) != 0;
        }
    }
    return 1;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0C30 — fire: advance a multi-state (3) button or toggle (2), pick the
// notify ids (override pair, state-0 pair for toggles, else per-state), tell
// the parent (code 3, plus code 1 when +0x150 is 1) or post WM_COMMAND.
MATCH_FUNC(0x4B0C30)
void TButtonPanel::Fire_4B0C30(int a1)
{
    int id1;
    int id2;
    if (buttonType_148 == 3)
    {
        short s = curState_202;
        if (s == stateCount_200 - 1)
            SetState_F4(0);
        else
            SetState_F4(s + 1);
    }
    else if (buttonType_148 == 2)
        SelectRadio_4AF870();
    if (a1 != 0 && (overrideId1_140 != 0 || overrideId2_144 != 0))
    {
        id1 = overrideId1_140;
        id2 = overrideId2_144;
    }
    else if (buttonType_148 == 2)
    {
        id1 = notifyId1_f8[0];
        id2 = notifyId2_11c[0];
    }
    else
    {
        id1 = notifyId1_f8[curState_202];
        id2 = notifyId2_11c[curState_202];
    }
    if (parent_40 != 0)
        parent_40->Notify_C4(this, 3, id1, id2);
    if (field_150 == 1)
    {
        if (parent_40 != 0)
            parent_40->Notify_C4(this, 1, id1, id2);
        return;
    }
    if (id1 != 0 || id2 != 0)
    {
        int* sub = (int*)render_area_20;
        g_61C2F4(sub[1], 0x111, id1, id2);
    }
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0D30 — right-fire: step a multi-state button back (wrapping), toggle a
// two-state one, notify the parent (6, plus 4 when +0x150 is 1) or post
// WM_COMMAND when the current state has ids.
MATCH_FUNC(0x4B0D30)
void TButtonPanel::RightFire_4B0D30(int a1)
{
    int id1;
    int id2;
    if (buttonType_148 == 3)
    {
        short s = curState_202;
        if (s <= 0)
            SetState_F4(stateCount_200 - 1);
        else
            SetState_F4(s - 1);
    }
    else if (buttonType_148 == 2)
        SelectRadio_4AF870();
    if (a1 != 0 && ((id1 = overrideId1_140) != 0 || overrideId2_144 != 0))
        id2 = overrideId2_144;
    else
    {
        id1 = notifyId1_f8[curState_202];
        id2 = notifyId2_11c[curState_202];
    }
    if (parent_40 != 0)
        parent_40->Notify_C4(this, 6, id1, id2);
    if (field_150 == 1)
    {
        if (parent_40 != 0)
            parent_40->Notify_C4(this, 4, id1, id2);
        return;
    }
    if (notifyId1_f8[curState_202] != 0 || notifyId2_11c[curState_202] != 0)
    {
        int* sub = (int*)render_area_20;
        g_61C2F4(sub[1], 0x111, id1, id2);
    }
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0E30 — cancel: drop capture, clear +0x2C4, unpress and redraw.
MATCH_FUNC(0x4B0E30)
void TButtonPanel::Cancel_4B0E30()
{
    Hook_4A1CD0();
    pressKey_2c4 = 0;
    if (isDown_204 != 0)
    {
        if (buttonType_148 != 2)
            isDown_204 = 0;
        SetRedraw_20(1);
    }
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0E70 — force-cancel: like 0x4B0E30 but always unpresses (no +0x148
// latched-state check) before the redraw.
MATCH_FUNC(0x4B0E70)
void TButtonPanel::ForceCancel_4B0E70()
{
    Hook_4A1CD0();
    pressKey_2c4 = 0;
    if (isDown_204 != 0)
    {
        isDown_204 = 0;
        SetRedraw_20(1);
    }
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

MATCH_FUNC(0x4B0EA0)
void THotkeyTable::M_4B0EA0(int a1)
{
    field_2cc = a1;
    if (a1 == -1) {
        field_154 = 0;
    } else {
        field_154 = g_game_6645c4->Sound_41F6E0(a1);
    }
}

#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x4B0EE0)
void TButtonPanel::ReleaseSound_4B0EE0()
{
    if (sound_154 != 0)
        sound_154 = 0;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x4B0F00 — resolve the +0x2CC sound id into the +0x154 sound object.
MATCH_FUNC(0x4B0F00)
int TButtonPanel::LoadSound_4B0F00()
{
    if (soundId_2cc != -1)
        sound_154 = g_game_6645c4->Sound_41F6E0(soundId_2cc);
    return 1;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

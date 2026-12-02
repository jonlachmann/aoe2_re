// Clipped horizontal span fill on a draw surface (the software font renderer's
// glyph path — see docs/bringup_log.md). Field names are provisional until the
// owning class is decompiled.
#include <string.h>
#include <stdlib.h>
#include "Function.hpp"

// Display-surface driver object (field_3C / field_0 of TDrawArea): a vtable
// pointer at +0 and a type tag byte at +0x3C.
struct DDVtbl {
    char pad_00[0x08];
    int (__stdcall *fn_08)(void* self);                 // +0x08 Release
    char pad_0C[0x14 - 0x0C];
    int (__stdcall *fn_14)(void* self, void* dst, void* src, void* srcr, int flags, void* fx);  // +0x14 Blt
    int (__stdcall *fn_18)(void* self, void* desc, void* out, void* outer);  // +0x18 CreateSurface (IDirectDraw)
    char pad_1C[0x30 - 0x1C];
    int (__stdcall *fn_30)(void* self, void* desc);     // +0x30 GetDisplayMode (IDirectDraw)
    char pad_34[0x44 - 0x34];
    int (__stdcall *fn_44)(void* self, int* out);       // +0x44 GetDC
    char pad_48[0x58 - 0x48];
    int (__stdcall *fn_58)(void* self, void* desc);     // +0x58 GetSurfaceDesc
    char pad_5C[0x60 - 0x5C];
    int (__stdcall *fn_60)(void* self);                 // +0x60 IsLost
    int (__stdcall *fn_64)(void* self, int arg1, void* desc, int flags, int event);  // +0x64 Lock
    int (__stdcall *fn_68)(void* self, int dc);         // +0x68 ReleaseDC
    int (__stdcall *fn_6C)(void* self);                 // +0x6C Restore
    char pad_70[0x74 - 0x70];
    int (__stdcall *fn_74)(void* self, int entry, void* entries);  // +0x74 SetColorKey
    char pad_78[0x80 - 0x78];
    int (__stdcall *fn_80)(void* self, void* bits);     // +0x80 Unlock
};
struct DDObj {
    DDVtbl* lpVtbl;           // +0x00
    char pad_04[0x18 - 0x04];
    DDObj* field_18;          // +0x18 IDirectDraw (on the draw-system object)
    DDObj* field_1C;          // +0x1C primary surface (on the draw-system object)
    char pad_20[0x28 - 0x20];
    unsigned char field_28;   // +0x28 flags (bit 0: system-memory surfaces)
    char pad_29[0x2C - 0x29];
    int field_2C;             // +0x2C display width
    int field_30;             // +0x30 display height
    char pad_34[0x3C - 0x34];
    unsigned char type_3C;    // +0x3C

    void Lost_45F0A0(int hr);
    void Fail_45F0F0(int hr);
    int Error_45F1A0(int hr);
    void Error_45F3F0(int hr);
};

// Clip-span builder allocated by TDrawArea::SetClipBounds_460740.
#include "sim/C_cluster_522EB0.hpp"
#include "gfx/TDrawArea.hpp"


// Records the display mode in field_EC; a zero mode resets field_FC to 0xff,
// otherwise the driver object is told the new 8-bit palette index.
// Looks like DirectDraw: fn_74 is IDirectDrawSurface::SetColorKey(DDCKEY_SRCBLT,
// &DDCOLORKEY{flag, flag}).
// WIP: differs only in the 3 failure jumps (je/je/jne at +0x20/+0x26/+0x30).
// The original lays out [main path, call, exit, 0xff block + dup'd exit] and
// they hit the exit right after the call. Ours always puts the exit block last,
// after the 0xff block, so they jump to +0x59. Tried, all give the same 3
// bytes: if/else either way round, early returns, goto either way, switch,
// do/while(0)+break, while/for, nested or || guards, an inline helper, a real
// COM virtual. Not the compiler: SP3 (c2.dll 12.00.8447, the rich header's
// version) gives the same 3 bytes for every variant.
// More tries, same 3 bytes: split `if (mode) FC = flag; else {FC = 0xff; return;}`
// then the checks (and early-return form), explicit `return` at the end of the
// then-block, `int r = call; if (r) return;`, `(field_EC = mode) != 0`,
// bool temp, nested ifs via local DDObj* copies, function-scope entries,
// unsigned long[2] from field_FC, `FC = (uchar)mode - 1`, #pragma optimize
// a/w/p. Worse: ctor-initialised CK struct (+1 byte; with a dtor +51 for the EH
// frame), per-branch field_EC stores, goto-to-tail / zero-first (put the 0xff
// block first), optimize g/y/s off/on. Note: the fail jumps target the
// epilogue copy right after the call; ours targets the copy after the 0xff block.
WIP_FUNC(0x460EC0)
void TDrawArea::SetMode_460EC0(int mode, unsigned char flag)
{
    field_EC = mode;
    if (mode) {
        field_FC = flag;
        if (field_3C != 0) {
            if (field_0 != 0) {
                if (field_0->type_3C == 2) {
                    int entries[2];
                    entries[0] = flag;
                    entries[1] = flag;
                    field_3C->lpVtbl->fn_74(field_3C, 8, entries);
                }
            }
        }
        return;
    }
    field_FC = 0xff;
    return;
}

// DirectDraw surface description / blit-effects blocks used by the surface
// (re)builders below (DDSURFACEDESC 0x6C, DDBLTFX 0x64).
struct DDSDesc {
    int dwSize;               // +0x00
    int dwFlags;              // +0x04
    int dwHeight;             // +0x08
    int dwWidth;              // +0x0C
    char pad_10[0x54 - 0x10];
    int dwRGBBitCount;        // +0x54 ddpfPixelFormat.dwRGBBitCount
    char pad_58[0x68 - 0x58];
    int dwCaps;               // +0x68 ddsCaps
};
struct DDBltFx {
    int dwSize;               // +0x00
    char pad_04[0x50 - 0x04];
    int dwFillColor;          // +0x50
    char pad_54[0x64 - 0x54];
};


// Constructor body: clears every field, keeps a2 at +0xE4, allocates the
// 0x428-byte BITMAPINFO block at +0x0C and strdups the name into +0xB0.
MATCH_FUNC(0x45F8E0)
TDrawArea* TDrawArea::Init_45F8E0(char* name, int a2)
{
    field_0 = 0;
    field_4 = 0;
    field_3C = 0;
    field_E8 = 0;
    field_38 = 0;
    field_C = 0;
    field_10 = 0;
    field_14 = 0;
    Bits = 0;
    Width = 0;
    Height = 0;
    Pitch = 0;
    field_EC = 0;
    field_FC = 0xff;
    field_AC = 0;
    field_F4 = 0;
    field_F0 = 0;
    field_E4 = a2;
    ClipLeft = 0;
    ClipTop = 0;
    ClipRight = 0;
    ClipBottom = 0;
    field_B4 = 0;
    field_BC = 0;
    field_C0 = 0;
    field_DC = 0;
    field_F8 = 0;
    field_C4 = 0;
    field_D4 = 0;
    field_D8 = 0;
    field_E0 = 0;
    field_100 = 0;
    field_104 = 0;
    memset(field_40, 0, 0x6c);
    field_C = (int*)calloc(1, 0x428);
    Orientation = 1;
    field_CC = 0;
    field_D0 = 0;
    field_C8 = 0;
    int len = strlen(name);
    if (len > 0) {
        Name = (char*)malloc(len + 1);
        strcpy(Name, name);
    } else
        Name = 0;
    return this;
}

// Restores a lost surface. Returns 0 when nothing is lost, 1 when the display
// mode no longer matches, 2 after a restore/rebuild, 3 on failure.
MATCH_FUNC(0x45FC30)
char TDrawArea::Restore_45FC30()
{
    DDSDesc sd;
    DDBltFx fx;
    if (field_0 == 0 || field_0->type_3C != 2)
        return 0;
    if (field_3C == 0)
        return 3;
    int r = field_3C->lpVtbl->fn_60(field_3C);
    if (r == 0)
        return 0;
    field_0->Lost_45F0A0(r);
    memset(&sd, 0, 0x6c);
    sd.dwSize = 0x6c;
    if (field_0->field_18->lpVtbl->fn_30(field_0->field_18, &sd) == 0) {
        if (sd.dwWidth != field_0->field_2C || sd.dwHeight != field_0->field_30
            || sd.dwRGBBitCount != 8)
            return 1;
    }
    r = field_3C->lpVtbl->fn_6C(field_3C);
    if (r != 0) {
        if (r == 0x8876024b || r == 0x8007000e) {
            field_3C->lpVtbl->fn_08(field_3C);
            field_3C = 0;
            SetSize_45FED0(Width, Height, 0);
            if (field_3C != 0)
                return 2;
            SetSize_45FED0(Width, Height, 0);
        }
        field_0->Fail_45F0F0(r);
        return 3;
    }
    fx.dwSize = 0x64;
    fx.dwFillColor = 0;
    field_3C->lpVtbl->fn_14(field_3C, 0, 0, 0, 0x1000400, &fx);
    field_F4 = 1;
    return 2;
}

// Locks the draw area's pixels for drawing. A type-1 GDI driver or an already
// locked area returns Bits; a missing secondary surface returns 0. The Lock
// goes through the secondary surface's vtable slot +0x64 and fills the
// DDSURFACEDESC at +0x40 (its lpSurface at +0x64 becomes Bits). Then the
// pitch/row pointers are refreshed.
MATCH_FUNC(0x45FD90)
int TDrawArea::Lock_45FD90(int unused, int flags)
{
    (void)unused;
    if (!(field_0 != 0 && field_0->type_3C == 1)) {
        if (field_3C == 0)
            return 0;
        if (Bits != 0)
            return (int)Bits;
        if (field_38 != 0)
            return 0;
        // Two call sites, not one call with `flags != 0`: VC6 cross-jumps the
        // identical tails, leaving only `push 1` / `push 0` in the arms. A single
        // call with a 0/1 argument becomes setne instead.
        int r;
        if (flags != 0)
            r = field_3C->lpVtbl->fn_64(field_3C, 0, field_40, 1, 0);
        else
            r = field_3C->lpVtbl->fn_64(field_3C, 0, field_40, 0, 0);
        if (r != 0)
            return 0;
        Bits = field_64;
        UpdatePitch_460620();
        if (Bits != field_B4)
            BuildRowPtrs_460490();
    }
    return (int)Bits;
}

// Unlocks the draw area's pixel buffer: releases the Lock (secondary-surface
// vtable slot +0x80) and clears Bits. The type-1 GDI path and a lockless area
// do nothing.
MATCH_FUNC(0x45FE10)
void TDrawArea::Unlock_45FE10(int unused)
{
    (void)unused;
    if (field_0 == 0 || field_0->type_3C != 1) {
        if (field_3C != 0 && Bits != 0) {
            field_3C->lpVtbl->fn_80(field_3C, Bits);
            Bits = 0;
        }
    }
}

// Releases the HDC a GetDC call left at +0x38 (secondary-surface vtable slot
// +0x68 = ReleaseDC). The type-1 GDI path and a no-DC area do nothing.
MATCH_FUNC(0x45FEA0)
void TDrawArea::ReleaseDC_45FEA0(int unused)
{
    (void)unused;
    if (field_0 == 0 || field_0->type_3C != 1) {
        if (field_3C != 0 && field_38 != 0) {
            field_3C->lpVtbl->fn_68(field_3C, field_38);
            field_38 = 0;
        }
    }
}

// Gets an HDC for text drawing on this area (used by pnl_btn/pnl_txt GDI text).
// A type-1 driver (a GDI draw area) returns its cached HDC at +0x38; otherwise
// the secondary surface (field_3C) gets the DC through its vtable slot +0x44.
// A locked pixel buffer (Bits) means software drawing, so no HDC (0).
MATCH_FUNC(0x45FE50)
int TDrawArea::GetDC_45FE50(int unused)
{
    (void)unused;
    if (field_0 != 0 && field_0->type_3C == 1)
        return field_38;
    if (field_3C == 0)
        return 0;
    if (field_38 == 0) {
        if (Bits != 0)
            return 0;
        field_3C->lpVtbl->fn_44(field_3C, &field_38);
        return field_38;
    }
    return field_38;
}

// Resizes the draw area: rebuilds the offscreen DirectDraw surface (or adopts
// the draw system's primary), refreshes pitch/row pointers and clip rect, then
// rebuilds the clip-span object for the new size.
MATCH_FUNC(0x45FED0)
void TDrawArea::SetSize_45FED0(int w, int h, int extra)
{
    // Not a GDI (type-1) area, and the draw system has an IDirectDraw. The
    // null test is repeated in the original.
    if (!(field_0 != 0 && field_0->type_3C == 1) && field_0 != 0 && field_0->field_18 != 0) {
        if (w == 0 || h == 0)
            goto clip;
        if (w == Width && h == Height && field_3C != 0)
            goto clip;
        if (w < 1)
            w = 1;
        if (h < 1)
            h = 1;
        int hh = h + 10;
        if (extra == 0)
            hh = h;
        field_F8 = extra;
        field_C[1] = w;
        if (Orientation == 1)
            field_C[2] = -hh;
        else
            field_C[2] = hh;
        Width = w;
        Height = h;
        if (field_F0 == 0) {
            if (field_3C != 0) {
                field_3C->lpVtbl->fn_08(field_3C);
                field_3C = 0;
                memset(field_40, 0, 0x6c);
                Pitch = 0;
                field_E8 = 0;
            }
            DDSDesc sd;
            memset(&sd, 0, 0x6c);
            sd.dwSize = 0x6c;
            sd.dwFlags = 7;
            if ((field_0->field_28 & 1) || extra != 0 || field_E4 != 0)
                sd.dwCaps = 0x840;
            else
                sd.dwCaps = 0x40;
            sd.dwHeight = hh;
            sd.dwWidth = Width;
            if (field_0->field_18->lpVtbl->fn_18(field_0->field_18, &sd, &field_3C, 0) == 0) {
                *(int*)field_40 = 0x6c;
                int r = field_3C->lpVtbl->fn_58(field_3C, field_40);
                if (r == 0) {
                    UpdatePitch_460620();
                    BuildRowPtrs_460490();
                    DDBltFx fx;
                    fx.dwSize = 0x64;
                    fx.dwFillColor = 0;
                    field_3C->lpVtbl->fn_14(field_3C, 0, 0, 0, 0x1000400, &fx);
                } else
                    field_0->Error_45F3F0(r);
            }
        } else
            field_3C = field_0->field_1C;
        SetClipRect_460660(0);
        Fill_460180(0, 0);
    }
clip:
    if (field_CC != 0)
        delete field_CC;
    field_CC = new TClipSpan(w, h);
    for (int y = 0; y < h; y++)
        field_CC->ClipSpan_5230F0(0, w - 1, y);
    field_D0 = field_CC;
}

// MFILL switch (0x65299C): nonzero = fill here, 0 = defer to 0x460360.
extern int g_65299c;

// Fills rect a1 (inclusive {l,t,r,b}, whole area when 0) with colour a2: a
// GDI (type-1) area memsets its DIB rows clipped to the area, a DirectDraw
// area colour-fills its +0x3C surface (errors go to 0x45F1A0).
// MATCHED: the DD rect is a struct copy (*a1, then right/bottom ++), which
// puts the surface in ecx so VC6 tail-merges the two Blt calls; the GDI row
// pointer reads the Bits member directly (a cached local reorders the adds).
struct DARect460180 { int l, t, r, b; };
MATCH_FUNC(0x460180)
void TDrawArea::Fill_460180(int* a1, int a2)
{
    DDBltFx fx;
    if (g_65299c == 0) {
        Fill_460360(a1, a2);
        return;
    }
    if (field_0 != 0 && field_0->type_3C == 1) {
        if (Bits == 0)
            return;
        int* r = (int*)a1;
        if (r == 0) {
            memset(Bits, a2, Pitch * Height);
            return;
        }
        int l = r[0];
        int t = r[1];
        int rr = r[2];
        int b = r[3];
        if (l < 0)
            l = 0;
        else if (l >= Width)
            l = Width - 1;
        if (t < 0)
            t = 0;
        else if (t >= Height)
            t = Height - 1;
        if (rr < 0)
            rr = 0;
        else if (rr >= Width)
            rr = Width - 1;
        if (b < 0)
            b = 0;
        else if (b >= Height)
            b = Height - 1;
        if (rr <= l || b <= t)
            return;
        int w = rr - l + 1;
        unsigned char* p;
        int pitch;
        if (Orientation == 1) {
            pitch = Pitch;
            p = Bits + pitch * t + l;
        } else {
            pitch = Pitch;
            p = Bits + (Height - t - 1) * pitch + l;
            pitch = -pitch;
        }
        for (int y = t; y <= b; y++) {
            memset(p, a2, w);
            p += pitch;
        }
        return;
    }
    if (field_3C == 0)
        return;
    fx.dwSize = 0x64;
    fx.dwFillColor = a2;
    int hr;
    if (a1 == 0)
        hr = field_3C->lpVtbl->fn_14(field_3C, 0, 0, 0, 0x1000400, &fx);
    else {
        DARect460180 dr = *(DARect460180*)a1;
        dr.r++;
        dr.b++;
        hr = field_3C->lpVtbl->fn_14(field_3C, &dr, 0, 0, 0x1000400, &fx);
    }
    if (hr != 0)
        field_0->Error_45F1A0(hr);
}

// Stores one dword at +0xC8 (a mode/index setter). No calls.
MATCH_FUNC(0x461B40)
void TDrawArea::Set_461B40(int v)
{
    field_C8 = v;
}

// Copies 256 dwords from [(driver object +0xb8) + 4*i] to dest[4*i].
MATCH_FUNC(0x461C70)
void TDrawArea::CopyPalette_461C70(int* dest)
{
    for (int i = 0; i < 256; i++)
        dest[i] = ((int*)((char*)field_0 + 0xb8))[i];
}

// (Re)builds the row-pointer table field_BC from Bits: entry i is the start
// of row i, honoring Orientation and field_F8. Refreshes the rotated copy.
MATCH_FUNC(0x460490)
void TDrawArea::BuildRowPtrs_460490()
{
    int size = Height * 4;
    if (size != field_DC) {
        if (field_BC)
            free(field_BC);
        field_BC = (int*)malloc(size);
        field_DC = size;
        field_C0 = field_BC;
    }
    unsigned char* row;
    int step;
    if (Orientation == 1 || field_F8 != 0) {
        if (field_F8 == 0)
            row = Bits;
        else
            row = Bits + Pitch * 5;
        step = Pitch;
        if (field_F8 != 0)
            step = Width;
    } else {
        row = Bits + (Height - 1) * Pitch;
        step = -Pitch;
    }
    for (int i = 0; i < Height; i++) {
        field_BC[i] = (int)row;
        row += step;
    }
    if (field_C4 != 0)
        RotateRowPtrs_460570(field_D4, field_D8);
    field_B4 = Bits;
}

// Rebuilds the rotated row-pointer array (field_C4) from the cached row table
// (field_BC): entry i becomes src[(dy+i) wrapped] + dx. Remembers dx/dy in
// field_D4/field_D8.
MATCH_FUNC(0x460570)
void TDrawArea::RotateRowPtrs_460570(int dx, int dy)
{
    int size = Height * 4;
    if (size == 0 || !field_F8)
        return;
    if (dx < 0 || dy < 0)
        return;
    if (size != field_E0) {
        if (field_C4)
            free(field_C4);
        field_C4 = (int*)malloc(size);
        field_E0 = size;
    }
    int row = dy;
    for (int i = 0; i < Height; i++) {
        field_C4[i] = field_BC[row] + dx;
        row++;
        if (row >= Height)
            row = 0;
    }
    field_D4 = dx;
    field_D8 = dy;
    field_C0 = field_C4;
}

// Copies the pending pitch (field_50) into Pitch and the descriptor block,
// then records in field_E8 whether bit 0x800 of the status word is clear.
MATCH_FUNC(0x460620)
void TDrawArea::UpdatePitch_460620()
{
    Pitch = field_50;
    field_C[1] = Pitch;
    if (field_A8 & 0x800) {
        field_E8 = 0;
        return;
    }
    field_E8 = 1;
}

MATCH_FUNC(0x460650)
int TDrawArea::GetPitch_460650()
{
    return Pitch;
}

// Copies a clip rect (4 dwords: l, t, r, b) into the clip fields, clamping
// each axis to the surface; a null rect selects the whole surface. Then
// hands the bounds to SetClipBounds_460740.
MATCH_FUNC(0x460660)
void TDrawArea::SetClipRect_460660(const int* rect)
{
    if (rect != 0) {
        ClipLeft = rect[0];
        ClipTop = rect[1];
        ClipRight = rect[2];
        ClipBottom = rect[3];
        if (ClipLeft < 0)
            ClipLeft = 0;
        else if (ClipLeft > Width - 1)
            ClipLeft = Width - 1;
        if (ClipRight < 0)
            ClipRight = 0;
        else if (ClipRight > Width - 1)
            ClipRight = Width - 1;
        if (ClipTop < 0)
            ClipTop = 0;
        else if (ClipTop > Height - 1)
            ClipTop = Height - 1;
        if (ClipBottom < 0)
            ClipBottom = 0;
        else if (ClipBottom > Height - 1)
            ClipBottom = Height - 1;
        if (ClipRight < ClipLeft) {
            int t = ClipRight;
            ClipRight = ClipLeft;
            ClipLeft = t;
        }
        if (ClipBottom < ClipTop) {
            int t = ClipBottom;
            ClipBottom = ClipTop;
            ClipTop = t;
        }
    } else {
        ClipLeft = 0;
        ClipTop = 0;
        ClipRight = Width - 1;
        ClipBottom = Height - 1;
    }
    SetClipBounds_460740(ClipLeft, ClipTop, ClipRight, ClipBottom);
}

// Stores the (already clamped) clip bounds, rebuilds the clip-span object when
// the surface height changed (delete + new), then re-initialises it and clips
// every row in the band. The EH frame and state variable come from `new
// TClipSpan`: the memory must be freed if the ctor throws, and only /GX makes
// VC6 emit that frame.
//
// WIP: 310/310 bytes, same instructions; only the registers VC6 picks for the
// call-argument preloads differ (a free-register "rotation phase"). Original
// vs ours: first temp field_50->eax vs ecx; ctor args Height/W -> ecx,edx vs
// edx,ecx; SetRect args bottom/right/top/left -> eax,ecx,edx,eax vs
// edx,eax,ecx,edx; loop ClipSpan right/left -> ecx,edx vs eax,ecx; tail1
// field_CC -> eax vs edx; tail2 -> ecx vs eax (and the original schedules
// `pop edi` before the field_D0 store, so its fs restore reads [esp+4]).
// Tried, all leave the phase: operand order (Height != field->field_50 both
// ways; swap fixes load order only), for/++y/while/do-while loop forms
// (identical output), nested ifs, `if (!field_CC)`, local TClipSpan* copies
// (worse), moving definitions into address order (no effect), the full SP3
// VC98 tree (c2.dll 12.00.8447 - identical output to SP5). Struct/layout and
// callees verified against the asm; only allocation differs.
// More tries, all keep the phase (25 diff lines): callee return types int /
// uchar / TClipSpan* for Begin/SetRect/ClipSpan, a dead `int dummy = Width`,
// `TClipSpan* s = new ...; field_CC = s;`, function-scope y + while,
// `register int y`, a 4-int CRect member set field-by-field from a by-value
// CRect param (whole-struct `Clip = r` is +5 bytes, worse), #pragma optimize
// w (same), a/g/y/t/s (all worse). Reversed param-store order and an `old`
// local are worse. The arg-preload registers are offset by one in the
// eax/ecx/edx rotation from the first ctor-arg load onward.
WIP_FUNC(0x460740)
void TDrawArea::SetClipBounds_460740(int left, int top, int right, int bottom)
{    ClipLeft = left;
    ClipTop = top;
    ClipRight = right;
    ClipBottom = bottom;
    if (field_CC != 0 && Height != field_CC->field_50) {
        delete field_CC;
        field_CC = 0;
    }
    if (field_CC == 0)
        field_CC = new TClipSpan(Width, Height);
    field_CC->Begin_523060();
    field_CC->SetRect_522FF0(ClipLeft, ClipTop, ClipRight, ClipBottom);
    for (int y = ClipTop; y <= ClipBottom; y++)
        field_CC->ClipSpan_5230F0(ClipLeft, ClipRight, y);
    field_D0 = field_CC;

}


// 0x460880 — copy rect (inclusive; null = whole area) of this area to dst at
// (x, y). A GDI pair (type 1) goes through the software blitters 0x445850 /
// 0x445AC0 (transparent when field_EC && trans); otherwise both surfaces are
// clipped by hand and IDirectDrawSurface::Blt'd (DDBLT_WAIT, +KEYSRC).
struct DARect460880 { int left, top, right, bottom; };
extern "C" __declspec(dllimport) int __stdcall SetRect(DARect460880* r, int l, int t, int rr, int b);
extern "C" void sub_445AC0(int* dblk, unsigned char* dbits, int* dclip, int x, int y,
                           int w, int h, int* sblk, unsigned char* sbits, int a10,
                           int sl, int st, int sw, int sh, int a15, int a16, int a17,
                           int a18);
extern "C" void sub_445850(int* dblk, unsigned char* dbits, int* dclip, int x, int y,
                           int w, int h, int* sblk, unsigned char* sbits,
                           int sl, int st, int sw, int sh, int a14, int a15, int a16);
extern int g_66c9b0;
extern int g_66c9b4;
// WIP: 864 vs 865 bytes. Left: (1) `lea ebx,[ecx+edi]` for l+w (ours
// [edi+ecx]; `w + l`, `Width < l + w`, `l + w - 1 >= Width`, swapping the two
// clamps don't fix it); (2) in the Blt tail VC6 hoists 0 into edi (`xor edi,edi`,
// `push edi`, `cmp eax,edi`) where the original uses immediates/`test`. Dropping
// one zero use (the first g_66c9b4 = 0) removes the hoist, so it's a use-count
// threshold. Tried: volatile/long/unsigned/void* globals, an int fx param, a
// ternary, a DDObj* local, nested-if form, the hr==0 || Error()==0 tail (that
// one fixed the branch targets). Merging the two GDI calls into if/else with
// one shared `g_66c9b4 = 0` removed the same hoist there.
WIP_FUNC(0x460880)
void TDrawArea::Blt_460880(TDrawArea* dst, int x, int y, int* rect, int trans)
{
    if (field_0 != 0 && field_0->type_3C == 1) {
        if (Bits == 0 || dst == 0 || dst->Bits == 0)
            return;
        int l, t, w, h;
        if (rect == 0) {
            w = Width;
            h = Height;
            l = 0;
            t = 0;
        } else {
            l = rect[0];
            t = rect[1];
            w = rect[2] - l + 1;
            h = rect[3] - t + 1;
        }
        if (l + w > Width)
            w = Width - l;
        if (t + h > Height)
            h = Height - t;
        if (field_EC != 0 && trans != 0)
            sub_445AC0(dst->field_C, dst->Bits, &dst->ClipLeft, x, y, w, h,
                       field_C, Bits, 0, l, t, w, h, 1, 0, 0, field_FC);
        else
            sub_445850(dst->field_C, dst->Bits, &dst->ClipLeft, x, y, w, h,
                       field_C, Bits, l, t, w, h, 1, 0, 0);
        g_66c9b4 = 0;
        return;
    }
    if (field_3C == 0 || dst == 0 || dst->field_3C == 0)
        return;
    DARect460880 s;
    DARect460880 d;
    if (rect == 0) {
        s.left = 0;
        s.top = 0;
        s.right = Width - 1;
        s.bottom = Height - 1;
    } else {
        s.left = rect[0];
        s.top = rect[1];
        s.right = rect[2];
        s.bottom = rect[3];
    }
    s.right++;
    s.bottom++;
    SetRect(&d, x, y, x + s.right - s.left, y + s.bottom - s.top);
    if (s.left < 0) {
        int o = -s.left;
        s.left = 0;
        d.left += o;
    }
    if (s.top < 0) {
        int o = -s.top;
        s.top = 0;
        d.top += o;
    }
    if (s.right > Width) {
        int o = s.right - Width;
        s.right -= o;
        d.right -= o;
    }
    if (s.bottom > Height) {
        int o = s.bottom - Height;
        s.bottom -= o;
        d.bottom -= o;
    }
    if (d.left < dst->ClipLeft) {
        int o = dst->ClipLeft - d.left;
        d.left += o;
        s.left += o;
    }
    if (d.top < dst->ClipTop) {
        int o = dst->ClipTop - d.top;
        d.top += o;
        s.top += o;
    }
    if (d.right > dst->ClipRight + 1) {
        int o = d.right - dst->ClipRight - 1;
        d.right -= o;
        s.right -= o;
    }
    if (d.bottom > dst->ClipBottom + 1) {
        int o = d.bottom - dst->ClipBottom - 1;
        d.bottom -= o;
        s.bottom -= o;
    }
    if (d.left >= d.right || d.top >= d.bottom || s.left >= s.right || s.top >= s.bottom)
        return;
    g_66c9b0 = 1;
    int hr;
    if (field_EC != 0 && trans != 0)
        hr = dst->field_3C->lpVtbl->fn_14(dst->field_3C, &d, field_3C, &s, 0x1008000, 0);
    else
        hr = dst->field_3C->lpVtbl->fn_14(dst->field_3C, &d, field_3C, &s, 0x1000000, 0);
    g_66c9b0 = hr;
    g_66c9b4 = 0;
    if (hr == 0 || (g_66c9b4 = field_0->Error_45F1A0(hr)) == 0)
        g_66c9b4 = 0;
}

// One opaque run of a row's span list: inclusive [start, end] columns.
struct TSpan {
    TSpan* next;              // +0x00
    int field_4;              // +0x04
    int start;                // +0x08
    int end;                  // +0x0C
};

// 0x460BF0 — copy the source rect to dst at (dx, dy), only the columns listed
// in each source row's span list (spans[y]); rows clipped to dst's height. A
// type-2 surface is locked first. Hand-written asm row/span loop.
MATCH_FUNC(0x460BF0)
void TDrawArea::CopySpans_460BF0(TDrawArea* dst, int dx, int dy, int* rect, TSpan** spans)
{
    if (rect[0] < 0 || rect[0] > rect[2] || rect[2] >= Width)
        return;
    if (rect[1] < 0 || rect[1] > rect[3] || rect[3] >= Height)
        return;
    int h = rect[3] - rect[1] + 1;
    if (dx < 0 || dx >= dst->Width)
        return;
    if (dy < 0 || dy >= dst->Height)
        return;
    if (dy + h > dst->Height)
        h = dst->Height - dy;
    if (field_0 && field_0->type_3C == 2) {
        if (!dst->Lock_45FD90(0x6529c8, 1))
            return;
    }
    int srcX = rect[0];
    int dstX = dx;
    int srcY = rect[1];
    int dstY = dy;
    int* srcRows = field_C0;
    int* dstRows = dst->field_C0;
#ifndef MATCHED_NATIVE
    __asm {
        push esi
        push edi
        push ebx
        cld
    row_loop:
        mov eax, srcY
        mov ebx, dstY
        mov esi, srcRows
        mov edi, dstRows
        mov esi, [esi+eax*4]
        mov edi, [edi+ebx*4]
        add esi, srcX
        add edi, dstX
        mov ebx, spans
        mov ebx, [ebx+eax*4]
        or ebx, ebx
        je next_row
    span_loop:
        push esi
        push edi
        mov eax, [ebx+8]
        add esi, eax
        add edi, eax
        mov ecx, [ebx+0xc]
        sub ecx, eax
        inc ecx
        mov eax, ecx
        sub ecx, edi
        sub ecx, eax
        and ecx, 3
        sub eax, ecx
        jle tail
        rep movsb
        mov ecx, eax
        and eax, 3
        shr ecx, 2
        rep movsd
    tail:
        add ecx, eax
        rep movsb
        pop edi
        pop esi
        mov ebx, [ebx]
        or ebx, ebx
        jne span_loop
    next_row:
        inc srcY
        inc dstY
        dec h
        jne row_loop
        pop ebx
        pop edi
        pop esi
    }
#endif
}

// Writes one clipped pixel. Returns void.
MATCH_FUNC(0x460F20)
void TDrawArea::SetPixel_460F20(int x, int y, int color)
{
    if (!Bits)
        return;
    if (x < ClipLeft || x > ClipRight)
        return;
    if (y < ClipTop || y > ClipBottom)
        return;
    if (Orientation == 1)
        Bits[Pitch * y + x] = (unsigned char)color;
    else
        Bits[(Height - y - 1) * Pitch + x] = (unsigned char)color;
}

// Address of pixel (x, y), or 0 when the surface has no bits.
MATCH_FUNC(0x460F80)
unsigned char* TDrawArea::GetPixelPtr_460F80(int x, int y)
{
    if (!Bits)
        return 0;
    if (Orientation == 1)
        return Bits + Pitch * y + x;
    return Bits + (Height - y - 1) * Pitch + x;
}

// Strokes the outline of the rectangle (x0,y0)-(x1,y1) inclusive; the corner
// coordinates are swapped so x0/y0 are the top-left. Returns void.
MATCH_FUNC(0x461130)
void TDrawArea::FrameRect_461130(int x0, int y0, int x1, int y1, int color)
{
    if (x0 > x1) {
        int t = x0;
        x0 = x1;
        x1 = t;
    }
    if (y0 > y1) {
        int t = y0;
        y0 = y1;
        y1 = t;
    }
    int w = x1 - x0 + 1;
    if (w < 1)
        return;
    int h = y1 - y0 + 1;
    if (h < 1)
        return;
    HLine_461370(x0, y0, w, color);
    HLine_461370(x0, y1, w, color);
    VLine_461400(x0, y0, h, color);
    VLine_461400(x1, y0, h, color);
}

// Fills `len` pixels of `color` on row y from column x, clipped to
// [ClipLeft,ClipRight]x[ClipTop,ClipBottom]. Returns void: the eax the original
// leaves behind is memset's result or clip-test garbage.
MATCH_FUNC(0x461370)
void TDrawArea::HLine_461370(int x, int y, int len, int color)
{
    if (!Bits)
        return;
    if (x > ClipRight)
        return;
    if (y < ClipTop || y > ClipBottom)
        return;
    if (x < ClipLeft) {
        len += x - ClipLeft;
        x = ClipLeft;
    }
    if (x + len - 1 > ClipRight)
        len = ClipRight - x + 1;
    if (len < 1)
        return;
    unsigned char* p;
    if (Orientation == 1)
        p = Bits + Pitch * y + x;
    else
        p = Bits + (Height - y - 1) * Pitch + x;
    memset(p, (unsigned char)color, len);
}

// Fills `len` pixels of `color` down column x from row y, clipped to
// [ClipLeft,ClipRight]x[ClipTop,ClipBottom]. Returns void.
MATCH_FUNC(0x461400)
void TDrawArea::VLine_461400(int x, int y, int len, int color)
{
    if (!Bits)
        return;
    if (x < ClipLeft || x > ClipRight)
        return;
    if (y > ClipBottom)
        return;
    if (y < ClipTop) {
        len += y - ClipTop;
        y = ClipTop;
    }
    if (y + len - 1 > ClipBottom)
        len = ClipBottom - y + 1;
    if (len < 1)
        return;
    int step;
    unsigned char* p;
    if (Orientation == 1) {
        p = Bits + Pitch * y + x;
        step = Pitch;
    } else {
        p = Bits + (Height - y - 1) * Pitch + x;
        step = -Pitch;
    }
    while (len > 0) {
        *p = (unsigned char)color;
        p += step;
        len--;
    }
}

// Fills the (sorted) rectangle (x0,y0)-(x1,y1) inclusive with `color`, clipped
// to the clip rectangle. One memset per row; row order follows Orientation.
//
// WIP: ours 224 bytes vs original 242. Same checks/order, but (a) the same
// free-register rotation phase as SetClipBounds_460740: the arg preloads land
// in x0->ebp vs ebx, y0->ebx vs edi, ClipTop->edi vs ebp; (b) the loop lacks
// the original's entry `jmp` over the width reload: the original keeps w in
// edx through the orientation branch, jumps to the first memset with edx, and
// reloads w from [esp+0x18] only on later iterations (0xd6), while ours
// reloads into eax every iteration at the loop head (that stub is the 18-byte
// size gap). Tried: do/while (240 bytes, h gets spilled, worse registers),
// for with a separate counter, function-scope `int t`. /GX on or off gives the
// identical body here (no EH in this function). Callees (memset 0x5FE3A0)
// verified; only allocation/layout differs.
// MATCHED: compute p before step in each orientation arm (as VLine_461400
// does). Then VC6 doesn't tail-merge `+ Bits + x0`, which frees the register
// phase and the width reload.
// 0x461640 — four-colour bevel: Bevel6_461760 with two bands (c0/c1 on the
// far sides, c3/c2 on the near sides).
MATCH_FUNC(0x461640)
void TDrawArea::Bevel4_461640(int x0, int y0, int x1, int y1, int c0, int c1,
                              int c2, int c3)
{
    if (x0 > x1) { int t = x0; x0 = x1; x1 = t; }
    if (y0 > y1) { int t = y0; y0 = y1; y1 = t; }
    int w = x1 - x0 + 1;
    if (w < 1) return;
    int h = y1 - y0 + 1;
    if (h < 1) return;
    HLine_461370(x0 + 1, y0, w - 1, c0);
    VLine_461400(x1, y0 + 1, h - 2, c0);
    HLine_461370(x0 + 2, y0 + 1, w - 3, c1);
    VLine_461400(x1 - 1, y0 + 2, h - 4, c1);
    HLine_461370(x0, y1, w, c3);
    VLine_461400(x0, y0, h - 1, c3);
    HLine_461370(x0 + 1, y1 - 1, w - 2, c2);
    VLine_461400(x0 + 1, y0 + 1, h - 3, c2);
}

// 0x461760 — six-colour raised bevel. The rectangle corners are normalised
// first (x0/x1 and y0/y1 swapped when reversed), then the two spans w/h are
// measured; either span below 1 leaves the area untouched. Twelve HLine/VLine
// calls draw the paired edge rows: the c0/c1/c2 bands on the far sides and the
// c5/c4/c3 bands on the near sides, each one pixel in from the previous.
// The colour arguments are 32-bit because the callers push the selected
// palette bytes as full stack dwords. MATCHED once written as plain swaps,
// early returns and the twelve calls with inline x0+k / y0+k arguments: VC6
// CSEs those itself (x0+1/x0+2 into the two locals, y0+1/y0+2 into the dead
// y0/c0 arg slots).
MATCH_FUNC(0x461760)
void TDrawArea::Bevel6_461760(int x0, int y0, int x1, int y1, int c0, int c1,
                              int c2, int c3, int c4, int c5)
{
    if (x0 > x1) { int t = x0; x0 = x1; x1 = t; }
    if (y0 > y1) { int t = y0; y0 = y1; y1 = t; }
    int w = x1 - x0 + 1;
    if (w < 1) return;
    int h = y1 - y0 + 1;
    if (h < 1) return;
    HLine_461370(x0 + 1, y0, w - 1, c0);
    VLine_461400(x1, y0 + 1, h - 2, c0);
    HLine_461370(x0 + 2, y0 + 1, w - 3, c1);
    VLine_461400(x1 - 1, y0 + 2, h - 4, c1);
    HLine_461370(x0 + 3, y0 + 2, w - 5, c2);
    VLine_461400(x1 - 2, y0 + 3, h - 6, c2);
    HLine_461370(x0, y1, w, c5);
    VLine_461400(x0, y0, h - 1, c5);
    HLine_461370(x0 + 1, y1 - 1, w - 2, c4);
    VLine_461400(x0 + 1, y0 + 1, h - 3, c4);
    HLine_461370(x0 + 2, y1 - 2, w - 4, c3);
    VLine_461400(x0 + 2, y0 + 2, h - 5, c3);
}

MATCH_FUNC(0x461490)
void TDrawArea::FillRect_461490(int x0, int y0, int x1, int y1, int color)
{    if (!Bits)
        return;
    if (x0 > x1) {
        int t = x0;
        x0 = x1;
        x1 = t;
    }
    if (y0 > y1) {
        int t = y0;
        y0 = y1;
        y1 = t;
    }
    if (x0 > ClipRight || x1 < ClipLeft || y0 > ClipBottom || y1 < ClipTop)
        return;
    if (x0 < ClipLeft)
        x0 = ClipLeft;
    if (x1 > ClipRight)
        x1 = ClipRight;
    if (y0 < ClipTop)
        y0 = ClipTop;
    if (y1 > ClipBottom)
        y1 = ClipBottom;
    int w = x1 - x0 + 1;
    int h = y1 - y0 + 1;
    if (w < 1)
        return;
    if (h < 1)
        return;
    int step;
    unsigned char* p;
    if (Orientation == 1) {
        p = Bits + Pitch * y0 + x0;
        step = Pitch;
    } else {
        p = Bits + (Height - y0 - 1) * Pitch + x0;
        step = -Pitch;
    }
    for (; h > 0; h--) {
        memset(p, (unsigned char)color, w);
        p += step;
    }

}

// 0x461B50 — palette remap over a clipped rectangle: when +0xC8 and Bits are
// set, clamp (left,top,right,bottom) to the clip rect, the surface extents and
// zero, then walk the rectangle rows (stride = Pitch * Orientation) replacing
// each byte via the 256-byte table at *(field_C8 + 8). The catalog cuts the
// function at the row-loop head (0x461C40, "sub_461C40"), so only the first
// 240 bytes are checked; the loop tail through 0x461C62 compiles identically.
MATCH_FUNC(0x461B50)
void TDrawArea::RemapRect_461B50(int left, int top, int right, int bottom)
{
    if (field_C8 == 0)
        return;
    if (Bits == 0)
        return;
    if (left < ClipLeft)
        left = ClipLeft;
    if (top < ClipTop)
        top = ClipTop;
    if (right > ClipRight)
        right = ClipRight;
    if (bottom > ClipBottom)
        bottom = ClipBottom;
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;
    if (right >= Width)
        right = Width - 1;
    if (bottom >= Height)
        bottom = Height - 1;
    if (right < left)
        return;
    if (bottom < top)
        return;
    int orient = Orientation;
    int stride = GetPitch_460650() * orient;
    unsigned char* row;
    if (orient < 1)
        row = Bits + (top - Height + 1) * stride + left;
    else
        row = Bits + stride * top + left;
    unsigned char* rowEnd = row - left + right;
    unsigned char* table = *(unsigned char**)((char*)(unsigned int)field_C8 + 8);
    for (int y = top; y <= bottom; y++)
    {
        for (unsigned char* p = row; p <= rowEnd; p++)
            *p = table[*p];
        row += stride;
        rowEnd += stride;
    }
}

#ifdef MATCHED_NATIVE
// Native link: callers (C_cluster_45DF20, `new S_45FB60(name, 0)`) bind to the
// PE constructor name; its body is TDrawArea::Init_45F8E0.
class S_45FB60 {
public:
    S_45FB60(char* name, int a2);
};
S_45FB60::S_45FB60(char* name, int a2)
{
    ((TDrawArea*)this)->Init_45F8E0(name, a2);
}
#endif

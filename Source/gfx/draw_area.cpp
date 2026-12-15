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
    char pad_04[0x14 - 0x04];
    struct DANode* field_14;  // +0x14 head of the draw-area list (draw-system object)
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
    unsigned char FindColor_45F650(int r, int g, int b);
};

// Clip-span builder allocated by TDrawArea::SetClipBounds_460740.
#include "sim/C_cluster_522EB0.hpp"
#include "gfx/TDrawArea.hpp"
#include "gfx/C_cluster_45F5C0.hpp"   // draw system (0x45F6F0 palette load)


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
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x460EC0)
void TDrawArea::SetMode_460EC0(int mode, unsigned char flag)
{
    ColorKeyOn_EC = mode;
    if (mode) {
        ColorKey_FC = flag;
        if (Surface_3C != 0) {
            if (DrawSystem_0 != 0) {
                if (DrawSystem_0->type_3C == 2) {
                    int entries[2];
                    entries[0] = flag;
                    entries[1] = flag;
                    Surface_3C->lpVtbl->fn_74(Surface_3C, 8, entries);
                }
            }
        }
        return;
    }
    ColorKey_FC = 0xff;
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
    DrawSystem_0 = 0;
    Wnd_4 = 0;
    Surface_3C = 0;
    InVideoMem_E8 = 0;
    DC_38 = 0;
    BitmapInfo_C = 0;
    Bitmap_10 = 0;
    OldBitmap_14 = 0;
    Bits = 0;
    Width = 0;
    Height = 0;
    Pitch = 0;
    ColorKeyOn_EC = 0;
    ColorKey_FC = 0xff;
    ListNode_AC = 0;
    Restored_F4 = 0;
    UsePrimary_F0 = 0;
    SysMem_E4 = a2;
    ClipLeft = 0;
    ClipTop = 0;
    ClipRight = 0;
    ClipBottom = 0;
    RowBase_B4 = 0;
    RowPtrs_BC = 0;
    CurRowPtrs_C0 = 0;
    RowPtrsSize_DC = 0;
    RotateRows_F8 = 0;
    RotRowPtrs_C4 = 0;
    LastDx_D4 = 0;
    LastDy_D8 = 0;
    RotRowPtrsSize_E0 = 0;
    TransTables_100 = 0;
    TransFile_104[0] = 0;
    memset(SurfDesc_40, 0, 0x6c);
    BitmapInfo_C = (int*)calloc(1, 0x428);
    Orientation = 1;
    ClipSpans_CC = 0;
    CurClipSpans_D0 = 0;
    field_C8 = 0;
    int len = strlen(name);
    if (len > 0) {
        Name = (char*)malloc(len + 1);
        strcpy(Name, name);
    } else
        Name = 0;
    return this;
}

// Draw-system list node (field_AC, built by 0x45FB60).
struct DANode {
    int pad_00;
    DANode* prev_4;           // +0x04
    DANode* next_8;           // +0x08
};
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* obj);
extern "C" __declspec(dllimport) int __stdcall DeleteDC(void* dc);

// Destructor body: unlinks the draw-system list node, releases the GDI DIB
// (type 1) or the DirectDraw surface, frees the descriptor, row tables, clip
// spans and name, and the 0x100 table (0x4621F0).
MATCH_FUNC(0x45FA20)
void TDrawArea::Destroy_45FA20()
{
    if (ListNode_AC != 0) {
        if (DrawSystem_0 != 0 && (DANode*)ListNode_AC == DrawSystem_0->field_14)
            DrawSystem_0->field_14 = ((DANode*)ListNode_AC)->next_8;
        if (((DANode*)ListNode_AC)->prev_4 != 0)
            ((DANode*)ListNode_AC)->prev_4->next_8 = ((DANode*)ListNode_AC)->next_8;
        if (((DANode*)ListNode_AC)->next_8 != 0)
            ((DANode*)ListNode_AC)->next_8->prev_4 = ((DANode*)ListNode_AC)->prev_4;
        free(ListNode_AC);
        ListNode_AC = 0;
    }
    if (DrawSystem_0 != 0 && DrawSystem_0->type_3C == 1) {
        if (DC_38 != 0) {
            if (Bitmap_10 != 0) {
                if (OldBitmap_14 != 0)
                    SelectObject((void*)DC_38, (void*)OldBitmap_14);
                DeleteObject((void*)Bitmap_10);
            }
            DeleteDC((void*)DC_38);
        }
    } else if (Surface_3C != 0 && UsePrimary_F0 == 0) {
        Surface_3C->lpVtbl->fn_08(Surface_3C);
        Surface_3C = 0;
    }
    if (BitmapInfo_C != 0)
        free(BitmapInfo_C);
    if (RowPtrs_BC != 0)
        free(RowPtrs_BC);
    if (RotRowPtrs_C4 != 0)
        free(RotRowPtrs_C4);
    if (ClipSpans_CC != 0)
        delete ClipSpans_CC;
    if (Name != 0)
        free(Name);
    if (TransTables_100 != 0)
        FreeTables_4621F0();
}

// 0x45FB60 — attach to draw system a1 (a5 -> +0xF0): copy its +0x04, append a
// lazily built 0xC-byte node (+0xAC) to the system's list (+0x14), then size
// the area (0x45FED0) unless the system is in mode 1.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
struct TDrawNode {
    int field_0;                  // +0x00 owner draw area
    int field_4;                  // +0x04 previous tail
    TDrawNode* field_8;           // +0x08 next
};
struct TDrawSysList {
    char pad_00[0x14];
    TDrawNode* field_14;          // +0x14 list head
    char pad_18[0x3c - 0x18];
    unsigned char field_3c;       // +0x3C mode byte
};
MATCH_FUNC(0x45FB60)
int TDrawArea::Attach_45FB60(int a1, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    DrawSystem_0 = (DDObj*)a1;
    UsePrimary_F0 = a5;
    if (DrawSystem_0 != 0)
    {
        Wnd_4 = *(int*)((char*)DrawSystem_0 + 4);
        if (ListNode_AC == 0)
        {
            void* p = sub_5F8FF0(1, 0xc);
            ListNode_AC = p;
            if (p == 0)
                return 0;
            ((TDrawNode*)p)->field_0 = (int)this;
            *(int*)((char*)ListNode_AC + 4) = 0;
            *(int*)((char*)ListNode_AC + 8) = 0;
            if (((TDrawSysList*)DrawSystem_0)->field_14 == 0)
                ((TDrawSysList*)DrawSystem_0)->field_14 = (TDrawNode*)ListNode_AC;
            else
            {
                TDrawNode* n = ((TDrawSysList*)DrawSystem_0)->field_14;
                while (n->field_8 != 0)
                    n = n->field_8;
                n->field_8 = (TDrawNode*)ListNode_AC;
                *(int*)((char*)ListNode_AC + 4) = (int)n;
            }
        }
        if (((TDrawSysList*)DrawSystem_0)->field_3c == 1)
            return 0;
    }
    SetSize_45FED0(a2, a3, a4);
#endif
    return 1;
}

// Restores a lost surface. Returns 0 when nothing is lost, 1 when the display
// mode no longer matches, 2 after a restore/rebuild, 3 on failure.
MATCH_FUNC(0x45FC30)
char TDrawArea::Restore_45FC30()
{
    DDSDesc sd;
    DDBltFx fx;
    if (DrawSystem_0 == 0 || DrawSystem_0->type_3C != 2)
        return 0;
    if (Surface_3C == 0)
        return 3;
    int r = Surface_3C->lpVtbl->fn_60(Surface_3C);
    if (r == 0)
        return 0;
    DrawSystem_0->Lost_45F0A0(r);
    memset(&sd, 0, 0x6c);
    sd.dwSize = 0x6c;
    if (DrawSystem_0->field_18->lpVtbl->fn_30(DrawSystem_0->field_18, &sd) == 0) {
        if (sd.dwWidth != DrawSystem_0->field_2C || sd.dwHeight != DrawSystem_0->field_30
            || sd.dwRGBBitCount != 8)
            return 1;
    }
    r = Surface_3C->lpVtbl->fn_6C(Surface_3C);
    if (r != 0) {
        if (r == 0x8876024b || r == 0x8007000e) {
            Surface_3C->lpVtbl->fn_08(Surface_3C);
            Surface_3C = 0;
            SetSize_45FED0(Width, Height, 0);
            if (Surface_3C != 0)
                return 2;
            SetSize_45FED0(Width, Height, 0);
        }
        DrawSystem_0->Fail_45F0F0(r);
        return 3;
    }
    fx.dwSize = 0x64;
    fx.dwFillColor = 0;
    Surface_3C->lpVtbl->fn_14(Surface_3C, 0, 0, 0, 0x1000400, &fx);
    Restored_F4 = 1;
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
    if (!(DrawSystem_0 != 0 && DrawSystem_0->type_3C == 1)) {
        if (Surface_3C == 0)
            return 0;
        if (Bits != 0)
            return (int)Bits;
        if (DC_38 != 0)
            return 0;
        // Two call sites, not one call with `flags != 0`: VC6 cross-jumps the
        // identical tails, leaving only `push 1` / `push 0` in the arms. A single
        // call with a 0/1 argument becomes setne instead.
        int r;
        if (flags != 0)
            r = Surface_3C->lpVtbl->fn_64(Surface_3C, 0, SurfDesc_40, 1, 0);
        else
            r = Surface_3C->lpVtbl->fn_64(Surface_3C, 0, SurfDesc_40, 0, 0);
        if (r != 0)
            return 0;
        Bits = DescSurface_64;
        UpdatePitch_460620();
        if (Bits != RowBase_B4)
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
    if (DrawSystem_0 == 0 || DrawSystem_0->type_3C != 1) {
        if (Surface_3C != 0 && Bits != 0) {
            Surface_3C->lpVtbl->fn_80(Surface_3C, Bits);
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
    if (DrawSystem_0 == 0 || DrawSystem_0->type_3C != 1) {
        if (Surface_3C != 0 && DC_38 != 0) {
            Surface_3C->lpVtbl->fn_68(Surface_3C, DC_38);
            DC_38 = 0;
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
    if (DrawSystem_0 != 0 && DrawSystem_0->type_3C == 1)
        return DC_38;
    if (Surface_3C == 0)
        return 0;
    if (DC_38 == 0) {
        if (Bits != 0)
            return 0;
        Surface_3C->lpVtbl->fn_44(Surface_3C, &DC_38);
        return DC_38;
    }
    return DC_38;
}

// Resizes the draw area: rebuilds the offscreen DirectDraw surface (or adopts
// the draw system's primary), refreshes pitch/row pointers and clip rect, then
// rebuilds the clip-span object for the new size.
MATCH_FUNC(0x45FED0)
void TDrawArea::SetSize_45FED0(int w, int h, int extra)
{
    // Not a GDI (type-1) area, and the draw system has an IDirectDraw. The
    // null test is repeated in the original.
    if (!(DrawSystem_0 != 0 && DrawSystem_0->type_3C == 1) && DrawSystem_0 != 0 && DrawSystem_0->field_18 != 0) {
        if (w == 0 || h == 0)
            goto clip;
        if (w == Width && h == Height && Surface_3C != 0)
            goto clip;
        if (w < 1)
            w = 1;
        if (h < 1)
            h = 1;
        int hh = h + 10;
        if (extra == 0)
            hh = h;
        RotateRows_F8 = extra;
        BitmapInfo_C[1] = w;
        if (Orientation == 1)
            BitmapInfo_C[2] = -hh;
        else
            BitmapInfo_C[2] = hh;
        Width = w;
        Height = h;
        if (UsePrimary_F0 == 0) {
            if (Surface_3C != 0) {
                Surface_3C->lpVtbl->fn_08(Surface_3C);
                Surface_3C = 0;
                memset(SurfDesc_40, 0, 0x6c);
                Pitch = 0;
                InVideoMem_E8 = 0;
            }
            DDSDesc sd;
            memset(&sd, 0, 0x6c);
            sd.dwSize = 0x6c;
            sd.dwFlags = 7;
            if ((DrawSystem_0->field_28 & 1) || extra != 0 || SysMem_E4 != 0)
                sd.dwCaps = 0x840;
            else
                sd.dwCaps = 0x40;
            sd.dwHeight = hh;
            sd.dwWidth = Width;
            if (DrawSystem_0->field_18->lpVtbl->fn_18(DrawSystem_0->field_18, &sd, &Surface_3C, 0) == 0) {
                *(int*)SurfDesc_40 = 0x6c;
                int r = Surface_3C->lpVtbl->fn_58(Surface_3C, SurfDesc_40);
                if (r == 0) {
                    UpdatePitch_460620();
                    BuildRowPtrs_460490();
                    DDBltFx fx;
                    fx.dwSize = 0x64;
                    fx.dwFillColor = 0;
                    Surface_3C->lpVtbl->fn_14(Surface_3C, 0, 0, 0, 0x1000400, &fx);
                } else
                    DrawSystem_0->Error_45F3F0(r);
            }
        } else
            Surface_3C = DrawSystem_0->field_1C;
        SetClipRect_460660(0);
        Fill_460180(0, 0);
    }
clip:
    if (ClipSpans_CC != 0)
        delete ClipSpans_CC;
    ClipSpans_CC = new TClipSpan(w, h);
    for (int y = 0; y < h; y++)
        ClipSpans_CC->ClipSpan_5230F0(0, w - 1, y);
    CurClipSpans_D0 = ClipSpans_CC;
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
    if (DrawSystem_0 != 0 && DrawSystem_0->type_3C == 1) {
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
    if (Surface_3C == 0)
        return;
    fx.dwSize = 0x64;
    fx.dwFillColor = a2;
    int hr;
    if (a1 == 0)
        hr = Surface_3C->lpVtbl->fn_14(Surface_3C, 0, 0, 0, 0x1000400, &fx);
    else {
        DARect460180 dr = *(DARect460180*)a1;
        dr.r++;
        dr.b++;
        hr = Surface_3C->lpVtbl->fn_14(Surface_3C, &dr, 0, 0, 0x1000400, &fx);
    }
    if (hr != 0)
        DrawSystem_0->Error_45F1A0(hr);
}

// 0x460360 — fill rect (inclusive {l,t,r,b}; whole area when 0) with colour
// through the row-pointer table; a type-2 surface is locked ("PtrClear").
// Hand-written asm row loop (byte head, dword body, byte tail).
MATCH_FUNC(0x460360)
void TDrawArea::Fill_460360(int* rect, int color)
{
    int l, t, r, b;
    if (rect) {
        l = rect[0];
        t = rect[1];
        r = rect[2];
        b = rect[3];
    } else {
        r = Width;
        b = Height;
        l = 0;
        t = 0;
    }
    if (r < 0 || l > r || l >= Width)
        return;
    if (b < 0 || t > b || t >= Height)
        return;
    if (l < 0)
        l = 0;
    if (r >= Width)
        r = Width - 1;
    if (t < 0)
        t = 0;
    if (b >= Height)
        b = Height - 1;
    int h = b - t + 1;
    int w = r - l + 1;
    if (DrawSystem_0 && DrawSystem_0->type_3C == 2) {
        if (!Lock_45FD90((int)"PtrClear", 1))
            return;
    }
    int* rows = CurRowPtrs_C0;
#ifndef MATCHED_NATIVE
    __asm {
        push esi
        push edi
        push ebx
        cld
        mov edx, color
        mov al, dl
        mov ah, dl
        shl eax, 0x10
        mov al, dl
        mov ah, al
    row_loop:
        mov ebx, t
        mov edi, rows
        mov edi, [edi+ebx*4]
        add edi, l
        mov ecx, w
        mov edx, ecx
        sub ecx, edi
        sub ecx, edx
        and ecx, 3
        sub edx, ecx
        jle tail
        rep stosb
        mov ecx, edx
        and edx, 3
        shr ecx, 2
        rep stosd
    tail:
        add ecx, edx
        rep stosb
        inc t
        dec h
        jne row_loop
        pop ebx
        pop edi
        pop esi
    }
#endif
    if (DrawSystem_0 && DrawSystem_0->type_3C == 2)
        Unlock_45FE10((int)"PtrClear");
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
        dest[i] = ((int*)((char*)DrawSystem_0 + 0xb8))[i];
}

// 0x461CA0 — force palette entries 0 (black) and 255 (white) in `pal` (256
// dwords), then load it into the draw system (0x45F6F0).
MATCH_FUNC(0x461CA0)
void TDrawArea::SetPalette_461CA0(char* pal)
{
    pal[0] = 0;
    pal[1] = 0;
    pal[2] = 0;
    pal[3] = 0;
    pal[0x3fc] = 0xff;
    pal[0x3fd] = 0xff;
    pal[0x3fe] = 0xff;
    pal[0x3ff] = 0;
    ((C_cluster_45F5C0*)DrawSystem_0)->Hook_45F6F0(0, 0x100, (T45F5C0Entry*)pal);
}

// (Re)builds the row-pointer table field_BC from Bits: entry i is the start
// of row i, honoring Orientation and field_F8. Refreshes the rotated copy.
MATCH_FUNC(0x460490)
void TDrawArea::BuildRowPtrs_460490()
{
    int size = Height * 4;
    if (size != RowPtrsSize_DC) {
        if (RowPtrs_BC)
            free(RowPtrs_BC);
        RowPtrs_BC = (int*)malloc(size);
        RowPtrsSize_DC = size;
        CurRowPtrs_C0 = RowPtrs_BC;
    }
    unsigned char* row;
    int step;
    if (Orientation == 1 || RotateRows_F8 != 0) {
        if (RotateRows_F8 == 0)
            row = Bits;
        else
            row = Bits + Pitch * 5;
        step = Pitch;
        if (RotateRows_F8 != 0)
            step = Width;
    } else {
        row = Bits + (Height - 1) * Pitch;
        step = -Pitch;
    }
    for (int i = 0; i < Height; i++) {
        RowPtrs_BC[i] = (int)row;
        row += step;
    }
    if (RotRowPtrs_C4 != 0)
        RotateRowPtrs_460570(LastDx_D4, LastDy_D8);
    RowBase_B4 = Bits;
}

// Rebuilds the rotated row-pointer array (field_C4) from the cached row table
// (field_BC): entry i becomes src[(dy+i) wrapped] + dx. Remembers dx/dy in
// field_D4/field_D8.
MATCH_FUNC(0x460570)
void TDrawArea::RotateRowPtrs_460570(int dx, int dy)
{
    int size = Height * 4;
    if (size == 0 || !RotateRows_F8)
        return;
    if (dx < 0 || dy < 0)
        return;
    if (size != RotRowPtrsSize_E0) {
        if (RotRowPtrs_C4)
            free(RotRowPtrs_C4);
        RotRowPtrs_C4 = (int*)malloc(size);
        RotRowPtrsSize_E0 = size;
    }
    int row = dy;
    for (int i = 0; i < Height; i++) {
        RotRowPtrs_C4[i] = RowPtrs_BC[row] + dx;
        row++;
        if (row >= Height)
            row = 0;
    }
    LastDx_D4 = dx;
    LastDy_D8 = dy;
    CurRowPtrs_C0 = RotRowPtrs_C4;
}

// Copies the pending pitch (field_50) into Pitch and the descriptor block,
// then records in field_E8 whether bit 0x800 of the status word is clear.
MATCH_FUNC(0x460620)
void TDrawArea::UpdatePitch_460620()
{
    Pitch = DescPitch_50;
    BitmapInfo_C[1] = Pitch;
    if (DescCaps_A8 & 0x800) {
        InVideoMem_E8 = 0;
        return;
    }
    InVideoMem_E8 = 1;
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
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x460740)
void TDrawArea::SetClipBounds_460740(int left, int top, int right, int bottom)
{    ClipLeft = left;
    ClipTop = top;
    ClipRight = right;
    ClipBottom = bottom;
    if (ClipSpans_CC != 0 && Height != ClipSpans_CC->field_50) {
        delete ClipSpans_CC;
        ClipSpans_CC = 0;
    }
    if (ClipSpans_CC == 0)
        ClipSpans_CC = new TClipSpan(Width, Height);
    ClipSpans_CC->Begin_523060();
    ClipSpans_CC->SetRect_522FF0(ClipLeft, ClipTop, ClipRight, ClipBottom);
    for (int y = ClipTop; y <= ClipBottom; y++)
        ClipSpans_CC->ClipSpan_5230F0(ClipLeft, ClipRight, y);
    CurClipSpans_D0 = ClipSpans_CC;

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
// Bucket CONST (docs/wip_analysis.md): 3 dword uses of 0 in a region put it in a
// register. Scripts/permute.py: no exact form.
WIP_FUNC(0x460880)
void TDrawArea::Blt_460880(TDrawArea* dst, int x, int y, int* rect, int trans)
{
    if (DrawSystem_0 != 0 && DrawSystem_0->type_3C == 1) {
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
        if (ColorKeyOn_EC != 0 && trans != 0)
            sub_445AC0(dst->BitmapInfo_C, dst->Bits, &dst->ClipLeft, x, y, w, h,
                       BitmapInfo_C, Bits, 0, l, t, w, h, 1, 0, 0, ColorKey_FC);
        else
            sub_445850(dst->BitmapInfo_C, dst->Bits, &dst->ClipLeft, x, y, w, h,
                       BitmapInfo_C, Bits, l, t, w, h, 1, 0, 0);
        g_66c9b4 = 0;
        return;
    }
    if (Surface_3C == 0 || dst == 0 || dst->Surface_3C == 0)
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
    if (ColorKeyOn_EC != 0 && trans != 0)
        hr = dst->Surface_3C->lpVtbl->fn_14(dst->Surface_3C, &d, Surface_3C, &s, 0x1008000, 0);
    else
        hr = dst->Surface_3C->lpVtbl->fn_14(dst->Surface_3C, &d, Surface_3C, &s, 0x1000000, 0);
    g_66c9b0 = hr;
    g_66c9b4 = 0;
    if (hr == 0 || (g_66c9b4 = DrawSystem_0->Error_45F1A0(hr)) == 0)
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
    if (DrawSystem_0 && DrawSystem_0->type_3C == 2) {
        if (!dst->Lock_45FD90(0x6529c8, 1))
            return;
    }
    int srcX = rect[0];
    int dstX = dx;
    int srcY = rect[1];
    int dstY = dy;
    int* srcRows = CurRowPtrs_C0;
    int* dstRows = dst->CurRowPtrs_C0;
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

// 0x460D40 — scroll: copy the src rect onto the dst rect within this area
// (both offset by xoff/yoff) row by row in dwords, walking rows bottom-up when
// dy < 0 and copying backwards (std) when dy == 0 and dx < 0 so overlapping
// moves are safe. A type-2 surface is locked around the copy. Hand-written asm
// row loop.
// WIP: code identical, only stack homes differ: the original keeps `rows` in the
// frame (-4) and reuses dead param homes src/dst/xoff/dy for step/srcRow/dstRow/
// rowtab; ours gives rows src's home and step/srcRow/dstRow xoff/yoff/dst.
// Declaration order/position, unsigned rows, statement order: no change.
WIP_FUNC(0x460D40)
void TDrawArea::Scroll_460D40(int* src, int* dst, int dx, int dy, int xoff, int yoff)
{
    if (dx == 0 && dy == 0)
        return;
    if (DrawSystem_0 && DrawSystem_0->type_3C == 2) {
        if (!Lock_45FD90(0x6529d4, 1))
            return;
    }
    int dwords;
    int backward;
    int srcX;
    int dstX;
    int rows;
    int step;
    int srcRow;
    int dstRow;
    backward = 0;
    rows = src[3] - src[1] + 1;
    dwords = (src[2] - src[0] + 4) >> 2;
    srcX = src[0] + xoff;
    dstX = dst[0] + xoff;
    if (dy < 0) {
        step = -1;
        srcRow = src[3] + yoff;
        dstRow = dst[3] + yoff;
    }
    if (dy > 0) {
        step = 1;
        srcRow = src[1] + yoff;
        dstRow = dst[1] + yoff;
    }
    if (dy == 0) {
        srcRow = src[1] + yoff;
        dstRow = dst[1] + yoff;
        step = 1;
        if (dx < 0) {
            backward = 1;
            srcX = src[2] + xoff - 3;
            dstX = dst[2] + xoff - 3;
        }
    }
    int* rowtab = CurRowPtrs_C0;
#ifndef MATCHED_NATIVE
    if (!backward) {
        __asm {
            push esi
            push edi
            push ebx
            cld
            mov ebx, rowtab
            mov eax, srcRow
            mov edx, dstRow
        fwd_loop:
            mov esi, [ebx+eax*4]
            mov edi, [ebx+edx*4]
            add esi, srcX
            add edi, dstX
            mov ecx, dwords
            rep movsd
            add eax, step
            add edx, step
            dec rows
            jne fwd_loop
            pop ebx
            pop edi
            pop esi
        }
    } else {
        __asm {
            push esi
            push edi
            push ebx
            std
            mov ebx, rowtab
            mov eax, srcRow
            mov edx, dstRow
        back_loop:
            mov esi, [ebx+eax*4]
            mov edi, [ebx+edx*4]
            add esi, srcX
            add edi, dstX
            mov ecx, dwords
            rep movsd
            add eax, step
            add edx, step
            dec rows
            jne back_loop
            cld
            pop ebx
            pop edi
            pop esi
        }
    }
#endif
    if (DrawSystem_0 && DrawSystem_0->type_3C == 2)
        Unlock_45FE10(0x6529d4);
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

// 0x460FC0 — Bresenham line from (x0,y0) to (x1,y1) in `color`, drawn as
// horizontal runs through the span filler 0x619A00 (x_from, x_to, y, color).
// WIP: logic and layout match; the register roles of x1/dx and y1 are swapped
// (original x1/dx -> ebx and y1 -> ebp, so y0/y1 load lazily per branch; ours
// gives y1 ebx and loads y0/y1 up front). Tried: swap orders, x1==x0 /
// y1<y0 flips, separate lo/hi locals in the vertical branch, break vs return
// in the y-major loop; permute.py --climb 10 plateaus at 113.
extern "C" void __cdecl sub_619A00(int x0, int x1, int y, int color);
WIP_FUNC(0x460FC0)
void TDrawArea::Line_460FC0(int x0, int y0, int x1, int y1, unsigned char color)
{
    if (x0 == x1) {
        if (y0 > y1) {
            int t = y0;
            y0 = y1;
            y1 = t;
        }
        for (int y = y0; y <= y1; y++)
            sub_619A00(x0, x1, y, color);
        return;
    }
    if (y0 == y1) {
        sub_619A00(x0, x1, y0, color);
        return;
    }
    if (x1 < x0) {
        int t = x0;
        x0 = x1;
        x1 = t;
        t = y0;
        y0 = y1;
        y1 = t;
    }
    int dx = x1 - x0 + 1;
    int y = y0;
    int dy;
    int step;
    if (y0 < y1) {
        step = 1;
        dy = y1 - y0 + 1;
    } else {
        step = -1;
        dy = y0 - y1 + 1;
    }
    if (dx >= dy) {
        int err = 0;
        int start = x0;
        int x;
        for (x = x0; x < x1; x++) {
            err += dy;
            if (err >= dx) {
                sub_619A00(start, x, y, color);
                y += step;
                err -= dx;
                start = x + 1;
            }
        }
        sub_619A00(start, x, y, color);
        return;
    }
    int err = 0;
    int x = x0;
    for (;;) {
        sub_619A00(x, x, y, color);
        if (y == y1)
            break;
        err += dx;
        if (err >= dy) {
            x++;
            err -= dy;
        }
        y += step;
    }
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

// 0x4611D0 — span line: vertical/horizontal lines go to VLine/HLine; else clamp
// both endpoints to the clip rect, order them top-down, and fill one run of
// round(|dx|/dy) pixels per row, stepping the start column by dx/dy.
MATCH_FUNC(0x4611D0)
void TDrawArea::SpanLine_4611D0(int x0, int y0, int x1, int y1, int color)
{
    if (x0 == x1) {
        VLine_461400(x0, y0, y1 - y0 + 1, color);
        return;
    }
    if (y0 == y1) {
        HLine_461370(x0, y0, x1 - x0 + 1, color);
        return;
    }
    unsigned char* bits = Bits;
    if (bits == 0)
        return;
    if (x0 < ClipLeft)
        x0 = ClipLeft;
    else if (x0 > ClipRight)
        x0 = ClipRight;
    x1 = (x1 < ClipLeft) ? ClipLeft : ((x1 > ClipRight) ? ClipRight : x1);
    if (y0 < ClipTop)
        y0 = ClipTop;
    else if (y0 > ClipBottom)
        y0 = ClipBottom;
    y1 = (y1 < ClipTop) ? ClipTop : ((y1 > ClipBottom) ? ClipBottom : y1);
    if (y0 > y1) {
        int t = y0;
        y0 = y1;
        y1 = t;
        t = x0;
        x0 = x1;
        x1 = t;
    }
    int dx = abs(x1 - x0) + 1;
    int dy = y1 - y0 + 1;
    if (dx < 1 || dy < 1)
        return;
    unsigned char* p;
    int stride;
    if (Orientation == 1) {
        p = bits + Pitch * y0 + x0;
        stride = Pitch;
    } else {
        p = bits + (Height - y0 - 1) * Pitch + x0;
        stride = -Pitch;
    }
    float step = (float)dx / dy;
    if (x0 > x1)
        step = -step;
    float pos = 0;
    int run = (int)(step + 0.5f);
    if (run == 0)
        run = 1;
    for (int n = dy; n > 0; n--) {
        memset(p + (int)pos, (unsigned char)color, run);
        pos += step;
        p += stride;
    }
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

// 0x461900 — two-band bevel (c0/c1 far sides, c3 near sides; c2 unused).
MATCH_FUNC(0x461900)
void TDrawArea::Bevel3_461900(int x0, int y0, int x1, int y1, int c0, int c1,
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
    HLine_461370(x0 + 1, y0 + 1, w - 2, c1);
    VLine_461400(x1 - 1, y0 + 2, h - 3, c1);
    HLine_461370(x0, y1, w, c3);
    VLine_461400(x0, y0, h - 1, c3);
}

// 0x4619E0 — three-band bevel (c0/c1/c2 far sides, c5/c4 near sides; c3
// unused).
MATCH_FUNC(0x4619E0)
void TDrawArea::Bevel5_4619E0(int x0, int y0, int x1, int y1, int c0, int c1,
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
    HLine_461370(x0 + 2, y0 + 2, w - 4, c2);
    VLine_461400(x1 - 2, y0 + 3, h - 5, c2);
    HLine_461370(x0, y1, w, c5);
    VLine_461400(x0, y0, h - 1, c5);
    HLine_461370(x0 + 1, y1 - 1, w - 2, c4);
    VLine_461400(x0 + 1, y0 + 1, h - 3, c4);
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

// 0x461590 — two-colour frame: c0 on the top and right edges, c1 on the
// bottom and left edges.
MATCH_FUNC(0x461590)
void TDrawArea::Bevel2_461590(int x0, int y0, int x1, int y1, int c0, int c1)
{
    if (x0 > x1) { int t = x0; x0 = x1; x1 = t; }
    if (y0 > y1) { int t = y0; y0 = y1; y1 = t; }
    int w = x1 - x0 + 1;
    if (w < 1) return;
    int h = y1 - y0 + 1;
    if (h < 1) return;
    HLine_461370(x0 + 1, y0, w - 1, c0);
    VLine_461400(x1, y0 + 1, h - 1, c0);
    HLine_461370(x0, y1, w, c1);
    VLine_461400(x0, y0, h - 1, c1);
}

// 0x461B50 — palette remap over a clipped rectangle: when +0xC8 and Bits are
// set, clamp (left,top,right,bottom) to the clip rect, the surface extents and
// zero, then walk the rectangle rows (stride = Pitch * Orientation) replacing
// each byte via the 256-byte table at *(field_C8 + 8). The catalog cuts the
// function at the row-loop head (0x461C40, "sub_461C40"); data/size_overrides
// gives the full 275 bytes (through the ret at 0x461C60), all checked.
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

// 0x461CE0 — take_snapshot: find the first free "C:\AOE_%03d.BMP" (or
// fmt % *counter) name, then write the surface as an 8-bit bottom-up BMP.
struct DABmpInfoHdr {             // BITMAPINFOHEADER
    int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    int biCompression;
    int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    int biClrUsed;
    int biClrImportant;
};
struct DAPalEntry { unsigned char peRed, peGreen, peBlue, peFlags; };
struct DARgbQuad { unsigned char rgbBlue, rgbGreen, rgbRed, rgbReserved; };
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
typedef int(__cdecl* Sprintf3_461CE0)(char*, char*, int);
extern int __cdecl sub_5FDCD4(char* path, int flags);              // _open
extern int __cdecl sub_5FDCD4(char* path, int flags, int mode);    // _open
extern int __cdecl sub_5FE04F(int fd, void* buf, int n);           // _write
extern int __cdecl sub_5FDA2B(int fd);                             // _close
extern void* __cdecl sub_5F8F80(int size);                         // malloc
extern void __cdecl sub_5F90B0(void* p);                           // free
#pragma pack(push, 2)
struct DABmpFile { unsigned short bfType; unsigned int bfSize; unsigned short r1, r2; unsigned int off; };
#pragma pack(pop)
MATCH_FUNC(0x461CE0)
void TDrawArea::Snapshot_461CE0(char* fmt, int* counter)
{
    int tries;
    int h;
    int rowbytes;
    DABmpFile bfh;
    DABmpInfoHdr bih;
    char name[60];
    DARgbQuad rgb[256];
    DAPalEntry pal[256];
    int w = Width;
    rowbytes = (w + 3) & 0xfffc;
    h = Height;
    bfh.bfType = 0x4d42;
    bfh.bfSize = h * rowbytes + 0x436;
    bfh.r1 = 0;
    bfh.r2 = 0;
    bfh.off = 0x436;
    bih.biSize = 0x28;
    bih.biWidth = w;
    bih.biHeight = h;
    bih.biPlanes = 1;
    bih.biBitCount = 8;
    bih.biCompression = 0;
    bih.biSizeImage = 0;
    bih.biXPelsPerMeter = 0;
    bih.biYPelsPerMeter = 0;
    bih.biClrUsed = 0;
    bih.biClrImportant = 0;
    CopyPalette_461C70((int*)pal);
    for (int i = 0; i < 256; i++) {
        rgb[i].rgbBlue = pal[i].peBlue;
        rgb[i].rgbGreen = pal[i].peGreen;
        rgb[i].rgbRed = pal[i].peRed;
        rgb[i].rgbReserved = 0;
    }
    tries = 0;
    while (tries <= 1000) {
        if (fmt == 0)
            ((Sprintf3_461CE0)sub_5FCE14)(name, "C:\\AOE_%03d.BMP", *counter);
        else
            ((Sprintf3_461CE0)sub_5FCE14)(name, fmt, *counter);
        tries++;
        int fd = sub_5FDCD4(name, 0);
        if (fd == -1) {
            unsigned char* buf = (unsigned char*)sub_5F8F80(rowbytes);
            fd = sub_5FDCD4(name, 0x8301, 0x180);
            if (fd != -1) {
                sub_5FE04F(fd, &bfh, 0xe);
                sub_5FE04F(fd, &bih, 0x28);
                sub_5FE04F(fd, rgb, 0x400);
                if (Lock_45FD90((int)"take_snapshot", 1)) {
                    for (int y = h - 1; y >= 0; y--) {
                        unsigned char* src = (unsigned char*)CurRowPtrs_C0[y];
                        for (int x = 0; x < Width; x++, src++)
                            buf[x] = *src;
                        sub_5FE04F(fd, buf, rowbytes);
                    }
                    Unlock_45FE10((int)"take_snapshot");
                }
                sub_5FDA2B(fd);
            }
            sub_5F90B0(buf);
            return;
        }
        (*counter)++;
        sub_5FDA2B(fd);
    }
}

// 0x461F00 — build the 20 translucency tables: table[k][a][b] is the palette
// index nearest to (a * 5k + b * (100 - 5k)) / 100 per channel.
extern void* __cdecl sub_5F8F60(int n);                            // operator new
MATCH_FUNC(0x461F00)
void TDrawArea::BuildTables_461F00()
{
    DAPalEntry pal[256];
    CopyPalette_461C70((int*)pal);
    TransTables_100 = (unsigned char***)sub_5F8F60(0x50);
    for (int i = 0; i < 20; i++) {
        int k = i * 5;
        int w = 100 - k;
        TransTables_100[i] = (unsigned char**)sub_5F8F60(0x400);
        for (int a = 0; a < 256; a++) {
            TransTables_100[i][a] = (unsigned char*)sub_5F8F60(0x100);
            for (int b = 0; b < 256; b++) {
                DAPalEntry pa = pal[a];
                DAPalEntry pb = pal[b];
                TransTables_100[i][a][b] = DrawSystem_0->FindColor_45F650(
                    (pb.peRed * w + pa.peRed * k) / 100,
                    (pb.peGreen * w + pa.peGreen * k) / 100,
                    (pb.peBlue * w + pa.peBlue * k) / 100);
            }
        }
    }
}

// 0x462090 — save the translucency tables (version 1.0f, then 20x256 rows).
extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);    // rge open (write)
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);          // rge write
extern void __cdecl sub_4BE860(int fd);                            // rge close
MATCH_FUNC(0x462090)
void TDrawArea::SaveTables_462090(char* name)
{
    int fd = sub_4BE7E0(name, 0x8309, 0x180);
    if (fd == -1)
        return;
    float ver = 1.0f;
    sub_4BEBD0(fd, &ver, 4);
    for (int i = 0; i < 20; i++)
        for (int j = 0; j < 256; j++)
            sub_4BEBD0(fd, TransTables_100[i][j], 0x100);
    sub_4BE860(fd);
}

// 0x462110 — load the translucency tables from `name` (remembered at +0x104).
extern int __cdecl sub_4BE760(char* name, int flags);              // rge open (read)
extern void __cdecl sub_4BE980(int fd, void* buf, int n);          // rge read
typedef int(__cdecl* Sprintf3s_462110)(char*, char*, char*);
MATCH_FUNC(0x462110)
char TDrawArea::LoadTables_462110(char* name)
{
    if (TransTables_100)
        FreeTables_4621F0();
    ((Sprintf3s_462110)sub_5FCE14)(TransFile_104, "%s", name);
    int fd = sub_4BE760(name, 0x8000);
    if (fd == -1)
        return 0;
    float ver;
    sub_4BE980(fd, &ver, 4);
    TransTables_100 = (unsigned char***)sub_5F8F60(0x50);
    for (int i = 0; i < 20; i++) {
        TransTables_100[i] = (unsigned char**)sub_5F8F60(0x400);
        for (int j = 0; j < 256; j++) {
            TransTables_100[i][j] = (unsigned char*)sub_5F8F60(0x100);
            sub_4BE980(fd, TransTables_100[i][j], 0x100);
        }
    }
    sub_4BE860(fd);
    return 1;
}

// 0x4621F0 — free the translucency tables.
MATCH_FUNC(0x4621F0)
void TDrawArea::FreeTables_4621F0()
{
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 256; j++)
            sub_5F90B0(TransTables_100[i][j]);
        sub_5F90B0(TransTables_100[i]);
    }
    sub_5F90B0(TransTables_100);
    TransTables_100 = 0;
}

// 0x462250 — translucent blit: blend src and src2 through table level/5
// into tmp over rect, then blit tmp to this at (x, y). Without tables (and no
// table file name) it is a plain src->Blt.
// WIP: everything up to the pixel loop matches except the x<0 clip
// (original `neg eax; add ecx,eax` for rect[0] += -x, ours `sub`; the same
// named-negated-local trick fixed the rect[0]<0 / rect[1]<0 clips but not
// this one). The row loop's allocation differs: original row->ebp (spilled
// to the level slot), a->edi, b->ebx, tmp re-read from its arg slot, src/src2
// reloaded into edi/ebx each row; ours keeps tmp in ebp. permute.py plateaus
// at 85.
WIP_FUNC(0x462250)
void TDrawArea::BlendBlt_462250(int x, int y, int* rect, TDrawArea* src,
                                TDrawArea* src2, TDrawArea* tmp, int level)
{
    if (TransTables_100 == 0) {
        if (TransFile_104[0] != 0) {
            BuildTables_461F00();
            SaveTables_462090(TransFile_104);
        } else {
            src->Blt_460880(this, x, y, rect, src->ColorKeyOn_EC);
            return;
        }
    }
    if (rect[0] < 0) {
        int v = -rect[0];
        rect[0] = 0;
        x += v;
    }
    if (rect[1] < 0) {
        int v = -rect[1];
        rect[1] = 0;
        y += v;
    }
    if (rect[2] > Width - 1)
        rect[2] = Width - 1;
    if (rect[3] > Height - 1)
        rect[3] = Height - 1;
    if (x < 0) {
        int v = -x;
        rect[0] += v;
        x = 0;
    }
    if (y < 0) {
        int v = -y;
        rect[1] += v;
        y = 0;
    }
    if (rect[2] - rect[0] + x > Width - 1)
        rect[2] = Width - x + rect[0] - 1;
    if (rect[3] - rect[1] + y > Height - 1)
        rect[3] = Height - y + rect[1] - 1;
    if (rect[0] >= rect[2] || rect[1] >= rect[3])
        return;
    int idx = level / 5;
    if (idx >= 20)
        idx = 19;
    unsigned char** table = TransTables_100[idx];
    src->Lock_45FD90(0, 1);
    src2->Lock_45FD90(0, 1);
    tmp->Lock_45FD90(0, 1);
    if (src->Bits && src2->Bits && tmp->Bits) {
        for (int row = rect[1]; row <= rect[3]; row++) {
            unsigned char* a = src->GetPixelPtr_460F80(rect[0], row);
            unsigned char* b = src2->GetPixelPtr_460F80(rect[0], row);
            unsigned char* o = tmp->GetPixelPtr_460F80(rect[0], row);
            for (int col = rect[0]; col <= rect[2]; col++)
                *o++ = table[*a++][*b++];
        }
        src->Unlock_45FE10(0);
        src2->Unlock_45FE10(0);
        tmp->Unlock_45FE10(0);
        tmp->Blt_460880(this, x, y, rect, tmp->ColorKeyOn_EC);
        return;
    }
    if (src->Bits)
        src->Unlock_45FE10(0);
    if (src2->Bits)
        src2->Unlock_45FE10(0);
    if (tmp->Bits)
        tmp->Unlock_45FE10(0);
}

#ifdef MATCHED_NATIVE
// Native link: callers (C_cluster_45DF20, `new S_45FB60(name, 0)`) bind to the
// PE constructor name; its body is TDrawArea::Init_45F8E0.
#include "gfx/C_cluster_45DF20.hpp"   // S_45FB60
S_45FB60::S_45FB60(char* name, int a2)
{
    ((TDrawArea*)this)->Init_45F8E0(name, a2);
}
#endif

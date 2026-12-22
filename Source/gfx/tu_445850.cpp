// tu_445850.cpp: TU064 of the original link order (0x445850-0x446EA0), low confidence; name: placeholder.
// Classes: nv:0x4464E0
// Assembled by Scripts/tu_move.py from Source/game/C_cluster_4464E0.cpp, Source/gfx/free_gfx.cpp; functions in address order (docs/source_layout.md).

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

#include "crt/win32_imports.hpp"
struct TPalFix446D50 {
    int index;
    unsigned char r, g, b, pad;
};
extern TPalFix446D50 g_6521d8_446D50[];   // = g_6521d8 (typed TPalFix44 further down)

// 0x445850..0x446090: 8-bit DIB blit helpers (bitmap header: +4 width,
// +8 height, negative = top-down; 0x446050 gives stride/height/direction).
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
int __cdecl Clip_445E70(int bmp, TRect* clip, int* x, int* y, int* w, int* h, int* sx, int* sy, int* sw, int* sh, int flipx, int flipy);   // defined below
int __cdecl Clip_445E70(int bmp, TRect* clip, int* x, int* y, int* w, int* h,
                        int* sx, int* sy, int* sw, int* sh, int flipx, int flipy);
int __cdecl sub_446050(int a1, unsigned int* a2, int* a3, int* a4);   // defined below
int __cdecl sub_446050(int a1, unsigned int* a2, int* a3, int* a4);
extern void* __cdecl sub_5FE400(void* dst, const void* src, int n);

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

extern void* __cdecl sub_5F8F80(int size);
extern void __cdecl sub_5F90B0(void* p);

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
extern int __cdecl sub_5FDCD4(char* path, int flags);
extern int __cdecl sub_5FDFB5(int fh, int off, int whence);
extern int __cdecl sub_5FDFA4(int fh);
extern int __cdecl sub_5FDADE(int fh, void* buf, int n);
extern int __cdecl sub_5FDA2B(int fh);
extern int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4);
extern char* __cdecl sub_5FE735(char* s, char* delim);
extern int __cdecl sub_5FCFDC(char* s);
extern int __cdecl sub_5FD067(char* a1);
void __cdecl sub_446D50(void* hpal);   // defined below
extern void __cdecl sub_446D50(void* pal);

#include "gfx/S45SetBulk.hpp"

// Scalar deleting destructor wrappers.

// 0x440A20 — growable pointer array: reallocate the +0x00 table to hold n
// entries (or 32 more than now when n only just outgrows it), keeping the
// old entries. Returns 0 when the allocation fails.
// WIP: only diff is a register swap (original: count in ebx, new table in edi;
// ours the reverse). Tried ternary/||/&&/nested-if forms, reassigning n, local
// declaration orders, while loop, operator new, delete[], swapped loop tests.
#include "gfx/S440A20.hpp"

// ---- from Source/game/C_cluster_4464E0.cpp
// C_cluster_4464E0 — DIB loading (the Win32 SDK "ShowDIB" sample's OpenDIB /
// ReadDibBitmapInfo): a .bmp file, else an RT_BITMAP resource of that name.
// Both return a locked BITMAPINFOHEADER* (GlobalHandle recovers the handle).
#include "Function.hpp"
#include "crt/win32_imports.hpp"

#ifndef MATCHED_NATIVE
struct TBmpInfoHdr {              // BITMAPINFOHEADER
    unsigned long biSize;
    long biWidth;
    long biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned long biCompression;
    unsigned long biSizeImage;
    long biXPelsPerMeter;
    long biYPelsPerMeter;
    unsigned long biClrUsed;
    unsigned long biClrImportant;
};
struct TBmpCoreHdr {              // BITMAPCOREHEADER
    unsigned long bcSize;
    unsigned short bcWidth;
    unsigned short bcHeight;
    unsigned short bcPlanes;
    unsigned short bcBitCount;
};
#pragma pack(push, 2)
struct TBmpFileHdr {              // BITMAPFILEHEADER
    unsigned short bfType;
    unsigned long bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned long bfOffBits;
};
#pragma pack(pop)
struct TRgbQuad { unsigned char rgbBlue, rgbGreen, rgbRed, rgbReserved; };
struct TRgbTriple { unsigned char rgbtBlue, rgbtGreen, rgbtRed; };
struct TOfStruct { unsigned char cBytes, fFixedDisk; unsigned short nErrCode, r1, r2; char szPathName[128]; };

static inline unsigned long DibNumColors(TBmpInfoHdr* p)
{
    if (p->biClrUsed == 0 && p->biBitCount <= 8)
        return 1 << p->biBitCount;
    return p->biClrUsed;
}

#ifndef MATCHED_NATIVE
TBmpInfoHdr* __cdecl ReadDibBitmapInfo_446610(int fh);   // defined below
#endif
TBmpInfoHdr* __cdecl ReadDibBitmapInfo_446610(int fh);

#include "gfx/PaletteEntry.hpp"   // folded: T45F5C0Entry, TPalEntry446840, DAPalEntry, PalEntry422FF0, T4B9BB0Rgb, TPalEntry44, TPalEntry49
extern "C" __declspec(dllimport) unsigned int __stdcall GetNearestPaletteIndex(void* pal, unsigned long color);
void __cdecl Remap_446C30(unsigned char* p, unsigned int n, unsigned char* table);   // defined below
void __cdecl Remap_446C30(unsigned char* p, unsigned int n, unsigned char* table);
void __cdecl Remap4_446C60(unsigned char* p, unsigned int n, unsigned char* table);   // defined below
void __cdecl Remap4_446C60(unsigned char* p, unsigned int n, unsigned char* table);
void __cdecl RemapRle_446CA0(unsigned char* src, int unused, unsigned char* table);   // defined below
void __cdecl RemapRle_446CA0(unsigned char* src, int unused, unsigned char* table);
void M_446D10();   // defined below
void M_446D10();
void __cdecl CopyBack_446D20(char* dst, char* src, int n);   // defined below
void __cdecl CopyBack_446D20(char* dst, char* src, int n);
extern void* __cdecl sub_5FE7E0(void* dst, const void* src, unsigned int n);

#define RGB446840(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                            | (((unsigned long)(unsigned char)(b)) << 16)))

static inline unsigned char* DibBits(TBmpInfoHdr* p)
{
    if (p->biCompression == 3)
        return (unsigned char*)p + p->biSize + 12;
    return (unsigned char*)p + p->biSize + p->biClrUsed * sizeof(TRgbQuad);
}

#endif

#undef RGB446840

#ifndef MATCHED_NATIVE
// 0x445850 — blit (sx,sy,sw,sh) of the 8-bit source DIB onto (x,y,w,h) of the
// destination, clipped to `clip` (or the bitmap) when `doclip`; 1:1 rows go
// through memcpy, else 8.8 fixed-point scaling through the 0x66A9A4 column
// table; flipx mirrors, flipy reverses the source rows.
// WIP: register roles and frame homes only (orig edi=dbmp, esi=xs, ebp=dstride
// cached; sdir cached in ecx after the flip; stride/dir locals in the a1/a3/
// a14/a16 homes, ours permuted). permute --climb 8: no change.
// WIP: 94 instructions differ (was 108; permute: moved dstride *= ddir before s block (dstride unused in s computation); cleaned neutral if->ternary/tmp1, pad1, compound expansion, and sdir/sheight decl reorder). Left: register/scheduling differences.
WIP_FUNC(0x445850)
void __cdecl Blit_445850(int dbmp, unsigned char* dbits, TRect* clip, int x, int y, int w, int h,
                         int sbmp, unsigned char* sbits, int sx, int sy, int sw, int sh,
                         int doclip, int flipx, int flipy)
{
    unsigned int dstride;
    int dheight;
    int ddir;
    unsigned int sstride;
    int sheight;
    int sdir;
    if (doclip && !Clip_445E70(dbmp, clip, &x, &y, &w, &h, &sx, &sy, &sw, &sh, flipx, flipy))
        return;
    sub_446050(dbmp, &dstride, &dheight, &ddir);
    sub_446050(sbmp, &sstride, &sheight, &sdir);
    if (flipy)
        sdir = -sdir;
    int xs = (sw << 8) / w;
    int ys = (sh << 8) / h;
    unsigned char* d;
    if (ddir == 1)
        d = (unsigned char*)(dstride * y);
    else
        d = (unsigned char*)((dheight - y - 1) * dstride);
    d = d + (int)dbits + x;
    int i;
    if (xs == 256 && ys == xs && !flipx) {
        dstride *= ddir;
        unsigned char* s;
        if (sdir == 1)
            s = (unsigned char*)(sstride * sy);
        else
            s = (unsigned char*)((sheight - sy - 1) * sstride);
        sstride *= sdir;
        s = s + (int)sbits + sx;
        for (i = 0; i < h; i++) {
            sub_5FE400(d, s, w);
            d += dstride;
            s += sstride;
        }
        return;
    }
    int acc;
    if (!flipx) {
        acc = sx;
        for (i = 0; i < w; i++) {
            g_66a9a4[i] = acc >> 8;
            acc += xs;
        }
    } else {
        acc = sx;
        for (i = w - 1; i > -1; i--) {
            g_66a9a4[i] = acc >> 8;
            acc += xs;
        }
    }
    dstride *= ddir;
    int fy = sy << 8;
    for (int row = 0; row < h; row++) {
        int srow;
        if (sdir == 1)
            srow = fy >> 8;
        else
            srow = sheight - (fy >> 8) - 1;
        unsigned char* s = sbits + srow * sstride + sx;
        for (int j = 0; j < w; j++)
            d[j] = s[g_66a9a4[j]];
        d += dstride;
        fy += ys;
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x445AC0 — Blit_445850 with a transparent colour and an optional 0x446090
// row-span mask: a mask without clear pixels goes straight to 0x445850;
// otherwise pixels equal to `transp` are skipped and, unflipped, only each
// row's opaque span is copied (memcpy when 1:1 and the span is solid).
// WIP: 944 vs 941 B, logic/layout right; register roles and param-home reuse
// differ (orig d in edi, w in esi as table counter, masked loop sp=esi,
// s=ecx, rows in its own slot and fy in mask's home; ours d=esi). The shared
// byte `c` reproduces the store/reload/`and 0xff` compare. permute: 206->191.
// WIP: 132 instructions differ (was 139; permute: swapped d += x and acc = sx, swapped d += dstride and fy += ys, field pointer fp1; cleaned/inlined fp1 to sp->first). Left: register/scheduling differences.
WIP_FUNC(0x445AC0)
extern "C" void __cdecl sub_445AC0(int dbmp, unsigned char* dbits, TRect* clip, int x, int y,
                                   int w, int h, int sbmp, unsigned char* sbits, Mask446090* mask,
                                   int sx, int sy, int sw, int sh, int doclip, int flipx, int flipy,
                                   int transp)
{
    unsigned int dstride;
    int dheight;
    int ddir;
    unsigned int sstride;
    int sheight;
    int sdir;
    if (mask && !mask->any_clear) {
        Blit_445850(dbmp, dbits, clip, x, y, w, h, sbmp, sbits, sx, sy, sw, sh, doclip, flipx, flipy);
        return;
    }
    if (transp < 0)
        transp = 0;
    if (doclip && !Clip_445E70(dbmp, clip, &x, &y, &w, &h, &sx, &sy, &sw, &sh, flipx, flipy))
        return;
    int xs = (sw << 8) / w;
    int ys = (sh << 8) / h;
    sub_446050(dbmp, &dstride, &dheight, &ddir);
    sub_446050(sbmp, &sstride, &sheight, &sdir);
    if (flipy)
        sdir = -sdir;
    int xinv = (w << 8) / sw;
    unsigned char* d;
    if (ddir == 1)
        d = (unsigned char*)(dstride * y);
    else
        d = (unsigned char*)((dheight - y - 1) * dstride);
    d += (int)dbits;
    int acc = sx;
    d += x;
    int i;
    if (!flipx) {
        for (i = 0; i < w; i++) {
            g_66a9a4[i] = acc >> 8;
            acc += xs;
        }
    } else {
        for (i = w - 1; i > -1; i--) {
            g_66a9a4[i] = acc >> 8;
            acc += xs;
        }
    }
    int row;
    int fy;
    unsigned char c;
    Span446090* rows;
    if (!flipx && mask && (rows = mask->rows) != 0) {
        dstride *= ddir;
        fy = sy << 8;
        for (row = 0; row < h; row++) {
            int srow;
            if (sdir == 1)
                srow = fy >> 8;
            else
                srow = sheight - (fy >> 8) - 1;
            Span446090* sp = &rows[fy >> 8];
            unsigned char* s = sbits + srow * sstride + sx;
            if (!sp->empty) {
                int a;
                if (sp->first < sx)
                    a = 0;
                else
                    a = (sp->first - sx) * xinv >> 8;
                int b = (sp->last - sx + 1) * xinv >> 8;
                if (b > w)
                    b = w;
                if (b > a) {
                    if (xinv == 256 && sp->solid)
                        sub_5FE400(d + a, s + a, b - a);
                    else
                        for (i = a; i < b; i++) {
                            c = s[g_66a9a4[i]];
                            if (c != transp)
                                d[i] = c;
                        }
                }
            }
            fy += ys;
            d += dstride;
        }
        return;
    }
    dstride *= ddir;
    fy = sy << 8;
    for (row = 0; row < h; row++) {
        int srow;
        if (sdir == 1)
            srow = fy >> 8;
        else
            srow = sheight - (fy >> 8) - 1;
        unsigned char* s = sbits + srow * sstride + sx;
        for (i = 0; i < w; i++) {
            c = s[g_66a9a4[i]];
            if (c != transp)
                d[i] = c;
        }
        fy += ys;
        d += dstride;
    }
}
#endif

// 0x445E70 — clip a blit: the destination rect (*x,*y,*w,*h) against `clip`
// (inclusive right/bottom) or the bitmap, trimming the source rect by the
// 8.8 scale (mirrored edges with flipx/flipy). 0 when nothing is left.
MATCH_FUNC(0x445E70)
int __cdecl Clip_445E70(int bmp, TRect* clip, int* x, int* y, int* w, int* h,
                        int* sx, int* sy, int* sw, int* sh, int flipx, int flipy)
{
    int left, top, right, bottom;
    if (clip) {
        left = clip->left;
        top = clip->top;
        right = clip->right + 1;
        bottom = clip->bottom + 1;
    } else {
        left = 0;
        top = 0;
        right = *(int*)(bmp + 4);
        bottom = *(int*)(bmp + 8);
    }
    if (bottom < 0)
        bottom = -bottom;
    right--;
    bottom--;
    if (*x > right)
        return 0;
    if (*y > bottom)
        return 0;
    if (*x + *w - 1 < left)
        return 0;
    if (*y + *h - 1 < top)
        return 0;
    if (*w < 1)
        return 0;
    if (*h < 1)
        return 0;
    int xs = (*sw << 8) / *w;
    int ys = (*sh << 8) / *h;
    int d;
    if (*x < left) {
        d = left - *x;
        *x = left;
        *w -= d;
        d = (d << 8) * xs >> 16;
        if (!flipx)
            *sx += d;
        *sw -= d;
    }
    if (*y < top) {
        d = top - *y;
        *y = top;
        *h -= d;
        d = (d << 8) * ys >> 16;
        if (!flipy)
            *sy += d;
        *sh -= d;
    }
    if (*w + *x - 1 > right) {
        d = *w - right + *x - 1;
        *w -= d;
        d = (d << 8) * xs >> 16;
        *sw -= d;
        if (flipx)
            *sx += d;
    }
    if (*h + *y - 1 > bottom) {
        d = *h - bottom + *y - 1;
        *h -= d;
        d = (d << 8) * ys >> 16;
        *sh -= d;
        if (flipy)
            *sy += d;
    }
    if (*w < 1 || *h < 1 || *sw < 1 || *sh < 1)
        return 0;
    return 1;
}

MATCH_FUNC(0x446050)
int __cdecl sub_446050(int a1, unsigned int* a2, int* a3, int* a4)
{
    int result;
    *a2 = (*(int*)(a1 + 4) + 3) & 0xFFFFFFFC;
    result = *(int*)(a1 + 8);
    *a3 = result;
    if (result < 0) {
        *a3 = -result;
        result = (int)a4;
        *a4 = 1;
    } else {
        *a4 = -1;
    }
    return result;
}

// 0x446090 — scan an 8-bit image (header bmp, pixels bits) row by row into
// out->rows; the spans are dropped again when no pixel is 0. Returns
// out->any_clear, or 1 when the allocation fails.
// WIP: register roles only (orig esi=empty edi=first ebx=width reloaded per
// row and reused for solid, ebp=row*16; ours ebp=empty esi=first edi=width).
// permute --climb 8: 71 -> 60 lines by decl moves only (not applied).
// W8 ralog: ours keeps `any` in registers and gives empty ebp at prio 0; the
// original spills any ([esp+0x14]) and width (reloaded per row into ebx, then
// ebx = solid), empty esi, first edi, ebp = row*16. Not retried. Park.
// WIP: 34 instructions differ (was 49; permute: declaration reorder, field pointer fp1 = &out->rows, commutative operands, swapped first/last stores and empty/first assignment). Left: register roles only (orig esi=empty edi=first ebx=width reloaded per row and reused for solid, ebp=row*16; ours ebp=empty esi=first edi=width).
// blk-near 2026-12-18: 6 tries + cached guided_search (no improvement), best blk 34 (baseline), no drop.
// Tried remove fp1 direct stores (34), move width before malloc (36), move width before malloc + any=0 after failure (35),
// expand else-if any nested (34), declare any top + assign after failure (39), rewrite row loop as while (34); guided_search 34 -> 34.
// 2026-12-20: scripted 2^5 (width before/after malloc, any = 0 before/after, store order, fp1, ternary):
// best 34 (this form); `empty = 0; first = x;` (the original's order) 47..52. ralog: first/empty tie at prio
// 52 and last (46) comes after them; the original needs last coloured first (edx).
// 2026-12-21 wave 6 (34): bmp as void*/int*/char* parameter with the width read through it: 34 (the width
// load stays hoisted above the malloc call; the original loads it after the null test).
WIP_FUNC(0x446090)
int __cdecl sub_446090(int bmp, Mask446090* out, unsigned char* bits)
{
    unsigned int stride;
    int height;
    int dir;
    sub_446050(bmp, &stride, &height, &dir);
    int any = 0;
    out->rows = (Span446090*)sub_5F8F80(16 * height);
    if (!out->rows)
        return 1;
    int width = *(int*)(4 + bmp);
    for (int row = 0; row < height; row++) {
        Span446090** fp1 = &out->rows;
        unsigned char* p = bits + (dir == 1 ? row : height - row - 1) * stride;
        int empty = 1;
        int first = width;
        int x;
        for (x = 0; x < width; x++) {
            if (p[x]) {
                if (empty) {
                    first = x;
                    empty = 0;
                }
            } else if (!any)
                any = 1;
        }
        int last = first;
        if (!empty)
            for (x = 1 + first; x < width; x++)
                if (p[x])
                    last = x;
        int solid = 1;
        if (!empty)
            for (x = first; x <= last; x++)
                if (!p[x]) {
                    solid = 0;
                    break;
                }
        (*fp1)[row].empty = empty;
        (*fp1)[row].solid = solid;
        (*fp1)[row].last = last;
        (*fp1)[row].first = first;
    }
    out->any_clear = any;
    if (!any)
        sub_5F90B0(out->rows);
    return any;
}

// 0x4461F0 — load a JASC-PAL text palette ("JASC-PAL" / "0100" / count, then
// "r g b" lines) from the file `name`, or from the 'bina' resource `id` when
// id != -1, and build a GDI palette. A 256-entry palette is patched: with
// `remap`, from the 0x6521D8 {index, r, g, b} table (terminated by index < 0),
// else entry 0 black and entry 255 white. With `remap` and the app option
// bytes +0x3C/+0x3D of the 0x6645C4 object's +0x68 record == 1, the result is
// also handed to 0x446D50. Returns the HPALETTE or 0.
MATCH_FUNC(0x4461F0)
void* sub_4461F0(char* name, int id, int remap)
{
    int owned = -1;
    void* hpal = 0;
    int size;
    char* buf = 0;
    if (name != 0 && *name != 0 && id == -1) {
        int fh = sub_5FDCD4(name, 0x8000);
        if (fh != -1) {
            sub_5FDFB5(fh, 0, 2);
            int len = sub_5FDFA4(fh);
            buf = (char*)sub_5F8F80(len);
            if (buf != 0) {
                sub_5FDFB5(fh, 0, 0);
                sub_5FDADE(fh, buf, len);
                owned = 1;
            }
            sub_5FDA2B(fh);
            if (buf == 0)
                return 0;
        }
    } else if (id != -1) {
        char* res = (char*)sub_4BE490(0x62696e61, id, &owned, &size);
        if (owned == 0) {
            buf = (char*)sub_5F8F80(size);
            sub_5FE400(buf, res, size);
            owned = 1;
        } else {
            buf = res;
        }
    }
    if (buf == 0)
        return 0;
    char seps[] = " \n";
    char* tok;
    if ((tok = sub_5FE735(buf, seps)) != 0 &&
        (tok = sub_5FE735(0, seps)) != 0 &&
        (tok = sub_5FE735(0, seps)) != 0) {
        int count = sub_5FCFDC(tok);
        TLogPal44* pal = (TLogPal44*)sub_5F8F80(count * 4 + 8);
        int complete = 0;
        if (pal != 0) {
            pal->count = (unsigned short)count;
            pal->version = 0x300;
            for (int i = 0; i < count; i++) {
                if ((tok = sub_5FE735(0, seps)) == 0) break;
                pal->entries[i].peRed = (unsigned char)sub_5FD067(tok);
                if ((tok = sub_5FE735(0, seps)) == 0) break;
                pal->entries[i].peGreen = (unsigned char)sub_5FD067(tok);
                if ((tok = sub_5FE735(0, seps)) == 0) break;
                pal->entries[i].peBlue = (unsigned char)sub_5FD067(tok);
                pal->entries[i].peFlags = 0;
                if (i == count - 1)
                    complete = 1;
            }
            if (complete) {
                if (count == 0x100) {
                    if (remap) {
                        TPalFix44* f = g_6521d8;
                        int idx = f->index;
                        while (idx >= 0) {
                            pal->entries[idx].peRed = f->r;
                            pal->entries[idx].peGreen = f->g;
                            pal->entries[idx].peBlue = f->b;
                            pal->entries[idx].peFlags = 0;
                            f++;
                            idx = f->index;
                        }
                    } else {
                        pal->entries[0].peRed = 0;
                        pal->entries[0].peGreen = 0;
                        pal->entries[0].peBlue = 0;
                        pal->entries[0xff].peRed = 0xff;
                        pal->entries[0xff].peGreen = 0xff;
                        pal->entries[0xff].peBlue = 0xff;
                        pal->entries[0].peFlags = 0;
                    }
                }
                hpal = CreatePalette(pal);
                if (remap != 0) {
                    char* app = (char*)ADDR(*(int*)((char*)ADDR(g_game_6645c4) + 0x68));
                    if (app[0x3c] == 1 || app[0x3d] == 1)
                        sub_446D50(hpal);
                }
            }
            sub_5F90B0(pal);
        }
    }
    if (buf != 0 && owned == 1)
        sub_5F90B0(buf);
    return hpal;
}

#ifndef MATCHED_NATIVE
// 0x4464E0 — open a DIB: read the file's header (0x446610), grow the block to
// hold the bits and read them; no such file: lock the RT_BITMAP resource.
MATCH_FUNC(0x4464E0)
void* __cdecl OpenDIB_4464E0(char* name)
{
    TOfStruct of;
    int fh = OpenFile(name, &of, 0);
    if (fh == -1) {
        void* r = FindResourceA(GetModuleHandleA(0), name, (const char*)2);
        if (r)
            return LockResource(LoadResource(GetModuleHandleA(0), r));
        return 0;
    }
    TBmpInfoHdr* lpbi = ReadDibBitmapInfo_446610(fh);
    if (!lpbi)
        return 0;
    unsigned long bits = lpbi->biSizeImage;
    unsigned long len = lpbi->biSize + DibNumColors(lpbi) * sizeof(TRgbQuad) + bits;
    GlobalUnlock(GlobalHandle(lpbi));
    TBmpInfoHdr* p = (TBmpInfoHdr*)GlobalLock(GlobalReAlloc(GlobalHandle(lpbi), len, 0));
    if (!p) {
        GlobalUnlock(GlobalHandle(lpbi));
        GlobalFree(GlobalHandle(lpbi));
        lpbi = 0;
    } else {
        lpbi = p;
        _hread(fh, (char*)lpbi + lpbi->biSize + DibNumColors(lpbi) * sizeof(TRgbQuad), bits);
    }
    _lclose(fh);
    return lpbi;
}
#endif

#ifndef MATCHED_NATIVE
// 0x446610 — read a DIB's file + info headers (core headers converted), fill
// in the image size / colour counts, allocate and lock header + palette and
// read the palette; seek to the bits.
MATCH_FUNC(0x446610)
TBmpInfoHdr* __cdecl ReadDibBitmapInfo_446610(int fh)
{
    TBmpFileHdr bf;
    TBmpInfoHdr bi;
    TBmpCoreHdr bc;
    if (fh == -1)
        return 0;
    long off = _llseek(fh, 0, 1);
    if (_hread(fh, &bf, sizeof(bf)) != sizeof(bf))
        return 0;
    if (bf.bfType != 0x4d42) {
        bf.bfOffBits = 0;
        _llseek(fh, off, 0);
    }
    if (_hread(fh, &bi, sizeof(bi)) != sizeof(bi))
        return 0;
    int size = bi.biSize;
    if (size == sizeof(TBmpCoreHdr)) {
        bc = *(TBmpCoreHdr*)&bi;
        bi.biSize = sizeof(TBmpInfoHdr);
        bi.biWidth = bc.bcWidth;
        bi.biHeight = bc.bcHeight;
        bi.biPlanes = bc.bcPlanes;
        bi.biBitCount = bc.bcBitCount;
        bi.biCompression = 0;
        bi.biSizeImage = 0;
        bi.biXPelsPerMeter = 0;
        bi.biYPelsPerMeter = 0;
        bi.biClrUsed = 0;
        bi.biClrImportant = 0;
        _llseek(fh, (long)sizeof(TBmpCoreHdr) - (long)sizeof(TBmpInfoHdr), 1);
    }
    unsigned long ncolors = DibNumColors(&bi);
    if (bi.biSizeImage == 0)
        bi.biSizeImage = ((bi.biBitCount * (unsigned long)bi.biWidth + 31) >> 3 & ~3) * bi.biHeight;
    if (bi.biClrUsed == 0 && bi.biBitCount <= 8)
        bi.biClrUsed = 1 << bi.biBitCount;
    if (bi.biClrImportant == 0)
        bi.biClrImportant = bi.biClrUsed;
    unsigned long palsize = ncolors * sizeof(TRgbQuad);
    TBmpInfoHdr* lpbi = (TBmpInfoHdr*)GlobalLock(GlobalAlloc(2, bi.biSize + palsize));
    if (!lpbi)
        return 0;
    *lpbi = bi;
    TRgbQuad* rgb = (TRgbQuad*)((char*)lpbi + lpbi->biSize);
    if (ncolors) {
        if (size == sizeof(TBmpCoreHdr)) {
            _hread(fh, rgb, ncolors * sizeof(TRgbTriple));
            for (int i = ncolors - 1; i >= 0; i--) {
                TRgbQuad q;
                q.rgbRed = ((TRgbTriple*)rgb)[i].rgbtRed;
                q.rgbBlue = ((TRgbTriple*)rgb)[i].rgbtBlue;
                q.rgbGreen = ((TRgbTriple*)rgb)[i].rgbtGreen;
                q.rgbReserved = 0;
                rgb[i] = q;
            }
        } else {
            _hread(fh, rgb, palsize);
        }
    }
    if (bf.bfOffBits != 0)
        _llseek(fh, off + bf.bfOffBits, 0);
    return lpbi;
}
#endif

#ifndef MATCHED_NATIVE
#define RGB446840(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                            | (((unsigned long)(unsigned char)(b)) << 16)))
#endif
#ifndef MATCHED_NATIVE
// 0x446840 — map a locked DIB onto the palette `pal`: build an index table
// from the DIB colours (GetNearestPaletteIndex), resize the colour table to
// the palette's entry count (moving the bits), remap the pixels (BI_RGB 8/4,
// RLE8, RLE4) and copy the palette in. With `remap`, colour `trans` (the
// first pixel of the top row, or 0 with `keep0`) maps to 0 and colours that
// map to 0 get the first non-zero index found by stepping off colour 0.
// The GlobalReAlloc'd block is assumed not to move (the lock is dropped).
MATCH_FUNC(0x446840)
void __cdecl sub_446840(void* dib, int pal, int remap, int keep0)
{
    TBmpInfoHdr* lpbi = (TBmpInfoHdr*)dib;
    void* hpal = (void*)pal;
    int npal = 0;
    unsigned char deflt = 0;
    unsigned char trans = 0;
    unsigned char map[256];
    PaletteEntry pe;
    if (!hpal || !lpbi)
        return;
    TRgbQuad* rgb = (TRgbQuad*)((char*)lpbi + lpbi->biSize);
    GetObjectA(hpal, 4, &npal);
    int ncolors = DibNumColors(lpbi);
    unsigned long size = lpbi->biSizeImage;
    if (size == 0)
        size = ((lpbi->biBitCount * (unsigned long)lpbi->biWidth + 31) >> 3 & ~3) * lpbi->biHeight;
    unsigned char* bits = DibBits(lpbi);
    int i;
    if (remap) {
        if (keep0)
            trans = 0;
        else
            trans = bits[((lpbi->biWidth + 3) & ~3) * (lpbi->biHeight - 1)];
        int r = rgb[0].rgbRed;
        int g = rgb[0].rgbGreen;
        int b = rgb[0].rgbBlue;
        deflt = 0;
        int wrapped = 0;
        int step = 1;
        do {
            r += step;
            g += step;
            b += step;
            if (r > 255 || g > 255 || b > 255 || r < 0 || g < 0 || b < 0) {
                if (wrapped)
                    break;
                step = -1;
                wrapped = 1;
                r = rgb[0].rgbRed;
                g = rgb[0].rgbGreen;
                b = rgb[0].rgbBlue;
            }
        } while (!(deflt = GetNearestPaletteIndex(hpal, RGB446840(r, g, b))));
    }
    for (i = 0; i < ncolors; i++) {
        if (remap) {
            if (i == trans)
                map[i] = 0;
            else {
                map[i] = GetNearestPaletteIndex(hpal, RGB446840(rgb[i].rgbRed, rgb[i].rgbGreen, rgb[i].rgbBlue));
                if (!map[i])
                    map[i] = deflt;
            }
        } else
            map[i] = GetNearestPaletteIndex(hpal, RGB446840(rgb[i].rgbRed, rgb[i].rgbGreen, rgb[i].rgbBlue));
    }
    lpbi->biClrUsed = npal;
    if (npal > ncolors) {
        GlobalUnlock(GlobalHandle(lpbi));
        GlobalLock(GlobalReAlloc(GlobalHandle(lpbi), lpbi->biSize + npal * sizeof(TRgbQuad) + size, 0));
        CopyBack_446D20((char*)DibBits(lpbi), (char*)bits, size);
        bits = DibBits(lpbi);
    } else if (npal < ncolors) {
        sub_5FE7E0(DibBits(lpbi), bits, size);
        GlobalUnlock(GlobalHandle(lpbi));
        GlobalLock(GlobalReAlloc(GlobalHandle(lpbi), lpbi->biSize + npal * sizeof(TRgbQuad) + size, 0));
        bits = DibBits(lpbi);
    }
    switch (lpbi->biCompression) {
    case 2:
        ((void(__cdecl*)(unsigned char*, unsigned long, unsigned char*))M_446D10)(bits, size, map);
        break;
    case 1:
        RemapRle_446CA0(bits, size, map);
        break;
    case 0:
        if (lpbi->biBitCount == 8)
            Remap_446C30(bits, size, map);
        else
            Remap4_446C60(bits, size, map);
        break;
    }
    for (i = 0; i < npal; i++) {
        GetPaletteEntries(hpal, i, 1, &pe);
        rgb[i].rgbRed = pe.peRed;
        rgb[i].rgbGreen = pe.peGreen;
        rgb[i].rgbBlue = pe.peBlue;
        rgb[i].rgbReserved = 0;
    }
}
#endif
#undef RGB446840

// 0x446C30 — remap n pixel bytes in place through a 256-byte table.
MATCH_FUNC(0x446C30)
void __cdecl Remap_446C30(unsigned char* p, unsigned int n, unsigned char* table)
{
    for (; n > 0; n--)
    {
        *p = table[*p];
        p++;
    }
}

// 0x446C60 — remap n bytes of packed 4-bit pixels (both nibbles) in place.
MATCH_FUNC(0x446C60)
void __cdecl Remap4_446C60(unsigned char* p, unsigned int n, unsigned char* table)
{
    for (; n > 0; n--)
    {
        unsigned int c = *p;
        *p = (unsigned char)((table[c >> 4] << 4) | table[c & 0xf]);
        p++;
    }
}

// 0x446CA0 — remap an RLE pixel stream in place: (count, colour) pairs get
// the colour remapped; escape 0 then 0 = end of line, 1 = end, 2 = skip two
// bytes, n = n literal bytes (padded to even).
MATCH_FUNC(0x446CA0)
void __cdecl RemapRle_446CA0(unsigned char* src, int unused, unsigned char* table)
{
    unsigned char* p = src;
    for (;;)
    {
        unsigned char c = *p;
        unsigned char n = p[1];
        p++;
        if (c == 0)
        {
            p++;
            switch (n)
            {
            case 0:
                break;
            case 1:
                return;
            case 2:
                p += 2;
                break;
            default:
                if (n > 0)
                {
                    unsigned int i = n;
                    do
                    {
                        *p = table[*p];
                        p++;
                    } while (--i);
                }
                if (n & 1)
                    p++;
                break;
            }
        }
        else
            *p++ = table[n];
    }
}

MATCH_FUNC(0x446D10)
void M_446D10()
{
}

// 0x446D20 — copy n bytes backwards (overlap-safe memmove to higher addresses).
MATCH_FUNC(0x446D20)
void __cdecl CopyBack_446D20(char* dst, char* src, int n)
{
    char* d = dst + n - 1;
    char* s = src + n - 1;
    while (n--)
        *d-- = *s--;
}

// 0x446D50 — make the palette's entries 10..245 PC_RESERVED copies of
// themselves on top of the system palette (when either palette read fails,
// patch the 0x6521D8 {index, r, g, b} entries in), then resize hpal to 256
// and write the result back.
MATCH_FUNC(0x446D50)
void __cdecl sub_446D50(void* hpal)
{
#ifndef MATCHED_NATIVE
    unsigned char sys[256][4];
    unsigned char pal[256][4];
    int sys_fail = 0;
    int pal_fail = 0;
    void* wnd = GetActiveWindow();
    void* dc;
    if (wnd)
        dc = GetDC(wnd);
    else
        dc = GetDC(0);
    if (!GetSystemPaletteEntries(dc, 0, 256, sys))
        sys_fail = 1;
    if (!GetPaletteEntries(hpal, 0, 256, pal))
        pal_fail = 1;
    for (int i = 10; i < 246; i++) {
        sys[i][0] = pal[i][0];
        sys[i][1] = pal[i][1];
        sys[i][2] = pal[i][2];
        sys[i][3] = 1;
    }
    if (sys_fail || pal_fail) {
        for (TPalFix446D50* f = g_6521d8_446D50; f->index >= 0; f++) {
            sys[f->index][0] = f->r;
            sys[f->index][1] = f->g;
            sys[f->index][2] = f->b;
            sys[f->index][3] = 0;
        }
    }
    ReleaseDC(wnd, dc);
    ResizePalette(hpal, 256);
    SetPaletteEntries(hpal, 0, 256, sys);
#endif
}

// 0x446E70 — release a GlobalAlloc'd block from its locked pointer.
MATCH_FUNC(0x446E70)
void __cdecl FreeGlobal_446E70(void* p)
{
#ifndef MATCHED_NATIVE
    GlobalUnlock(GlobalHandle(p));
    GlobalFree(GlobalHandle(p));
#endif
}

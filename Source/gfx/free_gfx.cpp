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

void sub_4654A0();
void Init_4654D0();

// 0x465490 — tail-call forwarder to the array clear.
MATCH_FUNC(0x465490)
void sub_465490()
{
    sub_4654A0();
}

MATCH_FUNC(0x4654A0)
void sub_4654A0()
{
    int n = 0x28;
    S4654A0* p = &g_66d7e8[0];
    do {
        p->field_00 = 0;
        p->field_04 = 0;
        p->field_08 = 0;
        ++p;
    } while (--n);
}

// 0x4654C0 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x4654C0)
void sub_4654C0()
{
    Init_4654D0();
}

MATCH_FUNC(0x4654D0)
void Init_4654D0()
{
    *(volatile float*)&g_66d4b0 = 0.0f;
    *(volatile float*)&g_66d4b4 = 1.0f;
    *(volatile float*)&g_66d4b8 = 0.0f;
}

// 0x4654F0 — dominant 0x190 category (< 9) over `n` units' 0x52BDA0 records;
// categories 0/1/2 (and an empty list) report 2.
struct S4654F0Rec {
    char pad_000[0x190];
    unsigned char cat_190;        // +0x190
};
#include "sim/C_vt627094.hpp"   // folded: S4654F0Unit
#pragma intrinsic(memset)
MATCH_FUNC(0x4654F0)
int __cdecl sub_4654F0(C_vt627094** units, int n)
{
    int counts[9];
    if (!units || n < 1)
        return 2;
    memset(counts, 0, sizeof(counts));
    for (int i = 0; i < n; i++) {
        C_vt627094* u = units[i];
        if (u && u->GetAI_52BDA0()) {
            unsigned char c = ((S4654F0Rec*)u->GetAI_52BDA0())->cat_190;
            if (c < 9)
                counts[c]++;
        }
    }
    int best = 0;
    for (int k = 1; k < 9; k++)
        if (counts[k] > counts[best])
            best = k;
    if (best == -1 || best == 0 || best == 2 || best == 1)
        return 2;
    return best;
}
#pragma function(memset)

// 0x4655B0 — clamp a world point (x at +0, y at +8) into the game map
// (y is clamped against the map width too, as in the original).
struct S4655B0Map {
    char pad_00[8];
    int width_8;                  // +0x08
    int height_c;                 // +0x0C
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
struct S4655B0Game {
    char pad_000[0x41c];
    C_vt62D238* world_41c;      // +0x41C game world
};
class C_vt62C1E0;
extern C_vt62C1E0* g_6645c4;
MATCH_FUNC(0x4655B0)
void __cdecl sub_4655B0(float* p)
{
    S4655B0Map* m = ((S4655B0Map*)((S4655B0Game*)g_6645c4)->world_41c->map_34);
    if (!m)
        return;
    if (p[0] < 0.0f)
        p[0] = 0.0f;
    if (p[2] < 0.0f)
        p[2] = 0.0f;
    if ((float)m->width_8 <= p[0])
        p[0] = (float)m->width_8 - 0.1f;
    if ((float)m->height_c <= p[2])
        p[2] = (float)m->width_8 - 0.1f;
}

// 0x465630 — split `n` into a near-square grid: *cols from floor(sqrt(n)),
// *rows = ceil(n / cols), then shrink cols while cols > rows / 2.
extern "C" double __cdecl floor(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
MATCH_FUNC(0x465630)
void __cdecl sub_465630(int n, int* cols, int* rows)
{
    int r = (int)floor(sqrt((double)n));
    if (r <= 0)
        r = 1;
    *cols = n / r;
    if (*cols <= 0)
        *cols = 1;
    *rows = n / *cols;
    if (n % *cols > 0)
        (*rows)++;
    while (*cols > *rows / 2) {
        (*cols)--;
        if (*cols <= 0) {
            *cols = 1;
            *rows = n;
            return;
        }
        *rows = n / *cols;
        if (n % *cols > 0)
            (*rows)++;
    }
}

// 0x4656D0 — 0x465630 with the two outputs swapped.
MATCH_FUNC(0x4656D0)
void __cdecl sub_4656D0(int n, int* rows, int* cols)
{
    int r = (int)floor(sqrt((double)n));
    if (r <= 0)
        r = 1;
    *cols = n / r;
    if (*cols <= 0)
        *cols = 1;
    *rows = n / *cols;
    if (n % *cols > 0)
        (*rows)++;
    while (*cols > *rows / 2) {
        (*cols)--;
        if (*cols <= 0) {
            *cols = 1;
            *rows = n;
            return;
        }
        *rows = n / *cols;
        if (n % *cols > 0)
            (*rows)++;
    }
}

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
MATCH_FUNC(0x465770)
int __cdecl sub_465770(void* unit, void* target)
{
    S465770Unit* u = (S465770Unit*)unit;
    S465770Target* t = (S465770Target*)target;
    if (!u)
        return -1;
    S465770Type* ty = u->type_8;
    if (ty->kind_4 == 0x46 && ty->b_1b1 > 0)
        return 3;
    if (t && ty->class_16 == 0xd && !u->sub_c->Get_48F970()) {
        short id = u->type_8->id_10;
        if ((id == 0x23 || id == 0x1a6 || id == 0x224) && t->b_4e == 0x50)
            return 0;
    }
    switch (u->type_8->class_16) {
    case 6: case 25: case 28: case 45: case 46: case 50: case 56:
        return 1;
    case 12: case 24: case 35: case 47: case 57:
        return 0;
    case 0: case 23: case 26: case 36: case 44: case 55:
        return 2;
    case 1: case 4: case 13: case 17: case 18: case 19: case 43: case 51:
    case 54: case 58: case 59:
        return 3;
    }
    return -1;
}

// 0x465860 — a unit type's +0x34 speed, x1.25 for the fast classes and the
// class-13 ids 0x23/0x1A6/0x224; 0.5 without a unit.
MATCH_FUNC(0x465860)
float __cdecl sub_465860(S465770Unit* u)
{
    if (!u)
        return 0.5f;
    S465770Type* ty = u->type_8;
    short c = ty->class_16;
    switch (c) {
    case 12: case 24: case 35: case 36: case 47: case 57:
        return ty->f_34 * 1.25f;
    }
    if (c == 0xd) {
        short id = ty->id_10;
        if (id == 0x23 || id == 0x1a6 || id == 0x224)
            return ty->f_34 * 1.25f;
    }
    return ty->f_34;
}



MATCH_FUNC(0x440740)
void M_440740()
{
}

MATCH_FUNC(0x440750)
void M_440750()
{
}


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

extern "C" __declspec(dllimport) void* __stdcall GetActiveWindow();
extern "C" __declspec(dllimport) void* __stdcall GetDC(void* wnd);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(void* wnd, void* dc);
extern "C" __declspec(dllimport) unsigned __stdcall GetSystemPaletteEntries(void* dc, unsigned start, unsigned n, void* out);
extern "C" __declspec(dllimport) unsigned __stdcall GetPaletteEntries(void* pal, unsigned start, unsigned n, void* out);
extern "C" __declspec(dllimport) unsigned __stdcall SetPaletteEntries(void* pal, unsigned start, unsigned n, const void* in);
extern "C" __declspec(dllimport) int __stdcall ResizePalette(void* pal, unsigned n);
struct TPalFix446D50 {
    int index;
    unsigned char r, g, b, pad;
};
extern TPalFix446D50 g_6521d8_446D50[];   // = g_6521d8 (typed TPalFix44 further down)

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
extern "C" __declspec(dllimport) void* __stdcall GlobalHandle(const void* p);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* h);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* h);
MATCH_FUNC(0x446E70)
void __cdecl FreeGlobal_446E70(void* p)
{
#ifndef MATCHED_NATIVE
    GlobalUnlock(GlobalHandle(p));
    GlobalFree(GlobalHandle(p));
#endif
}

// 0x445850..0x446090: 8-bit DIB blit helpers (bitmap header: +4 width,
// +8 height, negative = top-down; 0x446050 gives stride/height/direction).
struct Rect445E70 {
    int left, top, right, bottom;
};
int __cdecl Clip_445E70(int bmp, Rect445E70* clip, int* x, int* y, int* w, int* h,
                        int* sx, int* sy, int* sw, int* sh, int flipx, int flipy);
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
// 0x445850 — blit (sx,sy,sw,sh) of the 8-bit source DIB onto (x,y,w,h) of the
// destination, clipped to `clip` (or the bitmap) when `doclip`; 1:1 rows go
// through memcpy, else 8.8 fixed-point scaling through the 0x66A9A4 column
// table; flipx mirrors, flipy reverses the source rows.
// WIP: register roles and frame homes only (orig edi=dbmp, esi=xs, ebp=dstride
// cached; sdir cached in ecx after the flip; stride/dir locals in the a1/a3/
// a14/a16 homes, ours permuted). permute --climb 8: no change.
// WIP: 94 instructions differ (was 108; permute: moved dstride *= ddir before s block (dstride unused in s computation); cleaned neutral if->ternary/tmp1, pad1, compound expansion, and sdir/sheight decl reorder). Left: register/scheduling differences.
WIP_FUNC(0x445850)
void __cdecl Blit_445850(int dbmp, unsigned char* dbits, Rect445E70* clip, int x, int y, int w, int h,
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
extern "C" void __cdecl sub_445AC0(int dbmp, unsigned char* dbits, Rect445E70* clip, int x, int y,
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
int __cdecl Clip_445E70(int bmp, Rect445E70* clip, int* x, int* y, int* w, int* h,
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

extern void* __cdecl sub_5F8F80(int size);
extern void __cdecl sub_5F90B0(void* p);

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

struct TPalEntry44 {
    unsigned char r, g, b, flags;
};
struct TLogPal44 {
    unsigned short version;
    unsigned short count;
    TPalEntry44 entries[1];
};
struct TPalFix44 {
    int index;
    unsigned char r, g, b, pad;
};
extern TPalFix44 g_6521d8[];
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern "C" __declspec(dllimport) void* __stdcall CreatePalette(const TLogPal44* pal);
extern int __cdecl sub_5FDCD4(char* path, int flags);
extern int __cdecl sub_5FDFB5(int fh, int off, int whence);
extern int __cdecl sub_5FDFA4(int fh);
extern void* __cdecl sub_5F8F80(int size);
extern int __cdecl sub_5FDADE(int fh, void* buf, int n);
extern int __cdecl sub_5FDA2B(int fh);
extern void __cdecl sub_5F90B0(void* p);
extern int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4);
extern char* __cdecl sub_5FE735(char* s, char* delim);
extern int __cdecl sub_5FCFDC(char* s);
extern int __cdecl sub_5FD067(char* a1);
extern void __cdecl sub_446D50(void* pal);
extern void* __cdecl sub_5FE400(void* dst, const void* src, int n);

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
                pal->entries[i].r = (unsigned char)sub_5FD067(tok);
                if ((tok = sub_5FE735(0, seps)) == 0) break;
                pal->entries[i].g = (unsigned char)sub_5FD067(tok);
                if ((tok = sub_5FE735(0, seps)) == 0) break;
                pal->entries[i].b = (unsigned char)sub_5FD067(tok);
                pal->entries[i].flags = 0;
                if (i == count - 1)
                    complete = 1;
            }
            if (complete) {
                if (count == 0x100) {
                    if (remap) {
                        TPalFix44* f = g_6521d8;
                        int idx = f->index;
                        while (idx >= 0) {
                            pal->entries[idx].r = f->r;
                            pal->entries[idx].g = f->g;
                            pal->entries[idx].b = f->b;
                            pal->entries[idx].flags = 0;
                            f++;
                            idx = f->index;
                        }
                    } else {
                        pal->entries[0].r = 0;
                        pal->entries[0].g = 0;
                        pal->entries[0].b = 0;
                        pal->entries[0xff].r = 0xff;
                        pal->entries[0xff].g = 0xff;
                        pal->entries[0xff].b = 0xff;
                        pal->entries[0].flags = 0;
                    }
                }
                hpal = CreatePalette(pal);
                if (remap != 0) {
                    char* app = (char*)ADDR(*(int*)((char*)ADDR(g_6645c4) + 0x68));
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


class S44GetBulk {
public:
    int Get_440730();
    int GetDesignH_4474F0();
    int GetDesignW_447500();
    int Get_44B9E0();
};

MATCH_FUNC(0x440730)
int S44GetBulk::Get_440730()
{
    return *(int*)((char*)this + 0xf0);
}

#include "gfx/S45SetBulk.hpp"

MATCH_FUNC(0x45AF60)
void S45SetBulk::SetByte_45AF60(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x196) = v;
}

class S440720 {
public:
    char pad_00[0x1c];
    int Get_440720();
};
MATCH_FUNC(0x440720)
int S440720::Get_440720()
{
    return *(int*)((char*)this + 0x1c);
}


// Scalar deleting destructor wrappers.



extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);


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
    C_vt62D238* world_41c;      // +0x41C
};

MATCH_FUNC(0x440760)
void __stdcall sub_440760(int* idsA, int nA, int* idsB, int nB, float* outA, float* outB)
{
    int i;
    int j;
    if (idsA == 0 || nA <= 0 || idsB == 0 || nB <= 0) {
        *outB = 3.4028235e38f;
        *outA = 3.4028235e38f;
        return;
    }
    float sumA = 0.0f;
    float hpB = 0.0f;
    for (i = 0; i < nB; i++) {
        C_vt62D238* wi = ((T440760Game*)g_6645c4)->world_41c;
        T440760Unit* b = ((T440760Unit*)wi->GetObject_5EA420(idsB[i]));
        if (b == 0)
            continue;
        hpB += b->field_30;
        for (j = 0; j < nA; j++) {
            C_vt62D238* wj = ((T440760Game*)g_6645c4)->world_41c;
            T440760Unit* a = ((T440760Unit*)wj->GetObject_5EA420(idsA[j]));
            if (a == 0 || a->AI_52BDA0() == 0)
                continue;
            float t = b->Get_120(a);
            if (t <= 1e-7f) {
                if (a->AI_52BDA0()->Check_C0(b->field_04, 0) == 1)
                    sumA += b->field_30 * 0.1f;
            } else
                sumA += t / a->Get_11C();
        }
    }
    if (sumA < 1e-7f)
        *outA = 3.4028235e38f;
    else
        *outA = hpB / sumA;
    float sumB = 0.0f;
    float hpA = 0.0f;
    for (i = 0; i < nA; i++) {
        C_vt62D238* wi = ((T440760Game*)g_6645c4)->world_41c;
        T440760Unit* b = ((T440760Unit*)wi->GetObject_5EA420(idsA[i]));
        if (b == 0)
            continue;
        hpA += b->field_30;
        for (j = 0; j < nB; j++) {
            C_vt62D238* wj = ((T440760Game*)g_6645c4)->world_41c;
            T440760Unit* a = ((T440760Unit*)wj->GetObject_5EA420(idsB[j]));
            if (a == 0 || a->AI_52BDA0() == 0)
                continue;
            float t = b->Get_120(a);
            if (t <= 1e-7f) {
                if (a->AI_52BDA0()->Check_C0(b->field_04, 0) == 1)
                    sumB += b->field_30 * 0.1f;
            } else
                sumB += t / a->Get_11C();
        }
    }
    if (sumB < 1e-7f)
        *outB = 3.4028235e38f;
    else
        *outB = hpA / sumB;
}
#endif

// 0x440A20 — growable pointer array: reallocate the +0x00 table to hold n
// entries (or 32 more than now when n only just outgrows it), keeping the
// old entries. Returns 0 when the allocation fails.
// WIP: only diff is a register swap (original: count in ebx, new table in edi;
// ours the reverse). Tried ternary/||/&&/nested-if forms, reassigning n, local
// declaration orders, while loop, operator new, delete[], swapped loop tests.
#include "gfx/S440A20.hpp"
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// w3 sweep (all still c->edi, p->ebx; the store order follows the registers):
// permute safe/--types/--loose, single-def `if (n < cap || (c = cap+32) <= n)
// c = n;`, dead `p = 0`/`c = 0` initialisers, `p != 0` return, operator new.
// W8 (ralog: c prio 31 w16 > p prio 23 w10): n reused as c, `c = n` init,
// while loop, `return (int)p`: still c->edi. Recommend park.
// prio scan 2026-12-17: c prio 31 -> 23 (tie behind p) matched; lever: no
// read-modify of c (compare cap+32 itself, c = n written in both arms).
MATCH_FUNC(0x440A20)
int S440A20::Grow_440A20(int n)
{
    int c;
    if (n >= cap_0c) {
        if (cap_0c + 32 > n)
            c = cap_0c + 32;
        else
            c = n;
    } else
        c = n;
    void** p = new void*[c];
    if (p == 0)
        return 0;
    for (int i = 0; i < cap_0c && i < c; i++)
        p[i] = data_00[i];
    delete data_00;
    data_00 = p;
    cap_0c = c;
    return 1;
}

extern void __cdecl Hook_4378C0(void* a1, int a2, void* a3);
void __cdecl Hook_4378C0_2Arg(void* a1, int a2)
{
    Hook_4378C0(a1, a2, 0);
}

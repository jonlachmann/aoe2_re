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
int __cdecl sub_4654F0(RGE_Static_Object** units, int n)
{
    int counts[9];
    if (!units || n < 1)
        return 2;
    memset(counts, 0, sizeof(counts));
    for (int i = 0; i < n; i++) {
        RGE_Static_Object* u = units[i];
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
#include "ui/C_vt6213C0.hpp"   // folded: S4655B0Map
#include "engine-late/C_vt62D238.hpp"   // folded: S4655B0World, T440760World
#include "sim/C_vt62C1E0.hpp"   // folded: S4655B0Game, SGApp_4E3960, T509F70Game, T5CD1C0App, TSedGame
class TRIBE_Game;
extern TRIBE_Game* g_game_6645c4;
MATCH_FUNC(0x4655B0)
void __cdecl sub_4655B0(float* p)
{
    RGE_Map* m = g_game_6645c4->world_41C->map_34;
    if (!m)
        return;
    if (p[0] < 0.0f)
        p[0] = 0.0f;
    if (p[2] < 0.0f)
        p[2] = 0.0f;
    if ((float)m->width <= p[0])
        p[0] = (float)m->width - 0.1f;
    if ((float)m->height <= p[2])
        p[2] = (float)m->width - 0.1f;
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

#include "crt/win32_imports.hpp"
struct TPalFix446D50 {
    int index;
    unsigned char r, g, b, pad;
};
extern TPalFix446D50 g_6521d8_446D50[];   // = g_6521d8 (typed TPalFix44 further down)

void __cdecl sub_446D50(void* hpal);   // moved to Source/gfx/tu_445850.cpp

// 0x445850..0x446090: 8-bit DIB blit helpers (bitmap header: +4 width,
// +8 height, negative = top-down; 0x446050 gives stride/height/direction).
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
int __cdecl Clip_445E70(int bmp, TRect* clip, int* x, int* y, int* w, int* h,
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

#endif

int __cdecl Clip_445E70(int bmp, TRect* clip, int* x, int* y, int* w, int* h, int* sx, int* sy, int* sw, int* sh, int flipx, int flipy);   // moved to Source/gfx/tu_445850.cpp

int __cdecl sub_446050(int a1, unsigned int* a2, int* a3, int* a4);   // moved to Source/gfx/tu_445850.cpp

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

#include "gfx/S45SetBulk.hpp"

// Scalar deleting destructor wrappers.

extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

// 0x440A20 — growable pointer array: reallocate the +0x00 table to hold n
// entries (or 32 more than now when n only just outgrows it), keeping the
// old entries. Returns 0 when the allocation fails.
// WIP: only diff is a register swap (original: count in ebx, new table in edi;
// ours the reverse). Tried ternary/||/&&/nested-if forms, reassigning n, local
// declaration orders, while loop, operator new, delete[], swapped loop tests.
#include "gfx/S440A20.hpp"

extern void __cdecl Hook_4378C0(void* a1, int a2, void* a3);
void __cdecl Hook_4378C0_2Arg(void* a1, int a2)
{
    Hook_4378C0(a1, a2, 0);
}

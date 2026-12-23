// tu_465490.cpp: TU086 of the original link order (0x465490-0x469570), low confidence; name: placeholder.
// Classes: nv:0x465940 nv:0x468560
// Assembled by Scripts/tu_move.py from Source/gfx/C_cluster_465940.cpp, Source/gfx/C_cluster_465B10.cpp, Source/gfx/free_gfx.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/free_gfx.cpp
// free_gfx — gfx-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "app/C_vt61DA40.hpp"
#include "ui/C_TribePopUpHelp.hpp"
#include "Function.hpp"
#include "matched_mem.h"

extern int g_up_vec_66d4b0;
extern int g_up_vec_y_66d4b4;
extern int g_up_vec_z_66d4b8;

// 0x4654A0 — clear the 0x28 vectors at 0x66d7e8 (the formation scratch directions).
#include "app/C_vt61CE24.hpp"   // Vector3
#include "globals.hpp"          // g_formation_dirs_66d7e8

void sub_4654A0();   // defined below
void sub_4654A0();
void Init_4654D0();   // defined below
void Init_4654D0();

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

// 0x465630 — split `n` into a near-square grid: *cols from floor(sqrt(n)),
// *rows = ceil(n / cols), then shrink cols while cols > rows / 2.
extern "C" double __cdecl floor(double);
extern "C" double __cdecl sqrt(double);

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
#include "gfx/tribetechhelpscreen_shared.hpp"   // TPalFix446D50, TPalFix44
extern TPalFix446D50 g_6521d8_446D50[];   // = g_palette_fixes_6521d8 (typed TPalFix44 further down)

void __cdecl sub_446D50(void* hpal);   // moved to Source/gfx/tu_445850.cpp

// 0x445850..0x446090: 8-bit DIB blit helpers (bitmap header: +4 width,
// +8 height, negative = top-down; 0x446050 gives stride/height/direction).
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
int __cdecl Clip_445E70(int bmp, TRect* clip, int* x, int* y, int* w, int* h,
                        int* sx, int* sy, int* sw, int* sh, int flipx, int flipy);
int __cdecl sub_446050(int a1, unsigned int* a2, int* a3, int* a4);

#ifndef MATCHED_NATIVE
extern int g_blit_src_x_66a9a4[];            // per-column source x of a scaled blit

#endif

int __cdecl Clip_445E70(int bmp, TRect* clip, int* x, int* y, int* w, int* h, int* sx, int* sy, int* sw, int* sh, int flipx, int flipy);   // moved to Source/gfx/tu_445850.cpp

#include "gfx/PaletteEntry.hpp"   // folded: T45F5C0Entry, TPalEntry446840, DAPalEntry, PalEntry422FF0, T4B9BB0Rgb, TPalEntry44, TPalEntry49
extern TPalFix44 g_palette_fixes_6521d8[];
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int __cdecl sub_5FDCD4(char* path, int flags);
extern int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4);
extern void __cdecl sub_446D50(void* pal);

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

// ---- from Source/gfx/C_cluster_465940.cpp
// C_cluster_465940 — bodies moved out of free_gfx.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "matched_mem.h"

#include "C_cluster_465B10.hpp"       // TFormTable

// 0x4659D0 — write the header dwords, the table and the two trailing dwords.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);

// 0x465A20 — read count/+4, rebuild the table (0x465940, default 0x100
// slots), read it back and the version-gated trailing dwords.
extern void __cdecl sub_4BE980(int fd, void* buf, int size);
extern float g_save_version_6611fc;                     // data file version

// ---- from Source/gfx/C_cluster_465B10.cpp
// C_cluster_465B10 — unit formation layout; see the header.
#include "C_cluster_465B10.hpp"
#include "crt/crt_callees.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
int __cdecl sub_465770(void* unit, void* target);   // defined below
extern int __cdecl sub_465770(void* unit, void* target);   // free_gfx.cpp
// Inline world accessor (the original evaluates the game pointer before the
// GetObject argument).
static inline RGE_Game_World* World() { return g_game_6645c4->world_41C; }

// 0x465BE0 — line / column formation (types 1, 2, 7, 8): split each rank
// into rows (0x465630 / 0x4656D0 grids, wider ranks re-split against the
// widest), grow the slot and row-table arrays, then lay every rank out row by
// row along -z (staggered by a quarter step for mode a5 == 1, z-spread for
// a6 == 1), cycling the rank's unit classes through the 0x66D3E4 counters;
void __cdecl sub_465630(int n, int* cols, int* rows);   // defined below
// finally re-lay the group (0x4678E0) and assign units (0x467110 / 0x467310).
// WIP: full size (2128/2128 B, ~110 normalized diff lines), structure and frame
// match; the rest is scheduling/register choice in the row and slot loops: the
// original keeps row in edi and the rank node in esi there (ours reload them),
// stores pos_10 as two direct stores + lea (ours lea first) and pushes the
// operator* / operator+ temporaries in a different order (half temp [esp+0x38]
// vs ours [0x40]).
extern void __cdecl sub_465630(int n, int* cols, int* rows);
void __cdecl sub_4656D0(int n, int* rows, int* cols);   // defined below
extern void __cdecl sub_4656D0(int n, int* rows, int* cols);
extern int g_line_class_counts_66d3e4[50];
extern const float g_flt_5_6209f0;   // 5.0
extern const float g_flt_3_6209f4;   // 3.0
#define RankW(p) ((p)->speed_20)
static inline void VZero3(Vector3& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void VSub(Vector3& a, const Vector3& b) { a.x -= b.x; a.y -= b.y; a.z -= b.z; }
#undef RankW

// 0x466430 — box formation (type 4): ranks 3..0 are placed as nested rings
// (0x468CF0 into the 0x66D7E8 point table), each ring one spacing wider;
// the grid is the box width, then the group is re-laid (0x4678E0).
// WIP: logic complete; regs differ (orig g=ebx, rank node=ebp, ours swapped),
// orig reloads g->spacing_118 for every use and pushes the 0x468CF0 spacing
// arg via fld/fstp (ours CSEs it into an int temp, +4 frame bytes), and the
// two 0x468CF0 calls are not tail-merged (800 vs 760 bytes). The goto form
// gave g in memory / rank in ebp (worse). Real size 760 (size_overrides).
#include "globals.hpp"
static inline void VZero(Vector3& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// WIP: 15 instructions differ (was 118; permute: ++k/--r pre/post toggle, parenthesised g->spacing_118 expressions). Left: register/scheduling differences.
// W12: `lo.x -= (g->spacing_118)` (parens, like lo.z) gives fld spacing; fsubr lo.x (17 -> 15). Left:
// the [ecx+edx+0x40] SIB order in the slot clear, the count_04 + count_C sum (original recomputes
// it for Grow: lea edx,[ecx+eax] / add ecx,eax; ours CSEs it; operand orders and a `need` local don't
// move it) and the Place_468CF0 push/register order. permute 15 rounds flat.
// blk-near 2026-12-18: 3 tries + guided_search, best blk 13 (was 15), kept improvement, no drop.
// Kept: split cols_14 = rows_18 = (int)(hi.x - lo.x) into cols_14 = ...; rows_18 = cols_14 (15 -> 13).
// 2026-12-20 MATCH: `sp = 0` first reference + (*sp)[k] slot clear (SIB order, 13 -> 12) and the grow
// call through an inline GrowBy(extra) (the original recomputes count_04 + extra inside it: no CSE
// with the guard's sum across the inline boundary, 12 -> 0).
static inline int GrowBy(C_cluster_465B10* f, int extra) { return f->Grow_469340(f->count_04 + extra); }

// 0x467110 — give each grid slot a unit (0x46C1B0), filling every row from
// its centre outwards; uneven grids go through 0x467310.
extern int g_assign_slot_ids_66d31c[50];

// 0x467310 — assign units to slots by nearest pick (0x46C1B0). Two trial
// passes measure the summed ground distance with and without the first pick
// fixed; the cheaper one decides how the final assignment pass seeds the
// taken list (0x66D254).
// WIP: only diff left is the two ground-distance squares: the original does
// d.z^2 as `fld [d.z]; fld st(0); fmulp` (ours `fld; fmul [d.z]`). Tried z/x
// operand orders, float/double Sq helpers, a dz local, inline Len2(x,z)/(v),
// permute.py: no change.
// W10: `d.x * d.x + (Z(d) * Z(d))` (wave-7 square lever) fixes both squares;
// left: in the first loop faddp issues 2 slots early (sched window 8: e22 from
// the fmul [x] latency; orig after `mov eax,first`). Extra parens, operand
// order, sum before the g_assign_ids_66d254 store, a q local (x*x then sinks): no.
extern int g_assign_ids_66d254[50];
#pragma intrinsic(sqrt)
#pragma intrinsic(memset)
static inline float Z467310(const Vector3& v) { return v.z; }

// 0x4677C0 — refill dead or empty slots: each active slot whose unit is
// gone (or below 1 hp) picks a new one (0x46C330), stealing it from any
// other slot that held it; picks are collected in 0x66CF30.
extern int g_refill_taken_ids_66cf30[];
extern int g_refill_taken_count_66d250;
static inline float UnitHp(RGE_Action_Object* u) { return u->hp_30; }

// 0x4678E0 — re-lay the formation around the group: when the group turned
// more than ~90 degrees since the last layout (and has at most one rank) the
// units are re-assigned afterwards (*reassigned = 1). The rotation is built
// from the group heading; then by field_2c: 0 = each row table placed along
// the group path (0x4695C0) at its row distance (else behind the centre),
// 1 = all slots around the centre, 2 = around the order target (+0x354),
// 3 = around the centre (0x467D60 skips the rotation for 2 and 3).
// The field_44 clear loop goes through `sp`, a named field pointer (symbol id
// 0x10): it puts the offset IV first, the original [ecx+edx+0x44] SIB order
// (docs/matching.md, "SIB base/index order"). Dir/side as one struct (TFormAxes) gives
// the original slot order (separate locals swap, whatever their order); the
// parenthesised ternary operands keep `dist` on the x87 stack (fld/fimul,
// one fstp) and the lea of the then-arm's address ahead of the fcomp.
#include "ui/C_cluster_489C60.hpp"
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
// Heading and side vectors sampled from the path (0x4695C0 fills both).
struct TFormAxes {
    Vector3 dir;
    Vector3 side;
};

void __cdecl sub_4655B0(float* p);   // defined below
// 0x467D60 — place slot `idx` once: its offset (rotated by `rot` unless
// mode is 2 or 3) is added to `center` for both positions, which are then
// clamped into the map (0x4655B0).
extern void __cdecl sub_4655B0(Vector3* p);

#ifndef MATCHED_NATIVE
// 0x468560 — debug draw (g_formation_debug_66db5c) of the layout into list 3: mode 3 goes to
// 0x4688C0; else per live slot the member's current path (colour 0x65E3C9)
// and a line to its record point (0x65E3C7), or to the slot point (0x65E3C5)
// for a member without a record, plus (mode != 2) a cross at the slot point
// coloured 0xFF - i; mode 1 also draws the group's +0xA8 order paths.
#include "ui/C_cluster_49B030.hpp"
#include "ui/C_cluster_494560.hpp"
extern int g_formation_debug_66db5c;
extern unsigned char g_65e3c9;
extern unsigned char g_status_color_772224;
extern float g_flt_0_15_6209f8;   // 0.15f
struct TFormPathList {
    char pad_00[0x0c];
    int count_0c;                 // +0x0C
    TPt12 GetAt_4A6EE0(int i);
};
struct TFormPath {
    char pad_00[4];
    TFormPath* next_04;           // +0x04
    char pad_08[0x0c - 0x08];
    int field_0c;                 // +0x0C
    TFormPathList* list_10;       // +0x10
};
class TFormGroup468560 : public TFormGroup {
public:
    int RecId_46C530(int id);
    Vector3 RecPos_46C6C0(int id);
};

#endif

#pragma function(memset)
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
    Vector3* p = &g_formation_dirs_66d7e8[0];
    do {
        p->x = 0.0f;
        p->y = 0.0f;
        p->z = 0.0f;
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
    *(volatile float*)&g_up_vec_66d4b0 = 0.0f;
    *(volatile float*)&g_up_vec_y_66d4b4 = 1.0f;
    *(volatile float*)&g_up_vec_z_66d4b8 = 0.0f;
}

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

// 0x465900 — TFormTable ctor body: zero count, +4, table and +0x0C.
MATCH_FUNC(0x465900)
TFormTable* TFormTable::Init_465900()
{
    TFormTable* p = this;
    int z = 0;
    p->count = z;
    p->field_04 = z;
    *(int*)&p->table = z;
    *(int*)&p->min_0c = z;
    return p;
}

// 0x465910 — TFormTable dtor body: tail call to Reset (0x465AE0).
MATCH_FUNC(0x465910)
void TFormTable::Dtor_465910()
{
    Reset_465AE0();
}

// 0x465920 — bounded pointer-table lookup, -1 for invalid/missing.
MATCH_FUNC(0x465920)
int TFormTable::Get_465920(int a2)
{
    int v2;
    if (a2 >= 0 && a2 < this->count && (v2 = (int)this->table) != 0)
        return *(int*)(v2 + 4 * a2);
    else
        return -1;
}

// 0x465940 — (re)build the table: n slots of -1, +4 = a2.
MATCH_FUNC(0x465940)
int TFormTable::Init_465940(int n, int a2)
{
    if (n <= 0 || a2 < 0)
        return 0;
    Reset_465AE0();
    table = (int*)new_5F8F60(n * 4);
    if (!table)
        return 0;
    for (int i = 0; i < n; i++)
        table[i] = -1;
    count = n;
    field_04 = a2;
    return 1;
}

// 0x4659A0 — bounded pointer-table store.
MATCH_FUNC(0x4659A0)
int TFormTable::Set_4659A0(int a2, int a3)
{
    if (a2 >= 0 && this->count > a2) {
        int v3 = (int)this->table;
        if (v3) {
            *(int*)(v3 + 4 * a2) = a3;
            return 1;
        }
    }
    return 0;
}

MATCH_FUNC(0x4659D0)
void TFormTable::Save_4659D0(int fd)
{
    sub_4BEBD0(fd, this, 4);
    sub_4BEBD0(fd, &this->field_04, 4);
    sub_4BEBD0(fd, this->table, this->count << 2);
    sub_4BEBD0(fd, &this->min_0c, 4);
    sub_4BEBD0(fd, &this->dist_10, 4);
}

MATCH_FUNC(0x465A20)
void TFormTable::Load_465A20(int fd)
{
    int n;
    int a;
    sub_4BE980(fd, &n, 4);
    sub_4BE980(fd, &a, 4);
    int k = n;
    if (k <= 0)
        k = 0x100;
    if (!Init_465940(k, a))
        return;
    sub_4BE980(fd, this->table, n * 4);
    if (g_save_version_6611fc >= 10.01f)
        sub_4BE980(fd, &this->min_0c, 4);
    else
        this->min_0c = 0;
    if (g_save_version_6611fc >= 10.75f)
        sub_4BE980(fd, &this->dist_10, 4);
    else
        this->dist_10 = 0;
}

// 0x465AE0 — free the table and clear count, +4 and +0x0C.
MATCH_FUNC(0x465AE0)
void TFormTable::Reset_465AE0()
{
    if (table) {
        free_5F90B0(table);
        table = 0;
    }
    count = 0;
    field_04 = 0;
    min_0c = 0;
}

// 0x465B10 — init: zero every field, vec_30 = (1, 0, 0).
MATCH_FUNC(0x465B10)
C_cluster_465B10* C_cluster_465B10::Init_465B10()
{
    int zero = 0;
    *(int*)((char*)this) = zero;
    this->count_04 = zero;
    this->cap_08 = zero;
    *(int*)&this->slots_0c = zero;
    this->total_10 = zero;
    this->cols_14 = zero;
    this->rows_18 = zero;
    this->field_1c = zero;
    this->field_20 = zero;
    this->field_24 = zero;
    *(int*)&this->tables_28 = zero;
    this->field_2c = zero;
    *(int*)((char*)this + 0x30) = 0x3f800000;
    *(int*)((char*)this + 0x34) = zero;
    *(int*)((char*)this + 0x38) = zero;
    return this;
}

// 0x465B50 — free the slot array and the table array, zero the counters.
MATCH_FUNC(0x465B50)
void C_cluster_465B10::Clear_465B50()
{
    if (slots_0c) {
        free_5F90B0(slots_0c);
        slots_0c = 0;
    }
    count_04 = 0;
    cap_08 = 0;
    cols_14 = 0;
    rows_18 = 0;
    if (tables_28) {
        delete[] tables_28;
        tables_28 = 0;
    }
    field_20 = 0;
    field_24 = 0;
}

// 0x465BB0 — slot index of unit id, -1 when not in the layout.
MATCH_FUNC(0x465BB0)
int C_cluster_465B10::Find_465BB0(int id)
{
    for (int i = 0; i < count_04; i++)
        if (slots_0c[i].id_00 == id)
            return i;
    return -1;
}

#define RankW(p) ((p)->speed_20)
#pragma intrinsic(memset)
// Matched with Scripts/permute (split reassigned r into r_s2/r_s1 loops, ternary->if, removed comparison parens).
MATCH_FUNC(0x465BE0)
int C_cluster_465B10::Line_465BE0(TFormGroup* g, int mode, int a3, int* a4, int a5, int a6)
{
    int r = 0;
    if (!g || g->count_d0 <= 0)
        return 0;
    if (mode <= 0 && a3 <= 0)
        return 0;
    int cols[4];
    int rows[4];
    int i;
    for (i = 0; i < 4; i++) {
        rows[i] = 0;
        cols[i] = 0;
    }
    float best = 0;
    int bestRank = -1;
    int nranks = 0;
    S46A260* ranks = &g->ranks_174;
    int r_s2 = r;
    for (r_s2 = 0; r_s2 < 4; r_s2++) {
        C_cluster_469D80* rk = ranks->Find_46A500(r_s2);
        if (rk && rk->count_C > 0) {
            nranks++;
            if (mode != -1)
                sub_465630(rk->count_C, &cols[r_s2], &rows[r_s2]);
            else
                sub_4656D0(rk->count_C, &cols[r_s2], &rows[r_s2]);
            if (bestRank == -1 || RankW(rk) * cols[r_s2] > best) {
                bestRank = r_s2;
                best = RankW(rk) * cols[r_s2];
            }
        }
    }
    r = r_s2;
    if (bestRank != -1 && nranks > 1) {
        int r_s1 = r;
        for (r_s1 = 0; r_s1 < 4; r_s1++) {
            if (r_s1 == bestRank)
                continue;
            C_cluster_469D80* rk = g->ranks_174.Find_46A500(r_s1);
            if (!rk)
                continue;
            int n = rk->count_C;
            if (n <= 0)
                continue;
            float w = RankW(rk) * n;
            if (w <= best) {
                cols[r_s1] = n;
                rows[r_s1] = 1;
                continue;
            }
            rows[r_s1] = (int)ceil(w / best);
            if (rows[r_s1] <= 0)
                rows[r_s1] = 1;
            cols[r_s1] = rk->count_C / rows[r_s1];
            if (rk->count_C % rows[r_s1] > 0)
                cols[r_s1]++;
            while (cols[r_s1] * rows[r_s1] - rk->count_C > cols[r_s1] && rows[r_s1] > 1)
                rows[r_s1]--;
        }
        r = r_s1;
    }
    int maxCols = 0;
    int total = 0;
    for (i = 0; i < 4; i++) {
        if (cols[i] > maxCols)
            maxCols = cols[i];
        total += rows[i];
    }
    int cells = total * maxCols;
    if (cells > cap_08 && !Grow_469340(cells))
        return 0;
    if (total > field_20 && !Resize_4694B0(total))
        return 0;
    for (i = 0; i < cap_08; i++)
        slots_0c[i].field_40 = 0;
    count_04 = 0;
    if (mode != -1)
        type_00 = 1;
    else if (a6 == 1)
        type_00 = 8;
    else
        if ((a5 == 1)) type_00 = 7; else type_00 = 2;
    field_2c = 0;
    cols_14 = maxCols;
    rows_18 = total;
    field_24 = total;
    int row = 0;
    int slot = 0;
    float yoff = 0;
    float prev = 0;
    for (r = 0; r < 4; r++) {
        C_cluster_469D80* rk = g->ranks_174.Find_46A500(r);
        if (!rk || rk->type_count_24 <= 0)
            continue;
        int cls = rk->type_count_24 == 1 ? -1 : 0;
        memset(g_line_class_counts_66d3e4, 0, sizeof(g_line_class_counts_66d3e4));
        Vector3 origin;
        origin.x = 0;
        origin.y = 0;
        origin.z = 0;
        Vector3 dir;
        dir.x = 0;
        dir.y = 0;
        dir.z = -1.0f;
        Vector3 step;
        step = dir * RankW(rk);
        if (a5 == 1) {
            step.x += step.x;
            step.y += step.y;
            step.z += step.z;
        }
        if (yoff > 1e-7f && prev > 1e-7f && RankW(rk) > prev)
            yoff += RankW(rk) - prev;
        for (int k = 0; k < rows[r]; k++) {
            int n = cols[r];
            if (rows[r] > 1 && k == rows[r] - 1)
                n = rk->count_C - cols[r] * (rows[r] - 1);
            Vector3 pos;
            pos = step * (float)(n / 2) + origin;
            if (a5 == 1) {
                if (row % 2 == 0)
                    VSub(pos, step / 4.0f);
                else
                    pos += step / 4.0f;
            } else if (n % 2 == 0)
                VSub(pos, step / 2.0f);
            tables_28[row].Reset_465AE0();
            tables_28[row].Init_465940(n, row);
            tables_28[row].dist_10 = yoff;
            for (int j = 0; j < n; j++) {
                slots_0c[slot].id_00 = -1;
                slots_0c[slot].dir_04 = pos;
                if (a6 == 1) {
                    float d = g_flt_5_6209f0 * 0.5f - (g_flt_5_6209f0 - g_flt_3_6209f4) * row * 0.5f / total;
                    if (slots_0c[slot].dir_04.z < 0.0f)
                        slots_0c[slot].dir_04.z -= d;
                    else
                        slots_0c[slot].dir_04.z += d;
                }
                VZero3(slots_0c[slot].pos_10);
                VZero3(slots_0c[slot].pos_1c);
                slots_0c[slot].stamp_28 = g_game_6645c4->world_41C->world_time_10;
                slots_0c[slot].kind_2c = 0;
                slots_0c[slot].field_30 = row;
                slots_0c[slot].used_34 = 0;
                slots_0c[slot].field_40 = 1;
                slots_0c[slot].rank_38 = r;
                if (cls > -1)
                    slots_0c[slot].field_3c = rk->types_28[cls];
                else
                    slots_0c[slot].field_3c = -1;
                tables_28[row].Set_4659A0(j, slot);
                VSub(pos, step);
                slot++;
                if (cls > -1) {
                    g_line_class_counts_66d3e4[cls]++;
                    if (rk->type_count_24 != 2 || j < n - 1)
                        cls++;
                    if (cls >= rk->type_count_24)
                        cls = 0;
                    if (g_line_class_counts_66d3e4[cls] >= rk->type_counts_f0[cls]) {
                        int start = cls;
                        cls++;
                        if (cls >= rk->type_count_24)
                            cls = 0;
                        while (cls != start) {
                            if (g_line_class_counts_66d3e4[cls] < rk->type_counts_f0[cls])
                                break;
                            cls++;
                            if (cls >= rk->type_count_24)
                                cls = 0;
                        }
                        if (cls == start)
                            cls = -1;
                    }
                }
            }
            count_04 += n;
            row++;
            if (a5 == 0) {
                yoff += RankW(rk);
                prev = RankW(rk);
            } else {
                float h = RankW(rk) + RankW(rk);
                yoff += h;
                prev = h;
            }
        }
    }
    int grid = 0;
    if ((type_00 == 2 || type_00 == 8 || type_00 == 7) && *a4 == 1)
        grid = 1;
    int t = 0;
    Layout_4678E0(g, &t, grid);
    if (t == 0) {
        Reset_4670E0();
        if (total_10 > 0 && a4 && grid == 1) {
            Assign_467110(g, a4);
            return grid;
        }
        Assign_467310(g);
    }
    return 1;
}

#pragma function(memset)
MATCH_FUNC(0x466430)
int C_cluster_465B10::Box_466430(TFormGroup* g)
{
    TFormSlot** sp = 0;
    if (!g || g->count_d0 <= 0)
        return 0;
    Vector3 lo;
    Vector3 hi;
    lo.y = 0.0f;
    hi.y = 0.0f;
    lo.z = lo.x = g->spacing_118 * -0.5f;
    hi.z = hi.x = g->spacing_118 * 0.5f;
    sp = &slots_0c;
    for (int k = 0; k < cap_08; ++k)
        (*sp)[k].field_40 = 0;
    count_04 = 0;
    for (int r = 3; r >= 0; --r) {
        C_cluster_469D80* rk = g->ranks_174.Find_46A500(r);
        if (!rk || rk->count_C <= 0)
            continue;
        if (count_04 + rk->count_C > cap_08 && !GrowBy(this, rk->count_C))
            continue;
        if (count_04 == 0) {
            if (rk->count_C == 1) {
                g_formation_dirs_66d7e8[0].x = 0.0f;
                g_formation_dirs_66d7e8[0].y = 0.0f;
                g_formation_dirs_66d7e8[0].z = 0.0f;
                lo.z = 0.0f;
                lo.x = 0.0f;
                hi.z = 0.0f;
                hi.x = 0.0f;
            } else {
                lo.z = lo.x = g->spacing_118 * -0.5f;
                hi.z = hi.x = g->spacing_118 * 0.5f;
                Place_468CF0(g, rk->count_C, g_formation_dirs_66d7e8, 0x28, &lo, &hi, (g->spacing_118));
            }
        } else {
            lo.x -= (g->spacing_118);
            lo.z -= (g->spacing_118);
            hi.x += (g->spacing_118);
            hi.z += (g->spacing_118);
            Place_468CF0(g, rk->count_C, g_formation_dirs_66d7e8, 0x28, &lo, &hi, (g->spacing_118));
        }
        for (int j = 0; j < rk->count_C; j++) {
            int idx = count_04 + j;
            slots_0c[idx].id_00 = -1;
            slots_0c[idx].dir_04 = g_formation_dirs_66d7e8[j];
            VZero(slots_0c[idx].pos_10);
            VZero(slots_0c[idx].pos_1c);
            slots_0c[idx].stamp_28 = g_game_6645c4->world_41C->world_time_10;
            slots_0c[idx].kind_2c = 0;
            slots_0c[idx].field_30 = 0;
            slots_0c[idx].used_34 = 0;
            slots_0c[idx].field_40 = 1;
            slots_0c[idx].rank_38 = r;
            slots_0c[idx].field_3c = -1;
        }
        count_04 += rk->count_C;
    }
    cols_14 = (int)(hi.x - lo.x);
    rows_18 = cols_14;
    field_24 = 0;
    type_00 = 4;
    field_2c = 1;
    M_467760(0.0f);
    M_4691A0(g);
    int t = 0;
    Layout_4678E0(g, &t, 0);
    if (t == 0) {
        Reset_4670E0();
        Assign_467310(g);
    }
    return 1;
}

// 0x466730 — restore a saved layout (type 6): each record gives the slot's
// unit, offset and position, then 0x4678E0 re-lays the group.
MATCH_FUNC(0x466730)
int C_cluster_465B10::Load_466730(TFormGroup* g, TFormSaved* L, int a3)
{
    if (!g || g->count_d0 <= 0 || !L)
        return 0;
    if (L->count_00 > cap_08 && !Grow_469340(L->count_00))
        return 0;
    for (int k = 0; k < cap_08; k++)
        slots_0c[k].field_40 = 0;
    count_04 = 0;
    cols_14 = -1;
    rows_18 = -1;
    type_00 = 6;
    field_24 = 0;
    field_2c = 2;
    TFormRec* recs = L->recs_08;
    for (int i = 0; i < L->count_00; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(recs[i].id_00);
        if (u) {
            slots_0c[i].id_00 = recs[i].id_00;
            slots_0c[i].dir_04 = recs[i].dir_18;
            slots_0c[i].pos_10 = recs[i].pos_0c;
            slots_0c[i].pos_1c = recs[i].pos_0c;
            slots_0c[i].field_44 = 1;
            slots_0c[i].stamp_28 = g_game_6645c4->world_41C->world_time_10;
            slots_0c[i].kind_2c = 0;
            slots_0c[i].field_30 = recs[i].field_24;
            slots_0c[i].used_34 = 1;
            slots_0c[i].field_40 = 1;
            slots_0c[i].rank_38 = sub_465770(u, 0);
            slots_0c[i].field_3c = -1;
        }
    }
    count_04 = L->count_00;
    int t = 0;
    Layout_4678E0(g, &t, 0);
    return 1;
}

// 0x4668F0 — lay the group's units out as they stand: each slot takes the
// unit's offset from the group centre and its two positions, then the
// offsets are clamped to 5.0 (0x4676F0).
MATCH_FUNC(0x4668F0)
int C_cluster_465B10::Build_4668F0(TFormGroup* g)
{
    if (!g || g->count_d0 <= 0)
        return 0;
    if (g->count_d0 > cap_08 && !Grow_469340(g->count_d0))
        return 0;
    for (int k = 0; k < cap_08; k++)
        slots_0c[k].field_40 = 0;
    count_04 = 0;
    cols_14 = -1;
    rows_18 = -1;
    type_00 = 0;
    field_24 = 0;
    field_2c = 3;
    int* ids = g->ids_d8;
    for (int i = 0; i < g->count_d0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids[i]);
        if (u) {
            slots_0c[i].id_00 = ids[i];
            slots_0c[i].dir_04 = u->Position_407CB0() - g->Center_04();
            slots_0c[i].pos_10 = u->Position_407CB0();
            slots_0c[i].pos_1c = u->Position_407CB0();
            slots_0c[i].field_44 = 1;
            slots_0c[i].stamp_28 = g_game_6645c4->world_41C->world_time_10;
            slots_0c[i].kind_2c = 0;
            slots_0c[i].field_30 = 0;
            slots_0c[i].used_34 = 1;
            slots_0c[i].field_40 = 1;
            slots_0c[i].rank_38 = sub_465770(u, 0);
            slots_0c[i].field_3c = -1;
        }
    }
    count_04 = g->count_d0;
    Normalize_4676F0(5.0f);
    if (g->field_f4 == 1)
        g->flags_fc &= ~g_group_flag_bit8_620978;
    return 1;
}

// 0x466B00 — loose layout (type 5): the 0x4668F0 per-unit slots, then
// 0x467760(0.5) before the 5.0 clamp (0x4676F0).
MATCH_FUNC(0x466B00)
int C_cluster_465B10::Loose_466B00(TFormGroup* g)
{
    if (!g || g->count_d0 <= 0)
        return 0;
    if (g->count_d0 > cap_08 && !Grow_469340(g->count_d0))
        return 0;
    for (int k = 0; k < cap_08; k++)
        slots_0c[k].field_40 = 0;
    count_04 = 0;
    cols_14 = -1;
    rows_18 = -1;
    type_00 = 5;
    field_24 = 0;
    field_2c = 1;
    int* ids = g->ids_d8;
    for (int i = 0; i < g->count_d0; i++) {
        RGE_Action_Object* u = World()->GetObject_5EA420(ids[i]);
        if (u) {
            slots_0c[i].id_00 = ids[i];
            slots_0c[i].dir_04 = u->Position_407CB0() - g->Center_04();
            slots_0c[i].pos_10 = u->Position_407CB0();
            slots_0c[i].pos_1c = u->Position_407CB0();
            slots_0c[i].field_44 = 1;
            slots_0c[i].stamp_28 = g_game_6645c4->world_41C->world_time_10;
            slots_0c[i].kind_2c = 0;
            slots_0c[i].field_30 = 0;
            slots_0c[i].used_34 = 1;
            slots_0c[i].field_40 = 1;
            slots_0c[i].rank_38 = sub_465770(u, 0);
            slots_0c[i].field_3c = -1;
        }
    }
    count_04 = g->count_d0;
    M_467760(0.5f);
    Normalize_4676F0(5.0f);
    return 1;
}

// 0x466D00 — triangular formation (type 3): row k lists k+1 slots (the last
// row takes the remainder), centred on the row axis along -z one spacing
// apart; slots take their rank from the group's ranks 0..3 (0x46A500) in
// order as each rank's unit count is used up. Then the group is re-laid
// (0x4678E0) and units assigned (0x467310). `prev` is unused.
// Matching notes: `(g->spacing_118)` in parentheses gives the original's
// fld/fstp argument push (plain member: mov/push); the field_3c store
// written in both rank arms keeps the arms' slots_0c loads apart (one
// shared store after the if/else hoists them into one load).
MATCH_FUNC(0x466D00)
int C_cluster_465B10::Build_466D00(TFormGroup* g, C_cluster_465B10* prev)
{
    if (!g || g->count_d0 <= 0)
        return 0;
    int rows = 0;
    int left = g->count_d0;
    for (int k = 1; left > 0; k++) {
        left -= k;
        rows++;
    }
    if (rows * rows > cap_08 && !Grow_469340(rows * rows))
        return 0;
    if (rows > field_20 && !Resize_4694B0(rows))
        return 0;
    int i;
    for (i = 0; i < cap_08; i++)
        slots_0c[i].field_40 = 0;
    C_cluster_469D80* rk = 0;
    count_04 = 0;
    type_00 = 3;
    field_2c = 0;
    cols_14 = rows;
    rows_18 = rows;
    field_24 = rows;
    int slot = 0;
    int cnt = 0;
    for (int row = 0; row < field_24; row++) {
        int n = row + 1;
        if (field_24 > 1 && row == field_24 - 1)
            n = g->count_d0 - slot;
        tables_28[row].Reset_465AE0();
        tables_28[row].Init_465940(n, row);
        Vector3 origin;
        origin.x = 0;
        origin.y = 0;
        origin.z = 0;
        Vector3 dir;
        dir.x = 0;
        dir.y = 0;
        dir.z = -1.0f;
        Vector3 step;
        step = dir * (g->spacing_118);
        Vector3 pos;
        pos = step * (float)(n / 2) + origin;
        if (n % 2 == 0)
            VSub(pos, step / 2.0f);
        for (int j = 0; j < n; j++) {
            if (!rk || cnt >= rk->count_C) {
                cnt = 0;
                int r = 0;
                if (rk) {
                    r = rk->field_8 + 1;
                    rk = 0;
                }
                while (1) {
                    if (r >= 4)
                        break;
                    rk = g->ranks_174.Find_46A500(r);
                    if (rk && rk->count_C > 0)
                        break;
                    r++;
                    rk = 0;
                }
            }
            slots_0c[slot].id_00 = -1;
            slots_0c[slot].dir_04 = pos;
            VZero3(slots_0c[slot].pos_10);
            VZero3(slots_0c[slot].pos_1c);
            slots_0c[slot].stamp_28 = g_game_6645c4->world_41C->world_time_10;
            slots_0c[slot].kind_2c = 0;
            slots_0c[slot].field_30 = row;
            slots_0c[slot].used_34 = 0;
            slots_0c[slot].field_40 = 1;
            if (rk) {
                slots_0c[slot].rank_38 = rk->field_8;
                slots_0c[slot].field_3c = -1;
            } else {
                slots_0c[slot].rank_38 = -1;
                slots_0c[slot].field_3c = -1;
            }
            tables_28[row].Set_4659A0(j, slot);
            VSub(pos, step);
            cnt++;
            slot++;
        }
    }
    count_04 = g->count_d0;
    int t = 0;
    Layout_4678E0(g, &t, 0);
    if (t == 0) {
        Reset_4670E0();
        Assign_467310(g);
    }
    return 1;
}

// 0x4670E0 — mark every slot free (id -1, unused).
MATCH_FUNC(0x4670E0)
void C_cluster_465B10::Reset_4670E0()
{
    for (int i = 0; i < cap_08; i++) {
        slots_0c[i].id_00 = -1;
        slots_0c[i].used_34 = 0;
    }
}

#pragma intrinsic(memset)
MATCH_FUNC(0x467110)
void C_cluster_465B10::Assign_467110(TFormGroup* g, int* mode)
{
    if (!g || !mode)
        return;
    if (type_00 == 1 || type_00 == 4)
        return;
    if (*mode != 1)
        return;
    memset(g_assign_slot_ids_66d31c, 0, sizeof(g_assign_slot_ids_66d31c));
    int n = 0;
    if (total_10 % cols_14) {
        Assign_467310(g);
        return;
    }
    for (int r = 0; r < rows_18; r++) {
        int c = cols_14;
        int dir;
        int idx;
        if (c % 2 == 0) {
            idx = c * r + c / 2 - 1;
            dir = 1;
        } else {
            idx = c * r + c / 2;
            dir = -1;
        }
        slots_0c[idx].id_00 = g->Pick_46C1B0(&slots_0c[idx].pos_1c, slots_0c[idx].rank_38,
                                             slots_0c[idx].field_3c, g_assign_slot_ids_66d31c, n);
        int cnt = 0;
        slots_0c[idx].used_34 = 1;
        g_assign_slot_ids_66d31c[n] = slots_0c[idx].id_00;
        n++;
        for (int k = 1; k < cols_14; k++) {
            int j = idx + dir;
            if (j > (r + 1) * cols_14 - 1)
                break;
            if (j < cols_14 * r)
                break;
            slots_0c[j].id_00 = g->Pick_46C1B0(&slots_0c[j].pos_1c, slots_0c[j].rank_38,
                                               slots_0c[j].field_3c, g_assign_slot_ids_66d31c, n);
            slots_0c[j].used_34 = 1;
            g_assign_slot_ids_66d31c[n] = slots_0c[j].id_00;
            n++;
            dir = -dir;
            if (++cnt >= 2) {
                if (dir > 0)
                    dir++;
                else
                    dir--;
                cnt = 0;
            }
        }
    }
}

MATCH_FUNC(0x467310)
void C_cluster_465B10::Assign_467310(TFormGroup* g)
{
    if (!g)
        return;
    memset(g_assign_ids_66d254, 0, sizeof(g_assign_ids_66d254));
    float sumA = 0.0f;
    float sumB = 0.0f;
    int first = -1;
    int cntA = 0;
    int cntB = 0;
    int n = 0;
    int i;
    for (i = 0; i < count_04; i++) {
        if (!slots_0c[i].field_44 || !slots_0c[i].field_40)
            continue;
        int id = g->Pick_46C1B0(&slots_0c[i].pos_1c, slots_0c[i].rank_38,
                                slots_0c[i].field_3c, g_assign_ids_66d254, n);
        RGE_Action_Object* u = World()->GetObject_5EA420(id);
        if (id == -1 || !u)
            continue;
        Vector3 d;
        d = slots_0c[i].pos_1c - u->Position_407CB0();
        g_assign_ids_66d254[n] = u->id_04;
        n++;
        sumA += (float)sqrt(d.x * d.x + Z467310(d) * Z467310(d));
        if (first == -1)
            first = u->id_04;
        cntA++;
    }
    int k = 1;
    char once = 1;
    for (i = 0; i < count_04; i++) {
        if (!slots_0c[i].field_44 || !slots_0c[i].field_40)
            continue;
        int id = g->Pick_46C1B0(&slots_0c[i].pos_1c, slots_0c[i].rank_38,
                                slots_0c[i].field_3c, g_assign_ids_66d254, k);
        RGE_Action_Object* u = World()->GetObject_5EA420(id);
        if (id == -1 || !u)
            continue;
        Vector3 d;
        d = slots_0c[i].pos_1c - u->Position_407CB0();
        sumB += (float)sqrt(d.x * d.x + (Z467310(d) * Z467310(d)));
        if (once == 1) {
            once = 0;
            g_assign_ids_66d254[0] = u->id_04;
        } else {
            g_assign_ids_66d254[k] = u->id_04;
            k++;
        }
        cntB++;
    }
    if (sumA < sumB || cntB < cntA) {
        k = 0;
        for (i = 0; i < count_04; i++) {
            if (!slots_0c[i].field_44 || !slots_0c[i].field_40)
                continue;
            slots_0c[i].id_00 = g->Pick_46C1B0(&slots_0c[i].pos_1c, slots_0c[i].rank_38,
                                               slots_0c[i].field_3c, g_assign_ids_66d254, k);
            if (slots_0c[i].id_00 == -1)
                continue;
            slots_0c[i].used_34 = 1;
            g_assign_ids_66d254[k] = slots_0c[i].id_00;
            k++;
        }
        return;
    }
    g_assign_ids_66d254[0] = first;
    once = 1;
    k = 1;
    for (i = 0; i < count_04; i++) {
        if (!slots_0c[i].field_44 || !slots_0c[i].field_40)
            continue;
        slots_0c[i].id_00 = g->Pick_46C1B0(&slots_0c[i].pos_1c, slots_0c[i].rank_38,
                                           slots_0c[i].field_3c, g_assign_ids_66d254, k);
        if (slots_0c[i].id_00 == -1)
            continue;
        slots_0c[i].used_34 = 1;
        if (once == 1) {
            once = 0;
            g_assign_ids_66d254[0] = slots_0c[i].id_00;
        } else {
            g_assign_ids_66d254[k] = slots_0c[i].id_00;
            k++;
        }
    }
}

#pragma function(memset)
// 0x4676F0 — clamp every used slot's +0x04 vector to length `len`.
MATCH_FUNC(0x4676F0)
void C_cluster_465B10::Normalize_4676F0(float len)
{
    for (int i = 0; i < count_04; i++) {
        TFormVec* v = &slots_0c[i].dir_04;
        float z = v->z;
        float y = v->y;
        float x = v->x;
        float m = (float)sqrt(x * x + y * y + z * z);
        if (m > len) {
            float f = len / m;
            v->x *= f;
            v->y *= f;
            v->z *= f;
        }
    }
}

// 0x467760 — shift every slot's offset x so the largest one sits at -pad.
MATCH_FUNC(0x467760)
void C_cluster_465B10::M_467760(float pad)
{
    float m = 0.0f;
    int i;
    for (i = 0; i < count_04; i++) {
        if (m < slots_0c[i].dir_04.x)
            m = slots_0c[i].dir_04.x;
    }
    for (i = 0; i < count_04; i++)
        slots_0c[i].dir_04.x -= m + pad;
}

MATCH_FUNC(0x4677C0)
void C_cluster_465B10::Refill_4677C0(TFormGroup* g)
{
    if (!g)
        return;
    g_refill_taken_count_66d250 = 0;
    for (int i = 0; i < count_04; i++) {
        if (slots_0c[i].field_40 == 0)
            continue;
        RGE_Action_Object* u = World()->GetObject_5EA420(slots_0c[i].id_00);
        if (slots_0c[i].id_00 != -1 && u && !(UnitHp(u) < 1.0f))
            continue;
        int id = g->Pick_46C330(&slots_0c[i].pos_1c, slots_0c[i].rank_38, g_refill_taken_ids_66cf30, g_refill_taken_count_66d250,
                                this, slots_0c[i].field_30);
        if (id == -1) {
            slots_0c[i].id_00 = id;
            slots_0c[i].used_34 = 0;
            continue;
        }
        int j = Find_465BB0(id);
        if (j != -1) {
            slots_0c[j].id_00 = -1;
            slots_0c[j].used_34 = 0;
        }
        slots_0c[i].id_00 = id;
        slots_0c[i].used_34 = 1;
        g_refill_taken_ids_66cf30[g_refill_taken_count_66d250++] = slots_0c[i].id_00;
    }
}

MATCH_FUNC(0x4678E0)
int C_cluster_465B10::Layout_4678E0(TFormGroup* g, int* reassigned, int a3)
{
    *reassigned = 0;
    if (!g)
        return 0;
    if (count_04 == 0)
        return 1;
    Vector3 ax;
    ax.y = 0.0f;
    ax.z = 0.0f;
    ax.x = 1.0f;
    if (field_1c)
        ax.x = -1.0f;
    float a = ((C_cluster_489C60*)g)->Turn_489D40(&ax, g->Dir_0c(),
                                                 g_game_6645c4->world_41C->DeltaSec_5EB2F0(), 0);
    int flag = 0;
    float b = ((C_cluster_489C60*)g)->Turn_489D40(&ax, &vec_30,
                                                 g_game_6645c4->world_41C->DeltaSec_5EB2F0(), 0);
    if (fabs(a - b) > 1.5707964f && g->ranks_174.field_0 <= 1)
        flag = 1;
    Matrix3 rot;
    rot.Rotation_4875B0(a, g->Up_10());
    vec_30 = *g->Dir_0c();
    int i;
    TFormSlot** sp = &slots_0c;
    for (i = 0; i < cap_08; i++)
        (*sp)[i].field_44 = 0;
    total_10 = 0;
    Vector3 center;
    TFormAxes axes;
    if (field_2c == 0) {
        for (int r = 0; r < field_24; r++) {
            if (total_10 >= cap_08)
                break;
            center.x = 0;
            center.y = 0;
            center.z = 0;
            axes.dir.x = 0;
            axes.dir.y = 0;
            axes.dir.z = 0;
            axes.side.x = 0;
            axes.side.y = 0;
            axes.side.z = 0;
            float dist = 0;
            if (r > 0)
                dist = (tables_28[r].dist_10) > 0.0f ? (tables_28[r].dist_10)
                                                     : (g->spacing_118) * r;
            if (!g->path_130.Sample_4695C0((int)g, dist, &center, &axes.dir, &axes.side)) {
                center = g->Center_04() - *g->Dir_0c() * dist;
                axes.dir = *g->Dir_0c();
                axes.side = *g->Side_14();
            }
            for (int j = 0; j < tables_28[r].count; j++)
                Place_467D60((int)g, &rot, &center, tables_28[r].Get_465920(j), (int)&axes.dir,
                             (int)&axes.side, 0);
            total_10 += tables_28[r].count;
        }
    } else if (field_2c == 1) {
        center = g->Center_04();
        for (i = 0; total_10 < cap_08; i++, total_10++)
            Place_467D60((int)g, &rot, &center, i, (int)g->Dir_0c(), (int)g->Side_14(), 1);
    } else if (field_2c == 2) {
        center = g->target_354;
        for (i = 0; total_10 < cap_08; i++, total_10++)
            Place_467D60((int)g, &rot, &center, i, (int)g->Dir_0c(), (int)g->Side_14(), 2);
    } else if (field_2c == 3) {
        center = g->Center_04();
        for (i = 0; total_10 < cap_08; i++, total_10++)
            Place_467D60((int)g, &rot, &center, i, (int)g->Dir_0c(), (int)g->Side_14(), 3);
    }
    if (flag == 1) {
        Reset_4670E0();
        if (a3 == 1)
            Assign_467110(g, (int*)g->prev_ec);
        else
            Assign_467310(g);
        *reassigned = 1;
    }
    return 1;
}

MATCH_FUNC(0x467D60)
int C_cluster_465B10::Place_467D60(int a1, Matrix3* rot, Vector3* center, int idx, int a5, int a6,
                                   int mode)
{
    if (idx < 0 || idx >= count_04)
        return 0;
    if (slots_0c[idx].field_44 == 1)
        return 1;
    Vector3 off;
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 0.0f;
    if (mode == 2 || mode == 3)
        off = slots_0c[idx].dir_04;
    else
        off = rot->Mul_487670(slots_0c[idx].dir_04);
    slots_0c[idx].pos_10 = *center + off;
    slots_0c[idx].pos_1c = *center + off;
    slots_0c[idx].field_44 = 1;
    slots_0c[idx].stamp_28 = g_game_6645c4->world_41C->world_time_10;
    sub_4655B0(&slots_0c[idx].pos_10);
    sub_4655B0(&slots_0c[idx].pos_1c);
    return 1;
}

// 0x467EB0 — for each slot table, store the smallest 0x128 value (unit
// range/speed) of the units it lists.
MATCH_FUNC(0x467EB0)
void C_cluster_465B10::MinRange_467EB0()
{
    for (int t = 0; t < field_24; t++) {
        tables_28[t].min_0c = 3.4028235e38f;
        for (int j = 0; j < tables_28[t].count; j++) {
            RGE_Action_Object* u = World()->GetObject_5EA420(slots_0c[tables_28[t].Get_465920(j)].id_00);
            if (u) {
                float m = tables_28[t].min_0c;
                if (u->GetMaxRange_128() < m)
                    tables_28[t].min_0c = u->GetMaxRange_128();
            }
        }
    }
}

MATCH_FUNC(0x467F70)
void C_cluster_465B10::Save_467F70(int fd)
{
    sub_4BEBD0(fd, this, 4);
    sub_4BEBD0(fd, &count_04, 4);
    int i;
    for (i = 0; i < count_04; i++) {
        sub_4BEBD0(fd, &slots_0c[i].id_00, 4);
        sub_4BEBD0(fd, &slots_0c[i].dir_04, 12);
        sub_4BEBD0(fd, &slots_0c[i].pos_1c, 12);
        sub_4BEBD0(fd, &slots_0c[i].stamp_28, 4);
        sub_4BEBD0(fd, &slots_0c[i].kind_2c, 4);
        sub_4BEBD0(fd, &slots_0c[i].field_30, 4);
        sub_4BEBD0(fd, &slots_0c[i].pos_10, 12);
        sub_4BEBD0(fd, &slots_0c[i].used_34, 4);
        sub_4BEBD0(fd, &slots_0c[i].rank_38, 4);
        sub_4BEBD0(fd, &slots_0c[i].field_40, 4);
        sub_4BEBD0(fd, &slots_0c[i].field_3c, 4);
    }
    sub_4BEBD0(fd, &total_10, 4);
    sub_4BEBD0(fd, &cols_14, 4);
    sub_4BEBD0(fd, &rows_18, 4);
    sub_4BEBD0(fd, &field_1c, 4);
    sub_4BEBD0(fd, &field_20, 4);
    for (i = 0; i < field_20; i++)
        tables_28[i].Save_4659D0(fd);
    sub_4BEBD0(fd, &field_2c, 4);
    sub_4BEBD0(fd, &field_24, 4);
    sub_4BEBD0(fd, &vec_30, 12);
}

MATCH_FUNC(0x468110)
void C_cluster_465B10::Load_468110(int fd)
{
    int skipA;
    int skipB;
    int skipC;
    int skipD;
    Vector3 skipV;
    sub_4BE980(fd, this, 4);
    sub_4BE980(fd, &count_04, 4);
    if (count_04 > 0) {
        if (!Grow_469340(count_04))
            return;
        for (int i = 0; i < count_04; i++) {
            sub_4BE980(fd, &slots_0c[i].id_00, 4);
            sub_4BE980(fd, &slots_0c[i].dir_04, 12);
            sub_4BE980(fd, &slots_0c[i].pos_1c, 12);
            sub_4BE980(fd, &slots_0c[i].stamp_28, 4);
            sub_4BE980(fd, &slots_0c[i].kind_2c, 4);
            sub_4BE980(fd, &slots_0c[i].field_30, 4);
            if (g_save_version_6611fc >= 9.74f && g_save_version_6611fc <= 10.1f) {
                sub_4BE980(fd, &skipA, 4);
                sub_4BE980(fd, &skipA, 4);
            }
            if (g_save_version_6611fc >= 9.75f) {
                if (g_save_version_6611fc < 10.11f) {
                    sub_4BE980(fd, &skipB, 4);
                    skipV.x = 0.0f;
                    skipV.y = 0.0f;
                    skipV.z = 0.0f;
                    sub_4BE980(fd, &skipV, 12);
                }
                if (g_save_version_6611fc < 9.97f)
                    sub_4BE980(fd, &skipC, 4);
            }
            if (g_save_version_6611fc >= 9.76f) {
                sub_4BE980(fd, &slots_0c[i].pos_10, 12);
            } else {
                VZero(slots_0c[i].pos_10);
            }
            if (g_save_version_6611fc >= 9.78f)
                sub_4BE980(fd, &slots_0c[i].used_34, 4);
            else
                slots_0c[i].used_34 = 0;
            if (g_save_version_6611fc >= 9.86f) {
                sub_4BE980(fd, &slots_0c[i].rank_38, 4);
                sub_4BE980(fd, &slots_0c[i].field_40, 4);
            } else {
                slots_0c[i].rank_38 = -1;
                slots_0c[i].field_40 = 0;
            }
            if (g_save_version_6611fc >= 9.97f && g_save_version_6611fc <= 10.1f)
                sub_4BE980(fd, &skipD, 4);
            if (g_save_version_6611fc >= 10.75f)
                sub_4BE980(fd, &slots_0c[i].field_3c, 4);
            else
                slots_0c[i].field_3c = -1;
        }
    }
    sub_4BE980(fd, &total_10, 4);
    sub_4BE980(fd, &cols_14, 4);
    sub_4BE980(fd, &rows_18, 4);
    if (g_save_version_6611fc >= 9.81f)
        sub_4BE980(fd, &field_1c, 4);
    else
        field_1c = 0;
    if (g_save_version_6611fc >= 9.88f) {
        int n;
        sub_4BE980(fd, &n, 4);
        if (n > 0) {
            if (!Resize_4694B0(n))
                return;
            for (int j = 0; j < n; j++)
                tables_28[j].Load_465A20(fd);
        }
    }
    if (g_save_version_6611fc >= 9.96f) {
        if (g_save_version_6611fc < 10.03f) {
            int old;
            sub_4BE980(fd, &old, 4);
            field_2c = 0;
        } else {
            sub_4BE980(fd, &field_2c, 4);
        }
        sub_4BE980(fd, &field_24, 4);
    } else {
        field_2c = 0;
        field_24 = rows_18;
    }
    if (g_save_version_6611fc == 10.13f) {
        int old2;
        sub_4BE980(fd, &old2, 4);
    }
    if (g_save_version_6611fc >= 10.58f)
        sub_4BE980(fd, &vec_30, 12);
}

// 0x468530 — stamp +0x2C of every occupied slot.
MATCH_FUNC(0x468530)
void C_cluster_465B10::SetStamp_468530(int v)
{
    for (int i = 0; i < count_04; i++) {
        if (slots_0c[i].id_00 != -1)
            slots_0c[i].kind_2c = v;
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x468560)
void C_cluster_465B10::M_468560(TFormGroup* grp)
{
    TFormGroup468560* g = (TFormGroup468560*)grp;
    if (!g_formation_debug_66db5c)
        return;
    if (g_formation_debug_66db5c == 3) {
        Draw3_4688C0(grp);
        return;
    }
    for (int i = 0; i < count_04; i++) {
        if (!slots_0c[i].field_40 || !slots_0c[i].used_34 || slots_0c[i].kind_2c == 3)
            continue;
        RGE_Action_Object* u = World()->GetObject_5EA420(slots_0c[i].id_00);
        if (!u)
            continue;
        if (g->RecId_46C530(u->id_04) == 1) {
            TFormPath* p = (TFormPath*)u->GetPath_407CE0();
            if (p && p->list_10 && p->field_0c == 0) {
                for (int k = 1; k < p->list_10->count_0c; k++)
                    g_object_manager_66db74->DrawLine_49F1C0(p->list_10->GetAt_4A6EE0(k - 1).x,
                                              p->list_10->GetAt_4A6EE0(k - 1).z,
                                              p->list_10->GetAt_4A6EE0(k).x,
                                              p->list_10->GetAt_4A6EE0(k).z, g_65e3c9, 3);
            }
            Vector3 r;
            r = g->RecPos_46C6C0(u->id_04);
            g_object_manager_66db74->DrawLine_49F1C0(u->Position_407CB0().x, u->Position_407CB0().z, r.x, r.z,
                                      g_color_background_65e3c7, 3);
        } else {
            g_object_manager_66db74->DrawLine_49F1C0(u->Position_407CB0().x, u->Position_407CB0().z,
                                      slots_0c[i].pos_1c.x, slots_0c[i].pos_1c.z, g_65e3c5, 3);
        }
        if (g_formation_debug_66db5c != 2) {
            float z = slots_0c[i].pos_1c.z;
            g_object_manager_66db74->DrawLine_49F1C0(slots_0c[i].pos_1c.x - g_flt_0_15_6209f8, z, g_flt_0_15_6209f8 + slots_0c[i].pos_1c.x,
                                      z, 0xff - i, 3);
            float x = slots_0c[i].pos_1c.x;
            g_object_manager_66db74->DrawLine_49F1C0(x, slots_0c[i].pos_1c.z - g_flt_0_15_6209f8, x,
                                      g_flt_0_15_6209f8 + slots_0c[i].pos_1c.z, 0xff - i, 3);
        }
    }
    if (g_formation_debug_66db5c == 1) {
        for (TFormPath* o = *(TFormPath**)((char*)grp + 0xa8); o; o = o->next_04) {
            if (o->list_10 && o->field_0c == 0) {
                for (int k = 1; k < o->list_10->count_0c; k++)
                    g_object_manager_66db74->DrawLine_49F1C0(o->list_10->GetAt_4A6EE0(k - 1).x,
                                              o->list_10->GetAt_4A6EE0(k - 1).z,
                                              o->list_10->GetAt_4A6EE0(k).x,
                                              o->list_10->GetAt_4A6EE0(k).z, g_status_color_772224, 3);
            }
        }
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x4688C0 — debug draw mode 3: the outline of the formation rows. Each
// row keeps its first unit, every unit where the heading to the next one
// turns (0x489D40 against +x), and its last unit; the outline then runs
// along row 0, down the last point of each middle row, back along the
// last row and up the first points, closed, in colour 0xFF on list 3.
// WIP: full length and block layout match (draw loop exact). Left: in the
// row loop the original has j in edi and the strength-reduced row offset /
// v / the cnt value in ebp; ours swaps edi and ebp (ralog: v is coloured
// before j and avoids ebp for a low-priority n piece and the zero constant).
// The original also keeps the zero in edx (re-zeroed at the row-loop head),
// n in esi with home [esp+0x18], and spills nrows/last to [esp+0x14]/
// [esp+0x24] (ours swapped). Matching notes: cnt declared first and n
// initialised after rows (frame order); `int c = cnt[r]; rows[r][c] = ...;
// cnt[r] = c + 1;` loads the count before the position call like the
// original; the row-0 copy is a loop (VC6 makes it rep movsd without a
// movsb tail); the last-row loop indexes rows[nrows - 1].
#pragma intrinsic(memset)
// WIP: blk 69 -> 67 via guided copy_add cnt[r] = c; cnt[r] += 1 in j==0 arm, guided on 67 no gain (74 instr differ, was 76; permute: inlined nrows = field_24 reads, parenthesised k expressions; cleaned blank line). Left: remaining register/scheduling differences.
// 2026-12-21 wave 6 (67): the original zeroes n (`xor esi,esi; mov [esp+0x18],esi`) between the pts and
// rows ctor loops; `int n = 0;` declared there: 117, first or after cnt: 184.
// 2026-12-23 wave 11 (67): partial form search from a plain body (declaration order, append spelling per arm, link
// loops): best 69.
// 2026-12-23 wave 11 round 2 (67, no gain): a 24-dimension body search on the structure score finds nothing better.
// Left: the row offset is in ebp and j in edi in the original, the other way round in ours, and its zeroes come
// from two registers (edx, esi) in the entry block.
// Later the same day, a better starting shape (blk 73, not applied): `int n = 0;` declared between `pts` and `rows`, and
// `if (i + 1 < n)` in the draw loop. Same length as the original; left are ebp/edi swapped (orig: ebp = row offset, v
// and c; edi = j) and the zero in edx (ours ebp). prioscan: j above v alone gives 33. A redundant `j > 0` in the
// second arm gives 41, but it leaves a `jle` the original does not have. A joint search without it: 73.
WIP_FUNC(0x4688C0)
void C_cluster_465B10::Draw3_4688C0(TFormGroup* g)
{
    int cnt[50];
    TPathVec pts[50];
    TPathVec rows[50][50];
    int n = 0;
    memset(cnt, 0, sizeof(cnt));
    Vector3 ax;
    ax.y = 0.0f;
    ax.z = 0.0f;
    ax.x = 1.0f;
    int r;
    for (r = 0; r < field_24; r++) {
        float prev = 0.0f;
        for (int j = 0; j < tables_28[r].count - 1; j++) {
            RGE_Action_Object* u = World()->GetObject_5EA420(slots_0c[tables_28[r].Get_465920(j)].id_00);
            if (!u)
                continue;
            RGE_Action_Object* v =
                World()->GetObject_5EA420(slots_0c[tables_28[r].Get_465920(j + 1)].id_00);
            if (!v)
                continue;
            Vector3 d;
            d = v->Position_407CB0() - u->Position_407CB0();
            float cur = ((C_cluster_489C60*)g)->Turn_489D40(&ax, &d, 3.4028235e38f, 0);
            if (j == 0) {
                int c = cnt[r];
                rows[r][c] = u->Position_407CB0();
                cnt[r] = c; cnt[r] += 1;
            } else if (fabs(prev - cur) > 1e-7f) {
                int c = cnt[r];
                rows[r][c] = u->Position_407CB0();
                cnt[r] = c + 1;
            }
            prev = cur;
        }
        RGE_Action_Object* u = World()->GetObject_5EA420(
            slots_0c[tables_28[r].Get_465920(tables_28[r].count - 1)].id_00);
        if (u) {
            int c = cnt[r];
            rows[r][c] = u->Position_407CB0();
            cnt[r] = c + 1;
        }
    }
    for (; n < cnt[0]; n++)
        pts[n] = rows[0][n];
    int last = field_24 - 1;
    int k;
    for (k = 1; k < last; k++)
        pts[n++] = rows[k][cnt[k] - 1];
    for (k = cnt[field_24 - 1] - 1; k >= 0; k--)
        pts[n++] = rows[field_24 - 1][k];
    for (k = last; k >= 1; k--)
        pts[n++] = rows[(k)][0];
    for (int i = 0; i < n; i++) {
        if (i < n - 1)
            g_object_manager_66db74->DrawLine_49F1C0(pts[i].x, pts[i].z, pts[i + 1].x, pts[i + 1].z, 0xff, 3);
        else
            g_object_manager_66db74->DrawLine_49F1C0(pts[i].x, pts[i].z, pts[0].x, pts[0].z, 0xff, 3);
    }
}
#pragma function(memset)
#endif

// 0x468CF0 — spread n points round the lo..hi square (x/z): fixed layouts
// for 1..8, else walk the perimeter from (hi.x, lo.z) in steps of
// perimeter/n, widening the square first when n * spacing exceeds it.
// (The side-0 corner overflow is measured on z for the new x: original.)
// WIP: logic and switch layout complete, arithmetic order matches. Left:
// the original pushes ebx/esi/edi before the n-switch (every case pops
// them), ours pushes ebx/edi only on the perimeter path, shifting every
// [esp+x]; ours keeps `carry` in an x87 register (orig: memory, arg3 slot,
// copied with an integer mov in side 2); the loop pointer is biased to
// pts[i].z (orig pts[i-1].z). Tried pointer walk, Vector3 carry, default:
// label, arm swaps, permute.py: no change.
// logic-check 2026-12-16: fields -0x14/-0xc = codegen: our walking pointer edi sits 0xc further on ([edi-0xc]/[edi-0x14] vs the original's [edi]/[edi-8]), same fields
// 2026-12-21 wave 5 (78 -> MATCH): one `return 1` after the n-switch with the perimeter walk as
// its default case (the original saves ebx/esi/edi before the switch: no shrink-wrap into one
// arm); carry declared without initialiser and zeroed after the pts[0] stores (memory, not an x87
// register); side 0's carry/pts[i].x as two copies of the expression (fst/fstp); the side stores
// after the point stores in sides 0, 2 and 3; side 3's z store kept in both arms.
MATCH_FUNC(0x468CF0)
int C_cluster_465B10::Place_468CF0(TFormGroup* g, int n, Vector3* pts, int max, Vector3* lo,
                                    Vector3* hi, float spacing)
{
    if (n > max || !pts || n <= 0)
        return 0;
    float w = hi->x - lo->x;
    float perim = w * 4.0f;
    float fn = (float)n;
    float step = perim / fn;
    float need = fn * spacing;
    if (need > perim) {
        float h = (need * 0.25f - w) * 0.5f;
        lo->x -= h;
        lo->z -= h;
        hi->x += h;
        hi->z += h;
        step = need / fn;
    }
    switch (n) {
    case 1:
        pts[0].x = hi->x;
        pts[0].z = (lo->z + hi->z) * 0.5f;
        break;
    case 2:
        pts[0].x = hi->x;
        pts[0].z = (hi->z + lo->z) * 0.5f;
        pts[1].x = lo->x;
        pts[1].z = (hi->z + lo->z) * 0.5f;
        break;
    case 3:
        pts[0].x = hi->x;
        pts[0].z = lo->z;
        pts[1].x = hi->x;
        pts[1].z = hi->z;
        pts[2].x = lo->x;
        pts[2].z = (hi->z + lo->z) * 0.5f;
        break;
    case 4:
        pts[0].x = hi->x;
        pts[0].z = lo->z;
        pts[1].x = hi->x;
        pts[1].z = hi->z;
        pts[2].x = lo->x;
        pts[2].z = lo->z;
        pts[3].x = lo->x;
        pts[3].z = hi->z;
        break;
    case 5:
        pts[0].x = hi->x;
        pts[0].z = lo->z;
        pts[1].x = hi->x;
        pts[1].z = (hi->z + lo->z) * 0.5f;
        pts[2].x = hi->x;
        pts[2].z = hi->z;
        pts[3].x = lo->x;
        pts[3].z = lo->z;
        pts[4].x = lo->x;
        pts[4].z = hi->z;
        break;
    case 6:
        pts[0].x = hi->x;
        pts[0].z = lo->z;
        pts[1].x = hi->x;
        pts[1].z = (hi->z + lo->z) * 0.5f;
        pts[2].x = hi->x;
        pts[2].z = hi->z;
        pts[3].x = lo->x;
        pts[3].z = lo->z;
        pts[4].x = lo->x;
        pts[4].z = (hi->z + lo->z) * 0.5f;
        pts[5].x = lo->x;
        pts[5].z = hi->z;
        break;
    case 7:
        pts[0].x = hi->x;
        pts[0].z = lo->z;
        pts[1].x = hi->x;
        pts[1].z = (hi->z + lo->z) * 0.5f;
        pts[2].x = hi->x;
        pts[2].z = hi->z;
        pts[3].x = (lo->x + hi->x) * 0.5f;
        pts[3].z = lo->z;
        pts[4].x = (lo->x + hi->x) * 0.5f;
        pts[4].z = hi->z;
        pts[5].x = lo->x;
        pts[5].z = lo->z;
        pts[6].x = lo->x;
        pts[6].z = hi->z;
        break;
    case 8:
        pts[0].x = hi->x;
        pts[0].z = lo->z;
        pts[1].x = hi->x;
        pts[1].z = (hi->z + lo->z) * 0.5f;
        pts[2].x = hi->x;
        pts[2].z = hi->z;
        pts[3].x = (lo->x + hi->x) * 0.5f;
        pts[3].z = lo->z;
        pts[4].x = (lo->x + hi->x) * 0.5f;
        pts[4].z = hi->z;
        pts[5].x = lo->x;
        pts[5].z = lo->z;
        pts[6].x = lo->x;
        pts[6].z = (hi->z + lo->z) * 0.5f;
        pts[7].x = lo->x;
        pts[7].z = hi->z;
        break;
    default: {
        int side = 0;
        float carry;
        pts[0].x = hi->x;
        pts[0].z = lo->z;
        carry = 0.0f;
        for (int i = 1; i < n; i++) {
            switch (side) {
            case 0:
                if (step + pts[i - 1].z >= hi->z) {
                    carry = hi->z - (step - (hi->z - pts[i - 1].z));
                    pts[i].x = hi->z - (step - (hi->z - pts[i - 1].z));
                    pts[i].z = hi->z;
                    side = 1;
                } else {
                    pts[i].x = hi->x;
                    pts[i].z = step + pts[i - 1].z;
                }
                break;
            case 1: {
                float x = pts[i - 1].x - step;
                if (x <= lo->x) {
                    side = 2;
                    pts[i].z = hi->z - (step - (pts[i - 1].x - lo->x));
                    pts[i].x = lo->x;
                } else {
                    pts[i].x = x;
                    pts[i].z = hi->z;
                }
                break;
            }
            case 2:
                if (pts[i - 1].z - step <= lo->z) {
                    pts[i].x = carry;
                    pts[i].z = lo->z;
                    side = 3;
                } else {
                    pts[i].x = lo->x;
                    pts[i].z = pts[i - 1].z - step;
                }
                break;
            case 3: {
                float x = pts[i - 1].x - step;
                if (x <= lo->x) {
                    pts[i].x = hi->x;
                    pts[i].z = lo->z;
                    side = 4;
                } else {
                    pts[i].x = x;
                    pts[i].z = lo->z;
                }
                break;
            }
            default:
                pts[i] = pts[0];
                break;
            }
        }
        break;
    }
    }
    return 1;
}

MATCH_FUNC(0x4691A0)
int C_cluster_465B10::M_4691A0(TFormGroup* g)
{
    float keys[50];
    int n;
    int i;
    int cnt[50];
    int lists[50][50];
    n = 0;
    for (i = 0; i < count_04; i++) {
        int k;
        for (k = 0; k < n; k++) {
            if (fabs(keys[k] - slots_0c[i].dir_04.x) < 0.0000001) {
                lists[k][cnt[k]++] = i;
                break;
            }
        }
        if (k < n)
            continue;
        keys[n] = slots_0c[i].dir_04.x;
        lists[n][0] = i;
        cnt[n] = 1;
        n++;
    }
    if (n > field_20 && !Resize_4694B0(n))
        return 0;
    field_24 = n;
    int pad0 = 0, pad1 = 0, pad2 = 0;
    TFormTable** tp = &tables_28;
    for (int t = 0; t < field_24; t++) {
        (*tp)[t].Reset_465AE0();
        (*tp)[t].Init_465940(cnt[t], t);
        for (int j = 0; j < cnt[t]; j++)
            (*tp)[t].Set_4659A0(j, lists[t][j]);
    }
    return 1;
}

// 0x469340 — grow the slot array to n records (fresh ones free), copying
// the used slots over.
MATCH_FUNC(0x469340)
int C_cluster_465B10::Grow_469340(int n)
{
    if (n <= 0 || cap_08 >= n)
        return 0;
    TFormSlot* p = (TFormSlot*)operator new(n * sizeof(TFormSlot));
    if (!p)
        return 0;
    int i;
    for (i = 0; i <= n - 1; i++) {
        p[i].id_00 = -1;
        VZero(p[i].dir_04);
        VZero(p[i].pos_10);
        VZero(p[i].pos_1c);
        p[i].stamp_28 = 0;
        p[i].kind_2c = 0;
        p[i].field_30 = 0;
        p[i].used_34 = 0;
        p[i].rank_38 = -1;
        p[i].field_3c = -1;
        p[i].field_40 = 0;
        p[i].field_44 = 0;
    }
    i = 0;
    if (slots_0c) {
        for (; i < count_04; i++) {
            TFormSlot* s = &slots_0c[i];
            p[i].id_00 = s->id_00;
            p[i].dir_04 = s->dir_04;
            p[i].pos_10 = s->pos_10;
            p[i].pos_1c = s->pos_1c;
            p[i].stamp_28 = s->stamp_28;
            p[i].kind_2c = s->kind_2c;
            p[i].field_30 = s->field_30;
            p[i].used_34 = s->used_34;
            p[i].rank_38 = s->rank_38;
            p[i].field_3c = s->field_3c;
            p[i].field_40 = s->field_40;
        }
        free_5F90B0(slots_0c);
    }
    slots_0c = p;
    cap_08 = n;
    return 1;
}

// 0x4694B0 — grow the slot-table array to n tables.
MATCH_FUNC(0x4694B0)
int C_cluster_465B10::Resize_4694B0(int n)
{
    if (n <= 0 || field_20 >= n)
        return 0;
    TFormTable* t = new TFormTable[n];
    if (!t)
        return 0;
    if (tables_28)
        delete[] tables_28;
    tables_28 = t;
    field_20 = n;
    return 1;
}

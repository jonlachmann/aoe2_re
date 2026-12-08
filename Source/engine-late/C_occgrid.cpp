// C_occgrid — the unit occupancy grid (live instance g_772278): per-layer
// occupant lists in nrows x (ncols + 1) cells, five per-class gather buffers
// (0x772260 / counts 0x77224C) and a 32x32 distance table. Ctor 0x5DCC40,
// free 0x5DCD10, reset 0x5DCDD0, update 0x5DCEF0, gather 0x5DD0B0 (moved out of
// free_engine-late.cpp).
#include "Function.hpp"

extern int __cdecl sub_5F90B0(int a1);
extern void __cdecl sub_5F90B0(void* p);   // overload: pointer callers
extern void* __cdecl sub_5F8F80(int size);

// 0x5DCEF0 — per-layer occupant lists (rows = layers, columns = slots).
struct OccEntry { int id; unsigned char b4, b5, b6, b7; };   // 8 bytes
struct OccCell { OccEntry* items; short cap; short count; };
class OccObj {
public:
    char pad_00[0x138];
    OccEntry* slot_138[16];       // +0x138 per-layer back pointer
};
struct V5DD_Src;
extern V5DD_Src** g_772274;       // 0x772274 object table by id
extern void* __cdecl sub_5F8FF0(unsigned n, unsigned size);   // calloc
class OccGrid {
public:
    OccCell** rows_00;            // +0x00
    void* buckets_04[5];          // +0x04 per-class gather buffers (0x772260)
    int nrows_18;                 // +0x18
    int ncols_1c;                 // +0x1C
    unsigned char* dist_20;       // +0x20 32x32 distance table
    OccGrid* Init_5DCC40(int nrows, int ncols);
    void Free_5DCD10();
    void Reset_5DCDD0();
    void Update_5DCEF0(int id, unsigned char b5, unsigned char b6, unsigned char b7,
                       unsigned char b4, int col, unsigned old_bits, unsigned new_bits,
                       OccEntry** slots);
};

extern int g_77224c[5];
extern void* g_772260[5];
extern OccGrid* g_772278;         // 0x772278 the live grid
#include "engine-late/VisSpan.hpp"
#include <math.h>

// 0x5DCC40 — allocate nrows x (ncols + 1) cells (32 entries each) and the
// five gather buffers, build the distance table, become the live grid.
MATCH_FUNC(0x5DCC40)
OccGrid* OccGrid::Init_5DCC40(int nrows, int ncols)
{
    nrows_18 = nrows;
    ncols_1c = ncols + 1;
    dist_20 = 0;
    rows_00 = (OccCell**)sub_5F8FF0(nrows, 4);
    for (int r = 0; r < nrows_18; r++) {
        rows_00[r] = (OccCell*)sub_5F8FF0(ncols_1c, 8);
        OccCell* c = rows_00[r];
        for (int j = 0; j < ncols_1c; j++) {
            c[j].cap = 0x20;
            c[j].count = 0;
            c[j].items = (OccEntry*)sub_5F8FF0(0x20, 8);
        }
    }
    for (int k = 0; k < 5; k++) {
        buckets_04[k] = sub_5F8F80(0x800);
        g_772260[k] = buckets_04[k];
        g_77224c[k] = 0;
    }
    Reset_5DCDD0();
    g_772278 = this;
    return this;
}

MATCH_FUNC(0x5DCD10)
void OccGrid::Free_5DCD10()
{
    if (rows_00 != 0) {
        for (int r = 0; r < nrows_18; r++) {
            OccCell* c = rows_00[r];
            if (c) {
                for (int j = 0; j < ncols_1c; j++)
                    if (c[j].items)
                        sub_5F90B0(c[j].items);
                sub_5F90B0(c);
            }
        }
        sub_5F90B0(rows_00);
    }
    for (int k = 0; k < 5; k++) {
        if (buckets_04[k])
            sub_5F90B0(buckets_04[k]);
        g_772260[k] = 0;
        g_77224c[k] = 0;
    }
    if (dist_20)
        sub_5F90B0(dist_20);
    g_772278 = 0;
}

// 0x5DCDD0 — 32x32 distance table: span-table radius where a circle covers
// the cell, else the rounded Euclidean distance.
// WIP: register allocation. The original keeps r in memory ([esp+0x10], also
// the byte stored) and the g_661154 cursor in ebp; ours keeps r in a register.
// Second pass: written with a per-row index (i = y * 32, i++) and a cell
// pointer it now has the original's shape (row index rebuilt per row, no
// 0x400 bound); left: the original holds `this` in ebx through pass 1 (cursor
// ebp, r in memory) and reuses ebx for the cell pointer in pass 2; ours has
// this=ebp, r=ebx, cursor in memory (sweep 2: 75 -> 56 diff lines).
// Tried: 2-D table type, index variables, r as int/uchar/char, explicit
// table-pointer loop, block forms.
#pragma intrinsic(memset)
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x5DCDD0)
void OccGrid::Reset_5DCDD0()
{
    if (dist_20)
        sub_5F90B0(dist_20);
    dist_20 = (unsigned char*)sub_5F8F80(0x400);
    memset(dist_20, 0xff, 0x400);
    int r;
    for (r = 0; r <= 20; r++) {
        for (VisSpan* s = g_661154[r]; s->dy != 999; s++) {
            int dy = s->dy;
            int x0 = s->x0;
            int x1 = s->x1;
            if (dy >= 0 && dy <= 31) {
                if (x0 < 0)
                    x0 = 0;
                if (x1 > 31)
                    x1 = 31;
                int i = dy * 32 + x0;
                for (int x = x0; x <= x1; x++, i++)
                    if (dist_20[i] == 0xff)
                        dist_20[i] = r;
            }
        }
    }
    for (int y = 0; y < 32; y++) {
        int i = y * 32;
        for (int x = 0; x < 32; x++, i++) {
            unsigned char* p = &dist_20[i];
            if (*p == 0xff)
                *p = (unsigned char)(sqrt((double)(x * x + y * y)) + 0.5);
        }
    }
}
#pragma function(memset)

// Register roles follow statement order: `cur` before `last`, and the
// `changed` shift before the `new_bits` shift (Scripts/permute.py).
MATCH_FUNC(0x5DCEF0)
void OccGrid::Update_5DCEF0(int id, unsigned char b5, unsigned char b6, unsigned char b7,
                            unsigned char b4, int col, unsigned old_bits, unsigned new_bits,
                            OccEntry** slots)
{
    unsigned changed = (old_bits ^ new_bits) & 0xffff;
    if (col >= ncols_1c)
        return;
    for (int row = 0; row < nrows_18; row++) {
        if (changed == 0)
            return;
        if ((changed & 1) == 1) {
            OccCell* cell = &rows_00[row][col];
            if ((new_bits & 1) == 1) {
                if (cell->count == cell->cap) {
                    int n = cell->cap;
                    OccEntry* items = (OccEntry*)sub_5F8FF0(n * 2, 8);
                    memcpy(items, cell->items, n * 8);
                    sub_5F90B0(cell->items);
                    cell->items = items;
                    cell->cap = n * 2;
                    for (int i = 0; i < cell->count; i++) {
                        OccObj* o = (OccObj*)g_772274[items[i].id];
                        if (o)
                            o->slot_138[row] = &items[i];
                    }
                }
                OccEntry* e = &cell->items[cell->count];
                e->id = id;
                e->b5 = b5;
                e->b6 = b6;
                e->b7 = b7;
                e->b4 = b4;
                cell->count++;
                slots[row] = e;
            } else {
                OccEntry* cur = slots[row];
                OccEntry* last = &cell->items[cell->count - 1];
                if (last != cur) {
                    *cur = *last;
                    OccObj* o = (OccObj*)g_772274[cur->id];
                    if (o)
                        o->slot_138[row] = cur;
                }
                slots[row] = 0;
                cell->count--;
            }
        }
        changed >>= 1;
        new_bits >>= 1;
    }
}

// 0x5DD0B0 — gather the occupant entries of `n` cells of one layer row that
// lie within `range` (+7) of (x, y) into the five per-class buckets
// 0x772260[k] (counts 0x77224C[k], 256 max); the hot loop is inline asm.
class OccGrid2 {
public:
    OccCell** rows_00;            // +0x00
    char pad_04[0x18 - 4];
    int nrows_18;                 // +0x18
    int ncols_1c;                 // +0x1C
    unsigned char* dist_20;       // +0x20 32x32 distance table
    int Gather_5DD0B0(int x, int y, int range, int row, int* cols, int n, int* kinds);
};

// x_lo is computed before x_hi: that alone gives the original's prologue
// registers (zero in edx, rows_00 in edi; Scripts/permute.py).
MATCH_FUNC(0x5DD0B0)
int OccGrid2::Gather_5DD0B0(int x, int y, int range, int row, int* cols, int n, int* kinds)
{
#ifndef MATCHED_NATIVE
    int count = 0;
    int y_lo;
    int y_hi;
    int x_lo;
    int x_hi;
    OccCell* rowp;
    int left;
    if (n <= 0)
        return 0;
    if (row >= nrows_18)
        return 0;
    if (range > 15)
        range = 15;
    OccCell** rows = rows_00;
    rowp = rows[row];
    row = (int)dist_20;
    g_77224c[0] = 0;
    g_77224c[1] = 0;
    g_77224c[2] = 0;
    g_77224c[3] = 0;
    g_77224c[4] = 0;
    x_lo = x - range - 7;
    x_hi = x + range + 7;
    y_lo = y - range - 7;
    y_hi = y + range + 7;
    __asm {
        push ebx
        push esi
        push edi
    next_cell:
        mov ebx, cols
        mov eax, [ebx]
        add ebx, 4
        mov cols, ebx
        mov edx, rowp
        lea ebx, [edx + eax*8]
        mov esi, [ebx]
        mov ecx, [ebx + 6]
        and ecx, 0xffff
        je cell_done
        mov left, ecx
    next_entry:
        mov eax, 0
        mov al, [esi + 6]
        cmp eax, x_hi
        jg skip
        cmp eax, x
        jge x_above
        cmp eax, x_lo
        jl skip
        mov edx, x
        sub edx, eax
        jmp x_done
    x_above:
        sub eax, x
        mov edx, eax
    x_done:
        mov eax, 0
        and edx, 0x1f
        mov al, [esi + 7]
        cmp eax, y_hi
        jg skip
        cmp eax, y
        jge y_above
        cmp eax, y_lo
        jl skip
        mov ecx, y
        sub ecx, eax
        jmp y_done
    y_above:
        sub eax, y
        mov ecx, eax
    y_done:
        and ecx, 0x1f
        mov eax, 0
        shl ecx, 5
        mov ebx, row
        add edx, ecx
        mov al, [ebx + edx]
        cmp eax, range
        jle in_range
        xor edx, edx
        mov dl, [esi + 4]
        sub eax, edx
        jle clamp1
        cmp eax, range
        jg skip
        jmp in_range
    clamp1:
        mov eax, 1
    in_range:
        mov edx, eax
        mov al, [esi + 5]
        mov edi, kinds
        mov eax, [edi + eax*4]
        mov ecx, dword ptr g_77224c[eax*4]
        cmp ecx, 0x100
        jge skip
        mov edi, dword ptr g_772260[eax*4]
        mov ebx, count
        lea edi, [edi + ecx*8]
        inc ecx
        mov dword ptr g_77224c[eax*4], ecx
        mov eax, [esi + 4]
        mov ecx, [esi]
        mov al, dl
        inc ebx
        mov [edi], ecx
        mov [edi + 4], eax
        mov count, ebx
    skip:
        add esi, 8
        dec left
        jne next_entry
    cell_done:
        dec n
        jne next_cell
        pop edi
        pop esi
        pop ebx
    }
    return count;
#else
    return 0;
#endif
}

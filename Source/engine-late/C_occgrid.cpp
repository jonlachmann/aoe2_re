// C_occgrid — the unit occupancy grid (live instance g_occ_grid_772278): per-layer
// occupant lists in nrows x (ncols + 1) cells, five per-class gather buffers
// (0x772260 / counts 0x77224C) and a 32x32 distance table. Ctor 0x5DCC40,
// free 0x5DCD10, reset 0x5DCDD0, update 0x5DCEF0, gather 0x5DD0B0 (moved out of
// free_engine-late.cpp).
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"


// 0x5DCEF0 — per-layer occupant lists (rows = layers, columns = slots).
#include "engine-late/C_occgrid.hpp"
class OccObj {
public:
    char pad_00[PAD(0x138, 416)];
    OccEntry* slot_138[16];       // +0x138 per-layer back pointer
};
struct V5DD_Src;
extern V5DD_Src** g_object_table_772274;       // 0x772274 object table by id

#include "globals.hpp"
extern void* g_occ_buckets_772260[5];
extern OccGrid* g_occ_grid_772278;         // 0x772278 the live grid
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
    rows_00 = (OccCell**)calloc_5F8FF0(nrows, sizeof(void*));
    for (int r = 0; r < nrows_18; r++) {
        rows_00[r] = (OccCell*)calloc_5F8FF0(ncols_1c, sizeof(OccCell));
        OccCell* c = rows_00[r];
        for (int j = 0; j < ncols_1c; j++) {
            c[j].cap = 0x20;
            c[j].count = 0;
            c[j].items = (OccEntry*)calloc_5F8FF0(0x20, sizeof(OccEntry));
        }
    }
    for (int k = 0; k < 5; k++) {
        buckets_04[k] = malloc_5F8F80(0x800);
        g_occ_buckets_772260[k] = buckets_04[k];
        g_occ_counts_77224c[k] = 0;
    }
    Reset_5DCDD0();
    g_occ_grid_772278 = this;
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
                        free_5F90B0(c[j].items);
                free_5F90B0(c);
            }
        }
        free_5F90B0(rows_00);
    }
    for (int k = 0; k < 5; k++) {
        if (buckets_04[k])
            free_5F90B0(buckets_04[k]);
        g_occ_buckets_772260[k] = 0;
        g_occ_counts_77224c[k] = 0;
    }
    if (dist_20)
        free_5F90B0(dist_20);
    g_occ_grid_772278 = 0;
}

// 0x5DCDD0 — 32x32 distance table: span-table radius where a circle covers
// the cell, else the rounded Euclidean distance.
// Pass 2 computes `i = y * 32 + x` in the inner loop and indexes twice; that also settles pass 1's registers.
#pragma intrinsic(memset)
MATCH_FUNC(0x5DCDD0)
void OccGrid::Reset_5DCDD0()
{
    if (dist_20)
        free_5F90B0(dist_20);
    dist_20 = (unsigned char*)malloc_5F8F80(0x400);
    memset(dist_20, 0xff, 0x400);
    int r;
    for (r = 0; r <= 20; r++) {
        for (VisSpan* s = g_circle_spans_661154[r]; s->dy != 999; s++) {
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
        for (int x = 0; x < 32; x++) {
            int i = y * 32 + x;
            if (dist_20[i] == 0xff)
                dist_20[i] = (unsigned char)(sqrt((double)(x * x + y * y)) + 0.5);
        }
    }
}
#pragma function(memset)

// Register roles follow statement order: `cur` before `last`, and the
// `changed` shift before the `new_bits` shift (Scripts/permute.py).
MATCH_FUNC(0x5DCEF0)
void OccGrid::Update_5DCEF0(int id, int b5, int b6, int b7,
                            int b4, int col, unsigned old_bits, unsigned new_bits,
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
                    OccEntry* items = (OccEntry*)calloc_5F8FF0(n * 2, sizeof(OccEntry));
                    memcpy(items, cell->items, n * sizeof(OccEntry));
                    free_5F90B0(cell->items);
                    cell->items = items;
                    cell->cap = n * 2;
                    for (int i = 0; i < cell->count; i++) {
                        OccObj* o = (OccObj*)g_object_table_772274[items[i].id];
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
                    OccObj* o = (OccObj*)g_object_table_772274[cur->id];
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

// x_lo is computed before x_hi: that alone gives the original's prologue
// registers (zero in edx, rows_00 in edi; Scripts/permute.py).
MATCH_FUNC(0x5DD0B0)
int OccGrid::Gather_5DD0B0(int x, int y, int range, PTRINT row, int* cols, int n, int* kinds)
{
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
    row = (PTRINT)dist_20;
    g_occ_counts_77224c[0] = 0;
    g_occ_counts_77224c[1] = 0;
    g_occ_counts_77224c[2] = 0;
    g_occ_counts_77224c[3] = 0;
    g_occ_counts_77224c[4] = 0;
    x_lo = x - range - 7;
    x_hi = x + range + 7;
    y_lo = y - range - 7;
    y_hi = y + range + 7;
#ifdef MATCHED_NATIVE
    // the loop of the assembly below
    unsigned char* dist = (unsigned char*)row;
    for (; n > 0; n--) {
        OccCell* cell = &rowp[*cols++];
        OccEntry* e = cell->items;
        for (left = (unsigned short)cell->count; left > 0; left--, e++) {
            int ex = (unsigned char)e->b6;
            int ey = (unsigned char)e->b7;
            if (ex > x_hi || ex < x_lo || ey > y_hi || ey < y_lo)
                continue;
            int dx = ex >= x ? ex - x : x - ex;
            int dy = ey >= y ? ey - y : y - ey;
            int d = dist[(dx & 0x1f) + ((dy & 0x1f) << 5)];
            if (d > range) {
                d -= (unsigned char)e->b4;
                if (d <= 0)
                    d = 1;
                else if (d > range)
                    continue;
            }
            int k = kinds[(unsigned char)e->b5];
            if (g_occ_counts_77224c[k] >= 0x100)
                continue;
            OccEntry* o = (OccEntry*)g_occ_buckets_772260[k] + g_occ_counts_77224c[k]++;
            *o = *e;
            o->b4 = (char)d;
            count++;
        }
    }
#else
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
        mov ecx, dword ptr g_occ_counts_77224c[eax*4]
        cmp ecx, 0x100
        jge skip
        mov edi, dword ptr g_occ_buckets_772260[eax*4]
        mov ebx, count
        lea edi, [edi + ecx*8]
        inc ecx
        mov dword ptr g_occ_counts_77224c[eax*4], ecx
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
#endif
    return count;
}

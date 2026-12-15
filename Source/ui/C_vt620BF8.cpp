#include "C_vt620BF8.hpp"

#pragma intrinsic(memset)

extern int Hook_5F8F60(int size);
extern void __cdecl sub_5F90B0(void* p);
void __cdecl sub_4BE980(int fd, char* buf, int n);
void __cdecl sub_4BEBD0(int fd, char* buf, int n);

// 0x473410 — constructor: store the row width and count, clear +0xC/+0x10,
// allocate width*count bytes for +0x14, fill that buffer with the low byte of
// the third argument, allocate count*4 bytes of row pointers for +0x18 and
// point each row at the flat buffer offset i*width. Returns this.
// WIP: identical except the row store scheduling: original emits `mov edi,
// [esi+14h]; mov edx,ecx; add edx,edi` (base loaded into the scratch register,
// then off copied into the sum register) in 159 bytes; ours emits `mov edx,
// [esi+14h]; add edx,ecx` and pads to 160 bytes. Tried int/char* fields, both
// operand orders (&base[off], off+base), int casts, base/sum/row locals,
// while/do/for shapes, i*width (gives imul), inline helper and the
// int-pointer-arithmetic form -- the latter only worsened allocation (ebx
// temp, swapped loop counters); none emit the copy+add form. Round 4 also
// tried: function-scope i/off, reusing a1/a2/a3/size as the counters, a
// cached rows local, unsigned casts, store-then-+=, a buffer local before the
// memset and (unsigned char)/plain a3 memset args -- all give the same
// 14-line miss or worse. Looks like a register-choice phase, not source shape.
// Bucket SCHED (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// w3 sweep: moving `field_c = 0;` after the memset (permute --loose) makes the
// row loop byte-exact (mov edi,[esi+14h]; mov edx,ecx; add edx,edi) but then
// the field_c store itself is in the wrong place (5 lines). So the loop form
// is right and the miss is a statement-numbering effect of the early stores;
// all 6 positions of the vptr store, `field_c = field_10 = 0`, size moves
// don't reproduce it.
// W5-02: a real C++ ctor on a TU-local virtual view (field_4/8/c/10 in the
// mem-init list, vptr automatic) reproduces the same bytes and the same loop
// miss; mem-init field_c(0) only + `field_10 = 0;` after the memset gives the
// exact loop but a late field_10 store (5 lines). Loop forms/origin sub-object
// ctor: no exact form.
WIP_FUNC(0x473410)
C_vt620BF8* C_vt620BF8::Init_473410(int a1, int a2, int a3)
{
    int size;
    row_width_4 = a1;
    size = a1 * a2;
    rows_8 = a2;
    origin_x_c = 0;
    origin_y_10 = 0;
    *(int*)this = 0x620BF8;
    buffer_14 = (char*)Hook_5F8F60(size);
    memset((void*)buffer_14, a3 & 0xff, size);
    row_ptrs_18 = (char**)Hook_5F8F60(rows_8 * 4);
    if (row_ptrs_18 != 0)
    {
        for (int i = 0, off = 0; i < rows_8; i++, off += row_width_4)
        {
            int addr = off;
            addr = addr + (int)buffer_14;
            row_ptrs_18[i] = (char*)addr;
        }
    }
    return this;
}

#pragma function(memset)


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x4734B0)
C_vt620BF8* C_vt620BF8::D_4734B0(int flags)
{
    Dtor_4734D0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4734D0 — destructor body: free the flat buffer and the row pointers.
MATCH_FUNC(0x4734D0)
void C_vt620BF8::Dtor_4734D0()
{
    *(int*)this = 0x620bf8;
    if (buffer_14)
        sub_5F90B0(buffer_14);
    if (row_ptrs_18)
        sub_5F90B0(row_ptrs_18);
}

// 0x473500 — fill the whole width*count buffer with the low byte of value.
#pragma intrinsic(memset)
MATCH_FUNC(0x473500)
int C_vt620BF8::Fill_473500(int value)
{
    memset(buffer_14, value & 0xff, rows_8 * row_width_4);
    return 1;
}
#pragma function(memset)

// 0x473540 — save: the four header ints, the +0x24 ceiling, then every cell.
MATCH_FUNC(0x473540)
void C_vt620BF8::Save_473540(int fd)
{
    sub_4BEBD0(fd, (char*)&row_width_4, 4);
    sub_4BEBD0(fd, (char*)&rows_8, 4);
    sub_4BEBD0(fd, (char*)&origin_x_c, 4);
    sub_4BEBD0(fd, (char*)&origin_y_10, 4);
    sub_4BEBD0(fd, (char*)&decay_max_24, 1);
    for (int y = 0; y < rows_8; y++)
        for (int x = 0; x < row_width_4; x++)
            sub_4BEBD0(fd, row_ptrs_18[y] + x, 1);
}

// 0x4735E0 — load: the counterpart of 0x473540 (cells read one byte at a time).
MATCH_FUNC(0x4735E0)
void C_vt620BF8::Load_4735E0(int fd)
{
    char c;
    sub_4BE980(fd, (char*)&row_width_4, 4);
    sub_4BE980(fd, (char*)&rows_8, 4);
    sub_4BE980(fd, (char*)&origin_x_c, 4);
    sub_4BE980(fd, (char*)&origin_y_10, 4);
    sub_4BE980(fd, (char*)&decay_max_24, 1);
    for (int y = 0; y < rows_8; y++)
        for (int x = 0; x < row_width_4; x++) {
            sub_4BE980(fd, &c, 1);
            row_ptrs_18[y][x] = c;
        }
}

// 0x473690 — index/row lookup on the +0x0c/+0x10/+0x18 fields.
MATCH_FUNC(0x473690)
int C_vt620BF8::Get_473690(int a1, int a2)
{
    int row = *(int*)((char*)this->row_ptrs_18 + 4 * (a2 - this->origin_y_10));
    int base = row - this->origin_x_c;
    return *(unsigned char*)((char*)base + a1);
}

// 0x4736C0 — bounds-checked byte store into the +0x18 row pointer array.
MATCH_FUNC(0x4736C0)
int C_vt620BF8::Set_4736C0(int a1, int a2, char a3)
{
    int x = a1 - this->origin_x_c;
    int y = a2 - this->origin_y_10;
    if (x < 0 || y < 0 || x >= this->row_width_4 || y >= this->rows_8)
        return 0;
    *(char*)(this->row_ptrs_18[y] + x) = a3;
    return 1;
}

// 0x473710 — fill the world rectangle [x1..x2]x[y1..y2] (offset by +0xC/+0x10)
// with value; 0 when either corner is outside the grid.
MATCH_FUNC(0x473710)
int C_vt620BF8::FillRect_473710(int x1, int y1, int x2, int y2, char value)
{
    x1 -= origin_x_c;
    x2 -= origin_x_c;
    y1 -= origin_y_10;
    y2 -= origin_y_10;
    if (x1 < 0 || y1 < 0 || x1 >= row_width_4 || y1 >= rows_8 ||
        x2 < 0 || y2 < 0 || x2 >= row_width_4 || y2 >= rows_8)
        return 0;
    for (int y = y1; y <= y2; y++)
        for (int x = x1; x <= x2; x++)
            row_ptrs_18[y][x] = value;
    return 1;
}

// 0x4737A0 — raise one cell by amount, capped just below the +0x24 ceiling;
// cells already at the ceiling stay. 0 when outside the grid.
MATCH_FUNC(0x4737A0)
int C_vt620BF8::Raise_4737A0(int x, int y, unsigned char amount)
{
    x -= origin_x_c;
    y -= origin_y_10;
    if (x < 0 || y < 0 || x >= row_width_4 || y >= rows_8)
        return 0;
    unsigned char* p = (unsigned char*)row_ptrs_18[y] + x;
    if (*p >= decay_max_24)
        return 1;
    int v = *p + amount;
    if (v >= decay_max_24) {
        *p = decay_max_24 - 1;
        return 1;
    }
    *p = (unsigned char)v;
    return 1;
}

// 0x473820 — clamp the world rectangle to the grid (rows clamped against the
// width too, as in 0x4739A0), then raise every cell below the +0x24 ceiling
// by value, capped just below it.
MATCH_FUNC(0x473820)
int C_vt620BF8::FillRectAt_473820(int x1, int y1, int x2, int y2, int value)
{
    x1 -= origin_x_c;
    x2 -= origin_x_c;
    y1 -= origin_y_10;
    y2 -= origin_y_10;
    if (x1 < 0)
        x1 = 0;
    else if (x1 >= row_width_4)
        x1 = row_width_4 - 1;
    if (y1 < 0)
        y1 = 0;
    else if (y1 >= row_width_4)
        y1 = row_width_4 - 1;
    if (x2 < 0)
        x2 = 0;
    else if (x2 >= row_width_4)
        x2 = row_width_4 - 1;
    if (y2 < 0)
        y2 = 0;
    else if (y2 >= row_width_4)
        y2 = row_width_4 - 1;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            if ((unsigned char)row_ptrs_18[y][x] < decay_max_24) {
                int v = (unsigned char)row_ptrs_18[y][x] + (unsigned char)value;
                if (v >= decay_max_24)
                    row_ptrs_18[y][x] = decay_max_24 - 1;
                else
                    row_ptrs_18[y][x] = (char)v;
            }
        }
    }
    return 1;
}

// 0x473930 — lower one cell below the +0x24 ceiling by amount, saturating at
// 0. 0 when outside the grid.
MATCH_FUNC(0x473930)
int C_vt620BF8::Lower_473930(int x, int y, unsigned char amount)
{
    x -= origin_x_c;
    y -= origin_y_10;
    if (x < 0 || y < 0 || x >= row_width_4 || y >= rows_8)
        return 0;
    unsigned char* p = (unsigned char*)row_ptrs_18[y] + x;
    if (*p >= decay_max_24)
        return 1;
    int d = *p - amount;
    *p = (unsigned char)(d < 0 ? 0 : d);
    return 1;
}

// 0x4739A0 — clamp the world rectangle to the grid (the original clamps the
// rows against the width too), then lower every cell below the +0x24 ceiling
// by amount, saturating at 0.
MATCH_FUNC(0x4739A0)
int C_vt620BF8::Decay_4739A0(int x1, int y1, int x2, int y2, unsigned char amount)
{
    x1 -= origin_x_c;
    x2 -= origin_x_c;
    y1 -= origin_y_10;
    y2 -= origin_y_10;
    if (x1 < 0)
        x1 = 0;
    else if (x1 >= row_width_4)
        x1 = row_width_4 - 1;
    if (y1 < 0)
        y1 = 0;
    else if (y1 >= row_width_4)
        y1 = row_width_4 - 1;
    if (x2 < 0)
        x2 = 0;
    else if (x2 >= row_width_4)
        x2 = row_width_4 - 1;
    if (y2 < 0)
        y2 = 0;
    else if (y2 >= row_width_4)
        y2 = row_width_4 - 1;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            if ((unsigned char)row_ptrs_18[y][x] < decay_max_24) {
                int d = (unsigned char)row_ptrs_18[y][x] - amount;
                row_ptrs_18[y][x] = (char)(d < 0 ? 0 : d);
            }
        }
    }
    return 1;
}

// 0x473AA0 — set the +0x24 decay ceiling when the value is positive.
MATCH_FUNC(0x473AA0)
void C_vt620BF8::Set_473AA0(unsigned char value)
{
    if (value > 0)
        decay_max_24 = value;
}

// 0x473AB0 — largest cell value over the whole width*count buffer.
MATCH_FUNC(0x473AB0)
int C_vt620BF8::Max_473AB0()
{
    int n = rows_8 * row_width_4;
    int best = (unsigned char)buffer_14[0];
    for (int i = 0; i < n; i++) {
        int v = (unsigned char)buffer_14[i];
        if (v > best)
            best = v;
    }
    return best;
}

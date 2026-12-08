#include "C_vt620BF8.hpp"

#pragma intrinsic(memset)

extern int Hook_5F8F60(int size);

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
WIP_FUNC(0x473410)
C_vt620BF8* C_vt620BF8::Init_473410(int a1, int a2, int a3)
{
    int size;
    field_4 = a1;
    size = a1 * a2;
    field_8 = a2;
    field_c = 0;
    field_10 = 0;
    *(int*)this = 0x620BF8;
    field_14 = (char*)Hook_5F8F60(size);
    memset((void*)field_14, a3 & 0xff, size);
    field_18 = (char**)Hook_5F8F60(field_8 * 4);
    if (field_18 != 0)
    {
        for (int i = 0, off = 0; i < field_8; i++, off += field_4)
        {
            int addr = off;
            addr = addr + (int)field_14;
            field_18[i] = (char*)addr;
        }
    }
    return this;
}

#pragma function(memset)


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4734d0 {
public:
    void Other_4734d0();
};
class Sd4734B0 {
public:
    Sd4734B0* D_4734B0(int flags);
};
MATCH_FUNC(0x4734B0)
Sd4734B0* Sd4734B0::D_4734B0(int flags)
{
    ((Td4734d0*)this)->Other_4734d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x473500 — fill the whole width*count buffer with the low byte of value.
#pragma intrinsic(memset)
MATCH_FUNC(0x473500)
int C_vt620BF8::Fill_473500(int value)
{
    memset(field_14, value & 0xff, field_8 * field_4);
    return 1;
}
#pragma function(memset)

// 0x473690 — index/row lookup on the +0x0c/+0x10/+0x18 fields.
class Sc473690 {
public:
    char pad_00[0xc];
    int field_0c;                 // +0x0C
    int field_10;                 // +0x10
    char pad_14[4];
    int* field_18;                // +0x18
    int Get_473690(int a1, int a2);
};
MATCH_FUNC(0x473690)
int Sc473690::Get_473690(int a1, int a2)
{
    int row = *(int*)((char*)this->field_18 + 4 * (a2 - this->field_10));
    int base = row - this->field_0c;
    return *(unsigned char*)((char*)base + a1);
}

// 0x4736C0 — bounds-checked byte store into the +0x18 row pointer array.
class Sc4736C0 {
public:
    char pad_00[4];
    int field_04;                 // +0x04
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C
    int field_10;                 // +0x10
    char pad_14[4];
    int* field_18;                // +0x18
    int Set_4736C0(int a1, int a2, char a3);
};
MATCH_FUNC(0x4736C0)
int Sc4736C0::Set_4736C0(int a1, int a2, char a3)
{
    int x = a1 - this->field_0c;
    int y = a2 - this->field_10;
    if (x < 0 || y < 0 || x >= this->field_04 || y >= this->field_08)
        return 0;
    *(char*)(this->field_18[y] + x) = a3;
    return 1;
}

// 0x473710 — fill the world rectangle [x1..x2]x[y1..y2] (offset by +0xC/+0x10)
// with value; 0 when either corner is outside the grid.
MATCH_FUNC(0x473710)
int C_vt620BF8::FillRect_473710(int x1, int y1, int x2, int y2, char value)
{
    x1 -= field_c;
    x2 -= field_c;
    y1 -= field_10;
    y2 -= field_10;
    if (x1 < 0 || y1 < 0 || x1 >= field_4 || y1 >= field_8 ||
        x2 < 0 || y2 < 0 || x2 >= field_4 || y2 >= field_8)
        return 0;
    for (int y = y1; y <= y2; y++)
        for (int x = x1; x <= x2; x++)
            field_18[y][x] = value;
    return 1;
}

// 0x4739A0 — clamp the world rectangle to the grid (the original clamps the
// rows against the width too), then lower every cell below the +0x24 ceiling
// by amount, saturating at 0.
MATCH_FUNC(0x4739A0)
int C_vt620BF8::Decay_4739A0(int x1, int y1, int x2, int y2, unsigned char amount)
{
    x1 -= field_c;
    x2 -= field_c;
    y1 -= field_10;
    y2 -= field_10;
    if (x1 < 0)
        x1 = 0;
    else if (x1 >= field_4)
        x1 = field_4 - 1;
    if (y1 < 0)
        y1 = 0;
    else if (y1 >= field_4)
        y1 = field_4 - 1;
    if (x2 < 0)
        x2 = 0;
    else if (x2 >= field_4)
        x2 = field_4 - 1;
    if (y2 < 0)
        y2 = 0;
    else if (y2 >= field_4)
        y2 = field_4 - 1;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            if ((unsigned char)field_18[y][x] < field_24) {
                int d = (unsigned char)field_18[y][x] - amount;
                field_18[y][x] = (char)(d < 0 ? 0 : d);
            }
        }
    }
    return 1;
}

// 0x473AA0 — set the +0x24 decay ceiling when the value is positive.
class S473AA0 {
public:
    char pad_00[0x24];
    unsigned char field_24;
    void Set_473AA0(unsigned char value);
};
MATCH_FUNC(0x473AA0)
void S473AA0::Set_473AA0(unsigned char value)
{
    if (value > 0)
        field_24 = value;
}

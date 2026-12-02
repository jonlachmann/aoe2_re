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
extern int __cdecl sub_5F90B0(int a1);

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
        sub_5F90B0((int)this);
    return this;
}

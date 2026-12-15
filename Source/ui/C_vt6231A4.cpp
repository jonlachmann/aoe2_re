// C_vt6231A4 — panel class with vtable 0x6231A4 (61 slots): deleting dtor
// 0x4B9E40 (slot 0) and dtor body 0x4B9E60 (reinstalls the vtable, then the
// base dtor 0x4B9D70 in ui/C_vt6230B0.cpp's run).
#include "Function.hpp"
#include "C_vt6231A4.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4b9e60 {
public:
    void Other_4b9e60();
};
MATCH_FUNC(0x4B9E40)
C_vt6231A4* C_vt6231A4::D_4B9E40(int flags)
{
    ((Td4b9e60*)this)->Other_4b9e60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4B9E60 — install the vtable at 0x6231A4 and forward to 0x4B9D70.
#include "ui/S4B88A0.hpp"   // S4B88A0 / T4B88A0 / S4B9D70 / T4B9D70
MATCH_FUNC(0x4B9E60)
void C_vt6231A4::Dtor_4B9E60()
{
    *(void**)this = (void*)0x6231A4;
    ((T4B9D70*)this)->Other_4B9D70();
}

// 0x4B9EF0 — slot +0x0C: the base rectangle layout 0x4B8910, then pin the
// +0x168..+0x180 x range and the +0x138..+0x140 block to the new left/width
// and refresh through 0x4B8A80.
MATCH_FUNC(0x4B9EF0)
void C_vt6231A4::SetPos_4B9EF0(int a1, int a2, int a3, int a4)
{
    Layout_4B8910(a1, a2, a3, a4);
    field_168 = x_0c;
    field_170 = x_0c;
    int r = width_14 + x_0c - 1;
    field_178 = r;
    field_180 = r;
    field_13c = x_0c + 1;
    field_140 = r - height_18 + 2;
    field_138 = x_0c + 1;
    FixPictureRects_4B8A80();
}

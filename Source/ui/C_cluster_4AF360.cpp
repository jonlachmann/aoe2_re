#include "C_cluster_4AF360.hpp"

MATCH_FUNC(0x4AF360)
void C_cluster_4AF360::M_4AF360(int a1, int a2, int a3, int a4, int a5, int a6)
{
    field_194 = a3;
    field_198 = a4;
    field_19c = a5;
    field_190 = a6;
    M_4AF4D0(0, a1, a2);
}

extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);

// 0x499C40 — replace a heap string: free the existing pointer, then allocate
// strlen(source)+1 and inline-copy the source into it.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);

// 0x4AF400 — reset the +0x148/+0x204 fields, dispatch slot +0xF4 with 0,
// release and clear +0x208, then when the short argument is non-zero allocate
// a +0x208 array through 0x5F8FF0(count, 4), record the +0x20C length and copy
// the argument words into it.
// S4AF400: ui/C_cluster_4AF360.hpp

extern void __cdecl Free_5F90B0(void* p);


#include "ui/C_pnl_btn_views.hpp"   // S4AF4B0 / S4AF3E0 / S4AF3A0 / S4AF2E0 / S4AF7D0

// sub_4AF490 (VA 0x4AF490) - member: field_148 = 3, then the word arg at +0x200.
class S4AF490 {
public:
    char pad_00[0x148];
    int field_148;
    char pad_14c[0x200 - 0x14c];
    short field_200;
    void M_4AF490(short v);
};

// 0x4AF3E0 — store two arguments then vtable call with constant one.

// 0x4AF3A0 — six-argument orchestrator on the shared 0x4AFxxx object: sets
// the +0x1EC/+0x1F0 pair, then the +0x1A4 indexed entry, then the
// +0x1F4/+0x1F44/+0x1F48 triple.

MATCH_FUNC(0x4AF3A0)
void S4AF3A0::M_4AF3A0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    M_4AF3E0(a5, a6);
    M_4AF510(0, a1);
    M_4AF7D0(a2, a3, a4);
}
MATCH_FUNC(0x4AF3E0)
void S4AF3E0::M_4AF3E0(int a1, int a2)
{
    this->field_1ec = a1;
    this->field_1f0 = a2;
    ((VT4AF3E0*)*(void**)this)->slot_20(1);
}

MATCH_FUNC(0x4AF490)
void S4AF490::M_4AF490(short v)
{
    field_148 = 3;
    field_200 = v;
}
MATCH_FUNC(0x4AF4B0)
void S4AF4B0::Set_4AF4B0(short index, int a, int b)
{
    *(int*)((char*)this + 0xf8 + index * 4) = a;
    *(int*)((char*)this + 0x11c + index * 4) = b;
}

MATCH_FUNC(0x4AF400)
void S4AF400::M_4AF400(int* a1, short a2)
{
    field_148 = 2;
    field_204 = 0;
    slot_061(0);
    if (field_208)
    {
        Free_5F90B0(field_208);
        field_208 = 0;
    }
    if (a2)
    {
        field_20c = a2;
        field_208 = (int*)sub_5F8FF0(a2, 4);
        for (short i = 0; i < a2; i++)
            field_208[i] = a1[i];
    }
}

MATCH_FUNC(0x4AF4D0)
void C_cluster_4AF360::M_4AF4D0(short index, int value, short flag)
{
    if (array_158[index] != value || array_17c[index] != flag) {
        array_158[index] = value;
        array_17c[index] = flag;
        Vt_20(1);
    }
}

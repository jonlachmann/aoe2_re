#include "C_vt62388C.hpp"
#include "C_cluster_4BF6B0.hpp"
#include "matched_mem.h"

extern void __cdecl sub_5F90B0(void* p);

class T4BF1C0_62388C {
public:
    void Init_4BF1C0(int a1, int a2, int a3);
};

// The +0x0C target object's 481BA0/47E630 drawing methods (thiscall, ecx set
// by the caller).
class T4C3090World {
public:
    void M_481BA0(int a1, int a2, int a3, int a4, unsigned short a5,
                  unsigned short a6, char a7, int a8, int a9);
    void M_47E630(int a1, int a2, int a3, int a4, char a5);
};

// 0x4C3030 — vtable-0x62388C constructor: base init 4BF1C0(a1,a2,1), then
// copy the 0x50E-dword block a3 into +0x38 (a null a3 clears the +0x1454 int
// and +0x1458 byte instead), +0x24 = 1.0f, literal vtable store.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4C3030)
C_vt62388C* C_vt62388C::Init_4C3030(int a1, int a2, void* a3)
{
    ((T4BF1C0_62388C*)this)->Init_4BF1C0(a1, a2, 1);
    *(int*)((char*)this) = 0x62388c;
    *(float*)((char*)this + 0x24) = 1.0f;
    if (a3 != 0)
        memcpy((char*)this + 0x38, a3, 0x1438);
    else
    {
        *(int*)((char*)this + 0x1454) = 0;
        *(unsigned char*)((char*)this + 0x1458) = 0;
    }
    return this;
}
#pragma function(memcpy)

// 0x4C3090 — reset the +0x38 raster block (4BF840), clear the +0x28 surface to
// 0xFEFEFEFE using width*height, draw it through the +0x0C object's 481BA0
// (9 args, thistle-ish) and 47E630 (5 args) passes, run 4C33C0, return 1.
#pragma intrinsic(memset)
MATCH_FUNC(0x4C3090)
char C_vt62388C::M_4C3090()
{
    ((C_cluster_4BF6B0*)this)->ClearLinks_4BF840();
    int n = width_14 * height_18;
    memset(buf_28, 0xfefefefe, n);
    ((T4C3090World*)obj_0c)->M_481BA0(0, 0, 0, 0, width_14 - 1, height_18 - 1,
                                      f1458, 1, 0);
    M_4C33C0();
    ((T4C3090World*)obj_0c)->M_47E630(0, 0, width_14, height_18, f1458);
    return 1;
}
#pragma function(memset)

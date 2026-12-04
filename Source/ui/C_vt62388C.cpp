#include "C_vt62388C.hpp"
#include "matched_mem.h"

extern void __cdecl sub_5F90B0(void* p);

class T4BF1C0_62388C {
public:
    void Init_4BF1C0(int a1, int a2, int a3);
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

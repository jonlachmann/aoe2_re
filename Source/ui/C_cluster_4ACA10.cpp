#include "C_vt622368.hpp"
#include "C_cluster_4ACA10.hpp"
#include "ui/S4ACB60.hpp"      // player owner-link view (4ACB60)
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"
#include <string.h>

extern "C" void* sub_5F8FF0(unsigned int a1, int a2);   // calloc-style allocator
extern "C" void sub_5F90B0(void* p);                     // free

#ifdef MATCHED_NATIVE
#define INT3_4AF060() __builtin_trap()
#else
#define INT3_4AF060() __asm int 3
#endif

// 0x4AEF90 — append (a, b), doubling the calloc'd array when full; int3 on
// count > capacity or capacity > 65000.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4AEF90)
void S4AF060Vec::Add_4AEF90(int a, int b)
{
    if (count_04 >= cap_00) {
        if (count_04 > cap_00)
            INT3_4AF060();
        if (cap_00 > 65000)
            INT3_4AF060();
        S4AF060Pair* p = (S4AF060Pair*)sub_5F8FF0(cap_00 * 2, 8);
        memcpy(p, data_10, cap_00 * 8);
        sub_5F90B0(data_10);
        data_10 = p;
        cap_00 *= 2;
    }
    data_10[count_04].a = a;
    data_10[count_04].b = b;
    count_04++;
    total_08++;
}
#pragma function(memcpy)

// 0x4AF020 — clear; when flagged, also shrink back to 8 entries.
MATCH_FUNC(0x4AF020)
void S4AF060Vec::Reset_4AF020()
{
    count_04 = 0;
    total_08 = 0;
    if (dirty_0c) {
        sub_5F90B0(data_10);
        cap_00 = 8;
        data_10 = (S4AF060Pair*)sub_5F8FF0(8, 8);
        dirty_0c = 0;
    }
}

// 0x4AF060 — constructor body: n entries (int3 when n < 100).
MATCH_FUNC(0x4AF060)
S4AF060Vec* S4AF060Vec::Init_4AF060(int n)
{
    if (n < 100)
        INT3_4AF060();
    data_10 = (S4AF060Pair*)sub_5F8FF0(n, 8);
    cap_00 = n;
    count_04 = 0;
    total_08 = 0;
    dirty_0c = 0;
    return this;
}

// 0x4AF0A0 — return the dword at +0x10 through the helper, or zero.
// Slot accessors 0x4AF0A0/0x4AF0B0/0x4AF0D0 read the S4AF060Vec layout
// (+0x04 count, +0x08 total, +0x10 data); 0x4AF0A0 frees data_10.
extern int __cdecl sub_5F90B0(int a1);
#pragma optimize("s", on)
MATCH_FUNC(0x4AF0A0)
int S4AF060Vec::Free_4AF0A0()
{
    int result = *(int*)&data_10;
    if (result)
        result = sub_5F90B0(result);
    return result;
}
#pragma optimize("", on)

// 0x4AF0B0 — hand out the data pointer and the count.
MATCH_FUNC(0x4AF0B0)
void S4AF060Vec::Get_4AF0B0(S4AF060Pair** a, int* b)
{
    *a = data_10;
    *b = count_04;
}

MATCH_FUNC(0x4AF0D0)
int S4AF060Vec::Take_4AF0D0()
{
    int v = total_08;
    total_08 = 0;
    return v;
}

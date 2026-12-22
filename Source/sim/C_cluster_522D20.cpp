#include "C_cluster_522D20.hpp"

extern void* __cdecl sub_5F8F80(int size);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void __cdecl Free_5F90B0(void* p);

// 0x522D20 — grow capacity when full, then record size, allocation and totals.
MATCH_FUNC(0x522D20)
void C_cluster_522D20::Grow_522D20(int a1)
{
    if (field_8 == field_c)
        this->Hook_5DC590(field_8 + 4);
    int idx = field_8;
    int* sizes = field_4;
    field_8 = idx + 1;
    int size = field_28 * a1;
    sizes[idx] = a1;
    field_0[idx] = (int)sub_5F8F80(size);
    field_34++;
    field_1c += a1;
    field_20 += a1;
    if (field_14 == -1) {
        field_14 = idx;
        field_18 = 0;
    }
}

extern char g_772214;
extern char g_772215;
extern int g_772218;

// 0x522D90 — pop the next record pointer. Empty queue first appends one via
// 0x522D20(field_24); a +0x10 head node is unlinked and returned; otherwise
// the +0x14/+0x18 bucket entry is taken (stride 0x10), the queue count drops,
// and the bucket rolls over when the size array marks its end.
// The overrun check is a bare 0xCC (int3) with fall-through, which VC6 only
// emits for `__asm int 3`; every C stand-in shifts the bucket path's registers.
MATCH_FUNC(0x522D90)
void* C_cluster_522D20::Pop_522D90()
{
    if (field_20 == 0)
        Grow_522D20(field_24);

    if (field_10 != 0)
    {
        int* node = (int*)(size_t)field_10;
        field_10 = *node;
        --field_20;
        return node;
    }

    int idx = field_14;
    int n = field_18;
    int* entry = (int*)(field_0[idx] + n * 0x10);
    --field_20;
    ++field_18;
    if (field_18 == field_4[idx])
    {
        field_14 = ++idx;
        field_18 = 0;
        if (idx == field_8)
        {
            field_14 = -1;
            if (field_20 > 0)
            {
#ifdef MATCHED_NATIVE
                __builtin_trap();
#else
                __asm int 3       // bare 0xCC assert with fall-through
#endif
            }
        }
    }
    return entry;
}

// Comm-object (C_global_66451C) row-table bodies; the class-map cluster
// "C_cluster_42AEE0" is the same object (0x425750 calls 0x42AE50 on itself).
#include "C_global_66451C.hpp"

extern void __cdecl Free_5F90B0(void* p);



// 0x42AF40 — count occupied 56-byte records under the +0x1DD8 base pointer.
MATCH_FUNC(0x42AF40)
int C_global_66451C::Count_42AF40()
{
    int result = 0;
    int* v2 = &rows_1DD8->field_4;
    int v3 = 502;
    do {
        if (*v2)
            ++result;
        v2 += 14;
        --v3;
    } while (v3);
    return result;
}

MATCH_FUNC(0x42AF60)
void C_global_66451C::M_42AF60(int arg)
{
    for (int k = 0; k < 0x1f6; k++)
        rows_1DD8[k].slot_10[arg] = 0;
}

// 0x42AE50 — release the 0x1F5 records in the +0x1DDC 0x18-stride array and
// the 0x1F5 rows in the +0x1DD8 0x38-stride array: free each head pointer and
// zero the head fields; the wide rows also clear their +0x10 0x28-byte tail.
// One shared unsigned counter for both loops: separate per-loop counters make
// VC6 compute the second row pointer as `mov esi,ebx; add esi,edx`.
MATCH_FUNC(0x42AE50)
void C_global_66451C::M_42AE50()
{
    unsigned int i;
    for (i = 0; i < 0x1F5; i++)
    {
        R42AE50Row18* e = rows_1DDC + i;
        if (e->field_0 != 0)
            Free_5F90B0((void*)e->field_0);
        e->field_0 = 0;
        e->field_4 = 0;
        e->field_8 = 0;
        e->field_c = 0;
        e->field_10 = 0;
    }
    for (i = 0; i < 0x1F5; i++)
    {
        S42AF60Row* e = rows_1DD8 + i;
        e->field_0 = 0;
        if (e->field_8 != 0)
            Free_5F90B0((void*)e->field_8);
        e->field_8 = 0;
        e->field_4 = 0;
        e->field_c = 0;
        for (int k = 0; k < 10; k++)
            e->slot_10[k] = 0;
    }
}

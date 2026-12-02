#include "C_cluster_42AEE0.hpp"

extern void __cdecl Free_5F90B0(void* p);



// 0x42AF40 — count occupied 56-byte records under a base pointer.
class S42AF40 {
public:
    char pad_00[0x1dd8];
    int table;                   // 0x1dd8

    int Count_42AF40();
};

MATCH_FUNC(0x42AF40)
int S42AF40::Count_42AF40()
{
    int result = 0;
    int* v2 = (int*)(*(int*)((char*)this + 0x1dd8) + 4);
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
void C_cluster_42AEE0::M_42AF60(int arg)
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
void C_cluster_42AEE0::M_42AE50()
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

// C_cluster_436E30 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x436E60 — free __cdecl call with a zero argument.
extern int __stdcall sub_436E70(int a1);
MATCH_FUNC(0x436E60)
int __cdecl sub_436E60()
{
    return sub_436E70(0);
}

// 0x436E70 — realloc storage: allocate n 0x10-byte entries and n bytes of the
// block array, copy the live count entries from the old pointers, free the old
// arrays, then store the new capacity/pointers.
extern void* __cdecl sub_5F8F60(int n);  // operator new
extern void __cdecl sub_5F90B0(void* p);  // operator delete
class C_cluster_436E30 {
public:
    void* field_0;                // +0x00
    int cap_4;                    // +0x04
    int count_8;                  // +0x08
    void* ents_c;                 // +0x0C, entries (0x10 bytes each)
    void* block_10;               // +0x10, per-entry block bytes
    C_cluster_436E30* Init_436E30(int a1);
    void Grow_436E70(int n);
};
MATCH_FUNC(0x436E30)
C_cluster_436E30* C_cluster_436E30::Init_436E30(int a1)
{
    field_0 = (void*)a1;
    count_8 = 0;
    cap_4 = 0;
    ents_c = 0;
    block_10 = 0;
    Grow_436E70(0x100);
    return this;
}
// WIP: logic/offsets/calls decode; 160 vs 155 bytes. Only frame-slot and late
// `push edi` placement differ: original keeps the block pointer at [esp+0xc],
// loads count into ecx at [ebx+8] before `add esp,8`, and pushes edi at 0x38
// (inside the copy block); ours stores the block pointer at [esp+0x14]/loads
// edi from [esp+0x10] and pushes edi at 0x3d. Tried unconditional memcpy (the
// extra null guards were 21 bytes, now gone) and swapping the two local
// declarations; VC6 keeps ours' slots/early-ish edi.
WIP_FUNC(0x436E70)
void C_cluster_436E30::Grow_436E70(int n)
{
    void* block = 0;
    void* ents = 0;
    if (n > 0)
    {
        ents = sub_5F8F60(n * 0x10);
        block = sub_5F8F60(n);
        int cnt = count_8;
        if (cnt > 0)
        {
            memcpy(ents, ents_c, cnt * 0x10);
            memcpy(block, block_10, cnt);
        }
    }
    if (ents_c)
        sub_5F90B0(ents_c);
    if (block_10)
        sub_5F90B0(block_10);
    cap_4 = n;
    ents_c = ents;
    block_10 = block;
}

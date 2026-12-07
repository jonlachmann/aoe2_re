// C_cluster_436E30 — bodies moved out of free_game.cpp / the C_vt61E328 probe
// TU by owner evidence (class map or same-class address neighbours).
#include "Function.hpp"
#include "matched_mem.h"
#include "game/C_cluster_436E30.hpp"


// 0x436E30 — init: adopt the owner pointer, clear capacity/count/storage and
// grow to 0x100 entries.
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

// 0x436E60 — free __cdecl call growing a null list with a zero count.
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
    ents_c = (S437030Ent*)ents;
    block_10 = (unsigned char*)block;
}

// 0x436F10 — append `o` (grow by 0x100 when full); objects at least the
// 0x61C598 size use the 2x2 block.
MATCH_FUNC(0x436F10)
void C_cluster_436E30::Add_436F10(C_vt61E328* o)
{
    if (count_8 >= cap_4)
        Grow_436E70(cap_4 + 0x100);
    ents_c[count_8].obj = o;
    ents_c[count_8].x = (int)o->x_38;
    ents_c[count_8].y = (int)o->y_3c;
    ents_c[count_8].bits = o->vis_15c;
    int big;
    if (((S436E30Type*)o->field_08)->size_34 >= g_61c598)
        big = 1;
    else
        big = 0;
    block_10[count_8] = (unsigned char)big;
    count_8++;
}

// 0x436FC0 — remove `o`, moving the last entry into its place.
MATCH_FUNC(0x436FC0)
void C_cluster_436E30::Remove_436FC0(C_vt61E328* o)
{
    int i = -1;
    for (int k = 0; k < count_8; k++)
        if (ents_c[k].obj == o)
        {
            i = k;
            break;
        }
    if (i < 0)
        return;
    count_8--;
    if (i < count_8)
    {
        ents_c[i] = ents_c[count_8];
        block_10[i] = block_10[count_8];
    }
}

// 0x437030 — per-entry refresh: re-read the visibility bits of its tile (the
// 2x2 block ending at it when its flag byte is set) and, when they changed,
// move the object in the occupancy grid and store the bits in the entry and
// the object's +0x15C.
MATCH_FUNC(0x437030)
void C_cluster_436E30::Refresh_437030()
{
#ifndef MATCHED_NATIVE
    S437030Ent* e = ents_c;
    for (int i = 0; i < count_8; i++, e++) {
        unsigned int bits;
        if (block_10[i]) {
            bits = g_77227c[e->y - 1][e->x - 1] | g_77227c[e->y - 1][e->x]
                 | g_77227c[e->y][e->x - 1] | g_77227c[e->y][e->x];
        } else {
            bits = g_77227c[e->y][e->x];
        }
        if (bits != e->bits) {
            C_vt61E328* o = e->obj;
            g_772278->M_5DCEF0(o->field_04, ((T436E30Owner*)o->owner_0c)->id_9c, e->x, e->y,
                               o->field_161, ((S436E30Type*)o->field_08)->w_16,
                               e->bits, bits, o->field_138);
            e->bits = bits;
            o->vis_15c = bits;
        }
    }
#endif
}

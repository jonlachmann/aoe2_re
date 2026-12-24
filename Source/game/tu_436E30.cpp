// C_cluster_436E30 — bodies moved out of free_game.cpp / the RGE_Combat_Object probe
// TU by owner evidence (class map or same-class address neighbours).
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "matched_mem.h"
#include "game/C_cluster_436E30.hpp"
#include "globals.hpp"


// 0x436E30 — init: adopt the owner pointer, clear capacity/count/storage and
// grow to 0x100 entries.
MATCH_FUNC(0x436E30)
C_cluster_436E30* C_cluster_436E30::Init_436E30(PTRINT a1)
{
    field_0 = (void*)a1;
    count_8 = 0;
    cap_4 = 0;
    ents_c = 0;
    block_10 = 0;
    Grow_436E70(0x100);
    return this;
}

// 0x436E60 — free both arrays (grow to 0 entries).
MATCH_FUNC(0x436E60)
void C_cluster_436E30::Clear_436E60()
{
    Grow_436E70(0);
}

// 0x436E70 — realloc storage: allocate n 0x10-byte entries and n bytes of the
// block array, copy the live count entries from the old pointers, free the old
// arrays, then store the new capacity/pointers.
// count_8 is re-read for the second copy (the first memcpy may alias it).
MATCH_FUNC(0x436E70)
void C_cluster_436E30::Grow_436E70(PTRINT n)
{
    void* ents = 0;
    void* block = 0;
    if (n > 0)
    {
        ents = new_5F8F60(n * 0x10);
        block = new_5F8F60(n);
        if (count_8 > 0)
        {
            memcpy(ents, ents_c, count_8 * 0x10);
            memcpy(block, block_10, count_8);
        }
    }
    if (ents_c)
        free_5F90B0(ents_c);
    if (block_10)
        free_5F90B0(block_10);
    cap_4 = n;
    ents_c = (S437030Ent*)ents;
    block_10 = (unsigned char*)block;
}

// 0x436F10 — append `o` (grow by 0x100 when full); objects at least the
// 0x61C598 size use the 2x2 block.
MATCH_FUNC(0x436F10)
void C_cluster_436E30::Add_436F10(RGE_Combat_Object* o)
{
    if (count_8 >= cap_4)
        Grow_436E70(cap_4 + 0x100);
    ents_c[count_8].obj = o;
    ents_c[count_8].x = (int)o->world_x_38;
    ents_c[count_8].y = (int)o->world_y_3c;
    ents_c[count_8].bits = o->vis_15c;
    int big;
    if (((RGE_Master_Static_Object*)o->master_08)->radius_x_34 >= g_flt_1_61c598)
        big = 1;
    else
        big = 0;
    block_10[count_8] = (unsigned char)big;
    count_8++;
}

// 0x436FC0 — remove `o`, moving the last entry into its place.
MATCH_FUNC(0x436FC0)
void C_cluster_436E30::Remove_436FC0(RGE_Combat_Object* o)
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
    S437030Ent* e = ents_c;
    for (int i = 0; i < count_8; i++, e++) {
        unsigned int bits;
#ifdef MATCHED_NATIVE
        // On map row 0 the exe reads row -1, which is the grid object's own memory (the pointer
        // before the row table). Row 0 has no row above it: leave it out.
        if (block_10[i] && e->y <= 0) {
            bits = g_vis_rows_77227c[0][e->x] | (e->x > 0 ? g_vis_rows_77227c[0][e->x - 1] : 0);
        } else
#endif
        if (block_10[i]) {
            bits = g_vis_rows_77227c[e->y - 1][e->x - 1] | g_vis_rows_77227c[e->y - 1][e->x]
                 | g_vis_rows_77227c[e->y][e->x - 1] | g_vis_rows_77227c[e->y][e->x];
        } else {
            bits = g_vis_rows_77227c[e->y][e->x];
        }
        if (bits != e->bits) {
            RGE_Combat_Object* o = e->obj;
            g_occ_grid_772278->Update_5DCEF0(o->id_04, o->owner_0c->player_id, e->x, e->y,
                               o->field_161, ((RGE_Master_Static_Object*)o->master_08)->cls_16,
                               e->bits, bits, o->sprites_138);
            e->bits = bits;
            o->vis_15c = bits;
        }
    }
}

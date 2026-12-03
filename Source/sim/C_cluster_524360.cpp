#include "sim/C_cluster_524360.hpp"
#include "engine-late/C_vt62D238.hpp"
#include <string.h>

// Guest-allocated (world +0x10C object): bodies are guest-only.

#pragma intrinsic(memset)

// 0x524360 — constructor: bind the world clock, empty lists and buckets.
MATCH_FUNC(0x524360)
C_cluster_524360* C_cluster_524360::Init_524360(C_vt62D238* w)
{
#ifndef MATCHED_NATIVE
    world_100 = w;
    time_104 = w->world_time_10;
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
    memset(slots_0c, 0, sizeof(slots_0c));
    slot_fc = 0;
    field_108 = 0;
#endif
    return this;
}

// 0x5243D0 — grow the free list: a zeroed 0x1A94 block of 100 0x44-byte
// nodes, chained through its +0x1A90 word onto +0x00; each node is pushed on
// the +0x04 list through its +0x30 link.
struct T5243D0Node {
    char pad_00[0x30];
    T524Node* link_30;            // +0x30 free-list link
    char pad_34[0x44 - 0x34];
};
struct T5243D0Block {
    T5243D0Node nodes[100];       // +0x0000
    T524Node* next_1a90;          // +0x1A90 previous block
};
MATCH_FUNC(0x5243D0)
void C_cluster_524360::Grow_5243D0()
{
#ifndef MATCHED_NATIVE
    T5243D0Block* b = (T5243D0Block*)operator new(sizeof(T5243D0Block));
    memset(b, 0, sizeof(T5243D0Block));
    b->next_1a90 = field_00;
    field_00 = (T524Node*)b;
    for (int i = 0; i < 100; i++) {
        ((T5243D0Block*)field_00)->nodes[i].link_30 = field_04;
        field_04 = (T524Node*)&((T5243D0Block*)field_00)->nodes[i];
    }
#endif
}

// 0x5248F0 — for each whole second elapsed: count down the current bucket's
// entries, removing the expired ones, and advance the bucket.
MATCH_FUNC(0x5248F0)
void C_cluster_524360::Tick_5248F0()
{
#ifndef MATCHED_NATIVE
    while (world_100->world_time_10 - time_104 > 1000) {
        T524Node** pp = &slots_0c[slot_fc];
        while (*pp) {
            if ((*pp)->count_10 <= 0) {
                (*pp)->slot_18 = -1;
                Remove_5246F0(*pp);
                *pp = (*pp)->next_38;
            } else {
                (*pp)->count_10--;
                pp = &(*pp)->next_38;
            }
        }
        slot_fc++;
        if (slot_fc >= 60)
            slot_fc -= 60;
        time_104 += 1000;
    }
#endif
}

// 0x5249A0 — resync to the world clock and remove every entry.
MATCH_FUNC(0x5249A0)
void C_cluster_524360::Clear_5249A0()
{
#ifndef MATCHED_NATIVE
    time_104 = world_100->world_time_10;
    while (field_08)
        Remove_5246F0(field_08);
    memset(slots_0c, 0, sizeof(slots_0c));
#endif
}

// 0x524F30 — play an entry's sound (flag 8) panned/attenuated by its map
// position relative to the view: pan from the screen x offset, volume from
// the depth and the off-screen distance; inaudible below -5000.
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "sim/C_cluster_525610.hpp"
extern float g_626f8c;
struct View524F30 { char pad_00[0x98]; float x_98; float y_9c; float scale_a0; };
struct Cfg524F30 { char pad_00[0x2c]; int tile_div_2c; };
MATCH_FUNC(0x524F30)
void C_cluster_524360::Play_524F30(T524Node* n)
{
#ifndef MATCHED_NATIVE
    if ((n->flags_40 & 8) == 8) {
        View524F30* v = (View524F30*)world_100;
        float vx = v->x_98;
        float dx = n->x_1c - vx;
        float vy = v->y_9c;
        float dy = n->y_20 - vy;
        int pan = (int)((dy + dx) * v->scale_a0);
        int d = (int)(n->field_04 * g_626f8c / ((Cfg524F30*)g_6645c4->field_68)->tile_div_2c + (dy - dx) * v->scale_a0);
        int c;
        if (d > 0)
            c = 1000 - d;
        else
            c = d + 1000;
        int vol;
        if (c > 0)
            vol = 0;
        else
            vol = c * 3;
        if (pan < -1000) {
            vol += (pan + 1000) * 6;
            pan = -1000;
        } else if (pan > 1000) {
            vol += (1000 - pan) * 6;
            pan = 1000;
        }
        if (vol > -5000)
            n->sprite_28->Sound_525880(0, 1, n->field_0c, 0, pan, vol);
    }
#endif
}

#pragma function(memset)

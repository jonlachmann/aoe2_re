#include "sim/C_cluster_524360.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "sim/C_cluster_525610.hpp"
#include "engine-late/T5E5CF0Map.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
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
// 0x5243A0 — free every node block on the +0x00 chain.
extern void __cdecl sub_5F90B0(void* p);                  // free
MATCH_FUNC(0x5243A0)
void C_cluster_524360::FreeBlocks_5243A0()
{
#ifndef MATCHED_NATIVE
    while (field_00) {
        T5243D0Block* b = (T5243D0Block*)field_00;
        field_00 = b->next_1a90;
        sub_5F90B0(b);
    }
#endif
}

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

// 0x524420 — add an entry for sprite at (x, y) (clamped to the map): take a
// free node, stamp it, move it onto the live list, then file it in the bucket
// `count` seconds ahead (count < 0: the sprite's own duration; flag 4 sprites
// get a random start offset). Real-time (0x20) entries never expire.
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
static inline float SpritePeriod(C_cluster_525610* s) { return *(float*)&s->field_68; }
MATCH_FUNC(0x524420)
T524Node* C_cluster_524360::Add_524420(C_cluster_525610* sprite, float x, float y, int a3, int a4, unsigned char flags, int a6)
{
#ifndef MATCHED_NATIVE
    if (x < 0.0f)
        x = 0;
    else {
        int w = world_100->map_34->width_8;
        if (w <= x)
            x = (float)(w - 1);
    }
    if (y < 0.0f)
        y = 0;
    else {
        int h = world_100->map_34->height_c;
        if (h <= y)
            y = (float)(h - 1);
    }
    if (field_04 == 0)
        Grow_5243D0();
    T524Node* n = field_04;
    n->flags_40 = flags | 4;
    n->x_1c = x;
    n->y_20 = y;
    n->field_24 = a3;
    if (n->flags_40 & 0x20)
        n->time_08 = timeGetTime();
    else
        n->time_08 = world_100->world_time_10;
    n->sprite_28 = sprite;
    n->field_0c = a4;
    n->count_10 = 0;
    n->period_14 = (int)(SpritePeriod(sprite) * 1000.0f);
    Place_524C10(n);
    T524Node* next = n->link_30;
    if (field_08)
        field_08->prev_34 = n;
    n->link_30 = field_08;
    n->prev_34 = 0;
    field_08 = n;
    if (next)
        next->prev_34 = 0;
    field_04 = next;
    int count;
    if (a6 >= 0)
        count = a6;
    else
        count = (int)(sprite->count_5e * SpritePeriod(sprite)) + 1;
    if (sprite->field_70 & 4) {
        float len = sprite->count_5e * SpritePeriod(sprite);
        if (++field_108 > 100)
            field_108 = 0;
        int r = (int)g_6645c4->world_41C->random_seed_90 + field_108;
        if (r > 0x7fff)
            r = 0x7fff;
        len = len * r * 3.0518509e-05f;
        n->time_08 += (int)(len * -1000.0f);
        if (count > 0) {
            count -= (int)len;
            if (count < 1)
                count = 1;
        }
    }
    if (count > 0 && !(flags & 0x20)) {
        if (count > 60)
            field_08->count_10 += count / 60;
        int s = slot_fc + count;
        if (s >= 60)
            s -= 60;
        n->next_38 = slots_0c[s];
        slots_0c[s] = n;
        n->slot_18 = s;
        Play_524F30(n);
        return n;
    }
    n->slot_18 = -1;
    Play_524F30(n);
    return n;
#else
    return 0;
#endif
}

// 0x524690 — 0x524420 for world sprite `id` (0 when out of range / unset).
MATCH_FUNC(0x524690)
T524Node* C_cluster_524360::AddId_524690(int id, float x, float y, int a3, int a4, unsigned char flags, int a6)
{
#ifndef MATCHED_NATIVE
    if (world_100 && id < world_100->sprite_count_40 && id >= 0) {
        C_cluster_525610* s = (C_cluster_525610*)world_100->sprites_44[id];
        if (s)
            return Add_524420(s, x, y, a3, a4, flags, a6);
    }
#endif
    return 0;
}

// 0x5246F0 — unlink a listed entry from its owner chain and its bucket, move
// it from the live list (+0x08) to the free list (+0x04).
MATCH_FUNC(0x5246F0)
void C_cluster_524360::Remove_5246F0(T524Node* n)
{
#ifndef MATCHED_NATIVE
    if (n && (n->flags_40 & 4) == 4) {
        T524Node** pp = &n->owner_2c->list_18;
        n->flags_40 = 0;
        while (*pp) {
            if (*pp == n) {
                *pp = (*pp)->chain_3c;
                break;
            }
            pp = &(*pp)->chain_3c;
        }
        n->owner_2c = 0;
        if (n->slot_18 >= 0) {
            pp = &slots_0c[n->slot_18];
            while (*pp) {
                if (*pp == n) {
                    *pp = (*pp)->next_38;
                    break;
                }
                pp = &(*pp)->next_38;
            }
        }
        if (n->link_30)
            n->link_30->prev_34 = n->prev_34;
        if (n->prev_34)
            n->prev_34->link_30 = n->link_30;
        else
            field_08 = n->link_30;
        n->link_30 = field_04;
        n->prev_34 = 0;
        if (field_04)
            field_04->prev_34 = n;
        field_04 = n;
        n->owner_2c = 0;
    }
#endif
}

// 0x5247B0 — move an entry to (x, y) and re-place it (0x524C10).
MATCH_FUNC(0x5247B0)
void C_cluster_524360::Move_5247B0(T524Node* n, float x, float y, int a3)
{
    if (n) {
        n->x_1c = x;
        n->y_20 = y;
        n->field_24 = a3;
        Place_524C10(n);
    }
}

MATCH_FUNC(0x5247E0)
int __stdcall sub_5247E0(int a1, int a2)
{
    int result = a1;
    if (a1) {
        unsigned char* p = (unsigned char*)(a1 + 64);
        if (a2)
            *p &= 0xEF;
        else
            *p |= 0x10;
    }
    return result;
}

// 0x524810 — draw an owner chain of entries at (x, y): the frame comes from
// the elapsed (world or real) time over the frame period, wrapped when looping.
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
void __cdecl sub_619860(int color);
extern int g_7407a0;
MATCH_FUNC(0x524810)
void C_cluster_524360::Draw_524810(T524Node* n, int x, int y, TDrawArea* area, unsigned char vis)
{
#ifndef MATCHED_NATIVE
    for (; n; n = n->chain_3c) {
        if ((vis == 0xf || (n->flags_40 & 2)) && !(n->flags_40 & 0x10)) {
            int sx = n->x_00 + x;
            int sy = n->field_04 + y;
            int frame = 0;
            if (n->period_14 > 0) {
                if (n->flags_40 & 0x20)
                    frame = (timeGetTime() - n->time_08) / n->period_14;
                else
                    frame = (world_100->world_time_10 - n->time_08) / n->period_14;
                if (n->flags_40 & 1)
                    frame = frame % n->sprite_28->count_5e;
            }
            if (frame < n->sprite_28->count_5e) {
                sub_619860(0x10);
                g_7407a0 = sy;
                n->sprite_28->Draw_525D20(n->field_0c, frame, sx, sy, sx, sy, 0, area, 0);
            }
        }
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

// 0x5249E0 — save: the bucket clock, the live entry count, then each live
// entry's time, frame, count, sprite id, position, +0x24 and flags.
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);   // write
MATCH_FUNC(0x5249E0)
void C_cluster_524360::Save_5249E0(int fd)
{
#ifndef MATCHED_NATIVE
    T524Node* n = field_08;
    int count = 0;
    while (n) {
        count++;
        n = n->link_30;
    }
    n = field_08;
    sub_4BEBD0(fd, &time_104, 4);
    sub_4BEBD0(fd, &count, 4);
    for (; n; n = n->link_30) {
        sub_4BEBD0(fd, &n->time_08, 4);
        sub_4BEBD0(fd, &n->field_0c, 4);
        sub_4BEBD0(fd, &n->count_10, 4);
        sub_4BEBD0(fd, &n->sprite_28->field_72, 2);
        sub_4BEBD0(fd, &n->x_1c, 4);
        sub_4BEBD0(fd, &n->y_20, 4);
        sub_4BEBD0(fd, &n->field_24, 4);
        sub_4BEBD0(fd, &n->flags_40, 1);
    }
#endif
}

// 0x524AB0 — load what 0x5249E0 saved, re-adding each entry (the flags byte
// exists from data version 9.57 on; real-time entries are rebased).
void __cdecl sub_4BE980(int fd, void* p, int n);           // read
extern float g_6611fc;                                      // data file version
MATCH_FUNC(0x524AB0)
void C_cluster_524360::Load_524AB0(int fd)
{
#ifndef MATCHED_NATIVE
    int count = 0;
    unsigned char flags = 0;
    sub_4BE980(fd, &time_104, 4);
    sub_4BE980(fd, &count, 4);
    for (; count > 0; count--) {
        unsigned t;
        int frame, left;
        short id;
        float x, y;
        int z;
        sub_4BE980(fd, &t, 4);
        sub_4BE980(fd, &frame, 4);
        sub_4BE980(fd, &left, 4);
        sub_4BE980(fd, &id, 2);
        sub_4BE980(fd, &x, 4);
        sub_4BE980(fd, &y, 4);
        sub_4BE980(fd, &z, 4);
        if (g_6611fc >= 9.57f)
            sub_4BE980(fd, &flags, 1);
        if (flags & 0x20) {
            t = timeGetTime();
            if (world_100->world_time_10 > t) {
                t = t - (world_100->world_time_10 - t);
                if ((int)t < 0)
                    t = 0;
            }
        }
        Add_524420((C_cluster_525610*)world_100->sprites_44[id], x, y, z, frame, flags, -1);
        field_08->time_08 = t;
        field_08->count_10 = left;
    }
#endif
}

// 0x524C10 — file an entry on its map tile's chain (+0x18, moving it off the
// old one), raise its height (+0x24) to the tile's elevation plus the slope
// offset at (x, y), and compute its screen offset (+0x00/+0x04).
struct Tile524C10 {
    char pad_00[4];
    unsigned char shape_04;       // +0x04 slope shape 0..16
    char pad_05;
    unsigned char elev_06;        // +0x06
    char pad_07[0x18 - 7];
    T524Node* list_18;            // +0x18
    char pad_1c[0x1c - 0x1c];
};
struct Map524C10 {
    char pad_0000[0x8e8c];
    Tile524C10** rows_8e8c;       // +0x8E8C
    char pad_8e90[0x8eb2 - 0x8e90];
    short tile_h_8eb2;            // +0x8EB2
    short tile_w_8eb4;            // +0x8EB4
};
struct World524C10 { char pad_00[0x34]; Map524C10* map_34; };
static inline float& Height524C10(T524Node* n) { return *(float*)&n->field_24; }
MATCH_FUNC(0x524C10)
void C_cluster_524360::Place_524C10(T524Node* n)
{
#ifndef MATCHED_NATIVE
    int ix = (int)n->x_1c;
    int iy = (int)n->y_20;
    float fx = n->x_1c - ix;
    float fy = n->y_20 - iy;
    float v = 0;
    float dz = 0;
    if (n->owner_2c) {
        T524Node** pp = &n->owner_2c->list_18;
        while (*pp) {
            if (*pp == n) {
                *pp = (*pp)->chain_3c;
                break;
            }
            pp = &(*pp)->chain_3c;
        }
    }
    Tile524C10* tile = &((World524C10*)world_100)->map_34->rows_8e8c[iy][ix];
    n->owner_2c = (T524Owner*)tile;
    n->chain_3c = tile->list_18;
    tile->list_18 = n;
    switch (tile->shape_04) {
    case 0:
        dz = 0;
        break;
    case 1:
        if (fy + fx < 1.0f) dz = fy; else dz = 1.0f - fx;
        break;
    case 2:
        if (fy + fx < 1.0f) dz = fx; else dz = 1.0f - fy;
        v = 1.0f;
        break;
    case 3:
        if (fx > fy) dz = 1.0f - fx; else dz = 1.0f - fy;
        break;
    case 4:
        if (fx > fy) dz = fy; else dz = fx;
        break;
    case 5:
        dz = 1.0f - fx;
        break;
    case 6:
        dz = 1.0f - fy;
        v = 1.0f;
        break;
    case 7:
        dz = fy;
        break;
    case 8:
        dz = fx;
        v = 1.0f;
        break;
    case 9:
        dz = fx - fy;
        if (dz < 0.0f) dz = -dz; else dz = 0;
        break;
    case 10:
        dz = fx - fy;
        if (!(dz > 0.0f)) dz = 0;
        v = 1.0f;
        break;
    case 11:
        dz = fy + fx;
        if (dz < 1.0f) dz = 1.0f - dz; else dz = 0;
        break;
    case 12:
        dz = fy + fx;
        if (dz > 1.0f) dz = dz - 1.0f; else dz = 0;
        break;
    case 13:
        if (fy + fx < 1.0f) dz = 1.0f - fx; else dz = fy;
        break;
    case 14:
        if (fy + fx < 1.0f) dz = 1.0f - fy; else dz = fx;
        v = 1.0f;
        break;
    case 15:
        if (fx > fy) dz = fx; else dz = fy;
        v = 1.0f;
        break;
    case 16:
        if (fx > fy) dz = 1.0f - fy; else dz = 1.0f - fx;
        v = 1.0f;
        break;
    }
    float z = tile->elev_06 + dz;
    if (z > Height524C10(n))
        Height524C10(n) = z;
    Map524C10* map = ((World524C10*)world_100)->map_34;
    n->x_00 = (short)((fy + fx) * map->tile_w_8eb4);
    float a = v + fy + 1.0f - fx;
    n->field_04 = (short)((a - Height524C10(n)) * ((World524C10*)world_100)->map_34->tile_h_8eb2);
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
        int d = (int)(n->field_04 * g_626f8c / ((Cfg524F30*)g_6645c4->drawSystem_68)->tile_div_2c + (dy - dx) * v->scale_a0);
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

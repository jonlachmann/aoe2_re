// Path_496480 — path finder system (Path_496480_Sys, 0x494680..0x497D60 and
// Find_496480), moved out of free_ui.cpp. Layout in ui/Path_496480.hpp.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

extern float g_61c584;

// Guest-only TU: the bodies use guest pointers and the 0x6645C4 world.
#ifndef MATCHED_NATIVE
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

#include "ui/Path_496480.hpp"


// 0x494680 — release both searches' nodes to the pool, then delete every
// pooled node and empty the pool.
MATCH_FUNC(0x494680)
void Path_496480_Sys::Clear_494680()
{
    Prep_494750(0);
    Prep_494750(1);
    for (int i = 0; i < pool.count; i++)
        operator delete(pool.data[i]);
    pool.SetCount(0);
}

// 0x494750 — return search a's nodes to the pool: the open list, then the
// closed array (appended with one inline memcpy = rep movsd), and empty both.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x494750)
void Path_496480_Sys::Prep_494750(int a)
{
    for (Node_496480* n = open[a].lnext; n; n = n->lnext) {
        int c = pool.count;
        pool.SetCount(c + 1);
        pool.data[c] = n;
    }
    open[a].lnext = 0;
    int k = closed[a].count;
    if (k) {
        int c = pool.count;
        pool.SetCount(c + k);
        memcpy(&pool.data[c], closed[a].data, k * 4);
        closed[a].SetCount(0);
    }
}
#pragma function(memcpy)

// 0x494970 — move open list a onto closed list a, then clear every closed
// node's obstacle/vertex tags.
MATCH_FUNC(0x494970)
void Path_496480_Sys::Step_494970(int a)
{
    for (Node_496480* n = open[a].lnext; n; n = n->lnext) {
        int c = closed[a].count;
        closed[a].SetCount(c + 1);
        closed[a].data[c] = n;
    }
    open[a].lnext = 0;
    for (int i = 0; i < closed[a].count; i++) {
        closed[a].data[i]->obstacle_1c = -1;
        closed[a].data[i]->vertex_20 = -1;
    }
}

// 0x494A80 — set up the "ignore" list (+0x8C/+0x94): with `on` the n unit
// ids, plus the key of each 1x1 tile-centred unit's tile whose flag row has
// a bit outside `mask` (low byte).
extern "C" double __cdecl fmod(double, double);
extern "C" double __cdecl floor(double);
#pragma intrinsic(fmod)
MATCH_FUNC(0x494A80)
void Path_496480_Sys::Ignore_494A80(char on, int* ids, int n, int mask)
{
    if (ids == 0)
        on = 0;
    if (n <= 0)
        on = 0;
    ignore_on_88 = on;
    mask ^= 0xff;
    ignore_count_8c = 0;
    if (on) {
        for (int i = 0; i < n; i++)
            AddIgnore_494BF0(ids[i]);
        for (int j = 0; j < n; j++) {
            RGE_Static_Object* u = g_app_6645c4->World()->GetObject_5EA420(ids[j]);
            if (u && u->master_08 && u->master_08->radius_x_34 == 0.5f && u->master_08->radius_y_38 == 0.5f) {
                if ((float)fmod(u->world_x_38, 1.0) == g_61c588 && (float)fmod(u->world_y_3c, 1.0) == g_61c588) {
                    int x = (int)floor(u->world_x_38);
                    int y = (int)floor(u->world_y_3c);
                    if (map->rows[y][x] & mask)
                        AddIgnore_494BF0(((x | 0xfffc0000) << 8) | y);
                }
            }
        }
    }
}
#pragma function(fmod)

// 0x494BF0 — append id to the ignore list (grows by 16).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x494BF0)
void Path_496480_Sys::AddIgnore_494BF0(int id)
{
    if (ignore_count_8c == ignore_cap_90) {
        ignore_cap_90 += 16;
        int* nb = (int*)operator new(ignore_cap_90 * 4);
        if (ignore_ids_94) {
            memcpy(nb, ignore_ids_94, ignore_count_8c * 4);
            operator delete(ignore_ids_94);
        }
        ignore_ids_94 = nb;
    }
    ignore_ids_94[ignore_count_8c] = id;
    ignore_count_8c++;
}
#pragma function(memcpy)

// 0x494C80 — grow the obstacle table to at least n (by 16 minimum), zeroed.
#pragma intrinsic(memset, memcpy)
MATCH_FUNC(0x494C80)
void Path_496480_Sys::ReserveObs_494C80(int n)
{
    if (n > capObs) {
        if (n <= capObs + 16)
            n = capObs + 16;
        Obs_496480** nb = (Obs_496480**)operator new(n * 4);
        memset(nb, 0, n * 4);
        if (obs) {
            if (nObs > 0)
                memcpy(nb, obs, nObs * 4);
            operator delete(obs);
        }
        obs = nb;
        capObs = n;
    }
}
#pragma function(memset, memcpy)

// 0x494D00 — size the hit list for n entries (0 frees it).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x494D00)
void Path_496480_Sys::Clear_494D00(int n)
{
    if (n == 0) {
        nHits = 0;
        maxHits = 0;
        if (hits)
            operator delete(hits);
        hits = 0;
        return;
    }
    if (n > maxHits) {
        Hit_496480** nb = (Hit_496480**)operator new(n * 4);
        if (hits) {
            if (nHits > 0)
                memcpy(nb, hits, nHits * 4);
            operator delete(hits);
        }
        hits = nb;
        maxHits = n;
    }
}
#pragma function(memcpy)

// 0x494DA0 — set the search bounds (+0xC8..+0xD4) to the map rectangle
// inset by r; returns the map pointer (eax left over).
MATCH_FUNC(0x494DA0)
int Path_496480_Sys::Radius_494DA0(float r)
{
    lo_c8 = r;
    Map_496480* m = map;
    float v = (float)m->w;
    lo_cc = r;
    hi_d0 = v - r;
    float v2 = (float)m->h;
    hi_d4 = v2 - r;
    return (int)m;
}

// 0x494DE0 — is (x,y) inside the search bounds (+0xC8..+0xD4)?
MATCH_FUNC(0x494DE0)
bool Path_496480_Sys::Check_494DE0(float x, float y)
{
    if (x < lo_c8)
        return 0;
    if (x > hi_d0)
        return 0;
    if (y < lo_cc)
        return 0;
    if (y > hi_d4)
        return 0;
    return 1;
}

// 0x495F80 — unlink n from the open list and push it on closed list a.
MATCH_FUNC(0x495F80)
void Path_496480_Sys::Remove_495F80(int a, Node_496480* n)
{
    Node_496480* prev = n->lprev;
    prev->lnext = n->lnext;
    if (n->lnext)
        n->lnext->lprev = prev;
    int c = closed[a].count;
    closed[a].SetCount(c + 1);
    closed[a].data[c] = n;
}

// 0x496040 — nearest crossing of the segment n..g with any obstacle: the hit
// point goes to *out, the obstacle/edge to *obs/*vert. `out` is cached in a
// register, so VC6 reuses its dead argument slot for the `edge` local (that
// is why &edge looked like &pt; the old reconstruction wrote *g, not *out).
MATCH_FUNC(0x496040)
bool Path_496480_Sys::Walk_496040(bool a, Node_496480* n, Pt2_496480* g, Pt2_496480* out, int* obs, int* vert)
{
    float best = 3.4028235e38f;
    bool found = 0;
    for (int i = 0; i < nObs; i++) {
        Pt2_496480 p;
        int edge;
        if (!this->obs[i]->Cross_493580(a, (Pt2_496480*)n, g, &p, &edge))
            continue;
        float dx = p.x - n->x;
        float dy = p.y - n->y;
        found = 1;
        float d = dx * dx + dy * dy;
        if (d < best) {
            *out = p;
            *obs = i;
            best = d;
            *vert = edge;
        }
    }
    return found;
}

static inline void SetPt3_496100(Vector3* q, float x, float y, float z)
{
    q->x = x;
    q->z = z;
    q->y = y;
}

// 0x496100 — try a straight path s..g: clear (or only blocked by the target
// `id`) appends s, g. Else, if a single box is in the way, try the two
// detours past its centre (perpendicular, half-size + r, times sqrt 2):
// s..via and via..g both clear appends s, via, g. Returns 1 on success.
MATCH_FUNC(0x496100)
bool Path_496480_Sys::Direct_496100(Pt2_496480* s, Pt2_496480* g, int p7, int id, float r, Path_496480* path, int p10, int p11, int p12)
{
    map->Line_49BF00(s->x, s->y, g->x, g->y, p7);
    map->Scan_49CF60(s->x, s->y, g->x, g->y, 0x40, &nHits, hits, maxHits, p10, p11, p12);
    if (nHits == 0 || (nHits == 1 && id >= 0 && hits[0]->id == id)) {
        Vector3 q;
        SetPt3_496100(&q, s->x, 0.0f, s->y);
        path->Append_4A6FF0(&q);
        SetPt3_496100(&q, g->x, 0.0f, g->y);
        path->Append_4A6FF0(&q);
        return 1;
    }
    int which = -1;
    if (nHits == 1)
        which = 0;
    if (nHits == 2 && id == -1) {
        if (hits[0]->id == -1)
            which = 1;
        else if (hits[1]->id == -1)
            which = 0;
    }
    if (which >= 0) {
        Hit_496480* h = hits[which];
        float x0 = h->v[h->idx[0]];
        float x1 = h->v[h->idx[2]];
        Pt2_496480 c;
        c.x = (x1 + x0) * 0.5f;
        c.y = (h->v[h->idx[3]] + h->v[h->idx[1]]) * 0.5f;
        float dx = s->x - g->x;
        float dy = s->y - g->y;
        float inv = 1.0f / (float)sqrt(dy * dy + dx * dx);
        Pt2_496480 t;
        float ny = dx * inv;
        float nx = -(inv * dy);
        float d = ((x1 - x0) * 0.5f + r) * 1.4142135f;
        for (int i = 0; i < 2; i++) {
            if (i == 0) {
                t.x = d * nx + c.x;
                t.y = d * ny + c.y;
            } else {
                t.x = c.x - d * nx;
                t.y = c.y - d * ny;
            }
            if (!Check_494DE0(t.x, t.y))
                continue;
            map->Line_49BF00(s->x, s->y, t.x, t.y, p7);
            map->Scan_49CF60(s->x, s->y, t.x, t.y, 0x40, &nHits, hits, maxHits, p10, p11, p12);
            if (nHits != 0)
                continue;
            map->Line_49BF00(t.x, t.y, g->x, g->y, p7);
            map->Scan_49CF60(t.x, t.y, g->x, g->y, 0x40, &nHits, hits, maxHits, p10, p11, p12);
            if (nHits == 0 || (nHits == 1 && id >= 0 && hits[0]->id == id)) {
                Vector3 q;
                SetPt3_496100(&q, s->x, 0.0f, s->y);
                path->Append_4A6FF0(&q);
                q.x = t.x;
                q.y = 0.0f;
                q.z = t.y;
                path->Append_4A6FF0(&q);
                SetPt3_496100(&q, g->x, 0.0f, g->y);
                path->Append_4A6FF0(&q);
                return 1;
            }
        }
    }
    return 0;
}

static inline void SetPt3_497C80(Vector3* q, float x, float y, float z)
{
    q->x = x;
    q->z = z;
    q->y = y;
}

// 0x497C80 — smooth the node chain (drop a middle node whenever the line past
// it is clear) and append the remaining points to the path.
MATCH_FUNC(0x497C80)
void Path_496480_Sys::Build_497C80(Path_496480* path, Node_496480* n, int p7, int p10, int p11, int p12)
{
    Node_496480* m = n;
    while (m) {
        if (m->next == 0 || m->next->next == 0)
            break;
        map->Line_49BF00(m->x, m->y, m->next->next->x, m->next->next->y, p7);
        if (!map->Clear_49C310(m->x, m->y, m->next->next->x, m->next->next->y, 0x40, p10, p11, p12))
            m->next = m->next->next;
        else
            m = m->next;
    }
    for (m = n; m; m = m->next) {
        Vector3 q;
        SetPt3_497C80(&q, m->x, 0.0f, m->y);   // path points are (x, 0, y)
        path->Append_4A6F50(&q);
    }
}

// 0x494E40 — build the obstacles inside the search bounds (+0xB0..+0xBC,
// clamped to the map): each row's runs of blocked tiles become one box
// (grown by r) whose tiles are then blocked into that obstacle; every free
// tile still gets its units blocked; then the 2-tile ring around (0x495100).
MATCH_FUNC(0x494E40)
void Path_496480_Sys::Prep_494E40(int mask, float r, int p10, int p11, int p12)
{
    mask ^= 0xff;
    b0 = b0 < 0 ? 0 : b0;
    nObs = 0;
    b4 = b4 < 0 ? 0 : b4;
    int w = g_app_6645c4->World()->map_34->width - 1;
    b8 = w < b8 ? w : b8;
    int h = g_app_6645c4->World()->map_34->height - 1;
    bc = h < bc ? h : bc;
    for (int y = b4; y <= bc; y++) {
        int run = -1;
        int x;
        for (x = b0; x <= b8; x++) {
            int f = map->rows[y][x];
            if ((mask & f) == 0 && ((f & 0x4000) == 0 || (f & 0x3f00) == 0x500)) {
                if (run >= 0) {
                    Pt2_496480 hi;
                    Pt2_496480 lo;
                    lo.x = run - r;
                    lo.y = y - r;
                    hi.x = x + r;
                    hi.y = (y + 1) + r;
                    int k = FindObs_495880(&lo.x, &hi.x);
                    for (int i = run; i < x; i++)
                        Block_4954F0(i, y, b0, b4, b8, bc, r, mask, &k, p10, (int*)p11, p12);
                    run = -1;
                }
                Block_4954F0(x, y, b0, b4, b8, bc, r, mask, 0, p10, (int*)p11, p12);
            } else if (run < 0)
                run = x;
        }
        if (run >= 0) {
            Pt2_496480 hi;
            Pt2_496480 lo;
            lo.x = run - r;
            lo.y = y - r;
            hi.x = x + r;
            hi.y = (y + 1) + r;
            int k = FindObs_495880(&lo.x, &hi.x);
            for (int i = run; i < x; i++)
                Block_4954F0(i, y, b0, b4, b8, bc, r, mask, &k, p10, (int*)p11, p12);
        }
    }
    Ring_495100(r);
}

// 0x495100 — block the units on the tiles of the 2-tile ring around the
// search bounds (class-6 tiles only, see 0x4956A0).
MATCH_FUNC(0x495100)
void Path_496480_Sys::Ring_495100(float r)
{
    int x0 = b0 - 2;
    int x1 = b8 + 2;
    int y0 = b4 - 2;
    int y1 = bc + 2;
    x0 = x0 < 0 ? 0 : x0;
    y0 = y0 < 0 ? 0 : y0;
    RGE_Map* m = g_app_6645c4->World()->map_34;
    if (m->width - 1 < x1)
        x1 = m->width - 1;
    if (m->height - 1 < y1)
        y1 = m->height - 1;
    int x;
    int y;
    for (y = y0; y <= y1; y++) {
        for (x = x0; x < b0; x++)
            BlockIf_4956A0(x, y, r);
        for (x = b8 + 1; x <= x1; x++)
            BlockIf_4956A0(x, y, r);
    }
    for (y = y0; y < b4; y++)
        for (x = b0; x <= b8; x++)
            BlockIf_4956A0(x, y, r);
    for (y = bc + 1; y <= y1; y++)
        for (x = b0; x <= b8; x++)
            BlockIf_4956A0(x, y, r);
}

// 0x495260 — grow the search bounds by 2 tiles (clamped to the map) when the
// grown area is at most 100 tiles: block the tiles of the new margin, store
// the new bounds, then block the ring around them (0x495100). The x loop
// variables are separate locals (one per y-loop scope): fixes the stack slots.
MATCH_FUNC(0x495260)
char Path_496480_Sys::Grow_495260(int unused, int mask, float r, int p10, int p11, int p12)
{
    int x0 = b0 - 2;
    int x1 = b8 + 2;
    int y0 = b4 - 2;
    int y1 = bc + 2;
    x0 = x0 < 0 ? 0 : x0;
    y0 = y0 < 0 ? 0 : y0;
    RGE_Map* m = g_app_6645c4->World()->map_34;
    if (m->width - 1 < x1)
        x1 = m->width - 1;
    if (m->height - 1 < y1)
        y1 = m->height - 1;
    if ((y1 - y0) * (x1 - x0) > 100)
        return 0;
    mask ^= 0xff;
    int y;
    for (y = y0; y <= y1; y++) {
        int x;
        for (x = x0; x < b0; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
        for (x = b8 + 1; x <= x1; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
    }
    for (y = y0; y < b4; y++)
        for (int x = b0; x <= b8; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
    for (y = bc + 1; y <= y1; y++)
        for (int x = b0; x <= b8; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
    b0 = x0;
    b8 = x1;
    b4 = y0;
    bc = y1;
    Ring_495100(r);
    return 1;
}

// 0x4954F0 — block tile (x,y) for a unit of half-size r: if the tile's flag
// row matches `mask` and its key isn't already in the +0x94 list, add the
// tile rect (grown by r) to obstacle `*idx` (or the one 0x495880 picks), then
// block the tile's units, plus those of its linked tile when that lies
// outside [x0..x1]x[y0..y1].
MATCH_FUNC(0x4954F0)
void Path_496480_Sys::Block_4954F0(int x, int y, int x0, int y0, int x1, int y1, float r, int mask, int* idx, int a9, int* list, int cnt)
{
    if (map->rows[y][x] & mask) {
        int key = ((x | 0xfffc0000) << 8) | y;
        int i;
        for (i = 0; i < ignore_count_8c; i++)
            if (ignore_ids_94[i] == key)
                break;
        if (i == ignore_count_8c) {
            Box_4954F0 b;
            b.x0 = x - r;
            b.y0 = y - r;
            b.x1 = (x + 1) + r;
            b.y1 = (y + 1) + r;
            b.id = key;
            int k;
            if (idx == 0)
                k = FindObs_495880(&b.x0, &b.x1);
            else
                k = *idx;
            obs[k]->AddBox_492EC0(&b, 1);
        }
    }
    Tile_4954F0* t = &((Tile_4954F0**)g_app_6645c4->world->map_34->rows)[y][x];
    BlockTile_495700(t, r, idx, a9, list, cnt);
    if (t->fb & 0x60) {
        int ox, oy;
        RGE_Game_World* w = g_app_6645c4->world;
        if (w->map_34->Root_47CC40(x, y, &ox, &oy)) {
            if (ox < x0 || ox > x1 || oy < y0 || oy > y1)
                BlockTile_495700(&((Tile_4954F0**)g_app_6645c4->world->map_34->rows)[oy][ox], r, idx, a9, list, cnt);
        }
    }
}

// 0x4956A0 — block the units of tile (x,y) when its flag row says class 6
// ((flags & 0x3F00) == 0x600).
MATCH_FUNC(0x4956A0)
void Path_496480_Sys::BlockIf_4956A0(int x, int y, float r)
{
    if ((map->rows[y][x] & 0x3f00) == 0x600)
        BlockTile_495700(&((Tile_4954F0**)g_app_6645c4->world->map_34->rows)[y][x], r, 0, -1, 0, 0);
}

// 0x495700 — add every solid unit on tile `t` (footprint grown by r) as an
// obstacle box, unless vcall +0x2E0 rejects it or its id is already blocked
// (+0x94 list) and not forced via `list`.
MATCH_FUNC(0x495700)
void Path_496480_Sys::BlockTile_495700(Tile_4954F0* t, float r, int* idx, int a9, int* list, int cnt)
{
    if (t->count == 0)
        return;
    for (int n = 0; n < t->count; n++) {
        RGE_Static_Object* u = t->units[n];
        if (u->master_08->height_3c > g_61c584) {
            if (u->Slot_2E0(a9) == 0) {
                int i;
                for (i = 0; i < ignore_count_8c; i++)
                    if (u->id_04 == ignore_ids_94[i])
                        break;
                int j;
                for (j = 0; j < cnt; j++)
                    if (u->id_04 == list[j])
                        break;
                if ((i >= ignore_count_8c && u->Moving_48F7F0() == 0) || j < cnt) {
                    Box_4954F0 b;
                    b.id = u->id_04;
                    float rx = u->master_08->radius_x_34;
                    float ry = u->master_08->radius_y_38;
                    b.x0 = u->world_x_38 - rx - r;
                    b.y0 = u->world_y_3c - ry - r;
                    b.x1 = rx + u->world_x_38 + r;
                    b.y1 = ry + u->world_y_3c + r;
                    int k;
                    if (idx != 0 && u->master_08->radius_x_34 <= g_61c588 && u->master_08->radius_y_38 <= g_61c588)
                        k = *idx;
                    else
                        k = FindObs_495880(&b.x0, &b.x1);
                    obs[k]->AddBox_492EC0(&b, 1);
                }
            }
        }
    }
}

// 0x495880 — the obstacle for the box lo..hi: the first one it overlaps
// (partly: its outside corners are added; edge-only: all four) grows to
// cover it and then swallows every other obstacle it now overlaps (they are
// parked past nObs for reuse); a box inside one changes nothing; else a new
// obstacle is made from the box. Returns the obstacle index.
// WIP (W5-05, 62 -> 32 diff lines): the r == 0 arm written as the explicit
// latch (`if (++i >= nObs) break; continue;` in a while) fixes the loop
// layout, `goto done` to the shared return fixes the found = i / eax shape,
// and a named `o = NewObs(...)` fixes the NEW call order. Left: the merge
// do-while's exit is `jne top; jmp done` in ours, so dupB copies the 14-byte
// return there; the original has `je done; jmp top` (no copy). Tried
// for(;;)+if-goto, goto-again (both polarities), two returns, the hit block
// after NEW in source (moved up): all identical or worse. W10: an explicit
// `return found;` after the merge loop: worse (33).
// W12: for(;;)/while(1) with `if (j == nObs) break/goto done` and do/while(1)+goto: byte-identical.
WIP_FUNC(0x495880)
int Path_496480_Sys::FindObs_495880(float* plo, float* phi)
{
    Pt2_496480* lo = (Pt2_496480*)plo;
    Pt2_496480* hi = (Pt2_496480*)phi;
    Obs_496480* m = 0;
    int found = -1;
    int i = 0;
    while (i < nObs) {
        unsigned char in[4];
        int r = obs[i]->Classify_492B30(lo, hi, in);
        Pt2_496480 q[4];
        if (r == 1) {
            m = obs[i];
            q[0].x = lo->x;
            q[0].y = lo->y;
            q[1].x = hi->x;
            q[1].y = lo->y;
            q[2].x = hi->x;
            q[2].y = hi->y;
            q[3].x = lo->x;
            q[3].y = hi->y;
            m->AddPts_492F80(q, 4);
        } else if (r == 2) {
            m = obs[i];
            int k = 0;
            for (int c = 0; c < 4; c++) {
                if (in[c]) {
                    switch (c) {
                    case 0:
                        q[k].x = lo->x;
                        q[k].y = lo->y;
                        break;
                    case 1:
                        q[k].x = hi->x;
                        q[k].y = lo->y;
                        break;
                    case 2:
                        q[k].x = hi->x;
                        q[k].y = hi->y;
                        break;
                    case 3:
                        q[k].x = lo->x;
                        q[k].y = hi->y;
                        break;
                    }
                    k++;
                }
            }
            m->AddPts_492F80(q, k);
        } else if (r == 0) {
            if (++i >= nObs)
                break;
            continue;
        }
        found = i;
        if (m) {
            int j;
            do {
                for (j = 0; j < nObs; j++) {
                    Obs_496480* o = obs[j];
                    if (o != m && o && o->Overlaps_492DC0(m)) {
                        m->Merge_493460(o);
                        obs[j] = obs[nObs - 1];
                        obs[nObs - 1] = o;
                        int last = nObs - 1;
                        if (found == last)
                            found = j;
                        nObs = last;
                        j = -1;
                        break;
                    }
                }
            } while (j != nObs);
        }
        goto done;
    }
    {
        Obs_496480* o = NewObs_495A40(&found);
        o->SetBox_492AA0(lo, hi);
    }
done:
    return found;
}

// 0x495A40 — take the next obstacle slot (reusing a parked one, else a new
// 0x2C-byte polygon); its index goes to *idx.
struct ObsNew_495A40 : Obs_496480 {
#ifdef MATCHED_NATIVE
    ObsNew_495A40() { Init_4929C0(); }
#else
    ObsNew_495A40();    // 0x4929C0
#endif
};
MATCH_FUNC(0x495A40)
Obs_496480* Path_496480_Sys::NewObs_495A40(int* idx)
{
    ReserveObs_494C80(nObs + 1);
    *idx = nObs;
    if (obs[*idx] == 0)
        obs[*idx] = new ObsNew_495A40;
    nObs++;
    return obs[*idx];
}

static inline float Abs_495AD0(float v)
{
    *(int*)&v &= 0x7fffffff;
    return v;
}

// 0x495AD0 — add a search node at p (parent, goal give g/h costs). With b set
// it goes into open list `a` (sorted by g+h), else onto closed list `a`.
// A node at the same point (d) or same obstacle vertex (!d) that is already
// at least as cheap rejects it (returns 0); a dearer open one is replaced.
// WIP: one diff left: in the !d closed-list scan the original loads `vert`
// (ebp) before `obs` (ebx); ours loads obs first. b12 tried: while/reverse/
// pointer loops, cached count, nested ifs, operand order, `int v = vert` /
// `int o = obsI` copies -- swapping the compares swaps the registers too.
// Bucket RA-CS (docs/wip_analysis.md): only the hoisting order of the two
// w2: obsI == m->f1c / vert == m->f20 flips, nested if, `int vv = vert`: no change.
// loop-invariant args differs. Scripts/permute.py: no exact form.
// W3-H: the two loads are the split-piece reloads at the closed loop's
// preheader (sched window: data, obsI, vert at equal prio, IL order). ralog
// colours obsI web 1/2 (prio -2) before vert (-8); orig needs vert first
// (equal prio would do: vert's tie 49 > 48). Nested ifs/continue/re-indexed
// m: no change. W10: SymPad scan 0..63 flat. (match.py counts the 4 masked
// `fcomp [g_61d998]` lines as diffs: capstone prints the zero disp as "[0]".)
WIP_FUNC(0x495AD0)
Node_496480* Path_496480_Sys::Add_495AD0(int a, char b, Node_496480* parent, Pt2_496480* p, Pt2_496480* goal, int obsI, int vert, int c, char d)
{
    float g;
    float h;
    if (parent != 0) {
        float dx = parent->x - p->x;
        float dy = parent->y - p->y;
        g = (float)sqrt(dx * dx + dy * dy) + parent->g_18;
    } else
        g = 0.0f;
    if (goal != 0) {
        float dx = p->x - goal->x;
        float dy = p->y - goal->y;
        h = (float)sqrt(dx * dx + dy * dy);
    } else
        h = 0.0f;

    Node_496480* after = 0;
    Node_496480* n;
    if (d) {
        if (b) {
            float f = h + g;
            for (n = open[a].lnext; n != 0; n = n->lnext) {
                if (Abs_495AD0(p->x - n->x) < g_61d998 && Abs_495AD0(p->y - n->y) < g_61d998) {
                    if (n->g_18 <= g)
                        return 0;
                    Remove_495F80(a, n);
                    break;
                }
                if (after == 0 && n->g_18 + n->h_14 > f)
                    after = n->lprev;
            }
            if (n == 0) {
                int last = closed[a].count - 1;
                if (last >= 0) {
                    Node_496480** e = &closed[a].data[last];
                    for (Node_496480** it = closed[a].data; it != e; it++) {
                        Node_496480* m = *it;
                        if (Abs_495AD0(p->x - m->x) < g_61d998 && Abs_495AD0(p->y - m->y) < g_61d998 && m->g_18 <= g)
                            return 0;
                    }
                }
            }
        }
    } else if (b && obsI >= 0 && vert >= 0) {
        float f = h + g;
        for (n = open[a].lnext; n != 0; n = n->lnext) {
            if (n->obstacle_1c == obsI && n->vertex_20 == vert) {
                if (n->g_18 <= g)
                    return 0;
                Remove_495F80(a, n);
                break;
            }
            if (after == 0 && n->g_18 + n->h_14 > f)
                after = n->lprev;
        }
        if (n == 0) {
            for (int i = 0; i < closed[a].count; i++) {
                Node_496480* m = closed[a].data[i];
                if (m->obstacle_1c == obsI && m->vertex_20 == vert && m->g_18 <= g)
                    return 0;
            }
        }
    }

    Node_496480* node;
    if (pool.count > 0) {
        node = pool.data[pool.count - 1];
        pool.SetCount(pool.count - 1);
    } else
        node = (Node_496480*)operator new(0x28);
    if (node == 0)
        return 0;
    node->h_14 = h;
    node->g_18 = g;
    node->next = parent;
    *(Pt2_496480*)node = *p;
    node->obstacle_1c = obsI;
    node->vertex_20 = vert;
    node->f24 = c;
    node->lnext = 0;
    node->lprev = 0;
    if (b) {
        if (after == 0) {
            float f = node->g_18 + node->h_14;
            after = &open[a];
            while (after->lnext != 0 && after->lnext->g_18 + after->lnext->h_14 < f)
                after = after->lnext;
        }
        node->lnext = after->lnext;
        after->lnext = node;
        node->lprev = after;
        if (node->lnext != 0)
            node->lnext->lprev = node;
        return node;
    }
    int k = closed[a].count;
    closed[a].SetCount(closed[a].count + 1);
    closed[a].data[k] = node;
    return node;
}

// 0x497620 — trace around obstacle o from p: a search on open/closed list 1
// whose nodes step along the four axis directions (0x621DE8) to the next
// box (Ray_493860) or polygon edge (PolyRay_493C50). With a goal g it stops
// at the target / goal (or a clear line to g) and builds the best chain into
// paths[0] (0 = reached, 1 = best effort, 2 = nothing); without one every
// edge exit becomes its own path in paths[] (up to max, deduped by end point,
// side per path in arr[]) and it returns 4/5 (5: p was inside a box). A
// start inside a box seeds the 16 dirs of 0x653270 at 2r. 6 = bad args,
// 3 = boxed in; *ok is set once any ray leaves the boxes. Note: after an
// edge exit the remaining directions continue from the new chain node (the
// original reuses `node`).
static inline void SetCost_497620(Path_496480* q, float c)
{
    q->cost = c;
}
extern Pt2_496480 g_653270[16];
extern Pt2_496480 g_621de8[4];
MATCH_FUNC(0x497620)
int Path_496480_Sys::Trace_497620(Obs_496480* o, Pt2_496480* p, Pt2_496480* g, Obj_496480* t, float r, float range, int p7, int flags, int a, int p10, Path_496480* paths, int* arr, int max, int* cnt, int p11, int p12, char* ok)
{
    *cnt = 0;
    *ok = 0;
    if (o == 0 || p == 0 || paths == 0)
        return 6;
    int iter = 0;
    Node_496480* found = 0;
    Prep_494750(1);
    Node_496480* best = 0;
    float bestDist;
    if (g != 0) {
        float dx = p->x - g->x;
        float dy = p->y - g->y;
        bestDist = (float)sqrt(dx * dx + dy * dy);
    } else
        bestDist = 0.0f;
    Node_496480* node = Add_495AD0(1, 1, 0, p, g, -1, -1, -1, 0);
    if (node == 0)
        return 6;
    char inBox = o->InBox_4942C0(p);
    if (inBox) {
        Remove_495F80(1, node);
        char any = 0;
        for (int k = 0; k < 16; k++) {
            Pt2_496480 q;
            q.x = r * g_653270[k].x * 2.0f + p->x;
            q.y = r * g_653270[k].y * 2.0f + p->y;
            if (!o->InBox_4942C0(&q)) {
                Add_495AD0(1, 1, node, &q, g, -1, -1, -1, 0);
                any = 1;
            }
        }
        if (!any)
            return 3;
    }
    while (1) {
        if (iter >= flags)
            break;
        if (*cnt >= max)
            break;
        iter++;
        node = open[1].lnext;
        if (node == 0)
            break;
        Remove_495F80(1, node);
        if (node->x < r || map->w - r < node->x || node->y < r || map->h - r < node->y)
            continue;
        if (b0 + r > node->x)
            break;
        float nx = node->x;
        if (nx > (b8 + 1) - r)
            break;
        if (b4 + r > node->y)
            break;
        float ny = node->y;
        if (ny > (bc + 1) - r)
            break;
        if (t != 0) {
            float dd = t->Dist_52B510(nx, ny, 0) - r;
            if (dd <= g_621dd0 + range) {
                found = node;
                break;
            }
        } else if (g != 0) {
            float dx = node->x - g->x;
            float dy = node->y - g->y;
            float rr = r + range;
            if (dx * dx + dy * dy <= rr * rr + g_621dd0) {
                found = node;
                break;
            }
        }
        if (g != 0) {
            if (node->h_14 < bestDist) {
                best = node;
                bestDist = node->h_14;
            }
            map->Line_49BF00(node->x, node->y, g->x, g->y, p7);
            if (!map->Clear_49C310(node->x, node->y, g->x, g->y, 0x40, p10, p11, p12)) {
                found = Add_495AD0(1, 0, node, g, g, -1, -1, 1, 0);
                break;
            }
        }
        for (int i = 0; i < 4; i++) {
            if (node->f24 == i) continue;
            if (node->f24 == 0 && i == 1) continue;
            if (node->f24 == 1 && i == 0) continue;
            if (node->f24 == 2 && i == 3) continue;
            if (node->f24 == 3 && i == 2) continue;
            if (node->vertex_20 == 0 && i == 0) continue;
            if (node->vertex_20 == 1 && i == 2) continue;
            if (node->vertex_20 == 2 && i == 1) continue;
            if (node->vertex_20 == 3 && i == 3) continue;
            Pt2_496480 out;
            int hit;
            int side;
            if (!o->Ray_493860((Pt2_496480*)node, i, node->obstacle_1c, &out, &hit, &side)) {
                *ok = 1;
                if (!o->PolyRay_493C50((Pt2_496480*)node, i, &out, &side))
                    continue;
                if (g != 0) {
                    Add_495AD0(1, 1, node, &out, g, -1, side, i, 1);
                    continue;
                }
                if (*cnt >= max)
                    continue;
                if ((char)a) {
                    out.x += g_621de8[i].x * 0.001f;
                    out.y += g_621de8[i].y * 0.001f;
                }
                node = Add_495AD0(1, 0, node, &out, 0, -1, -1, -1, 0);
                int n = *cnt;
                int j;
                for (j = 0; j < n; j++) {
                    Vector3* last = &paths[j].pts[paths[j].count - 1];
                    if (Abs_495AD0(node->x - last->x) < 0.01f && Abs_495AD0(node->y - last->z) < 0.01f) {
                        if (paths[j].cost < node->g_18)
                            goto next;
                        break;
                    }
                }
                if (j == n)
                    *cnt = n + 1;
                else
                    paths[j].count = 0;
                Build_497C80(&paths[j], node, p7, p10, p11, p12);
                SetCost_497620(&paths[j], node->g_18);
                if (arr != 0)
                    arr[j] = side;
            } else {
                Add_495AD0(1, 1, node, &out, g, hit, side, i, 1);
                continue;
            }
        next:;
        }
    }
    if (g != 0) {
        if (found != 0)
            best = found;
        if (best != 0) {
            Build_497C80(paths, best, p7, p10, p11, p12);
            return found == 0;
        }
    } else if (*cnt > 0)
        return (inBox != 0) + 4;
    return 2;
}

// 0x497D40 — clear the four path slots' +0x0C count word (stride 0x34).
MATCH_FUNC(0x497D40)
void Path_496480_Sys::Reset_497D40()
{
    int off;
    for (off = 0; off < 0xd0; off += 0x34)
        *(int*)((char*)c0 + off + 0xc) = 0;
}

// 0x497D60 — the same clear over the c4 path slots.
MATCH_FUNC(0x497D60)
void Path_496480_Sys::Reset_497D60()
{
    int off;
    for (off = 0; off < 0xd0; off += 0x34)
        *(int*)((char*)c4 + off + 0xc) = 0;
}

inline float D2P_496480(Vector3* p, Pt2_496480* g)
{
    float dx = p->x - g->x;
    float dy = p->z - g->y;
    return dx * dx + dy * dy;
}
inline float D2N_496480(Node_496480* p, Pt2_496480* g)
{
    float dx = p->x - g->x;
    float dy = p->y - g->y;
    return dx * dx + dy * dy;
}
// 0x496480 — path search from (sx,sy) to (gx,gy) for a unit of the given
// radius: seed the open list, expand around start/goal obstacles, then pop
// nodes until one reaches the goal (or the target object within range),
// growing the search bounds (+0xB0..+0xBC) at most twice, and build the path.
// Owner class unknown (callers: 0x48D9B4); guest-only body.
// WIP: control flow and every call/argument match; remaining diff is register
// allocation (original keeps `radius` in ebp across the outer loop, ours keeps
// p12 there), which in turn shifts the stack-slot layout, plus the x87
// operand order of the two squared-distance compares in the finish block.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// WIP: 427 instructions differ (was 451; permute: decl reorders iter/expansions and flag/goalIdx, swapped Prep/bdx, comm swap radius+b0, temps tmp1/tmp2 h_14, paren remove nHits cond; cleaned tmp2; kept tmp1 for gain). Left: register/scheduling differences.
// 2026-12-21 wave 4 (399 -> 379): node->y through an inline accessor in the Line_49BF00 call (accx.py;
// node->x there 381, both 407; adding the vertex_20 accessor at the goalIdx Find: 373 but flat 414).
// 2026-12-21 wave 5: took that vertex_20 accessor (379 -> 373).
static inline float NY496480(Node_496480* p) { return p->y; }
static inline int NV496480(Node_496480* p) { return p->vertex_20; }
// 2026-12-21 wave 6 (373 -> 361): accgreedy: n->x at the bounds test, node->x at the goal
// distance, vertex_20 at the goalObs Find and na->g_18 at the open-list compare through
// accessors (364); slotcombo: the map Set_49C2F0 call through a slot pointer (361); the Trace
// out local `unused` at function scope (widen.py: 359).
static inline float NX496480(Node_496480* p) { return p->x; }
static inline float NG496480(Node_496480* p) { return p->g_18; }
WIP_FUNC(0x496480)
int Path_496480_Sys::Find_496480(float sx, float sy, float radius, float gx, float gy, int targetId, float range, int p7,
                                 Path_496480* path, char keepBounds, int p10, int p11, int p12, int mode)
{
    Map_496480** pp_map = &map;
    int unused;
    if (!keepBounds) {
        b0 = -1;
        b4 = -1;
        b8 = -1;
        bc = -1;
    }
    if (!path)
        return 4;
    Radius_494DA0(radius);
    if (!Check_494DE0(sx, sy))
        return 4;
    if (!Check_494DE0(gx, gy))
        return 4;

    Pt2_496480 start;
    Pt2_496480 goal;
    start.x = sx;
    start.y = sy;
    goal.x = gx;
    goal.y = gy;

    Obj_496480* target;
    float distSq;
    if (targetId >= 0)
        target = ((Obj_496480*)g_game_6645c4->world_41C->GetObject_5EA420(targetId));
    else
        target = 0;
    if (target) {
        float d = target->Dist_52B510(start.x, start.y, 0);
        distSq = d * d;
    } else {
        float dx = start.x - goal.x;
        float dy = start.y - goal.y;
        distSq = dx * dx + dy * dy;
    }
    float r = radius + range;
    if (distSq <= r * r)
        return 0;

    Clear_494D00(0x100);
    if (radius > g_61c584)
        (*pp_map)->Set_49C2F0(1, g_621e08 * radius);
    else
        map->Set_49C2F0(0, 0.0f);
    map->Reset_49BCC0();
    map->Set_49C270(ignore_on_88, ignore_ids_94, ignore_count_8c);

    if (mode == 0 || mode == 1) {
        if (Direct_496100(&start, &goal, p7, targetId, radius, path, p10, p11, p12)) {
            map->Reset_49BCC0();
            map->Set_49C2F0(0, 0.0f);
            return 1;
        }
        if (mode == 1)
            return 3;
    }

    int iter = 0;
    int expansions = 0;
    if (!keepBounds || b0 == -1) {
        if (start.x < goal.x) {
            b0 = (int)start.x;
            b8 = (int)goal.x;
        } else {
            b0 = (int)goal.x;
            b8 = (int)start.x;
        }
        if (start.y < goal.y) {
            b4 = (int)start.y;
            bc = (int)goal.y;
        } else {
            b4 = (int)goal.y;
            bc = (int)start.y;
        }
        b0 -= 2;
        b8 += 2;
        b4 -= 2;
        bc += 2;
        if (b0 < 0)
            b0 = 0;
        if (b8 >= map->w)
            b8 = map->w - 1;
        if (b4 < 0)
            b4 = 0;
        if (bc >= map->h)
            bc = map->h - 1;
        keepBounds = 0;
    }

    if (!target) {
        map->Scan_49CF60(goal.x, goal.y, 0.0f, 0.0f, 0x20, &nHits, hits, maxHits, p10, p11, p12);
        int n = nHits;
        for (int i = 0; i < n; i++) {
            if (hits[i]->obj) {
                target = hits[i]->obj;
                break;
            }
        }
    }

    float bdx = start.x - goal.x;
    Prep_494750(0);
    float bdy = start.y - goal.y;
    Node_496480* best = 0;
    char flag1a = 0;
    int goalIdx = -1;
    char found = 0;
    char flag19 = 0;
    float bestDist = (float)sqrt(bdx * bdx + bdy * bdy);

    Node_496480* node;

    while (1) { if (iter >= maxIter) break; if (expansions > 1) break;


        Step_494970(0);
        if (!keepBounds && expansions == 0)
            Prep_494E40(p7, radius, p10, p11, p12);
        Node_496480* startNode = Add_495AD0(0, 1, 0, &start, &goal, -1, -1, -1, 0);
        if (!startNode) {
            map->Reset_49BCC0();
            map->Set_49C2F0(0, 0.0f);
            return 4;
        }
        int startObs = FindObs(&start);
        int goalObs = FindObs(&goal);
        int i;
        flag19 = 0;
        char ok = 1;
        if (startObs >= 0) {
            if (startObs == goalObs) {
                path->count = 0;
                int res = Trace_497620(obs[startObs], &start, &goal, target, radius, range, p7, 0x40, 0, p10,
                                       path, 0, 1, &unused, p11, p12, &ok);
                if (res == 0) {
                    map->Reset_49BCC0();
                    map->Set_49C2F0(0, 0.0f);
                    if (!target || targetId > 0)
                        return 1;
                    return 2;
                }
                if (res == 3 || !ok) {
                    map->Reset_49BCC0();
                    map->Set_49C2F0(0, 0.0f);
                    return 3;
                }
                if (res == 1)
                    flag19 = 1;
            }
            int cnt = 0;
            char ok2;
            Reset_497D40();
            Trace_497620(obs[startObs], &start, 0, 0, radius, range, p7, 0x40, 1, p10, c0, 0, 4, &cnt, p11, p12, &ok2);
            if (cnt < 1) {
                map->Reset_49BCC0();
                map->Set_49C2F0(0, 0.0f);
                return 3;
            }
            Remove_495F80(0, startNode);
            for (int k = 0; k < cnt; k++) {
                int n = c0[k].count;
                if (n >= 2) {
                    Node_496480* nd = startNode;
                    Pt2_496480 tmp;
                    int j;
                    for (j = 1; j < n - 1; j++) {
                        tmp.x = c0[k].pts[j].x;
                        tmp.y = c0[k].pts[j].z;
                        nd = Add_495AD0(0, 0, nd, &tmp, &goal, startObs, -1, -1, 0);
                        if (!nd)
                            break;
                    }
                    if (nd) {
                        tmp.x = c0[k].pts[j].x;
                        tmp.y = c0[k].pts[j].z;
                        Add_495AD0(0, 1, nd, &tmp, &goal, startObs, -1, -1, 0);
                    }
                }
            }
        }

        flag1a = 0;
        if (goalObs >= 0) {
            Reset_497D60();
            obs[goalObs]->Reset_493780();
            int arr[4];
            float dist[4];
            int order[4];
            int cnt2 = 0;
            char ok3;
            if (Trace_497620(obs[goalObs], &goal, 0, 0, radius, range, p7, 0x40, 0, p10, c4, arr, 4, &cnt2, p11, p12, &ok3) == 5)
                flag1a = 1;
            for (i = 0; i < cnt2; i++)
                order[i] = i;
            for (i = 0; i < cnt2; i++) {
                int v = arr[i];
                if (v == 0)
                    v = obs[goalObs]->count;
                v--;
                float ex = c4[i].pts[c4[i].count - 1].x - obs[goalObs]->pts[v].x;
                float ey = c4[i].pts[c4[i].count - 1].z - obs[goalObs]->pts[v].y;
                dist[i] = ex * ex + ey * ey;
            }
            for (i = 0; i < cnt2; i++) {
                for (int j = i + 1; j < cnt2; j++) {
                    if (arr[i] > arr[j] || (arr[i] == arr[j] && dist[i] > dist[j])) {
                        int t = arr[i];
                        arr[i] = arr[j];
                        arr[j] = t;
                        float f = dist[i];
                        dist[i] = dist[j];
                        dist[j] = f;
                        int o = order[i];
                        order[i] = order[j];
                        order[j] = o;
                    }
                }
            }
            int off = 0;
            for (i = 0; i < cnt2; i++) {
                int o = order[i];
                Pt2_496480 gp;
                gp.x = c4[o].pts[c4[o].count - 1].x;
                gp.y = c4[o].pts[c4[o].count - 1].z;
                obs[goalObs]->Insert_493710(&gp, off + arr[i], o);
                if (arr[i] != 0)
                    off++;
            }
        }

        while (1) { if (iter >= maxIter) break;


            iter++;
            node = head;
            if (!node)
                goto done;
            Node_496480* n;
            for (n = node; n; n = n->next) {
                if (NX496480(n) < radius || map->w - radius < n->x || n->y < radius || map->h - radius < n->y) {
                    Remove_495F80(0, node);
                    break;
                }
            }
            if (n)
                continue;
            if (radius + b0 > node->x || (b8 + 1) - radius < node->x || b4 + radius > node->y || (bc + 1) - radius < node->y) {
                if (!Expand_495260(2, p7, radius, p10, p11, p12))
                    goto done;
                expansions++;
                break;
            }
            Remove_495F80(0, node);
            if (target) {
                if (target->Dist_52B510(node->x, node->y, 0) - radius <= g_621dd0 + range) {
                    if (target && targetId >= 0)
                        found = 1;
                    goto finish;
                }
            } else {
                float ex = NX496480(node) - goal.x;
                float ey = node->y - goal.y;
                if (ex * ex + ey * ey <= (radius + range) * (radius + range) + g_621dd0) {
                    found = 1;
                    goto finish;
                }
            }
            if (node->h_14 < bestDist) {
                best = node;
                float tmp1 = node->h_14;
                bestDist = tmp1;
            }
            int hitObs = -1;
            Pt2_496480 pt;
            int hitVert;
            char hasSub = node->vertex_20 >= 0;
            if (!Walk_496040(!hasSub, node, &goal, &pt, &hitObs, &hitVert)) {
                map->Line_49BF00(node->x, NY496480(node), goal.x, goal.y, p7);
                if (!map->Clear_49C310(node->x, node->y, goal.x, goal.y, 0x40, p10, p11, p12)) {
                    node = Add_495AD0(0, 0, node, &goal, &goal, -1, -1, -1, 0);
                    found = 1;
                    goto finish;
                }
                if (goalObs >= 0 && goalObs == node->obstacle_1c && hasSub && obs[goalObs]->Find_4937A0(NV496480(node)) >= 0) {
                    goalIdx = obs[goalObs]->Find_4937A0(NV496480(node));
                    if (goalIdx < 0)
                        node = Add_495AD0(0, 0, node, &goal, &goal, -1, -1, -1, 0);
                    found = 1;
                    goto finish;
                }
            }
            if (hitObs < 0)
                continue;
            if (hitObs == node->obstacle_1c && node->vertex_20 >= 0)
                continue;
            {
                Node_496480* nd = Add_495AD0(0, 0, node, &pt, &goal, hitObs, -1, -1, 0);
                if (nd->h_14 < bestDist) {
                    best = nd;
                    float tmp2 = nd->h_14;
                    bestDist = tmp2;
                }
                int cnt = obs[hitObs]->count;
                int half = cnt / 2;
                int a = hitVert - 1;
                if (a < 0)
                    a = cnt - 1;
                int b = hitVert;
                Node_496480* na = nd;
                Node_496480* nb = nd;
                for (int k = half; k > 0; k--) {
                    if (na)
                        na = Add_495AD0(0, 1, na, &obs[hitObs]->pts[a], &goal, hitObs, a, -1, 0);
                    if (nb)
                        nb = Add_495AD0(0, 1, nb, &obs[hitObs]->pts[b], &goal, hitObs, b, -1, 0);
                    if (--a < 0)
                        a = cnt - 1;
                    if (++b >= cnt)
                        b = 0;
                }
                if (cnt % 2 == 1) {
                    if (na && (!nb || NG496480(na) < nb->g_18))
                        Add_495AD0(0, 1, na, &obs[hitObs]->pts[a], &goal, hitObs, a, -1, 0);
                    else if (nb)
                        Add_495AD0(0, 1, nb, &obs[hitObs]->pts[b], &goal, hitObs, b, -1, 0);
                }
            }
        }
    }
done:
    node = best;
finish:
    int result = 3;
    if (node || flag19) {
        if (found || !flag19 || (node && D2P_496480(&path->pts[path->count - 1], &goal) > D2N_496480(node, &goal))) {
            path->count = 0;
            Build_497C80(path, node, p7, p10, p11, p12);
            if (found) {
                result = 1;
                if (goalIdx < 0)
                    goto cleanup;
                Path_496480* gpath = &c4[goalIdx];
                for (int i = gpath->count - 2; i >= 0; i--)
                    path->Append_4A6FF0(&gpath->pts[i]);
                if (!flag1a)
                    goto cleanup;
                int j = path->count - 1;
                map->Line_49BF00(path->pts[j].x, path->pts[j].z, path->pts[j - 1].x, path->pts[j - 1].z, p7);
                map->Scan_49CF60(path->pts[j].x, path->pts[j].z, path->pts[j - 1].x, path->pts[j - 1].z, 0x40,
                                 &nHits, hits, maxHits, p10, p11, p12);
                if (!(nHits > 1 || nHits == 1 && hits[0]->id != targetId))
                    goto cleanup;
                path->Truncate_4A7060(j);
            }
        }
        result = 2;
        {
            Vector3* last = &path->pts[path->count - 1];
            float t = last->x - start.x;
            *(int*)&t &= 0x7fffffff;
            if (t < g_61d998) {
                t = last->z - start.y;
                *(int*)&t &= 0x7fffffff;
                if (t < g_61d998) {
                    path->count = 0;
                    result = 3;
                }
            }
            if (D2P_496480(last, &goal) >= (sx - gx) * (sx - gx) + (sy - gy) * (sy - gy)) {
                path->count = 0;
                result = 3;
            }
        }
    }
cleanup:
    map->Reset_49BCC0();
    map->Set_49C2F0(0, 0.0f);
    return result;
}
#endif // MATCHED_NATIVE

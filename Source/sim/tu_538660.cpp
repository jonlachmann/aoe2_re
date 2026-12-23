// S538660 — AI resource-site tracker (methods 0x538660..0x539980), moved out
// of free_sim.cpp. Layout and notes: sim/S538660.hpp.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "engine-late/C_vt62C9CC.hpp"
#include "sim/S538660.hpp"


// 0x538660 — initialiser: clear everything, cache eight of the owner's
// resource totals (+0xA8 floats) as ints, then 0x538B50(a2) when a2 >= 0.
MATCH_FUNC(0x538660)
S538660* S538660::Init_538660(Own538660* owner, int a2)
{
    owner_08 = owner;
    pts_00 = 0;
    f04 = 0;
    f0c = 0;
    count_10 = 0;
    cap_14 = 0;
    f18 = 0;
    f1c = 0;
    f20 = 0;
    f24 = 0;
    f28 = 0;
    f2c = 0;
    f30 = 0;
    f34 = 0;
    f38 = 0;
    f3c = 0;
    f40 = 0;
    f4c = 0;
    f50 = 0;
    f54 = 0;
    f58 = 0;
    fbc = 0;
    fc0 = 0;
    fc4 = 0;
    wc8 = 0;
    wca = 0;
    for (int i = 0; i < 8; i++) {
        w5c[i] = 0;
        d6c[i] = 0;
        w8c[i] = 0;
        d9c[i] = 0;
    }
    f2c = (int)owner_08->res_a8->f[0x50 / 4];
    f30 = (int)owner_08->res_a8->f[0x2a8 / 4];
    f1c = (int)owner_08->res_a8->f[0xac / 4];
    f20 = (int)owner_08->res_a8->f[0x2b0 / 4];
    f34 = (int)owner_08->res_a8->f[0x268 / 4];
    f38 = (int)owner_08->res_a8->f[0x260 / 4];
    f24 = (int)owner_08->res_a8->f[0x26c / 4];
    f28 = (int)owner_08->res_a8->f[0x264 / 4];
    if (a2 >= 0)
        Load_538B50(a2);
    return this;
}

// 0x5387B0 — free the point array and every site node.
MATCH_FUNC(0x5387B0)
void S538660::Free_5387B0()
{
#ifndef MATCHED_NATIVE
    if (pts_00)
        free_5F90B0(pts_00);
    while (f04) {
        S539870Node* n = f04;
        f04 = (S539870Node*)(PTRINT)n->field_18;
        free_5F90B0(n);
    }
#endif
}

// 0x5387F0 — save: marker, point count/+0x0C/capacity, marker, the points
// (x and y from 10.57, x only before; one byte before 9.83), the site nodes
// (count, then key/id/+0x0C/+0x10/+0x14 (a byte before 9.35)/time), the
// counters and per-resource tables, marker.
#ifndef MATCHED_NATIVE
extern void __cdecl sub_4BEBD0(PTRINT fd, void* buf, int n); // write
extern float g_save_version_6611fc;                                      // data file version
extern char g_save_marker_0b_655f90;
extern char g_save_marker_16_655f91;
extern char g_save_marker_21_655f92;
#endif
MATCH_FUNC(0x5387F0)
void S538660::Save_5387F0(int fd)
{
#ifndef MATCHED_NATIVE
    sub_4BEBD0(fd, &g_save_marker_0b_655f90, 1);
    sub_4BEBD0(fd, &count_10, 4);
    sub_4BEBD0(fd, &f0c, 4);
    sub_4BEBD0(fd, &cap_14, 4);
    sub_4BEBD0(fd, &g_save_marker_16_655f91, 1);
    int i;
    if (g_save_version_6611fc >= 10.57f) {
        for (i = 0; i < count_10; i++) {
            sub_4BEBD0(fd, &pts_00[i].x, 2);
            sub_4BEBD0(fd, &pts_00[i].y, 2);
        }
    } else if (g_save_version_6611fc >= 9.83f) {
        for (i = 0; i < count_10; i++)
            sub_4BEBD0(fd, &pts_00[i], 2);
    } else {
        for (i = 0; i < count_10; i++)
            sub_4BEBD0(fd, &pts_00[i], 1);
    }
    int n = 0;
    S539870Node* p;
    for (p = f04; p; p = p->field_18)
        n++;
    sub_4BEBD0(fd, &n, 4);
    for (p = f04; p; p = p->field_18) {
        sub_4BEBD0(fd, &p->key_0, 1);
        sub_4BEBD0(fd, &p->id_04, 4);
        sub_4BEBD0(fd, &p->f0c, 4);
        sub_4BEBD0(fd, &p->f10, 4);
        if (g_save_version_6611fc >= 9.35f)
            sub_4BEBD0(fd, &p->f14, 4);
        else
            sub_4BEBD0(fd, &p->f14, 1);
        if (g_save_version_6611fc >= 9.83f)
            sub_4BEBD0(fd, &p->time_08, 4);
        else
            sub_4BEBD0(fd, &p->time_08, 4);
    }
    sub_4BEBD0(fd, &f1c, 4);
    sub_4BEBD0(fd, &f20, 4);
    sub_4BEBD0(fd, &f24, 4);
    sub_4BEBD0(fd, &f28, 4);
    sub_4BEBD0(fd, &f2c, 4);
    sub_4BEBD0(fd, &f30, 4);
    sub_4BEBD0(fd, &f34, 4);
    sub_4BEBD0(fd, &f38, 4);
    sub_4BEBD0(fd, &f3c, 4);
    sub_4BEBD0(fd, &f40, 4);
    sub_4BEBD0(fd, &pad_44[0], 4);
    sub_4BEBD0(fd, &pad_44[4], 4);
    sub_4BEBD0(fd, &f4c, 4);
    sub_4BEBD0(fd, &f50, 4);
    sub_4BEBD0(fd, &f18, 4);
    sub_4BEBD0(fd, &f54, 4);
    sub_4BEBD0(fd, &f58, 4);
    for (i = 0; i < 8; i++)
        sub_4BEBD0(fd, &w5c[i], 2);
    for (i = 0; i < 8; i++)
        sub_4BEBD0(fd, &d6c[i], 4);
    for (i = 0; i < 8; i++)
        sub_4BEBD0(fd, &w8c[i], 2);
    for (i = 0; i < 8; i++)
        sub_4BEBD0(fd, &d9c[i], 4);
    sub_4BEBD0(fd, &fbc, 4);
    sub_4BEBD0(fd, &fc0, 4);
    sub_4BEBD0(fd, &fc4, 4);
    sub_4BEBD0(fd, &wc8, 2);
    sub_4BEBD0(fd, &wca, 2);
    sub_4BEBD0(fd, &g_save_marker_21_655f92, 1);
#endif
}

// 0x538B50 — load what 0x5387F0 saved (from 9.28 on with the markers): the
// point array (allocated at the saved capacity), the site nodes (appended in
// order; fields missing from older versions are zeroed), the counters (from
// 10.57) and the per-resource tables (from 10.83; each table's reads all land
// in its first element, an original bug).
#ifndef MATCHED_NATIVE
extern void __cdecl sub_4BE980(int fd, void* buf, int n); // read
extern char g_load_marker_740990;
#endif
MATCH_FUNC(0x538B50)
void S538660::Load_538B50(int fd)
{
#ifndef MATCHED_NATIVE
    if (g_save_version_6611fc >= 9.28f)
        sub_4BE980(fd, &g_load_marker_740990, 1);
    sub_4BE980(fd, &count_10, 4);
    sub_4BE980(fd, &f0c, 4);
    sub_4BE980(fd, &cap_14, 4);
    if (g_save_version_6611fc >= 9.28f)
        sub_4BE980(fd, &g_load_marker_740990, 1);
    pts_00 = (Pt538660*)calloc_5F8FF0(cap_14, 4);
    int i;
    if (g_save_version_6611fc >= 10.57f) {
        for (i = 0; i < count_10; i++) {
            sub_4BE980(fd, &pts_00[i].x, 2);
            sub_4BE980(fd, &pts_00[i].y, 2);
        }
    } else if (g_save_version_6611fc >= 9.83f) {
        for (i = 0; i < count_10; i++)
            sub_4BE980(fd, &pts_00[i], 2);
    } else {
        for (i = 0; i < count_10; i++)
            sub_4BE980(fd, &pts_00[i], 1);
    }
    int n;
    S539870Node** pp = &f04;
    sub_4BE980(fd, &n, 4);
    for (; n > 0; n--) {
        S539870Node* p = (S539870Node*)calloc_5F8FF0(1, 0x1c);
        sub_4BE980(fd, &p->key_0, 1);
        sub_4BE980(fd, &p->id_04, 4);
        if (g_save_version_6611fc >= 9.32f) {
            sub_4BE980(fd, &p->f0c, 4);
            sub_4BE980(fd, &p->f10, 4);
        } else {
            p->f0c = 0;
            p->f10 = 0;
        }
        if (g_save_version_6611fc >= 9.35f)
            sub_4BE980(fd, &p->f14, 4);
        else if (g_save_version_6611fc >= 9.34f)
            sub_4BE980(fd, &p->f14, 1);
        else
            p->f14 = 0;
        if (g_save_version_6611fc >= 9.83f)
            sub_4BE980(fd, &p->time_08, 4);
        else if (g_save_version_6611fc >= 9.37f)
            sub_4BE980(fd, &p->time_08, 4);
        else
            p->time_08 = 0;
        *pp = p;
        pp = &p->field_18;
    }
    if (g_save_version_6611fc >= 10.57f) {
        sub_4BE980(fd, &f1c, 4);
        sub_4BE980(fd, &f20, 4);
        sub_4BE980(fd, &f24, 4);
        sub_4BE980(fd, &f28, 4);
        sub_4BE980(fd, &f2c, 4);
        sub_4BE980(fd, &f30, 4);
        sub_4BE980(fd, &f34, 4);
        sub_4BE980(fd, &f38, 4);
        sub_4BE980(fd, &f3c, 4);
        sub_4BE980(fd, &f40, 4);
        sub_4BE980(fd, &pad_44[0], 4);
        sub_4BE980(fd, &pad_44[4], 4);
        sub_4BE980(fd, &f4c, 4);
        sub_4BE980(fd, &f50, 4);
        sub_4BE980(fd, &f18, 4);
    }
    if (g_save_version_6611fc >= 10.83f) {
        sub_4BE980(fd, &f54, 4);
        sub_4BE980(fd, &f58, 4);
        for (i = 0; i < 8; i++)
            sub_4BE980(fd, w5c, 2);
        for (i = 0; i < 8; i++)
            sub_4BE980(fd, d6c, 4);
        for (i = 0; i < 8; i++)
            sub_4BE980(fd, w8c, 2);
        for (i = 0; i < 8; i++)
            sub_4BE980(fd, d9c, 4);
        sub_4BE980(fd, &fbc, 4);
        sub_4BE980(fd, &fc0, 4);
        sub_4BE980(fd, &fc4, 4);
        sub_4BE980(fd, &wc8, 2);
        sub_4BE980(fd, &wca, 2);
    }
    if (g_save_version_6611fc >= 9.28f)
        sub_4BE980(fd, &g_load_marker_740990, 1);
#endif
}

// 0x538F90 — per-tick update: every world interval add the owner's position
// as a point, accumulate the resource deltas (+0xC0/+0xC4/+0xC8/+0xCA, rate
// sum +0xBC) while the gather rate is high, otherwise report the best of the
// eight per-resource rates as a kind-11 site (0x5397F0); then re-snapshot.
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
MATCH_FUNC(0x538F90)
void S538660::Update_538F90()
{
    int on = 0;
    f18++;
    int n = ((TRIBE_World*)g_game_6645c4->world_41C)->file_26c[0];
    if (f18 < n)
        return;
    f18 -= n;
    Res538660* res = owner_08->res_a8;
    if (res->f[0x94 / 4] + res->f[0xa0 / 4] < 0.0f)
        Add_539720(0, 0, 0);
    else
        Add_539720(0, (short)res->f[0x94 / 4], (short)res->f[0xa0 / 4]);
    res = owner_08->res_a8;
    int d2c = (int)res->f[0x50 / 4] - f2c;
    int d30 = (int)res->f[0x2a8 / 4] - f30;
    int d1c = (int)res->f[0xac / 4] - f1c;
    int d20 = (int)res->f[0x2b0 / 4] - f20;
    int d34 = (int)res->f[0x268 / 4] - f34;
    int d38 = (int)res->f[0x260 / 4] - f38;
    int d24 = (int)res->f[0x26c / 4] - f24;
    int d28 = (int)res->f[0x264 / 4] - f28;
    int cnt = f54 + f58;
    float rate;
    float total;
    if (cnt > 0) {
        float fn = (float)cnt;
        rate = (float)(d30 + d20) / fn;
        total = (float)(d28 + d38 + d20 + d30) / fn;
    } else {
        rate = 0.0f;
        total = 0;
    }
    if (rate >= 0.12)
        on = 1;
    if (f50 == 0) {
        if (on == 1) {
            f50 = on;
            fc0 += d38 + d30;
            fc4 += d28 + d20;
            wc8 += d2c + d34;
            wca += d1c + d24;
            fbc = total + fbc;
        }
    } else if (on == 1) {
        fc0 += d38 + d30;
        fc4 += d28 + d20;
        wc8 += d2c + d34;
        wca += d1c + d24;
        fbc = total + fbc;
    } else {
        float sum = fbc;
        if (sum >= 0.15) {
            float fcnt = (float)cnt;
            float r0 = (float)((int)res->f[0x1f8 / 4] + (int)res->f[0x1b8 / 4] - d9c[0] - d6c[0]) / fcnt;
            float r1 = (float)((int)res->f[0x1fc / 4] + (int)res->f[0x1bc / 4] - d9c[1] - d6c[1]) / fcnt;
            float r2 = (float)((int)res->f[0x200 / 4] + (int)res->f[0x1c0 / 4] - d9c[2] - d6c[2]) / fcnt;
            float r3 = (float)((int)res->f[0x204 / 4] + (int)res->f[0x1c4 / 4] - d9c[3] - d6c[3]) / fcnt;
            float r4 = (float)((int)res->f[0x208 / 4] + (int)res->f[0x1c8 / 4] - d9c[4] - d6c[4]) / fcnt;
            float r5 = (float)((int)res->f[0x20c / 4] + (int)res->f[0x1cc / 4] - d9c[5] - d6c[5]) / fcnt;
            float r6 = (float)((int)res->f[0x210 / 4] + (int)res->f[0x1d0 / 4] - d9c[6] - d6c[6]) / fcnt;
            float r7 = (float)((int)res->f[0x214 / 4] + (int)res->f[0x1d4 / 4] - d9c[7] - d6c[7]) / fcnt;
            int best = 0;
            float max = 0.0f;
            if (r0 > max) { max = r0; best = 1; }
            if (r1 > max) { max = r1; best = 2; }
            if (r2 > max) { max = r2; best = 3; }
            if (r3 > max) { max = r3; best = 4; }
            if (r4 > max) { max = r4; best = 5; }
            if (r5 > max) { max = r5; best = 6; }
            if (r6 > max) { max = r6; best = 7; }
            if (r7 > max) { max = r7; best = 8; }
            AddSite_5397F0(11, (float)best, sum, 0);
        }
        f50 = 0;
        fc0 = 0;
        fc4 = 0;
        wc8 = 0;
        wca = 0;
        fbc = 0;
    }
    f1c = (int)owner_08->res_a8->f[0xac / 4];
    f20 = (int)owner_08->res_a8->f[0x2b0 / 4];
    f24 = (int)owner_08->res_a8->f[0x26c / 4];
    f28 = (int)owner_08->res_a8->f[0x264 / 4];
    f2c = (int)owner_08->res_a8->f[0x50 / 4];
    f30 = (int)owner_08->res_a8->f[0x2a8 / 4];
    f34 = (int)owner_08->res_a8->f[0x268 / 4];
    f38 = (int)owner_08->res_a8->f[0x260 / 4];
    f54 = (int)owner_08->res_a8->f[0x290 / 4];
    f58 = (int)owner_08->res_a8->f[0x294 / 4];
    if (f50 == 0) {
        d6c[0] = (int)owner_08->res_a8->f[0x1b8 / 4];
        d6c[1] = (int)owner_08->res_a8->f[0x1bc / 4];
        d6c[2] = (int)owner_08->res_a8->f[0x1c0 / 4];
        d6c[3] = (int)owner_08->res_a8->f[0x1c4 / 4];
        d6c[4] = (int)owner_08->res_a8->f[0x1c8 / 4];
        d6c[5] = (int)owner_08->res_a8->f[0x1cc / 4];
        d6c[6] = (int)owner_08->res_a8->f[0x1d0 / 4];
        d6c[7] = (int)owner_08->res_a8->f[0x1d4 / 4];
        d9c[0] = (int)owner_08->res_a8->f[0x1f8 / 4];
        d9c[1] = (int)owner_08->res_a8->f[0x1fc / 4];
        d9c[2] = (int)owner_08->res_a8->f[0x200 / 4];
        d9c[3] = (int)owner_08->res_a8->f[0x204 / 4];
        d9c[4] = (int)owner_08->res_a8->f[0x208 / 4];
        d9c[5] = (int)owner_08->res_a8->f[0x20c / 4];
        d9c[6] = (int)owner_08->res_a8->f[0x210 / 4];
        d9c[7] = (int)owner_08->res_a8->f[0x214 / 4];
    }
}

// 0x539720 — append a point (grow by 60 when full); `skip` only counts it.
#include <string.h>
#pragma intrinsic(memcpy)
MATCH_FUNC(0x539720)
void S538660::Add_539720(char skip, float x, float y)
{
    if (count_10 >= cap_14) {
        int old = cap_14;
        cap_14 = old + 0x3c;
        Pt538660* p = (Pt538660*)calloc_5F8FF0(old + 0x3c, 4);
        if (old > 0) {
            memcpy(p, pts_00, old * 4);
            free_5F90B0(pts_00);
        }
        pts_00 = p;
    }
    if (!skip) {
        pts_00[count_10].x = (short)x;
        pts_00[count_10].y = (short)y;
    }
    count_10++;
}
#pragma function(memcpy)

// 0x5397A0 — point i as floats (only checked when `raw`); 0 when out of range.
MATCH_FUNC(0x5397A0)
int S538660::Get_5397A0(char raw, int i, float* x, float* y)
{
    if (i >= count_10 || i < 0)
        return 0;
    if (!raw) {
        *x = pts_00[i].x;
        *y = pts_00[i].y;
    }
    return 1;
}

// 0x5397F0 — when points exist, push a new site node (id = point count,
// stamped with the world time) on the list; kind 11 nodes then trim the list.
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
MATCH_FUNC(0x5397F0)
void S538660::AddSite_5397F0(char mode, float a2, float a3, unsigned char a4)
{
#ifndef MATCHED_NATIVE
    if (count_10 > 0) {
        S539870Node* n = (S539870Node*)calloc_5F8FF0(1, 0x1c);
        n->field_18 = f04;
        n->id_04 = count_10;
        int t = g_game_6645c4->world_41C->world_time_10;
        n->f0c = a2;
        n->f10 = a3;
        n->time_08 = t;
        n->key_0 = mode;
        n->f14 = (float)a4;
        f04 = (S539870Node*)(PTRINT)n;
        if (mode == 11)
            Trim_539980(n);
    }
#endif
}

MATCH_FUNC(0x539870)
S539870Node* S539870::Find_539870(unsigned char key)
{
    S539870Node* p = field_4;
    for (;;) {
        if (p == 0)
            return 0;
        if (p->key_0 == key)
            return p;
        p = p->field_18;
    }
}

MATCH_FUNC(0x539890)
char S539890::Find_539890(int a2, PTRINT* a3)
{
    int* v3 = this->head;
    int v4 = 1;
    if (v3) {
        while (v3) {
            if (v4 == a2) {
                *a3 = (PTRINT)v3;
                return 1;
            }
            v3 = *(int**)((char*)v3 + 24);
            ++v4;
        }
    }
    *a3 = 0;
    return 0;
}

MATCH_FUNC(0x5398D0)
char S5398D0::Find_5398D0(int a2, PTRINT* a3)
{
    int* v3 = this->head;
    if (v3) {
        while (v3) {
            if (*(int*)((char*)v3 + 4) == a2) {
                *a3 = (PTRINT)v3;
                return 1;
            }
            v3 = *(int**)((char*)v3 + 24);
        }
    }
    *a3 = 0;
    return 0;
}

// 0x539910 — 1-based position of the first site node with this id and the
// number of such nodes; -1/-1 and 0 when there is none.
MATCH_FUNC(0x539910)
char S538660::Count_539910(int id, int* first, char* count)
{
    int cnt = 0;
    int found = 0;
    int seen = 0;
    int idx = 1;
    S539870Node* n = f04;
    while (n) {
        if (n->id_04 == id) {
            found = 1;
            cnt++;
            if (seen != 1) {
                seen = 1;
                *first = idx;
            }
        }
        n = n->field_18;
        idx++;
    }
    if (found == 1) {
        *count = (char)cnt;
        return 1;
    }
    *first = -1;
    *count = -1;
    return 0;
}

// p re-reads the list head (`p = f04`, not `p = prev`): with the copy VC6
// tested prev before the bestD store.
// 0x539980 — new kind-11 node n (list head): with more than three kind-11
// nodes, drop the one among the first three whose +0x10 is furthest below
// n's; if none is below, drop n itself.
MATCH_FUNC(0x539980)
char S538660::Trim_539980(S539870Node* n)
{
#ifndef MATCHED_NATIVE
    char found = 0;
    int cnt = 0;
    S539870Node* best = 0;
    S539870Node* p;
    for (p = f04; p; p = p->field_18)
        if (p->key_0 == 11)
            cnt++;
    n->f14 = 1.0f;
    if (cnt <= 3)
        return 1;
    S539870Node* prev = f04;
    int k = 0;
    p = f04;
    float bestD = (float)k;
    S539870Node* bestPrev = prev;
    while (p) {
        if (k >= 3)
            break;
        if (p->key_0 == 11) {
            k++;
            if (p->f10 < n->f10) {
                float d = n->f10 - p->f10;
                if (d > bestD) {
                    bestD = d;
                    best = p;
                    bestPrev = prev;
                    found = 1;
                }
            }
        }
        prev = p;
        p = p->field_18;
    }
    if (found == 1) {
        bestPrev->field_18 = best->field_18;
        free_5F90B0(best);
        return 1;
    }
    f04 = (S539870Node*)(PTRINT)n->field_18;
    free_5F90B0(n);
#endif
    return 0;
}

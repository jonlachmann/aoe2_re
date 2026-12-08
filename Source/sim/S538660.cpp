// S538660 — AI resource-site tracker (methods 0x538660..0x539980), moved out
// of free_sim.cpp. Layout and notes: sim/S538660.hpp.
#include "Function.hpp"
#include "sim/S538660.hpp"

extern int __cdecl sub_5F8FF0(int a1, int a2);
extern void __cdecl sub_5F90B0(void* p);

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
        M_538B50(a2);
    return this;
}

// 0x5387B0 — free the point array and every site node.
MATCH_FUNC(0x5387B0)
void S538660::Free_5387B0()
{
#ifndef MATCHED_NATIVE
    if (pts_00)
        sub_5F90B0(pts_00);
    while (f04) {
        S539870Node* n = (S539870Node*)f04;
        f04 = (int)n->field_18;
        sub_5F90B0(n);
    }
#endif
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
        Pt538660* p = (Pt538660*)sub_5F8FF0(old + 0x3c, 4);
        if (old > 0) {
            memcpy(p, pts_00, old * 4);
            sub_5F90B0(pts_00);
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
char S539890::Find_539890(int a2, int* a3)
{
    int* v3 = this->head;
    int v4 = 1;
    if (v3) {
        while (v3) {
            if (v4 == a2) {
                *a3 = (int)v3;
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
char S5398D0::Find_5398D0(int a2, int* a3)
{
    int* v3 = this->head;
    if (v3) {
        while (v3) {
            if (*(int*)((char*)v3 + 4) == a2) {
                *a3 = (int)v3;
                return 1;
            }
            v3 = *(int**)((char*)v3 + 24);
        }
    }
    *a3 = 0;
    return 0;
}

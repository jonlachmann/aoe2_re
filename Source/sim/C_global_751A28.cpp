// C_global_751A28 — global object at 0x751A28 (see the header).
#include "Function.hpp"
#include "sim/C_global_751A28.hpp"

extern void* __cdecl sub_5F8F60(int size);   // operator new
extern void __cdecl sub_5F90B0(void* p);     // operator delete

// 0x5685F0 — score every candidate for the AI: missing objects score 0;
// close-range special cases (wonders 0x3B in regicide-style games, allied
// docks/fishing, sn 0x6A) score 100/99.9; otherwise 25 points per axis by
// the normalised position plus 25 for the +0x1C flag (the y axis reuses the
// x term, as in the original); class 0x1B caps a perfect score at 99.
// local view kept: the object/AI fields used here are not modelled in their headers.
// WIP: (1) scratch regs in the owner-table block (orig edx/al/ecx=ai+pid, ours
// eax/cl/eax; tried a char local, ai[pid + 0x130c] forms); (2) the total
// spill: the original stores tot to the dead `ai` arg slot (fst [esp+0x28])
// and reloads it for the class-0x1B check; ours keeps it in st0 (tried split
// if/goto forms, literal 100.0f, !(tot <)). W5-11: the `tot +=` chain fixed
// the z,x,flag,y summation order (one expression was reassociated).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "sim/C_cluster_55FA40.hpp"
struct Type5685F0 { char pad_00[0x10]; short id_10; char pad_12[4]; short class_16; };
struct Owner5685F0 { char pad_00[0x9c]; int id_9c; };
struct Obj5685F0 { char pad_00[8]; Type5685F0* type_08; Owner5685F0* owner_0c; };
extern float g_61d990;   // 100.0f
static inline C_vt62D238* W() { return g_6645c4->world_41C; }
WIP_FUNC(0x5685F0)
void C_global_751A28::Score_5685F0(C_cluster_55FA40* ai)
{
    int i = 0;
    C_vt62C1E0* g = g_6645c4;
    float dx = maxx_04 - minx_00;
    float dy = maxy_0c - miny_08;
    float dz = maxz_14 - minz_10;
    float tot;
    if (count_d018 <= 0)
        return;
    do {
        Cand751A28* c = &cands_18[i];
        Obj5685F0* o = (Obj5685F0*)W()->GetObject_5EA420(c->id_0);
        if (!o) {
            *(int*)&c->total_30 = (int)o;
            goto next;
        }
        if (c->x_10 < 3.4028235e+38f) {
            if (g->Get_5BB150() == 1 && o->type_08->class_16 == 0x3b) {
                c->total_30 = 100.0f;
                goto next;
            }
            char* t = (char*)ai + o->owner_0c->id_9c;
            if (t[0x130c] == 1 && (o->type_08->class_16 == 0x2b || o->type_08->id_10 == 0x68)) {
                Rec55FA40* r = ai->Find_55F970(c->id_4);
                if (r && r->f28 == 1)
                    c->total_30 = 100.0f;
                else
                    c->total_30 = 99.9f;
                goto next;
            }
            if (t[0x1315] == 1 && o->type_08->id_10 == 0x114) {
                c->total_30 = 100.0f;
                goto next;
            }
            if (o->type_08->id_10 == 0x68 && ai->player_100->attrs.Get_579640(0x6a) == 1) {
                c->total_30 = 100.0f;
                goto next;
            }
        }
        if (dx < 1e-07f)
            c->sx_20 = 25.0f;
        else
            c->sx_20 = 25.0f - (c->x_10 - minx_00) / dx * 25.0f;
        if (dy < 1e-07f)
            c->sy_24 = 25.0f;
        else
            c->sy_24 = 25.0f - (c->x_10 - minx_00) / dx * 25.0f;
        if (dz < 1e-07f)
            c->sz_28 = 25.0f;
        else
            c->sz_28 = 25.0f - (c->z_18 - minz_10) / dz * 25.0f;
        if (c->f1c == 1)
            c->sflag_2c = 25.0f;
        else
            c->sflag_2c = 0;
        tot = c->sz_28;
        tot += c->sx_20;
        tot += c->sflag_2c;
        tot += c->sy_24;
        c->total_30 = tot;
        if (o->type_08->class_16 == 0x1b && tot >= g_61d990)
            c->total_30 = 99.0f;
next:
        i++;
    } while (i < count_d018);
}
#endif

// 0x568840 — order the candidates into +0xD01C: first those scoring >= 100,
// then six passes over the +0x1C / +0x0C / +0x08 flag combinations, each pass
// picking the best remaining total until none qualifies.
#include <string.h>
extern char g_75fa54[0x80];   // per-candidate "already ordered" flags
#pragma intrinsic(memset)
MATCH_FUNC(0x568840)
void C_global_751A28::Order_568840(C_cluster_55FA40* ai)
{
    int j = 0;
    memset(g_75fa54, 0, sizeof(g_75fa54));
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->total_30 < 100.0f)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 0 || c->flag_c == 1 || c->f8 == 0)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 0 || c->flag_c == 1 || c->f8 == 1)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 0 || c->flag_c == 0 || c->f8 == 0)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 1 || c->flag_c == 1 || c->f8 == 0)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 1 || c->flag_c == 1 || c->f8 == 1)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
    while (j < count_d018) {
        float best = 0.0f;
        int bi = -1;
        for (int k = 0; k < count_d018; k++) {
            Cand751A28* c = &cands_18[k];
            if (g_75fa54[k] == 1 || c->f1c == 1 || c->flag_c == 0 || c->f8 == 0)
                continue;
            if (best < c->total_30 || bi == -1) {
                best = c->total_30;
                bi = k;
            }
        }
        if (bi == -1)
            break;
        order_d01c[j] = bi;
        g_75fa54[bi] = 1;
        j++;
    }
}
#pragma function(memset)

// 0x568C30 — append a record, growing to 10 / doubling when full.
MATCH_FUNC(0x568C30)
int C_global_751A28::Add_568C30(int a, int b, int c, int d)
{
    if (count_e020 >= cap_e024 || cap_e024 == 0) {
        if (cap_e024 == 0 && !Grow_568CF0(10))
            return 0;
        if (!Grow_568CF0(cap_e024 * 2))
            return 0;
    }
    recs_e01c[count_e020].a = a;
    recs_e01c[count_e020].b = b;
    recs_e01c[count_e020].c = c;
    recs_e01c[count_e020].d = d;
    count_e020++;
    return 1;
}

// 0x568CF0 — grow the record array to n entries (copying the live ones).
MATCH_FUNC(0x568CF0)
int C_global_751A28::Grow_568CF0(int n)
{
    if (n > 0 && cap_e024 < n) {
        Rec751A28* p = (Rec751A28*)sub_5F8F60(n * 16);
        if (p) {
            int i = 0;
            if (recs_e01c) {
                for (; i < count_e020; i++)
                    p[i] = recs_e01c[i];
                sub_5F90B0(recs_e01c);
            }
            recs_e01c = p;
            cap_e024 = n;
            return 1;
        }
    }
    return 0;
}

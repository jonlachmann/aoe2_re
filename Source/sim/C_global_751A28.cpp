// C_global_751A28 — global object at 0x751A28 (see the header).
#include "Function.hpp"
#include "sim/C_global_751A28.hpp"

extern void* __cdecl sub_5F8F60(int size);   // operator new
extern void __cdecl sub_5F90B0(void* p);     // operator delete

// 0x5680B0 — append a candidate for object o (AI record `rec`): its id, the
// class flags (+0x0C wonders/0x27, +0x08 not a dock/fishing type), its
// distance to pos (+0x18), the summed threat ratio of the n ids (+0x10:
// hp / sum of distance-over-attack terms), the same over the `list` units
// for every id (+0x14) and whether o stands in the first id's zone (+0x1C);
// the min/max of +0x10/+0x14/+0x18 are tracked at +0x00..+0x14.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "sim/C_cluster_55FA40.hpp"
#include "app/C_vt61CE24.hpp"
#include "ui/C_vt621200.hpp"   // folded: Type5680B0
// The 0x52BDA0 unit AI object: slot +0xC0 asks whether it knows id.
class AI5680B0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f();
    virtual int Knows_C0(int id, int a2);   // +0xC0
};
extern float g_61d998;   // 1e-7
extern float g_61e0d4;   // 0.1
static inline RGE_Game_World* W5680B0() { return g_game_6645c4->world_41C; }
// List55FA40::Ref with the grow test inverted (the 0x56A0A0 layout).
static inline int& Ref5680B0(List55FA40* l, int i)
{
    if (i > l->cap - 1) {
        int n = i + 1;
        int nc;
        if (n >= l->cap)
            nc = (l->cap + 32 > n) ? l->cap + 32 : n;
        else
            nc = n;
        int* p = (int*)sub_5F8F60(nc * 4);
        if (p) {
            for (int k = 0; k < l->cap && k < nc; k++)
                p[k] = l->data[k];
            sub_5F90B0(l->data);
            l->data = p;
            l->cap = nc;
        }
    }
    return l->data[i];
}
#endif
// WIP: logic complete, instruction stream nearly identical; left: two frame-slot
// swaps (loop 1: orig counter [esp+0x14] and d in the dead pos home, ours the
// reverse; loop 2: d/i swapped), the esi/edi reloads after loop 1 sit in each
// arm of the sum test in the original, and one jcc chain after loop 2. Tried a
// function-scope d, pad scan 0..63 (no effect), permute.py 6x60 (87 lines).
WIP_FUNC(0x5680B0)
void C_global_751A28::Add_5680B0(int* ids, int n, List55FA40* list, float* pos, int zone,
                                 RGE_Action_Object* o, int rec)
{
#ifndef MATCHED_NATIVE
    if (!ids)
        return;
    if (n <= 0)
        return;
    if (!o)
        return;
    if (count_d018 >= 0x400)
        return;
    cands_18[count_d018].id_0 = o->id_04;
    cands_18[count_d018].id_4 = rec;
    if (o->master_08->cls_16 == 0x1b || o->master_08->cls_16 == 0x27)
        cands_18[count_d018].flag_c = 1;
    else
        cands_18[count_d018].flag_c = 0;
    RGE_Master_Static_Object* t = o->master_08;
    if ((t->cls_16 == 3 || t->cls_16 == 0x31)
        && (t->id_10 == 0x46 || t->id_10 == 0x232 || t->id_10 == 0x248 || t->id_10 == 0x67
            || t->id_10 == 0x32 || t->id_10 == 0xd1 || t->id_10 == 0x44))
        cands_18[count_d018].f8 = 0;
    else
        cands_18[count_d018].f8 = 1;
    cands_18[count_d018].z_18 = o->Dist_52B510(pos[0], pos[2], 0);
    if (cands_18[count_d018].z_18 < minz_10)
        minz_10 = cands_18[count_d018].z_18;
    if (cands_18[count_d018].z_18 > maxz_14)
        maxz_14 = cands_18[count_d018].z_18;
    RGE_Action_Object* first = 0;
    float sum = 0;
    int i;
    for (i = 0; i < n; i++) {
        RGE_Action_Object* u = W5680B0()->GetObject_5EA420(ids[i]);
        if (!u)
            continue;
        if (!first)
            first = u;
        float d = o->Get_4747F0((int)u);
        if (d <= g_61d998 && ((AI5680B0*)u->AI_52BDA0())->Knows_C0(o->id_04, 0) == 1)
            sum += o->hp_30 * 0.1f;
        else
            sum += d / u->Get_474800();
    }
    if (sum < g_61d998)
        cands_18[count_d018].x_10 = 3.4028235e+38f;
    else
        cands_18[count_d018].x_10 = o->hp_30 / sum;
    if (cands_18[count_d018].x_10 < minx_00)
        minx_00 = cands_18[count_d018].x_10;
    if (cands_18[count_d018].x_10 > maxx_04)
        maxx_04 = cands_18[count_d018].x_10;
    cands_18[count_d018].y_14 = 0;
    for (i = 0; i < n; i++) {
        RGE_Action_Object* u = W5680B0()->GetObject_5EA420(ids[i]);
        if (!u)
            continue;
        float s = 0;
        for (int j = 0; j < list->count; j++) {
            RGE_Action_Object* v = W5680B0()->GetObject_5EA420(Ref5680B0(list, j));
            if (!v || !v->AI_52BDA0())
                continue;
            float d = u->Get_4747F0((int)v);
            if (d <= g_61d998 && ((AI5680B0*)v->AI_52BDA0())->Knows_C0(u->id_04, 0) == 1)
                s += u->hp_30 * 0.1f;
            else
                s += d / v->Get_474800();
        }
        if (s < g_61d998) {
            cands_18[count_d018].y_14 = 3.4028235e+38f;
            break;
        }
        cands_18[count_d018].y_14 += u->hp_30 / s;
    }
    if (cands_18[count_d018].y_14 < g_61d998 && list->count <= 0)
        cands_18[count_d018].y_14 = 3.4028235e+38f;
    if (cands_18[count_d018].y_14 < miny_08)
        miny_08 = cands_18[count_d018].y_14;
    if (cands_18[count_d018].y_14 > maxy_0c)
        maxy_0c = cands_18[count_d018].y_14;
    if (first) {
        if ((unsigned char)first->Sound_52BDB0((int)o->world_x_38, (int)o->world_y_3c) != zone)
            cands_18[count_d018].f1c = 0;
        else
            cands_18[count_d018].f1c = 1;
    } else
        cands_18[count_d018].f1c = 0;
    count_d018++;
#endif
}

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
// W8 ralog: (1) is the colour order: t (prio 62) takes eax before the
// cross-block type_08 temp (prio 32, gets ecx); the original has them swapped.
// Tried a struct-array view (folds the byte compare, 73), a named type local,
// nested class/tot ifs: no change.
// W11: compare on c->total_30 (forwarded, same), block-scoped tot: no change.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "sim/C_cluster_55FA40.hpp"
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "sim/C_vt627094.hpp"   // folded: Obj5685F0
extern float g_61d990;   // 100.0f
static inline RGE_Game_World* W() { return g_game_6645c4->world_41C; }
// WIP: 29 instructions differ (was 31; permute: ternary for sflag_2c = f1c == 1 ? 25.0f : 0). Left: tot stays on x87 instead of spilling to dead ai slot + colour order.
// guided search 2026-12-17: blk 26 -> 22 via L229: ternary `c->f1c == 1 ? 25.0f : 0` -> if/else of two statements
// 2026-12-21 wave 3 (22 -> 6): the +0x1315 test indexes ai->a1315[player] (C_cluster_55FA40 header array)
// instead of the t pointer: (1) fixed. Left: (2) tot kept on x87 across the class-0x1B test (orig: fst to the dead
// ai arg slot, reload); 6 tail spellings (nested if, !(<), goto next, master local, else goto) no change.
// 2026-12-21 wave 4: `c->total_30 = 0;` gives the same `mov [esi+0x20],eax` as the old int-cast store.
// tot still stays on x87: tot = total re-read, chained `c->total_30 = tot = ...`, a float* to total,
// tot also assigned in the 0/100/99 paths, compare spellings, inline accessors at every member read: 6.
WIP_FUNC(0x5685F0)
void C_global_751A28::Score_5685F0(C_cluster_55FA40* ai)
{
    int i = 0;
    TRIBE_Game* g = g_game_6645c4;
    float dx = maxx_04 - minx_00;
    float dy = maxy_0c - miny_08;
    float dz = maxz_14 - minz_10;
    float tot;
    if (count_d018 <= 0)
        return;
    do {
        Cand751A28* c = &cands_18[i];
        RGE_Static_Object* o = W()->GetObject_5EA420(c->id_0);
        if (!o) {
            c->total_30 = 0;
            goto next;
        }
        if (c->x_10 < 3.4028235e+38f) {
            if (g->Get_5BB150() == 1 && o->master_08->cls_16 == 0x3b) {
                c->total_30 = 100.0f;
                goto next;
            }
            char* t = (char*)ai + o->owner_0c->player_id;
            if (t[0x130c] == 1 && (o->master_08->cls_16 == 0x2b || o->master_08->id_10 == 0x68)) {
                Rec55FA40* r = ai->Find_55F970(c->id_4);
                if (r && r->f28 == 1)
                    c->total_30 = 100.0f;
                else
                    c->total_30 = 99.9f;
                goto next;
            }
            if (ai->a1315[o->owner_0c->player_id] == 1 && o->master_08->id_10 == 0x114) {
                c->total_30 = 100.0f;
                goto next;
            }
            if (o->master_08->id_10 == 0x68 && ai->player_100->attrs.Get_579640(0x6a) == 1) {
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
        if (o->master_08->cls_16 == 0x1b && tot >= g_61d990)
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

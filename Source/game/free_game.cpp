// free_game — game-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4 (base C_vt61DF78)
extern "C" void* cv_s47_15e8;
extern "C" void* cv_s47_15f8;
extern "C" void* cv_s47_15fc;
extern "C" void* cv_s47_1604;
extern "C" void* cv_s47_1610;
extern "C" void* cv_config_ptr;
extern "C" int cv_ui_425650;
extern "C" int cv_ui_425680;
extern "C" int cv_ui_4256a0;

// 0x43E7D0 — clear 0x200 records of three dwords (stride 12) at 0x667958.
struct S43E7D0 {
public:
    int field_00;                 // +0
    int field_04;                 // +4
    int field_08;                 // +8
};
extern S43E7D0 g_667958[0x200];

void sub_43E7D0();

// 0x43E7C0 — tail-call forwarder to the array clear.
MATCH_FUNC(0x43E7C0)
void sub_43E7C0()
{
    sub_43E7D0();
}

MATCH_FUNC(0x43E7D0)
void sub_43E7D0()
{
    int n = 0x200;
    S43E7D0* p = &g_667958[0];
    do {
        p->field_00 = 0;
        p->field_04 = 0;
        p->field_08 = 0;
        ++p;
    } while (--n);
}

#ifndef MATCHED_NATIVE
#include <math.h>
#include "sim/C_cluster_5CFC50.hpp"
extern int g_667150;              // points in g_667958 (0x43E7F0 fills them)

// 0x43E7F0 — ring of points around the box a1..a2 (expanded by margin, one
// point per `step`), walked bottom/right/top/left into g_667958 (count
// g_667150); mode 1 rotates them by `rot` and offsets them; with `obj` the
// points its +0x130 test rejects are removed.
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
class R43E7F0 { public: float m[12]; int Reset_487580(); void Rotation_4875B0(float angle, Vector3* axis); Vector3 Mul_487670(const Vector3& v) const; };
class O43E7F0 {
public:
#define V4(n) virtual int v##n##_0(); virtual int v##n##_1(); virtual int v##n##_2(); virtual int v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10) V4(11) V4(12) V4(13)
    V4(14) V4(15) V4(16) V4(17) V4(18)
#undef V4
    virtual int Test_130(float x, float z, int a, int b);   // +0x130
};
extern Vector3 g_667958_43E7F0[0x200];
// WIP (81 diff lines, ours 672 vs 659 B): calls/loops/stores decode. Open:
// (1) VC6 threads each edge loop's i>=0x200 exit straight to the end, the
// original falls through every later `cmp i,0x200` guard (tried do/while,
// while, for with i++ in the body/header); (2) register roles in the
// prologue (orig lo=ebp, hi=esi); (3) the remove loop anchors on &pts[0].x,
// the original on &pts[0].z, and duplicates the g_667150 reload into both
// arms where the original reloads once at the join (`dec [g_667150]`).
// W9-5 (156 -> 65): own counters for edges 3/4 (`int j = i;`, `int k = j;`: the
// copies stop VC6 threading the i>=0x200 exits past later guards; one for edge 2
// too re-coalesces everything, 94), `i <= 0x1ff` in edge 1 (else threaded; gives
// jle for the original's jl), shift loop on g_667958_43E7F0 directly with the
// global bound (fixes count-down loop + `dec [g_667150]`). Left: hi = edi / &pts[i]
// = esi swapped (ralog: hi prio 74 < pointer temp 91), edge 1 jle, remove loop
// anchored on .x (original .z: [esi], [esi-8]), k++/esi+=0xc order.
// W11 (65 -> 52): a `float* pz = &pts[k - 1].z` read (x as pz[-2]) anchors the remove
// loop on .z like the original.
// W12 (76 -> 36): edge 1 bound `i < 0x200` (original's jl); guided on 36 no gain. Left:
// hi/&pts[i] esi/edi swap from the prologue on, `mov edi,1` hoisted above the remove
// loop's guard, inc edi/add esi order.
// 2026-12-20 (36 -> 35): logic fix, the left edge stops on `pts[k-1].z - half - step < lo->z -
// margin` (the original subtracts step, [esp+0x2c], not margin). ralog: the loop-1 &pts[i] temp
// (prio 115) is coloured before hi (84) and takes esi; the original gives hi esi.
// Then 35 -> 26: C2 strength-reduces pts[i] and pts[i - 1] (after the i++) into two pointer
// temps, and the original stores each edge's two fields through different ones: edge 1 and 3
// store .x before the increment and .z as pts[i - 1].z after it, edge 2 stores .z first and .x
// after (that also gives hi esi); the remove loop is 0-based (`k < count`, m = k + 1; VC6
// strength-reduces it to the original's k - 1 < count). Then 26 -> 12: edge 2 on its own
// counter `n` (stops the edge-1 i>=0x200 exit being threaded past edge 2's guard, with edge 1
// back on `i < 0x200` = the original's jl), .x/.z stored before n++. Left (12): edge 2 stores
// .x through the post-increment temp ([ecx-8]) and .z through a pre-increment temp anchored on
// .z (edi = &pts[i].z), and keeps its counter in edx (j copies it to edi); ours keeps one temp
// for both and n in edi. Tried 18 orders of the two stores around n++ and pointer forms.
WIP_FUNC(0x43E7F0)
void __cdecl sub_43E7F0(Vector3* lo, Vector3* hi, float step, float margin, O43E7F0* obj,
                        int a6, int a7, R43E7F0* rot, Vector3 d, int mode)
{
    Vector3* pts = g_667958_43E7F0;
    float half = step * 0.5f;
    g_667150 = 0;
    if (margin < 0.0f)
        margin = 0;
    pts[0].x = lo->x - half - margin;
    pts[0].z = lo->z - half - margin;
    int i = 1;
    do {
        pts[i].x = step + pts[i - 1].x;
        i++;
        pts[i - 1].z = lo->z - half - margin;
    } while (half + pts[i - 1].x <= margin + hi->x && i < 0x200);
    int n = i;
    for (; n < 0x200; ) {
        pts[n].x = half + hi->x + margin;
        pts[n].z = step + pts[n - 1].z;
        n++;
        if (half + pts[n - 1].z + margin > margin + hi->z)
            break;
    }
    int j = n;
    for (; j < 0x200; ) {
        pts[j].x = pts[j - 1].x - step;
        j++;
        pts[j - 1].z = half + hi->z + margin;
        if (pts[j - 1].x - half < lo->x - margin)
            break;
    }
    int k = j;
    for (; k < 0x200; k++) {
        if (pts[k - 1].z - half - step < lo->z - margin)
            break;
        pts[k].x = lo->x - half - margin;
        pts[k].z = pts[k - 1].z - step;
    }
    g_667150 = k;
    if (mode == 1) {
        for (int j = 0; j < g_667150; j++) {
            pts[j] = rot->Mul_487670(pts[j]);
            pts[j].x = d.x + pts[j].x;
            pts[j].y = d.y + pts[j].y;
            pts[j].z = d.z + pts[j].z;
        }
    }
    if (obj) {
        for (int k = 0; k < g_667150; ) {
            float* pz = &pts[k].z;
            if (!obj->Test_130(pz[-2], *pz, a6, a7)) {
                for (int m = k + 1; m < g_667150; m++)
                    g_667958_43E7F0[m - 1] = g_667958_43E7F0[m];
                g_667150--;
            } else {
                k++;
            }
        }
    }
}

// 0x43EA90 — index of the g_667958 point nearest to *p (-1 when none).
MATCH_FUNC(0x43EA90)
int __cdecl sub_43EA90(C_cluster_5CFC50* p)
{
    int best = -1;
    float best_d = 3.4028235e38f;
    for (int i = 0; i < g_667150; i++) {
        C_cluster_5CFC50 d;
        d = p->Sub_5CFC50(*(C_cluster_5CFC50*)&g_667958[i]);
        float len = (float)sqrt(d.x * d.x + d.z * d.z + d.y * d.y);
        if (len < best_d) {
            best_d = len;
            best = i;
        }
    }
    return best;
}
#endif

#include "game/S43F8C0.hpp"
// 0x43F8B0 — record vector ctor: empty, no storage.
MATCH_FUNC(0x43F8B0)
S43F8C0* S43F8C0::Init_43F8B0()
{
    count_00 = 0;
    cap_04 = 0;
    data_08 = 0;
    return this;
}

extern void __cdecl sub_5F90B0(void* p);
// 0x43F8C0..0x43F9F0 — the 0x28-byte record vector (count +0, capacity +4,
// records +8; ctor 0x43F8B0): clear, append (growing 5, then doubling),
// id lookup and reserve.
MATCH_FUNC(0x43F8C0)
void S43F8C0::Clear_43F8C0()
{
    if (data_08)
    {
        sub_5F90B0(data_08);
        data_08 = 0;
    }
    count_00 = 0;
    cap_04 = 0;
}
MATCH_FUNC(0x43F8F0)
int S43F8C0::Add_43F8F0(int a, int b, int c, int d, V43F8C0* v1, V43F8C0* v2)
{
    if (count_00 >= cap_04)
    {
        if (cap_04 == 0 && !Reserve_43F9F0(5))
            return 0;
        if (!Reserve_43F9F0(cap_04 * 2))
            return 0;
    }
    data_08[count_00].Set(a, b, c, *v1, *v2, d);
    count_00++;
    return 1;
}
MATCH_FUNC(0x43F9C0)
int S43F8C0::Has_43F9C0(int id)
{
    for (int i = 0; i < count_00; i++)
        if (data_08[i].a_00 == id || data_08[i].b_04 == id)
            return 1;
    return 0;
}
MATCH_FUNC(0x43F9F0)
int S43F8C0::Reserve_43F9F0(int n)
{
    if (n <= 0 || cap_04 >= n)
        return 0;
    R43F8C0* p = new R43F8C0[n];
    if (!p)
        return 0;
    if (data_08)
    {
        for (int i = 0; i < count_00; i++)
            p[i] = data_08[i];
        sub_5F90B0(data_08);
    }
    cap_04 = n;
    data_08 = p;
    return 1;
}

// 0x423A70 (C_cluster_423AC0.cpp) — 0x54C log/timer object ctor, called by 0x425750.
#include "game/C_cluster_423AC0.hpp"

#include "game/S43FAB0.hpp"
MATCH_FUNC(0x43FAB0)
S43FAB0* S43FAB0::Self_43FAB0()
{
    return this;
}

#ifndef MATCHED_NATIVE
// 0x43FAC0 / 0x4400F0 — the world +0x1E4 formation planner T5E2CF0Obj1E4
// (game/T5E2CF0Obj1E4.hpp; ctor 0x43FAB0 above, a 1-byte object). Both build
// slot records (S43F8C0) on the ring of points 0x43E7F0 lays around a box.
#include "app/C_vt61CE24.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "gfx/C_vt620A64.hpp"
#include "gfx/C_cluster_465B10.hpp"
#include "ui/C_cluster_489C60.hpp"
#include "game/T5E2CF0Obj1E4.hpp"
extern float g_61c584;            // 0.0f (rdata)
extern int g_669158[];            // id scratch list for 0x43E7F0
extern int g_66d9c8;              // ids sorted by distance (0x46FCC0): count
extern int g_66d9cc[];            //   ids
#include "ui/C_vt621200.hpp"   // folded: T43FAC0Master
static inline C_vt62D238* W43FAC0() { return g_6645c4->world_41C; }
static inline float Spacing43FAC0(C_vt620A64* g) { return g->spacing_118; }
// Through a local: the copy goes fld/fstp (0x4400F0's step), not mov.
static inline float SpacingCopy43FAC0(C_vt620A64* g) { float s = g->spacing_118; return s; }
static inline float Z43FAC0(const Vector3& v) { return v.z; }

// 0x43FAC0 — plan slots around target t for the n units ids of group grp:
// the target's footprint box (walls widened by one tile), a start point (the
// group position, or walked back along the path out of the box, or the
// members' centre when the group changed), the ring of points around the box
// (0x43E7F0), one slot per unit from the point nearest the start, each unit
// (nearest first, 0x46FCC0) bound to its closest free slot; units without a
// slot get one at the target. Original quirks kept: `ratio` is 0.0f / n, so
// the `ratio < 0.75f` placement always runs; the changed-group centre gets
// y = 0.0f / found; the 0x43E7F0 offset vector is passed uninitialised (mode 0
// ignores it).
// W8-7: hi.x's operand order is fixed by re-reading t->master_08 in lo.x (the
// lo.x address temps were CSE'd into hi.x's fadd; C2 reshaping keys put m first).
// WIP: 1581/1581 B, one spot left: the wall widening schedules `cmp [eax+0x38],
// ecx` after the two fstp, the original between the fsub and fstp lo.x. Tried
// operand order, parentheses, accessors, Vector3 locals, int compare, if/goto
// forms and permute.py (6x50): no change.
// W9-5: sched.sh window 8: the cmp depends on an operand-less IL `mov` (the
// float!=0.5f -> int compare pseudo copy) that has memory edges from both fstp;
// re-reading t->master_08 or a threaded `sizeX==.5||sizeY!=.5` arm: no help (33/123).
// (close2) alias log (c2.py raw alog): the edges are C2's alias test saying the
// pseudo mov's [eax+0x38] (points-to index 4, a loaded pointer) may alias the
// address-taken lo/hi (passed to 0x43E7F0); the original has no such edge.
// Wrapping lo..end in a block: worse (4).
WIP_FUNC(0x43FAC0)
void T5E2CF0Obj1E4::Plan_43FAC0(C_vt620A64* grp, int* ids, int n, C_vt61CE24* t, S43F8C0* out,
                                 T43FAC0Path* path, float range)
{
    int i;
    if (!grp || !ids || n <= 0 || !t)
        return;
    C_vt61CE24* lead = W43FAC0()->GetObject_5EA420(ids[0]);
    if (!lead)
        return;
    float ratio = g_61c584 / (float)n;
    out->Empty_43F9B0();
    C_vt621200* m = t->master_08;
    float z0 = t->world_y_alias_3c - m->radius_y_38;
    Vector3 lo;
    lo.x = t->world_x_38 - t->master_08->radius_x_34;
    lo.y = 0;
    lo.z = z0;
    float z1 = t->world_y_alias_3c + t->master_08->radius_y_38;
    Vector3 hi;
    hi.x = t->world_x_38 + m->radius_x_34;
    hi.y = 0;
    hi.z = z1;
    if (m->cls_16 == 0x27) {
        if (m->radius_x_34 != 0.5f) {
            lo.x -= 1.0f;
            hi.x += 1.0f;
            if (m->radius_y_38 != 0.5f) {
                lo.z = z0 - 1.0f;
                hi.z = z1 + 1.0f;
            }
        } else {
            lo.z = z0 - 1.0f;
            hi.z = z1 + 1.0f;
        }
    }
    Vector3 c;
    c.x = 0;
    c.y = 0;
    c.z = 0;
    if (n == grp->count_D0) {
        if (!path) {
            c = *grp->Pos_04();
        } else {
            int cnt = path->count_0c;
            Vector3* pts = path->pts_14;
            c = pts[cnt - 1];
            while (c.x >= lo.x && c.x <= hi.x && c.z >= lo.z && c.z <= hi.z) {
                if (pts[cnt - 1].x > pts[cnt - 2].x)
                    c.x -= 1.0f;
                else if (pts[cnt - 1].x < pts[cnt - 2].x)
                    c.x += 1.0f;
                if (pts[cnt - 1].z > pts[cnt - 2].z)
                    c.z -= 1.0f;
                else if (pts[cnt - 1].z < pts[cnt - 2].z)
                    c.z += 1.0f;
            }
        }
    } else {
        int found = 0;
        for (i = 0; i < n; i++) {
            C_vt61CE24* u = W43FAC0()->GetObject_5EA420(ids[i]);
            if (u) {
                Vector3* p = &u->Position_407CB0();
                c.x += p->x;
                c.y += p->y;
                c.z += p->z;
                found++;
            }
        }
        double f = found;
        c.x /= f;
        c.y = g_61c584 / f;
        c.z /= f;
    }
    memcpy(g_669158, ids, n * 4);
    g_669158[n] = t->id_04;
    int cnt = n + 1;
    if (t->master_08->cls_16 == 0x27) {
        if (t->M_407C60(0) != -1)
            g_669158[cnt++] = t->M_407C60(0);
        if (t->M_407C60(1) != -1)
            g_669158[cnt++] = t->M_407C60(1);
    }
    R43E7F0 rot;
    rot.Reset_487580();
    Vector3 off;
    sub_43E7F0(&lo, &hi, Spacing43FAC0(grp), range, (O43E7F0*)lead, (int)g_669158, cnt, &rot, off, 0);
    int start = sub_43EA90((C_cluster_5CFC50*)&c) - n / 2;
    if (start < 0) {
        start += g_667150;
        if (start < 0)
            start = 0;
    }
    int placed = 0;
    if (ratio < 0.75f) {
        for (; placed < n && placed < g_667150; placed++) {
            out->Add_43F8F0(-1, t->id_04, 0, 0, (V43F8C0*)&g_667958_43E7F0[start],
                            (V43F8C0*)&(g_667958_43E7F0[start] - t->Position_407CB0()));
            if (++start >= g_667150)
                start = 0;
        }
        R43F8C0* recs = out->data_08;
        grp->Sort_46FCC0(ids, n);
        int nsorted = g_66d9c8;
        for (int k = 0; k < nsorted; k++) {
            C_vt62D238* w = g_6645c4->world_41C;
            C_vt61CE24* u = w->GetObject_5EA420(g_66d9cc[k]);
            if (u) {
                int best = -1;
                float best_d = 3.4028235e38f;
                for (i = 0; i < placed; i++) {
                    if (recs[i].a_00 == -1) {
                        Vector3 d;
                        d = u->Position_407CB0() - *(Vector3*)&recs[i].v_0c;
                        if ((float)sqrt(d.x * d.x + (Z43FAC0(d) * Z43FAC0(d))) < best_d) {
                            best = i;
                            best_d = (float)sqrt(d.x * d.x + d.z * d.z);
                        }
                    }
                }
                if (best > -1 && best < out->count_00)
                    recs[best].a_00 = u->id_04;
            }
        }
    }
    if (placed < n) {
        for (i = 0; i < n; i++) {
            if (out->Has_43F9C0(ids[i]) != 1) {
                Vector3 zero;
                zero.x = 0;
                zero.y = 0;
                zero.z = 0;
                out->Add_43F8F0(ids[i], t->id_04, 0, 0, (V43F8C0*)&t->Position_407CB0(), (V43F8C0*)&zero);
            }
        }
    }
}
// 0x4400F0 — plan slots for group grp joining group tgt: the box of tgt's
// formation grid (+0xF0 columns/rows times its spacing), a start point
// walked out of the box (as 0x43FAC0), the ring around the box rotated to
// tgt's heading and moved to its position, one slot per grp unit from the
// point nearest the start, bound nearest-first; leftovers get a slot at tgt.
// Original bugs kept: the null checks test the address of the formation
// getter 0x440730 (tgt->Form without call parentheses: always true), and the
// static axis is flipped by testing the address of 0x440720 (always -1.0).
// n1 + n2: C2's reshaping orders the add by symbol id (larger first); the dead
// `n2 = 0` first reference gives n2 the smaller id, so n1 is the add's first
// operand (`add esi,edi`) as in the original.
class T4400F0Fn {                 // the two accessors whose addresses are tested
public:
    int Get_440720();
    C_cluster_465B10* Get_440730();
};
struct V4400F0 {                  // static axis vectors (empty dtors 0x440750/0x440740)
    float x, y, z;
    V4400F0(float a, float b, float c) { x = a; y = b; z = c; }
    ~V4400F0() {}
};
MATCH_FUNC(0x4400F0)
void T5E2CF0Obj1E4::Plan_4400F0(C_vt620A64* grp, C_vt620A64* tgt, S43F8C0* out,
                                 T43FAC0Path* path, float range)
{
    int i;
    out->Empty_43F9B0();
    if (!grp || !tgt || !grp->form_F0 || !&T4400F0Fn::Get_440730 || grp == tgt)
        return;
    int* gi = grp->ids_D8;
    C_vt61CE24* lead = W43FAC0()->GetObject_5EA420(gi[0]);
    float z0 = Spacing43FAC0(tgt) * tgt->form_F0->cols_14 * -0.5f;
    Vector3 lo;
    lo.x = (0.5f - tgt->form_F0->rows_18) * Spacing43FAC0(tgt);
    lo.y = 0;
    lo.z = z0;
    float z1 = Spacing43FAC0(tgt) * tgt->form_F0->cols_14 * 0.5f;
    Vector3 hi;
    hi.x = Spacing43FAC0(tgt) * 0.5f;
    hi.y = 0;
    hi.z = z1;
    Vector3 c;
    c.x = 0;
    c.y = 0;
    c.z = 0;
    if (!path) {
        c = *grp->Pos_04();
    } else {
        int cnt = path->count_0c;
        Vector3* pts = path->pts_14;
        c = pts[cnt - 1];
        while (c.x >= lo.x && c.x <= hi.x && c.z >= lo.z && c.z <= hi.z) {
            if (pts[cnt - 1].x > pts[cnt - 2].x)
                c.x -= 1.0f;
            else if (pts[cnt - 1].x < pts[cnt - 2].x)
                c.x += 1.0f;
            if (pts[cnt - 1].z > pts[cnt - 2].z)
                c.z -= 1.0f;
            else if (pts[cnt - 1].z < pts[cnt - 2].z)
                c.z += 1.0f;
        }
    }
    memcpy(g_669158, grp->ids_D8, grp->count_D0 * 4);
    for (i = 0; i < tgt->count_D0; i++)
        g_669158[grp->count_D0 + i] = tgt->ids_D8[i];
    static V4400F0 axis(1.0f, 0, 0);
    axis.x = 1.0f;
    if (&T4400F0Fn::Get_440720)
        axis.x = -1.0f;
    static V4400F0 up(0, 1.0f, 0);
    R43E7F0 rot;
    float ang = ((C_cluster_489C60*)tgt)->Turn_489D40((Vector3*)&axis, tgt->Dir_0C(), 3.4028235e38f, 0);
    rot.Rotation_4875B0(ang, (Vector3*)&up);
    int n2 = 0;                   // first reference: gives n2 the smaller C2 id
    float step = SpacingCopy43FAC0(grp);
    int n1 = grp->count_D0;
    n2 = tgt->count_D0;
    sub_43E7F0(&lo, &hi, step, range, (O43E7F0*)lead, (int)g_669158,
               n1 + n2, &rot, *tgt->Pos_04(), 1);
    int start = sub_43EA90((C_cluster_5CFC50*)&c);
    start -= grp->count_D0 / 2;
    if (start < 0)
        start += g_667150;
    int placed = 0;
    int* gids = grp->ids_D8;
    for (; placed < grp->count_D0 && placed < g_667150; placed++) {
        int tid = tgt->id_C4;
        out->Add_43F8F0(-1, tid, 0, 0, (V43F8C0*)&g_667958_43E7F0[start],
                        (V43F8C0*)&(g_667958_43E7F0[start] - *tgt->Pos_04()));
        if (++start >= g_667150)
            start = 0;
    }
    R43F8C0* recs = out->data_08;
    grp->Sort_46FCC0(gids, grp->count_D0);
    int nsorted = g_66d9c8;
    for (int k = 0; k < nsorted; k++) {
        C_vt62D238* w = g_6645c4->world_41C;
        C_vt61CE24* u = w->GetObject_5EA420(g_66d9cc[k]);
        if (u) {
            int best = -1;
            float best_d = 3.4028235e38f;
            for (i = 0; i < placed; i++) {
                if (recs[i].a_00 == -1) {
                    Vector3 d;
                    d = u->Position_407CB0() - *(Vector3*)&recs[i].v_0c;
                    if ((float)sqrt(d.x * d.x + (Z43FAC0(d) * Z43FAC0(d))) < best_d) {
                        best = i;
                        best_d = (float)sqrt(d.x * d.x + d.z * d.z);
                    }
                }
            }
            if (best > -1 && best < out->count_00)
                recs[best].a_00 = u->id_04;
        }
    }
    if (placed < grp->count_D0) {
        for (i = 0; i < grp->count_D0; i++) {
            if (out->Has_43F9C0(gids[i]) != 1) {
                int tid = tgt->id_C4;
                Vector3 zero;
                zero.x = 0;
                zero.y = 0;
                zero.z = 0;
                out->Add_43F8F0(gids[i], tid, 0, 0, (V43F8C0*)tgt->Pos_04(), (V43F8C0*)&zero);
            }
        }
    }
}
#endif

#include "game/S438120.hpp"
#include "game/Sc439CB0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "app/C_vt61DF78.hpp"   // basegame object (base of C_vt62C1E0)

#include "game/S422D50.hpp"

#include "game/C_cluster_424BC0.hpp"   // 0x424BC0 error reporter ctor, called by 0x425750

#include "game/T4ED280Global.hpp"

#include "game/C_global_66451C.hpp"   // comm object (was S432Accessors)

#pragma intrinsic(strcpy)

// 0x43F9B0 — record vector: drop the records (count = 0), keep the storage.
MATCH_FUNC(0x43F9B0)
void S43F8C0::Empty_43F9B0()
{
    count_00 = 0;
}

// ---------------------------------------------------------------------------
// Main-menu screen construction (0x425750/0x438120) — reconstructed owner
// bodies. They stay WIP (byte layout is many hundreds of bytes and several
// sub-allocations are still lifted), but they are hand-written C++ and feed
// the byte-exact 0x425650/425680/426A0 setters fresh, populated subobjects.

extern "C" void* cv_s47_15e8;
extern "C" void* cv_s47_15f8;
extern "C" void* cv_s47_15fc;
extern "C" void* cv_s47_1604;
extern "C" void* cv_s47_1610;
extern "C" void* cv_config_ptr;
extern void* __cdecl sub_5F8F60(int a1);
extern void __cdecl sub_4378C0(int a1, ...);
extern int __cdecl sub_437410();

#include "game/C_cluster_437740.hpp"
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)   // Name80's inline ctor (0x425750); reset after it
extern int __cdecl sub_5FCFDC(char* s);
extern unsigned long (__stdcall *g_61c3c8)();
extern void (__stdcall *g_61c404)(void* cs);
struct R16 { int a, b, c, d; void Set(int x, int y, int w, int h) { a = x; b = y; c = w; d = h; } };
class C43E740 { public: char pad[0x10fc]; C43E740(); };
class C437100 { public: char pad[0x990]; C437100(int n); void M_437410(); };
class C426070 { public: char pad[0x38]; C426070(); ~C426070(); };
class C4260C0 { public: char pad[0x18]; C4260C0(); ~C4260C0(); };
class C424BC0 { public: char pad[8]; C424BC0(int hwnd); };
class C433550 { public: char pad[0x190]; C433550(int hwnd, C43E740* p); };
class C438120 { public: char pad[0x1168]; C438120(void* owner); };
class C439CB0 { public: char pad[0x7f4]; C439CB0(void* owner); };
class C423A70 { public: char pad[0x54c]; C423A70(); };
class C440C40 { public: void LogTime_440C40(); };
extern C440C40* g_669558o;
struct Name80 { char s[0x80]; Name80() { strcpy(s, ""); } };
#endif
#include "game/S47C4Screen.hpp"

// 0x425750 — main-menu screen constructor (2322 bytes). Faithful body (non-
// MATCHED_NATIVE): clears the record arrays, copies the rect arg to +0x12EC and
// the zeroed +0x1318 rect to +0x12FC/+0x12DC, builds the version number from
// the 0x64E258 string (':' -> '0', atoi 0x5FCFDC -> +0x12A4), per-player seeds
// (note the original indexes +0x1C40 with the stale string index), then `new`s
// 0x43E740/+0x160C, two Name80[n+1] tables (+0x12C8/+0x12CC), 0x437100(0x7D0)/
// +0x15E8, two 0x1F6-element vectors (+0x1DD8 elt 0x38 ctor 0x426070 dtor
// 0x426090; +0x1DDC elt 0x18 ctor 0x4260C0 dtor 0x4260E0), 0x424BC0/+0x1604,
// 0x433550/+0x15F0, 0x438120/+0x15F8, 0x439CB0/+0x15FC, 0x423A70/+0x1610
// (EH states 0..8 => all callees are out-of-line constructors).
// Matching needed: the two 0x4378C0 log calls through fixed-arity function
// pointer typedefs (merged `add esp,0x1c`), and the +0x14AC=0 store written
// after the +0x2004 copy (VC6 then hoists the +0x12D8 load above it).
// The +0x1318 zeroing must be an intrinsic memset (xor ecx + 4 stores).
// MATCHED_NATIVE keeps the previous boot-proof body (7-int signature, cv_s47_*
// bookkeeping) because the faithful one needs ctor symbols the boot lacks.
#ifdef MATCHED_NATIVE
int S47C4Screen::Init_425750(int hwnd, int cfg, int obj664524,
                          int b0, int b1, int b2, int b3)
{
    char* self = (char*)this;
    int i;
    for (i = 0; i < 0x83; i++)
        *(int*)(self + 0x1e30 + i * 4) = 0;
    for (i = 0; i < 8; i++)
        *(int*)(self + 0x473c + i * 4) = 1;
    for (i = 0; i < 0x14; i++)
        *(int*)(self + 0x4768 + i * 4) = 0;
    for (i = 0; i < 0x10; i++)
        *(int*)(self + 0x1318 + i * 4) = 0;
    *(int*)(self + 0x1528) = 0;
    *(int*)(self + 0x15e8) = 0;
    *(int*)(self + 0x15ec) = 0;
    *(int*)(self + 0x47b8) = 0;
    *(int*)(self + 0x47bc) = 0;
    *(int*)(self + 0x47c0) = 0;
    *(int*)(self + 0x470c) = 0;
    *(int*)(self + 0x1608) = 0;
    *(int*)(self + 0x26c4) = 0;
    *(int*)(self + 0x1bec) = 0;
    *(int*)(self + 0x20ec) = 0;
    *(int*)(self + 0x1be8) = 0;
    *(int*)(self + 0x1d9c) = 0;
    *(int*)(self + 0x12d4) = 1;
    *(int*)(self + 0x12ec) = b0;
    *(int*)(self + 0x12f0) = b1;
    *(int*)(self + 0x12f4) = b2;
    *(int*)(self + 0x12f8) = b3;
    *(int*)(self + 0x12fc) = 0;
    *(int*)(self + 0x1300) = 0;
    *(int*)(self + 0x1304) = 0;
    *(int*)(self + 0x1308) = 0;
    *(int*)(self + 0x12dc) = 0;
    *(int*)(self + 0x12e0) = 0;
    *(int*)(self + 0x12e4) = 0;
    *(int*)(self + 0x12e8) = 0;
    unsigned char opt = 0;
#ifdef MATCHED_NATIVE
    if (cv_config_ptr != 0)
        opt = ((unsigned char*)cv_config_ptr)[0x878];
#else
    opt = (unsigned char)(cfg & 0xff);
#endif
    *(unsigned short*)(self + 0x12d8) = opt;
    *(int*)(self + 0x130c) = hwnd;
    *(int*)(self + 0x18) = obj664524;
    *(int*)(self + 0x2068) = 0;
    *(int*)(self + 0x14ac) = 0;
    *(int*)(self + 0x475c) = 0;
    *(int*)(self + 0x46ec) = 0;

    void* a = sub_5F8F60(0x7d0);
    void* o7d0 = 0;
    if (a != 0)
        o7d0 = ((C_cluster_437740*)a)->Init_437100(0x7d0);
    *(int*)(self + 0x15e8) = (int)(size_t)o7d0;
#ifdef MATCHED_NATIVE
    cv_s47_15e8 = o7d0;
#endif
    void* b = sub_5F8F60(8);
    void* o8 = 0;
    if (b != 0)
        o8 = ((S424BC0*)b)->Init_424BC0(hwnd);
    *(int*)(self + 0x1604) = (int)(size_t)o8;
#ifdef MATCHED_NATIVE
    cv_s47_1604 = o8;
#endif
    void* c = sub_5F8F60(0x1168);
    void* o1168 = 0;
    if (c != 0)
        o1168 = ((S438120*)c)->Init_438120((C_global_66451C*)self);
    *(int*)(self + 0x15f8) = (int)(size_t)o1168;
#ifdef MATCHED_NATIVE
    cv_s47_15f8 = o1168;
#endif
    void* d = sub_5F8F60(0x7f4);
    void* o7f4 = 0;
    if (d != 0)
        o7f4 = ((Sc439CB0*)d)->Init_439CB0((int)(size_t)self);
    *(int*)(self + 0x15fc) = (int)(size_t)o7f4;
#ifdef MATCHED_NATIVE
    cv_s47_15fc = o7f4;
#endif
    void* e = sub_5F8F60(0x54c);
    void* o54c = 0;
    if (e != 0)
        o54c = ((S423A70*)e)->Init_423A70();
    *(int*)(self + 0x1610) = (int)(size_t)o54c;
#ifdef MATCHED_NATIVE
    cv_s47_1610 = o54c;
#endif

    *(unsigned char*)(self + 0x1618) = 0;
    *(int*)(self + 0x2100) = 0;
    *(int*)(self + 0x10e0) = 0;
    *(int*)(self + 0x1340) = 0;
    *(int*)(self + 0x1338) = 0;
    *(int*)(self + 0x1334) = 0;
    *(unsigned char*)(self + 0x1dcc) = 0;
    *(int*)(self + 0x1328) = 0;
    *(int*)(self + 0x132c) = 0;
    *(int*)(self + 0x1330) = 0;
    *(int*)(self + 0x1310) = 0;
    *(int*)(self + 0x1d9c) = 0;
    *(int*)(self + 0x10ec) = 0;
    *(int*)(self + 0x10e8) = 0;
    *(int*)(self + 0x1298) = 0;
    *(int*)(self + 0x12a0) = 0;
    *(int*)(self + 0x1288) = 0;
    *(int*)(self + 0x1dd0) = 0;
    *(int*)(self + 0x14ac) = 0;
    *(int*)(self + 0x0c) = 0;
    *(int*)(self + 0x10) = 0;
    *(int*)(self + 0x12d0) = 0;
    *(unsigned short*)(self + 0x2006) = 1;
    *(unsigned short*)(self + 0x2004) = (unsigned short)opt;
    *(int*)(self + 0x200c) = 0;
    *(int*)(self + 0x1e38) = 3;
    *(unsigned char*)(self + 0x1e31) = 0;
    *(int*)(self + 0x1c) = 0;
    *(int*)(self + 0x20) = 0;
    *(unsigned char*)(self + 0x1e70) = 2;
    *(int*)(self + 0x10c8) = 4;
    *(int*)(self + 0x1e3c) = 4;
    *(unsigned char*)(self + 0x1e30) = 0;
    *(int*)(self + 0x20bc) = 0;
    *(int*)(self + 0x20f4) = 0;
    *(int*)(self + 0x10dc) = 0x32;
    *(int*)(self + 0x10e0) = 0;
    *(int*)(self + 0x10e4) = 0;
    *(int*)(self + 0x128c) = 0;
    *(int*)(self + 0x1294) = 0;

    ((C_global_66451C*)self)->ClearSerials_42AE00();
    // The original 0x42AE50 walks the two row arrays owned by pointers at
    // +0x1DDC/+0x1DD8; those allocations are lifted 0x5FCE66 bodies, so the
    // reconstructed constructor leaves them null and skips the walk rather than
    // dereferencing null in the native host.
    if (*(int*)(self + 0x1ddc) != 0 && *(int*)(self + 0x1dd8) != 0)
        ((C_global_66451C*)self)->M_42AE50();
    for (i = 0; i < 8; i++)
        *(int*)(self + 0x46c0 + i * 4) = 5;
    for (i = 0; i < 9; i++)
        *(int*)(self + 0x13c0 + i * 4) = 0;
    *(int*)(self + 0x34f8) = 0;
    ((C_global_66451C*)self)->ResetSend_42FD60();
    ((C_global_66451C*)self)->ResetRecv_42FD20();
    *(int*)(self + 0x8) = 1;
    ((C_global_66451C*)self)->ResetPingTimes_42D1D0();
    *(int*)(self + 0x1dd4) = 0;
    *(int*)(self + 0x12a8) = 0;
    *(int*)(self + 0x1ba8) = 0;
    *(int*)(self + 0x1bac) = 0;
    *(int*)(self + 0x26a4) = 0;
    *(int*)(self + 0x1c68) = 0;
    if (*(int*)(self + 0x15e8) != 0)
        sub_437410();
    if (*(int*)(self + 0x15ec) != 0)
        sub_437410();
    *(int*)(self + 0x3524) = 1;
    ((C_global_66451C*)self)->ClearRecvWindow_4308C0();
    *(int*)(self + 0x12b0) = *(int*)(self + 0x12b8);
    *(int*)(self + 0x12bc) = *(int*)(self + 0x12c0);
    *(int*)(self + 0x12b8) = 0;
    *(int*)(self + 0x12b4) = *(int*)(self + 0x12c0);
    *(int*)(self + 0x12c0) = 0;
    *(int*)(self + 0x2010) = 0;
    *(int*)(self + 0x4) = 0;
    *(int*)(self + 0x1650) = 0;
    *(int*)(self + 0x472c) = 0;
    *(int*)(self + 0x4728) = 0;
    return 1;
}
#else
#pragma intrinsic(strcpy, memset)
#define I32(o) (*(int*)((char*)this + (o)))
#define U16(o) (*(unsigned short*)((char*)this + (o)))
#define U8(o) (*(unsigned char*)((char*)this + (o)))
#define A32(o) ((int*)((char*)this + (o)))
MATCH_FUNC(0x425750)
S47C4Screen* S47C4Screen::Init_425750(int hwnd, unsigned char nplayers, int obj664524, R16 rect)
{
    char buf[0x20];
    int i;
    I32(0x1528) = 0;
    for (i = 0; i < 0x83; i++)
        A32(0x1e30)[i] = 0;
    I32(0x4764) = 0;
    for (i = 0; i < 8; i++)
        A32(0x473c)[i] = 1;
    I32(0x15e8) = 0;
    I32(0x15ec) = 0;
    for (i = 0; i < 0x14; i++)
        A32(0x4768)[i] = 0;
    I32(0x47b8) = 0;
    I32(0x47bc) = 0;
    I32(0x47c0) = 0;
    I32(0x470c) = 0;
    I32(0x1608) = 0;
    I32(0x26c4) = 0;
    I32(0x1bec) = 0;
    I32(0x20ec) = 0;
    I32(0x1be8) = 0;
    I32(0x1d9c) = 0;
    R16* z = (R16*)((char*)this + 0x1318);
    memset((char*)this + 0x1318, 0, 0x10);
    I32(0x12d4) = 1;
    *(R16*)((char*)this + 0x12ec) = rect;
    *(R16*)((char*)this + 0x12fc) = *z;
    *(R16*)((char*)this + 0x12dc) = *z;
    I32(0x130c) = hwnd;
    I32(0x18) = obj664524;
    U16(0x12d8) = nplayers;
    I32(0x2068) = 0;
    I32(0x14ac) = 0;
    I32(0x475c) = 0;
    I32(0x46ec) = 0;
    // fixed-arity typedefs: the variadic prototype flushes the first call's pop
    typedef void (__cdecl *L3)(int, int, int);
    typedef void (__cdecl *L4)(int, int, int, int);
    ((L3)sub_4378C0)(g_669558, 0x64e29c, 0x64e2d0);
    ((L4)sub_4378C0)(g_669558, 0x64e264, 0x64e2d0, 0x64e280);
    strcpy(buf, (char*)ADDR(0x64e258));
    for (i = 0; buf[i] != 0; i++)
        if (buf[i] == ':')
            buf[i] = '0';
    for (unsigned int j = 1; j <= U16(0x12d8); j++)
    {
        A32(0x157c)[j] = 0x44;
        A32(0x1c18)[j] = 0;
        A32(0x1c40)[i] = 0;
        A32(0x1d70)[j] = 0;
        A32(0x152c)[j] = 0;
        A32(0x1554)[j] = 0;
        A32(0x15a4)[j] = 0;
    }
    I32(0x12a4) = sub_5FCFDC(buf);
    *(C43E740**)((char*)this + 0x160c) = new C43E740;
    *(Name80**)((char*)this + 0x12c8) = new Name80[nplayers + 1];
    *(Name80**)((char*)this + 0x12cc) = new Name80[nplayers + 1];
    *(C437100**)((char*)this + 0x15e8) = new C437100(0x7d0);
    *(C426070**)((char*)this + 0x1dd8) = new C426070[0x1f6];
    *(C4260C0**)((char*)this + 0x1ddc) = new C4260C0[0x1f6];
    ClearReceivingFile_430A70();
    *(C424BC0**)((char*)this + 0x1604) = new C424BC0(hwnd);
    *(C433550**)((char*)this + 0x15f0) = new C433550(hwnd, *(C43E740**)((char*)this + 0x160c));
    *(C438120**)((char*)this + 0x15f8) = new C438120(this);
    *(C439CB0**)((char*)this + 0x15fc) = new C439CB0(this);
    unsigned long t = g_61c3c8();
    I32(0x34fc) = 0;
    I32(0x4704) = 0;
    I32(0x4708) = 0;
    I32(0x1614) = 0;
    I32(0x3528) = 0;
    I32(0x352c) = 0;
    I32(0x20f0) = 0;
    U16(0x46fc) = 0;
    I32(0x26c4) = 0;
    I32(0x2070) = 0;
    I32(0x206c) = 0;
    I32(0x12b8) = 0;
    I32(0x12bc) = 0;
    I32(0x12c0) = 0;
    I32(0x12c4) = 0;
    I32(0x10f0) = 0;
    I32(0x10f4) = 0;
    I32(0x2064) = 0;
    I32(0x15cc) = 0;
    U8(0x1618) = 0;
    I32(0x2100) = 0;
    I32(0x10e0) = 0;
    I32(0x1340) = 0;
    I32(0x1338) = 0;
    I32(0x1334) = 0;
    U8(0x1dcc) = 0;
    I32(0x1328) = 0;
    I32(0x132c) = 0;
    I32(0x1330) = 0;
    I32(0x1310) = 0;
    I32(0x1d9c) = 0;
    I32(0x10ec) = 0;
    I32(0x10e8) = 0;
    g_669558o->LogTime_440C40();
    I32(0x1e34) = t;
    I32(0x1298) = 0;
    I32(0x12a0) = 0;
    I32(0x1288) = 0;
    I32(0x1dd0) = 0;
    strcpy((char*)this + 0x11fa, (char*)ADDR(0x64db20));
    strcpy((char*)this + 0x10f8, (char*)ADDR(0x64db20));
    strcpy((char*)this + 0x1179, (char*)ADDR(0x64db20));
    I32(0x0c) = 0;
    I32(0x10) = 0;
    I32(0x12d0) = 0;
    U16(0x2006) = 1;
    U16(0x2004) = U16(0x12d8);
    I32(0x14ac) = 0;   // after 2004: lets VC6 hoist the +0x12D8 load above it
    I32(0x200c) = 0;
    I32(0x1e38) = 3;
    U8(0x1e31) = 0;
    I32(0x1c) = 0;
    I32(0x20) = 0;
    U8(0x1e70) = 2;
    I32(0x10c8) = 4;
    I32(0x1e3c) = 4;
    U8(0x1e30) = 0;
    I32(0x20bc) = 0;
    I32(0x20f4) = 0;
    I32(0x10dc) = 0x32;
    I32(0x10e0) = 0;
    I32(0x10e4) = 0;
    I32(0x128c) = 0;
    I32(0x1294) = 0;
    sub_4378C0(g_669558, 0x64e240);
    for (int k = 1; k <= U16(0x12d8); k++)
        InitPlayer_42DEC0(k, 0, (char*)ADDR(0x64db20), (char*)ADDR(0x64db20));
    U8(0x1e30) = 0;
    I32(0x1e34) = 0;
    for (i = 0; i < 8; i++)
        A32(0x46c0)[i] = 5;
    ClearSerials_42AE00();
    M_42AE50();
    for (i = 0; i < 9; i++)
        A32(0x13c0)[i] = 0;
    I32(0x34f8) = 0;
    ResetSend_42FD60();
    ResetRecv_42FD20();
    I32(0x8) = 1;
    ResetPingTimes_42D1D0();
    I32(0x1dd4) = 0;
    I32(0x12a8) = 0;
    for (i = 0; i < 10; i++)
    {
        A32(0x136c)[i] = 0;
        A32(0x2014)[i] = 0xe;
        *(int*)((char*)this + 0x2184 + i * 0x8c) = -1;
        A32(0x34fc)[i] = 0;
        A32(0x1bf0)[i] = -1;
        A32(0x1c40)[i] = 0;
        A32(0x1ab4)[i] = 4;
        A32(0x267c)[i] = 0;
        A32(0x1adc)[i] = 0xc800;
        A32(0x1870)[i] = 0xc800;
    }
    I32(0x1ba8) = 0;
    I32(0x1bac) = 0;
    I32(0x26a4) = 0;
    I32(0x1c68) = 0;
    if (*(C437100**)((char*)this + 0x15e8) != 0)
        (*(C437100**)((char*)this + 0x15e8))->M_437410();
    if (*(C437100**)((char*)this + 0x15ec) != 0)
        (*(C437100**)((char*)this + 0x15ec))->M_437410();
    I32(0x3524) = 1;
    g_61c404((char*)this + 0x1ff0);
    ClearRecvWindow_4308C0();
    I32(0x12b0) = I32(0x12b8);
    I32(0x12bc) = (unsigned)I32(0x12b8) > (unsigned)I32(0x12bc) ? I32(0x12b8) : I32(0x12bc);
    I32(0x12b8) = 0;
    I32(0x12b4) = I32(0x12c0);
    I32(0x12c4) = (unsigned)I32(0x12c0) > (unsigned)I32(0x12c4) ? I32(0x12c0) : I32(0x12c4);
    I32(0x12c0) = 0;
    I32(0x2010) = 0;
    I32(0x4) = 0;
    I32(0x1650) = 0;
    *(C423A70**)((char*)this + 0x1610) = new C423A70;
    I32(0x472c) = 0;
    I32(0x4728) = 0;
    return this;
}
#undef I32
#undef U16
#undef U8
#undef A32
#pragma function(strcpy, memset)
#endif


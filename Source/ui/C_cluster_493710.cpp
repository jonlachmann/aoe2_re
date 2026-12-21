// C_cluster_493710 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "ui/Obs_496480.hpp"   // authoritative obstacle-polygon class + Pt2/Box

// Segment/segment intersection 0x492890 (cdecl); a segment is a point pair.
struct S492890Seg { Pt2_496480 a; Pt2_496480 b; };
struct S492890Pt { float x, y; };
extern char SegIsect_492890(S492890Seg* a, S492890Seg* b, S492890Pt* out);

// 0x492890 — cdecl segment/segment intersection: a and b are {x0,y0,x1,y1}
// segments; on a crossing (both parameters within [-1e-7, 1+1e-7]) writes the
// point on a to *out and returns 1. The degenerate test compares the raw
// |den| bit pattern (as an unsigned) against 1e-7f, so only den == 0 fails it.
// b12: VC6 sinks `na` below the den test here (original computes it before,
// leaving only na on x87); bits-local, if/else nesting, nb precompute don't
// stop it. `na = inv * na` after tb gets closest (63 lines).
// WIP: same arithmetic and order; the original keeps adx/ady/oy/ox in memory
// (frame 0x14) and only bdy/bdx/na on the x87 stack, ours enregisters
// oy/ox/ady (frame 0xc) and evaluates na after the den test.
// Bucket X87 (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W3-H: `volatile` on adx and oy (stand-in for whatever kept them in memory)
// puts adx/ady/oy/ox in memory, na before the den test, frame 0x14: 91 -> 25
// diff lines. Left: the volatile oy load is a scheduling barrier, so the
// `[esp+0x10] = 0` (fild hi dword) and den `and 0x7fffffff` sink below it
// (orig: at entry / before `fstp ox`). (void)&x, reference helpers, all-inline
// expressions and a bits local don't keep the vars in memory; permute: no gain.
// W5-04: adx/ady/oy/ox written out at each use (CSE temps go to stack slots, as in
// gta2_re) keeps adx in memory but sinks na and stores bdx (95 lines); na = inv * na: 88.
// W8: the original's memory homes are a's/b's dead param slots (adx at a, den
// at b) plus 3 frame dwords; struct locals (ad.x/ad.y, o.x/o.y) get enregistered
// on x87 too (82 instrs). Park (only a volatile stand-in comes close).
// 2026-12-21 wave 4: only oy's volatile matters (adx plain: 10); `#pragma optimize("p", on)` (/Op) instead: 53-61.
WIP_FUNC(0x492890)
char SegIsect_492890(S492890Seg* a, S492890Seg* b, S492890Pt* out)
{
    float bdy = b->b.y - b->a.y;
    volatile float adx = a->b.x - a->a.x;
    float ady = a->b.y - a->a.y;
    float bdx = b->b.x - b->a.x;
    float den = adx * bdy - bdx * ady;
    volatile float oy = a->a.y - b->a.y;
    float ox = a->a.x - b->a.x;
    float na = oy * bdx - ox * bdy;
    if ((*(unsigned long*)&den & 0x7fffffff) < 1e-7f)
        return 0;
    float inv = 1.0f / den;
    float ta = inv * na;
    float tb = (oy * adx - ox * ady) * inv;
    if (ta < -1e-7f || ta > 1.0000001f || tb < -1e-7f || tb > 1.0000001f)
        return 0;
    out->x = adx * ta + a->a.x;
    out->y = (a->b.y - a->a.y) * ta + a->a.y;
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x4929C0 — obstacle polygon ctor (new'd 0x2C bytes by 0x495A40): 16
// points + 16 values, 8 boxes; counts the live obstacles in g_66e800.
extern int g_66e800;
MATCH_FUNC(0x4929C0)
Obs_496480* Obs_496480::Init_4929C0()
{
    count = 0;
    cap = 0x10;
    pts = (Pt2_496480*)operator new(0x80);
    vals = (int*)operator new(cap * 4);
    hi.y = 0;
    hi.x = 0;
    lo.y = 0;
    lo.x = 0;
    nBoxes = 0;
    capBoxes = 8;
    boxes = (Box_4954F0*)operator new(0xa0);
    g_66e800++;
    return this;
}

// 0x492A30 — obstacle polygon dtor: free the boxes, points and values; the
// last live obstacle also frees the shared g_66e804 scratch buffer.
extern Pt2_496480* g_66e804;
extern int g_66e808;
MATCH_FUNC(0x492A30)
void Obs_496480::Dtor_492A30()
{
    if (boxes)
        operator delete(boxes);
    if (pts)
        operator delete(pts);
    if (vals)
        operator delete(vals);
    if (--g_66e800 == 0) {
        if (g_66e804) {
            operator delete(g_66e804);
            g_66e804 = 0;
        }
        g_66e808 = 0;
    }
}
#endif // MATCHED_NATIVE

// 0x492AA0 — reset to the axis box lo..hi: four corner points, no boxes.
MATCH_FUNC(0x492AA0)
char Obs_496480::SetBox_492AA0(Pt2_496480* a, Pt2_496480* b)
{
    count = 0;
    nBoxes = 0;
    lo = *a;
    hi = *b;
    Reserve_4937C0(4);
    pts[0].x = hi.x;
    pts[0].y = hi.y;
    pts[1].x = hi.x;
    pts[1].y = lo.y;
    pts[2].x = lo.x;
    pts[2].y = lo.y;
    pts[3].x = lo.x;
    pts[3].y = hi.y;
    return 1;
}

// 0x492B30 — classify the box plo..phi against the polygon: 3 all four corners
// inside, 2 some, 1 an edge crossing or a polygon point inside the box, 0
// none; in[0..3] = 1 for each corner outside.
MATCH_FUNC(0x492B30)
int Obs_496480::Classify_492B30(Pt2_496480* plo, Pt2_496480* phi, unsigned char* in)
{
    if (in == 0)
        return 0;
    float lx = plo->x;
    float ly = plo->y;
    float hx = phi->x;
    float hy = phi->y;
    if (lx > hi.x)
        return 0;
    if (ly > hi.y)
        return 0;
    if (hx < lo.x)
        return 0;
    if (hy < lo.y)
        return 0;
    int n = 0;
    *(int*)in = 0x01010101;
    if (Contains_4934B0(lx, ly)) {
        n = 1;
        in[0] = 0;
    }
    if (Contains_4934B0(hx, ly)) {
        n++;
        in[1] = 0;
    }
    if (Contains_4934B0(hx, hy)) {
        n++;
        in[2] = 0;
    }
    if (Contains_4934B0(lx, hy)) {
        n++;
        in[3] = 0;
    }
    if (n == 4)
        return 3;
    if (n > 0)
        return 2;
    Pt2_496480 a;
    Pt2_496480 b;
    Pt2_496480 out;
    int e;
    for (int i = 0; i < count; i++) {
        if (pts[i].x >= lx && pts[i].x <= hx && pts[i].y >= ly && pts[i].y <= hy)
            goto hit;
    }
    a.x = lx;
    a.y = ly;
    b.x = hx;
    b.y = ly;
    if (Cross_493580(1, &a, &b, &out, &e)) {
hit:
        return 1;
    }
    a.x = hx;
    a.y = hy;
    if (Cross_493580(1, &a, &b, &out, &e))
        return 1;
    b.x = lx;
    b.y = hy;
    if (Cross_493580(1, &a, &b, &out, &e))
        return 1;
    a.x = lx;
    a.y = ly;
    return Cross_493580(1, &a, &b, &out, &e) != 0;
}

// 0x492DC0 — do two polygons overlap (bounds, vertices inside, edge crossings)?
MATCH_FUNC(0x492DC0)
bool Obs_496480::Overlaps_492DC0(Obs_496480* o)
{
    if (o->lo.x > hi.x || o->lo.y > hi.y || o->hi.x < lo.x || o->hi.y < lo.y)
        return 0;
    int i;
    for (i = 0; i < o->count; i++)
        if (Contains_4934B0(o->pts[i].x, o->pts[i].y))
            return 1;
    for (i = 0; i < count; i++)
        if (o->Contains_4934B0(pts[i].x, pts[i].y))
            return 1;
    for (int j = count - 1, k = 0; k < count - 1; j = k++) {
        Pt2_496480 p;
        int e;
        if (o->Cross_493580(1, &pts[k], &pts[j], &p, &e))
            return 1;
    }
    return 0;
}

// 0x492EC0 — append box b (with f == 1 a box with the same id rejects it).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x492EC0)
char Obs_496480::AddBox_492EC0(Box_4954F0* b, char f)
{
    if (f == 1 && boxes) {
        for (int i = 0; i < nBoxes; i++)
            if (boxes[i].id == b->id)
                return 0;
    }
    if (nBoxes >= capBoxes) {
        capBoxes += 16;
        Box_4954F0* nb = (Box_4954F0*)operator new(capBoxes * sizeof(Box_4954F0));
        if (boxes) {
            memcpy(nb, boxes, nBoxes * sizeof(Box_4954F0));
            operator delete(boxes);
        }
        boxes = nb;
    }
    boxes[nBoxes] = *b;
    nBoxes++;
    return 1;
}
#pragma function(memcpy)

// 0x492F80 — add n points to the polygon and rebuild it as their convex hull
// (gift wrapping on a pseudo-angle, starting from the max-y/max-x point);
// points within 1e-7 of an existing vertex are dropped. Scratch buffer
// g_66e804 (capacity g_66e808) is shared by all obstacles.
// WIP: logic and frame shape match; register allocation differs: the
// original keeps the running count in ebp and never caches g_66e804 (reloads
// it at every use), the end pointer spilled to p's slot; ours caches
// g_66e804 in ebp and spills the count, which shifts every later block.
// Tried: separate m vs reusing n, decl order, volatile buffer + locals.
extern Pt2_496480* g_66e804;
extern int g_66e808;
static inline float Angle_492F80(float dy, float dx)
{
    float ax = dx;
    *(int*)&ax &= 0x7fffffff;
    float ay = dy;
    *(int*)&ay &= 0x7fffffff;
    float t = ay + ax;
    float a;
    if (t == 0.0f)
        a = 0.0f;
    else
        a = dy / t;
    if (*(int*)&dx & 0x80000000)
        a = 2.0f - a;
    else if (*(int*)&dy & 0x80000000)
        a = a + 4.0f;
    return a * 90.0f;
}
#pragma intrinsic(memcpy)
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// Sweep 2: permute.py (bestD before bestA, bestAng == a2) 304 -> 292 diff
// lines. Root: VC6 enregisters g_66e804 in ebp across the dedup loop and
// spills the count; orig keeps the count in ebp and reloads the global after
// each int store. A fresh count local instead of reusing n changes nothing.
// W3-H: the two dedup appends through a volatile view of g_66e804 (GV_492F80)
// stop the global's register range: count in ebp like the orig, 292 -> 259.
// Left: orig frame 0x28 (ours 0x24; ours re-spills n to its param home after
// the loop), the start scan re-runs `fld r->y; fcomp start.y` for `>` (ours
// reuses the flags), and the later loops' scheduling.
#define GV_492F80 (*(Pt2_496480* volatile*)&g_66e804)
// WIP: 130 instructions differ (was 165; permute: swapped count++/bestD init, pre/post ++d, comm swaps sizeof/c and carry/a, swapped bestD/bestA, comm swap bestAng==a2, temp tmp1=360-bestA; kept tmp1 because inlining loses gain). Left: register/scheduling differences.
// WIP: 122 instructions differ (was 130; permute: split reassigned cur loop into cur_s1 for gain; removed neutral tmp2 temp and restored a2 compound op). Left: register/scheduling differences.
// 2026-12-21 wave 4: without the volatile 129: slot pointer `(*pg)[n]` reloads after the stores but keeps the
// global in ebp across the loop (129); struct copy, inline setters, an inline Find() of the dedup loop,
// abs through an inline helper: 129-137. The original never promotes g_66e804 in the dedup loop.
// 2026-12-21 wave 5: `last = n - 1` before the hi updates (statement permutation): 117 -> 113. Int-punned
// appends (`*(int*)&g_66e804[n].x = *(int*)&q->x`, or through int*) instead of the volatile view: 129.
WIP_FUNC(0x492F80)
void Obs_496480::AddPts_492F80(Pt2_496480* p, int n)
{
    int total = count + n;
    if (g_66e808 < total) {
        int c = total + 16;
        if (g_66e804)
            operator delete(g_66e804);
        g_66e804 = (Pt2_496480*)operator new(c * sizeof(Pt2_496480));
        g_66e808 = c;
    }
    memcpy(g_66e804, pts, count * sizeof(Pt2_496480));
    Pt2_496480* end = &p[n - 1];
    n = count;
    for (Pt2_496480* q = p; q <= end; q++) {
        int i;
        for (i = 0; i < count; i++) {
            float dx = q->x - g_66e804[i].x;
            *(int*)&dx &= 0x7fffffff;
            if (dx < 1e-7f) {
                float dy = q->y - g_66e804[i].y;
                *(int*)&dy &= 0x7fffffff;
                if (dy < 1e-7f)
                    break;
            }
        }
        if (i == count) {
            GV_492F80[n].x = q->x;
            GV_492F80[n].y = q->y;
            n++;
        }
    }
    if (n > cap) {
        if (pts)
            operator delete(pts);
        if (vals)
            operator delete(vals);
        int c = n + 16;
        pts = (Pt2_496480*)operator new(sizeof(Pt2_496480) * c);
        vals = (int*)operator new(c * 4);
        cap = c;
    }
    Pt2_496480 start = g_66e804[0];
    int cur = 0;
    int i = 0;
    int cur_s1 = cur;
    for (Pt2_496480* r = g_66e804; r <= &g_66e804[n - 1]; r++, i++) {
        if (r->y >= start.y && (r->y > start.y || r->x > start.x)) {
            start = *r;
            cur_s1 = i;
        }
    }
    cur = cur_s1;
    float carry = 0.0f;
    lo.x = hi.x = g_66e804[cur].x;
    float bestA = 0.0f;
    lo.y = hi.y = g_66e804[cur].y;
    count = 0;
    Pt2_496480* d = pts;
    for (;;) {
        *d = g_66e804[cur];
        lo.x = lo.x < d->x ? lo.x : d->x;
        lo.y = d->y > lo.y ? lo.y : d->y;
        int last = n - 1;
        hi.x = hi.x > d->x ? hi.x : d->x;
        hi.y = d->y < hi.y ? hi.y : d->y;
        float bestD = -1.0f;
        if (cur < last)
            g_66e804[cur] = g_66e804[n - 1];
        if (last == 0)
            return;
        count++;
        float bestAng = -1.0f;
        int best = -1;
        for (int k = 0; k < last; k++) {
            float a = Angle_492F80(g_66e804[k].y - d->y, g_66e804[k].x - d->x);
            float a2 = carry + a;
            if (a2 > 360.0f)
                a2 -= 360.0f;
            if (a2 < bestAng)
                continue;
            if (a2 > bestAng) {
                bestAng = a2;
                float ex = d->x - g_66e804[k].x;
                float ey = d->y - g_66e804[k].y;
                best = k;
                bestD = ey * ey + ex * ex;
                bestA = a;
            } else {
                float ex = d->x - g_66e804[k].x;
                float ey = d->y - g_66e804[k].y;
                float dd = ey * ey + ex * ex;
                if (dd > bestD) {
                    best = k;
                    bestA = a;
                    bestD = dd;
                }
            }
        }
        if (best < 0)
            return;
        if (count > 1) {
            float a2 = Angle_492F80(start.y - d->y, start.x - d->x) + carry;
            if (a2 > 360.0f)
                a2 -= 360.0f;
            if (a2 > bestAng)
                return;
            if (a2 == bestAng) {
                float ex = d->x - start.x;
                float ey = d->y - start.y;
                if (ey * ey + ex * ex > bestD)
                    return;
            }
        }
        float tmp1 = 360.0f - bestA;
        carry = tmp1;
        n = last;
        ++d;
        cur = best;
    }
}
#pragma function(memcpy)

// 0x493460 — merge o into this: its boxes (deduplicated), then its points.
MATCH_FUNC(0x493460)
char Obs_496480::Merge_493460(Obs_496480* o)
{
    for (int i = 0; i < o->nBoxes; i++)
        AddBox_492EC0(&o->boxes[i], 1);
    AddPts_492F80(o->pts, o->count);
    return 1;
}

// 0x4934B0 — point in polygon (even-odd crossing test).
MATCH_FUNC(0x4934B0)
bool Obs_496480::Contains_4934B0(float x, float y)
{
    bool in = false;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        float xi = pts[i].x;
        float yi = pts[i].y;
        float xj = pts[j].x;
        float yj = pts[j].y;
        if (((yi <= y && y < yj) || (yj <= y && y < yi)) && x < (xj - xi) * (y - yi) / (yj - yi) + xi)
            in = !in;
    }
    return in;
}

// 0x493580 — nearest crossing of segment a..b with the polygon edges: the
// point to *out, the edge to *edge (wrapping count to 0). Without `ends` a hit
// at a itself (within 1e-7) is ignored.
MATCH_FUNC(0x493580)
bool Obs_496480::Cross_493580(char ends, Pt2_496480* a, Pt2_496480* b, Pt2_496480* out, int* edge)
{
    *edge = -1;
    float best = 1e11f;
    S492890Seg s;
    s.a = *a;
    s.b = *b;
    for (int i = 1; i <= count; i++) {
        S492890Seg t;
        t.a = pts[i - 1];
        if (i == count)
            t.b = pts[0];
        else
            t.b = pts[i];
        Pt2_496480 p;
        if (!SegIsect_492890(&s, &t, (S492890Pt*)&p))
            continue;
        if (!ends) {
            float dx = p.x - a->x;
            *(int*)&dx &= 0x7fffffff;
            if (dx < 1e-7f) {
                float dy = p.y - a->y;
                *(int*)&dy &= 0x7fffffff;
                if (dy < 1e-7f)
                    continue;
            }
        }
        float dx = p.x - a->x;
        float dy = p.y - a->y;
        float d = dx * dx + dy * dy;
        if (*edge < 0) {
            best = d;
            *edge = i;
            *out = p;
        } else if (d < best) {
            best = d;
            *edge = i;
            *out = p;
        }
    }
    if (*edge == count)
        *edge = 0;
    return *edge >= 0;
}


// 0x493710 — insert point p with value v at index `at` (0 = append).
MATCH_FUNC(0x493710)
void Obs_496480::Insert_493710(Pt2_496480* p, int at, int v)
{
    Reserve_4937C0(count + 1);
    if (at == 0)
        at = count - 1;
    for (int i = count - 1; i > at; i--) {
        pts[i] = pts[i - 1];
        vals[i] = vals[i - 1];
    }
    pts[at] = *p;
    vals[at] = v;
}

// 0x493780 — set every per-point value to -1.
MATCH_FUNC(0x493780)
void Obs_496480::Reset_493780()
{
    for (int i = 0; i < count; ++i)
        vals[i] = -1;
}

// 0x4937A0 — per-point value of point a2 (-1 when out of range).
MATCH_FUNC(0x4937A0)
int Obs_496480::Find_4937A0(int a2)
{
    if (a2 < 0 || a2 >= this->count)
        return -1;
    else
        return vals[a2];
}

// 0x4937C0 — set the point count to n, growing both arrays by 16 if needed.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4937C0)
void Obs_496480::Reserve_4937C0(int n)
{
    count = n;
    if (n > cap) {
        cap += 16;
        Pt2_496480* np = (Pt2_496480*)operator new(cap * sizeof(Pt2_496480));
        int* nv = (int*)operator new(cap * 4);
        if (pts) {
            memcpy(np, pts, count * sizeof(Pt2_496480));
            operator delete(pts);
        }
        pts = np;
        if (vals) {
            memcpy(nv, vals, count * 4);
            operator delete(vals);
        }
        vals = nv;
    }
}
#pragma function(memcpy)

// 0x493860 — ray from p in direction dir (0 -y, 1 +y, 2 -x, 3 +x) to the
// nearest box edge.
MATCH_FUNC(0x493860)
char Obs_496480::Ray_493860(Pt2_496480* p, int dir, int skip, Pt2_496480* out, int* hit, int* side)
{
    switch (dir) {
    case 0:
        return RayDown_493910(p, skip, out, hit, side);
    case 1:
        return RayUp_4939E0(p, skip, out, hit, side);
    case 2:
        return RayLeft_493AB0(p, skip, out, hit, side);
    case 3:
        return RayRight_493B80(p, skip, out, hit, side);
    }
    return 0;
}

// 0x493910 — ray toward -y: nearest box edge below p (box `skip` only when
// strictly past it); the edge to out->y, box/side to *hit/*side.
MATCH_FUNC(0x493910)
char Obs_496480::RayDown_493910(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side)
{
    float best = 3.4028235e38f;
    char found = 0;
    out->x = p->x;
    Box_4954F0* b = boxes;
    for (int i = 0; i < nBoxes; i++, b++) {
        if (p->x < b->x0 || p->x > b->x1)
            continue;
        float edge;
        int s;
        if (i == skip ? p->y > b->y1 : p->y >= b->y1) {
            edge = b->y1;
            s = 0;
        } else if (p->y > b->y0) {
            edge = b->y0;
            s = 2;
        } else
            continue;
        float d = p->y - edge;
        if (d < best) {
            best = d;
            *hit = i;
            *side = s;
            found = 1;
            out->y = edge;
        }
    }
    return found;
}

// 0x4939E0 — ray toward +y.
MATCH_FUNC(0x4939E0)
char Obs_496480::RayUp_4939E0(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side)
{
    float best = 3.4028235e38f;
    char found = 0;
    out->x = p->x;
    Box_4954F0* b = boxes;
    for (int i = 0; i < nBoxes; i++, b++) {
        if (p->x < b->x0 || p->x > b->x1)
            continue;
        float edge;
        int s;
        if (i == skip ? p->y < b->y0 : p->y <= b->y0) {
            edge = b->y0;
            s = 2;
        } else if (p->y < b->y1) {
            edge = b->y1;
            s = 0;
        } else
            continue;
        float d = edge - p->y;
        if (d < best) {
            best = d;
            *hit = i;
            *side = s;
            found = 1;
            out->y = edge;
        }
    }
    return found;
}

// 0x493AB0 — ray toward -x.
MATCH_FUNC(0x493AB0)
char Obs_496480::RayLeft_493AB0(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side)
{
    float best = 3.4028235e38f;
    char found = 0;
    out->y = p->y;
    Box_4954F0* b = boxes;
    for (int i = 0; i < nBoxes; i++, b++) {
        if (p->y < b->y0 || p->y > b->y1)
            continue;
        float edge;
        int s;
        if (i == skip ? p->x > b->x1 : p->x >= b->x1) {
            edge = b->x1;
            s = 1;
        } else if (p->x > b->x0) {
            edge = b->x0;
            s = 3;
        } else
            continue;
        float d = p->x - edge;
        if (d < best) {
            best = d;
            *hit = i;
            *side = s;
            found = 1;
            out->x = edge;
        }
    }
    return found;
}

// 0x493B80 — ray toward +x.
MATCH_FUNC(0x493B80)
char Obs_496480::RayRight_493B80(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side)
{
    float best = 3.4028235e38f;
    char found = 0;
    out->y = p->y;
    Box_4954F0* b = boxes;
    for (int i = 0; i < nBoxes; i++, b++) {
        if (p->y < b->y0 || p->y > b->y1)
            continue;
        float edge;
        int s;
        if (i == skip ? p->x < b->x0 : p->x <= b->x0) {
            edge = b->x0;
            s = 3;
        } else if (p->x < b->x1) {
            edge = b->x1;
            s = 1;
        } else
            continue;
        float d = edge - p->x;
        if (d < best) {
            best = d;
            *hit = i;
            *side = s;
            found = 1;
            out->x = edge;
        }
    }
    return found;
}

// 0x493C50 — ray from p in direction dir (0 -y, 1 +y, 2 -x, 3 +x) to the
// nearest polygon edge.
MATCH_FUNC(0x493C50)
char Obs_496480::PolyRay_493C50(Pt2_496480* p, int dir, Pt2_496480* out, int* edge)
{
    char r = 0;
    switch (dir) {
    case 0:
        r = PolyDown_493CD0(p, out, edge);
        break;
    case 1:
        r = PolyUp_493E60(p, out, edge);
        break;
    case 2:
        r = PolyLeft_493FE0(p, out, edge);
        break;
    case 3:
        r = PolyRight_494150(p, out, edge);
        break;
    }
    return r;
}

// 0x493CD0 — polygon ray toward -y: the nearest edge at or below p within its
// x span (a horizontal edge clamps to p); point to out->y, edge to *edge.
MATCH_FUNC(0x493CD0)
char Obs_496480::PolyDown_493CD0(Pt2_496480* p, Pt2_496480* out, int* edge)
{
    out->x = p->x;
    char found = 0;
    float best = 3.4028235e38f;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        Pt2_496480* a = &pts[i];
        Pt2_496480* b = &pts[j];
        float x0, x1;
        if (a->x < b->x) {
            x0 = a->x;
            x1 = b->x;
        } else {
            x0 = b->x;
            x1 = a->x;
        }
        if (x0 > p->x || p->x > x1)
            continue;
        float y0, y1;
        if (a->y < b->y) {
            y0 = a->y;
            y1 = b->y;
        } else {
            y0 = b->y;
            y1 = a->y;
        }
        if (y0 > p->y)
            continue;
        float dx = b->x - a->x;
        float y;
        if ((float)(*(unsigned int*)&dx & 0x7fffffff) < 1e-7f) {
            y = p->y >= y1 ? y1 : p->y;
        } else {
            y = (p->x - a->x) / dx * (b->y - a->y) + a->y;
            if (y > p->y)
                continue;
        }
        float d = p->y - y;
        if (d < best) {
            best = d;
            *edge = i;
            found = 1;
            out->y = y;
        }
    }
    return found;
}

// 0x493E60 — polygon ray toward +y.
MATCH_FUNC(0x493E60)
char Obs_496480::PolyUp_493E60(Pt2_496480* p, Pt2_496480* out, int* edge)
{
    out->x = p->x;
    char found = 0;
    float best = 3.4028235e38f;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        Pt2_496480* a = &pts[i];
        Pt2_496480* b = &pts[j];
        float x0, x1;
        if (a->x < b->x) {
            x0 = a->x;
            x1 = b->x;
        } else {
            x0 = b->x;
            x1 = a->x;
        }
        if (x0 > p->x || p->x > x1)
            continue;
        float y0, y1;
        if (a->y < b->y) {
            y0 = a->y;
            y1 = b->y;
        } else {
            y0 = b->y;
            y1 = a->y;
        }
        if (y1 < p->y)
            continue;
        float dx = b->x - a->x;
        float y;
        if ((float)(*(unsigned int*)&dx & 0x7fffffff) < 1e-7f) {
            y = p->y > y0 ? p->y : y0;
        } else {
            y = (p->x - a->x) / dx * (b->y - a->y) + a->y;
            if (y < p->y)
                continue;
        }
        float d = y - p->y;
        if (d < best) {
            best = d;
            *edge = i;
            found = 1;
            out->y = y;
        }
    }
    return found;
}

// 0x493FE0 — polygon ray toward -x (note: seeds out->x, not out->y).
MATCH_FUNC(0x493FE0)
char Obs_496480::PolyLeft_493FE0(Pt2_496480* p, Pt2_496480* out, int* edge)
{
    char found = 0;
    float best = 3.4028235e38f;
    out->x = p->x;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        Pt2_496480* a = &pts[i];
        Pt2_496480* b = &pts[j];
        float y0, y1;
        if (a->y < b->y) {
            y0 = a->y;
            y1 = b->y;
        } else {
            y0 = b->y;
            y1 = a->y;
        }
        if (y0 > p->y || p->y > y1)
            continue;
        float x0, x1;
        if (a->x < b->x) {
            x0 = a->x;
            x1 = b->x;
        } else {
            x0 = b->x;
            x1 = a->x;
        }
        if (x0 > p->x)
            continue;
        float dy = b->y - a->y;
        float x;
        if ((float)(*(unsigned int*)&dy & 0x7fffffff) < 1e-7f) {
            x = p->x >= x1 ? x1 : p->x;
        } else {
            x = (p->y - a->y) / dy * (b->x - a->x) + a->x;
            if (x > p->x)
                continue;
        }
        float d = p->x - x;
        if (d < best) {
            best = d;
            *edge = i;
            found = 1;
            out->x = x;
        }
    }
    return found;
}

// 0x494150 — polygon ray toward +x.
MATCH_FUNC(0x494150)
char Obs_496480::PolyRight_494150(Pt2_496480* p, Pt2_496480* out, int* edge)
{
    char found = 0;
    float best = 3.4028235e38f;
    out->y = p->y;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        Pt2_496480* a = &pts[i];
        Pt2_496480* b = &pts[j];
        float y0, y1;
        if (a->y < b->y) {
            y0 = a->y;
            y1 = b->y;
        } else {
            y0 = b->y;
            y1 = a->y;
        }
        if (y0 > p->y || p->y > y1)
            continue;
        float x0, x1;
        if (a->x < b->x) {
            x0 = a->x;
            x1 = b->x;
        } else {
            x0 = b->x;
            x1 = a->x;
        }
        if (x1 < p->x)
            continue;
        float dy = b->y - a->y;
        float x;
        if ((float)(*(unsigned int*)&dy & 0x7fffffff) < 1e-7f) {
            x = p->x > x0 ? p->x : x0;
        } else {
            x = (p->y - a->y) / dy * (b->x - a->x) + a->x;
            if (x < p->x)
                continue;
        }
        float d = x - p->x;
        if (d < best) {
            best = d;
            *edge = i;
            found = 1;
            out->x = x;
        }
    }
    return found;
}

// 0x4942C0 — is p strictly inside any of the axis boxes?
MATCH_FUNC(0x4942C0)
char Obs_496480::InBox_4942C0(Pt2_496480* p)
{
    for (int i = 0; i < nBoxes; i++) {
        if (p->x > boxes[i].x0 && p->x < boxes[i].x1 && p->y > boxes[i].y0 && p->y < boxes[i].y1)
            return 1;
    }
    return 0;
}

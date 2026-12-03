// C_cluster_493710 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"

// Obs_496480 — the path finder's obstacle polygon (same class as the free_ui
// view Obs_496480; ctor 0x4929C0 there): points +0x00/+0x04 (cap +0x08,
// values +0x0C), bounds lo +0x10 / hi +0x18, and an axis-box list +0x20/+0x28
// (20-byte {x0,y0,x1,y1,id}) used by the ray casts.
struct Pt2_496480 { float x; float y; };
struct Box_4954F0 { float x0; float y0; float x1; float y1; int id; };

// free_ui.cpp: segment/segment intersection (cdecl, WIP there).
struct S492890Seg { Pt2_496480 a; Pt2_496480 b; };
struct S492890Pt { float x, y; };
extern char SegIsect_492890(S492890Seg* a, S492890Seg* b, S492890Pt* out);

class Obs_496480 {
public:
    int count;          // +0x00
    Pt2_496480* pts;    // +0x04
    int cap;            // +0x08
    int* vals;          // +0x0c
    Pt2_496480 lo;      // +0x10
    Pt2_496480 hi;      // +0x18
    int nBoxes;         // +0x20
    int capBoxes;       // +0x24
    Box_4954F0* boxes;  // +0x28

    void Reserve_4937C0(int n);
    char SetBox_492AA0(Pt2_496480* a, Pt2_496480* b);
    int Classify_492B30(Pt2_496480* plo, Pt2_496480* phi, unsigned char* in);
    bool Overlaps_492DC0(Obs_496480* o);
    bool Contains_4934B0(float x, float y);
    bool Cross_493580(char ends, Pt2_496480* a, Pt2_496480* b, Pt2_496480* out, int* edge);
    char Ray_493860(Pt2_496480* p, int dir, int skip, Pt2_496480* out, int* hit, int* side);
    char RayDown_493910(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side);
    char RayUp_4939E0(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side);
    char RayLeft_493AB0(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side);
    char RayRight_493B80(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side);
    char PolyRay_493C50(Pt2_496480* p, int dir, Pt2_496480* out, int* edge);
    char PolyDown_493CD0(Pt2_496480* p, Pt2_496480* out, int* edge);
    char PolyUp_493E60(Pt2_496480* p, Pt2_496480* out, int* edge);
    char PolyLeft_493FE0(Pt2_496480* p, Pt2_496480* out, int* edge);
    char PolyRight_494150(Pt2_496480* p, Pt2_496480* out, int* edge);
};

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


// 0x4937A0 — bounded pointer-table lookup by count field at +0.
class S4937A0 {
public:
    int count;                    // self[0]
    char pad_04[3*4 - 4];
    int* table;                   // self[3]

    int Get_4937A0(int a2);
};

class S493780 {
public:
    int count;
    char pad_04[8];
    int* array_0c;
    void Reset_493780();
};
MATCH_FUNC(0x493780)
void S493780::Reset_493780()
{
    for (int i = 0; i < *(int*)((char*)this); ++i)
        ((int*)(*(int*)((char*)this + 0x0c)))[i] = -1;
}

MATCH_FUNC(0x4937A0)
int S4937A0::Get_4937A0(int a2)
{
    if (a2 < 0 || a2 >= this->count)
        return -1;
    else
        return *(int*)((char*)this->table + 4 * a2);
}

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

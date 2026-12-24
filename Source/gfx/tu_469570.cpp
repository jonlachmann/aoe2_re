// C_cluster_469570 — formation path list; see the header.
#include "ptrint.h"
#include "C_cluster_469570.hpp"
#include "crt/crt_callees.hpp"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, fabs)
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern void __cdecl sub_4BE980(int fd, void* buf, int n);

// 0x469570 — init: zero count, the sentinel node and the lengths; the
// sentinel links to itself.
MATCH_FUNC(0x469570)
C_cluster_469570* C_cluster_469570::Init_469570()
{
    int zero = 0;
    count_00 = zero;
    char* p = (char*)&head_04;
    *(int*)p = zero;
    *(int*)(p + 4) = zero;
    *(int*)(p + 8) = zero;
    *(int*)(p + 0xc) = zero;
    *(int*)(p + 0x10) = zero;
    *(int*)(p + 0x14) = zero;
    *(int*)(p + 0x18) = zero;
    *(int*)(p + 0x1c) = zero;
    *(int*)(p + 0x20) = zero;
    *(int*)(p + 0x24) = zero;
    *(int*)(p + 0x28) = zero;
    *(int*)(p + 0x2c) = zero;
    *(void**)(p + 0x30) = p;
    *(void**)(p + OFF(TPathNode, 0x34, 56)) = p;
    *(int*)&this->len_3c = zero;
    *(int*)&this->max_40 = zero;
    *(void**)((char*)this + OFF(C_cluster_469570, 0x34, 56)) = p;
    *(void**)((char*)this + OFF(C_cluster_469570, 0x38, 64)) = p;
    return this;
}

// 0x4695B0 — dtor body: tail call to Clear (0x469AB0).
MATCH_FUNC(0x4695B0)
void C_cluster_469570::Dtor_4695B0()
{
    Clear_469AB0();
}

// 0x4695C0 — walk `dist` along the path from the head: the point there,
// and the averaged/normalised +0x0C and +0x24 vectors of that node.
MATCH_FUNC(0x4695C0)
int C_cluster_469570::Sample_4695C0(PTRINT a1, float dist, Vector3* pos, Vector3* dir, Vector3* dir2)
{
    Vector3 v;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    dir->x = 0.0f;
    dir->y = 0.0f;
    dir->z = 0.0f;
    dir2->x = 0.0f;
    dir2->y = 0.0f;
    dir2->z = 0.0f;
    if (count_00 > 1) {
        TPathNode* n = head_04.next_30;
        v = n->next_30->pos_00 - n->pos_00;
        v.y = 0.0f;
        float seg = (float)sqrt(v.x * v.x + v.z * v.z);
        float acc = 0.0f;
        while (!(fabs(seg) < 0.0)) {
            if (acc + seg >= dist) {
                if (dist > 0.0f) {
                    float t = (dist - acc) / seg;
                    *pos = v;
                    pos->x *= t;
                    pos->y *= t;
                    pos->z *= t;
                    pos->x += n->pos_00.x;
                    pos->y += n->pos_00.y;
                    pos->z += n->pos_00.z;
                } else {
                    *pos = n->pos_00;
                }
                *dir = n->vec_0c + n->prev_34->vec_0c;
                float hx = dir->x * 0.5f;
                float hy = dir->y * 0.5f;
                float hz = dir->z * 0.5f;
                float m = (float)sqrt(hz * hz + hy * hy + hx * hx);
                dir->x = hx / m;
                dir->y = hy / m;
                dir->z = hz / m;
                *dir2 = n->vec_24 + n->prev_34->vec_24;
                hx = dir2->x * 0.5f;
                hy = dir2->y * 0.5f;
                hz = dir2->z * 0.5f;
                m = (float)sqrt(hz * hz + hy * hy + hx * hx);
                dir2->x = hx / m;
                dir2->y = hy / m;
                dir2->z = hz / m;
                return 1;
            }
            n = n->next_30;
            acc += seg;
            if (n->next_30 == &head_04)
                break;
            v = n->next_30->pos_00 - n->pos_00;
            v.y = 0.0f;
            seg = (float)sqrt(v.x * v.x + v.z * v.z);
        }
    }
    return 0;
}

// 0x469870 — push a waypoint at the head (y flattened), add its ground
// distance to the next node, then drop tail nodes while the length minus
// the last segment still exceeds the limit.
MATCH_FUNC(0x469870)
int C_cluster_469570::Push_469870(PTRINT a1, Vector3* pos, Vector3* v0c, Vector3* v18, Vector3* v24)
{
    Vector3 d;
    TPathNode* p = new TPathNode;
    if (!p)
        return 0;
    *(Vector3*)&p->pos_00 = *pos;
    p->pos_00.y = 0;
    *(Vector3*)&p->vec_0c = *v0c;
    *(Vector3*)&p->vec_18 = *v18;
    *(Vector3*)&p->vec_24 = *v24;
    p->prev_34 = &head_04;
    p->next_30 = head_04.next_30;
    head_04.next_30->prev_34 = p;
    head_04.next_30 = p;
    if (++count_00 == 1) {
        len_3c = 0;
    } else {
        d = p->pos_00 - p->next_30->pos_00;
        len_3c += d.Magnitude();
    }
    if (len_3c > max_40 && count_00 > 1) {
        TPathNode* last = head_04.prev_34;
        d = last->pos_00 - last->prev_34->pos_00;
        float seg = d.Magnitude();
        while (len_3c - seg > max_40 && count_00 > 1) {
            TPathNode* q = last->prev_34;
            if (q == &head_04)
                break;
            last->next_30->prev_34 = q;
            last->prev_34->next_30 = last->next_30;
            free_5F90B0(last);
            len_3c -= seg;
            count_00--;
            last = q;
            d = last->pos_00 - last->prev_34->pos_00;
            seg = d.Magnitude();
        }
    }
    return 1;
}

// 0x469AB0 — free every node and reset the list.
MATCH_FUNC(0x469AB0)
void C_cluster_469570::Clear_469AB0()
{
    TPathNode* p = head_04.next_30;
    if (p != &head_04) {
        do {
            TPathNode* nx = p->next_30;
            free_5F90B0(p);
            p = nx;
        } while (p != &head_04);
    }
    head_04.next_30 = &head_04;
    head_04.prev_34 = &head_04;
    count_00 = 0;
}

// 0x469AF0 — write the count, every node's four vectors and the lengths.
MATCH_FUNC(0x469AF0)
void C_cluster_469570::Save_469AF0(int fd)
{
    sub_4BEBD0(fd, this, 4);
    for (TPathNode* p = head_04.next_30; p != &head_04; p = p->next_30) {
        sub_4BEBD0(fd, &p->pos_00, 12);
        sub_4BEBD0(fd, &p->vec_0c, 12);
        sub_4BEBD0(fd, &p->vec_18, 12);
        sub_4BEBD0(fd, &p->vec_24, 12);
    }
    sub_4BEBD0(fd, &len_3c, 4);
    sub_4BEBD0(fd, &max_40, 4);
}

// 0x469B70 — clear, read the count and append that many nodes at the tail,
// then the lengths.
MATCH_FUNC(0x469B70)
void C_cluster_469570::Load_469B70(int fd)
{
    Clear_469AB0();
    sub_4BE980(fd, this, 4);
    for (int i = 0; i < count_00; i++) {
        TPathNode* p = new TPathNode;
        if (p) {
            sub_4BE980(fd, &p->pos_00, 12);
            sub_4BE980(fd, &p->vec_0c, 12);
            sub_4BE980(fd, &p->vec_18, 12);
            sub_4BE980(fd, &p->vec_24, 12);
            p->next_30 = &head_04;
            p->prev_34 = head_04.prev_34;
            head_04.prev_34->next_30 = p;
            head_04.prev_34 = p;
        }
    }
    sub_4BE980(fd, &len_3c, 4);
    sub_4BE980(fd, &max_40, 4);
}

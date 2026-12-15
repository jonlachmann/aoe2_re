#include "C_cluster_4BF6B0.hpp"
#include <math.h>
#include "ui/S47GetBulk.hpp"
#include "ui/S47D9F0.hpp"
#include "ui/C_cluster_47DA00.hpp"

extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void __cdecl sub_5F90B0(void* p);

// The child payload destroys through virtual slot +0 with argument 1.
class TVt4BF2A0 {
public:
    virtual void slot_00(int a1);
};

// 0x4BF1C0 — vtable-0x62363C grid constructor: store the literal vtable, the
// +0x04 parent object and the +0x0C map object; non-null map derives tiles/
// width/height and the minus-one bounds, null zeroes them; clear the lists and
// pools, register with the parent when a2 is set, else init the grid when a3.
MATCH_FUNC(0x4BF1C0)
C_cluster_4BF6B0* C_cluster_4BF6B0::Init_4BF1C0(int a1, int a2, char a3)
{
    *(int*)((char*)this) = 0x62363c;
    field_04 = a2;
    map = (void*)a1;
    if (a1)
    {
        tiles = (MapTile4BF6B0**)((S47GetBulk*)map)->Get_47D9E0();
        width = ((S47D9F0*)map)->Get_47D9F0();
        height = ((C_cluster_47DA00*)map)->Get_47DA00();
        width_m1 = width - 1;
        height_m1 = height - 1;
    }
    else
    {
        tiles = 0;
        width = 0;
        height = 0;
        width_m1 = 0;
        height_m1 = 0;
    }
    children = 0;
    pool_28 = 0;
    pool_2c = 0;
    cells_30 = 0;
    rows = 0;
    if (field_04 == 0)
    {
        if (a3)
            InitGrid_4BF4B0();
    }
    else
    {
        ((C_cluster_4BF6B0*)field_04)->AddChild_4BF410(this);
        ((C_cluster_4BF6B0*)field_04)->M_4BF670(&pool_28, &pool_2c, &cells_30, &rows);
    }
    return this;
}

// 0x4BF280 — scalar deleting destructor over the vtable 0x62363C view.
MATCH_FUNC(0x4BF280)
C_cluster_4BF6B0* C_cluster_4BF6B0::D_4BF280(int flags)
{
    D_4BF2A0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4BF2A0 — clear the literal vtable 0x62363C, destroy every +0x08 child
// payload through virtual slot +0, then unregister from the +0x04 owner
// (freeing pools) or just clear them; both zero map/tiles/width/height.
MATCH_FUNC(0x4BF2A0)
void C_cluster_4BF6B0::D_4BF2A0()
{
    GridLink4BF6B0* l = children;
    *(int*)this = 0x62363c;
    while (l)
    {
        C_cluster_4BF6B0* o = l->obj;
        if (o)
            ((TVt4BF2A0*)o)->slot_00(1);
        l = children;
    }
    if (!field_04)
    {
        Clear_4BF590();
        map = 0;
        tiles = 0;
        width = 0;
        height = 0;
        return;
    }
    ((C_cluster_4BF6B0*)field_04)->Remove_4BF450(this);
    pool_28 = 0;
    pool_2c = 0;
    cells_30 = 0;
    rows = 0;
    map = 0;
    tiles = 0;
    width = 0;
    height = 0;
}

// 0x4BF310 — run the child generators: insertion-sort the +0x08 child links
// by each child's +0x24 priority (0x409DF0, ascending), log, then run every
// child through its virtual slot +4 (pumping the comm object first); 0 as
// soon as one fails.
#include "game/C_global_66451C.hpp"   // g_664520
class T4BF310Obj {
public:
    virtual void slot_00(int a1);
    virtual char slot_04();
    float Get_409DF0();
};
struct T4BF310Link { T4BF310Obj* obj; T4BF310Link* next; };
extern int g_669558;
extern int __cdecl rand_5FCA45();
extern void __cdecl sub_4378C0(int a1, ...);
typedef void (__cdecl* Log3_4BF310)(int, char*, int);
MATCH_FUNC(0x4BF310)
char C_cluster_4BF6B0::Run_4BF310()
{
    T4BF310Link* sorted = 0;
    T4BF310Link* n = (T4BF310Link*)children;
    while (n)
    {
        T4BF310Link* next = n->next;
        if (sorted && !(n->obj->Get_409DF0() < sorted->obj->Get_409DF0()))
        {
            for (T4BF310Link* p = sorted; p; p = p->next)
            {
                if (!p->next || n->obj->Get_409DF0() < p->next->obj->Get_409DF0())
                {
                    n->next = p->next;
                    p->next = n;
                    break;
                }
            }
        }
        else
        {
            n->next = sorted;
            sorted = n;
        }
        n = next;
    }
    children = (GridLink4BF6B0*)sorted;
    ((Log3_4BF310)sub_4378C0)(g_669558, (char*)0x653a30, rand_5FCA45());
    for (T4BF310Link* l = (T4BF310Link*)children; l; l = l->next)
    {
        if (g_664520)
            g_664520->M_427120();
        if (!l->obj->slot_04())
            return 0;
        ((Log3_4BF310)sub_4378C0)(g_669558, (char*)0x6539f4, rand_5FCA45());
    }
    return 1;
}

// 0x4BF410 — prepend a child object to the +0x08 GridLink list, returning
// false for a null payload.
MATCH_FUNC(0x4BF410)
char C_cluster_4BF6B0::AddChild_4BF410(void* obj)
{
    if (!obj)
        return 0;
    GridLink4BF6B0* l = (GridLink4BF6B0*)sub_5F8FF0(1, 8);
    l->next = children;
    l->obj = (C_cluster_4BF6B0*)obj;
    children = l;
    return 1;
}

// 0x4BF450 — unlink the child GridLink whose +0 payload equals obj and free it.
// WIP: loop-walk now exact (pp in eax, cur in ecx); only the first-branch
// deref base differs — original `mov eax,[edx+4]` (through gone), ours
// `mov eax,[eax+4]` (through n). Tried declaration/statement orders, same-type
// and void/char casts, second local views; permute --climb 4 plateau.
WIP_FUNC(0x4BF450)
char C_cluster_4BF6B0::Remove_4BF450(void* obj)
{
    GridLink4BF6B0* gone = 0;
    GridLink4BF6B0* n = children;
    if (n)
    {
        if (n->obj == (C_cluster_4BF6B0*)obj)
        {
            gone = n;
            children = gone->next;
        }
        else
        {
            GridLink4BF6B0** pp = &n->next;
            if (!*pp)
                return 0;
            for (;;)
            {
                if ((*pp)->obj == (C_cluster_4BF6B0*)obj)
                {
                    gone = *pp;
                    *pp = gone->next;
                }
                pp = &(*pp)->next;
                if (!*pp)
                    break;
            }
        }
    }
    if (gone)
    {
        sub_5F90B0(gone);
        return 1;
    }
    return 0;
}

// 0x4BF4B0 — allocate the width*height grid (+0x28), the per-row grid
// addresses (+0x2C), the width*height 0x18 nodes (+0x30) and their row
// pointers (+0x34); stamp each node +0/+4 with the column/row index.
MATCH_FUNC(0x4BF4B0)
void C_cluster_4BF6B0::InitGrid_4BF4B0()
{
    int i;
    int j;
    pool_28 = (int*)sub_5F8FF0(width * height, 1);
    pool_2c = (int*)sub_5F8FF0(height, 4);
    for (i = 0; i < height; i++)
        pool_2c[i] = (int)((char*)pool_28 + i * width);
    cells_30 = (int*)sub_5F8FF0(width * height, 0x18);
    rows = (GridNode4BF6B0**)sub_5F8FF0(height, 4);
    for (i = 0; i < height; i++)
        rows[i] = (GridNode4BF6B0*)((char*)cells_30 + i * width * 0x18);
    for (i = 0; i < height; i++)
    {
        for (j = 0; j < width; j++)
        {
            rows[i][j].a = j;
            rows[i][j].b = i;
        }
    }
}

// 0x4BF590 — free and zero the four pooled pointers at +0x28..+0x34.
MATCH_FUNC(0x4BF590)
void C_cluster_4BF6B0::Clear_4BF590()
{
    if (pool_28)
        sub_5F90B0(pool_28);
    pool_28 = 0;
    if (pool_2c)
        sub_5F90B0(pool_2c);
    pool_2c = 0;
    if (cells_30)
        sub_5F90B0(cells_30);
    cells_30 = 0;
    if (rows)
        sub_5F90B0(rows);
    rows = 0;
}

MATCH_FUNC(0x4BF5F0)
void C_cluster_4BF6B0::Propagate_4BF5F0()
{
    for (GridLink4BF6B0* l = children; l; l = l->next)
        l->obj->SetMap_4BF610(map);
}

MATCH_FUNC(0x4BF610)
void C_cluster_4BF6B0::SetMap_4BF610(void* m)
{
    map = m;
    if (m) {
        tiles = (MapTile4BF6B0**)((S47GetBulk*)map)->Get_47D9E0();
        width = ((S47D9F0*)map)->Get_47D9F0();
        height = ((C_cluster_47DA00*)map)->Get_47DA00();
        width_m1 = width - 1;
        height_m1 = height - 1;
        Propagate_4BF5F0();
    } else {
        tiles = 0;
        width = 0;
        height = 0;
        width_m1 = 0;
        height_m1 = 0;
        Propagate_4BF5F0();
    }
}

// 0x4BF670 — copy the four +0x28/+0x2C/+0x30/+0x34 pool pointers through the
// four out pointers when each out argument is non-null.
MATCH_FUNC(0x4BF670)
void C_cluster_4BF6B0::M_4BF670(void* a1, void* a2, void* a3, void* a4)
{
    if (a1)
        *(int**)a1 = pool_28;
    if (a2)
        *(int**)a2 = pool_2c;
    if (a3)
        *(int**)a3 = cells_30;
    if (a4)
        *(GridNode4BF6B0***)a4 = rows;
}

MATCH_FUNC(0x4BF6B0)
void C_cluster_4BF6B0::Set_4BF6B0(int* out)
{
    *(int*)out = -1;
    *(int*)((char*)out + 4) = -1;
    int zero = 0;
    *(int*)((char*)out + 0x10) = zero;
    *(int*)((char*)out + 0x14) = zero;
    *(int*)((char*)out + 8) = zero;
    *(int*)((char*)out + 0xc) = zero;
}

MATCH_FUNC(0x4BF700)
void C_cluster_4BF6B0::Push_4BF700(GridNode4BF6B0* head, int x, int y, int c, float key)
{
    GridNode4BF6B0* n = &rows[y][x];
    Unlink_4BF810(n);
    GridNode4BF6B0* p = head->next;
    if (p && p->key < key) {
        do {
            head = p;
            p = p->next;
        } while (p && p->key < key);
        Insert_4BF7D0(head, n);
        n->c = c;
        n->key = key;
    } else {
        Insert_4BF7D0(head, n);
        n->c = c;
        n->key = key;
    }
}

MATCH_FUNC(0x4BF790)
GridNode4BF6B0* C_cluster_4BF6B0::Pop_4BF790(GridNode4BF6B0* head, int* a, int* b, int* c)
{
    GridNode4BF6B0* n = head->next;
    if (!n)
        return 0;
    *a = n->a;
    *b = n->b;
    *c = n->c;
    Unlink_4BF810(n);
    return n;
}

MATCH_FUNC(0x4BF7D0)
void C_cluster_4BF6B0::Insert_4BF7D0(GridNode4BF6B0* after, GridNode4BF6B0* n)
{
    if (n->next || n->prev)
        Unlink_4BF810(n);
    n->next = after->next;
    n->prev = after;
    if (after->next)
        after->next->prev = n;
    after->next = n;
}

MATCH_FUNC(0x4BF810)
void C_cluster_4BF6B0::Unlink_4BF810(GridNode4BF6B0* n)
{
    if (n->prev)
        n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    n->next = 0;
    n->prev = 0;
}

MATCH_FUNC(0x4BF840)
void C_cluster_4BF6B0::ClearLinks_4BF840()
{
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++) {
            rows[y][x].next = 0;
            rows[y][x].prev = 0;
        }
}

// 0x4BF6E0 — detach the node from the list headed by its owner: clear the
// successor's prev link and the node's next link.
MATCH_FUNC(0x4BF6E0)
void C_cluster_4BF6B0::M_4BF6E0(GridNode4BF6B0* n)
{
    GridNode4BF6B0* q = n->next;
    if (q != 0)
    {
        q->prev = 0;
        n->next = 0;
    }
}

// 0x4BF980 — compute one placement through 4BF9D0 on a freshly initialised
// 0x18 node, detach the node from the caller's list, return the 4BF9D0 result.
MATCH_FUNC(0x4BF980)
char C_cluster_4BF6B0::M_4BF980(int a1, int a2, int a3, int a4, int a5)
{
    GridNode4BF6B0 node;
    Set_4BF6B0((int*)&node);
    char r = M_4BF9D0(&node, a1, a2, a3, a4, a5);
    M_4BF6E0(&node);
    return r;
}

// 0x4BF9D0 — A* search on the byte state grid (+0x2C rows) from (a1,a2) to
// (*a3,*a4) with per-terrain costs a5: 4 straight steps (states 7/6/4/5),
// 4 diagonals (8/9/0xA/0xB, cost x1.36) allowed only when both adjacent
// straight steps are open; reaching the goal cell (state 2) stores the step
// cell in *a3/*a4.
// WIP (2240 vs 2336 bytes): control flow, x87 sequence and call args match;
// the gap is register/slot allocation. The original spills the terrain byte
// to [esp+0x18] and reloads it (`mov [esp+18],dl; mov eax,[esp+18]; and
// eax,ff`) in the start check, the N/S steps and all four diagonals (only the
// W step loads it with xor/mov dl), keeps x in edx / y in ecx (reloaded after
// each Push) and has a 0x24 frame; ours keeps the terrain in a register
// (xor ebx,ebx; mov bl), x in ebp, frame 0x1c. Function-scope vs block-scope
// terrain locals, char vs unsigned char and a scoped block all compile the same.
#define BF_POOL ((unsigned char**)pool_2c)
#define BF_PX ((int*)a3)
#define BF_PY ((int*)a4)
#define BF_COST ((float*)a5)
#pragma intrinsic(memset)
WIP_FUNC(0x4BF9D0)
char C_cluster_4BF6B0::M_4BF9D0(GridNode4BF6B0* n, int a1, int a2, int a3, int a4, int a5)
{
    float g = 0;
    int wm1 = width - 1;
    int hm1 = height - 1;
    ClearLinks_4BF840();
    memset(pool_28, 0, height * width);
    BF_POOL[a2][a1] = 3;
    unsigned char t0 = tiles[*BF_PY][*BF_PX].terrain;
    BF_POOL[*BF_PY][*BF_PX] = 2;
    if (BF_COST[t0] > 0.0f) {
        int dx = a1 - *BF_PX;
        int dy = a2 - *BF_PY;
        float dist = (float)sqrt((double)(dy * dy + dx * dx));
        while (dist != 0.0) {
        char okS, okN, okW;
        float h;
            if (a2 < hm1) {
                float hs;
                if (*BF_PY > a2)
                    hs = dist - 1.0f;
                else
                    hs = dist + 1.0f;
                int ny = a2 + 1;
                unsigned char* p = &BF_POOL[ny][a1];
                unsigned char s = *p;
                if (s == 0) {
                    unsigned char t = tiles[ny][a1].terrain;
                    float* c = &BF_COST[t];
                    if (*c > 0.0) {
                        float ng = g + *c;
                        *p = 7;
                        Push_4BF700_alias(n, a1, ny, ng, ng + hs);
                        okS = 1;
                    } else {
                        *p = 1;
                        okS = 0;
                    }
                } else if (s == 2) {
                    BF_POOL[ny][a1] = 7;
                    *BF_PX = a1;
                    *BF_PY = ny;
                    return 1;
                } else
                    okS = (s != 1);
            } else
                okS = 0;
            if (a2 > 0) {
                float hn;
                if (*BF_PY < a2)
                    hn = dist - 1.0f;
                else
                    hn = dist + 1.0f;
                int ny = a2 - 1;
                unsigned char* p = &BF_POOL[ny][a1];
                unsigned char s = *p;
                if (s == 0) {
                    unsigned char t = tiles[ny][a1].terrain;
                    float* c = &BF_COST[t];
                    if (*c > 0.0) {
                        float ng = g + *c;
                        *p = 6;
                        Push_4BF700_alias(n, a1, ny, ng, ng + hn);
                        okN = 1;
                    } else {
                        *p = 1;
                        okN = 0;
                    }
                } else if (s == 2) {
                    BF_POOL[ny][a1] = 6;
                    *BF_PX = a1;
                    *BF_PY = ny;
                    return 1;
                } else
                    okN = (s != 1);
            } else
                okN = 0;
            if (a1 > 0) {
                if (*BF_PX < a1)
                    h = dist - 1.0f;
                else
                    h = dist + 1.0f;
                int nx = a1 - 1;
                unsigned char* p = &BF_POOL[a2][nx];
                unsigned char s = *p;
                if (s == 0) {
                    float* c = &BF_COST[tiles[a2][nx].terrain];
                    if (*c > 0.0f) {
                        float ng = g + *c;
                        *p = 4;
                        Push_4BF700_alias(n, nx, a2, ng, ng + h);
                        okW = 1;
                    } else {
                        *p = 1;
                        okW = 0;
                    }
                } else if (s == 2) {
                    BF_POOL[a2][nx] = 4;
                    *BF_PX = nx;
                    *BF_PY = a2;
                    return 1;
                } else
                    okW = (s != 1);
                if (a2 > 0) {
                    int ny = a2 - 1;
                    unsigned char* p = &BF_POOL[ny][nx];
                    unsigned char s = *p;
                    if (s == 0) {
                        unsigned char t = tiles[ny][nx].terrain;
                        float* c = &BF_COST[t];
                        if (*c > 0.0f) {
                            if (okN && okW) {
                                float ng = *c * 1.36f + g;
                                *p = 8;
                                float h2;
                                if (*BF_PY < a2)
                                    h2 = h - 0.41f;
                                else
                                    h2 = h + 0.41f;
                                Push_4BF700_alias(n, nx, ny, ng, h2 + ng);
                            }
                        } else
                            *p = 1;
                    } else if (s == 2) {
                        BF_POOL[ny][nx] = 8;
                        *BF_PX = nx;
                        *BF_PY = ny;
                        return 1;
                    }
                }
                if (a2 < hm1) {
                    int ny = a2 + 1;
                    unsigned char* p = &BF_POOL[ny][nx];
                    unsigned char s = *p;
                    if (s == 0) {
                        unsigned char t = tiles[ny][nx].terrain;
                        float* c = &BF_COST[t];
                        if (*c > 0.0f) {
                            if (okS && okW) {
                                float ng = *c * 1.36f + g;
                                *p = 9;
                                float h2;
                                if (*BF_PY > a2)
                                    h2 = h - 0.41f;
                                else
                                    h2 = h + 0.41f;
                                Push_4BF700_alias(n, nx, ny, ng, h2 + ng);
                            }
                        } else
                            *p = 1;
                    } else if (s == 2) {
                        BF_POOL[ny][nx] = 9;
                        *BF_PX = nx;
                        *BF_PY = ny;
                        return 1;
                    }
                }
            }
            if (a1 < wm1) {
                if (*BF_PX > a1)
                    h = dist - 1.0f;
                else
                    h = dist + 1.0f;
                int nx = a1 + 1;
                unsigned char* p = &BF_POOL[a2][nx];
                unsigned char s = *p;
                if (s == 0) {
                    unsigned char t = tiles[a2][nx].terrain;
                    float* c = &BF_COST[t];
                    if (*c > 0.0f) {
                        float ng = g + *c;
                        *p = 5;
                        Push_4BF700_alias(n, nx, a2, ng, ng + h);
                        okW = 1;
                    } else {
                        *p = 1;
                        okW = 0;
                    }
                } else if (s == 2) {
                    BF_POOL[a2][nx] = 5;
                    *BF_PX = nx;
                    *BF_PY = a2;
                    return 1;
                } else
                    okW = (s != 1);
                if (a2 > 0) {
                    int ny = a2 - 1;
                    unsigned char* p = &BF_POOL[ny][nx];
                    unsigned char s = *p;
                    if (s == 0) {
                        unsigned char t = tiles[ny][nx].terrain;
                        float* c = &BF_COST[t];
                        if (*c > 0.0f) {
                            if (okN && okW) {
                                float ng = *c * 1.36f + g;
                                *p = 0xa;
                                float h2;
                                if (*BF_PY < a2)
                                    h2 = h - 0.4f;
                                else
                                    h2 = h + 0.4f;
                                Push_4BF700_alias(n, nx, ny, ng, h2 + ng);
                            }
                        } else
                            *p = 1;
                    } else if (s == 2) {
                        BF_POOL[ny][nx] = 0xa;
                        *BF_PX = nx;
                        *BF_PY = ny;
                        return 1;
                    }
                }
                if (a2 < hm1) {
                    int ny = a2 + 1;
                    unsigned char* p = &BF_POOL[ny][nx];
                    unsigned char s = *p;
                    if (s == 0) {
                        unsigned char t = tiles[ny][nx].terrain;
                        float* c = &BF_COST[t];
                        if (*c > 0.0f) {
                            if (okS && okW) {
                                float ng = *c * 1.36f + g;
                                *p = 0xb;
                                float h2;
                                if (*BF_PY > a2)
                                    h2 = h - 0.4f;
                                else
                                    h2 = h + 0.4f;
                                Push_4BF700_alias(n, nx, ny, ng, h2 + ng);
                            }
                        } else
                            *p = 1;
                    } else if (s == 2) {
                        BF_POOL[ny][nx] = 0xb;
                        *BF_PX = nx;
                        *BF_PY = ny;
                        return 1;
                    }
                }
            }
            if (!Pop_4BF790(n, &a1, &a2, (int*)&g))
                return 0;
            dx = a1 - *BF_PX;
            dy = a2 - *BF_PY;
            dist = (float)sqrt((double)(dy * dy + dx * dx));
        }
        if (n->next)
            n->next->prev = 0;
        return 1;
    }
    return 0;
}
#pragma function(memset)
#undef BF_POOL
#undef BF_PX
#undef BF_PY
#undef BF_COST

// 0x4C26C0 — validate a radius-r box of tiles around (x,y): every tile must
// have terrain byte == arg3, elevation byte >= arg4 (unsigned), and arg3 must
// not be 0xFF. Returns 1 when the whole box passes, 0 on the first miss. The
// radius arg5 is masked with 0xFF before the bounds are computed.
//
// WIP: 192 vs 195 bytes, logic exact (tile indexing, masking, abs bounds).
// Only register rotation differs: original y1 in ebx / x1 in ebp and tiles
// loaded into eax before the loops; ours swaps that pair (y1 ebp / x1 ebx) and
// keeps the cached tile-row table in ecx, which moves the clamp/loop offsets.
// Tried declaring x1 before y1 (worse, 208) and reloading vs caching tiles.
WIP_FUNC(0x4C26C0)
char C_cluster_4BF6B0::M_4C26C0(int x, int y, unsigned char terrain, unsigned char elevation, int radius)
{
    int r = radius & 0xff;
    int x0 = x - r;
    int y0 = y - r;
    int y1 = y + r;
    int x1 = x + r;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    MapTile4BF6B0** tr = tiles;
    for (int yy = y0; yy <= y1; yy++)
    {
        for (int xi = x0; xi <= x1; xi++)
        {
            if (terrain == 0xff)
                return 0;
            if (tr[yy][xi].terrain != terrain)
                return 0;
            if (tr[yy][xi].elevation < elevation)
                return 0;
        }
    }
    return 1;
}

// 0x4C2790 — RMS tile test at (x,y): with radius > 0 every tile within the
// clamped square must have terrain `need` (never 0xFF) and elevation >=
// minElev, else 0; then return the count of tiles in the clamped 5x5 whose
// elevation byte equals `terr`.
// WIP: register allocation — original keeps j in ecx and spills x1 to the
// radius slot / y1 to [esp+0x14]; ours spills j and keeps x1 in a register.
// b12: an inline Area() helper for the radius block, rows[j][i] indexing
// and a hoisted count all stay >100 lines off. Same family as 0x4CB0E0.
struct RmTile_4C2790 {
    char pad0[4];
    unsigned char b4;   // +4
    unsigned char b5;   // +5 terrain
    unsigned char b6;   // +6 elevation
    char pad7[0x1c - 7];
};
class RmMap_4C2790 {
public:
    char pad0[0x10];
    RmTile_4C2790** rows; // +0x10
    int w;                // +0x14
    int h;                // +0x18
    unsigned char Check_4C2790(unsigned char terr, int x, int y, int radius, unsigned char need, unsigned char minElev);
};
WIP_FUNC(0x4C2790)
unsigned char RmMap_4C2790::Check_4C2790(unsigned char terr, int x, int y, int radius, unsigned char need, unsigned char minElev)
{
    int count = 0;
    if (radius > 0) {
        int x0 = x - radius;
        int y0 = y - radius;
        int x1 = x + radius;
        int y1 = y + radius;
        if (x0 < 0) x0 = 0;
        if (y0 < 0) y0 = 0;
        if (x1 >= w) x1 = w - 1;
        if (y1 >= h) y1 = h - 1;
        for (int j = y0; j <= y1; j++) {
            RmTile_4C2790* p = &rows[j][x0];
            for (int i = x0; i <= x1; i++, p++) {
                if (need == 0xff || p->b5 != need || p->b6 < minElev)
                    return 0;
            }
        }
    }
    int x0 = x - 2;
    int y0 = y - 2;
    int x1 = x + 2;
    int y1 = y + 2;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= w) x1 = w - 1;
    if (y1 >= h) y1 = h - 1;
    for (int j = y0; j <= y1; j++) {
        RmTile_4C2790* p = &rows[j][x0];
        for (int i = x0; i <= x1; i++, p++) {
            if (p->b6 == terr)
                count++;
        }
    }
    return count;
}

// 0x4C2A00 — scale helper: float(250 - a1*15) over three __stdcall args.
MATCH_FUNC(0x4C2A00)
float __stdcall Scale3_4C2A00(int a1, int a2, int a3)
{
    int v = a1 * 3;
    v *= 5;
    int r = 0xfa - v;
    return (float)r;
}

// 0x4C2A20 — scan the whole grid for cells whose terrain and elevation bytes
// equal the two arguments while the occupancy byte is zero, appending each
// cell node to head; then propagate the head list through 4BF890.
MATCH_FUNC(0x4C2A20)
void C_cluster_4BF6B0::M_4C2A20(GridNode4BF6B0* head, unsigned char terrain, unsigned char elevation)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (tiles[y][x].terrain == terrain && tiles[y][x].elevation == elevation
                && ((unsigned char*)pool_2c[y])[x] == 0)
                Insert_4BF7D0(head, &rows[y][x]);
        }
    }
    M_4BF890(head);
}

// 0x4C2AD0 — unlink every node in the square around (x,y) with radius r:
// clamp x0/y0 to 0, x1 to width-1, then walk y0..x1 rows and x0..x1 columns
// (the original reuses x1 as the row bound) and call Unlink_4BF810.
MATCH_FUNC(0x4C2AD0)
void C_cluster_4BF6B0::M_4C2AD0(int x, int y, int r)
{
    int x0 = x - r;
    int y0 = y - r;
    int x1 = x + r;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    int yy = y0;
    if (y0 > x1)
        return;
    for (; yy <= x1; yy++)
    {
        if (x0 > x1)
            continue;
        for (int xx = x0; xx <= x1; xx++)
            Unlink_4BF810(&rows[yy][xx]);
    }
}

extern int __cdecl rand_5FCA45();
extern float g_61c584;   // 0.0f
extern float g_61c588;   // 0.5f

// 0x4BF890 — test helper: initialise 100 local nodes, twice insert nodes from
// a1's +0x10 list at random local indices, then scan pairs of local nodes and
// insert their +0x10 links after a1. Returns nothing (ret 4 proves one arg).
// WIP: stack/layout + loop form (224 vs 234). Original frame 0x968, nodes base
// [esp+0x18], this in ebx, node-pair scans via [esp+0x14] byte offset 0x18
// stepping 0x30 to bound 0x978; ours frame 0x964, nodes base 0x14, this in
// ebp, natural k+=2 loop. Tried the natural for-loop only.
WIP_FUNC(0x4BF890)
void C_cluster_4BF6B0::M_4BF890(GridNode4BF6B0* a1)
{
    GridNode4BF6B0 nodes[100];
    for (int k = 0; k < 100; k++)
        Set_4BF6B0((int*)&nodes[k]);
    for (int pass = 2; pass != 0; pass--)
    {
        while (a1->next != 0)
        {
            int idx = rand_5FCA45() * 100 / 32767;
            if (idx > 99)
                idx = 99;
            Insert_4BF7D0(&nodes[idx], a1->next);
        }
        for (int k = 1; k < 100; k += 2)
        {
            for (;;)
            {
                GridNode4BF6B0* n0 = nodes[k - 1].next;
                if (n0 != 0)
                    Insert_4BF7D0(a1, n0);
                else if (nodes[k].next == 0)
                    break;
                GridNode4BF6B0* n1 = nodes[k].next;
                if (n1 == 0)
                    continue;
                Insert_4BF7D0(a1, n1);
            }
        }
    }
}

// 0x4C4100 — unlink the square around (a1,a2) with radius a3: clamp the lower
// bounds to 0 and the upper bounds to width-1/height-1, then for each row walk
// the cell nodes from x0..x1 through Unlink_4BF810, stepping a node 0x18.
MATCH_FUNC(0x4C4100)
void C_cluster_4BF6B0::M_4C4100(int a1, int a2, int a3)
{
    int x0 = a1 - a3;
    int y0 = a2 - a3;
    int x1 = a1 + a3;
    int y1 = a2 + a3;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    for (int yy = y0; yy <= y1; yy++)
    {
        if (x0 > x1)
            continue;
        for (int xx = x0; xx <= x1; xx++)
            Unlink_4BF810(&rows[yy][xx]);
    }
}

// 0x4C3DB0 — clear the head node's links, choose the square around (a2,a3)
// with radius a5 (a five-arg method; a4 is unused; negative coordinates fall
// back to the whole grid), then chain every occupied cell in row/column order
// through Insert_4BF7D0 onto the head node. Afterwards a random pass picks
// (span_x*span_y)/4 cells and appends the occupied ones to the head.
// WIP (464 vs 445): logic exact, only allocation/layout differs. Original:
// head in edx (loaded before the frame adjustment and spilled to the a5 slot
// [esp+0x34] as p), zero constant in ebx then reused as x0, a2 preloaded in
// ebp (x1 home), a3 in ecx (y1 home); loop keeps p stack, count in esi, x0 in
// ebx, x1 in ebp, row offset ecx, column x edx, cell offset eax. Ours puts
// zero in ebp, a2 in ecx, a3 in ebx, head reloaded late into ebx, p in
// [esp+0x18], count spilled to edx. Tried: ascending vs countdown outer loop,
// natural rows[y][x] vs explicit byte offset, `p=head` before the loop setup,
// chained head/first-zero assignments, head stores before vs after the square
// computation; all keep the same rotation.
WIP_FUNC(0x4C3DB0)
void C_cluster_4BF6B0::M_4C3DB0(GridNode4BF6B0* head, int a2, int a3, int a4, int a5)
{
    head->next = head->prev = 0;
    int x0, y0, x1, y1;
    if (a2 < 0 || a3 < 0 || a5 < 0)
    {
        x0 = y0 = 0;
        x1 = width - 1;
        y1 = height - 1;
    }
    else
    {
        x0 = a2 - a5;
        y0 = a3 - a5;
        x1 = a2 + a5;
        y1 = a3 + a5;
        if (x0 < 0)
            x0 = 0;
        if (y0 < 0)
            y0 = 0;
        if (x1 >= width)
            x1 = width - 1;
        if (y1 >= height)
            y1 = height - 1;
    }
    GridNode4BF6B0* p = head;
    int rowOff = y0 * 4;
    int n = y1 - y0 + 1;
    while (n != 0)
    {
        if (x0 > x1)
        {
            rowOff += 4;
            n--;
            continue;
        }
        int colOff = x0 * 0x18;
        for (int xx = x0; xx <= x1; xx++)
        {
            if (((unsigned char*)(*(int*)((char*)pool_2c + rowOff)))[xx] != 0)
            {
                GridNode4BF6B0* cell =
                    (GridNode4BF6B0*)((char*)*(GridNode4BF6B0**)((char*)rows + rowOff) + colOff);
                Insert_4BF7D0(p, cell);
                p = cell;
            }
            colOff += 0x18;
        }
        rowOff += 4;
        n--;
    }
    int span_x = x1 - x0 - 1;
    int span_y = y1 - y0 - 1;
    if (span_x > 1 && span_y > 1)
    {
        int count = (span_x * span_y) / 4;
        if (count > 0)
        {
            for (int i = count; i != 0; i--)
            {
                int rx = x0 + rand_5FCA45() * span_x / 32767;
                int ry = y0 + rand_5FCA45() * span_y / 32767;
                if (((unsigned char*)pool_2c[ry])[rx] != 0)
                    Insert_4BF7D0(head, &rows[ry][rx]);
            }
        }
    }
}

// 0x4C4C00 — walk the node list built by 0x4C3DB0: pop nodes, check the map
// terrain against a1's +0x04, round the tile record's two float offsets
// (adding 0.5 when fractional), call the tile's vtable slot 0x24, and on a
// false result call a4's slot 0xA4 then decrement the budget.
struct S4C4C00Target {
    int index_00;                 // +0x00
    int terrain_04;               // +0x04 signed desired terrain
    char pad_08[4];
    int count_0c;                 // +0x0C
    int scale_10;                 // +0x10
    char pad_14[4];
    int size_18;                  // +0x18
};

class S4C4C00Tile {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual char V24(void* a1, float fa, float fb, int a4, int a5,
        int a6, int a7, int a8, int a9, int a10, int a11, int a12);
    virtual void V28(float* fx, float* fy, void* map, int a4);
    char pad_04[0x34 - 4];
    float f34;                    // +0x34
    float f38;                    // +0x38
};

class S4C4C00Obj {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual char VA4(int idx, float fa, float fb, int a3, int a4);
    char pad_04[0x74 - 4];
    S4C4C00Tile** tiles_74;       // +0x74 array indexed by a1->index_00
};

MATCH_FUNC(0x4C4C00)
void C_cluster_4BF6B0::M_4C4C00(int a1, int a2, int a3, int a4)
{
    S4C4C00Target* tgt = (S4C4C00Target*)a1;
    GridNode4BF6B0 node;
    Set_4BF6B0((int*)&node);

    M_4C3DB0(&node, a2, a3, 0, tgt->size_18);

    int budget = tgt->count_0c;
    int scale = tgt->scale_10;
    budget += rand_5FCA45() * (scale << 1) / 32767 - scale;
    if (budget < 1)
        budget = 1;

    int a, b, c;
    {
        S4C4C00Obj* obj = (S4C4C00Obj*)a4;
        while (Pop_4BF790(&node, &a, &b, &c))
        {
            if (budget <= 0)
                break;
            char skip = 0;
            if (tgt->terrain_04 >= 0)
            {
                if (tiles[b][a].terrain != tgt->terrain_04)
                    skip = 1;
            }
            if (!skip)
            {
                float fa = (float)a;
                float fb = (float)b;
                S4C4C00Tile* tile = obj->tiles_74[tgt->index_00];
                if (tile->f34 - (short)tile->f34 > g_61c584)
                {
                    float t = fa;
                    t += g_61c588;
                    fa = t;
                }
                if (tile->f38 - (short)tile->f38 > g_61c584)
                {
                    float t = fb;
                    t += g_61c588;
                    fb = t;
                }
                char ok = tile->V24(obj, fa, fb, 0, 0, 1, 1, 1, 0, 1, 0, 1);
                if (!ok)
                {
                    obj->VA4(tgt->index_00, fa, fb, 0, 1);
                    budget--;
                }
            }
        }
    }
    M_4BF6E0(&node);
}


// 0x4C4DD0 — clump placement (mode 2): flood outward from (x,y) through the
// node list. Each popped cell places one a1->index_00 object (the tile's
// slot 0x28 snaps the position, a4's slot 0xA4 creates it), clears the
// +0x2C cell, then pushes each of the four neighbours inside the radius-
// a1->size_18 box that the tile's slot 0x24 accepts, keyed by rand().
MATCH_FUNC(0x4C4DD0)
void C_cluster_4BF6B0::M_4C4DD0(int a1, int a2, int a3, int a4)
{
    S4C4C00Target* tgt = (S4C4C00Target*)a1;
    S4C4C00Obj* obj = (S4C4C00Obj*)a4;
    float fx, fy;
    GridNode4BF6B0 node;
    node.next = 0;
    node.prev = 0;
    Set_4BF6B0((int*)&node);
    Insert_4BF7D0(&node, &rows[a3][a2]);
    int r = tgt->size_18;
    int x0 = a2 - r;
    int y0 = a3 - r;
    int x1 = a2 + r;
    int y1 = a3 + r;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    int budget = tgt->count_0c;
    int scale = tgt->scale_10;
    budget += rand_5FCA45() * (scale << 1) / 32767 - scale;
    if (budget < 1)
        budget = 1;
    int x, y, c;
    while (Pop_4BF790(&node, &x, &y, &c))
    {
        if (budget <= 0)
            break;
        S4C4C00Tile* tile = obj->tiles_74[tgt->index_00];
        fx = (float)x;
        fy = (float)y;
        if (tile->f34 - (short)tile->f34 > g_61c584)
        {
            float t = fx;
            t += g_61c588;
            fx = t;
        }
        if (tile->f38 - (short)tile->f38 > g_61c584)
        {
            float t = fy;
            t += g_61c588;
            fy = t;
        }
        tile->V28(&fx, &fy, *(void**)((char*)this + 0x38), 1);
        obj->VA4(tgt->index_00, fx, fy, 0, 1);
        budget--;
        ((unsigned char**)pool_2c)[y][x] = 0;
        if (x > x0 && !tile->V24(obj, fx - 1.0f, fy, 0, 0, 1, 1, 1, 0, 1, 0, 1))
            Push_4BF700_alias(&node, x - 1, y, 0, (float)rand_5FCA45());
        if (x < x1 && !tile->V24(obj, fx + 1.0f, fy, 0, 0, 1, 1, 1, 0, 1, 0, 1))
            Push_4BF700_alias(&node, x + 1, y, 0, (float)rand_5FCA45());
        if (y > y0 && !tile->V24(obj, fx, fy - 1.0f, 0, 0, 1, 1, 1, 0, 1, 0, 1))
            Push_4BF700_alias(&node, x, y - 1, 0, (float)rand_5FCA45());
        if (y < y1 && !tile->V24(obj, fx, fy + 1.0f, 0, 0, 1, 1, 1, 0, 1, 0, 1))
            Push_4BF700_alias(&node, x, y + 1, 0, (float)rand_5FCA45());
    }
    M_4BF6E0(&node);
}

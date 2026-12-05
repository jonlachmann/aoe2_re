#include "C_cluster_4BF6B0.hpp"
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
// WIP (57 bytes exact): only the pointer-walk register assignment is rotated —
// original keeps cur in ecx and the link pointer in eax, ours the reverse.
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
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
            n = gone->next;
            children = n;
        }
        else
        {
            GridLink4BF6B0** pp = &n->next;
            GridLink4BF6B0* cur = n->next;
            if (!cur)
                return 0;
            while (cur)
            {
                if (cur->obj == (C_cluster_4BF6B0*)obj)
                {
                    gone = cur;
                    cur = gone->next;
                    *pp = cur;
                }
                pp = &(*pp)->next;
                cur = *pp;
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


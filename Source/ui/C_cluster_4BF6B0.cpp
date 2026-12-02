#include "C_cluster_4BF6B0.hpp"
#include "ui/S47GetBulk.hpp"

class S47D9F0 { public: int Get_47D9F0(); };
class C_cluster_47DA00 { public: int Get_47DA00(); };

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

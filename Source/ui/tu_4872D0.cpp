// C_cluster_4872D0 — a growable array of C_cluster_483790 quadtrees, one per
// (a, b) key; 0x4872D0 (ctor) is on the C_cluster_4872D0 view, 0x4872F0 forwards to
// the 0x487300 clear.
// 0x487420 registers 0x487550 as a callback on g_object_manager_66db74 so map updates reach
// every quadtree through 0x487510.
#include "C_cluster_4872D0.hpp"
#include "C_cluster_483790.hpp"

struct S4873F0Unit { char pad[0x6e]; short kind_6e; };
#include "engine-late/C_vt62D238.hpp"   // folded: S4873F0World
class S4873F0Sink { public: void Set_49C1B0(void* cb, void* ctx); };
extern S4873F0Sink* g_object_manager_66db74;


// 0x4872D0 — ctor: empty array for the given world (+0x08).

MATCH_FUNC(0x4872D0)
C_cluster_4872D0* C_cluster_4872D0::Init_4872D0(int v)
{
    (*(int*)&items) = 0;
    count = 0;
    (*(int*)&world) = v;
    return this;
}

void sub_487300();

MATCH_FUNC(0x4872F0)
void sub_4872F0()
{
    sub_487300();
}

// 0x487300 — destroy every quadtree, free the array and unhook the map
// update callback.
MATCH_FUNC(0x487300)
void C_cluster_4872D0::Clear_487300()
{
    if (count > 0) {
        for (int i = 0; i < count; i++) {
            C_cluster_483790* q = items[i];
            if (q) {
                q->Dtor_4836A0();
                operator delete(q);
            }
        }
        operator delete(items);
        items = 0;
    }
    if (g_object_manager_66db74)
        g_object_manager_66db74->Set_49C1B0((void*)Notify_487550, 0);
    count = 0;
}

// 0x487370 — the quadtree for a unit's terrain-cost table (0 if none).
MATCH_FUNC(0x487370)
C_cluster_483790* C_cluster_4872D0::GetQuadtree_487370(S4873F0Unit* u)
{
    if (!u)
        return 0;
    return Find_4873A0(((int*)world->tbl_60)[u->kind_6e], world->tbl_cols_5e);
}

// 0x4873A0 — the quadtree built for cost table a (b entries), or 0.
MATCH_FUNC(0x4873A0)
C_cluster_483790* C_cluster_4872D0::Find_4873A0(int a, int b)
{
    if (a && b > 0) {
        for (int i = 0; i < count; i++)
            if (items[i]->Same_483740((float*)a, b) == 1)
                return items[i];
    }
    return 0;
}

MATCH_FUNC(0x4873F0)
void C_cluster_4872D0::Add_4873F0(S4873F0Unit* u)
{
    if (u)
        Add_487420(((int*)world->tbl_60)[u->kind_6e], world->tbl_cols_5e);
}

MATCH_FUNC(0x487420)
void C_cluster_4872D0::Add_487420(int a, int b)
{
    if (Find_4873A0(a, b))
        return;
    count++;
    C_cluster_483790** n = (C_cluster_483790**)operator new(count * 4);
    if ((unsigned int)items > 0) {   // unsigned test: the original branches with jbe
        memcpy(n, items, count * 4);
        delete items;
    }
    n[count - 1] = new C_cluster_483790(world, a, b);
    items = n;
    g_object_manager_66db74->Set_49C1B0((void*)Notify_487550, this);
}

MATCH_FUNC(0x487510)
void C_cluster_4872D0::Update_487510(int a, int b, int c, int d)
{
    for (int i = 0; i < count; i++)
        items[i]->Update_4838A0(a, b, c, d);
}

MATCH_FUNC(0x487550)
void C_cluster_4872D0::Notify_487550(C_cluster_4872D0* self, int a, int b, int c, int d)
{
    if (self)
        self->Update_487510(a, b, c, d);
}

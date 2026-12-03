// C_cluster_4872D0 — a growable array of C_cluster_483790 quadtrees, one per
// (a, b) key; 0x4872D0 (ctor) still lives in free_ui.cpp as S4872D0.
// 0x487420 registers 0x487550 as a callback on g_66db74 so map updates reach
// every quadtree through 0x487510.
#include "C_cluster_483790.hpp"

struct S4873F0Unit { char pad[0x6e]; short kind_6e; };
struct S4873F0World { char pad[0x5e]; short n_5e; int* tbl_60; };
class S4873F0Sink { public: void Set_49C1B0(void* cb, void* ctx); };
extern S4873F0Sink* g_66db74;

class C_cluster_4872D0 {
public:
    C_cluster_483790** items;   // +0x00
    int count;                  // +0x04
    S4873F0World* world;        // +0x08

    C_cluster_483790* Find_4873A0(int a, int b);
    void Add_4873F0(S4873F0Unit* u);
    void Add_487420(int a, int b);
    void Update_487510(int a, int b, int c, int d);
    static void Notify_487550(C_cluster_4872D0* self, int a, int b, int c, int d);
};

MATCH_FUNC(0x4873F0)
void C_cluster_4872D0::Add_4873F0(S4873F0Unit* u)
{
    if (u)
        Add_487420(world->tbl_60[u->kind_6e], world->n_5e);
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
    g_66db74->Set_49C1B0((void*)Notify_487550, this);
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

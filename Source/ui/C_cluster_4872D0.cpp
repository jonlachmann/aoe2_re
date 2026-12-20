// C_cluster_4872D0 — a growable array of C_cluster_483790 quadtrees, one per
// (a, b) key; 0x4872D0 (ctor) is on the C_cluster_4872D0 view, 0x4872F0 forwards to
// the 0x487300 clear.
// 0x487420 registers 0x487550 as a callback on g_66db74 so map updates reach
// every quadtree through 0x487510.
#include "C_cluster_4872D0.hpp"
#include "C_cluster_483790.hpp"

struct S4873F0Unit { char pad[0x6e]; short kind_6e; };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class S4873F0Sink { public: void Set_49C1B0(void* cb, void* ctx); };
extern S4873F0Sink* g_66db74;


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
    if (g_66db74)
        g_66db74->Set_49C1B0((void*)Notify_487550, 0);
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

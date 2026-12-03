#include "C_cluster_55FA40.hpp"

// This object is the AI player's +0x1658 sub-object (vtable 0x62983C, ctor
// 0x55B520); 0x55A087 stores its address in the global 0x741F60.

MATCH_FUNC(0x55EAD0)
int C_cluster_55FA40::IsSet_55EAD0(int x, int y)
{
    if (x >= 0 && y >= 0 && x < width_2ac && y < height_2b0
        && grid_300.Get_473690(x, y) != 0xff)
        return 1;
    return 0;
}

MATCH_FUNC(0x55EB20)
void C_cluster_55FA40::Clear_55EB20(int x, int y)
{
    if (x < 0 || y < 0 || x >= width_2ac || y >= height_2b0)
        return;
    grid_300.Set_4736C0(x, y, 0);
}

MATCH_FUNC(0x55F0E0)
int C_cluster_55FA40::Count_55F0E0(int b, int type)
{
    int n = 0;
    for (int i = 0; i < count_2b8; i++) {
        int id = recs_2bc[i].id_0;
        if (id != -1) {
            Obj55FA40* o = player_100->ctx_5278->world_8c->Find_5EA420(id);
            if (o && o->info_c->f9c == type && (b == -1 || b == recs_2bc[i].b_b))
                n++;
        }
    }
    return n;
}

// Unit-id upgrade map (id -> successor id, -1 if none). Called on the global
// instance at 0x741F60.
// WIP: same cases/bodies/tables, but VC6 builds a different compare tree: the
// original roots at 0x15 (left = [4..0xB] table, right = 0x1BA then 0xE8 over
// tables [0x18..0x9B]/[0xEA..0x1A6]/[0x1C0..0x2B6]); ours roots at 0xE8 and
// merges [4..0x9B] into one table. Source case order doesn't move it; filling
// table gaps with explicit -1 cases (all 16 per-table combos) didn't either.
WIP_FUNC(0x560E10)
int C_cluster_55FA40::Map_560E10(int id)
{
    switch (id) {
    case 0x4:
        return 0x18;
    case 0x7:
        return 0x6;
    case 0x8:
        return 0x212;
    case 0xb:
        return 0x231;
    case 0x15:
        return 0x1ba;
    case 0x75:
        return 0x9b;
    case 0x4f:
        return 0xea;
    case 0x18:
        return 0x1ec;
    case 0x27:
        return 0x1da;
    case 0x4a:
        return 0x4b;
    case 0x4b:
        return 0x4d;
    case 0x4d:
        return 0x1d9;
    case 0x5d:
        return 0x166;
    case 0x23:
        return 0x1a6;
    case 0x26:
        return 0x11b;
    case 0x28:
        return 0x229;
    case 0x49:
        return 0x22f;
    case 0x29:
        return 0x22b;
    case 0x2e:
        return 0x22d;
    case 0x19:
        return 0x22a;
    case 0xe8:
        return 0x216;
    case 0xea:
        return 0xeb;
    case 0x1a6:
        return 0x224;
    case 0x118:
        return 0x226;
    case 0x117:
        return 0x21e;
    case 0x149:
        return 0x14a;
    case 0x11b:
        return 0x239;
    case 0x1a4:
        return 0x2b3;
    case 0xfa:
        return 0x215;
    case 0x11a:
        return 0x22c;
    case 0x123:
        return 0x230;
    case 0x119:
        return 0x213;
    case 0xef:
        return 0x22e;
    case 0x1d9:
        return 0x237;
    case 0x20f:
        return 0x210;
    case 0x211:
        return 0x214;
    case 0x21b:
        return 0x15;
    case 0x226:
        return 0x24c;
    case 0x1c0:
        return 0x222;
    case 0x2b4:
        return 0x2b6;
    case 0x9b:
    case 0x1ba:
    case 0x2b6:
        return -1;
    }
    return -1;
}

// Filter a candidate object (within attr 0x4a range of the 0x6d unit) into one
// of the three id lists.
MATCH_FUNC(0x56A470)
void C_cluster_55FA40::M_56A470(Obj55FA40* o)
{
    if (!o)
        return;
    int t = o->info_c->f9c;
    if (t == 0 && o->type_8->f10 != 0x7e)
        return;
    if (player_100->f0f0->Check_1c(t))
        return;
    Unit55FA40* u = player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    if (!u)
        return;
    float d = u->Dist_52B460(o);
    if (player_100->attrs.Get_579640(0x4a) < d)
        return;
    if (M_5605B0(o)) {
        list_2060.AddInline(o->id_4);
        return;
    }
    if (M_5606A0(o))
        list_2070.Add(o->id_4);
    else
        list_2080.AddInline(o->id_4);
}

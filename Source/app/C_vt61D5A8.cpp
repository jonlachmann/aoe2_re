#include "C_vt61D5A8.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td410b20 {
public:
    void Other_410b20();
};
class Sd410950 {
public:
    Sd410950* D_410950(int flags);
};
MATCH_FUNC(0x410950)
Sd410950* Sd410950::D_410950(int flags)
{
    ((Td410b20*)this)->Other_410b20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// Counts the listed objects owned by `player`.
MATCH_FUNC(0x410E10)
int C_vt61D5A8::Count_410E10(int player)
{
    int n = 0;
    for (int i = 0; i < ids.count; i++) {
        C_vt61D5A8_Obj* o = world_f0->objects_8c->Get_5EA420(ids.At(i));
        if (o && o->Owner_52BDA0() && o->Owner_52BDA0()->Id_5BF820() == player)
            n++;
    }
    return n;
}

// 0x410F20 — resolve an object id through the world at +0xF0.
MATCH_FUNC(0x410F20)
C_vt61D5A8_Obj* C_vt61D5A8::Get_410F20(int id)
{
    return world_f0->objects_8c->Get_5EA420(id);
}

// First listed object matching every filter that isn't -1 (arg 8 unused).
MATCH_FUNC(0x410F40)
C_vt61D5A8_Obj* C_vt61D5A8::Find_410F40(int id, int t10, int t16, int player, int v, int g1,
                                        int g2, int unused, int b48, int f44)
{
    for (int i = 0; i < ids.count; i++) {
        C_vt61D5A8_Obj* o = world_f0->objects_8c->Get_5EA420(ids.At(i));
        if (!o || !o->Owner_52BDA0()) continue;
        if (id != -1 && o->id_4 != id) continue;
        if (t10 != -1 && o->type_8->f10 != t10) continue;
        if (t16 != -1 && o->type_8->f16 != t16) continue;
        if (player != -1 && o->Owner_52BDA0()->Id_5BF820() != player) continue;
        // The block-scoped copy of v loads it before the inlined At(); a
        // direct `V50(ids.At(i), v)` swaps the SIB base/index of the load.
        if (v != -1) { int vv = v; if (!V50(ids.At(i), vv)) continue; }
        if (g1 != -1 && o->Owner_52BDA0()->Get_412C00() != g1) continue;
        if (g2 != -1 && o->Owner_52BDA0()->Get_412C10() != g2) continue;
        if (b48 != -1 && o->f48 != b48) continue;
        if (f44 != -1 && (float)f44 < o->f44) continue;
        return o;
    }
    return 0;
}

// Most damaged (percent of max hp lost) listed object of type `t16`.
MATCH_FUNC(0x4111E0)
C_vt61D5A8_Obj* C_vt61D5A8::Best_4111E0(int t16, int t10, int all)
{
    C_vt61D5A8_Obj* best = 0;
    int bestScore = 0;
    for (int i = 0; i < ids.count; i++) {
        C_vt61D5A8_Obj* o = world_f0->objects_8c->Get_5EA420(ids.At(i));
        if (!o || !o->Owner_52BDA0() || !o->f48) continue;
        if (o->kind_4e == 0x50 && o->f1c4) o = o->f1c4;
        if (!all && o->V104()) continue;
        if (o->type_8->f16 != t16) continue;
        if (!((float)o->type_8->hp_2a > o->hp_30)) continue;
        if (o->V98() != 1) continue;
        if (t10 != -1 && t10 != o->type_8->f10) continue;
        if (o->f68) continue;
        int hp = o->type_8->hp_2a;
        int score = (int)(hp - o->hp_30) * 100 / hp;
        if (score > bestScore) { best = o; bestScore = score; }
    }
    return best;
}

#include "C_cluster_49A240.hpp"

#ifndef MATCHED_NATIVE

extern void __cdecl sub_5F90B0(void* p);

class S49A240Obj {
public:
    virtual void Delete_00(int flags);   // +0x00
};

// 0x49AC40 — mark clearing, delete every non-null owned object through its
// slot-0 deleting destructor with flag 1, then drop the flag and the count.
MATCH_FUNC(0x49AC40)
void C_cluster_49A240::Clear_49AC40()
{
    flag_14 = 1;
    for (int i = 0; i < count_08; i++) {
        S49A240Obj* o = (S49A240Obj*)items_04[i];
        if (o != 0)
            o->Delete_00(1);
    }
    flag_14 = 0;
    count_08 = 0;
}
// 0x49AC80 — collect the owned units matching master id (+0x10) or type
// (+0x16) / class (+0x94), owner state +0x48 and the tile rect (all -1 =
// any) into out (may be null); returns the count.
MATCH_FUNC(0x49AC80)
int C_cluster_49A240::Collect_49AC80(int id, int type, int player, int x0, int y0, int x1, int y1, int cls, C_vt61CE24** out)
{
    int n = 0;
    for (int i = 0; i < count_08; i++) {
        C_vt61CE24* u = (C_vt61CE24*)items_04[i];
        if (player >= 0 && u->state_48 != player)
            continue;
        if (id >= 0 && ((TCollectMaster*)u->master_08)->id_10 != id)
            continue;
        if (id < 0 && type >= 0 && ((TCollectMaster*)u->master_08)->type_16 != type)
            continue;
        if (id < 0 && type < 0 && cls >= 0 && ((TCollectMaster*)u->master_08)->cls_94 != cls)
            continue;
        if (x0 >= 0) {
            int x = (int)u->world_x_38;
            if (x < x0)
                continue;
            int y = (int)u->world_y_alias_3c;
            if (y < y0 || x > x1 || y > y1)
                continue;
        }
        if (out)
            out[n] = u;
        n++;
    }
    return n;
}

// 0x49A240 — destructor shape: write the literal 0x621ECC vtable, clear the
// owned objects, then free the array itself.
MATCH_FUNC(0x49A240)
void C_cluster_49A240::D_49A240()
{
    *(int*)this = 0x621ECC;
    Clear_49AC40();
    sub_5F90B0(items_04);
}

#endif

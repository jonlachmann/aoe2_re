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

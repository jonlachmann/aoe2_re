#include "C_cluster_4BD5A0.hpp"


// 0x4BD5A0 — sign-extend the word at +0x104 and pass it to 0x4BD5B0.
extern int __stdcall sub_4BD5B0(int a1);
#include "ui/S4BD5A0.hpp"
MATCH_FUNC(0x4BD5A0)
int S4BD5A0::M_4BD5A0()
{
    return sub_4BD5B0(*(__int16*)((char*)this + 0x104));
}

MATCH_FUNC(0x4BD5B0)
int C_cluster_4BD5A0::M_4BD5B0(int idx)
{
    int i = 0;
    for (N4BD5B0* n = list_F8; n; n = n->next_24) {
        if (i == idx)
            return n->value_8;
        i++;
    }
    return -1;
}

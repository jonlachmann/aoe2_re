#include "C_cluster_4B7720.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

class T4B7650Obj {
public:
    int M_521470(int v);
    int M_5217F0(int v);
};
struct T4B7650App {
    char pad_00[0x90];
    T4B7650Obj* field_90;
};
extern T4B7650App* g_6645c4;

// 0x4B7650 — pnl_msg vtable slot +0x4C (idle tick). While the panel is
// active (+0x6C, +0x2FC) with no pending id and in state 1/3/4, fire 0x4B70F0
// once the +0x300/+0x304 timer expires. With a pending id at +0x384, poll the
// g_6645C4+0x90 object once per second: if 0x5217F0 rejects the id, release
// it through 0x521470 and clear it; a cleared id runs 0x4B7730.
MATCH_FUNC(0x4B7650)
int C_cluster_4B7720::M_4B7650()
{
    if (field_6c != 0 && field_2fc != 0 && field_384 == -1)
    {
        int s = field_f8;
        if (s == 1 || s == 3 || s == 4)
        {
            if ((int)(timeGetTime() - field_300) >= field_304)
                M_4B70F0();
        }
    }
    if (field_384 != -1)
    {
        unsigned long t = timeGetTime();
        if (t - field_388 >= 1000)
        {
            field_388 = t;
            T4B7650Obj* o = g_6645c4->field_90;
            if (o != 0)
            {
                if (o->M_5217F0(field_384) != 0)
                    goto check;
                o->M_521470(field_384);
            }
            field_384 = -1;
        check:
            if (field_384 == -1)
                M_4B7730();
        }
    }
    return 0;
}

MATCH_FUNC(0x4B7720)
int C_cluster_4B7720::M_4B7720()
{
    char* p = *(char**)((char*)this + 0x38c);
    if (p != 0)
        return *(int*)p;
    return 0;
}

#include "C_vt62A460.hpp"
#include "C_cluster_411D20.hpp"

#ifndef MATCHED_NATIVE
class C_vt62A460_587300 : public C_cluster_411D20 {
public:
    C_vt62A460_587300(int a, int b);
    virtual void vslot_00();
};

// 0x587300 — C_vt62A460 constructor: 13-entry type table.
MATCH_FUNC(0x587300)
C_vt62A460_587300::C_vt62A460_587300(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0xd;
    types_160 = new int[0xd];
    if (types_160) {
        types_160[0] = 3;
        types_160[1] = 0x16;
        types_160[2] = 0x14;
        types_160[3] = 2;
        types_160[4] = 0x15;
        types_160[5] = 5;
        types_160[6] = 0x1f;
        types_160[7] = 0x21;
        types_160[8] = 0x35;
        types_160[9] = 0x34;
        types_160[10] = 0x1b;
        types_160[11] = 0x27;
        types_160[12] = 0x31;
    }
    f169 = 0;
}
#endif

// 0x587440 — map a small set of tags to slot 2; -1 when unknown.
MATCH_FUNC(0x587440)
int C_vt62A460::MapTag_587440(int a1)
{
    if (a1 == 31 || a1 == 5 || a1 == 33)
        return 2;
    else
        return -1;
}

MATCH_FUNC(0x587420)
int C_vt62A460::M_587420(int v)
{
    return v == 0x1f || v == 5;
}

#include "C_vt62A1AC.hpp"
#include "C_cluster_411D20.hpp"

#ifndef MATCHED_NATIVE
class C_vt62A1AC_585DE0 : public C_cluster_411D20 {
public:
    C_vt62A1AC_585DE0(int a, int b);
    virtual void vslot_00();
};

// 0x585DE0 — C_vt62A1AC constructor: 30-entry type table.
MATCH_FUNC(0x585DE0)
C_vt62A1AC_585DE0::C_vt62A1AC_585DE0(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x1e;
    types_160 = new int[0x1e];
    if (types_160) {
        types_160[0] = 3;
        types_160[1] = 0;
        types_160[2] = 4;
        types_160[3] = 0x1a;
        types_160[4] = 0x18;
        types_160[5] = 6;
        types_160[6] = 0x19;
        types_160[7] = 0x11;
        types_160[8] = 0xa;
        types_160[9] = 0xc;
        types_160[10] = 0x23;
        types_160[11] = 0x17;
        types_160[12] = 0x24;
        types_160[13] = 0x1c;
        types_160[14] = 0x12;
        types_160[15] = 0xd;
        types_160[16] = 0x2c;
        types_160[17] = 0x2e;
        types_160[18] = 0x2b;
        types_160[19] = 0x2d;
        types_160[20] = 0x2f;
        types_160[21] = 0x32;
        types_160[22] = 0x33;
        types_160[23] = 0x36;
        types_160[24] = 0x37;
        types_160[25] = 0x38;
        types_160[26] = 0x39;
        types_160[27] = 0x13;
        types_160[28] = 0x34;
        types_160[29] = 0x2a;
    }
    f169 = 1;
    period_13c = 0x1f4;
}
#endif

MATCH_FUNC(0x586070)
int C_vt62A1AC::M_586070(int v)
{
    return v == 0x2c0 || v == 0x2bf;
}

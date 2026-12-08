// C_vt62A70C — AI expert-family class (vtable 0x62A70C, base C_cluster_411D20).
#include "C_cluster_411D20.hpp"

#ifndef MATCHED_NATIVE
class C_vt62A70C_5888D0 : public C_cluster_411D20 {
public:
    C_vt62A70C_5888D0(int a, int b);
    virtual void vslot_00();
};

// 0x5888D0 — C_vt62A70C constructor: 39-entry type table.
MATCH_FUNC(0x5888D0)
C_vt62A70C_5888D0::C_vt62A70C_5888D0(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x27;
    types_160 = new int[0x27];
    if (types_160) {
        types_160[0] = 0;
        types_160[1] = 3;
        types_160[2] = 4;
        types_160[3] = 0x1a;
        types_160[4] = 0x18;
        types_160[5] = 6;
        types_160[6] = 0x23;
        types_160[7] = 0x19;
        types_160[8] = 0x11;
        types_160[9] = 0xc;
        types_160[10] = 0x17;
        types_160[11] = 0x24;
        types_160[12] = 0x1c;
        types_160[13] = 0x12;
        types_160[14] = 0xd;
        types_160[15] = 0x1b;
        types_160[16] = 0x16;
        types_160[17] = 0x14;
        types_160[18] = 2;
        types_160[19] = 0x15;
        types_160[20] = 0x2c;
        types_160[21] = 0x2e;
        types_160[22] = 0x2b;
        types_160[23] = 0x2d;
        types_160[24] = 0x2f;
        types_160[25] = 0x32;
        types_160[26] = 0x33;
        types_160[27] = 0x34;
        types_160[28] = 0x35;
        types_160[29] = 0x36;
        types_160[30] = 0x37;
        types_160[31] = 0x27;
        types_160[32] = 0x38;
        types_160[33] = 0x39;
        types_160[34] = 0x13;
        types_160[35] = 0x3b;
        types_160[36] = 0x31;
        types_160[37] = 0xa;
        types_160[38] = 0x2a;
    }
    f169 = 0;
    period_13c = 0x3e8;
    ResetTimer_416E60();
}
#endif

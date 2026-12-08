// C_vt62A37C — AI expert-family class (vtable 0x62A37C, base C_cluster_411D20).
#include "C_cluster_411D20.hpp"

#ifndef MATCHED_NATIVE
class C_vt62A37C_586FC0 : public C_cluster_411D20 {
public:
    C_vt62A37C_586FC0(int a, int b);
    virtual void vslot_00();
};

// 0x586FC0 — C_vt62A37C constructor: 10-entry type table.
MATCH_FUNC(0x586FC0)
C_vt62A37C_586FC0::C_vt62A37C_586FC0(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0xa;
    types_160 = new int[0xa];
    if (types_160) {
        types_160[0] = 3;
        types_160[1] = 0x16;
        types_160[2] = 0x14;
        types_160[3] = 2;
        types_160[4] = 0x15;
        types_160[5] = 0x35;
        types_160[6] = 0x34;
        types_160[7] = 0x1b;
        types_160[8] = 0x27;
        types_160[9] = 0x31;
    }
    f169 = 0;
}
#endif

// 0x5872E0 — nested pointer call returning constant five.
class T48F970 {
public:
    void Other_48F970();
};
class A5872E0 {
public:
    char pad_00[0xc];
    T48F970* field_0c;            // +0xc
};
class S5872E0 {
public:
    char pad_00[4];
    A5872E0* field_04;            // +4
    int M_5872E0(int a1);
};
MATCH_FUNC(0x5872E0)
int S5872E0::M_5872E0(int a1)
{
    this->field_04->field_0c->Other_48F970();
    return 5;
}

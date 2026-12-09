// C_vt62A7F0 — AI expert-family class (vtable 0x62A7F0, base C_cluster_411D20).
#include "C_cluster_411D20.hpp"

#ifndef MATCHED_NATIVE
struct T62A7F0Type { char pad_00[0x16]; short class_16; };   // +0x16 unit class
class T62A7F0Unit {               // the +0x04 unit
public:
#define V62A7F0(n) virtual void V_##n();
    V62A7F0(00) V62A7F0(01) V62A7F0(02) V62A7F0(03) V62A7F0(04) V62A7F0(05) V62A7F0(06) V62A7F0(07)
    V62A7F0(08) V62A7F0(09) V62A7F0(0a) V62A7F0(0b) V62A7F0(0c) V62A7F0(0d) V62A7F0(0e) V62A7F0(0f)
    V62A7F0(10) V62A7F0(11) V62A7F0(12) V62A7F0(13) V62A7F0(14) V62A7F0(15) V62A7F0(16) V62A7F0(17)
    V62A7F0(18) V62A7F0(19) V62A7F0(1a) V62A7F0(1b) V62A7F0(1c) V62A7F0(1d) V62A7F0(1e) V62A7F0(1f)
    V62A7F0(20) V62A7F0(21) V62A7F0(22) V62A7F0(23) V62A7F0(24) V62A7F0(25) V62A7F0(26) V62A7F0(27)
    V62A7F0(28) V62A7F0(29) V62A7F0(2a) V62A7F0(2b) V62A7F0(2c) V62A7F0(2d) V62A7F0(2e) V62A7F0(2f)
    V62A7F0(30) V62A7F0(31) V62A7F0(32) V62A7F0(33) V62A7F0(34) V62A7F0(35)
#undef V62A7F0
    virtual int Busy_D8();        // +0xD8
    int f04;                      // +0x04
    T62A7F0Type* type_08;         // +0x08
};

class C_vt62A7F0 : public C_cluster_411D20 {
public:
    C_vt62A7F0(int a, int b);
    virtual void vslot_00();
    int Accepts_589290(int a);
    int Act_5892D0(int a);
    int Base_416610(int a, int b);  // 0x416610
};

// 0x589290 — 0 for kinds 3, 0x1B, 0x27, 0x31, 4, 0x15, 2 and 0x14, else 1.
MATCH_FUNC(0x589290)
int C_vt62A7F0::Accepts_589290(int a)
{
    if (a == 3 || a == 0x1b || a == 0x27 || a == 0x31 || a == 4 || a == 0x15 || a == 2 || a == 0x14)
        return 0;
    return 1;
}

// 0x5892D0 — base 0x416610(a, -1) unless the unit is busy (slot +0xD8) or of
// class 0x36.
MATCH_FUNC(0x5892D0)
int C_vt62A7F0::Act_5892D0(int a)
{
    if (!((T62A7F0Unit*)field_04)->Busy_D8() && ((T62A7F0Unit*)field_04)->type_08->class_16 != 0x36)
        return Base_416610(a, -1);
    return 0;
}
#endif

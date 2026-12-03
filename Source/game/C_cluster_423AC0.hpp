// C_cluster_423AC0 — game cluster anchored at 0x423AC0. This TU carries the
// byte-verified reset pair 0x4241B0/0x4242F0 and their shared caller 0x423AC0.
// Fields +0x00/+0x04/+0x08/+0x14/+0x524/+0x544 are proven across those bodies.
#pragma once

#include "Function.hpp"

class C_cluster_423AC0 {
public:
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    char pad_c[0x14 - 0xc];
    unsigned char field_14;       // +0x14
    char pad_15[0x420 - 0x15];
    char text_420[0x104];         // +0x420 (copied by 0x426420)
    int field_524;                // +0x524
    int field_528;                // +0x528 (0x4F0A50 game screen, via g_664520+0x1610)
    int field_52c;                // +0x52C
    int field_530;                // +0x530
    int field_534;                // +0x534
    int field_538;                // +0x538
    int field_53c;                // +0x53C
    int field_540;                // +0x540 0..3 mode
    int field_544;                // +0x544

    void M_4241B0();
    int M_424430(int* a1, int* a2, int* a3); // 0x424430
    int M_4243A0(int a1, int a2, unsigned int a3); // 0x4243A0
    void M_4242F0();
    void M_423AC0();
};

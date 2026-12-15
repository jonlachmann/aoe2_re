// S4116E0_4116E0 - 0x1C8-byte record the unit AI loads on the stack (50
// 8-byte slots, two ids, a point, five ids, flags). Ctor 0x4116E0 and load
// 0x411760 are matched in app/free_app.cpp; app/C_vt61D890.cpp uses it.
#pragma once

struct P4116E0 {
    int x, y, z;
    P4116E0(int a, int b, int c);   // 0x4BD7C0
};
struct R4116E0 {
    int id_0;                     // +0
    unsigned char b_4;            // +4
    unsigned char b_5;            // +5
    char pad_6[2];
};
class S4116E0_4116E0 {
public:
    R4116E0 recs_0[0x32];         // +0x000
    int field_190;                // +0x190
    int field_194;                // +0x194
    P4116E0 pt_198;               // +0x198
    int field_1a4[5];             // +0x1A4
    unsigned char field_1b8;      // +0x1B8
    char pad_1b9[3];
    int field_1bc;                // +0x1BC
    int field_1c0;                // +0x1C0
    unsigned char field_1c4;      // +0x1C4

    S4116E0_4116E0();             // 0x4116E0
    void Load_411760(int fd);     // 0x411760
};

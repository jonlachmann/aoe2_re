// C_vt622368 — vtable class 0x622368 (skeleton: Source/skeleton/ui/
// C_vt622368_622368.h holds all slots and lifted methods).
// This TU carries the 5 byte-verified methods. The 0x4ADF90 entry point is an
// original __stdcall out-parameter helper, so it stays a static member.
#pragma once

#include "Function.hpp"

class S4AC9Sub {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3(int v);
};

// Master-object (unit type) record reached through the +0x74 table.
struct S622368Obj {
    char pad_00[4];
    unsigned char type;           // +0x04
    char pad_05[0x12 - 0x05];
    short s12;                    // +0x12, base type id
    char pad_14[2];
    short s16;                    // +0x16, class (0..99)
    char pad_18[0x97 - 0x18];
    char b97;                     // +0x97
    char pad_98[0x180 - 0x98];
    short s180;                   // +0x180
    char pad_182[0x1c6 - 0x182];
    short s1c6;                   // +0x1C6
    char pad_1c8[0x1d0 - 0x1c8];
    short s1d0;                   // +0x1D0
    char pad_1d2[0x1f8 - 0x1d2];
    short s1f8;                   // +0x1F8
};

class C_vt622368 {
public:
    char pad_00[0x74];
    S622368Obj** objs;            // +0x74, 750 type records
    char pad_78[0x84 - 0x78];
    void* field_84;               // +0x84, subobject pointer
    char pad_88[0x194 - 0x88];
    short field_194[7];           // +0x194, seven -1 sentinels
    int field_1a4;                // +0x1A4
    int field_1a8[40];            // +0x1A8
    int field_248;                // +0x248
    int field_24c;                // +0x24C
    char field_250[0x7f];         // +0x250
    char pad_2cf;
    short field_2d0[750];         // +0x2D0, per-type counts (4AEA70)
    short field_8ac[100];         // +0x8AC, per-class counts (4AEA70)
    short field_974[750];         // +0x974, per-type counts (4AEB80)
    short field_f50[100];         // +0xF50, per-class counts (4AEB80)
    short field_1018;             // +0x1018
    short field_101a;             // +0x101A
    short field_101c;             // +0x101C
    short field_101e;             // +0x101E

    void M_4AA5D0(int a, int b, int c);
    void M_4AAFC0(int a, int b, int c, int d, int e);
    void Call_4AC9F0(int v);
    static int __stdcall M_4ADF90(int a1, int a2, int a3, int a4, int a5,
                                  int* p6, int* p7);
    void M_4AE900(int a, int b, int c, int d, int e, int f);
    void M_4AD530();
    void Count_4AEA70(int id, int delta);
    void Count_4AEB80(int id, int delta);
};

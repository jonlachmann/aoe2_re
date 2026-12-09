// C_vt62C064 — a TRIBE screen (vtable 0x62C064, 62 slots; slot 0x30 =
// 0x5AE710, slot 0xF4 = 0x5B0A90; entered through 0x5B0530 from the ui at
// 0x4A6730). Its own methods span 0x5AD410..0x5B0D00; the ones below
// 0x5B0000 sit in the sim 0x590000-0x5AFFFF range (still in free_sim.cpp).
// This header carries the record helpers its methods build:
//   S5B0800 — 0x1C record (byte key +0x00, ints +0x04..+0x0C = -1, floats
//             +0x10..+0x18 = -1.0f): ctor 0x5B0800 (stack copy in 0x5AF080),
//             copy ctor 0x5B0820 (new'd by 0x5B09E0 into the 0x5B0910
//             container's +0x24 list);
//   S5B0870 — 0xB0 record new'd by 0x5AF540 (ctor 0x5B0870);
//   S5B08F0 — 0x14 record new'd by the 0x5B0910 container ctor into its +0x20.
#pragma once

#include "Function.hpp"

class S5B0800 {
public:
    S5B0800* Init_5B0800();
    S5B0800* Init_5B0820(char* src);   // copy ctor
};

class S5B0870 {
public:
    S5B0870* Init_5B0870();
};

class S5B08F0 {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    S5B08F0* Fill_5B08F0();
};

class S4378C0;   // folded empty destructor view (sim/C_vt62C064.cpp)
// 0x5B0910 container: keys +0x00..+0x10, +0x20 record, +0x24/+0x28/+0x2C list.
class S5B0910 {
public:
    int key_00;                    // +0x00 = -1
    int key_04;                    // +0x04 = -1
    int field_08;                  // +0x08
    int key_0c;                    // +0x0C = -1
    int key_10;                    // +0x10 = -1
    int field_14;                  // +0x14
    int field_18;                  // +0x18
    int field_1c;                  // +0x1C
    S5B08F0* rec_20;               // +0x20
    int cap_24;                    // +0x24
    int count_28;                  // +0x28
    S5B0800** items_2c;            // +0x2C

    S5B0910* Init_5B0910();
    void Free_5B0970();
    int Add_5B09E0(S5B0800* src);
};
// The holder slot that owns one object (0x5B08C0 frees it).
class S5B08C0 {
public:
    S4378C0* obj_00;               // +0x00 owned object
    void Free_5B08C0();
};

class C_vt62C064 {
public:
    char pad_00[0x16c];
    int field_16c;   // +0x16C
    unsigned char field_170;   // +0x170
    C_vt62C064* D_5AD410(int flags);   // 0x5AD410 scalar deleting dtor (slot 0)
    void Set_5ADE20(int a, unsigned char b, unsigned char c, unsigned char d, unsigned char e, unsigned char f, unsigned char g);
    void SetInt_5AED50(int v);
    void SetInt_5AED60(int v);
    void Set_5AE500(int a, unsigned char b);
};

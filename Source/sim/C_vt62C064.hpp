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

class C_vt62C064 {
public:
    C_vt62C064* D_5AD410(int flags);   // 0x5AD410 scalar deleting dtor (slot 0)
};

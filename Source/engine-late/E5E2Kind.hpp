// E5E2Kind.hpp: TU-local records the files engine-late/C_vt62D080.cpp, engine-late/tribe_main_view.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct E5E2Kind {
    char pad_00[PAD(4, 8)];
    unsigned char kind_4;         // +0x04
    char pad_05[PAD(0x10 - 5, 19)];
    short w10;                    // +0x10 (0x5E1470: 0x59E910 key)
    char pad_12[0x16 - 0x12];
    short id_16;                  // +0x16 (0x5E1F30: 0xF)
    char pad_18[PAD(0x30 - 0x18, 44)];
    unsigned char b30;            // +0x30 (0x5E1470)
    char pad_31[PAD(0x95 - 0x31, 116)];
    unsigned char b95;            // +0x95 (0x5DFF50)
    char pad_96[PAD(0xf8 - 0x96, 122)];
    E5E1Tasks* tasks_f8;          // +0xF8 (0x5E1F30)
    char pad_fc[0x10c - 0xfc];
    unsigned char b10c;           // +0x10C (0x5E1F30)
    char pad_10d[PAD(0x134 - 0x10d, 75)];
    float f134;                   // +0x134 (0x5E1470: max range)
    char pad_138[0x158 - 0x138];
    float f158;                   // +0x158 (0x5E1470: min range)
    char pad_15c[PAD(0x200 - 0x15c, 188)];
    unsigned char b200;           // +0x200 (0x5E1470)
    int Name_40A430();            // 0x40A430
    int Value_47ADA0();           // 0x47ADA0
};

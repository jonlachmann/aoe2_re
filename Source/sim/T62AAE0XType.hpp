// T62AAE0XType.hpp: TU-local records the files sim/tribe_command.cpp, sim/tu_58A780.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

struct T62AAE0XType {
    char pad_00[4]; unsigned char kind_4; char pad_5[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[4];
    short w16;                    // +0x16
    char pad_18[0x30 - 0x18];
    unsigned char b30;            // +0x30
    char pad_31[3];
    float f34;                    // +0x34
    float f38;                    // +0x38
    char pad_3c[0x200 - 0x3c];
    char b200;                    // +0x200
};

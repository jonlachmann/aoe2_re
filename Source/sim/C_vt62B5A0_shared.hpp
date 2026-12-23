// C_vt62B5A0_shared.hpp: TU-local records the files sim/C_vt62B5A0.cpp, sim/tribe_player.cpp, sim/tribetacticalaimodule_5795F0.cpp, sim/tu_58F260.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

class T59E910Proto {
public:
    char pad_00[PAD(4, 8)];
    unsigned char type_04;        // +0x04
    char pad_05[PAD(3, 7)];
    PTRINT name_08;                  // +0x08
    char pad_0c[PAD(0x54 - 0x0c, 108)];
    short w_54;                   // +0x54
    char pad_56[0x5a - 0x56];
    unsigned char b_5a;           // +0x5A
    unsigned char b_5b;           // +0x5B
    char pad_5c[PAD(0x180 - 0x5c, 356)];
    short w_180;                  // +0x180
    int Get_40A430();
    int Get_47ADA0();
};

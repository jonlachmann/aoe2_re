// T62AAE0XWorld.hpp: TU-local records the files sim/tribe_command.cpp, sim/tu_58A780.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

class T62AAE0XWorld {
public:
    T62AAE0XObj* Get_5EA420(PTRINT id);
    int FindGroup_5EB290(int* ids, int n);
    T62AAE0XGroup* Group_5EB0F0(int id);
    T62AAE0XGroup* NewGroup_5EB120(int a);
    int M_5EA2C0(int a, int b, int x, int y, int* p, int c);
    char pad_00[PAD(0x34, 64)];
    RGE_Map* map_34;         // +0x34
    char pad_38[PAD(0x48 - 0x38, 32)];
    short nplayers_48;            // +0x48
    char pad_4a[2];
    T62AAE0XPlayer** players_4c;  // +0x4C
    char pad_50[PAD(0x94 - 0x50, 116)];
    short player_94;              // +0x94
    char pad_96[PAD(0x198 - 0x96, 314)];
    int f198;                     // +0x198
};

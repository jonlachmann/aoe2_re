// Map531550.hpp: TU-local records the files game/rge_combat_object.cpp, sim/stat_obj.cpp, sim/tribe_building_object.cpp, sim/tribe_combat_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

class Map531550 {
public:
    char pad_00[PAD(8, 12)];
    int width_8;               // +8
    PTRINT height_c;              // +C
    int f10;                   // +0x10
    char pad_14[PAD(0x8e8c - 0x14, 36672)];
    Tile531550** rows;         // +8E8C
    void Paint_481BA0(PTRINT a, PTRINT b, int x0, PTRINT y0, int x1, PTRINT y1, char terrain, int c, int d);
    TRIBE_Building_Object* Get_5EA420(PTRINT id);
    int HasEntry_5CE6E0(int player, int type, int a3, int a4);
};

// Act531120.hpp: TU-local records the files sim/tribe_building_object.cpp, sim/tribe_combat_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

class Act531120 {
public:
    Act531120(void* unit, short id, int a, int b);
    char pad[PAD(0x50, 120)];
};

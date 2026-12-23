// T5CD1C0List.hpp: TU-local records the files engine-late/rge_game_world.cpp, engine-late/tribe_world.cpp, engine-late/tribe_world_5CE750.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

struct T5CD1C0List {
    char pad_00[4];
    TRIBE_Building_Object** items_4;        // +0x04
    int count_8;                  // +0x08
    TRIBE_Building_Object* Find_49A920(int type, float x, float y, int a4, int a5, PTRINT a6);
};

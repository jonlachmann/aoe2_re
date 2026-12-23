// T5B1EB0Sound.hpp: TU-local records the files app/basegame.cpp, engine-late/tribe_world.cpp, sim/C_vt62C1E0.cpp, sim/tribe_game.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

#include "sim/C_cluster_520720.hpp"   // C_cluster_520720
class T5B1EB0Sound {
public:
    char pad_00[sizeof(C_cluster_520720)];             // 0x20 entry, initialized by 0x520720
    T5B1EB0Sound(PTRINT a1, const char* a2, int a3);
};

// S58AObj.hpp: TU-local records the files sim/tribe_command.cpp, sim/tu_58A780.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

#include "sim/C_cluster_520720.hpp"   // C_cluster_520720
class S58AObj {
public:
    char pad_00[sizeof(C_cluster_520720)];             // same 0x20 object footprint
    S58AObj(PTRINT a1, PTRINT a2, int a3);
};

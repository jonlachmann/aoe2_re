// S5CGetBulk — shared declaration (identical copies were in sim/C_diam_map.cpp, sim/free_sim.cpp)
#pragma once
#include "ptrint.h"
#include "sim/VictoryCond5C1C30.hpp"

class S5CGetBulk {
public:
    void* vtbl_00;
#include "ui/rge_scenario_fields.inc"
#include "sim/tribe_scenario_fields.inc"
    int Get_5C1390();
    int Get_5C13C0();
    int Get_5C13E0();
    int Get_5C1400();
    int Get_5C19D0();
    int Get_5C19E0();
    int Get_5C19F0();
    int Get_5C47D0();
};

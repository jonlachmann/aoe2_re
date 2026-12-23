// S5CSetBulk — shared declaration (identical copies were in sim/C_diam_map.cpp, sim/free_sim.cpp)
#pragma once
#include "ptrint.h"
#include "sim/VictoryCond5C1C30.hpp"

class S5CSetBulk {
public:
    void* vtbl_00;
#include "ui/rge_scenario_fields.inc"
#include "sim/tribe_scenario_fields.inc"
    void SetInt_5C13D0(int v);
    void SetInt_5C13F0(int v);
    void SetInt_5C15C0(int v);
    void SetInt_5C15D0(int v);
    void SetInt_5C15E0(int v);
    void SetInt_5C15F0(int v);
    void SetInt_5C1600(int v);
    void SetInt_5C47C0(int v);
};

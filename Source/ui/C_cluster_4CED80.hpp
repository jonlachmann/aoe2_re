// C_cluster_4CED80 — cluster anchored at 0x4CED80 (ui region). Its matched
// methods also include sim-address members 0x5C1410/0x5C1A00.
#pragma once
#include "ptrint.h"
#include "sim/VictoryCond5C1C30.hpp"

#include "Function.hpp"

class C_cluster_4CED80 {
public:
    void* vtbl_00;
#include "ui/rge_scenario_fields.inc"
#include "sim/tribe_scenario_fields.inc"

    int Get_4CED80(int index);
    int Get_4CEDC0(int index);
    int Get_4CEDA0(int index);
    int AnyActive_5C21A0();               // 0x5C21A0
    int Set_5C1410(int value);
    int Get_5C1A00(int a2);
    char* Ref_4CED60(int index);
    int Get_4CED70(int index);
    void M_4CEDE0();
    int CountActive_4CF690();
    int CountType1_4CF6C0();
};

// 0x4CEDA0 indexed getter (body in ui/C_cluster_4CED80.cpp).
class S4CEDA0 {
public:
    void* vtbl_00;
#include "ui/rge_scenario_fields.inc"
    int Get_4CEDA0(int index);
};

// C_cluster_43EB70 — the unit-grouping helper at the global 0x665660 (callers
// in game/C_vt61E8A0, sim/C_vt62AAE0_exec, sim/C_vt629C5C use local views):
// a 40-entry unit list (count +0x04, ids +0x08), a group count (+0xA8) with
// per-group sizes (+0xAC) and 40-id group rows (+0x14C, 0xA0 bytes each).
// Clear 0x43EB70/0x43EB80/0x43EB90, accessors 0x43EBB0..0x43EC20.
#pragma once

#include "Function.hpp"

class T43EB70 {
public:
    int field_00;                 // +0x00
    int field_04;                 // +0x04 unit count
    int units_08[0x28];           // +0x08
    int field_A8;                 // +0xA8 group count
    int counts_AC[0x28];          // +0xAC group sizes
    int ids_14C[0x28][0x28];      // +0x14C group id rows
    int field_1A4C;               // +0x1A4C

    void Other_43EB90();
    void Other_43EB80();
    int Other_43EB70();
    int Unit_43EBB0(int i);
    int Add_43EBD0(int v);
    int Count_43EC00(int g);
    int* Ids_43EC20(int g);
};

void sub_43EB60();

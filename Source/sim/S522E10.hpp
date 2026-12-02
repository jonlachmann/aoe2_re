// S522E10 — shared declaration (identical copies were in sim/C_cluster_522E90.cpp, sim/free_sim.cpp)
#pragma once
#include "sim/S522E10Node.hpp"

class S522E10 {
public:
    char pad_00[0x10];
    S522E10Node* head_10;
    char pad_14[0xc];
    int count_20;
    void Add_522E10(S522E10Node* node);
};

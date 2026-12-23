// S522E10 — shared declaration (identical copies were in sim/C_cluster_522E90.cpp, sim/free_sim.cpp)
#pragma once
#include "sim/S522E10Node.hpp"

class S522E10 {
public:
    void* pad_00[2];
    int pad_08[2];
    S522E10Node* head_10;
    int pad_14[3];
    int count_20;
    void Add_522E10(S522E10Node* node);
};

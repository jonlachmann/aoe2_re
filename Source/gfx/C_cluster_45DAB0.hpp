// C_cluster_45DAB0 — class; layout promoted from the TU-local view C_cluster_45DAB0
// (gfx/C_cluster_45DAB0.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"

class TrkGame45DB;   // gfx/C_cluster_45DAB0.cpp
class TrkObj45DB;   // gfx/C_cluster_45DAB0.cpp

class C_cluster_45DAB0 {
public:
    TrkGame45DB* game_00;
    int cap_04;
    int count_08;
    TrkObj45DB** objs_0c;
    unsigned int** masks_10;
    unsigned int* prev_14;
    int* ids_18;
    C_cluster_45DAB0* Init_45D960(TrkGame45DB* g, int cap);
    int Add_45DA00(TrkObj45DB* o, unsigned int* mask);
    int Remove_45DAB0(TrkObj45DB* o);
    void Grow_45DCB0(int by);
    void Update_45DB50();
    void Free_45D9B0();
};

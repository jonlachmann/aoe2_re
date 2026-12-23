// C_cluster_4872D0 — class; layout promoted from the TU-local view C_cluster_4872D0
// (ui/C_cluster_4872D0.cpp) by the S6 structure pass.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class C_cluster_483790;
struct S4873F0Unit;   // ui/C_cluster_4872D0.cpp
class RGE_Game_World;   // ui/C_cluster_4872D0.cpp

class C_cluster_4872D0 {
public:
    C_cluster_483790** items;   // +0x00
    int count;                  // +0x04
    RGE_Game_World* world;        // +0x08

    void Clear_487300();
    void Dtor_4872F0();
    C_cluster_483790* GetQuadtree_487370(S4873F0Unit* u);
    C_cluster_483790* Find_4873A0(PTRINT a, int b);
    void Add_4873F0(S4873F0Unit* u);
    void Add_487420(PTRINT a, int b);
    void Update_487510(int a, int b, int c, int d);
    static void Notify_487550(C_cluster_4872D0* self, int a, int b, int c, int d);
    C_cluster_4872D0* Init_4872D0(PTRINT v);
};

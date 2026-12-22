// C_cluster_580920 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>
#include "sim/C_vt629C5C.hpp"


// 0x580AF0 — 1 when a2 is one of the 50 tracked records' ids (+0x564,
// stride 0x18).
MATCH_FUNC(0x580AF0)
int TribeTacticalAIModule::IsTracked_580AF0(int a2)
{
    int result = 0;
    int* p = (int*)((char*)this + 0x564);
    while (result < 50) {
        if (*p == a2)
            return 1;
        ++result;
        p += 6;
    }
    return 0;
}

// C_cluster_580060 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x580180 — nonzero test on the helper result.
extern int __stdcall sub_5800B0(int a1);
MATCH_FUNC(0x580180)
int __stdcall sub_580180(int a1)
{
    return sub_5800B0(a1) != 0;
}

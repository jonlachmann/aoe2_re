// C_cluster_54E750 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


#pragma optimize("s", on)
// 0x54E490 — remainder plus first argument forwarded to the helper.
extern int __cdecl sub_5FCA45();

// 0x54E830 — remainder plus first argument forwarded to the helper.
extern int __cdecl sub_54E750(int a1);
MATCH_FUNC(0x54E830)
int __cdecl sub_54E830(int a1, int a2)
{
    return sub_54E750(sub_5FCA45() % a2 + a1);
}

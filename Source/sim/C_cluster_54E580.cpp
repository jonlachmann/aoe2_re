// C_cluster_54E580 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


#pragma optimize("s", on)
// 0x54E490 — remainder plus first argument forwarded to the helper.
extern int __cdecl sub_5FCA45();

// 0x54E660 — remainder plus first argument forwarded to the helper.
extern int __cdecl sub_54E580(int a1);
MATCH_FUNC(0x54E660)
int __cdecl sub_54E660(int a1, int a2)
{
    return sub_54E580(sub_5FCA45() % a2 + a1);
}

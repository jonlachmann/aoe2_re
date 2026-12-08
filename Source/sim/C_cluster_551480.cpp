// C_cluster_551480 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x554FC0 moved to C_cluster_456360.cpp (Fact_554FC0, with the other
// 0x554F20..0x5550C0 single-player rule facts).

// sub_555010 (VA 0x555010) - cdecl: whether the dword at [global 0x741F68 +
// 0x9c] equals the arg.
extern char* g_741F68;
MATCH_FUNC(0x555010)
extern "C" bool __cdecl sub_555010(int v)
{
    return *(int*)(g_741F68 + 0x9c) == v;
}

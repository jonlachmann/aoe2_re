// C_global_7409EC — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// sub_54F160 (VA 0x54F160, 0x11 bytes) - cdecl: stores the arg at
// [global 0x7409E4 + 0x104].
extern char* g_7409E4;

// 0x54F050 — one-argument global-object forwarder.
extern char* g_7409EC;
class T4AED50 {
public:
    void Other_4AED50(int a1);
};
MATCH_FUNC(0x54F050)
void __cdecl sub_54F050(int a1)
{
    (((T4AED50*)ADDR(g_7409EC)))->Other_4AED50(a1);
}

MATCH_FUNC(0x54F160)
extern "C" void __cdecl sub_54F160(int v)
{
    *(int*)(g_7409E4 + 0x104) = v;
}

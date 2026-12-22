// C_cluster_55A5E0 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x55A5E0 — call 0x55A5F0 and tail-jump to 0x55A610.
extern void sub_55A5F0();
extern void sub_55A610();

// 0x55A620 — forward through the global object at 0x7519C8.
#include "sim/T473410.hpp"
MATCH_FUNC(0x55A5E0)
void __cdecl sub_55A5E0()
{
    sub_55A5F0();
    sub_55A610();
}
MATCH_FUNC(0x55A5F0)
void __cdecl sub_55A5F0()
{
    ((T473410*)&g_ai_grid_b_7519C8)->Init_473410(0x32, 0x32, 0);
}

void __cdecl sub_55A620();
// 0x55A610 — register the thunk at 0x55A620 with the CRT callback helper.
MATCH_FUNC(0x55A610)
void __cdecl sub_55A610()
{
    atexit_5FD62D((void*)&sub_55A620);
}

#include "sim/T4734D0.hpp"
// 0x55A620 — forward through the global object at 0x7519C8.
MATCH_FUNC(0x55A620)
void __cdecl sub_55A620()
{
    ((T4734D0*)&g_ai_grid_b_7519C8)->Dtor_4734D0();
}

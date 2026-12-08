// C_cluster_55A590 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x55A590 — call 0x55A5A0 and tail-jump to 0x55A5C0.
extern void sub_55A5A0();
extern void sub_55A5C0();

// 0x55A5D0 — forward through the global object at 0x7519F0.
#include "sim/T473410.hpp"
MATCH_FUNC(0x55A590)
void __cdecl sub_55A590()
{
    sub_55A5A0();
    sub_55A5C0();
}

// 0x55A5A0 — three-argument global-object forwarder.
MATCH_FUNC(0x55A5A0)
void __cdecl sub_55A5A0()
{
    ((T473410*)&g_7519F0)->Other_473410(0xff, 0xff, 0);
}

void __cdecl sub_55A5D0();
// 0x55A5C0 — register the thunk at 0x55A5D0 with the CRT callback helper.
extern void __cdecl sub_5FD62D(void* fn);
MATCH_FUNC(0x55A5C0)
void __cdecl sub_55A5C0()
{
    sub_5FD62D((void*)&sub_55A5D0);
}

// 0x55A5D0 — forward through the global object at 0x7519F0.
class T4734D0 {
public:
    void Other_4734D0();
};
MATCH_FUNC(0x55A5D0)
void __cdecl sub_55A5D0()
{
    ((T4734D0*)&g_7519F0)->Other_4734D0();
}

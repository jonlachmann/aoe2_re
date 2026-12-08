// C_cluster_55A630 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x55A630 — call 0x55A640 and tail-jump to 0x55A660.
extern void sub_55A640();
extern void sub_55A660();

// 0x55A670 — forward through the global object at 0x7519A0.
#include "sim/T473410.hpp"
MATCH_FUNC(0x55A630)
void __cdecl sub_55A630()
{
    sub_55A640();
    sub_55A660();
}

// 0x55A640 — three-argument global-object forwarder.
MATCH_FUNC(0x55A640)
void __cdecl sub_55A640()
{
    ((T473410*)&g_7519A0)->Other_473410(0x32, 0x32, 0);
}

extern void __cdecl sub_5FD62D(void* fn);
void __cdecl sub_55A670();
// 0x55A660 — register the thunk at 0x55A670 with the CRT callback helper.
MATCH_FUNC(0x55A660)
void __cdecl sub_55A660()
{
    sub_5FD62D((void*)&sub_55A670);
}

class T4734D0 {
public:
    void Other_4734D0();
};
// 0x55A670 — forward through the global object at 0x7519A0.
MATCH_FUNC(0x55A670)
void __cdecl sub_55A670()
{
    ((T4734D0*)&g_7519A0)->Other_4734D0();
}

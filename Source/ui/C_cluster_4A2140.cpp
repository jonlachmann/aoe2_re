// C_cluster_4A2140 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


extern "C" int __stdcall Hook_4A2140(int a1, void* a2, int a3);   // unresolved callee at 0x4A2140
extern int g_664510;
extern "C" int __stdcall Hook_473AE0(int a1, int a2, char* a3, int a4);   // unresolved callee at 0x473AE0

MATCH_FUNC(0x4A2140)
int __stdcall sub_4A2140(int a1, char* buf, int a3)
{
    if (a1 != 0) {
        int r = Hook_473AE0(g_664510, a1, buf, a3);
        if (r != 0)
            return 1;
    }
    buf[0] = 0;
    return 0;
}

MATCH_FUNC(0x4A2180)
int __stdcall sub_4A2180(int a1)
{
    Hook_4A2140(a1, (int*)0x66e848, 0x200);
    return 0x66e848;
}

// C_cluster_522C70 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>

extern int __cdecl sub_5F8FF0(int a1, int a2);

#include "sim/C_cluster_522EB0.hpp"

// 0x522C70 — initialise the +0x00..+0x28 block, run the interior reset, and,
// when a1 is positive, configure the +0x08 stride pair and dispatch a1.
// The real ctor (used by the 0x522EB0 base initializer); the named copy
// below carries the MATCH marker.
C_cluster_522D20::C_cluster_522D20(int a1, int a2, int a3)
{
    field_14 = -1;
    field_18 = -1;
    field_0 = 0;
    field_4 = 0;
    field_c = 8;
    field_8 = 0;
    field_10 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = a2;
    field_28 = a3;
    M_5DCC30();
    if (a1 > 0)
    {
        Hook_5DC590(8);
        Grow_522D20(a1);
    }
}

MATCH_FUNC(0x522C70)
C_cluster_522D20* C_cluster_522D20::M_522C70(int a1, int a2, int a3)
{
    field_14 = -1;
    field_18 = -1;
    field_0 = 0;
    field_4 = 0;
    field_c = 8;
    field_8 = 0;
    field_10 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = a2;
    field_28 = a3;
    M_5DCC30();
    if (a1 > 0)
    {
        Hook_5DC590(8);
        Grow_522D20(a1);
    }
    return this;
}

// 0x522EB0 — constructor of the 0x68 clip-span object: base initializer
// (0x522C70) gets (ceil(w/32)*h, h*16, 0x10), then the +0x50/+0x54 limits
// are clamped to at least 16, SetRect_522FF0(0,0,w-1,h-1) runs, and five
// h-entry integer arrays (+0x3C..+0x4C) are allocated through 0x5F8FF0.
MATCH_FUNC(0x522EB0)
C_cluster_522EB0::C_cluster_522EB0(int w, int h)
    : C_cluster_522D20((w + 0x1f) / 32 * h, h << 4, 0x10)
{
    field_50 = h;
    if (h < 0x10)
        field_50 = 0x10;
    field_54 = w;
    if (w < 0x10)
        field_54 = 0x10;
    SetRect_522FF0(0, 0, field_54 - 1, field_50 - 1);
    field_3c = (T5230F0Span**)sub_5F8FF0(field_50, 4);
    field_40 = (T5230F0Span**)sub_5F8FF0(field_50, 4);
    field_44 = (int*)sub_5F8FF0(field_50, 4);
    field_48 = (int*)sub_5F8FF0(field_50, 4);
    field_4c = (int*)sub_5F8FF0(field_50, 4);
}

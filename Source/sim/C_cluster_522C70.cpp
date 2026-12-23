// C_cluster_522C70 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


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
TClipSpan::TClipSpan(int w, int h)
    : C_cluster_522D20((w + 0x1f) / 32 * h, h << 4, sizeof(T5230F0Span))
{
    height_50 = h;
    if (h < 0x10)
        height_50 = 0x10;
    width_54 = w;
    if (w < 0x10)
        width_54 = 0x10;
    SetRect_522FF0(0, 0, width_54 - 1, height_50 - 1);
    row_heads_3c = (T5230F0Span**)calloc_5F8FF0(height_50, sizeof(void*));
    row_tails_40 = (T5230F0Span**)calloc_5F8FF0(height_50, sizeof(void*));
    row_min_44 = (int*)calloc_5F8FF0(height_50, 4);
    row_max_48 = (int*)calloc_5F8FF0(height_50, 4);
    row_counts_4c = (int*)calloc_5F8FF0(height_50, 4);
}

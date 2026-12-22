// C_cluster_522CD0 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// Scalar deleting destructor wrappers.

#include "sim/C_cluster_522EB0.hpp"
// 0x522CD0 — free the +0x00 index array, its entries and the +0x04 block.
MATCH_FUNC(0x522CD0)
void C_cluster_522D20::Free_522CD0()
{
    for (int i = 0; i < field_8; i++) {
        void* p = (void*)field_0[i];
        if (p)
            free_5F90B0(p);
    }
    if (field_0)
        free_5F90B0(field_0);
    if (field_4)
        free_5F90B0(field_4);
}

// 0x522F90 — free the five +0x3C..+0x4C pointer arrays then run the base clear.
MATCH_FUNC(0x522F90)
void TClipSpan::Free_522F90()
{
    if (row_heads_3c)
        free_5F90B0(row_heads_3c);
    if (row_tails_40)
        free_5F90B0(row_tails_40);
    if (row_min_44)
        free_5F90B0(row_min_44);
    if (row_max_48)
        free_5F90B0(row_max_48);
    if (row_counts_4c)
        free_5F90B0(row_counts_4c);
    this->Free_522CD0();
}

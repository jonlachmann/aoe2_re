// C_vt627D48 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td539af0 {
public:
    void Other_539af0();
};
class Sd539AD0 {
public:
    Sd539AD0* D_539AD0(int flags);
};
MATCH_FUNC(0x539AD0)
Sd539AD0* Sd539AD0::D_539AD0(int flags)
{
    ((Td539af0*)this)->Other_539af0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

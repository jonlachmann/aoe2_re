// C_vt629C38 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td56faf0 {
public:
    void Other_56faf0();
};
class Sd56FAD0 {
public:
    Sd56FAD0* D_56FAD0(int flags);
};
MATCH_FUNC(0x56FAD0)
Sd56FAD0* Sd56FAD0::D_56FAD0(int flags)
{
    ((Td56faf0*)this)->Other_56faf0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

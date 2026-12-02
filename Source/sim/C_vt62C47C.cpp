// C_vt62C47C — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x5C0BA0 — tail-call forwarder to 0x4CE010.
extern void sub_4CE010();

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td5c0ba0 {
public:
    void Other_5c0ba0();
};
class Sd5C0B80 {
public:
    Sd5C0B80* D_5C0B80(int flags);
};
MATCH_FUNC(0x5C0B80)
Sd5C0B80* Sd5C0B80::D_5C0B80(int flags)
{
    ((Td5c0ba0*)this)->Other_5c0ba0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x5C0BA0)
void __cdecl sub_5C0BA0()
{
    sub_4CE010();
}

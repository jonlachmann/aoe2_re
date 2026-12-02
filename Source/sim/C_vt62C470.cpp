// C_vt62C470 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x5C09D0 — tail-call forwarder to 0x4CD3E0.
extern void sub_4CD3E0();

// 0x5C0A60 — return the helper's value plus eight.
class T4CD410 {
public:
    int Other_4CD410();
};
class S5C0A60 {
public:
    int M_5C0A60();
};

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td5c09d0 {
public:
    void Other_5c09d0();
};
class Sd5C09B0 {
public:
    Sd5C09B0* D_5C09B0(int flags);
};
MATCH_FUNC(0x5C09B0)
Sd5C09B0* Sd5C09B0::D_5C09B0(int flags)
{
    ((Td5c09d0*)this)->Other_5c09d0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x5C09D0)
void __cdecl sub_5C09D0()
{
    sub_4CD3E0();
}
MATCH_FUNC(0x5C0A60)
int S5C0A60::M_5C0A60()
{
    return ((T4CD410*)this)->Other_4CD410() + 8;
}

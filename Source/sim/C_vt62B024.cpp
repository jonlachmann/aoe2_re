// C_vt62B024 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// Inlined-constructor shape: returns this.
class S595DF0 {
public:
    int vtbl_0;
    S595DF0* owner_4;
    int field_8;
    short field_c;
    short field_e;
    float field_10;
    S595DF0* Init_595DF0(S595DF0* owner);
};

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td595e20 {
public:
    void Other_595e20();
};
class Sd595DD0 {
public:
    Sd595DD0* D_595DD0(int flags);
};
MATCH_FUNC(0x595DD0)
Sd595DD0* Sd595DD0::D_595DD0(int flags)
{
    ((Td595e20*)this)->Other_595e20();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x595DF0)
S595DF0* S595DF0::Init_595DF0(S595DF0* owner)
{
    owner_4 = owner;
    vtbl_0 = 0x62b024;
    field_8 = 0;
    field_c = 0;
    field_e = 0;
    field_10 = -1.0f;
    return this;
}

// C_vt627D48 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4


// 0x539A60 — constructor of the 0x627D48 sim object: run the base 0x472AA0
// initializer with the two arguments, install the derived vtable, hand
// g_6645C4+0x41C to the 0x539B00 helper, then clear through 0x472B20(0,0).
class C_cluster_472AA0 {
public:
    C_cluster_472AA0* Init_472AA0(int a1, int a2);
    char Hook_472B20(int a1, int a2);
};
class S472AA0Base {
public:
    char pad_00[0x1c];
    S472AA0Base(int a1, int a2);
    ~S472AA0Base();
};
S472AA0Base::~S472AA0Base()
{
}
S472AA0Base::S472AA0Base(int a1, int a2)
{
    ((C_cluster_472AA0*)this)->Init_472AA0(a1, a2);
}
class C_539A60 : public S472AA0Base {
public:
    C_539A60(int a1, int a2);
    void M_539B00(int a1);
};
MATCH_FUNC(0x539A60)
C_539A60::C_539A60(int a1, int a2) : S472AA0Base(a1, a2)
{
    *(int*)((char*)this) = 0x627d48;
    int v = *(int*)((char*)g_6645c4 + 0x41c);
    M_539B00(v);
    ((C_cluster_472AA0*)this)->Hook_472B20(0, 0);
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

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
        sub_5F90B0(this);
    return this;
}

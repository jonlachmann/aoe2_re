// C_vt61D4E0 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td40dd20 {
public:
    void Other_40dd20();
};
class Sd40D9E0 {
public:
    Sd40D9E0* D_40D9E0(int flags);
};
MATCH_FUNC(0x40D9E0)
Sd40D9E0* Sd40D9E0::D_40D9E0(int flags)
{
    ((Td40dd20*)this)->Other_40dd20();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

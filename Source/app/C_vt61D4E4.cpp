// C_vt61D4E4 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td40eac0 {
public:
    void Other_40eac0();
};
class Sd40EA00 {
public:
    Sd40EA00* D_40EA00(int flags);
};
MATCH_FUNC(0x40EA00)
Sd40EA00* Sd40EA00::D_40EA00(int flags)
{
    ((Td40eac0*)this)->Other_40eac0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

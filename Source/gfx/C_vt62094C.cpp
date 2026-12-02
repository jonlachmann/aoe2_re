// C_vt62094C — bodies moved out of free_gfx.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"

extern int __cdecl sub_5F90B0(int a1);

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td462850 {
public:
    void Other_462850();
};
class Sd462650 {
public:
    Sd462650* D_462650(int flags);
};
MATCH_FUNC(0x462650)
Sd462650* Sd462650::D_462650(int flags)
{
    ((Td462850*)this)->Other_462850();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

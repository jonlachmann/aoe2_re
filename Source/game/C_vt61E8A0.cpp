// C_vt61E8A0 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td43a3f0 {
public:
    void Other_43a3f0();
};
class Sd43A3D0 {
public:
    Sd43A3D0* D_43A3D0(int flags);
};
MATCH_FUNC(0x43A3D0)
Sd43A3D0* Sd43A3D0::D_43A3D0(int flags)
{
    ((Td43a3f0*)this)->Other_43a3f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

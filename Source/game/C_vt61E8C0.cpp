// C_vt61E8C0 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "game/T440B30.hpp"
class S43E7B0 {
public:
    void M_43E7B0();
};

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td43e7b0 {
public:
    void Other_43e7b0();
};
class Sd43E790 {
public:
    Sd43E790* D_43E790(int flags);
};
MATCH_FUNC(0x43E790)
Sd43E790* Sd43E790::D_43E790(int flags)
{
    ((Td43e7b0*)this)->Other_43e7b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x43E7B0)
void S43E7B0::M_43E7B0()
{
    *(void**)this = (void*)0x61E8C0;
    ((T440B30*)this)->Other_440B30();
}

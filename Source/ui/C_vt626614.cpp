// C_vt626614 — panel_ez screen with vtable 0x626614 (87 slots). Deleting dtor
// 0x51BE20 (slot 0) runs the dtor body 0x51BE40.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td51be40 {
public:
    void Other_51be40();
};
class Sd51BE20 {
public:
    Sd51BE20* D_51BE20(int flags);
};
MATCH_FUNC(0x51BE20)
Sd51BE20* Sd51BE20::D_51BE20(int flags)
{
    ((Td51be40*)this)->Other_51be40();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


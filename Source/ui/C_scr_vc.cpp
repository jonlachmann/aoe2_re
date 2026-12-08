// C_scr_vc — the scr_vc panel_ez screen, vtable 0x626B28 (87 slots). Deleting
// dtor 0x51E500 (slot 0) runs the dtor body 0x51E520.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td51e520 {
public:
    void Other_51e520();
};
class Sd51E500 {
public:
    Sd51E500* D_51E500(int flags);
};
MATCH_FUNC(0x51E500)
Sd51E500* Sd51E500::D_51E500(int flags)
{
    ((Td51e520*)this)->Other_51e520();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


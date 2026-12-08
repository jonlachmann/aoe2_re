// C_vt624E2C — panel_ez screen with vtable 0x624E2C (87 slots). Deleting dtor
// 0x4EA710 (slot 0) runs the dtor body 0x4EA780.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4ea780 {
public:
    void Other_4ea780();
};
class Sd4EA710 {
public:
    Sd4EA710* D_4EA710(int flags);
};
MATCH_FUNC(0x4EA710)
Sd4EA710* Sd4EA710::D_4EA710(int flags)
{
    ((Td4ea780*)this)->Other_4ea780();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


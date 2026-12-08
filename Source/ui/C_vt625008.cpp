// C_vt625008 — panel_ez screen with vtable 0x625008 (87 slots). Deleting dtor
// 0x4EAE50 (slot 0) runs the dtor body 0x4EAE70.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4eae70 {
public:
    void Other_4eae70();
};
class Sd4EAE50 {
public:
    Sd4EAE50* D_4EAE50(int flags);
};
MATCH_FUNC(0x4EAE50)
Sd4EAE50* Sd4EAE50::D_4EAE50(int flags)
{
    ((Td4eae70*)this)->Other_4eae70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


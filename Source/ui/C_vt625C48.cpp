// C_vt625C48 — panel_ez screen with vtable 0x625C48 (87 slots). Deleting dtor
// 0x5001F0 (slot 0) runs the dtor body 0x500210.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td500210 {
public:
    void Other_500210();
};
class Sd5001F0 {
public:
    Sd5001F0* D_5001F0(int flags);
};
MATCH_FUNC(0x5001F0)
Sd5001F0* Sd5001F0::D_5001F0(int flags)
{
    ((Td500210*)this)->Other_500210();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


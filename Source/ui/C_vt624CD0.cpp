// C_vt624CD0 — panel_ez screen with vtable 0x624CD0 (87 slots). Deleting dtor
// 0x4E95B0 (slot 0) runs the dtor body 0x4E95D0.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4e95d0 {
public:
    void Other_4e95d0();
};
class Sd4E95B0 {
public:
    Sd4E95B0* D_4E95B0(int flags);
};
MATCH_FUNC(0x4E95B0)
Sd4E95B0* Sd4E95B0::D_4E95B0(int flags)
{
    ((Td4e95d0*)this)->Other_4e95d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


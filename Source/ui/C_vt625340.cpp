// C_vt625340 — panel_ez screen with vtable 0x625340 (87 slots). Deleting dtor
// 0x4F24F0 (slot 0) runs the dtor body 0x4F2510.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4f2510 {
public:
    void Other_4f2510();
};
class Sd4F24F0 {
public:
    Sd4F24F0* D_4F24F0(int flags);
};
MATCH_FUNC(0x4F24F0)
Sd4F24F0* Sd4F24F0::D_4F24F0(int flags)
{
    ((Td4f2510*)this)->Other_4f2510();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


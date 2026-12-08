// C_vt62615C — panel_ez screen with vtable 0x62615C (87 slots). Deleting dtor
// 0x5052A0 (slot 0) runs the dtor body 0x5052C0.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td5052c0 {
public:
    void Other_5052c0();
};
class Sd5052A0 {
public:
    Sd5052A0* D_5052A0(int flags);
};
MATCH_FUNC(0x5052A0)
Sd5052A0* Sd5052A0::D_5052A0(int flags)
{
    ((Td5052c0*)this)->Other_5052c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// C_vt623E5C — 4-slot class with vtable 0x623E5C (directly after C_vt623E50's
// 3-slot table): slot 0 0x407B80, slot 1 is the deleting dtor 0x4CD5A0 (dtor
// body 0x4CE010), slots 2-3 0x4237A0/0x4CEDF0.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4ce010 {
public:
    void Other_4ce010();
};
class Sd4CD5A0 {
public:
    Sd4CD5A0* D_4CD5A0(int flags);
};
MATCH_FUNC(0x4CD5A0)
Sd4CD5A0* Sd4CD5A0::D_4CD5A0(int flags)
{
    ((Td4ce010*)this)->Other_4ce010();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


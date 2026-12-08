// C_vt624AF4 — panel_ez screen with vtable 0x624AF4 (87 slots). Deleting dtor
// 0x4E8860 (slot 0) runs the dtor body 0x4E8940.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4e8940 {
public:
    void Other_4e8940();
};
class Sd4E8860 {
public:
    Sd4E8860* D_4E8860(int flags);
};
MATCH_FUNC(0x4E8860)
Sd4E8860* Sd4E8860::D_4E8860(int flags)
{
    ((Td4e8940*)this)->Other_4e8940();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


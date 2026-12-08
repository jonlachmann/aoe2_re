// C_vt6231A4 — panel class with vtable 0x6231A4 (61 slots): deleting dtor
// 0x4B9E40 (slot 0) and dtor body 0x4B9E60 (reinstalls the vtable, then the
// base dtor 0x4B9D70 in ui/C_vt6230B0.cpp's run).
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4b9e60 {
public:
    void Other_4b9e60();
};
class Sd4B9E40 {
public:
    Sd4B9E40* D_4B9E40(int flags);
};
MATCH_FUNC(0x4B9E40)
Sd4B9E40* Sd4B9E40::D_4B9E40(int flags)
{
    ((Td4b9e60*)this)->Other_4b9e60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4B9E60 — install the vtable at 0x6231A4 and forward to 0x4B9D70.
#include "ui/S4B88A0.hpp"   // S4B88A0 / T4B88A0 / S4B9D70 / T4B9D70
class S4B9E60 {
public:
    void M_4B9E60();
};
MATCH_FUNC(0x4B9E60)
void S4B9E60::M_4B9E60()
{
    *(void**)this = (void*)0x6231A4;
    ((T4B9D70*)this)->Other_4B9D70();
}



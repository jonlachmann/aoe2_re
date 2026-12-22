#include "C_vt61D6C4.hpp"

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x411820)
C_vt61D6C4* C_vt61D6C4::D_411820(int flags)
{
    Init_4118B0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

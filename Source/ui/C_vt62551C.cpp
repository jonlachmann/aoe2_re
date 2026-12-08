// C_vt62551C — panel_ez screen with vtable 0x62551C (87 slots). Deleting dtor
// 0x4F2980 (slot 0) runs the dtor body 0x4F29A0.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4f29a0 {
public:
    void Other_4f29a0();
};
class Sd4F2980 {
public:
    Sd4F2980* D_4F2980(int flags);
};
MATCH_FUNC(0x4F2980)
Sd4F2980* Sd4F2980::D_4F2980(int flags)
{
    ((Td4f29a0*)this)->Other_4f29a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


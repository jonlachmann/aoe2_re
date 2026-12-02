#include "C_vt61D320.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td40a0c0 {
public:
    void Other_40a0c0();
};
class Sd409FB0 {
public:
    Sd409FB0* D_409FB0(int flags);
};
MATCH_FUNC(0x409FB0)
Sd409FB0* Sd409FB0::D_409FB0(int flags)
{
    ((Td40a0c0*)this)->Other_40a0c0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x40A0C0)
void C_vt61D320::SetVt_40A0C0()
{
    *(int*)((char*)this + 0x0) = 0x61d320;
}

#include "C_vt628280.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td53e8d0 {
public:
    void Other_53e8d0();
};
class Sd53E850 {
public:
    Sd53E850* D_53E850(int flags);
};
MATCH_FUNC(0x53E850)
Sd53E850* Sd53E850::D_53E850(int flags)
{
    ((Td53e8d0*)this)->Other_53e8d0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x53E8D0)
void C_vt628280::Init_53E8D0()
{
    *(int*)((char*)this) = 0x628280;
    ((T409630*)this)->Init_409630();
}

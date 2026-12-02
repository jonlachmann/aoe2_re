#include "C_vt62B224.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td598fa0 {
public:
    void Other_598fa0();
};
class Sd598F80 {
public:
    Sd598F80* D_598F80(int flags);
};
MATCH_FUNC(0x598F80)
Sd598F80* Sd598F80::D_598F80(int flags)
{
    ((Td598fa0*)this)->Other_598fa0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x598FA0)
void C_vt62B224::M_598FA0()
{
    ((T4791D0*)this)->Init_4791D0();
}

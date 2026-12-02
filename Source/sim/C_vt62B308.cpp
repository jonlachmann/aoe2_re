#include "C_vt62B308.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td5995b0 {
public:
    void Other_5995b0();
};
class Sd599550 {
public:
    Sd599550* D_599550(int flags);
};
MATCH_FUNC(0x599550)
Sd599550* Sd599550::D_599550(int flags)
{
    ((Td5995b0*)this)->Other_5995b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x5995C0)
void C_vt62B308::M_5995C0()
{
    ((T47BED0*)this)->Init_47BED0();
}

MATCH_FUNC(0x5995B0)
void C_vt62B308::Init_5995B0()
{
    *(int*)((char*)this) = 0x62b308;
    ((T47BC70*)this)->Init_47BC70();
}

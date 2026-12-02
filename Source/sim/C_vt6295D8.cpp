#include "C_vt6295D8.hpp"
#include "sim/S54SetBulk.hpp"

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td54fe50 {
public:
    void Other_54fe50();
};
class Sd54FD90 {
public:
    Sd54FD90* D_54FD90(int flags);
};
MATCH_FUNC(0x54FD90)
Sd54FD90* Sd54FD90::D_54FD90(int flags)
{
    ((Td54fe50*)this)->Other_54fe50();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x54FE60)
void S54SetBulk::SetInt_54FE60(int v)
{
    *(int*)((char*)this + 0x5c0) = v;
}

MATCH_FUNC(0x54FE50)
void C_vt6295D8::Init_54FE50()
{
    *(int*)((char*)this) = 0x6295d8;
    ((T40AAA0*)this)->Init_40AAA0();
}

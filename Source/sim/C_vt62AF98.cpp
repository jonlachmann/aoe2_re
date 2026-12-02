#include "C_vt62AF98.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td595ad0 {
public:
    void Other_595ad0();
};
class Sd595AB0 {
public:
    Sd595AB0* D_595AB0(int flags);
};
MATCH_FUNC(0x595AB0)
Sd595AB0* Sd595AB0::D_595AB0(int flags)
{
    ((Td595ad0*)this)->Other_595ad0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x595AD0)
void C_vt62AF98::M_595AD0()
{
    ((T462850*)this)->Init_462850();
}

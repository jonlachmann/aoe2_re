#include "C_vt628A9C.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td546350 {
public:
    void Other_546350();
};
class Sd546280 {
public:
    Sd546280* D_546280(int flags);
};
MATCH_FUNC(0x546280)
Sd546280* Sd546280::D_546280(int flags)
{
    ((Td546350*)this)->Other_546350();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x547370)
void C_vt628A9C::M_547370(int unused)
{
    (void)unused;
    Vat_5C(4);
}

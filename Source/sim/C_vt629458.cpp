#include "C_vt629458.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td54cde0 {
public:
    void Other_54cde0();
};
class Sd54CD10 {
public:
    Sd54CD10* D_54CD10(int flags);
};
MATCH_FUNC(0x54CD10)
Sd54CD10* Sd54CD10::D_54CD10(int flags)
{
    ((Td54cde0*)this)->Other_54cde0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x54CF90)
void C_vt629458::M_54CF90(unsigned char v)
{
    if (v != 0)
        Vat_5C(2);
}

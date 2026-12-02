#include "C_vt629294.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td54c110 {
public:
    void Other_54c110();
};
class Sd54C040 {
public:
    Sd54C040* D_54C040(int flags);
};
MATCH_FUNC(0x54C040)
Sd54C040* Sd54C040::D_54C040(int flags)
{
    ((Td54c110*)this)->Other_54c110();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x54C1F0)
void C_vt629294::M_54C1F0(unsigned char v)
{
    if (v != 0)
        Vat_5C(0xb);
}

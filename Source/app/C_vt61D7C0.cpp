#include "C_vt61D7C0.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td411c00 {
public:
    void Other_411c00();
};
class Sd411BB0 {
public:
    Sd411BB0* D_411BB0(int flags);
};
MATCH_FUNC(0x411BB0)
Sd411BB0* Sd411BB0::D_411BB0(int flags)
{
    ((Td411c00*)this)->Other_411c00();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x411C20)
int C_vt61D7C0::M_411C20(int unused)
{
    (void)unused;
    return 1;
}

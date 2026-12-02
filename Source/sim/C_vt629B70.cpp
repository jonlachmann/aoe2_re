#include "C_vt629B70.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td56cb50 {
public:
    void Other_56cb50();
};
class Sd56CB30 {
public:
    Sd56CB30* D_56CB30(int flags);
};
MATCH_FUNC(0x56CB30)
Sd56CB30* Sd56CB30::D_56CB30(int flags)
{
    ((Td56cb50*)this)->Other_56cb50();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x56CB50)
void C_vt629B70::SetVt_56CB50()
{
    *(int*)((char*)this + 0x0) = 0x629b70;
}

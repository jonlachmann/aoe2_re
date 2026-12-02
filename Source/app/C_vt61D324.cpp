#include "C_vt61D324.hpp"
#include "C_vt61D320.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td40a2f0 {
public:
    void Other_40a2f0();
};
class Sd40A200 {
public:
    Sd40A200* D_40A200(int flags);
};
MATCH_FUNC(0x40A200)
Sd40A200* Sd40A200::D_40A200(int flags)
{
    ((Td40a2f0*)this)->Other_40a2f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x40A2F0)
void C_vt61D324::Init_40A2F0()
{
    *(int*)((char*)this) = 0x61d324;
    *(void**)((char*)this + 0x6c) = 0;
    *(void**)((char*)this + 0x70) = 0;
    ((C_vt61D320*)this)->SetVt_40A0C0();
}

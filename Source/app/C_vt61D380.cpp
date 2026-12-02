#include "C_vt61D380.hpp"
#include "C_vt61D320.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td40b5e0 {
public:
    void Other_40b5e0();
};
class Sd40B520 {
public:
    Sd40B520* D_40B520(int flags);
};
MATCH_FUNC(0x40B520)
Sd40B520* Sd40B520::D_40B520(int flags)
{
    ((Td40b5e0*)this)->Other_40b5e0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x40B5E0)
void C_vt61D380::Init_40B5E0()
{
    *(int*)((char*)this) = 0x61d380;
    *(void**)((char*)this + 0x6c) = 0;
    *(void**)((char*)this + 0x70) = 0;
    ((C_vt61D320*)this)->SetVt_40A0C0();
}

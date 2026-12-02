#include "C_vt61D6C4.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td4118b0 {
public:
    void Other_4118b0();
};
class Sd411820 {
public:
    Sd411820* D_411820(int flags);
};
MATCH_FUNC(0x411820)
Sd411820* Sd411820::D_411820(int flags)
{
    ((Td4118b0*)this)->Other_4118b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x4118B0)
void C_vt61D6C4::Init_4118B0()
{
    *(int*)((char*)this) = 0x61d6c4;
    *(int*)((char*)this + 8) = 0;
    *(int*)((char*)this + 4) = 0;
}

#include "C_vt629AB0.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td56c4f0 {
public:
    void Other_56c4f0();
};
class Sd56C450 {
public:
    Sd56C450* D_56C450(int flags);
};
MATCH_FUNC(0x56C450)
Sd56C450* Sd56C450::D_56C450(int flags)
{
    ((Td56c4f0*)this)->Other_56c4f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x56C4F0)
void C_vt629AB0::Init_56C4F0()
{
    *(int*)((char*)this) = 0x629ab0;
    ((T4114F0*)this)->Init_4114F0();
}

#include "C_vt61D604.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td411420 {
public:
    void Other_411420();
};
class Sd411400 {
public:
    Sd411400* D_411400(int flags);
};
MATCH_FUNC(0x411400)
Sd411400* Sd411400::D_411400(int flags)
{
    ((Td411420*)this)->Other_411420();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x411420)
void C_vt61D604::SetVt_411420()
{
    *(int*)((char*)this + 0x0) = 0x61d604;
}

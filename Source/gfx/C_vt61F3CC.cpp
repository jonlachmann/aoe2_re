#include "C_vt61F3CC.hpp"

MATCH_FUNC(0x44B9D0)
unsigned short C_vt61F3CC::Get_44B9D0()
{
    return *(unsigned short*)((char*)this + 0x814);
}

MATCH_FUNC(0x44B9E0)
int C_vt61F3CC::Get_44B9E0()
{
    return *(int*)((char*)this + 0x818);
}

extern int __cdecl sub_5F90B0(int a1);

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td44ba10 {
public:
    void Other_44ba10();
};
class Sd44B9F0 {
public:
    Sd44B9F0* D_44B9F0(int flags);
};
MATCH_FUNC(0x44B9F0)
Sd44B9F0* Sd44B9F0::D_44B9F0(int flags)
{
    ((Td44ba10*)this)->Other_44ba10();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

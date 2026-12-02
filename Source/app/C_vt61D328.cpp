#include "C_vt61D328.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td40aaa0 {
public:
    void Other_40aaa0();
};
class Sd40A5C0 {
public:
    Sd40A5C0* D_40A5C0(int flags);
};
MATCH_FUNC(0x40A5C0)
Sd40A5C0* Sd40A5C0::D_40A5C0(int flags)
{
    ((Td40aaa0*)this)->Other_40aaa0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x411590)
int C_vt61D328::Get_411590()
{
    return *(int*)((char*)this + 0x98);
}

MATCH_FUNC(0x40A390)
int C_vt61D328::Get_40A390()
{
    return *(int*)((char*)this + 0x9c);
}

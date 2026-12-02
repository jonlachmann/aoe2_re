#include "C_tpnl_per.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td5ac1b0 {
public:
    void Other_5ac1b0();
};
class Sd5AC190 {
public:
    Sd5AC190* D_5AC190(int flags);
};
MATCH_FUNC(0x5AC190)
Sd5AC190* Sd5AC190::D_5AC190(int flags)
{
    ((Td5ac1b0*)this)->Other_5ac1b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x5AC1B0)
void C_tpnl_per::M_5AC1B0()
{
    ((T4A03B0*)this)->Init_4A03B0();
}

#include "C_vt6296A0.hpp"


// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td550980 {
public:
    void Other_550980();
};
class Sd550930 {
public:
    Sd550930* D_550930(int flags);
};
MATCH_FUNC(0x550930)
Sd550930* Sd550930::D_550930(int flags)
{
    ((Td550980*)this)->Other_550980();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x550980)
void C_vt6296A0::Init_550980()
{
    *(int*)((char*)this) = 0x6296a0;
    ((T40BCE0*)this)->Init_40BCE0();
}

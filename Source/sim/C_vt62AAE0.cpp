#include "C_vt62AAE0.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td58aa90 {
public:
    void Other_58aa90();
};
class Sd58AA70 {
public:
    Sd58AA70* D_58AA70(int flags);
};
MATCH_FUNC(0x58AA70)
Sd58AA70* Sd58AA70::D_58AA70(int flags)
{
    ((Td58aa90*)this)->Other_58aa90();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x58AA90)
void C_vt62AAE0::M_58AA90()
{
    ((T43A3F0*)this)->Init_43A3F0();
}

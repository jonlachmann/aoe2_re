#include "C_cluster_585FF0.hpp"

MATCH_FUNC(0x585FF0)
void C_cluster_585FF0::M_585FF0()
{
    ((T411F80*)this)->Init_411F80();
}

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td585ff0 {
public:
    void Other_585ff0();
};
class Sd587A00 {
public:
    Sd587A00* D_587A00(int flags);
};
MATCH_FUNC(0x587A00)
Sd587A00* Sd587A00::D_587A00(int flags)
{
    ((Td585ff0*)this)->Other_585ff0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

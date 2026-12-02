#include "C_vt62694C.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td51d380 {
public:
    void Other_51d380();
};
class Sd51D120 {
public:
    Sd51D120* D_51D120(int flags);
};
MATCH_FUNC(0x51D120)
Sd51D120* Sd51D120::D_51D120(int flags)
{
    ((Td51d380*)this)->Other_51d380();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x51E050)
void C_vt62694C::M_51E050()
{
    ((T4A1160*)this)->Init_4A1160();
}

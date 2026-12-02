#include "C_scr_ach.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td4d0af0 {
public:
    void Other_4d0af0();
};
class Sd4D0AD0 {
public:
    Sd4D0AD0* D_4D0AD0(int flags);
};
MATCH_FUNC(0x4D0AD0)
Sd4D0AD0* Sd4D0AD0::D_4D0AD0(int flags)
{
    ((Td4d0af0*)this)->Other_4d0af0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x4D3C10)
void C_scr_ach::M_4D3C10()
{
    if (field_C7C != 0)
        field_C7C = 0;
    Sub_4A2280();
}

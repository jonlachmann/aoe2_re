// S497D80 — the 0xC-byte helper record construct/destruct pair used by the
// obstruction-manager TObWorld member array at +0x64.
#include "S497D80.hpp"

extern void __cdecl sub_5F90B0v(void* p);      // operator delete / free

MATCH_FUNC(0x497D80)
S497D80* S497D80::Reset_497D80()
{
    p_00 = 0;
    f_04 = 0;
    f_08 = 0;
    return this;
}

MATCH_FUNC(0x497D90)
void S497D80::M_497D90()
{
    if (p_00)
        sub_5F90B0v(p_00);
}

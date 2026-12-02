// C_vt6239A8 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td4c5640 {
public:
    void Other_4c5640();
};
class Sd4C5620 {
public:
    Sd4C5620* D_4C5620(int flags);
};
MATCH_FUNC(0x4C5620)
Sd4C5620* Sd4C5620::D_4C5620(int flags)
{
    ((Td4c5640*)this)->Other_4c5640();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

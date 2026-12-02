// C_vt6237E0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td4c1160 {
public:
    void Other_4c1160();
};
class Sd4C0F70 {
public:
    Sd4C0F70* D_4C0F70(int flags);
};
MATCH_FUNC(0x4C0F70)
Sd4C0F70* Sd4C0F70::D_4C0F70(int flags)
{
    ((Td4c1160*)this)->Other_4c1160();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

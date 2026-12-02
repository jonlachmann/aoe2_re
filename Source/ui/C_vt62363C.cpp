// C_vt62363C — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

class Td4bf2a0 {
public:
    void Other_4bf2a0();
};
class Sd4BF280 {
public:
    Sd4BF280* D_4BF280(int flags);
};
MATCH_FUNC(0x4BF280)
Sd4BF280* Sd4BF280::D_4BF280(int flags)
{
    ((Td4bf2a0*)this)->Other_4bf2a0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// C_vt623BA8 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

// 0x4CBD80 — tail-call forwarder to 0x4C5640.
extern void sub_4C5640();

class Td4cbd80 {
public:
    void Other_4cbd80();
};
class Sd4CBD60 {
public:
    Sd4CBD60* D_4CBD60(int flags);
};
MATCH_FUNC(0x4CBD60)
Sd4CBD60* Sd4CBD60::D_4CBD60(int flags)
{
    ((Td4cbd80*)this)->Other_4cbd80();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x4CBD80)
void __cdecl sub_4CBD80()
{
    sub_4C5640();
}

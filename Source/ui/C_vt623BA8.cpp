// C_vt623BA8 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x4CBD80 — tail-call forwarder to 0x4C5640.
extern void sub_4C5640();

// 0x4CBD40 — two-argument constructor wrapper installing vtable 0x623BA8.
extern char g_vt_623BA8;
class Tc4C5540 {
public:
    void Other_4C5540(int a1, int a2);
};
class Sc4CBD40 {
public:
    int vtable_00;
    Sc4CBD40* Init_4CBD40(int a1, int a2);
};
MATCH_FUNC(0x4CBD40)
Sc4CBD40* Sc4CBD40::Init_4CBD40(int a1, int a2)
{
    ((Tc4C5540*)this)->Other_4C5540(a1, a2);
    *(void**)this = &g_vt_623BA8;
    return this;
}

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
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4CBD80)
void __cdecl sub_4CBD80()
{
    sub_4C5640();
}

// C_vt623AE4 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

// 0x4C9FF0 — tail-call forwarder to 0x4C1160.
extern void sub_4C1160();

// 0x4CA060 — run the reset helper and report success.
class T4C1510 {
public:
    void Other_4C1510();
};
class S4CA060 {
public:
    char M_4CA060();
};

class Td4c9ff0 {
public:
    void Other_4c9ff0();
};
class Sd4C9FD0 {
public:
    Sd4C9FD0* D_4C9FD0(int flags);
};

// 0x4CA000 — construct via helper then install vtable 0x623AE4.
extern char g_vt_623AE4;
class Tc4C0F90 {
public:
    void Other_4C0F90(int a1);
};
class Sc4CA000 {
public:
    Sc4CA000* Init_4CA000(int a1);
};
MATCH_FUNC(0x4C9FD0)
Sd4C9FD0* Sd4C9FD0::D_4C9FD0(int flags)
{
    ((Td4c9ff0*)this)->Other_4c9ff0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x4C9FF0)
void __cdecl sub_4C9FF0()
{
    sub_4C1160();
}
MATCH_FUNC(0x4CA000)
Sc4CA000* Sc4CA000::Init_4CA000(int a1)
{
    ((Tc4C0F90*)this)->Other_4C0F90(a1);
    *(void**)this = &g_vt_623AE4;
    return this;
}
MATCH_FUNC(0x4CA060)
char S4CA060::M_4CA060()
{
    ((T4C1510*)this)->Other_4C1510();
    return 1;
}

// C_vt620B74 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);

// 0x472AF0 — install the vtable at 0x620B74 and forward to 0x472DE0.
extern void sub_472DE0();
class S472AF0 {
public:
    void M_472AF0();
};

// Scalar deleting destructor wrappers.

class Td472af0 {
public:
    void Other_472af0();
};
class Sd472AD0 {
public:
    Sd472AD0* D_472AD0(int flags);
};
MATCH_FUNC(0x472AD0)
Sd472AD0* Sd472AD0::D_472AD0(int flags)
{
    ((Td472af0*)this)->Other_472af0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x472AF0)
void S472AF0::M_472AF0()
{
    *(void**)this = (void*)0x620B74;
    sub_472DE0();
}

// C_vt61E948 — bodies moved out of free_gfx.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"

extern int __cdecl sub_5F90B0(int a1);

// 0x440B30 — install the vtable at 0x61E948 and forward to 0x440F00.
extern void sub_440F00();
#include "game/T440B30.hpp"

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td440b30 {
public:
    void Other_440b30();
};
class Sd440B10 {
public:
    Sd440B10* D_440B10(int flags);
};
MATCH_FUNC(0x440B10)
Sd440B10* Sd440B10::D_440B10(int flags)
{
    ((Td440b30*)this)->Other_440b30();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x440B30)
void T440B30::Other_440B30()
{
    *(void**)this = (void*)0x61E948;
    sub_440F00();
}

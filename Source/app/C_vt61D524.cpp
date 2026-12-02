// C_vt61D524 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x410890 — install the vtable at 0x61D524 and forward to 0x440B30.
extern void sub_440B30();
class S410890 {
public:
    void M_410890();
};

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td410890 {
public:
    void Other_410890();
};
class Sd410870 {
public:
    Sd410870* D_410870(int flags);
};
MATCH_FUNC(0x410870)
Sd410870* Sd410870::D_410870(int flags)
{
    ((Td410890*)this)->Other_410890();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}
MATCH_FUNC(0x410890)
void S410890::M_410890()
{
    *(void**)this = (void*)0x61D524;
    sub_440B30();
}

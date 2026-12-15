// C_vt6218FC — vtable class 0x6218FC. Authoritative owner TU for the base
// formation/form-list class (anchor 0x488330): its scalar deleting destructor
// and destructor body, in address order. The +0xA8 order-list view is shared
// through ui/TUGOrder.hpp.
#include "ui/C_vt6218FC.hpp"
#include "ui/TUGOrder.hpp"

extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x488330)
C_vt6218FC* C_vt6218FC::D_488330(int flags)
{
    ((C_vt6218FC*)this)->Other_488350();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x488350 — vtable-0x6218FC destructor body: delete the +0xA8 order list.
MATCH_FUNC(0x488350)
void C_vt6218FC::Other_488350()
{
    TUGOrder* p = a8;
    *(int*)this = 0x6218fc;
    if (p)
        delete p;
}

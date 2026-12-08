// C_vt62AC80 — vtable class 0x62AC80 ("panel_ez" in the class map; 89 slots,
// most inherited from the panel base in ui/). This TU carries its scalar
// deleting destructor 0x58EE40, moved out of sim/free_sim.cpp; the real
// destructor 0x58EE60 is still lifted.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td58ee60 {
public:
    void Other_58ee60();
};
class Sd58EE40 {
public:
    Sd58EE40* D_58EE40(int flags);
};
MATCH_FUNC(0x58EE40)
Sd58EE40* Sd58EE40::D_58EE40(int flags)
{
    ((Td58ee60*)this)->Other_58ee60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

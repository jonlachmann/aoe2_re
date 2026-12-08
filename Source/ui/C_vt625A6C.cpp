// C_vt625A6C — panel_ez screen with vtable 0x625A6C (87 slots). Deleting dtor
// 0x4FFD50 (slot 0) runs the dtor body 0x4FFD70. 0x4FFDE0/0x4FFE00 (forwarders
// through the +0x7E4 text object, called by the game object with string ids)
// sit in the same address run before the next screen's 0x5001F0.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4ffd70 {
public:
    void Other_4ffd70();
};
class Sd4FFD50 {
public:
    Sd4FFD50* D_4FFD50(int flags);
};
MATCH_FUNC(0x4FFD50)
Sd4FFD50* Sd4FFD50::D_4FFD50(int flags)
{
    ((Td4ffd70*)this)->Other_4ffd70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// sub_4FFDE0 (VA 0x4FFDE0) - member: forwards (arg, 0) through virtual slot
// 0xfc of the object at +0x7e4.
#include "ui/S4FFDE0.hpp"   // T4FFDE0 / S4FFDE0 / T4FFE00 / S4FFE00

MATCH_FUNC(0x4FFDE0)
void S4FFDE0::M_4FFDE0(int v)
{
    field_7e4->Vat_fc(v, 0);
}

// sub_4FFE00 (VA 0x4FFE00) - member: forwards the arg through virtual slot
// 0xf8 of the object at +0x7e4.

MATCH_FUNC(0x4FFE00)
void S4FFE00::M_4FFE00(int v)
{
    field_7e4->Vat_f8(v);
}




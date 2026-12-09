// C_vt625340 — panel_ez screen with vtable 0x625340 (87 slots). Deleting dtor
// 0x4F24F0 (slot 0) runs the dtor body 0x4F2510.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td4f2510 {
public:
    void Other_4f2510();
};
class Sd4F24F0 {
public:
    Sd4F24F0* D_4F24F0(int flags);
};
MATCH_FUNC(0x4F24F0)
Sd4F24F0* Sd4F24F0::D_4F24F0(int flags)
{
    ((Td4f2510*)this)->Other_4f2510();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4F2510 — dtor: release the two child panels (+0x7E4/+0x7E8, 0x4A2120),
// then the screen base dtor 0x4B9B50 (address-suffixed view, like 0x503E00).
#include "ui/C_vt622060.hpp"
#include "sim/C_vt62C1E0.hpp"
class B4F2510 {
public:
    virtual void vslot_00(int a1);
    ~B4F2510();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt625340_4F2510 : public B4F2510 {
public:
    virtual void vslot_00(int a1);
    ~C_vt625340_4F2510();
    void* field_7e4;              // +0x7E4
    void* field_7e8;              // +0x7E8
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F2510)
C_vt625340_4F2510::~C_vt625340_4F2510()
{
    Destroy_4A2120(&field_7e4);
    Destroy_4A2120(&field_7e8);
}
#endif

// 0x4F2580 — slot +0xC4 (child notify): either button (+0x7E8/+0x7EC)
// clicked -> game 0x41F5F0; else the panel_ez handler.
class S4F2580 : public C_vt622060 {
public:
    char pad_484[0x7e8 - 0x484];
    C_vt621F6C* field_7e8;        // +0x7E8
    C_vt621F6C* field_7ec;        // +0x7EC
    int Notify_4F2580(C_vt621F6C* who, int code, int a3, int a4);
};
MATCH_FUNC(0x4F2580)
int S4F2580::Notify_4F2580(C_vt621F6C* who, int code, int a3, int a4)
{
    if (who && ((who == field_7e8 && code == 1) || (who == field_7ec && code == 1)))
    {
        g_6645c4->M_41F5F0();
        return 1;
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}

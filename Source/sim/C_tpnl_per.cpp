#include "C_tpnl_per.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// 0x5AC0F0 — tpnl_per constructor: panel-base ctor 0x4A0270, install the
// 0x62BD70 vtable, store a5 at +0xFC and run the 0x4A0460 panel setup with all
// seven arguments; on failure flag +0xDC, else clear +0xF8. The local base
// carries the panel-base ctor/dtor (0x4A0270/0x4A03B0) for the EH frame.
class B5AC0F0 {
public:
    B5AC0F0();                     // 0x4A0270
    ~B5AC0F0();                    // 0x4A03B0
    int M_4A0460(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
};
class C_tpnl_per_5AC0F0 : public B5AC0F0 {
public:
    C_tpnl_per_5AC0F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    int vptr_00;                   // +0x00 (written as a literal)
    char pad_04[0xdc - 4];
    int field_dc;                  // +0xDC
    char pad_e0[0xf8 - 0xe0];
    int field_f8;                  // +0xF8
    int field_fc;                  // +0xFC
};
MATCH_FUNC(0x5AC0F0)
C_tpnl_per_5AC0F0::C_tpnl_per_5AC0F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    vptr_00 = 0x62BD70;
    field_fc = a5;
    if (M_4A0460(a1, a2, a3, a4, a5, a6, a7) == 0)
        field_dc = 1;
    else
        field_f8 = 0;
}

class Td5ac1b0 {
public:
    void Other_5ac1b0();
};
class Sd5AC190 {
public:
    Sd5AC190* D_5AC190(int flags);
};
MATCH_FUNC(0x5AC190)
Sd5AC190* Sd5AC190::D_5AC190(int flags)
{
    ((Td5ac1b0*)this)->Other_5ac1b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5AC1B0)
void C_tpnl_per::M_5AC1B0()
{
    ((T4A03B0*)this)->Init_4A03B0();
}

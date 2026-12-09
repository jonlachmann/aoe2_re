// C_pnl_msg — class; layout promoted from the TU-local view S4B6C30
// (ui/C_pnl_msg.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"


class C_pnl_msg {
public:
    char pad_00[0x324];
    int field_a;
    int field_b;
    int field_c;
    void M_4B6C30(int a, int b, int c);
    C_pnl_msg* D_4B69A0(int flags);
};

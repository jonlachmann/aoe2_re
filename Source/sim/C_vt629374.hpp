// TRIBE_Action_Transform — vtable class 0x629374. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

#include "sim/TActionView.hpp"

// Unit action 0x629374: the generic action layout (TActView) plus +0x40.
// vtable 0x629374 (was C_vt629374)
class TRIBE_Action_Transform : public RGE_Action {
public:
    int new_type_40;                           // +0x40 owner +0x74 table index
    void SetState_54C850(unsigned char s);   // 0x54C850 slot +0x5C set state
    TRIBE_Action_Transform* D_54C720(int flags);   // 0x54C720 scalar deleting dtor (slot 0)
    char Update_54CAB0();              // 0x54CAB0 vtable slot +0x28 state update
};

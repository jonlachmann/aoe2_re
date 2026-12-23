// TRIBE_Action_Pickup — unit action, vtable 0x628C60 (dtor 0x547220), code 0x84.
// Base: the unit action (sim/TActionView.hpp); +0x30 = target type record;
// shares slot 7 (0x547370) with TRIBE_Action_Deposit.
#pragma once

#include "Function.hpp"
#include "sim/TActionView.hpp"

// vtable 0x628C60 (was C_vt628C60)
class TRIBE_Action_Pickup : public RGE_Action {
public:
    TRIBE_Action_Pickup* D_547220(int flags);   // 0x547220 scalar deleting dtor (slot 0)
    void SetState_547380(unsigned char s);       // slot +0x5C
    unsigned char Update_547470();               // slot +0x28
    PTRINT Get_5477D0();
    int Work_5477E0(RGE_Action_Object* t, float x, float y, float z);   // slots +0x30/+0x34
};

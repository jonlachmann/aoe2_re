// TRIBE_Action_Gen_Wonder_Victory — vtable class 0x629458 (skeleton: Source/skeleton/sim/
// C_vt629458_629458.h holds all slots and lifted methods).
// This TU carries the single byte-verified slot dispatch (0x54CF90).
#pragma once

#include "Function.hpp"

#include "sim/TActionView.hpp"

// Unit action 0x629458 (code 0x78, monument hold countdown): the generic
// action layout (TActView, +0x2C countdown) plus its own +0x40..+0x45.
// vtable 0x629458 (was C_vt629458)
class TRIBE_Action_Gen_Wonder_Victory : public RGE_Action {
public:
    float countdown_40;                    // +0x40 countdown start (default 2000)
    unsigned char warned_1000_44;            // +0x44 1000 warning sent
    unsigned char warned_500_45;            // +0x45 500 warning sent

    void SetState_54CFB0(unsigned char st);   // 0x54CFB0 slot +0x5C
    char Update_54D120();                     // 0x54D120 update
    void Activate_54CF90(unsigned char v);
    TRIBE_Action_Gen_Wonder_Victory* D_54CD10(int flags);   // 0x54CD10 scalar deleting dtor
};

// TRIBE_Action_Unpack_Attack — vtable class 0x629294 (skeleton: Source/skeleton/sim/
// C_vt629294_629294.h holds all slots and lifted methods).
// This TU carries the single byte-verified slot dispatch (0x54C1F0).
#pragma once

#include "Function.hpp"

#include "sim/TActionView.hpp"

// Unit action 0x629294 (code 0x7D): the generic action layout (TActView,
// slot +0x5C = set state) plus its own +0x40..+0x48.
// vtable 0x629294 (was C_vt629294)
class TRIBE_Action_Unpack_Attack : public RGE_Action {
public:
    int f40;                      // +0x40
    unsigned char b44;            // +0x44
    char pad_45[3];
    float range_48;               // +0x48 move range

    void Save_54C1A0(int file);   // 0x54C1A0 slot +0x14 save
    void SetState_54C210(unsigned char s);   // 0x54C210 slot +0x5C set state
    unsigned char Update_54C3D0();           // 0x54C3D0 update
    void Activate_54C1F0(unsigned char v);
    TRIBE_Action_Unpack_Attack* D_54C040(int flags);   // 0x54C040 scalar deleting dtor
};

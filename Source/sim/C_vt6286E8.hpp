// TRIBE_Action_Loot — 24-slot unit action (vtable 0x6286E8, code 0x7A, dtor
// 0x5412C0): base action 0x409600/0x4095A0 (sim/TActionView.hpp), +0x30 type,
// +0x40 target object id.
#pragma once

#include "Function.hpp"
#include "sim/TActionView.hpp"

// vtable 0x6286E8 (was C_vt6286E8)
class TRIBE_Action_Loot : public RGE_Action {
public:
    int target_id_40;             // +0x40 worked object id

    TRIBE_Action_Loot* D_5412C0(int flags);   // 0x5412C0 scalar deleting dtor (slot 0)
    void Activate_541440(char a);                       // slot +0x1C
    void SetState_5415A0(unsigned char s);       // slot +0x5C
    char Update_541A80();                        // slot +0x28
    int Task_542660();
    int Idle_542680();
    void Release_5429A0(int all);
};

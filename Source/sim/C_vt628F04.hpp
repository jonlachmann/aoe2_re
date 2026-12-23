// TRIBE_Action_Repair — vtable class 0x628F04 (skeleton: Source/skeleton/sim/
// C_vt628F04_628F04.h holds all slots and lifted methods).
// Base: the unit action (0x61D2C0 layout, sim/TActionView.hpp); code 0x6A.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/TActionView.hpp"

struct T628F04Res {               // the worked resource (+0x194 user count)
    char pad_00[PAD(0x194, 552)];
    unsigned char users_194;      // +0x194
};

// vtable 0x628F04 (was C_vt628F04)
class TRIBE_Action_Repair : public RGE_Action {
public:
    unsigned char b40;            // +0x40 dock spot claim (target +0x134)
    char pad_41[0x3];
    int counted_user_44;                      // +0x44 1: counted in the resource's users

    TRIBE_Action_Repair* D_548620(int flags);   // 0x548620 scalar deleting dtor
    TRIBE_Action_Repair* Init_5486D0(PTRINT a1, PTRINT a2, float x, float y, float z);
    int Load_548790(int file, PTRINT unit);
    void Save_548810(PTRINT a1);
    void Activate_548840(unsigned char v);
    void SetState_548870(unsigned char s);       // slot +0x5C
    char Update_548BC0();                        // slot +0x28
    int MoveTo_548FF0(RGE_Action_Object* t, float x, float y, float z);
    int Work_549030(RGE_Action_Object* t, float x, float y, float z);
    void Aim_5490C0();
    void SetTarget_549260(RGE_Action_Object* t);          // slot +0x54
    T628F04Res* Res_53E790();                    // 0x53E790 (TRIBE_Action_Build helper)
    void M_409AD0(RGE_Action_Object* t);                  // base action set target
};

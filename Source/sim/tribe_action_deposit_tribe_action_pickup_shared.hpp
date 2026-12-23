// tribe_action_deposit_tribe_action_pickup_shared.hpp: TU-local records the files sim/tribe_action_deposit.cpp, sim/tribe_action_pickup.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

#ifndef MATCHED_NATIVE
class T5461F0Action {
public:
    T5461F0Action(int file, PTRINT unit, int a3);
    T5461F0Action(PTRINT unit, int a2);
    ~T5461F0Action();
    virtual void V0();
    void Hook_409AD0(PTRINT target);
    short code_04;                // +0x04
    short pad_06;
    RGE_Static_Object* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    PTRINT type_30;                  // +0x30
};
#endif

#ifndef MATCHED_NATIVE
// 0x546350 — dtor: stop the unit's work sound (unit slot +0x170), then the
// base action dtor 0x409630.
class C_vt628A9C_546350 : public T5461F0Action {
public:
    ~C_vt628A9C_546350();
};
#endif

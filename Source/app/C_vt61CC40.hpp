// RGE_Action_Missile — vtable class 0x61CC40. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

// Projectile action (type 8): +0x08 the projectile unit (RGE_Missile_Object), +0x10 its
// target, +0x14 the firing unit. The object views are defined in C_vt61CC40.cpp.
class CC40Obj;
struct CC40HitList;

#include "app/C_vt61D2C0.hpp"   // folded: C_vt61CC40_Base
// vtable 0x61CC40 (was C_vt61CC40)
class RGE_Action_Missile : public RGE_Action {
public:
    void M_406670(bool a1);                                    // +0x1C (slot 7)   // slot body (the slot is the base's)
    char Update_406B70();                                      // +0x28 (slot 10)   // slot body (the slot is the base's)

    float dir_x_40;               // +0x40 direction x
    float dir_y_44;               // +0x44 direction y
    float dir_z_48;               // +0x48 direction z
    float vertical_speed_4c;               // +0x4C vertical speed
    float gravity_50;               // +0x50 gravity
    float remaining_dist_54;               // +0x54 remaining distance
    unsigned char mode_58;        // +0x58 hit mode (0 target only, 1 area, 2 any)
    char pad_59[3];
    CC40HitList* hits_5c;         // +0x5C objects already hit
    RGE_Action_Missile* D_406530(int flags);   // 0x406530 scalar deleting dtor (slot 0)
    void M_407300(void* a1);
    void GetAim_4066B0(float* x, float* y, float* z);   // 0x4066B0 aim point (stored point + scatter)
};

// C_vt61CC40 — vtable class 0x61CC40. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

// Projectile action (type 8): +0x08 the projectile unit (C_vt621518), +0x10 its
// target, +0x14 the firing unit. The object views are defined in C_vt61CC40.cpp.
class CC40Obj;
struct CC40HitList;

class C_vt61CC40 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void M_406670(bool a1);                                    // +0x1C (slot 7)
    virtual void v08(); virtual void v09();
    virtual char Update_406B70();                                      // +0x28 (slot 10)
    virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void SetTarget_54(CC40Obj* o);                             // +0x54 (0x409AD0)
    virtual void SetTarget2_58(CC40Obj* o);                            // +0x58 (0x409B50)
    virtual void SetState_5C(int s);                                   // +0x5C (0x406830)

    short type_04;                // +0x04
    char pad_06[2];
    CC40Obj* unit_08;             // +0x08 projectile
    unsigned char state_0c;       // +0x0C 1 = done, 4 = flying
    char pad_0d[3];
    CC40Obj* target_10;           // +0x10
    CC40Obj* attacker_14;         // +0x14
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    float field_20;               // +0x20
    float field_24;               // +0x24
    float field_28;               // +0x28
    float dist_2c;                // +0x2C distance flown
    char pad_30[0x40 - 0x30];
    float field_40;               // +0x40 direction x
    float field_44;               // +0x44 direction y
    float field_48;               // +0x48 direction z
    float field_4c;               // +0x4C vertical speed
    float field_50;               // +0x50 gravity
    float field_54;               // +0x54 remaining distance
    unsigned char mode_58;        // +0x58 hit mode (0 target only, 1 area, 2 any)
    char pad_59[3];
    CC40HitList* hits_5c;         // +0x5C objects already hit
    C_vt61CC40* D_406530(int flags);   // 0x406530 scalar deleting dtor (slot 0)
    void M_407300(void* a1);
    void GetAim_4066B0(float* x, float* y, float* z);   // 0x4066B0 aim point (stored point + scatter)
};

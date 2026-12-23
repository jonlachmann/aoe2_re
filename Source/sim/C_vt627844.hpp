// TRIBE_Combat_Object — vtable class 0x627844 (tribe combat object). Owner header created
// by the S7 structure pass. Ctor 0x532CD0 calls the RGE_Combat_Object base ctor 0x434740
// and stores this vtable; object size 0x1AC. TRIBE_Building_Object (0x627428, ctors
// 0x52C930/0x52CB90 call 0x532CD0) derives from it.
// Chain: RGE_Static_Object (static, 0xA4) -> [0x61DA40 animated, 0x621A28 moving] ->
// RGE_Action_Object (action, 0x138) -> [0x61E328 combat, 0x170] -> TRIBE_Combat_Object (0x1AC).
// The bracketed levels have no header in the chain yet; their fields live in the
// next class down (0x138..0x16F of the combat object are declared here).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "app/C_vt61CE24.hpp"

class T5336C0Master;
class RGE_Player;
class RGE_Active_Sprite_List;
class T5336C0Check4175B0;
class T5336C0Check4060A0;

struct Spr627428 { char pad_00[5]; unsigned char color_5; };

// engine: TRIBE_Combat_Object (type 70)
// vtable 0x627844 (was C_vt627844)
class TRIBE_Combat_Object : public RGE_Action_Object {
public:
    // Virtual slots this level introduces (Scripts/types/vslots.py --apply; docs/unit_vtable.md)
    virtual bool Area_434CB0(float, float, float, PTRINT, TRIBE_Combat_Object*, TRIBE_Combat_Object*); // +0x330 61E328 434CB0 627844 536730
    virtual char Fire_334(float, float, float, RGE_Static_Object*);                             // +0x334 61E328 435170 627844 534770 (Fire_435170: name clashes with a non-virtual body)
    virtual bool LaunchProjectile_338(RGE_Static_Object*, RGE_Static_Object*);                                     // +0x338 61E328 434FB0 627844 534940
    virtual bool HitTarget_33C(TRIBE_Combat_Object*, PTRINT, float, float, float, float);               // +0x33C 61E328 4354E0 627844 534E10
    virtual void Attack_435840(short *, short *);                                // +0x340 61E328 435840 627844 534FB0
    virtual void Armor_435900(short *, short *);                                 // +0x344 61E328 435900
    virtual void Range_348(int *, int *);                                         // +0x348 61E328 4359B0
    virtual void Reload_34C(int *, int *);                                         // +0x34C 61E328 4359E0
    virtual int InRange_350(int, int *);                                            // +0x350 61E328 436BE0
    virtual int Init_354(int, int, int, int, int);                               // +0x354 61E328 434970 621518 487A50 (Init_434970: name clashes with a non-virtual body)
    virtual void Delete_358();                                                     // +0x358 627844 533FC0 627428 52F300 (Delete_52F300)
    virtual void PierceArmor_35C(short *, short *);                                     // +0x35C 627844 535020
    virtual void UpdateFacet_360();                                                     // +0x360 627844 537150 627428 530AC0
    virtual int Scan_364(TRIBE_Combat_Object*, int, int, float, float, float, float, void*, TRIBE_Combat_Object*, float *, int *); // +0x364 627844 5362A0 (Scan_5362A0: name clashes with a non-virtual body)
    virtual int LineOfSight_368(TRIBE_Combat_Object*);                                           // +0x368 627844 536450 (LineOfSight_536450: name clashes with a non-virtual body)
    virtual int ActionProgress_36C(short *, short *, short *, PTRINT, int);                   // +0x36C 627844 537B60 627428 52F700
    virtual char Repair_370(float, void*, int);                                    // +0x370 627844 536BE0 627428 52DC20 (Repair_536BE0: name clashes with a non-virtual body)
    virtual void MakeAI_374();                                                     // +0x374 627844 535EE0 (MakeAI_535EE0: name clashes with a non-virtual body)
    virtual int Setup_378(int, int, int, int, int);                               // +0x378 627844 532FB0 (Setup_532FB0: name clashes with a non-virtual body)
    struct Spr627428* sprites_138[9]; // +0x138 attached sprites
    char pad_15c[0x160 - 0x15c];
    char field_160;               // +0x160
    char field_161;               // +0x161
    char pad_162[0x164 - 0x162];
    int field_164;                // +0x164 (0x434FB0)
    float reload_timer_168;              // +0x168
    char field_16C;               // +0x16C
    char pad_16D[3];
    union {
        short carried_170[6];       // +0x170 carried resource ids (0x5336C0 decays them)
        float carried_170f[3];      //       cleared as three floats by 0x532FB0
    };
    short decayTimer_17C;              // +0x17C decay timer
    char pad_17E[2];
    PTRINT field_180;                // +0x180
    char field_184;               // +0x184
    char pad_185[3];
    int id_188;                // +0x188
    float field_18C;              // +0x18C
    float field_190;              // +0x190
    char field_194;               // +0x194
    char own_master_195;               // +0x195
    char pad_196[2];
    float total_projectiles_198;              // +0x198 work rate (0x533A00 fadd/fstp, 0x533A30 fmul/fstp, 0x531740 fld)
    char field_19C;               // +0x19C
    char overlayShown_19D;               // +0x19D sprite overlay shown (0x5336C0)
    char pad_19E[2];
    int converters_1A0;                // +0x1A0
    char deleted_1A4;               // +0x1A4
    char pad_1A5[3];
    float regenCarry_1A8;          // +0x1A8 regeneration carry (0x5336C0; the 0x627428 bodies clear / save it as 4 bytes)

    unsigned char M_435AD0();     // 0x435AD0 RGE_Combat_Object slot +0x24 update (base call)
    void ResetReload_435830();              // 0x435830 RGE_Combat_Object (combat level): copies a float field
    unsigned char Update_5336C0();   // 0x5336C0 slot +0x24 update
    TRIBE_Combat_Object* D_532DC0(int flags);   // 0x532DC0 scalar deleting dtor (slot 0)
};

// TribePreyUnitAIModule — AI expert-family class (vtable 0x629E10): a unit AI (base
// vtable 0x61D890, app/C_vt61D890.hpp) whose slots 53/54 are
// overridden here. VC6-only view of the AI object; the unit at +0x04 is the
// authoritative RGE_Action_Object.
#include "C_vt629E10.hpp"
#include "C_cluster_411D20.hpp"
#include "app/C_vt61CE24.hpp"

// 0x583F60 — cdecl predicate on an object's master class word (+0x08 -> +0x16):
// true for classes 0x15, 2, 0x14, 0x16, 0x35 (caller: 0x587A20).
MATCH_FUNC(0x583F60)
int IsClass_583F60(char* p)
{
    short id = *(short*)(*(char**)(p + 8) + 0x16);
    if (id == 0x15 || id == 2 || id == 0x14 || id == 0x16 || id == 0x35)
        return 1;
    return 0;
}

#ifndef MATCHED_NATIVE
#include "ui/C_vt621200.hpp"   // folded: T584300Type, T583FA0Type
class C_vt629E10_583FA0 : public C_cluster_411D20 {
public:
    C_vt629E10_583FA0(RGE_Action_Object* unit, int b);
    virtual void vslot_00();
    float home_y_1a4;    // +0x1A4 (f1a0 holds x)
    float home_z_1a8;    // +0x1A8
};

struct S629E10Notify { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };

// 0x584300 — slot 54 (update). Class 0x3B units (not type 0x2C0) that are
// idle with no target and whose owner passes 0x48F970 head for the nearest
// object of kind 0x52 / 0x6D / 0x34 (by the owner's counters at +0xA18 /
// +0xA4E / +0xFB8). Others pick a target through slot +0x3C and step 3x the
// unit's range away from it (slot +0x98); with none, 1 in 7 ticks wander
// back toward the home point (+0x1A0) or jitter around it (slot +0x8C).
// The step-away offset goes through named locals (sx/sy): inline -(a) + u
// folds into fsubr, the original keeps fchs; fadd.
#include "sim/C_vt627094.hpp"   // folded: T584300Found
class T584300Finder {
public:
    RGE_Static_Object* Find_49A920(int kind, float x, float y, int a, int b, int c);
    RGE_Static_Object* Find_49AAD0(int kind, float x, float y, int a, int b, int c);
};
#include "engine-late/C_vt62D238.hpp"   // folded: T584300World
class T584300Owner {
public:
    int F_48F970();
    char pad_00[0x78];
    T584300Finder* finder_78;        // +0x78
    char pad_7c[0x8c - 0x7c];
    RGE_Game_World* world_8c;          // +0x8C
    char pad_90[0xa18 - 0x90];
    short count_a18;                 // +0xA18
    char pad_a1a[0xa4e - 0xa1a];
    short count_a4e;                 // +0xA4E
    char pad_a50[0xfb8 - 0xa50];
    short count_fb8;                 // +0xFB8
};
extern "C" int __cdecl rand_5FCA45();
#endif

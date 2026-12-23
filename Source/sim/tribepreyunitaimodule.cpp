// tribepreyunitaimodule.cpp: TU239 of the original link order (0x583FA0-0x584580), low confidence; name: inferred: core vt:0x629E10 TribePreyUnitAIModule.
// Classes: vt:0x629E10; unit AI for prey animals (role)
// Assembled by Scripts/tu_move.py from Source/sim/C_vt629E10.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt629E10.cpp
// TribePreyUnitAIModule — AI expert-family class (vtable 0x629E10): a unit AI (base
// vtable 0x61D890, app/C_vt61D890.hpp) whose slots 53/54 are
// overridden here. VC6-only view of the AI object; the unit at +0x04 is the
// authoritative RGE_Action_Object.
#include "ptrint.h"
#include "C_vt629E10.hpp"
#include "crt/crt_callees.hpp"
#include "C_cluster_411D20.hpp"
#include "app/C_vt61CE24.hpp"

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
    RGE_Static_Object* Find_49A920(int kind, float x, float y, int a, int b, PTRINT c);
    RGE_Static_Object* Find_49AAD0(int kind, float x, float y, int a, int b, PTRINT c);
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
#endif

#ifndef MATCHED_NATIVE
// 0x583FA0 — TribePreyUnitAIModule constructor: 28-entry type table, 4 s period,
// home point = the unit's position; class 0x3B units get +0x169 = 0.
MATCH_FUNC(0x583FA0)
C_vt629E10_583FA0::C_vt629E10_583FA0(RGE_Action_Object* unit, int b) : C_cluster_411D20((PTRINT)unit, b)
{
    count_164 = 0x1c;
    types_160 = new int[0x1c];
    if (types_160) {
        types_160[0] = 0;
        types_160[1] = 4;
        types_160[2] = 0x1a;
        types_160[3] = 0x18;
        types_160[4] = 6;
        types_160[5] = 0x19;
        types_160[6] = 0x11;
        types_160[7] = 0xa;
        types_160[8] = 0xc;
        types_160[9] = 0x23;
        types_160[10] = 0x17;
        types_160[11] = 0x24;
        types_160[12] = 0x1c;
        types_160[13] = 0x12;
        types_160[14] = 0xd;
        types_160[15] = 0x2c;
        types_160[16] = 0x2e;
        types_160[17] = 0x2b;
        types_160[18] = 0x2d;
        types_160[19] = 0x2f;
        types_160[20] = 0x32;
        types_160[21] = 0x33;
        types_160[22] = 0x36;
        types_160[23] = 0x37;
        types_160[24] = 0x38;
        types_160[25] = 0x39;
        types_160[26] = 0x13;
        types_160[27] = 0x3b;
    }
    period_13c = 0xfa0;
    ResetTimer_416E60();
    *(float*)&f1a0 = unit->world_x_38;
    home_y_1a4 = unit->world_y_alias_3c;
    home_z_1a8 = unit->world_z_40;
    if (unit->master_08->cls_16 == 0x3b)
        f169 = 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5841C0 — slot 53 (notify): 0x1F4 with no count re-arms the timer
// (0x419700) and returns 4, else records the caller, flags the unit
// (slot +0x108) and re-runs slot +0xA0, returning 3; 0x20F returns 2; the
// rest go to the base handler 0x417A40.
MATCH_FUNC(0x5841C0)
int TribePreyUnitAIModule::Notify_5841C0(S629E10Notify* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1f4:
        if (n->p2_10 <= 0) {
            F_419700(t);
            return 4;
        }
        AddUnique(n->caller_0);
        unit_04->SetByte_52BC90(1);
        V_A0(1, -1);
        return 3;
    case 0x20f:
        return 2;
    }
    return Notify_417A40(n, t);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x584300)
int TribePreyUnitAIModule::Update_584300(int a1)
{
    if (unit_04->master_08->cls_16 == 0x3b) {
        if (unit_04->master_08->id_10 != 0x2c0 && !unit_04->inside_obj_20 && target_28 == -1
            && unit_04->owner_0c->Get_48F970()) {
            T584300Owner* o = (T584300Owner*)unit_04->owner_0c;
            RGE_Static_Object* r;
            if (o->count_a18 > 0)
                r = o->finder_78->Find_49A920(0x52, unit_04->world_x_38, unit_04->world_y_alias_3c, 1, 2, 0);
            else if (o->count_a4e > 0)
                r = o->finder_78->Find_49A920(0x6d, unit_04->world_x_38, unit_04->world_y_alias_3c, 1, 2, 0);
            else if (o->count_fb8 > 0)
                r = o->finder_78->Find_49AAD0(0x34, unit_04->world_x_38, unit_04->world_y_alias_3c, 1, 2, 0);
            else
                return 5;
            if (r)
                unit_04->Order_408370(r, r->world_x_38, r->world_y_3c, r->world_z_40, 0, 3);
        }
    } else {
        int id = V_3C(-1, -1, -1, -1, -1, 0);
        if (id != -1) {
            RGE_Static_Object* obj = unit_04->owner_0c->world_8c->GetObject_5EA420(id);
            if (obj) {
                float r = (float)unit_04->GetSpeed_48E2D0() * 3.0f;
                float dx = obj->world_x_38 - unit_04->world_x_38;
                float dy = obj->world_y_3c - unit_04->world_y_alias_3c;
                float len = (float)sqrt(dy * dy + dx * dx);
                float sx = -(dx / len * r);   // a named step keeps fchs; fadd
                float sy = -(dy / len * r);
                V_98(sx + unit_04->world_x_38, sy + unit_04->world_y_alias_3c, unit_04->world_z_40, 1);
                return 6;
            }
        } else if (rand_5FCA45() % 7 == 0) {
            float hx = home_x_1a0;
            float hy = home_y_1a4;
            float dx = unit_04->world_x_38 - hx;
            float dy = unit_04->world_y_alias_3c - hy;
            if ((float)sqrt(dy * dy + dx * dx) > 2.0f) {
                V_8C(hx, hy, unit_04->world_z_40, 0.5f, 1, 1);
                return 6;
            }
            int rx = rand_5FCA45() % 6 - 3;
            int ry = rand_5FCA45() % 6 - 3;
            V_8C(rx + unit_04->world_x_38, ry + unit_04->world_y_alias_3c, unit_04->world_z_40, 0.5f, 1, 1);
            return 6;
        }
    }
    return 5;
}
#endif

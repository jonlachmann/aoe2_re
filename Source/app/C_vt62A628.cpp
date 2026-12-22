#include "C_vt62A628.hpp"
#include "C_vt61D890.hpp"

// 0x416D20 / 0x416D50 — unit-AI (UnitAIModule) target snapshot/reset and set.
MATCH_FUNC(0x416D20)
void UnitAIModule::F_416D20()
{
    if (target_34 == -1)
        return;
    prevTarget_58 = target_34;
    prevTargetType_5C = targetType_38;
    target_34 = -1;
    targetType_38 = -1;
    tx_3c = -1.0f;
    ty_40 = -1.0f;
    tz_44 = -1.0f;
}

// Snapshot the current target, then aim at object `id` at (x, y, z); the
// +0x38 slot takes the object's master type word when it exists.
MATCH_FUNC(0x416D50)
void UnitAIModule::F_416D50(int id, float x, float y, float z)
{
    prevTarget_58 = target_34;
    prevTargetType_5C = targetType_38;
    target_34 = id;
    tx_3c = x;
    ty_40 = y;
    tz_44 = z;
    RGE_Action_Object* o = ((RGE_Static_Object*)unit_04)->owner_0c->world_8c->GetObject_5EA420(id);
    if (o != 0)
        targetType_38 = o->master_08->cls_16;
}
#include "../sim/C_cluster_411D20.hpp"
#include "../sim/S62AExpert.hpp"
#include "C_vt61D890.hpp"

// C_vt62A628 — AI expert-family class (vtable 0x62A628, base C_cluster_411D20).

#ifndef MATCHED_NATIVE
// VC6-only vtable view of the +0x04 unit object: slot +0x4C takes one
// pointer. (The native build omits these slot bodies like the ctor.)
#include "app/C_vt61CE24.hpp"   // folded: SGHit_4E43A0, VtU588830

class C_vt62A628_588330 : public C_cluster_411D20 {
public:
    C_vt62A628_588330(int a, int b);
    virtual void vslot_00();
    virtual void vslot_1();
    virtual void vslot_2();
    virtual void vslot_3();
    virtual void vslot_4();
    virtual void vslot_5();
    virtual void vslot_6();
    virtual void V_1C(S62ANote* n);      // slot +0x1C
    virtual void vslot_8();
    virtual void vslot_9();
    virtual void vslot_10();
    virtual void vslot_11();
    virtual void vslot_12();
    virtual void vslot_13();
    virtual void vslot_14();
    virtual int vslot_3C(int a, int b, int c, int d, int e, int* f);   // slot +0x3C
    virtual void vslot_16();
    virtual void vslot_17();
    virtual void vslot_18();
    virtual void vslot_19();
    virtual void vslot_20();
    virtual int vslot_54(int a);         // slot +0x54
    virtual void vslot_22();
    virtual void vslot_23();
    virtual void vslot_24();
    virtual void vslot_25();
    virtual void vslot_26();
    virtual void vslot_27();
    virtual void vslot_28();
    virtual void vslot_29();
    virtual void vslot_30();
    virtual void vslot_31();
    virtual void vslot_32();
    virtual void vslot_33();
    virtual void vslot_34();
    virtual void vslot_35();
    virtual void vslot_36();
    virtual void vslot_37();
    virtual void vslot_38();
    virtual void vslot_39();
    virtual void vslot_40();
    virtual void vslot_41();
    virtual void vslot_42();
    virtual void vslot_43();
    virtual void vslot_44();
    virtual void vslot_45();
    virtual void vslot_46();
    virtual void vslot_47();
    virtual void vslot_48();
    virtual void vslot_49();
    virtual void vslot_50();
    virtual void vslot_51();
    virtual void vslot_52();
    virtual void vslot_53();
    virtual int M_588830(int a1);        // slot +0xD8 (body: C_vt62A628::M_588830)
    virtual int M_588890();              // slot +0xDC (body: C_vt62A628::M_588890)
    int Notify_588560(S62ANote* n, unsigned long t);   // slot 53
};

// 0x4174A0 — method_001: store the stance byte and the unit's x/y as the
// +0x16C/+0x170 floats, then on stance 3 with either of the two town
// coordinates call slot +0x54(1) and reset the snapshot.
MATCH_FUNC(0x4174A0)
void UnitAIModule::SetStance_4174A0(char a1)
{
    stance_169 = a1;
    RGE_Action_Object* u = unit_04;
    hx_16c = u->world_x_38;
    hy_170 = u->world_y_3c;
    if (a1 == 3 && (order_28 == 0x2bc || action_30 == 0x258)) {
        V_54(1);
        F_416D20();
    }
}

#endif

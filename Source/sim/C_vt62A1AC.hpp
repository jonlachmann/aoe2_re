// TribeMonkUnitAIModule — vtable class 0x62A1AC (skeleton: Source/skeleton/sim/
// C_vt62A1AC_62A1AC.h). This TU carries the 31-byte tag predicate 0x586070.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class Unit62A1AC;   // sim/C_vt62A1AC.cpp
class RGE_Static_Object;   // sim/C_vt62A1AC.cpp
struct S62A1ACNotify { char pad_00[8]; int type_8; };
#include "ui/C_vt621200.hpp"   // folded: S62A1ACType
struct S62A1ACObj {
    char pad_00[PAD(4, 8)];
    int id_4;                     // +0x04
    RGE_Master_Static_Object* type_8;          // +0x08
    char pad_0c[PAD(0x38 - 0xc, 72)];
    float x_38, y_3c;             // +0x38
    char pad_40[0x48 - 0x40];
    unsigned char state_48;       // +0x48
};

// vtable 0x62A1AC (was C_vt62A1AC)
class TribeMonkUnitAIModule {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void V_1C(struct S62A1ACNotify* n);   // +0x1C
    virtual void V_20(float x, float y, int f);   // +0x20
    virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38();
    virtual int V_3C(int a, int b, int c, int d, int e, int* f);   // +0x3C
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void V_54(int a);   // +0x54
    virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64();
    virtual int V_68(int id, int a2);         // +0x68
    virtual int V_6C(int id, int a2);         // +0x6C
    virtual void v70(); virtual void v74(); virtual void v78();
    virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88();
    virtual void v8c();
    virtual int V_90(int id, float r, int a);   // +0x90 (ret 0xC)
    virtual void v94();
    virtual int V_98(float x, float y, float z, int a);   // +0x98
    virtual void v9c(); virtual void va0();
    virtual void va4(); virtual void va8(); virtual void vac(); virtual void vb0();
    virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual int V_C0(int id, int a);          // +0xC0
    virtual void vc4(); virtual void vc8(); virtual void vcc(); virtual void vd0();
    virtual void vd4(); virtual void vd8(); virtual void vdc(); virtual void ve0();
    virtual int V_E4(int a, float* r);        // +0xE4
    virtual int V_E8(float* a);                 // +0xE8

    Unit62A1AC* unit_04;          // +0x04
    char pad_08[PAD(0x28 - 8, 40)];
    int task_28;                  // +0x28
    char pad_2c[4];
    int task_30;                  // +0x30
    int f34;                      // +0x34
    char pad_38[4];
    float tx_3c, ty_40, tz_44;      // +0x3C target point (UnitAIModule base; x87 in 0x4153F0)
    float range_48;                 // +0x48 (2.0f in the base ctor 0x411D20)
    char pad_4c[PAD(0x9c - 0x4c, 92)];
    int* arr_9c;                    // +0x9C ids seen (UnitAIModule base)
    char pad_a0[PAD(0x160 - 0xa0, 192)];
    int* cols_160;                  // +0x160
    char pad_164[0x16c - 0x164];
    float hx_16c, hy_170;           // +0x16C home point (UnitAIModule base; x87)
    float timer_174;                // +0x174
    char pad_178[0x180 - 0x178];
    void* path_180;                 // +0x180 (UnitAIModule TPtList_4A6E60*)
    char pad_184[0x19c - 0x184];
    void* events_19C;               // +0x19C (UnitAIModule S413Ent*); sizeof 0x1A0: new(0x1A0) before the ctor in the 0x535EE0 unit-AI factory

    int Order_586000(int id, int a2);
    int Handles_586300(RGE_Static_Object* o);
    int Repair_586330(int a, float* r);   // slot 57 (+0xE4)
    int Update_5869D0();
    int Order_418930();
    int M_586070(int v);
    int Accepts_586090(int id, int force);   // slot 48 (+0xC0)
    int Keeps_588C00(int cls);      // slot 20
    int Notify_5866B0(S62A1ACNotify* n, unsigned long t);   // slot 53
    int Notify_417A40(S62A1ACNotify* n, unsigned long t);   // base slot 53
    void Reset_416D20();
    struct S62A1ACObj* Lookup_419790(int id);
    char M_416E20(PTRINT a1, int x, int y);
    int Best_586570(float* out);          // slot 58
    int Update_586820(int a);             // slot 54
    int Base_418880(int a);
};

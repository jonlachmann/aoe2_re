// RGE_Master_Animated_Object — vtable class 0x620D6C. type-20 master object record (DAT unit-type chain;
// formerly the TU-local view TMasterAnimObj in ui/C_cluster_473C10.cpp). Base =
// type 10 (S4781E0, vtable 0x621200: the type-20 ctors 0x474790/0x474840 run the
// type-10 ctors 0x477DA0/0x477DF0 first); derived: 0x620F40 (type 25), 0x621110
// (type 30).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

#include "ui/C_vt621200.hpp"

class TMasterActList;   // ui/C_cluster_473C10.cpp

// Slot view of the type-20.. vtables (the layout has no real vptr: it would
// shift every field natively). +0x50 recomputes the type-30 ranges, +0x64
// makes the type-40 action list.
class C_vt620D6C_VT {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void InitTurning_50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual TMasterActList* MakeActList_64();
};

// Type 20 (vtable 0x620D6C), size 0xC8: the type-10 record plus one float.
// engine: RGE_Master_Animated_Object (type 20: one float, speed = attribute 5)
// vtable 0x620D6C (was C_vt620D6C)
class RGE_Master_Animated_Object : public RGE_Master_Static_Object {
public:
    union {
        float speed;          // +0xc4
        float speed_C4;
    };

    int Copy_4749B0(RGE_Master_Animated_Object* src);
    int Load_4749E0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3);
    int Read_474A20(void* f, PTRINT a2, PTRINT a3, int a4);
    int Load_474A70(int fd, void** tbl, PTRINT a3, PTRINT a4);
    RGE_Master_Animated_Object* Clone_474B90();
    void Add_474C50(float v, unsigned char attr);
    void Mul_474C80(float v, unsigned char attr);
    void Update_474C00(RGE_Master_Animated_Object* src);
    void Set_474C20(float v, unsigned char attr);
    void Dtor_474AB0();
    RGE_Master_Animated_Object* D_474820(int flags);
    void* Make_474AC0(struct S4778C0Arg* arg, float x, float y, float z);   // +0x1C make
};

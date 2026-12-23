// RGE_Master_Doppelganger_Object — vtable class 0x620F40. type-25 master object record (formerly the
// TU-local view TMasterDoppObj in ui/C_cluster_473C10.cpp): the type-20 record with
// byte +0x6d forced to 3.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt620D6C.hpp"


// engine: RGE_Master_Doppelganger_Object (type 25)
// vtable 0x620F40 (was C_vt620F40)
class RGE_Master_Doppelganger_Object : public RGE_Master_Animated_Object {
public:
    void* Clone_476A90();
    void* Make_4769B0(void* world, float x, float y, float a5, void* t);
    int Copy_4768E0(RGE_Master_Doppelganger_Object* src);
    int Load_476900(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3);
    int Read_476930(void* f, PTRINT a2, PTRINT a3, int a4);
    int Load_476970(int fd, void** tbl, PTRINT a3, PTRINT a4);
    void Dtor_4769A0();
    void Update_476B00(PTRINT a1);
    void Save_476B10(int a1);
    void SaveAll_476B20(int a1);
    RGE_Master_Doppelganger_Object* D_476750(int flags);
};

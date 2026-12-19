// C_vt620F40 — vtable class 0x620F40. type-25 master object record (formerly the
// TU-local view TMasterDoppObj in ui/C_cluster_473C10.cpp): the type-20 record with
// byte +0x6d forced to 3.
#pragma once

#include "Function.hpp"
#include "ui/C_vt620D6C.hpp"


// engine: RGE_Master_Doppelganger_Object (type 25)
class C_vt620F40 : public C_vt620D6C {
public:
    void* Clone_476A90();
    void* Make_4769B0(void* world, float x, float y, int a5, void* t);
    int Copy_4768E0(C_vt620F40* src);
    int Load_476900(int fd, C_cluster_525610** tbl2, C_cluster_51FB60** tbl3);
    int Read_476930(void* f, int a2, int a3, int a4);
    int Load_476970(int fd, void** tbl, int a3, int a4);
    void Dtor_4769A0();
    void Update_476B00(int a1);
    void Save_476B10(int a1);
    void SaveAll_476B20(int a1);
    C_vt620F40* D_476750(int flags);
};

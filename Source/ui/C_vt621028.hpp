// RGE_Master_Missile_Object — vtable class 0x621028: the type-60 (missile) master object record
// (formerly the TU-local view TMasterMissileObj in ui/C_cluster_473C10.cpp). Base =
// type 50 (RGE_Master_Combat_Object). Ctors: copy 0x476B30, load 0x476BB0, text-read 0x476C20,
// table-load 0x476CA0 (views in the cluster TU); size 0x178 (0x477040).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt620E50.hpp"

// engine: RGE_Master_Missile_Object (type 60; text format 0x652df4, attribute 19 = smart mode)
// vtable 0x621028 (was C_vt621028)
class RGE_Master_Missile_Object : public RGE_Master_Combat_Object {
public:
    char projectile_type_16c;              // +0x16c
    char smart_mode_16d;              // +0x16d
    char drop_anim_mode_16e;              // +0x16e
    char penetration_mode_16f;              // +0x16f
    char area_effect_170;              // +0x170
    char pad171[3];
    float projectile_arc_174;               // +0x174

    RGE_Master_Missile_Object* D_476B90(int flags);
    int Copy_476D20(RGE_Master_Missile_Object* src);
    int Load_476D90(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3);
    int Read_476E20(void* f, PTRINT a2, PTRINT a3, int a4);
    int Load_476EC0(int fd, void** tbl, PTRINT a3, PTRINT a4);
    void Dtor_476F60();
    void* Make_476F70(S4778C0Arg* arg, float x, float y, float z);   // +0x1C make
    RGE_Master_Missile_Object* Clone_477040();
    void Update_4770B0(RGE_Master_Missile_Object* src);
    void Set_477110(float v, int id);
    void Add_477140(float v, int id);
    void Mul_477170(float v, int id);
    void Write_4771A0(int a1);
    void Save_4771D0(int fd);
};

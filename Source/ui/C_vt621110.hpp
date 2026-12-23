// RGE_Master_Moving_Object — vtable class 0x621110 (type 30). Derived 0x620C7C (RGE_Master_Action_Object)
// overrides the early slots and appends +0x64. No real vptr (the type-10 base
// keeps the guest vptr as a raw field, so native offsets match).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "guest_ptr.hpp"
#include "ui/C_vt620D6C.hpp"

struct S47A080Obj;
struct S47A080Player;
class RGE_Master_Moving_Object;
// World argument of the master-object make slots (+0x1C, 0x4742C0..0x4778C0):
// its +0x8C object pool hands out recycled objects by type (0x5EA880).
class T5EA880 {
public:
    void* GetFree_5EA880(char type);
};
struct S4778C0Arg {
    char pad_00[0x8c];
    T5EA880* pool_8c;            // +0x8C
};
// A recycled object: slot +0x04 re-initialises it.
class T4778C0Ret {
public:
    virtual void v00();
    virtual void V_4(void* owner, S4778C0Arg* arg, float x, float y, float z); // +0x04
};
struct S47ADB0Arg;
struct S47A930Arg;
class RGE_Sound;
#include "sim/C_cluster_525610.hpp"   // folded: S4779C8

// Type 30 (moving) master object record (vtable 0x621110), size 0xF8 (0x477AE0
// clones 0xF8 bytes); formerly also the TU-local view TMasterMovingObj in
// ui/C_cluster_473C10.cpp. Base = type 20 (the ctors 0x477240/0x4772F0 run the
// type-20 ctors first); derived = type 40 (RGE_Master_Action_Object).
// engine: RGE_Master_Moving_Object (type 30; fields in DAT order, text format 0x652e0c)
// vtable 0x621110 (was C_vt621110)
class RGE_Master_Moving_Object : public RGE_Master_Animated_Object {
public:
    GPTR(RGE_Sprite) walk_graphic_C8;       // +0xC8
    GPTR(RGE_Sprite) run_graphic_CC;       // +0xCC
    float turn_speed_D0;               // +0xD0 ('%f' in the text dump)
    char old_size_class_D4;                // +0xD4
    char pad_D5;
    short trail_unit_D6;               // +0xD6
    char trail_options_D8;                // +0xD8
    char pad_D9[3];
    float trail_spacing_DC;               // +0xDC ('%f' in the text dump)
    char old_move_algorithm_E0;                // +0xE0
    char pad_E1[0xE4 - 0xE1];
    float turn_radius_E4;               // +0xE4
    float turn_radius_speed_E8;               // +0xE8
    float max_yaw_moving_EC;               // +0xEC
    float stationary_yaw_time_F0;               // +0xF0
    float max_yaw_stationary_F4;               // +0xF4

    int Copy_4774C0(RGE_Master_Moving_Object* src);
    int Load_477570(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3);
    int Read_4776E0(void* f, PTRINT a2, PTRINT a3, int a4);
    int Load_4777D0(int fd, void** tbl, PTRINT a3, PTRINT a4);
    void Save_477C60(int fd);     // 0x477C60 (body: Sb477C60::M_477C60, ui/C_vt620C7C.cpp)
    float GetTurnRadius_473C70();
    float GetTurnRadiusSpeed_473C80();
    float GetMaxYawMoving_473C90();
    float GetMaxYawStationary_473CA0();
    float GetSpeed_477990(int unused);
    float Get_4779A0(int unused);
    float Get_4779B0(int unused);
    void Update_477B50(RGE_Master_Moving_Object* src);
    void Set_477BD0(float v, char id);
    void Add_477C00(float v, char id);
    void Mul_477C30(float v, char id);
    int SetTurnRadius_477A40(float a, float b);
    char Snap_47A930(float* px, float* py, S47A930Arg* arg, char flag);
    void Save_477C90(int stream);
    void* Make_4778C0(S4778C0Arg* arg, float x, float y, float z);
    void* Clone_477AE0();
    int InitTurning_4779C0();
    void SetStationaryYawTime_477AA0(float v);
    int Damage_47ADB0(S47ADB0Arg* arg);
    char CheckPlacement_47A080(S47A080Player* player, float x, float y, int* out_id,
                               char check_visible, char check_terrain, int unused6,
                               char use_alt_radius, char ignore_height, char check_objects,
                               S47A080Obj* skip, int unused11);
    RGE_Master_Moving_Object* D_4772D0(int flags);   // 0x4772D0 scalar deleting dtor (slot 0)
    void Dtor_4778B0();
    char Footprint_47AAE0(void* tbl, float x, float y, short* a, short* b, short* c, short* d,
                          short* e, short* f, short* g, short* h);   // 0x47AAE0
    void Outline_47AC40(void* area, short sx, short sy, void* pal, int frame, int a6,
                        int outline, unsigned char color);   // 0x47AC40 (slot +0x38)
};

// Own-vtable view for the slot calls (no real vptr in the layout): +0x24
// 0x47A080, +0x28 0x47A930, +0x38 0x47AC40 (placement preview, 0x5D5210).
class C_vt621110_VT {
public:
    virtual void V00(); virtual void Update_04(); virtual void Set_08(); virtual void Add_0C();
    virtual void Mul_10(); virtual void Save_14(); virtual void V18(); virtual void Make_1C();
    virtual void Clone_20();
    virtual char CheckPlacement_24(S47A080Player* player, float x, float y, int* out_id,
                                   char check_visible, char check_terrain, int unused6,
                                   char use_alt_radius, char ignore_height, char check_objects,
                                   S47A080Obj* skip, int unused11);
    virtual char Snap_28(float* px, float* py, S47A930Arg* arg, char flag);
    virtual void Damage_2C(); virtual void V30(); virtual void V34();
    virtual void Outline_38(void* area, short sx, short sy, int color, int a5, int a6, char a7,
                            char a8);
};

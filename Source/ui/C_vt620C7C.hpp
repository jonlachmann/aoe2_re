// RGE_Master_Action_Object — derived vtable class 0x620C7C (base RGE_Master_Moving_Object, 0x621110): the
// type-40 (action) master object record, size 0x11C (0x474390 clones 0x11C
// bytes); formerly also the TU-local view TMasterActionObj in
// ui/C_cluster_473C10.cpp. It overrides slots +0x04/+0x08/+0x0C/+0x10/+0x30/+0x34
// and appends +0x64.
#pragma once
#include "ptrint.h"

#include "C_vt621110.hpp"

// The type-40 action list (vtable 0x62AA3C, made by slot +0x64 0x474260;
// loader 0x58A160): count entries, each an RGE task (sim/S589AF0.hpp).
class RGE_Task;
class TMasterActList {
public:
    GPTR(void) vtbl;        // +0x00
    GPTR(GPTR(RGE_Task)) items; // +0x04
    short count;            // +0x08

    void Dtor_58A150();
    void Load_58A160(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3);
};

// engine: RGE_Master_Action_Object (type 40; fields in DAT order, text format 0x652d88)
// vtable 0x620C7C (was C_vt620C7C)
class RGE_Master_Action_Object : public RGE_Master_Moving_Object {
public:
    GPTR(TMasterActList) actions_F8; // +0xF8 action list (world table +0x18C by id)
    short default_task_FC;               // +0xFC first action entry with +4 set
    char pad_FE[2];
    float search_radius_100;              // +0x100 ('%f' in the text dump)
    float work_rate_104;              // +0x104 ('%f')
    short drop_site_108;              // +0x108
    short drop_site2_10A;              // +0x10A
    char task_swap_group_10C;               // +0x10C
    char pad_10D[3];
    GPTR(RGE_Sound) attack_sound_110; // +0x110 sound manager
    GPTR(RGE_Sound) move_sound_114; // +0x114 sound manager
    char run_pattern_118;               // +0x118
    char pad_119[3];

    int Copy_473E40(RGE_Master_Action_Object* src);
    int Load_473EE0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3);
    int Read_474050(void* f, PTRINT a2, PTRINT a3, int a4);
    int Load_474160(int fd, void** tbl, PTRINT a3, PTRINT a4);
    RGE_Master_Action_Object* Clone_474390();
    RGE_Task* FindAct_474430(int id);
    void Save_4745D0(int fd);
    void Update_474480(RGE_Master_Action_Object* src);
    void Set_474510(float v, char id);
    void Add_474550(float v, int id);
    void Mul_474590(float v, int id);
    void PlayAttackSound_4746F0(PTRINT a1);
    void PlayMoveSound_474740(PTRINT a1);
    void* MakeActList_474260();
    void* Make_4742C0(S4778C0Arg* arg, float x, float y, float z);   // +0x1C make
    PTRINT GetAct_474400(short id);
    RGE_Master_Action_Object* D_473CB0(int flags);   // 0x473CB0 scalar deleting dtor
    void Save_474610(int fd);
};

// 0x47A910 view (body in ui/C_vt620C7C.cpp; also called from ui/C_vt622368.cpp).
class S47A910 {
public:
    void M_47A910(unsigned char v);
};

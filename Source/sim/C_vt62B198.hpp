// TRIBE_Master_Combat_Object — vtable class 0x62B198: the type-70 (creatable) master object
// record of the DAT unit-type chain (see the class comment below).
#pragma once
#include "ptrint.h"
#include "sim/TResourceCost.hpp"

#include "Function.hpp"
#include "ui/C_vt620E50.hpp"

// Shared shapes for the creatable-object-type placement checks
// (0x598B10 here, 0x597230 in TRIBE_Master_Building_Object).
class RGE_Player;
struct SObjType98 {
    char pad0[PAD(4, 8)];
    unsigned char kind_4;   // +0x04 object kind (0x46 creatable, 0x50 building)
    char pad5[PAD(0x10 - 5, 19)];
    short id_10;            // +0x10
    char pad12[0x16 - 0x12];
    short class_16;         // +0x16
    char pad18[PAD(0x34 - 0x18, 48)];
    float rx_34;            // +0x34
    float ry_38;            // +0x38
    float rz_3c;            // +0x3c
    char pad40[PAD(0x53 - 0x40, 35)];
    char f53;               // +0x53
    char pad54[PAD(0xc4 - 0x54, 124)];
    float fc4;              // +0xc4
};
#include "app/C_vt61CE24.hpp"   // folded: SObj98
struct STile98 {            // 28 bytes
    char pad0[0xd];
    unsigned char count_d;  // +0x0d
    char pade[0x14 - 0xe];
    RGE_Action_Object** objs_14;       // +0x14
    char pad18[4];
};
#include "ui/C_vt6213C0.hpp"   // folded: SMap98
#include "engine-late/C_vt62D238.hpp"   // folded: SObjList98, SWorld98
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
class SObjB98 {
public:
    char pad0[PAD(8, 16)];
    SObjType98* type_8;     // +0x08
    int CanUse_537330(void* player, int idx, int z);
};

class T47A080 {
public:
    char Check_47A080(RGE_Player* player, float x, float y, int* out, int a5, int a6, int a7,
                      char a8, char a9, char a10, RGE_Action_Object* skip, char mode);
};

// Type 70 (creatable, type byte 0x46) master object record (vtable 0x62B198),
// size 0x1B8 (0x598AA0 clones 0x1B8 bytes). Base = type 50 (RGE_Master_Combat_Object: the
// ctors 0x5979C0/0x597A40/0x597AB0/0x597B30 run the type-50 ctors first);
// derived = type 80 (TRIBE_Master_Building_Object). Formerly also the view S7CE0
// (copy 0x597BB0 / load 0x597CE0, bodies in sim/S7CE0.cpp).
// engine: TRIBE_Master_Combat_Object (type 70)
// vtable 0x62B198 (was C_vt62B198)
class TRIBE_Master_Combat_Object : public RGE_Master_Combat_Object {
public:
    TResourceCost costs_16c[3]; // +0x16c ResourceCosts[3] (type, amount, flag)
    short train_time_17e;             // +0x17e
    short train_location_180;             // +0x180
    char button_id_182;              // +0x182
    char pad183;
    short displayed_pierce_armor_184;             // +0x184
    char pad186[2];
    float rear_attack_mod_188;             // +0x188 ('%f' in the 0x597FC0 text read)
    float flank_attack_mod_18c;             // +0x18c ('%f' in the 0x597FC0 text read)
    char creatable_type_190;              // +0x190
    char pad191[3];
    float total_projectiles_194;             // +0x194
    unsigned char max_total_projectiles_198;              // +0x198
    char pad199[3];
    float spawn_area_width_19c;             // +0x19c (0x597CE0 default 2.0)
    float spawn_area_length_1a0;             // +0x1a0 (default 0.5)
    float spawn_area_randomness_1a4;             // +0x1a4 (default 1.0)
    int secondary_projectile_1a8;               // +0x1a8
    int special_graphic_1ac;               // +0x1ac
    unsigned char special_ability_1b0;              // +0x1b0
    char hero_mode_1b1;              // +0x1b1
    char pad1b2[2];
    char* garrison_graphic_1b4;        // +0x1b4 (record with its id short at +0x72)

    int Copy_597BB0(TRIBE_Master_Combat_Object* src);
    int Load_597CE0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3);
    int Read_597FC0(void* f, PTRINT a2, PTRINT a3, int a4);
    int Load_5981A0(int fd, void** tbl, PTRINT a3, PTRINT a4);
    void Init_598350();
    void Copy_5983B0(TRIBE_Master_Combat_Object* src);
    void Set_5984D0(float v, int id);
    void Save_5988C0(int fd);
    TRIBE_Master_Combat_Object* Clone_598AA0();
    void* Make_598A20(PTRINT a1, float a2, float a3, float a4);
    void Add_5985E0(float v, int id);
    void Mul_598700(float v, int id);
    void Write_598850(int a1);
    char Check_598B10(RGE_Player* player, float x, float y, int* out, int a5, int a6, int a7,
                      char a8, char a9, char a10, RGE_Action_Object* skip, char mode);
    TRIBE_Master_Combat_Object* D_597A20(int flags);   // 0x597A20 scalar deleting dtor
};

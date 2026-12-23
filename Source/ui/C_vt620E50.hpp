// RGE_Master_Combat_Object — vtable class 0x620E50: the type-50 (combat) master object record of
// the DAT unit-type chain (formerly the TU-local view TMasterCombatObj in
// ui/C_cluster_473C10.cpp). Base = type 40 (RGE_Master_Action_Object, 0x620C7C), derived = type
// 60 (RGE_Master_Missile_Object) and type 70 (sim TRIBE_Master_Combat_Object). Ctors: copy 0x474D10, load
// 0x474D90, text-read 0x474E00, table-load 0x474E80 (views in the cluster TU);
// size 0x16C (0x475AA0 allocates 0x16C bytes).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt620C7C.hpp"

// One armour/attack table entry (+0x124 / +0x12C): class, amount.
struct TMasterAttack {
    short cls;              // +0x00 armour/attack class
    short amount;           // +0x02
};

// engine: RGE_Master_Combat_Object (type 50; DAT order, text format 0x652db4, attributes 8-22)
// vtable 0x620E50 (was C_vt620E50)
class RGE_Master_Combat_Object : public RGE_Master_Action_Object {
public:
    GPTR(RGE_Sprite) attack_graphic_11c; // +0x11c attack graphic (graphics table; saved as its +0x72 id)
    unsigned char base_armor_120;     // +0x120 default armour
    char pad121;
    short armor_count_122;             // +0x122 armour entry count
    GPTR(TMasterAttack) armors_124; // +0x124 armour entries
    short attack_count_128;             // +0x128 attack entry count
    short pad12a;
    GPTR(TMasterAttack) attacks_12c; // +0x12c attack entries
    short terrain_defense_130;             // +0x130
    short pad132;
    float max_range_134;             // +0x134
    float blast_width_138;             // +0x138
    unsigned char blast_level_13c;             // +0x13c
    char pad13d[3];
    float reload_time_140;             // +0x140
    short projectile_144;             // +0x144
    short accuracy_146;             // +0x146
    char tower_mode_148;              // +0x148
    char pad149;
    short frame_delay_14a;             // +0x14a
    float weapon_offset_x_14c;               // +0x14c
    float weapon_offset_y_150;               // +0x150
    float weapon_offset_z_154;               // +0x154
    float min_range_158;               // +0x158
    short displayed_armor_15c;             // +0x15c
    short displayed_attack_15e;             // +0x15e
    float displayed_range_160;             // +0x160
    float displayed_reload_164;             // +0x164
    float accuracy_dispersion_168;             // +0x168

    RGE_Master_Combat_Object* D_474D70(int flags);
    int Copy_474F00(RGE_Master_Combat_Object* src);
    int Load_4750D0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3);
    int Read_475450(void* f, PTRINT a2, PTRINT a3, int a4);
    int Load_475720(int fd, void** tbl, PTRINT a3, PTRINT a4);
    void Dtor_475980();
    void* Clone_475AA0();
    void Update_475B10(RGE_Master_Combat_Object* src);
    void Set_475D00(float v, int id);       // slot +0x08
    void Add_475E70(float v, int id);       // slot +0x0C
    void Mul_476090(float v, int id);       // slot +0x10
    void* Make_4759D0(S4778C0Arg* arg, float x, float y, float z);   // +0x1C make
    void Write_476350(int fd);
    void Save_476450(int fd);
    int Damage_476620(RGE_Master_Combat_Object* attacker);
};

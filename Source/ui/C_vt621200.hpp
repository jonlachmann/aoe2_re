// RGE_Master_Static_Object (was S4781E0) — type-10 master record, vtable 0x621200 (the generated types/ui/C_vt621200.h duplicate is gone)
#pragma once
#include "ptrint.h"
#include "ui/S4781E0Entry.hpp"
#include "guest_ptr.hpp"

class RGE_Sprite;   // sprite (graphic) record, sim/C_cluster_525610.hpp
class RGE_Sound;   // sound record, ui/C_cluster_51FB60.hpp

// Type-10 master object record (vtable 0x621200), size 0xC4: base of the DAT
// unit-type chain 10 -> 20 (RGE_Master_Animated_Object) -> 25/30 -> 40 -> 50 -> 60 -> 70 -> 80.
// engine: RGE_Master_Static_Object. Field names follow the DAT load order
// (0x4781E0) with genieutils' unit attribute names; pointer fields are GPTR
// (4 bytes natively too).
// vtable 0x621200 (was C_vt621200)
class RGE_Master_Static_Object {
public:
    GPTR(void) vtbl;        // +0x00
    union {
        char type;          // +0x04
        unsigned char type_04;
    };
    char pad5[3];
    GPTR(void) name_08;     // +0x08 name
    short lang_name_0c;     // +0x0c language DLL name id
    short lang_creation_0e; // +0x0e language DLL creation id (data >= 10.34)
    short id_10;            // +0x10 master id
    short copy_id_12;       // +0x12 copy id (table-load source)
    short base_id_14;       // +0x14 base id
    short cls_16;           // +0x16 class
    GPTR(RGE_Sprite) standing_graphic_18;  // +0x18
    GPTR(RGE_Sprite) standing_graphic2_1c;    // +0x1c
    GPTR(RGE_Sprite) dying_graphic_20;        // +0x20
    GPTR(RGE_Sprite) undead_graphic_24;       // +0x24
    char death_mode_28;     // +0x28
    char pad29;
    short hit_points_2a;    // +0x2a
    float line_of_sight_2c; // +0x2c
    unsigned char garrison_capacity_30;  // +0x30
    char pad31[3];
    float radius_x_34;      // +0x34 collision size x
    float radius_y_38;      // +0x38 collision size y
    float height_3c;        // +0x3c collision size z
    GPTR(RGE_Sound) selection_sound_40;  // +0x40
    GPTR(RGE_Sound) train_sound_44;      // +0x44
    GPTR(RGE_Sound) dying_sound_48;      // +0x48
    GPTR(RGE_Sound) damage_sound_4c;     // +0x4c
    short dead_unit_id_50;  // +0x50
    char sort_number_52;    // +0x52
    unsigned char can_be_built_on_53;   // +0x53
    short icon_id_54;       // +0x54
    char hide_in_editor_56; // +0x56
    char pad57;
    short portrait_58;      // +0x58 old portrait picture
    char enabled_5a;        // +0x5a
    char disabled_5b;       // +0x5b (data >= 11.48)
    short border_terrain_a_5C;  // +0x5c placement side terrain
    short border_terrain_b_5E;  // +0x5e
    short foundation_a_60;  // +0x60 placement terrain
    short foundation_b_62;  // +0x62
    float alt_radius_x_64;  // +0x64 clearance size x
    float alt_radius_y_68;  // +0x68 clearance size y
    unsigned char terrain_mode_6C;  // +0x6c hill mode
    unsigned char fog_visibility_6d; // +0x6d
    short terrain_table_6E; // +0x6e terrain restriction
    unsigned char fly_mode_70;      // +0x70
    char pad71;
    short resource_type_72[3];      // +0x72 resource storages: type
    float resource_amount_78[3];    // +0x78 amount
    short resource_capacity_84;     // +0x84
    short pad86;
    float resource_decay_88;        // +0x88
    float multiple_attribute_mode_8c;  // +0x8c
    unsigned char resource_mode_90[3];       // +0x90 storage mode
    char blast_level_93;    // +0x93
    unsigned char combat_level_94;   // +0x94
    unsigned char interaction_mode_95;   // +0x95
    unsigned char minimap_mode_96;   // +0x96
    unsigned char interface_kind_97; // +0x97
    unsigned char minimap_color_98;  // +0x98
    char attack_reaction_99;    // +0x99
    char convert_terrain_9a;    // +0x9a
    unsigned char damage_graphic_count_9b;  // +0x9b
    GPTR(S4781E0Entry) damage_graphics_9c;  // +0x9c
    unsigned char occlusion_mode_a0; // +0xa0 (data >= 9.15)
    unsigned char obstruction_type_a1;   // +0xa1 (data >= 9.53)
    unsigned char obstruction_class_a2;  // +0xa2 (data >= 9.56)
    char pada3;
    int lang_help_a4;       // +0xa4 language DLL help id
    int lang_hotkey_text_a8;    // +0xa8
    int hotkey_ac;          // +0xac
    char recyclable_b0;     // +0xb0 pooled (make slot)
    unsigned char auto_gather_b1;    // +0xb1
    unsigned char doppelganger_b2;   // +0xb2 create doppelganger on death
    unsigned char gather_group_b3;   // +0xb3 resource gather group
    unsigned char selection_effect_b4;  // +0xb4 (bit 0: 0x5D5210 outline arg)
    unsigned char editor_color_b5;   // +0xb5 editor selection colour
    short padb6;
    float outline_x_b8;     // +0xb8 outline half-width (0x47AC40)
    float outline_y_bc;     // +0xbc outline half-height
    float outline_z_c0;     // +0xc0

    int Copy_477EA0(RGE_Master_Static_Object* src);
    int Load_4781E0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3);
    RGE_Master_Static_Object* Ctor_477DA0(RGE_Master_Static_Object* src, int copy);  // copy ctor (vtable 0x621200)
    RGE_Master_Static_Object* Ctor_477DF0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);  // load ctor (vtable 0x621200)
    RGE_Master_Static_Object* Ctor_477E20(void* f, PTRINT a2, PTRINT a3, int a4, int rd);     // text-read ctor
    RGE_Master_Static_Object* Ctor_477E60(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld);  // table-load ctor
    int Read_4788C0(void* f, PTRINT a2, PTRINT a3, int a4);
    int Load_478DD0(int fd, void** tbl, PTRINT a3, PTRINT a4);
    void Dtor_4791D0();
    void* Make_479210(void* world, float x, float y, float z);
    void* Clone_4792E0();
    void Add_479830(float v, unsigned char attr);
    void Mul_479910(float v, unsigned char attr);
    void Set_479760(float v, unsigned char attr);
    void Update_479350(RGE_Master_Static_Object* src);
    void Save_479A30(int fd);
    void SaveAll_479B10(int fd);   // full type-10 record save (loader 0x4781E0 order)
    RGE_Master_Static_Object* D_477DD0(int flags);
};

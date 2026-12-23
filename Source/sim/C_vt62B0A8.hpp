// TRIBE_Master_Building_Object — vtable class 0x62B0A8: the type-80 (building) master object
// record, derived from the type-70 record TRIBE_Master_Combat_Object.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "C_vt62B198.hpp"

// Type-80 (0x50, building) master object record (built as T5961B0 by
// 0x59B8A0, 0x214 bytes). The type-70 base part (+0x000..+0x1B7) is
// TRIBE_Master_Combat_Object (its loader 0x597CE0 in sim/S7CE0.cpp).

// engine: TRIBE_Master_Building_Object (type 80)
// vtable 0x62B0A8 (was C_vt62B0A8)
class TRIBE_Master_Building_Object : public TRIBE_Master_Combat_Object {
public:
    GPTR(void) construction_sound_1b8;        // +0x1b8
    GPTR(void) construction_graphic_1bc;        // +0x1bc
    char adjacent_mode_1c0;              // +0x1c0
    char pad1c1;
    short graphics_angle_1c2;             // +0x1c2
    char disappears_when_built_1c4;              // +0x1c4
    char pad1c5;
    short stack_unit_1c6;             // +0x1c6
    short foundation_terrain_1c8;             // +0x1c8
    short old_overlay_1ca;             // +0x1ca
    short research_id_1cc;             // +0x1cc
    char can_burn_1ce;              // +0x1ce
    char pad1cf;
    short annex_unit_1d0[4];          // +0x1d0
    float annex_x_1d8[4];          // +0x1d8 ('%f' in the 0x596720 text read)
    float annex_y_1e8[4];          // +0x1e8 ('%f')
    short head_unit_1f8;             // +0x1f8
    short transform_unit_1fa;             // +0x1fa
    GPTR(void) transform_sound_1fc;        // +0x1fc
    unsigned char garrison_type_200;              // +0x200
    char pad201[3];
    float garrison_heal_rate_204;             // +0x204 ('%f' in the 0x596720 text read)
    float garrison_repair_rate_208;             // +0x208 ('%f')
    short pile_unit_20c;             // +0x20c
    unsigned char looting_table_20e[6];           // +0x20e

    int Copy_596320(TRIBE_Master_Building_Object* src);
    int Load_596480(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3);
    void Init_596A60();
    int Read_596720(void* f, PTRINT a2, PTRINT a3, int a4);
    int Load_5968C0(int fd, void** tbl, PTRINT a3, PTRINT a4);
    void Copy_596A70(TRIBE_Master_Building_Object* src);
    void Set_596BD0(float v, int id);
    void Add_596C00(float v, int id);
    void Save_596C80(int fd);
    void* Make_596E50(PTRINT a1, float a2, float a3, int a4, int a5);
    void* Make_596ED0(PTRINT a1, float a2, float a3, float a4);
    TRIBE_Master_Building_Object* Clone_596F50();
    void Draw_596FC0(void* area, short sx, short sy, void* pal, int frame, int a6, int outline,
                     unsigned char color);   // slot +0x38
    int Snap_597210(PTRINT a1, PTRINT a2, PTRINT a3, int a4);  // 0x597210 forwards to 47A930
    char Check_597230(RGE_Player* player, float x, float y, int* out, int a5, int a6, int a7,
                      char a8, char a9, char a10, RGE_Action_Object* skip, char mode);
    char Clear_597680(RGE_Player* player, float x, float y, RGE_Action_Object* self, RGE_Action_Object* skip);
    TRIBE_Master_Building_Object* D_596190(int flags);   // 0x596190 scalar deleting dtor
    void M_596C30(float a1, int a2);
    void M_596C50(int a1);
};

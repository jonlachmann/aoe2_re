// tribe_master_combat_object.cpp: TU262 of the original link order (0x5979C0-0x5983B0), low confidence; name: inferred: core vt:0x62B198 TRIBE_Master_Combat_Object.
// Classes: vt:0x62B198 vt:0x62B214 nv:0x473C10; TRIBE_Master_Combat_Object
// Assembled by Scripts/tu_move.py from Source/sim/C_vt62B198.cpp, Source/sim/C_vt62B214.cpp, Source/sim/S7CE0.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x598360.

// ---- from Source/sim/C_vt62B198.cpp
#include "ptrint.h"
#include "C_vt62B198.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views

#ifndef MATCHED_NATIVE
#include "sim/tribe_master_combat_object_tribe_master_combat_object_5983B0_shared.hpp"   // T474D10Calls, TMasterCopyBase50s
TMasterCopyBase50s::~TMasterCopyBase50s() {}
#include "sim/tribe_master_combat_object_tribe_master_combat_object_5983B0_shared2.hpp"   // TMasterCopy70_5979C0
#endif

// 0x598AA0 — clone this type object: allocate a guest 0x1B8-byte copy and run
// the type-70 copy ctor 5979C0 with the copy flag set.

// 0x598A20 — slot +0x1C factory: allocate a guest 0x1AC TRIBE_Combat_Object object and
// run ctor 532CD0 with (this, a1, a2, a3, a4, 1).

// Scalar deleting destructor wrappers.

#ifndef MATCHED_NATIVE
// 0x597A40 — type-70 load ctor (vtable 0x62B198): type-50 load ctor 0x474D90
// (a1, a2, a3, 0) as the EH base, the literal vtable store, then the type-70
// load 0x597CE0 when the flag is set.
#include "types/sim/TMasterLoad50_474D90.h"
class TMasterLoadBase50s {
public:
    TMasterLoadBase50s(int a1, PTRINT a2, PTRINT a3) { ((TMasterLoadCall50_474D90*)this)->Ctor50_474D90(a1, a2, a3, 0); }
    ~TMasterLoadBase50s();
};
TMasterLoadBase50s::~TMasterLoadBase50s() {}
class TMasterLoad70_597A40 : public TMasterLoadBase50s {
public:
    TMasterLoad70_597A40(int a1, PTRINT a2, PTRINT a3, int load);
};
#endif

#ifndef MATCHED_NATIVE
// 0x597AB0 / 0x597B30 — type-70 text-read and table-load ctors (vtable
// 0x62B198): type-50 ctor 0x474E00 / 0x474E80 with 0 as the EH base, the
// literal vtable store, then the type-70 read 0x597FC0 / load 0x5981A0.
class T70CtorCalls {
public:
    void ReadCtor50(void* f, PTRINT a2, PTRINT a3, int a4, int rd);
    void TblCtor50(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld);
};
class TMasterReadBase50s {
public:
    TMasterReadBase50s(void* f, PTRINT a2, PTRINT a3, int a4) { ((T70CtorCalls*)this)->ReadCtor50(f, a2, a3, a4, 0); }
    ~TMasterReadBase50s();
};
TMasterReadBase50s::~TMasterReadBase50s() {}
class TMasterRead70_597AB0 : public TMasterReadBase50s {
public:
    TMasterRead70_597AB0(void* f, PTRINT a2, PTRINT a3, int a4, int rd);
};
class TMasterTblBase50s {
public:
    TMasterTblBase50s(int fd, void** tbl, PTRINT a3, PTRINT a4) { ((T70CtorCalls*)this)->TblCtor50(fd, tbl, a3, a4, 0); }
    ~TMasterTblBase50s();
};
TMasterTblBase50s::~TMasterTblBase50s() {}
class TMasterTbl70_597B30 : public TMasterTblBase50s {
public:
    TMasterTbl70_597B30(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld);
};
#endif

// 0x597FC0 — text-read the type-70 combat block after the base read 0x475450,
// then derive +0x184 / +0x15C as the largest type-3 / type-4 entry of the
// base's (type, value) list at +0x124 (count +0x122).
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);

// 0x5981A0 — table-load: base load 0x475720, then copy the combat block from
// the template tbl[+0x12] when present, then read the entries, +0x17E, +0x194
// and (version >= 11.49) the byte +0x198.
extern float g_save_version_6611fc;
void __cdecl sub_4BE980(int fd, void* buf, int n);

// 0x598700 — slot +0x10, the scaled counterpart of 5985E0: multiply the
// selected combat entry by v, add the 0.5 rounding constant g_flt_0_5_61C588 and
// truncate through __ftol; other ids forward to base slot 0x476090.

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x598850 — slot +0x14: load/serialize the combat block from st a1: first run
// the base load 0x476350 on the parent part, then stream the three 6-byte
// entries at +0x16C, the word at +0x17E, the float at +0x194 and the byte at
// +0x198 through cdecl 0x4BEBD0(a1, dst, size).
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// ---- from Source/sim/S7CE0.cpp
// Type-70 (0x46, creatable) master record copy/load pair (TRIBE_Master_Combat_Object, formerly
// the view S7CE0), moved out of sim/free_sim.cpp by the structure pass.
// Address order.
#include "Function.hpp"
#include "sim/C_vt62B198.hpp"
#include "vtable.h"

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5979C0)
TMasterCopy70_5979C0::TMasterCopy70_5979C0(void* src, int copy) : TMasterCopyBase50s(src)
{
    *(int*)this = 0x62b198;
    if (copy)
        ((TRIBE_Master_Combat_Object*)this)->Copy_597BB0((TRIBE_Master_Combat_Object*)src);
}
#endif

MATCH_FUNC(0x597A20)
TRIBE_Master_Combat_Object* TRIBE_Master_Combat_Object::D_597A20(int flags)
{
    Init_598350();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x597A40)
TMasterLoad70_597A40::TMasterLoad70_597A40(int a1, PTRINT a2, PTRINT a3, int load)
    : TMasterLoadBase50s(a1, a2, a3)
{
    *(int*)this = 0x62b198;
    if (load)
        ((TRIBE_Master_Combat_Object*)this)->Load_597CE0(a1, (RGE_Sprite**)a2, (RGE_Sound**)a3);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x597AB0)
TMasterRead70_597AB0::TMasterRead70_597AB0(void* f, PTRINT a2, PTRINT a3, int a4, int rd)
    : TMasterReadBase50s(f, a2, a3, a4)
{
    *(int*)this = 0x62b198;
    if (rd)
        ((TRIBE_Master_Combat_Object*)this)->Read_597FC0(f, a2, a3, a4);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x597B30)
TMasterTbl70_597B30::TMasterTbl70_597B30(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld)
    : TMasterTblBase50s(fd, tbl, a3, a4)
{
    *(int*)this = 0x62b198;
    if (ld)
        ((TRIBE_Master_Combat_Object*)this)->Load_5981A0(fd, tbl, a3, a4);
}
#endif

// 0x597BB0 — copy the type-70 (creatable) record from src after the base copy
// 0x474F00.
MATCH_FUNC(0x597BB0)
int TRIBE_Master_Combat_Object::Copy_597BB0(TRIBE_Master_Combat_Object* src)
{
#ifndef MATCHED_NATIVE
    Copy_474F00(src);
    type_04 = 0x46;
    for (int i = 0; i < 3; i++)
        costs_16c[i] = src->costs_16c[i];
    train_time_17e = src->train_time_17e;
    train_location_180 = src->train_location_180;
    button_id_182 = src->button_id_182;
    displayed_pierce_armor_184 = src->displayed_pierce_armor_184;
    rear_attack_mod_188 = src->rear_attack_mod_188;
    flank_attack_mod_18c = src->flank_attack_mod_18c;
    creatable_type_190 = src->creatable_type_190;
    total_projectiles_194 = src->total_projectiles_194;
    max_total_projectiles_198 = src->max_total_projectiles_198;
    spawn_area_width_19c = src->spawn_area_width_19c;
    spawn_area_length_1a0 = src->spawn_area_length_1a0;
    spawn_area_randomness_1a4 = src->spawn_area_randomness_1a4;
    secondary_projectile_1a8 = src->secondary_projectile_1a8;
    special_graphic_1ac = src->special_graphic_1ac;
    special_ability_1b0 = src->special_ability_1b0;
    hero_mode_1b1 = src->hero_mode_1b1;
    garrison_graphic_1b4 = src->garrison_graphic_1b4;
#endif
    return 1;
}

MATCH_FUNC(0x597CE0)
int TRIBE_Master_Combat_Object::Load_597CE0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3)
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    int idx;
    Load_4750D0(fd, tbl2, tbl3);
    type_04 = 0x46;
    for (int i = 0; i < 3; i++)
        sub_4BE980(fd, &costs_16c[i], 6);
    sub_4BE980(fd, &train_time_17e, 2);
    sub_4BE980(fd, &train_location_180, 2);
    sub_4BE980(fd, &button_id_182, 1);
    sub_4BE980(fd, &rear_attack_mod_188, 4);
    sub_4BE980(fd, &flank_attack_mod_18c, 4);
    sub_4BE980(fd, &creatable_type_190, 1);
    if (g_save_version_6611fc >= 10.49f)
        sub_4BE980(fd, &hero_mode_1b1, 1);
    else
        hero_mode_1b1 = 0;
    if (g_save_version_6611fc >= 10.73f)
        sub_4BE980(fd, &idx, 4);
    else
        idx = -1;
    garrison_graphic_1b4 = idx >= 0 ? (char*)tbl2[idx] : 0;
    if (g_save_version_6611fc >= 9.07f) {
        sub_4BE980(fd, &total_projectiles_194, 4);
        sub_4BE980(fd, &max_total_projectiles_198, 1);
        sub_4BE980(fd, &spawn_area_width_19c, 4);
        sub_4BE980(fd, &spawn_area_length_1a0, 4);
        sub_4BE980(fd, &spawn_area_randomness_1a4, 4);
    } else {
        total_projectiles_194 = 1.0f;
        max_total_projectiles_198 = 10;
        spawn_area_width_19c = 2.0f;
        spawn_area_length_1a0 = 0.5f;
        spawn_area_randomness_1a4 = 1.0f;
    }
    if (g_save_version_6611fc >= 9.08f)
        sub_4BE980(fd, &secondary_projectile_1a8, 4);
    else
        secondary_projectile_1a8 = -1;
    if (g_save_version_6611fc >= 9.2f) {
        sub_4BE980(fd, &special_graphic_1ac, 4);
        sub_4BE980(fd, &special_ability_1b0, 1);
    } else {
        special_graphic_1ac = -1;
        special_ability_1b0 = 0;
    }
    if (g_save_version_6611fc >= 7.01f) {
        sub_4BE980(fd, &displayed_pierce_armor_184, 2);
        return 1;
    }
    displayed_pierce_armor_184 = -1;
    if (armors_124) {
        for (int j = 0; j < armor_count_122; j++) {
            if (armors_124[j].cls == 3 && armors_124[j].amount > displayed_pierce_armor_184)
                displayed_pierce_armor_184 = armors_124[j].amount;
        }
    }
    if (displayed_pierce_armor_184 == -1)
        displayed_pierce_armor_184 = base_armor_120;
    displayed_armor_15c = 0;
    if (armors_124) {
        for (int j = 0; j < armor_count_122; j++) {
            if (armors_124[j].cls == 4 && armors_124[j].amount > displayed_armor_15c)
                displayed_armor_15c = armors_124[j].amount;
        }
    }
    return 1;
#endif
}

MATCH_FUNC(0x597FC0)
int TRIBE_Master_Combat_Object::Read_597FC0(void* f, PTRINT a2, PTRINT a3, int a4)
{
#ifndef MATCHED_NATIVE
    short c182;
    short c190;
    int b1b0;
    short flag;
    short idx;
    Read_475450(f, a2, a3, a4);
    type_04 = 0x46;
    int i;
    for (i = 0; i < 3; i++) {
        fscanf_5FE1FC(f, "%hd %hd %hd", &costs_16c[i].type, &costs_16c[i].amount, &a4);
        costs_16c[i].flag = (char)a4;
    }
    fscanf_5FE1FC(f, "%hd %hd %hd %f %f %hd %f %hd %f %f %f %d %d %d %d %d",
                  &train_time_17e, &train_location_180, &c182, &rear_attack_mod_188, &flank_attack_mod_18c, &c190, &total_projectiles_194, &max_total_projectiles_198, &spawn_area_width_19c, &spawn_area_length_1a0,
                  &spawn_area_randomness_1a4, &secondary_projectile_1a8, &special_graphic_1ac, &b1b0, &flag, &idx);
    if (flag == 1)
        hero_mode_1b1 = 1;
    else
        hero_mode_1b1 = 0;
    if (b1b0 < 0)
        special_ability_1b0 = 0;
    else
        special_ability_1b0 = (char)b1b0;
    special_ability_1b0 = 0;
    garrison_graphic_1b4 = idx >= 0 ? ((char**)a2)[idx] : 0;
    button_id_182 = (char)c182;
    creatable_type_190 = (char)c190;
    displayed_pierce_armor_184 = -1;
    if (armors_124) {
        for (i = 0; i < armor_count_122; i++) {
            if (armors_124[i].cls == 3 && armors_124[i].amount > displayed_pierce_armor_184)
                displayed_pierce_armor_184 = armors_124[i].amount;
        }
    }
    if (displayed_pierce_armor_184 == -1)
        displayed_pierce_armor_184 = base_armor_120;
    displayed_armor_15c = 0;
    if (armors_124) {
        for (i = 0; i < armor_count_122; i++) {
            if (armors_124[i].cls == 4 && armors_124[i].amount > displayed_armor_15c)
                displayed_armor_15c = armors_124[i].amount;
        }
    }
    return 1;
#else
    return 1;
#endif
}

MATCH_FUNC(0x5981A0)
int TRIBE_Master_Combat_Object::Load_5981A0(int fd, void** tbl, PTRINT a3, PTRINT a4)
{
    Load_475720(fd, tbl, a3, a4);
    TRIBE_Master_Combat_Object* src = (TRIBE_Master_Combat_Object*)tbl[this->copy_id_12];
    type_04 = 0x46;
    if (src) {
        for (int i = 0; i < 3; i++)
            costs_16c[i] = src->costs_16c[i];
        train_time_17e = src->train_time_17e;
        train_location_180 = src->train_location_180;
        button_id_182 = src->button_id_182;
        displayed_pierce_armor_184 = src->displayed_pierce_armor_184;
        rear_attack_mod_188 = src->rear_attack_mod_188;
        flank_attack_mod_18c = src->flank_attack_mod_18c;
        creatable_type_190 = src->creatable_type_190;
        total_projectiles_194 = src->total_projectiles_194;
        max_total_projectiles_198 = src->max_total_projectiles_198;
        spawn_area_width_19c = src->spawn_area_width_19c;
        spawn_area_length_1a0 = src->spawn_area_length_1a0;
        spawn_area_randomness_1a4 = src->spawn_area_randomness_1a4;
        secondary_projectile_1a8 = src->secondary_projectile_1a8;
        special_graphic_1ac = src->special_graphic_1ac;
        special_ability_1b0 = src->special_ability_1b0;
        hero_mode_1b1 = src->hero_mode_1b1;
        garrison_graphic_1b4 = src->garrison_graphic_1b4;
    }
    for (int j = 0; j < 3; j++)
        sub_4BE980(fd, &costs_16c[j], 6);
    sub_4BE980(fd, &train_time_17e, 2);
    sub_4BE980(fd, &total_projectiles_194, 4);
    if (g_save_version_6611fc >= 11.49f)
        sub_4BE980(fd, &max_total_projectiles_198, 1);
    return 1;
}

MATCH_FUNC(0x598350)
void TRIBE_Master_Combat_Object::Init_598350()
{
    SET_VTABLE(this, 62B198);
    Dtor_475980();
}

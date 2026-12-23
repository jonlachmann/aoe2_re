// tribe_master_combat_object_5983B0.cpp: TU263 of the original link order (0x5983B0-0x598F10), low confidence; name: inferred: 9 of 9 functions are TRIBE_Master_Combat_Object; TU262 holds more of the class.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/sim/C_vt62B198.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt62B198.cpp
#include "ptrint.h"
#include "C_vt62B198.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views

#include "sim/tribe_master_combat_object_tribe_master_combat_object_5983B0_shared.hpp"   // T474D10Calls, TMasterCopyBase50s
#include "sim/tribe_master_combat_object_tribe_master_combat_object_5983B0_shared2.hpp"   // TMasterCopy70_5979C0

// 0x598AA0 — clone this type object: allocate a guest 0x1B8-byte copy and run
// the type-70 copy ctor 5979C0 with the copy flag set.

// 0x598A20 — slot +0x1C factory: allocate a guest 0x1AC TRIBE_Combat_Object object and
// run ctor 532CD0 with (this, a1, a2, a3, a4, 1).
class TNew598A20 {
public:
    char pad_00[PAD(0x1ac, 800)];           // TRIBE_Combat_Object object size 0x1AC
    TNew598A20(void* owner, PTRINT a1, float x, float y, float z, int flag);
};

// 0x597A40 — type-70 load ctor (vtable 0x62B198): type-50 load ctor 0x474D90
// (a1, a2, a3, 0) as the EH base, the literal vtable store, then the type-70
// load 0x597CE0 when the flag is set.
#include "types/sim/TMasterLoad50_474D90.h"

// 0x5981A0 — table-load: base load 0x475720, then copy the combat block from
// the template tbl[+0x12] when present, then read the entries, +0x17E, +0x194
// and (version >= 11.49) the byte +0x198.
extern float g_save_version_6611fc;

// 0x598700 — slot +0x10, the scaled counterpart of 5985E0: multiply the
// selected combat entry by v, add the 0.5 rounding constant g_flt_0_5_61C588 and
// truncate through __ftol; other ids forward to base slot 0x476090.
#include "globals.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x598850 — slot +0x14: load/serialize the combat block from st a1: first run
// the base load 0x476350 on the parent part, then stream the three 6-byte
// entries at +0x16C, the word at +0x17E, the float at +0x194 and the byte at
// +0x198 through cdecl 0x4BEBD0(a1, dst, size).
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x5983B0 — copy the type-70 combat block from src after the base copy 0x475B10.
MATCH_FUNC(0x5983B0)
void TRIBE_Master_Combat_Object::Copy_5983B0(TRIBE_Master_Combat_Object* src)
{
    Update_475B10(src);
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

// 0x5984D0 — slot +0x08: set the combat entry/fields selected by the low byte
// of the id (100..107), other ids forward to the base slot 0x475D00.
MATCH_FUNC(0x5984D0)
void TRIBE_Master_Combat_Object::Set_5984D0(float v, int id)
{
    short sel = 0;
    switch (id & 0xff) {
    case 100:
    case 103:
    case 104:
    case 105:
    case 106:
        switch ((id & 0xff) - 100) {
        case 0:
            sel = -1;
            break;
        case 3:
            sel = 0;
            break;
        case 4:
            sel = 1;
            break;
        case 5:
            sel = 3;
            break;
        case 6:
            sel = 2;
            break;
        }
        {
            TResourceCost* p = costs_16c;
            for (int i = 3; i != 0; i--) {
                if (p->flag) {
                    if (sel == -1 || p->type == sel) {
                        p->amount = (short)v;
                    }
                }
                p++;
            }
        }
        return;
    case 101:
        train_time_17e = (short)v;
        return;
    case 102:
        total_projectiles_194 = v;
        return;
    case 107:
        max_total_projectiles_198 = (char)v;
        return;
    default:
        Set_475D00(v, id);
        return;
    }
}

// 0x5985E0 — slot +0x0C: apply a delta to the type's three 6-byte combat
// entries selected by the low byte of the id (100..107), or forward other ids
// to the base slot 0x475E70. Write the switch on the raw id bytes with the
// 100..107 case labels: VC6 then emits the `add eax,-0x64` base subtraction of
// its own.
MATCH_FUNC(0x5985E0)
void TRIBE_Master_Combat_Object::Add_5985E0(float v, int id)
{
    short sel = 0;
    switch (id & 0xff) {
    case 100:
    case 103:
    case 104:
    case 105:
    case 106:
        switch ((id & 0xff) - 100) {
        case 0:
            sel = -1;
            break;
        case 3:
            sel = 0;
            break;
        case 4:
            sel = 1;
            break;
        case 5:
            sel = 3;
            break;
        case 6:
            sel = 2;
            break;
        }
        {
            short* p = (short*)((char*)this + OFF(TRIBE_Master_Combat_Object, 0x16e, 478));
            for (int i = 3; i != 0; i--) {
                if (*((char*)p + 2)) {
                    if (sel == -1 || *(short*)((char*)p - 2) == sel) {
                        *p = (short)(*p + (short)(int)v);
                    }
                }
                p = (short*)((char*)p + 6);
            }
        }
        return;
    case 101:
        this->train_time_17e += (short)(int)v;
        return;
    case 102:
        this->total_projectiles_194 += v;
        return;
    case 107:
        this->max_total_projectiles_198 += (char)(int)v;
        return;
    default:
        Add_475E70(v, id);
        return;
    }
}

MATCH_FUNC(0x598700)
void TRIBE_Master_Combat_Object::Mul_598700(float v, int id)
{
    short sel = 0;
    switch (id & 0xff) {
    case 100:
    case 103:
    case 104:
    case 105:
    case 106:
        switch ((id & 0xff) - 100) {
        case 0:
            sel = -1;
            break;
        case 3:
            sel = 0;
            break;
        case 4:
            sel = 1;
            break;
        case 5:
            sel = 3;
            break;
        case 6:
            sel = 2;
            break;
        }
        {
            short* p = (short*)((char*)this + OFF(TRIBE_Master_Combat_Object, 0x16e, 478));
            for (int i = 3; i != 0; i--) {
                if (*((char*)p + 2)) {
                    if (sel == -1 || *(short*)((char*)p - 2) == sel) {
                        *p = (short)(*p * v + g_flt_0_5_61C588);
                    }
                }
                p = (short*)((char*)p + 6);
            }
        }
        return;
    case 101:
        this->train_time_17e = (short)(this->train_time_17e * v + g_flt_0_5_61C588);
        return;
    case 102:
        this->total_projectiles_194 *= v;
        return;
    case 107:
        *(unsigned char*)&this->max_total_projectiles_198 =
            (unsigned char)(*(unsigned char*)&this->max_total_projectiles_198 * v + g_flt_0_5_61C588);
        return;
    default:
        Mul_476090(v, id);
        return;
    }
}

MATCH_FUNC(0x598850)
void TRIBE_Master_Combat_Object::Write_598850(int a1)
{
    Write_476350(a1);
    char* p = (char*)this + OFF(TRIBE_Master_Combat_Object, 0x16c, 476);
    for (int i = 3; i != 0; i--) {
        sub_4BEBD0(a1, p, 6);
        p += 6;
    }
    sub_4BEBD0(a1, (char*)this + OFF(TRIBE_Master_Combat_Object, 0x17e, 494), 2);
    sub_4BEBD0(a1, (char*)this + OFF(TRIBE_Master_Combat_Object, 0x194, 516), 4);
    sub_4BEBD0(a1, (char*)this + OFF(TRIBE_Master_Combat_Object, 0x198, 520), 1);
}

// 0x5988C0 — save the type-70 record after the base save 0x476450; the
// pointer at +0x1B4 is written as its id (+0x72) or -1.
MATCH_FUNC(0x5988C0)
void TRIBE_Master_Combat_Object::Save_5988C0(int fd)
{
    int id = -1;
    if (garrison_graphic_1b4)
        id = *(short*)(garrison_graphic_1b4 + OFF(RGE_Sprite, 0x72, 138));
    Save_476450(fd);
    for (int i = 0; i < 3; i++)
        sub_4BEBD0(fd, &costs_16c[i], 6);
    sub_4BEBD0(fd, &train_time_17e, 2);
    sub_4BEBD0(fd, &train_location_180, 2);
    sub_4BEBD0(fd, &button_id_182, 1);
    sub_4BEBD0(fd, &rear_attack_mod_188, 4);
    sub_4BEBD0(fd, &flank_attack_mod_18c, 4);
    sub_4BEBD0(fd, &creatable_type_190, 1);
    sub_4BEBD0(fd, &hero_mode_1b1, 1);
    sub_4BEBD0(fd, &id, 4);
    sub_4BEBD0(fd, &total_projectiles_194, 4);
    sub_4BEBD0(fd, &max_total_projectiles_198, 1);
    sub_4BEBD0(fd, &spawn_area_width_19c, 4);
    sub_4BEBD0(fd, &spawn_area_length_1a0, 4);
    sub_4BEBD0(fd, &spawn_area_randomness_1a4, 4);
    sub_4BEBD0(fd, &secondary_projectile_1a8, 4);
    sub_4BEBD0(fd, &special_graphic_1ac, 4);
    sub_4BEBD0(fd, &special_ability_1b0, 1);
    sub_4BEBD0(fd, &displayed_pierce_armor_184, 2);
}

MATCH_FUNC(0x598A20)
void* TRIBE_Master_Combat_Object::Make_598A20(PTRINT a1, float a2, float a3, float a4)
{
    return new TNew598A20(this, a1, a2, a3, a4, 1);
}

MATCH_FUNC(0x598AA0)
TRIBE_Master_Combat_Object* TRIBE_Master_Combat_Object::Clone_598AA0()
{
    return (TRIBE_Master_Combat_Object*)new TMasterCopy70_5979C0(this, 1);
}

// 0x598B10 — creatable-type placement check at (x, y): run the base check
// 0x47A080, then (when a10) scan the map tiles within 8 of the point for an
// overlapping object; returns 6 (blocked; *out = its id) or 9 (blocked by an
// object 0x537330 accepts for the app's current player), 0 for a type with
// no footprint, else the base result.
MATCH_FUNC(0x598B10)
char TRIBE_Master_Combat_Object::Check_598B10(RGE_Player* player, float x, float y, int* out, int a5, int a6, int a7,
                              char a8, char a9, char a10, RGE_Action_Object* skip, char mode)
{
    RGE_Map* map = player->world_8c->map_34;
    char res = ((T47A080*)this)->Check_47A080(player, x, y, out, a5, a6, a7, a8, a9, 0, skip, 0);
    if (a10) {
        float w, h;
        if (a8) {
            w = alt_radius_x_64;
            h = alt_radius_y_68;
        } else {
            w = radius_x_34;
            h = radius_y_38;
        }
        if (w <= 0.0f && h <= 0.0f)
            return 0;
        short x0 = (short)(x - 8.0f);
        short y0 = (short)(y - 8.0f);
        short x1 = (short)(x + 8.0f);
        short y1 = (short)(y + 8.0f);
        if (x0 < 0)
            x0 = 0;
        if (x1 >= map->width)
            x1 = map->width - 1;
        if (y0 < 0)
            y0 = 0;
        if (y1 >= map->height)
            y1 = map->height - 1;
        if (id_10 == 0x3b)
            height_3c = 1.0f;
        if (a9 || height_3c > 0.0f) {
            for (short ty = y0; ty <= y1; ty++) {
                STile98* tile = &((STile98**)map->rows)[ty][x0];
                for (short tx = x0; tx <= x1; tile++, tx++) {
                    for (int i = 0; i < tile->count_d; i++) {
                        RGE_Action_Object* obj = tile->objs_14[i];
                        if (obj == skip)
                            continue;
                        if (obj->object_state_48 >= 7)
                            continue;
                        SObjType98* t = ((SObjType98*)obj->master_08);
                        if (t->f53 == 1)
                            continue;
                        unsigned char kind = t->kind_4;
                        if (kind == 0x50 && t->class_16 != 0x33 && t->class_16 != 0x36 && ((TRIBE_Building_Object*)obj)->field_21D)
                            continue;
                        if (mode == 1) {
                            if (kind == 0x46)
                                continue;
                        } else if (mode == 2) {
                            if (kind == 0x46 && obj->field_A4 > 0.0f)
                                continue;
                        }
                        float orx = t->rx_34;
                        float ory = t->ry_38;
                        float orz = t->rz_3c;
                        if (t->id_10 == 0x3b || (orz == 0.0f && kind == 0x50 && t->id_10 != 0x32))
                            orz = 1.0f;
                        if (orx > 0.0f && ory > 0.0f && orz > 0.0f && height_3c > 0.0f) {
                            float dx = obj->world_x_38 - x;
                            float dy = obj->world_y_3c - y;
                            if (dy < 0.0f)
                                dy = -dy;
                            if (dx < 0.0f)
                                dx = -dx;
                            if (dx < orx + w && ory + h > dy) {
                                if (out)
                                    *out = obj->id_04;
                                if (g_game_6645c4->gameMode_1D8 == 7) {
                                    SObjB98* o = ((SObjB98*)g_game_6645c4->world_41C->GetObject_5EA420(obj->id_04));
                                    int idx = g_game_6645c4->field_424;
                                    if (idx != -1 && o->type_8->kind_4 >= 0x46
                                        && o->CanUse_537330(g_game_6645c4->CurrentPlayer_41F840(), idx, 0) == 1)
                                        return 9;
                                }
                                return 6;
                            }
                        }
                    }
                }
            }
        }
    }
    return res;
}

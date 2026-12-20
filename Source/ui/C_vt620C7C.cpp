#include "ui/C_vt621200.hpp"
#include "C_vt620E50.hpp"
#include "C_vt621028.hpp"
#include "C_vt620F40.hpp"
#include "C_vt620D6C.hpp"
#include "C_vt620C7C.hpp"
#include "C_cluster_51FB60.hpp"

#include "ui/S47GetBulk.hpp"

// sub_474400 (VA 0x474400) - member getter: dword id of the object at +0xf8,
// bounded by its signed word count at +8; 0 for id -1 or out of range.
// S474400: C_vt620C7C::GetAct_474400 (ui/C_vt620C7C.hpp)

// sub_47A910 (VA 0x47A910, 0x11 bytes) - member: stores the arg byte at +0x5a
// only when the +0x5b flag byte is 0.
// S47A910: ui/C_vt620C7C.hpp

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

extern void sub_474AB0();

// 0x4778B0 — install the vtable at 0x621110 and forward to 0x474AB0.

// 0x476F60 — install the vtable at 0x621028 then forward.
extern char g_vt_621028;

#include "ui/C_vt620C7C_views.hpp"   // forwarder views shared with host/matched_pe_aliases.cpp

#include "ui/C_vt621028.hpp"

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x4771A0 — type-50 write 0x476350, then the byte at +0x16d.

// 0x477C60 — helper call then three-argument call on the subobject at +0xd0.

// 0x4745D0 — helper then two subobject appends at +0x100 and +0x104.
class Sc4745D0 {
public:
    void M_4745D0(int a1);
};
MATCH_FUNC(0x473CB0)
C_vt620C7C* C_vt620C7C::D_473CB0(int flags)
{
    ((Td474250*)this)->Other_474250();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x474250 — install the vtable at 0x620C7C and forward to 0x4778B0.
extern void sub_4778B0();
MATCH_FUNC(0x474250)
void S474250::M_474250()
{
    *(void**)this = (void*)0x620C7C;
    sub_4778B0();
}

MATCH_FUNC(0x474400)
int C_vt620C7C::GetAct_474400(short id)
{
    if (id != -1 && id < *(short*)((char*)(void*)actions_F8 + 8))
        return (*(int**)((char*)(void*)actions_F8 + 4))[id];
    return 0;
}
extern float g_62117c;
extern float g_61c584;

// 0x474260 — vtable +0x64: allocate a 0xC-byte object and construct it (the
// constructor is 58A130, which writes vtable 0x62AA3C and clears +4/+8).
class SNew474260 {
public:
    SNew474260();
    void* vptr_00;                // +0x00
    char pad_04[0xc - 4];
};

MATCH_FUNC(0x474260)
void* C_vt620C7C::MakeActList_474260()
{
    return new SNew474260();
}

// 0x4742C0 — vtable +0x1C (make): reuse a pooled object of this type when
// +0xB0 is set (its +4 slot re-initialises it), else new the 0x138-byte unit
// through its ctor 0x407AA0.
class SNew4742C0 {
public:
    SNew4742C0(C_vt620C7C* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x138 - 4];
};

MATCH_FUNC(0x4742C0)
void* C_vt620C7C::Make_4742C0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (recyclable_b0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->pool_8c->GetFree_5EA880(type_04);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew4742C0(this, arg, a2, a3, a4, 1);
}

// 0x474480 — vtable +0x04 override: copy base state through 477B50, then the
// +0xF8..+0x114 block of the same master object.
MATCH_FUNC(0x474480)
void C_vt620C7C::Update_474480(C_vt620C7C* src)
{
    Update_477B50(src);
    default_task_FC = src->default_task_FC;
    search_radius_100 = src->search_radius_100;
    work_rate_104 = src->work_rate_104;
    drop_site_108 = src->drop_site_108;
    drop_site2_10A = src->drop_site2_10A;
    task_swap_group_10C = src->task_swap_group_10C;
    attack_sound_110 = src->attack_sound_110;
    move_sound_114 = src->move_sound_114;
    actions_F8 = src->actions_F8;
}

// 0x474510 — vtable +0x08 override: id 0xd replaces +0x104, id 0x17 replaces
// +0x100; other ids go through base 477BD0.
MATCH_FUNC(0x474510)
void C_vt620C7C::Set_474510(float v, char id)
{
    if ((unsigned char)id != 0xd) {
        if ((unsigned char)id != 0x17) {
            Set_477BD0(v, id);
            return;
        }
        search_radius_100 = v;
    } else {
        work_rate_104 = v;
    }
}

// 0x474550 / 0x474590 — vtable +0xC/+0x10: add or multiply one of the two
// accumulator floats (+0x100 id 0x17, +0x104 id 0xD); other ids go through the
// 477C00/477C30 dispatchers (method slots of this same object).
MATCH_FUNC(0x474550)
void C_vt620C7C::Add_474550(float v, int id)
{
    if ((unsigned char)id != 0xd) {
        if ((unsigned char)id != 0x17) {
            Add_477C00(v, id);
            return;
        }
        search_radius_100 += v;
    } else {
        work_rate_104 += v;
    }
}

MATCH_FUNC(0x474590)
void C_vt620C7C::Mul_474590(float v, int id)
{
    if ((unsigned char)id != 0xd) {
        if ((unsigned char)id != 0x17) {
            Mul_477C30(v, id);
            return;
        }
        search_radius_100 *= v;
    } else {
        work_rate_104 *= v;
    }
}

// 0x4746F0 — vtable +0x30 override: when the sound manager at +0x110 exists,
// play item 1 (mode 1, pan 0, volume 0) with civ/player bytes from the arg or
// -1/-1 when there is no arg.
MATCH_FUNC(0x4746F0)
void C_vt620C7C::PlayAttackSound_4746F0(int a1)
{
    if (!attack_sound_110)
        return;
    if (a1)
        attack_sound_110->Play_51FF10(1, 0, 0, *(unsigned char*)(a1 + 0x155),
                               *(unsigned char*)(a1 + 0xa1));
    else
        attack_sound_110->Play_51FF10(1, 0, 0, -1, -1);
}

// 0x474610 — save: the base block (0x477C90), then +0xFC..+0x10C, the two
// sound-manager ids (-1 when absent) and +0x118.
MATCH_FUNC(0x474610)
void C_vt620C7C::Save_474610(int fd)
{
    short id1 = -1;
    short id2 = -1;
    Save_477C90(fd);
    if (attack_sound_110)
        id1 = attack_sound_110->id_0c;
    if (move_sound_114)
        id2 = move_sound_114->id_0c;
    sub_4BEBD0(fd, &default_task_FC, 2);
    sub_4BEBD0(fd, &search_radius_100, 4);
    sub_4BEBD0(fd, &work_rate_104, 4);
    sub_4BEBD0(fd, &drop_site_108, 2);
    sub_4BEBD0(fd, &drop_site2_10A, 2);
    sub_4BEBD0(fd, &task_swap_group_10C, 1);
    sub_4BEBD0(fd, &id1, 2);
    sub_4BEBD0(fd, &id2, 2);
    sub_4BEBD0(fd, &run_pattern_118, 1);
}

// 0x474740 — vtable +0x34 override: same gate on the +0x114 sound manager.
MATCH_FUNC(0x474740)
void C_vt620C7C::PlayMoveSound_474740(int a1)
{
    if (!move_sound_114)
        return;
    if (a1)
        move_sound_114->Play_51FF10(1, 0, 0, *(unsigned char*)(a1 + 0x155),
                               *(unsigned char*)(a1 + 0xa1));
    else
        move_sound_114->Play_51FF10(1, 0, 0, -1, -1);
}


void Sc4745D0::M_4745D0(int a1)
{
    ((Ta477C60*)this)->Other_477C60(a1);
    sub_4BEBD0(a1, (char*)this + 0x100, 4);
    sub_4BEBD0(a1, (char*)this + 0x104, 4);
}
#include "ui/C_vt620D6C.hpp"
MATCH_FUNC(0x474820)
C_vt620D6C* C_vt620D6C::D_474820(int flags)
{
    (this)->Dtor_474AB0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x474AB0 — install the vtable at 0x620D6C and forward to 0x4791D0.
extern void sub_4791D0();
MATCH_FUNC(0x474AB0)
void C_vt620D6C::Dtor_474AB0()
{
    *(void**)this = (void*)0x620D6C;
    sub_4791D0();
}

// 0x474AC0 — vtable +0x1C (make): pooled object when +0xB0 is set, else new
// the 0xA8-byte object through its ctor 0x419FA0.
class SNew474AC0 {
public:
    SNew474AC0(C_vt620D6C* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0xa8 - 4];
};

MATCH_FUNC(0x474AC0)
void* C_vt620D6C::Make_474AC0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (recyclable_b0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->pool_8c->GetFree_5EA880(type);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew474AC0(this, arg, a2, a3, a4, 1);
}

// 0x474CB0 — helper call then three-argument call on the subobject at +0xc4.
#include "ui/C_vt621200.hpp"
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
MATCH_FUNC(0x474CB0)
void Sb474CB0::M_474CB0(int a1)
{
    ((C_vt621200*)this)->Save_479A30(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}

// 0x474CE0 — helper call then three-argument call on the subobject at +0xc4.
#include "ui/C_vt621200.hpp"
MATCH_FUNC(0x474CE0)
void Sb474CE0::M_474CE0(int a1)
{
    ((C_vt621200*)this)->SaveAll_479B10(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}

MATCH_FUNC(0x474D70)
C_vt620E50* C_vt620E50::D_474D70(int flags)
{
    Dtor_475980();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4759D0 — vtable +0x1C (make): pooled object when +0xB0 is set, else new
// the 0x170-byte object through its ctor 0x434740.
class SNew4759D0 {
public:
    SNew4759D0(C_vt620E50* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x170 - 4];
};

MATCH_FUNC(0x4759D0)
void* C_vt620E50::Make_4759D0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (recyclable_b0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->pool_8c->GetFree_5EA880(type_04);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew4759D0(this, arg, a2, a3, a4, 1);
}
#include "ui/C_vt620F40.hpp"
MATCH_FUNC(0x476750)
C_vt620F40* C_vt620F40::D_476750(int flags)
{
    (this)->Dtor_4769A0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4769A0 — install the vtable at 0x620F40 and forward to 0x474AB0.
extern void sub_474AB0();
MATCH_FUNC(0x4769A0)
void C_vt620F40::Dtor_4769A0()
{
    *(void**)this = (void*)0x620F40;
    sub_474AB0();
}

// 0x476B00 — thiscall forwarder to 0x474C00.
class T474C00 {
public:
    void Update_474C00(int a1);
};
MATCH_FUNC(0x476B00)
void C_vt620F40::Update_476B00(int a1)
{
    ((T474C00*)this)->Update_474C00(a1);
}

// 0x476B10 — thiscall forwarder to 0x474CB0.
MATCH_FUNC(0x476B10)
void C_vt620F40::Save_476B10(int a1)
{
    ((T474CB0*)this)->Other_474CB0(a1);
}

// 0x476B20 — thiscall forwarder to 0x474CE0.
MATCH_FUNC(0x476B20)
void C_vt620F40::SaveAll_476B20(int a1)
{
    ((T474CE0*)this)->Other_474CE0(a1);
}

MATCH_FUNC(0x476B90)
C_vt621028* C_vt621028::D_476B90(int flags)
{
    (this)->Dtor_476F60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x476F60)
void C_vt621028::Dtor_476F60()
{
    *(void**)this = &g_vt_621028;
    Dtor_475980();
}

// 0x476F70 — vtable +0x1C (make): pooled object when +0xB0 is set, else new
// the 0x180-byte object through its ctor 0x4878C0.
class SNew476F70 {
public:
    SNew476F70(C_vt621028* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x180 - 4];
};

MATCH_FUNC(0x476F70)
void* C_vt621028::Make_476F70(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (recyclable_b0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->pool_8c->GetFree_5EA880(type_04);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew476F70(this, arg, a2, a3, a4, 1);
}
MATCH_FUNC(0x4771A0)
void C_vt621028::Write_4771A0(int a1)
{
    Write_476350(a1);
    sub_4BEBD0(a1, (char*)this + 0x16d, 1);
}
MATCH_FUNC(0x4778B0)
void C_vt621110::Dtor_4778B0()
{
    *(void**)this = (void*)0x621110;
    sub_474AB0();
}
MATCH_FUNC(0x477C60)
void Sb477C60::M_477C60(int a1)
{
    ((Ta474CB0*)this)->Other_474CB0(a1);
    sub_4BEBD0(a1, (char*)this + 0xd0, 4);
}

#include "ui/C_vt621200.hpp"
MATCH_FUNC(0x477DD0)
C_vt621200* C_vt621200::D_477DD0(int flags)
{
    this->Dtor_4791D0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x47A910)
void S47A910::M_47A910(unsigned char v)
{
    if (*(unsigned char*)((char*)this + 0x5b) == 0)
        *(unsigned char*)((char*)this + 0x5a) = v;
}

struct S47A930Grid {
    char pad_00[8];
    int f8;                       // +0x08
    int fc;                       // +0x0C
};
struct S47A930Arg {
    char pad_00[0x34];
    S47A930Grid* grid_34;         // +0x34
};
extern float g_62128c;
extern float g_61c588;
extern float g_61c598;

// 0x47A930 — clamp the passed x/y floats into the tile bounds derived from the
// arg's grid ints, then quantise them to tile centres when the radius is
// integral (the +0x34/+0x38 radii). Returns 1.
// q is loaded after the deltas: loaded before dy, arg's home is free for dy and the
// dy/bound_y slots swap. The integral-radius test is one expression; a separate
// `short r` local lets VC6 keep the radius on x87 across the ftol.
MATCH_FUNC(0x47A930)
char C_vt621110::Snap_47A930(float* px, float* py, S47A930Arg* arg, char flag)
{
    float dx = *px - radius_x_34;
    float dy = *py - radius_y_38;
    float top_x = *px + radius_x_34;
    float top_y = radius_y_38 + *py;
    S47A930Grid* q = *(S47A930Grid**)((char*)arg + 0x34);
    float bound_x = (float)q->f8 - g_62128c;
    float bound_y = (float)q->fc - g_62128c;
    if (dx < g_61c584) {
        float nd = -dx;
        top_x += nd;
        *px += nd;
    }
    if (dy < g_61c584) {
        float nd = -dy;
        top_y += nd;
        *py += nd;
    }
    if (top_x >= bound_x)
        *px += bound_x - top_x;
    if (top_y >= bound_y)
        *py += bound_y - top_y;
    if (flag) {
        if (radius_x_34 - (short)radius_x_34 == g_61c584) {
            short r2 = (short)*px;
            float v = (float)r2;
            if (*px - v > g_61c588)
                v += g_61c598;
            *px = v;
        } else {
            *px = (float)((short)*px) + g_61c588;
        }
        if (radius_y_38 - (short)radius_y_38 == g_61c584) {
            short r2 = (short)*py;
            float v = (float)r2;
            if (*py - v > g_61c588)
                v += g_61c598;
            *py = v;
        } else {
            *py = (float)((short)*py) + g_61c588;
        }
    }
    return 1;
}

MATCH_FUNC(0x47ADA0)
int S47GetBulk::Get_47ADA0()
{
    return *(int*)((char*)this + 0xa8);
}


// 0x477C90 — vtable +0x14: serialize node ids (+0xC8/+0xCC at +0x72, or -1)
// then the raw +0xD0..+0xF4 state block through cdecl 0x4BEBD0.
// `short` locals give the raw `mov ax`/`mov cx` field loads; the ternaries share
// the -1 register between the two ids.
MATCH_FUNC(0x477C90)
void C_vt621110::Save_477C90(int stream)
{
    short c8 = walk_graphic_C8 ? walk_graphic_C8->field_72 : -1;
    short cc = run_graphic_CC ? run_graphic_CC->field_72 : -1;
    ((T474CE0*)this)->M_474CE0(stream);
    sub_4BEBD0(stream, &c8, 2);
    sub_4BEBD0(stream, &cc, 2);
    sub_4BEBD0(stream, &turn_speed_D0, 4);
    sub_4BEBD0(stream, &old_size_class_D4, 1);
    sub_4BEBD0(stream, &trail_unit_D6, 2);
    sub_4BEBD0(stream, &trail_options_D8, 1);
    sub_4BEBD0(stream, &trail_spacing_DC, 4);
    sub_4BEBD0(stream, &old_move_algorithm_E0, 1);
    sub_4BEBD0(stream, &turn_radius_E4, 4);
    sub_4BEBD0(stream, &turn_radius_speed_E8, 4);
    sub_4BEBD0(stream, &max_yaw_moving_EC, 4);
    sub_4BEBD0(stream, &stationary_yaw_time_F0, 4);
    sub_4BEBD0(stream, &max_yaw_stationary_F4, 4);
}

// 0x477AA0 — vtable +0x60: store the radius and its reciprocal (or the max
// float when zero). The constants are literals: the rdata globals
// (0x61C584 = 0.0f, 0x62117C = 2*pi) alias the +0xF0 store and keep the
// compare below it.
MATCH_FUNC(0x477AA0)
void C_vt621110::SetStationaryYawTime_477AA0(float v)
{
    stationary_yaw_time_F0 = v;
    if (v == 0.0f)
        max_yaw_stationary_F4 = 3.40282347e38f;
    else
        max_yaw_stationary_F4 = 6.2831855f / v;
}

// sub_47A080 (vtable slot +0x24): placement check for this master at (x, y).
// Returns 0 = ok, 1 = foundation/border terrain missing, 2 = impassable terrain,
// 3 = terrain mode (shore/flat/elevation) rejects, 5 = not explored, 6 = blocked by
// an object (id written to *out_id), 7 = footprint outside the map.
struct S47A080Tile {              // 0x1C bytes
    unsigned char pad_00[4];
    unsigned char kind_04;        // +0x04
    unsigned char terrain_05;     // +0x05
    unsigned char elevation_06;   // +0x06
    unsigned char pad_07[0x0D - 0x07];
    unsigned char obj_count_0D;   // +0x0D
    unsigned char pad_0E[0x14 - 0x0E];
    S47A080Obj** objs_14;         // +0x14
    unsigned char pad_18[4];
};
struct S47A080Map {
    char pad_00[8];
    int width_08;                 // +0x08
    int height_0C;                // +0x0C
    char pad_10[0x8E8C - 0x10];
    S47A080Tile** rows_8E8C;      // +0x8E8C
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class S47A080Visible {
public:
    char Check_5DDB50(int x, int y);
};
struct S47A080Player {
    char pad_00[0x88];
    S47A080Visible* visible_88;   // +0x88
    C_vt62D238* world_8C;       // +0x8C
};
struct S47A080Obj {
    char pad_00[4];
    int id_04;                    // +0x04
    C_vt621110* master_08;        // +0x08
    char pad_0C[0x38 - 0x0C];
    float x_38;                   // +0x38
    float y_3C;                   // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char state_48;       // +0x48
};

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// WIP: structure matches; register allocation differs (orig keeps this in ebx /
// tx0 in edi / xa,xb in ebp,ebx at entry, we pick ebp/ebx/stack), and the master
// height in section 4 is x87-resident in orig but spilled in ours.
// WIP: 214 instructions differ (was 342; permute: decl reorders w/h/ty0/top/y1, inline temp ta, swapped xa/xb/ya/yb stores, comm swaps, paren removes/restores, split reassigned t into t_s1, swapped mry/mh decls; cleaned blank line, dead t_s1 restore, tx0 paren; kept t_s1 init and mh paren for gain). Left: register/scheduling differences.
WIP_FUNC(0x47A080)
char C_vt621110::CheckPlacement_47A080(S47A080Player* player, float x, float y, int* out_id,
                                       char check_visible, char check_terrain, int unused6,
                                       char use_alt_radius, char ignore_height, char check_objects,
                                       S47A080Obj* skip, int unused11)
{
    float* tbl = ((float**)player->world_8C->tbl_60)[terrain_table_6E];
    S47A080Map* map = ((S47A080Map*)player->world_8C->map_34);
    float sx, sy;
    if (use_alt_radius) {
        sx = alt_radius_x_64;
        sy = alt_radius_y_68;
    } else {
        sx = radius_x_34;
        sy = radius_y_38;
    }
    float x0 = x - sx;
    float y0 = y - sy;
    float x1 = sx + x - 0.001f;
    int w, h;
    float y1 = sy + y - 0.001f;
    if (x0 < 0.0f || (w = map->width_08) <= x1 || y0 < 0.0f || (h = map->height_0C) <= y1)
        return 7;

    short tx0 = (short)x0;
    short ty0 = (short)y0;
    short tx1 = (short)x1;
    short ty1 = (short)y1;

    short xa, xb, ya, yb;
    if (foundation_a_60 < 0 && foundation_b_62 < 0) {
        xa = tx0;
        yb = ty1;
        ya = ty0;
        xb = tx1;
    } else {
        ya = (short)y;
        xa = (short)x;
        short t = map->rows_8E8C[ya][xa].terrain_05;
        if (t != foundation_a_60 && t != foundation_b_62)
            return 1;
        yb = ya;
        xb = xa;
    }

    char found_a = 0;
    char found_b = 0;
    short ba = border_terrain_a_5C;
    if (ba >= 0 || border_terrain_b_5E >= 0) {
        short top = ya - 1;
        short left = xa - 1;
        short i;
        if (top >= 0 && xa <= xb) {
            for (i = xa; i <= xb; i++) {
                short t = map->rows_8E8C[top][i].terrain_05;
                if (t == ba)
                    found_a = 1;
                if (border_terrain_b_5E == t)
                    found_b = 1;
            }
        }
        short right = xb + 1;
        if (right < w && ya <= yb) {
            for (i = ya; i <= yb; i++) {
                short t = map->rows_8E8C[i][right].terrain_05;
                if (t == ba)
                    found_a = 1;
                if (t == border_terrain_b_5E)
                    found_b = 1;
            }
        }
        short bottom = yb + 1;
        if (bottom < h && xb >= xa) {
            for (i = xb; i >= xa; i--) {
                short t = map->rows_8E8C[bottom][i].terrain_05;
                if (t == ba)
                    found_a = 1;
                if (t == border_terrain_b_5E)
                    found_b = 1;
            }
        }
        if (left >= 0 && yb >= ya) {
            for (i = yb; i >= ya; i--) {
                short t = map->rows_8E8C[i][left].terrain_05;
                if (t == ba)
                    found_a = 1;
                if (t == border_terrain_b_5E)
                    found_b = 1;
            }
        }
        if (!found_a && !found_b)
            return 1;
    }

    char visible = 0;
    short elev = map->rows_8E8C[ty1][tx0].elevation_06;
    short elev_lo = elev - 1;
    short elev_hi = elev + 1;
    short cx, cy;
    for (cx = tx0; cx <= tx1; cx++) {
        for (cy = ty0; cy <= ty1; cy++) {
            if (id_10 == 0x299 || id_10 == 0x29a) {
                if (cx - tx0 != cy - ty0)
                    continue;
            } else if (id_10 == 0x2a1 || id_10 == 0x2a2) {
                if (cy - ty0 != tx1 - cx)
                    continue;
            }
            if (tbl[map->rows_8E8C[cy][cx].terrain_05] <= 0.05f)
                return 2;
            if (check_visible) {
                if (g_6645c4->gameMode_1D8 == 7 ||
                    player->visible_88->Check_5DDB50(cx, cy))
                    visible = 1;
            }
            if (check_terrain) {
                short kind = map->rows_8E8C[cy][cx].kind_04;
                short el = map->rows_8E8C[cy][cx].elevation_06;
                switch (terrain_mode_6C) {
                case 3:
                    if (cx == tx0 || cy == ty1) {
                        if (el < elev_lo || el > elev_hi)
                            return 3;
                    }
                    break;
                case 2:
                    if (kind != 0)
                        return 3;
                    break;
                case 1:
                    if (kind != 0 && kind != 5 && kind != 7 && 6 != kind && kind != 8)
                        return 3;
                    break;
                }
            }
        }
    }
    if (check_visible == 1 && !visible)
        return 5;

    if (sx <= 0.0f && sy <= 0.0f)
        return 0;

    tx0 = (short)(x - 8.0f);
    ty0 = (short)(y - 8.0f);
    tx1 = (short)(x + 8.0f);
    ty1 = (short)(y + 8.0f);
    if (tx0 < 0)
        tx0 = 0;
    if (tx1 >= map->width_08)
        tx1 = map->width_08 - 1;
    if (ty0 < 0)
        ty0 = 0;
    if (ty1 >= map->height_0C)
        ty1 = map->height_0C - 1;
    if (id_10 == 0x3b)
        height_3c = 1.0f;
    if (check_objects && (ignore_height || height_3c > 0.0f)) {
        for (cy = ty0; cy <= ty1; cy++) {
            S47A080Tile* t = &map->rows_8E8C[cy][tx0];
            S47A080Tile* t_s1 = t;
            for (cx = tx0; cx <= tx1; cx++, t_s1++) {
                if (t_s1->obj_count_0D) {
                    for (int i = 0; i < t_s1->obj_count_0D; i++) {
                        S47A080Obj* o = t_s1->objs_14[i];
                        if (o == skip)
                            continue;
                        if (o->state_48 >= 7)
                            continue;
                        C_vt621110* m = o->master_08;
                        if (1 == m->can_be_built_on_53)
                            continue;
                        float mrx = m->radius_x_34;
                        float mh = (m->height_3c);
                        float mry = m->radius_y_38;
                        if (0x3b == m->id_10 || cls_16 == 0xf && m->cls_16 == 0x31 ||
                            (mh == 0.0f && m->type_04 == 0x50 && m->id_10 != 0x32))
                            mh = 1.0f;
                        if (mrx <= 0.0f || mry <= 0.0f)
                            continue;
                        if (mh <= 0.0f)
                            continue;
                        if (height_3c <= 0.0f)
                            continue;
                        float dx = o->x_38 - x;
                        float dy = o->y_3C - y;
                        if (dy < 0.0f)
                            dy = -dy;
                        if (dx < 0.0f)
                            dx = -dx;
                        if (dx < mrx + sx && dy < mry + sy) {
                            if (out_id)
                                *out_id = o->id_04;
                            return 6;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// 0x47AAE0 — footprint corners: snap (x, y) to the tile fraction plus the
// +0x34/+0x38 radii, then project the four corners (x,y), (x-2rx,y),
// (x-2rx,y-2ry), (x,y-2ry) to screen with the map's +0x8EB4/+0x8EB2 tile
// half-width/height. Returns 1.
struct S47AAE0Map {
    char pad_00[0x8eb2];
    short h_8eb2;                 // +0x8EB2 tile half-height
    short w_8eb4;                 // +0x8EB4 tile half-width
};
struct S47AAE0Tbl {
    char pad_00[0x34];
    S47AAE0Map* map_34;           // +0x34
};

MATCH_FUNC(0x47AAE0)
char C_vt621110::Footprint_47AAE0(void* tbl, float x, float y, short* a, short* b, short* c,
                                  short* d, short* e, short* f, short* g, short* h)
{
    float fx = x - (short)x + radius_x_34;
    float fy = y - (short)y + radius_y_38;
    short w = ((S47AAE0Tbl*)tbl)->map_34->w_8eb4;
    short hh = ((S47AAE0Tbl*)tbl)->map_34->h_8eb2;
    *a = (short)((fy + fx) * w);
    *b = (short)((fy + 1.0 - fx) * hh);
    fx = fx - (radius_x_34 + radius_x_34);
    *c = (short)((fy + fx) * w);
    *d = (short)((fy + 1.0 - fx) * hh);
    float y2 = fy - (radius_y_38 + radius_y_38);
    *e = (short)((y2 + fx) * w);
    *f = (short)((y2 + 1.0 - fx) * hh);
    fx += radius_x_34 + radius_x_34;
    *g = (short)((y2 + fx) * w);
    *h = (short)((y2 + 1.0 - fx) * hh);
    return 1;
}

// 0x47AC40 — vtable +0x38: draw the standing graphic (+0x18) at (sx, sy), then
// when outline is set queue the +0xB8/+0xBC footprint diamond on the 0x7407B0
// draw list (kind 1, colour byte).
class T47AC40Shape {
public:
    int Draw_525D20(int frame, int a2, int x1, int y1, int x0, int y0, void* pal, void* area,
                    unsigned char a9);
};
class T47AC40Map {
public:
    void ToScreen_482270(short* sx, short* sy, float x, float y, float z, short ox, short oy);
};
class T47AC40List {
public:
    void* Add_5DC8F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                     int a10, int a11, int a12, int a13);
};
extern T47AC40List* g_7407b0;
extern int g_7407a8;

// WIP: frame-slot assignment only (348 bytes either way). The original keeps w
// (+0xB8) at [ebp-0xC] and reuses it for -w, h at [-8], -h in the saved-this
// slot, and puts y0 in the dead `outline` home; with w/h/-h computed lazily
// ours gets a 0xC frame and parks w in a param home, and with eager nh/nw
// (below) the frame is right but w lands in `pal`'s home and -w gets its own
// slot (29 lines). Tried declaration orders (8), field reads vs locals,
// -h/-w locals at 5 positions, int sy local, map load order; permute.py: none.
// W8-6: inline -h/-w args (CSE temps): instruction shape exact, frame 0xC (42).
// WIP: 20 instructions differ (was 22; permute: moved nw = -w after the first ToScreen call). Left: frame-slot assignment (w/h/-h homes) and lazy nh/nw register/slot choices.
WIP_FUNC(0x47AC40)
void C_vt621110::Outline_47AC40(void* area, short sx, short sy, void* pal, int frame, int a6,
                                int outline, unsigned char color)
{
    if (!standing_graphic_18)
        return;
    ((T47AC40Shape*)(void*)standing_graphic_18)->Draw_525D20(frame, a6, sx, sy, sx, sy, pal, area, 10);
    if (!outline)
        return;
    short x0, y0, x1, y1, x2, y2, x3, y3;
    T47AC40Map* map = ((T47AC40Map*)g_6645c4->world_41C->map_34);
    float w = outline_x_b8;
    float h = outline_y_bc;
    float nh = -h;
    map->ToScreen_482270(&x0, &y0, w, nh, 0.0f, sx, sy);
    float nw = -w;
    map->ToScreen_482270(&x1, &y1, w, h, 0.0f, sx, sy);
    map->ToScreen_482270(&x2, &y2, nw, h, 0.0f, sx, sy);
    map->ToScreen_482270(&x3, &y3, nw, nh, 0.0f, sx, sy);
    g_7407b0->Add_5DC8F0(1, sy, x0, y0, x1, y1, x2, y2, x3, y3, 0xb, color, g_7407a8);
}

// 0x47ADB0 — vtable +0x2C: sum the signed 16-bit values in the arg's +0x12C
// array (stride 4, starting +2) when the +0x128 count is positive, keeping only
// entries above g_61c690; clamp to 1.0 when below g_61c948, return (int)total.
struct S47ADB0Arg {
    char pad_00[0x128];
    short field_128;              // +0x128 count
    char pad_12A[0x12C - 0x12A];
    int* field_12C;               // +0x12C array
};
extern double g_61c690;
extern double g_61c948;
extern float g_61c598;

MATCH_FUNC(0x47ADB0)
int C_vt621110::Damage_47ADB0(S47ADB0Arg* arg)
{
    float total = g_61c584;
    int count = arg->field_128;
    int* values = arg->field_12C;
    if (values && count > 0) {
        int* q = (int*)((char*)values + 2);
        do {
            int v = *(short*)q;
            float f = (float)v;
            if (f > g_61c690)
                total += f;
            q = (int*)((char*)q + 4);
        } while (--count);
    }
    if (total < g_61c948)
        total = g_61c598;
    return (int)total;
}

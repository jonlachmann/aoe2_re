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
// S474400: RGE_Master_Action_Object::GetAct_474400 (ui/C_vt620C7C.hpp)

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
RGE_Master_Action_Object* RGE_Master_Action_Object::D_473CB0(int flags)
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
int RGE_Master_Action_Object::GetAct_474400(short id)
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
void* RGE_Master_Action_Object::MakeActList_474260()
{
    return new SNew474260();
}

// 0x4742C0 — vtable +0x1C (make): reuse a pooled object of this type when
// +0xB0 is set (its +4 slot re-initialises it), else new the 0x138-byte unit
// through its ctor 0x407AA0.
class SNew4742C0 {
public:
    SNew4742C0(RGE_Master_Action_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x138 - 4];
};

MATCH_FUNC(0x4742C0)
void* RGE_Master_Action_Object::Make_4742C0(S4778C0Arg* arg, int a2, int a3, int a4)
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
void RGE_Master_Action_Object::Update_474480(RGE_Master_Action_Object* src)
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
void RGE_Master_Action_Object::Set_474510(float v, char id)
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
void RGE_Master_Action_Object::Add_474550(float v, int id)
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
void RGE_Master_Action_Object::Mul_474590(float v, int id)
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
void RGE_Master_Action_Object::PlayAttackSound_4746F0(int a1)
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
void RGE_Master_Action_Object::Save_474610(int fd)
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
void RGE_Master_Action_Object::PlayMoveSound_474740(int a1)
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

// 0x474AB0 — install the vtable at 0x620D6C and forward to 0x4791D0.
extern void sub_4791D0();

// 0x474AC0 — vtable +0x1C (make): pooled object when +0xB0 is set, else new
// the 0xA8-byte object through its ctor 0x419FA0.
class SNew474AC0 {
public:
    SNew474AC0(RGE_Master_Animated_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0xa8 - 4];
};

// 0x474CB0 — helper call then three-argument call on the subobject at +0xc4.
#include "ui/C_vt621200.hpp"
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x474CE0 — helper call then three-argument call on the subobject at +0xc4.
#include "ui/C_vt621200.hpp"

// 0x4759D0 — vtable +0x1C (make): pooled object when +0xB0 is set, else new
// the 0x170-byte object through its ctor 0x434740.
class SNew4759D0 {
public:
    SNew4759D0(RGE_Master_Combat_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x170 - 4];
};

#include "ui/C_vt620F40.hpp"

// 0x4769A0 — install the vtable at 0x620F40 and forward to 0x474AB0.
extern void sub_474AB0();

// 0x476B00 — thiscall forwarder to 0x474C00.
class T474C00 {
public:
    void Update_474C00(int a1);
};

// 0x476F70 — vtable +0x1C (make): pooled object when +0xB0 is set, else new
// the 0x180-byte object through its ctor 0x4878C0.
class SNew476F70 {
public:
    SNew476F70(RGE_Master_Missile_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x180 - 4];
};

#include "ui/C_vt621200.hpp"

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
#include "engine-late/C_vt62D238.hpp"   // folded: S47A080World, T47AC40World
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710
struct S47A080Player {
    char pad_00[0x88];
    VisGrid* visible_88;   // +0x88
    RGE_Game_World* world_8C;       // +0x8C
};
struct S47A080Obj {
    char pad_00[4];
    int id_04;                    // +0x04
    RGE_Master_Moving_Object* master_08;        // +0x08
    char pad_0C[0x38 - 0x0C];
    float x_38;                   // +0x38
    float y_3C;                   // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char state_48;       // +0x48
};

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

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

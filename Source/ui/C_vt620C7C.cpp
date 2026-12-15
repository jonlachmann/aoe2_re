#include "ui/S4781E0.hpp"
#include "C_vt620E50.hpp"
#include "C_vt621028.hpp"
#include "C_vt620F40.hpp"
#include "C_vt620D6C.hpp"
#include "C_vt620C7C.hpp"
#include "C_cluster_51FB60.hpp"

#include "ui/S47GetBulk.hpp"

// sub_474400 (VA 0x474400) - member getter: dword id of the object at +0xf8,
// bounded by its signed word count at +8; 0 for id -1 or out of range.
// S474400: C_vt620C7C::M_474400 (ui/C_vt620C7C.hpp)

// sub_47A910 (VA 0x47A910, 0x11 bytes) - member: stores the arg byte at +0x5a
// only when the +0x5b flag byte is 0.
// S47A910: ui/C_vt620C7C.hpp

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

extern void sub_474AB0();

// 0x4778B0 — install the vtable at 0x621110 and forward to 0x474AB0.

// 0x476F60 — install the vtable at 0x621028 then forward.
extern char g_vt_621028;
#include "ui/T475980.hpp"

#include "ui/C_vt620C7C_views.hpp"   // forwarder views shared with host/matched_pe_aliases.cpp

class Td475980 {
public:
    void Other_475980();
};

class Td476f60 {
public:
    void Other_476f60();
};

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x4771A0 — helper call then three-argument call on the subobject at +0x16d.
#include "ui/Ta476350.hpp"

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
int C_vt620C7C::M_474400(short id)
{
    if (id != -1 && id < *(short*)((char*)field_F8 + 8))
        return (*(int**)((char*)field_F8 + 4))[id];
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
void* C_vt620C7C::Vt_474260()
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
void* C_vt620C7C::Vt_4742C0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (field_B0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->field_8c->M_5EA880(type_04);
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
void C_vt620C7C::Vt_474480(C_vt620C7C* src)
{
    Vt_477B50(src);
    field_FC = src->field_FC;
    field_100 = src->field_100;
    field_104 = src->field_104;
    field_108 = src->field_108;
    field_10A = src->field_10A;
    field_10C = src->field_10C;
    field_110 = src->field_110;
    field_114 = src->field_114;
    field_F8 = src->field_F8;
}

// 0x474510 — vtable +0x08 override: id 0xd replaces +0x104, id 0x17 replaces
// +0x100; other ids go through base 477BD0.
MATCH_FUNC(0x474510)
void C_vt620C7C::Vt_474510(float v, char id)
{
    if ((unsigned char)id != 0xd) {
        if ((unsigned char)id != 0x17) {
            Vt_477BD0(v, id);
            return;
        }
        field_100 = v;
    } else {
        field_104 = v;
    }
}

// 0x474550 / 0x474590 — vtable +0xC/+0x10: add or multiply one of the two
// accumulator floats (+0x100 id 0x17, +0x104 id 0xD); other ids go through the
// 477C00/477C30 dispatchers (method slots of this same object).
MATCH_FUNC(0x474550)
void C_vt620C7C::Vt_474550(float v, int id)
{
    if ((unsigned char)id != 0xd) {
        if ((unsigned char)id != 0x17) {
            Vt_477C00(v, id);
            return;
        }
        field_100 += v;
    } else {
        field_104 += v;
    }
}

MATCH_FUNC(0x474590)
void C_vt620C7C::Vt_474590(float v, int id)
{
    if ((unsigned char)id != 0xd) {
        if ((unsigned char)id != 0x17) {
            Vt_477C30(v, id);
            return;
        }
        field_100 *= v;
    } else {
        field_104 *= v;
    }
}

// 0x4746F0 — vtable +0x30 override: when the sound manager at +0x110 exists,
// play item 1 (mode 1, pan 0, volume 0) with civ/player bytes from the arg or
// -1/-1 when there is no arg.
MATCH_FUNC(0x4746F0)
void C_vt620C7C::Vt_4746F0(int a1)
{
    if (!field_110)
        return;
    if (a1)
        field_110->Play_51FF10(1, 0, 0, *(unsigned char*)(a1 + 0x155),
                               *(unsigned char*)(a1 + 0xa1));
    else
        field_110->Play_51FF10(1, 0, 0, -1, -1);
}

// 0x474610 — save: the base block (0x477C90), then +0xFC..+0x10C, the two
// sound-manager ids (-1 when absent) and +0x118.
MATCH_FUNC(0x474610)
void C_vt620C7C::Save_474610(int fd)
{
    short id1 = -1;
    short id2 = -1;
    Vt_477C90(fd);
    if (field_110)
        id1 = field_110->field_0c;
    if (field_114)
        id2 = field_114->field_0c;
    sub_4BEBD0(fd, &field_FC, 2);
    sub_4BEBD0(fd, &field_100, 4);
    sub_4BEBD0(fd, &field_104, 4);
    sub_4BEBD0(fd, &field_108, 2);
    sub_4BEBD0(fd, &field_10A, 2);
    sub_4BEBD0(fd, &field_10C, 1);
    sub_4BEBD0(fd, &id1, 2);
    sub_4BEBD0(fd, &id2, 2);
    sub_4BEBD0(fd, &field_118, 1);
}

// 0x474740 — vtable +0x34 override: same gate on the +0x114 sound manager.
MATCH_FUNC(0x474740)
void C_vt620C7C::Vt_474740(int a1)
{
    if (!field_114)
        return;
    if (a1)
        field_114->Play_51FF10(1, 0, 0, *(unsigned char*)(a1 + 0x155),
                               *(unsigned char*)(a1 + 0xa1));
    else
        field_114->Play_51FF10(1, 0, 0, -1, -1);
}


void Sc4745D0::M_4745D0(int a1)
{
    ((Ta477C60*)this)->Other_477C60(a1);
    sub_4BEBD0(a1, (char*)this + 0x100, 4);
    sub_4BEBD0(a1, (char*)this + 0x104, 4);
}
class Td474ab0 {
public:
    void Other_474ab0();
};
MATCH_FUNC(0x474820)
C_vt620D6C* C_vt620D6C::D_474820(int flags)
{
    ((Td474ab0*)this)->Other_474ab0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x474AB0 — install the vtable at 0x620D6C and forward to 0x4791D0.
extern void sub_4791D0();
MATCH_FUNC(0x474AB0)
void C_vt620D6C::M_474AB0()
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
void* C_vt620D6C::Vt_474AC0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (fb0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->field_8c->M_5EA880(type);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew474AC0(this, arg, a2, a3, a4, 1);
}

// 0x474CB0 — helper call then three-argument call on the subobject at +0xc4.
class Ta479A30 {
public:
    void Other_479A30(int a1);
};
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
MATCH_FUNC(0x474CB0)
void Sb474CB0::M_474CB0(int a1)
{
    ((Ta479A30*)this)->Other_479A30(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}

// 0x474CE0 — helper call then three-argument call on the subobject at +0xc4.
class Ta479B10 {
public:
    void Other_479B10(int a1);
};
MATCH_FUNC(0x474CE0)
void Sb474CE0::M_474CE0(int a1)
{
    ((Ta479B10*)this)->Other_479B10(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}

MATCH_FUNC(0x474D70)
C_vt620E50* C_vt620E50::D_474D70(int flags)
{
    ((Td475980*)this)->Other_475980();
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
void* C_vt620E50::Vt_4759D0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (field_B0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->field_8c->M_5EA880(type_04);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew4759D0(this, arg, a2, a3, a4, 1);
}
class Td4769a0 {
public:
    void Other_4769a0();
};
MATCH_FUNC(0x476750)
C_vt620F40* C_vt620F40::D_476750(int flags)
{
    ((Td4769a0*)this)->Other_4769a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4769A0 — install the vtable at 0x620F40 and forward to 0x474AB0.
extern void sub_474AB0();
MATCH_FUNC(0x4769A0)
void C_vt620F40::M_4769A0()
{
    *(void**)this = (void*)0x620F40;
    sub_474AB0();
}

// 0x476B00 — thiscall forwarder to 0x474C00.
class T474C00 {
public:
    void Other_474C00(int a1);
};
MATCH_FUNC(0x476B00)
void C_vt620F40::M_476B00(int a1)
{
    ((T474C00*)this)->Other_474C00(a1);
}

// 0x476B10 — thiscall forwarder to 0x474CB0.
MATCH_FUNC(0x476B10)
void C_vt620F40::M_476B10(int a1)
{
    ((T474CB0*)this)->Other_474CB0(a1);
}

// 0x476B20 — thiscall forwarder to 0x474CE0.
MATCH_FUNC(0x476B20)
void C_vt620F40::M_476B20(int a1)
{
    ((T474CE0*)this)->Other_474CE0(a1);
}

MATCH_FUNC(0x476B90)
C_vt621028* C_vt621028::D_476B90(int flags)
{
    ((Td476f60*)this)->Other_476f60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x476F60)
void C_vt621028::M_476F60()
{
    *(void**)this = &g_vt_621028;
    ((T475980*)this)->Other_475980();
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
void* C_vt621028::Vt_476F70(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (field_B0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->field_8c->M_5EA880(type_04);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew476F70(this, arg, a2, a3, a4, 1);
}
MATCH_FUNC(0x4771A0)
void C_vt621028::M_4771A0(int a1)
{
    ((Ta476350*)this)->Other_476350(a1);
    sub_4BEBD0(a1, (char*)this + 0x16d, 1);
}
MATCH_FUNC(0x4778B0)
void C_vt621110::M_4778B0()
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

class Td4791d0 {
public:
    void Other_4791d0();
};
MATCH_FUNC(0x477DD0)
S4781E0* S4781E0::D_477DD0(int flags)
{
    ((Td4791d0*)this)->Other_4791d0();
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
// WIP: logic and every instruction shape now match at 432 vs 425 bytes. Only two
// diffs remain: the dy local sits at [esp+0x1c] while the original has dy at
// [esp+0x18] and bound_y at [esp+0x1c] (frameslot swap); and in the flag block
// ours keeps the radius on x87 after the ftol cast (`fld st(0)` then `fsubr st(1)`)
// while the original reloads it from `[esi+0x34]` after `fild r`. Tried short/int
// cast locals, negated-delta locals, and reordered declarations; both 432.
WIP_FUNC(0x47A930)
char C_vt621110::M_47A930(float* px, float* py, S47A930Arg* arg, char flag)
{
    float dx = *px - radius_x_34;
    S47A930Grid* q = *(S47A930Grid**)((char*)arg + 0x34);
    float dy = *py - radius_y_38;
    float top_x = *px + radius_x_34;
    float top_y = radius_y_38 + *py;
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
        short r = (short)radius_x_34;
        if (radius_x_34 - (float)r == g_61c584) {
            short r2 = (short)*px;
            float v = (float)r2;
            if (*px - v > g_61c588)
                v += g_61c598;
            *px = v;
        } else {
            *px = (float)((short)*px) + g_61c588;
        }
        short ry = (short)radius_y_38;
        if (radius_y_38 - (float)ry == g_61c584) {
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
// WIP: register phase only. `short` locals reproduce the original's raw `mov ax`/
// `mov cx` field loads (int locals gave `movsx`), but ours keeps `this` in esi and
// stream in edi while the original keeps `this` in edi and stream in esi; the body is
// also one byte longer (missing shared jmp, 0x477cac). Try more forms before moving on.
WIP_FUNC(0x477C90)
void C_vt621110::Vt_477C90(int stream)
{
    short c8 = -1;
    if (field_C8)
        c8 = field_C8->field_72;
    short cc = -1;
    if (field_CC)
        cc = field_CC->field_72;
    ((T474CE0*)this)->M_474CE0(stream);
    sub_4BEBD0(stream, &c8, 2);
    sub_4BEBD0(stream, &cc, 2);
    sub_4BEBD0(stream, &field_D0, 4);
    sub_4BEBD0(stream, &field_D4, 1);
    sub_4BEBD0(stream, &field_D6, 2);
    sub_4BEBD0(stream, &field_D8, 1);
    sub_4BEBD0(stream, &field_DC, 4);
    sub_4BEBD0(stream, &field_E0, 1);
    sub_4BEBD0(stream, &field_E4, 4);
    sub_4BEBD0(stream, &field_E8, 4);
    sub_4BEBD0(stream, &field_EC, 4);
    sub_4BEBD0(stream, &field_F0, 4);
    sub_4BEBD0(stream, &field_F4, 4);
}

// 0x477AA0 — vtable +0x60: store the radius and its reciprocal (or the max
// float when zero).
// WIP: store scheduling — original stores +0xF0 between fcomp and fnstsw;
// ours stores before the compare. Tried: field store after the compare.
// WIP: store scheduling — original stores +0xF0 between fcomp and fnstsw;
// ours stores before the compare. Tried field store after the compare and
// duplicating the store into both arms (80 bytes, two separate stores).
WIP_FUNC(0x477AA0)
void C_vt621110::Vt_477AA0(float v)
{
    field_F0 = v;
    if (v == g_61c584)
        field_F4 = 3.40282347e38f;
    else
        field_F4 = g_62117c / v;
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
struct S47A080World {
    char pad_00[0x34];
    S47A080Map* map_34;           // +0x34
    char pad_38[0x60 - 0x38];
    float** terrain_tables_60;    // +0x60
};
class S47A080Visible {
public:
    char Check_5DDB50(int x, int y);
};
struct S47A080Player {
    char pad_00[0x88];
    S47A080Visible* visible_88;   // +0x88
    S47A080World* world_8C;       // +0x8C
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
WIP_FUNC(0x47A080)
char C_vt621110::CheckPlacement_47A080(S47A080Player* player, float x, float y, int* out_id,
                                       char check_visible, char check_terrain, int unused6,
                                       char use_alt_radius, char ignore_height, char check_objects,
                                       S47A080Obj* skip, int unused11)
{
    float* tbl = player->world_8C->terrain_tables_60[terrain_table_6E];
    S47A080Map* map = player->world_8C->map_34;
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
    float y1 = sy + y - 0.001f;
    int w, h;
    if (x0 < 0.0f || (w = map->width_08) <= x1 || y0 < 0.0f || (h = map->height_0C) <= y1)
        return 7;

    short tx0 = (short)x0;
    short tx1 = (short)x1;
    short ty0 = (short)y0;
    short ty1 = (short)y1;

    short xa, xb, ya, yb;
    short ta = foundation_a_60;
    if (ta < 0 && foundation_b_62 < 0) {
        xa = tx0;
        xb = tx1;
        ya = ty0;
        yb = ty1;
    } else {
        ya = (short)y;
        xa = (short)x;
        short t = map->rows_8E8C[ya][xa].terrain_05;
        if (t != ta && t != foundation_b_62)
            return 1;
        yb = ya;
        xb = xa;
    }

    char found_a = 0;
    char found_b = 0;
    short ba = border_terrain_a_5C;
    if (ba >= 0 || border_terrain_b_5E >= 0) {
        short left = xa - 1;
        short top = ya - 1;
        short i;
        if (top >= 0 && xa <= xb) {
            for (i = xa; i <= xb; i++) {
                short t = map->rows_8E8C[top][i].terrain_05;
                if (t == ba)
                    found_a = 1;
                if (t == border_terrain_b_5E)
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
                if (tx1 - cx != cy - ty0)
                    continue;
            }
            if (tbl[map->rows_8E8C[cy][cx].terrain_05] <= 0.05f)
                return 2;
            if (check_visible) {
                if (g_6645c4->field_1D8 == 7 ||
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
                    if (kind != 0 && kind != 5 && kind != 7 && kind != 6 && kind != 8)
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
        height_3C = 1.0f;
    if (check_objects && (ignore_height || height_3C > 0.0f)) {
        for (cy = ty0; cy <= ty1; cy++) {
            S47A080Tile* t = &map->rows_8E8C[cy][tx0];
            for (cx = tx0; cx <= tx1; cx++, t++) {
                if (t->obj_count_0D) {
                    for (int i = 0; i < t->obj_count_0D; i++) {
                        S47A080Obj* o = t->objs_14[i];
                        if (o == skip)
                            continue;
                        if (o->state_48 >= 7)
                            continue;
                        C_vt621110* m = o->master_08;
                        if (m->flag_53 == 1)
                            continue;
                        float mrx = m->radius_x_34;
                        float mry = m->radius_y_38;
                        float mh = m->height_3C;
                        if (m->id_10 == 0x3b || (cls_16 == 0xf && m->cls_16 == 0x31) ||
                            (mh == 0.0f && m->type_04 == 0x50 && m->id_10 != 0x32))
                            mh = 1.0f;
                        if (mrx <= 0.0f || mry <= 0.0f)
                            continue;
                        if (mh <= 0.0f)
                            continue;
                        if (height_3C <= 0.0f)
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
struct T47AC40World {
    char pad_00[0x34];
    T47AC40Map* map_34;           // +0x34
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
WIP_FUNC(0x47AC40)
void C_vt621110::Outline_47AC40(void* area, short sx, short sy, void* pal, int frame, int a6,
                                int outline, unsigned char color)
{
    if (!field_18)
        return;
    ((T47AC40Shape*)field_18)->Draw_525D20(frame, a6, sx, sy, sx, sy, pal, area, 10);
    if (!outline)
        return;
    short x0, y0, x1, y1, x2, y2, x3, y3;
    T47AC40Map* map = ((T47AC40World*)g_6645c4->field_41c)->map_34;
    float w = field_B8;
    float h = field_BC;
    float nh = -h;
    float nw = -w;
    map->ToScreen_482270(&x0, &y0, w, nh, 0.0f, sx, sy);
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
int C_vt621110::Vt_47ADB0(S47ADB0Arg* arg)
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

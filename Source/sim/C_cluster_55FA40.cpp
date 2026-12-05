#include "C_cluster_55FA40.hpp"

// This object is the AI player's +0x1658 sub-object (vtable 0x62983C, ctor
// 0x55B520); 0x55A087 stores its address in the global 0x741F60.

// 0x55D4E0 — cache the map size (+0x2AC/+0x2B0) and build the AI file
// name at +0x120C from the current player profile (or the default name).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "gfx/T464FD0.hpp"
#include <string.h>
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
extern char g_659370[];
extern char g_659384[];
struct Map55D4E0 { char pad_00[8]; int width_8; int height_c; };
struct World55D4E0 { char pad_00[0x34]; Map55D4E0* map_34; };
struct Res55D4E0 { char pad_00[0x8c]; World55D4E0* world_8c; };
struct Player55D4E0 { char pad_00[0xf0]; Res55D4E0* res_f0; };
#pragma intrinsic(strcpy)
#endif
MATCH_FUNC(0x55D4E0)
int C_cluster_55FA40::Init_55D4E0()
{
#ifndef MATCHED_NATIVE
    Map55D4E0* m = ((Player55D4E0*)player_100)->res_f0->world_8c->map_34;
    width_2ac = m->width_8;
    height_2b0 = m->height_c;
    T464FD0* prof = (T464FD0*)g_6645c4->field_1C;
    if (prof->Other_464FD0()) {
        sub_5FCE14(name_120c, g_659384, prof->Other_464FD0());
        return 1;
    }
    strcpy(name_120c, g_659370);
#endif
    return 1;
}
#ifndef MATCHED_NATIVE
#pragma function(strcpy)
#endif

MATCH_FUNC(0x55EAD0)
int C_cluster_55FA40::IsSet_55EAD0(int x, int y)
{
    if (x >= 0 && y >= 0 && x < width_2ac && y < height_2b0
        && grid_300.Get_473690(x, y) != 0xff)
        return 1;
    return 0;
}

MATCH_FUNC(0x55EB20)
void C_cluster_55FA40::Clear_55EB20(int x, int y)
{
    if (x < 0 || y < 0 || x >= width_2ac || y >= height_2b0)
        return;
    grid_300.Set_4736C0(x, y, 0);
}

MATCH_FUNC(0x55F0E0)
int C_cluster_55FA40::Count_55F0E0(int b, int type)
{
    int n = 0;
    for (int i = 0; i < count_2b8; i++) {
        int id = recs_2bc[i].id_0;
        if (id != -1) {
            Obj55FA40* o = player_100->ctx_5278->world_8c->Find_5EA420(id);
            if (o && o->info_c->f9c == type && (b == -1 || b == recs_2bc[i].b_b))
                n++;
        }
    }
    return n;
}

// 0x55F170 — the build record (0x56C0A0) for the type id's +0x180 key; its
// +4 value or -1.
struct Rec56C0A0 { int f0; int value_4; };
class Types55F170 { public: char pad_00[0x74]; Type55FA40** types_74; };
class Player55F170 { public: char pad_00[0xf0]; Types55F170* f0f0; Rec56C0A0* Find_56C0A0(int key); };
MATCH_FUNC(0x55F170)
int C_cluster_55FA40::Find_55F170(int id)
{
#ifndef MATCHED_NATIVE
    Player55F170* p = (Player55F170*)player_100;
    Rec56C0A0* r = p->Find_56C0A0(p->f0f0->types_74[id]->f180);
    if (!r)
        return -1;
    return r->value_4;
#else
    return -1;
#endif
}

// 0x55F970 — find the +0x2BC record whose id matches; -1 or no rows -> null.
MATCH_FUNC(0x55F970)
Rec55FA40* C_cluster_55FA40::Find_55F970(int id)
{
    if (id == -1)
        return 0;
    int n = count_2b8;
    for (int i = 0; i < n; i++) {
        if (recs_2bc[i].id_0 == id)
            return &recs_2bc[i];
    }
    return 0;
}

// 0x55F9B0 — add a unit object: forward its id, type ids, tile position,
// owner, hit points and three virtual float stats to 0x55FA40.
class Unit55F9B0 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b();
    virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b();
    virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
    virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37();
    virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b();
    virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46();
    virtual float V11C();                                // +0x11C
    virtual void s48();
    virtual float V124();                                // +0x124
    virtual float V128(Unit55F9B0* o);                   // +0x128
    int id_4;                     // +0x04
    Type55FA40* type_8;           // +0x08
    Info55FA40* info_c;           // +0x0C
    char pad_10[0x30 - 0x10];
    float hp_30;                  // +0x30
    char pad_34[0x38 - 0x34];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
};
MATCH_FUNC(0x55F9B0)
int C_cluster_55FA40::Add_55F9B0(void* obj)
{
#ifndef MATCHED_NATIVE
    Unit55F9B0* o = (Unit55F9B0*)obj;
    if (!o)
        return 0;
    Type55FA40* t = o->type_8;
    return Add_55FA40(o->id_4, t->f10, t->f16, (int)o->x_38, (int)o->y_3c, (int)o->z_40,
        (char)o->info_c->f9c, (int)o->hp_30, 0, 0, o->V124(), o->V11C(), o->V128(o));
#else
    return 0;
#endif
}

// Unit-id upgrade map (id -> successor id, -1 if none). Called on the global
// instance at 0x741F60.
// WIP: same cases/bodies/tables, but VC6 builds a different compare tree: the
// original roots at 0x15 (left = [4..0xB] table, right = 0x1BA then 0xE8 over
// tables [0x18..0x9B]/[0xEA..0x1A6]/[0x1C0..0x2B6]); ours roots at 0xE8 and
// merges [4..0x9B] into one table. Source case order doesn't move it; filling
// table gaps with explicit -1 cases (all 16 per-table combos) didn't either.
WIP_FUNC(0x560E10)
int C_cluster_55FA40::Map_560E10(int id)
{
    switch (id) {
    case 0x4:
        return 0x18;
    case 0x7:
        return 0x6;
    case 0x8:
        return 0x212;
    case 0xb:
        return 0x231;
    case 0x15:
        return 0x1ba;
    case 0x75:
        return 0x9b;
    case 0x4f:
        return 0xea;
    case 0x18:
        return 0x1ec;
    case 0x27:
        return 0x1da;
    case 0x4a:
        return 0x4b;
    case 0x4b:
        return 0x4d;
    case 0x4d:
        return 0x1d9;
    case 0x5d:
        return 0x166;
    case 0x23:
        return 0x1a6;
    case 0x26:
        return 0x11b;
    case 0x28:
        return 0x229;
    case 0x49:
        return 0x22f;
    case 0x29:
        return 0x22b;
    case 0x2e:
        return 0x22d;
    case 0x19:
        return 0x22a;
    case 0xe8:
        return 0x216;
    case 0xea:
        return 0xeb;
    case 0x1a6:
        return 0x224;
    case 0x118:
        return 0x226;
    case 0x117:
        return 0x21e;
    case 0x149:
        return 0x14a;
    case 0x11b:
        return 0x239;
    case 0x1a4:
        return 0x2b3;
    case 0xfa:
        return 0x215;
    case 0x11a:
        return 0x22c;
    case 0x123:
        return 0x230;
    case 0x119:
        return 0x213;
    case 0xef:
        return 0x22e;
    case 0x1d9:
        return 0x237;
    case 0x20f:
        return 0x210;
    case 0x211:
        return 0x214;
    case 0x21b:
        return 0x15;
    case 0x226:
        return 0x24c;
    case 0x1c0:
        return 0x222;
    case 0x2b4:
        return 0x2b6;
    case 0x9b:
    case 0x1ba:
    case 0x2b6:
        return -1;
    }
    return -1;
}

// Filter a candidate object (within attr 0x4a range of the 0x6d unit) into one
// of the three id lists.
MATCH_FUNC(0x56A470)
void C_cluster_55FA40::M_56A470(Obj55FA40* o)
{
    if (!o)
        return;
    int t = o->info_c->f9c;
    if (t == 0 && o->type_8->f10 != 0x7e)
        return;
    if (player_100->f0f0->Check_1c(t))
        return;
    Unit55FA40* u = player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    if (!u)
        return;
    float d = u->Dist_52B460(o);
    if (player_100->attrs.Get_579640(0x4a) < d)
        return;
    if (M_5605B0(o)) {
        list_2060.AddInline(o->id_4);
        return;
    }
    if (M_5606A0(o))
        list_2070.Add(o->id_4);
    else
        list_2080.AddInline(o->id_4);
}

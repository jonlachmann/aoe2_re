#include "C_cluster_55FA40.hpp"

// This object is the AI player's +0x1658 sub-object (vtable 0x62983C, ctor
// 0x55B520); 0x55A087 stores its address in the global 0x741F60.

// 0x55A680 — map a unit type (or, for classes 4 / 0x27, the class) to its
// column in the per-player tables (0x567B50); -1 if untracked.
MATCH_FUNC(0x55A680)
int __cdecl sub_55A680(short type, short cls)
{
    if (type == 0x53 || cls == 4)
        return 101;
    if (type == 0x1e7 || cls == 0x27)
        return 10;
    switch (type) {
    case 0xc:
        return 1;
    case 0x4:
        return 28;
    case 0x6:
        return 31;
    case 0x5:
        return 32;
    case 0x7:
        return 34;
    case 0x8:
        return 60;
    case 0xb:
        return 62;
    case 0xd:
        return 76;
    case 0x11:
        return 81;
    case 0x52:
        return 4;
    case 0x2d:
        return 6;
    case 0x32:
        return 7;
    case 0x46:
        return 12;
    case 0x44:
        return 16;
    case 0x48:
        return 19;
    case 0x31:
        return 20;
    case 0x4f:
        return 25;
    case 0x27:
        return 29;
    case 0x18:
        return 30;
    case 0x4d:
        return 36;
    case 0x4b:
        return 37;
    case 0x4a:
        return 38;
    case 0x28:
        return 43;
    case 0x49:
        return 44;
    case 0x29:
        return 58;
    case 0x2e:
        return 59;
    case 0x19:
        return 64;
    case 0x15:
        return 83;
    case 0x23:
        return 85;
    case 0x24:
        return 86;
    case 0x26:
        return 97;
    case 0x54:
        return 15;
    case 0x57:
        return 0;
    case 0x67:
        return 2;
    case 0xec:
        return 3;
    case 0x68:
        return 5;
    case 0xc7:
        return 8;
    case 0x9b:
        return 9;
    case 0xea:
        return 11;
    case 0xeb:
        return 13;
    case 0x65:
        return 21;
    case 0x75:
        return 22;
    case 0x6d:
        return 23;
    case 0xd1:
        return 24;
    case 0x114:
        return 26;
    case 0x5d:
        return 40;
    case 0x119:
        return 65;
    case 0xef:
        return 67;
    case 0xe8:
        return 68;
    case 0x7d:
        return 69;
    case 0xfa:
        return 80;
    case 0x80:
        return 84;
    case 0x118:
        return 89;
    case 0x117:
        return 91;
    case 0x11a:
        return 61;
    case 0x166:
        return 39;
    case 0x1d9:
        return 41;
    case 0x2a: case 0x14b:
        return 66;
    case 0x123:
        return 63;
    case 0x1a4:
        return 70;
    case 0x1ba:
        return 77;
    case 0x1a6:
        return 87;
    case 0x149:
        return 94;
    case 0x11b:
        return 95;
    case 0x14a:
        return 96;
    case 0x1c0:
        return 100;
    case 0x1da:
        return 33;
    case 0x1e7:
        return 10;
    case 0x1ec:
        return 27;
    case 0x212:
        return 50;
    case 0x213:
        return 55;
    case 0x216:
        return 57;
    case 0x20f:
        return 71;
    case 0x215:
        return 73;
    case 0x214:
        return 74;
    case 0x211:
        return 75;
    case 0x21b:
        return 78;
    case 0x210:
        return 79;
    case 0x21e:
        return 88;
    case 0x232:
        return 14;
    case 0x248:
        return 17;
    case 0x256:
        return 18;
    case 0x237:
        return 35;
    case 0x2b4:
        return 42;
    case 0x2b6:
        return 45;
    case 0x229:
        return 46;
    case 0x22f:
        return 47;
    case 0x22b:
        return 48;
    case 0x22d:
        return 49;
    case 0x22c:
        return 51;
    case 0x231:
        return 52;
    case 0x230:
        return 53;
    case 0x22a:
        return 54;
    case 0x22e:
        return 56;
    case 0x2b3:
        return 72;
    case 0x221:
        return 82;
    case 0x226:
        return 90;
    case 0x24c:
        return 92;
    case 0x224:
        return 93;
    case 0x222:
        return 98;
    case 0x239:
        return 99;
    }
    return -1;
}

// 0x55D4E0 — cache the map size (+0x2AC/+0x2B0) and build the AI file
// name at +0x120C from the current player profile (or the default name).
#ifndef MATCHED_NATIVE
#include <math.h>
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

#include "sim/S55SetBulk.hpp"

MATCH_FUNC(0x55D910)
void S55SetBulk::SetInt_55D910(int v)
{
    *(int*)((char*)this + 0x100) = v;
}

// 0x55E640 — mark the clamped tile rectangle (x0,y0)-(x1,y1) as 2 in the
// +0x300 grid, skipping 0xFF cells and terrain 0xF (0x5DDB50).
MATCH_FUNC(0x55E640)
void C_cluster_55FA40::Mark_55E640(int x0, int y0, int x1, int y1)
{
    int lo[2];
    int hi[2];
    lo[0] = x0;
    lo[1] = y0;
    Clamp_564E20(lo);
    hi[0] = x1;
    hi[1] = y1;
    Clamp_564E20(hi);
    Map55E640* map = player_100->f0f0->map_88;
    for (int x = lo[0]; x <= hi[0]; x++) {
        for (int y = lo[1]; y <= hi[1]; y++) {
            if (grid_300.Get_473690(x, y) != 0xff && map->Get_5DDB50(x, y) != 0xf)
                grid_300.Set_4736C0(x, y, 2);
        }
    }
}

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

// 0x55F1B0 — the build record (0x56C0A0) for entry id's +0x30 key of the
// civ table (+0xF0 -> +0x8C -> +0x1F4); its +4 value or -1.
struct Item55F1B0 { char pad_00[0x30]; short f30; char pad_32[0x44 - 0x32]; };
struct Tab55F1B0 { Item55F1B0* items; };
struct Civ55F1B0 { char pad_00[0x1f4]; Tab55F1B0* f1f4; };
class Types55F1B0 { public: char pad_00[0x8c]; Civ55F1B0* f8c; };
class Player55F1B0 { public: char pad_00[0xf0]; Types55F1B0* f0f0; Rec56C0A0* Find_56C0A0(int key); };
MATCH_FUNC(0x55F1B0)
int C_cluster_55FA40::Find_55F1B0(int id)
{
#ifndef MATCHED_NATIVE
    Player55F1B0* p = (Player55F1B0*)player_100;
    int key = p->f0f0->f8c->f1f4->items[id].f30;
    Rec56C0A0* r = p->Find_56C0A0(key);
    if (!r)
        return -1;
    return r->value_4;
#else
    return -1;
#endif
}

#include "app/C_vt61D5A8.hpp"
// 0x55F5E0 — how many listed (+0x338) class-0x2D objects stand on a grid cell
// whose byte is v.
class Grid55F5E0 { public: unsigned char Get_5EC090(int x, int y); };
MATCH_FUNC(0x55F5E0)
int C_cluster_55FA40::Count_55F5E0(int v, Grid55F5E0* grid)
{
#ifndef MATCHED_NATIVE
    int n = 0;
    for (int i = 0; i < list_338.count; i++) {
        Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(list_338.Ref(i));
        if (o && o->type_8->f10 == 0x2d) {
            unsigned char c = grid->Get_5EC090((int)o->x_38, (int)o->y_3c);
            if (c == v)
                n++;
        }
    }
    return n;
#else
    return 0;
#endif
}

// 0x55F700 — the smallest nonzero tile distance from (x, y) to a listed
// (+0x338) class-0x2D object; -1 if none.
MATCH_FUNC(0x55F700)
int C_cluster_55FA40::Nearest_55F700(int x, int y)
{
#ifndef MATCHED_NATIVE
    int best = -1;
    for (int i = 0; i < list_338.count; i++) {
        Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(list_338.Ref(i));
        if (o && o->type_8->f10 == 0x2d) {
            int dx = x - (int)o->x_38;
            int dy = y - (int)o->y_3c;
            int d = (int)sqrt((double)(dx * dx + dy * dy));
            if (d) {
                if (best == -1 || best > d)
                    best = d;
            }
        }
    }
    return best;
#else
    return -1;
#endif
}

// 0x55F850 — whether one of the 8 tiles around (x, y) has terrain byte +5 == v.
struct Tile55F850 { char pad_00[5]; unsigned char b5; char pad_06[0x1c - 6]; };
struct Map55F850 { char pad_00[8]; int w_8; int h_c; char pad_10[0x8e8c - 0x10]; Tile55F850** rows_8e8c; };
struct World55F850 { char pad_00[0x34]; Map55F850* map_34; };
struct Ctx55F850 { char pad_00[0x8c]; World55F850* world_8c; };
struct Player55F850 { char pad_00[0x5278]; Ctx55F850* ctx_5278; };
MATCH_FUNC(0x55F850)
int C_cluster_55FA40::Near_55F850(int x, int y, int v)
{
#ifndef MATCHED_NATIVE
    Map55F850* m = ((Player55F850*)player_100)->ctx_5278->world_8c->map_34;
    int cx = x;
    int cy = y;
    for (int i = 0; i < 8; i++) {
        switch (i) {
        case 0: cx = x - 1; cy = y - 1; break;
        case 1: case 2: cx++; break;
        case 3: case 4: cy++; break;
        case 5: case 6: cx--; break;
        case 7: cy--; break;
        }
        if (cx >= 0 && cy >= 0 && cx <= m->w_8 - 1 && cy <= m->h_c - 1 && m->rows_8e8c[cy][cx].b5 == v)
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

// 0x55F910 — lazily cache a value from a global-ish chain, field at 171.
class S55F910 {
public:
    char pad_00[64*4];
    int* base;                    // self[64]
    char pad_104[171*4 - 64*4 - 4];
    int field_2ac;                // self[171]

    int Get_55F910();
};

MATCH_FUNC(0x55F910)
int S55F910::Get_55F910()
{
    if (this->field_2ac == -1)
        this->field_2ac = *(int*)((char*)*(int*)((char*)*(int*)((char*)*(int*)((char*)this->base + 21112) + 140) + 52) + 8);
    return this->field_2ac;
}

// 0x55F940 — same lazy cache for the second chain value.
class S55F940 {
public:
    char pad_00[64*4];
    int* base;                    // self[64]
    char pad_104[172*4 - 64*4 - 4];
    int field_2b0;                // self[172]

    int Get_55F940();
};

MATCH_FUNC(0x55F940)
int S55F940::Get_55F940()
{
    if (this->field_2b0 == -1)
        this->field_2b0 = *(int*)((char*)*(int*)((char*)*(int*)((char*)*(int*)((char*)this->base + 21112) + 140) + 52) + 12);
    return this->field_2b0;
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

#include "C_cluster_55FF90.hpp"
// 0x55FF90 — take note of an object: (for a carried unit, its carrier) record
// it in the id lists by type class, optionally forward it to allied AIs, and
// add it to the record table.
MATCH_FUNC(0x55FF90)
int C_cluster_55FA40::M_55FF90(Obj55FA40* o, int flag)
{
    if (!o || o->id_4 < 0)
        return 0;
    int type = o->type_8->f16;
    if (!IsType_5603F0(type))
        return 0;
    Obj55FA40* p = o;
    if (o->kind_4e == 0x50) {
        if (o->f1c4)
            p = o->f1c4;
        if (p->b_21d)
            return 0;
    }
    World55FA40* w = player_100->f0f0->world_8c;
    int owner = p->info_c->f9c;
    if (!flag && owner > 0 && player_100->f0f0->Check_18(owner) && w->count_48 > 3 &&
        player_100->attrs.Get_579640(0xc2) == 1) {
        for (int i = 1; i < w->count_48; i++) {
            if (i == player_100->f0f0->id_9c)
                continue;
            Vt55FA40* pl = w->players_4c[i];
            if (pl->Active_48F970() && player_100->f0f0->Check_1c(i) &&
                pl->Check_1c(player_100->f0f0->id_9c))
                ((C_cluster_55FA40*)(pl->ai_1068 + 0x1658))->M_55FF90(p, 1);
        }
    }
    int added = M_562F20(p);
    list_2c0.AddInline(p->id_4);
    if (IsType_560430(type) == 1) {
        list_2d0.AddInline(p->id_4);
    } else if (p->type_8->f10 != 0x7e && IsType_560520(type) == 1) {
        M_566500(p);
    } else if (((C_cluster_55FF90*)this)->M_560590(type) == 1) {
        list_2e0.AddInline(p->id_4);
    }
    if (IsType_560430(type) == 1 || added == 1)
        Add_55F9B0(p);
    return 1;
}

// 0x5603C0 — resolve an object id through the player and run 0x55FF90 on it.
#include "app/C_vt61D5A8.hpp"
MATCH_FUNC(0x5603C0)
int C_cluster_55FA40::M_5603C0(int id)
{
    Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(id);
    return M_55FF90(o, 0);
}

// 0x5603F0 — object-type class test: any of the three type sets.
MATCH_FUNC(0x5603F0)
int C_cluster_55FA40::IsType_5603F0(int type)
{
    if (IsType_560430(type) || IsType_560520(type) || ((C_cluster_55FF90*)this)->M_560590(type))
        return 1;
    return 0;
}

MATCH_FUNC(0x560430)
int C_cluster_55FA40::IsType_560430(int type)
{
    return type == 0 || type == 3 || type == 4 || type == 0x18 || type == 0x15 || type == 6 ||
        type == 0x19 || type == 0x11 || type == 0x1a || type == 0xc || type == 0x23 || type == 0x17 ||
        type == 0x24 || type == 0x1c || type == 0x12 || type == 0xd || type == 2 || type == 0x14 ||
        type == 0x1b || type == 0x16 || type == 0x2c || type == 0x2e || type == 0x2b || type == 0x2d ||
        type == 0x2f || type == 0x32 || type == 0x33 || type == 0x35 || type == 0x36 || type == 0x37 ||
        type == 0x39 || type == 0x38 || type == 0x34 || type == 0x31 || type == 0x3b || type == 0xa;
}

MATCH_FUNC(0x560520)
int C_cluster_55FA40::IsType_560520(int type)
{
    switch (type) {
    case 5: case 7: case 8: case 9: case 10: case 15: case 29: case 31: case 32: case 33:
    case 49: case 58:
        return 1;
    }
    return 0;
}

// 0x5605B0 — the object's type class (+0x16) is one of 3/27/39/49/52.
MATCH_FUNC(0x5605B0)
int C_cluster_55FA40::M_5605B0(Obj55FA40* o)
{
    switch (o->type_8->f16) {
    case 3: case 27: case 39: case 49: case 52:
        return 1;
    }
    return 0;
}

// 0x560620 — the object's type class (+0x16) is one of 0x15/2/0x14/0x16/0x35.
MATCH_FUNC(0x560620)
int C_cluster_55FA40::IsType_560620(Obj55FA40* o)
{
    short t = o->type_8->f16;
    if (t == 0x15 || t == 2 || t == 0x14 || t == 0x16 || t == 0x35)
        return 1;
    return 0;
}

// The 0x560660 trio (VA 0x560660/680/6A0, 20 bytes each): compare a word at
// +0x16 of the pointer held at the argument's +8 against three type markers,
// returning int 1/0. The arg arrives on the stack (stdcall, ret 4).
struct S5606 {
    char pad_00[8];
    char* field_8;
};
MATCH_FUNC(0x560660)
int __stdcall sub_560660(int* p)
{
    char* q = ((S5606*)p)->field_8;
    return *(unsigned short*)(q + 0x16) == 0x1B;
}

MATCH_FUNC(0x560680)
int __stdcall sub_560680(int* p)
{
    char* q = ((S5606*)p)->field_8;
    return *(unsigned short*)(q + 0x16) == 0x27;
}

MATCH_FUNC(0x5606A0)
int __stdcall sub_5606A0(int* p)
{
    char* q = ((S5606*)p)->field_8;
    return *(unsigned short*)(q + 0x16) == 4;
}

// 0x5606C0 — map a unit id to its negative upgrade-line class id (inverse of
// 0x560BE0), -1 if none.
MATCH_FUNC(0x5606C0)
int C_cluster_55FA40::Class_5606C0(int id)
{
    switch (id) {
    case 0x6: case 0x7:
        return -297;
    case 0x75: case 0x9b:
        return -399;
    case 0x4f: case 0xea: case 0xeb:
        return -398;
    case 0x5d: case 0x166:
        return -295;
    case 0x149: case 0x14a:
        return -288;
    case 0x4: case 0x18: case 0x1ec:
        return -299;
    case 0x27: case 0x1da:
        return -298;
    case 0x4a: case 0x4b: case 0x4d: case 0x1d9: case 0x237:
        return -296;
    case 0x20f: case 0x210:
        return -294;
    case 0x211: case 0x214:
        return -293;
    case 0x15: case 0x1ba: case 0x21b:
        return -292;
    case 0x23: case 0x1a6: case 0x224:
        return -291;
    case 0x118: case 0x226: case 0x24c:
        return -290;
    case 0x117: case 0x21e:
        return -289;
    case 0x26: case 0x11b: case 0x239:
        return -287;
    case 0x1c0: case 0x222:
        return -286;
    case 0x1a4: case 0x2b3:
        return -285;
    case 0xfa: case 0x215:
        return -284;
    case 0x2b4: case 0x2b6:
        return -283;
    case 0x28: case 0x229:
        return -282;
    case 0x49: case 0x22f:
        return -281;
    case 0x29: case 0x22b:
        return -280;
    case 0x2e: case 0x22d:
        return -279;
    case 0x8: case 0x212:
        return -278;
    case 0x11a: case 0x22c:
        return -277;
    case 0xb: case 0x231:
        return -276;
    case 0x123: case 0x230:
        return -275;
    case 0x19: case 0x22a:
        return -274;
    case 0x119: case 0x213:
        return -273;
    case 0xef: case 0x22e:
        return -272;
    case 0xe8: case 0x216:
        return -271;
    default:
        return -1;

    }
}

// Unit-id upgrade map (id -> successor id, -1 if none). Called on the global
// instance at 0x741F60.
// WIP: same cases/bodies/tables, but VC6 builds a different compare tree: the
// original roots at 0x15 (left = [4..0xB] table, right = 0x1BA then 0xE8 over
// tables [0x18..0x9B]/[0xEA..0x1A6]/[0x1C0..0x2B6]); ours roots at 0xE8 and
// merges [4..0x9B] into one table. Source case order doesn't move it; filling
// table gaps with explicit -1 cases (all 16 per-table combos) didn't either.
// Original index tables show an explicit -1 case group (own index, default's
// address): 0x9B; 0xEB/0x14A/0x166; 0x1DA,0x1EC,0x210,0x212-0x216,0x21E,0x222,
// 0x224,0x229-0x231,0x237,0x239,0x24C,0x2B3,0x2B6 (plus 0x1BA in the tree).
// Writing that whole group moves the root to 0x21A (worse); not solved.
// Bucket SWITCH (docs/wip_analysis.md).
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

// 0x5612F0 — walk the upgrade chain from a negative class id (0x560BE0) through
// 0x560E10 and return the last id the player has available, or -1.
#include "C_cluster_560BE0.hpp"
MATCH_FUNC(0x5612F0)
int C_cluster_55FA40::Upgrade_5612F0(int id)
{
    int best = -1;
    for (int i = ((C_cluster_560BE0*)this)->Map_560BE0(id); i != -1; i = Map_560E10(i))
        if (player_100->f0f0->M_4AB180(i))
            best = i;
    return best;
}

// 0x562520 — mark slot i of the +0xF20 table when its count is positive.
MATCH_FUNC(0x562520)
void C_cluster_55FA40::SetSlot_562520(int i)
{
    if (slots_f20[i].count_4 >= 1)
        slots_f20[i].flag_0 = 1;
}

// sub_562550 (VA 0x562550) - member: dword +8 of entry i in the 44-byte table
// at +0xf20, when entry+0 is nonzero and entry+4 >= 1.
struct E562550 {
    int field_0;
    int field_4;
    int field_8;
    char pad_c[0x2c - 0xc];
};
class S562550 {
public:
    char pad_00[0xf20];
    E562550 entries[1];
    int M_562550(int i);
};

MATCH_FUNC(0x562550)
int S562550::M_562550(int i)
{
    E562550* e = &entries[i];
    if (e->field_0 == 0 || e->field_4 < 1)
        return 0;
    return e->field_8;
}

// 0x562580 — percentage of slot i (100 when the slot is unset or empty).
MATCH_FUNC(0x562580)
int C_cluster_55FA40::Pct_562580(int i)
{
    Slot55FA40* s = &slots_f20[i];
    if (s->flag_0 && s->count_4 >= 1)
        return s->pct_10;
    return 100;
}

// 0x5625B0 — sum_18 as a percentage of total_14 for slot i (0 when unset).
MATCH_FUNC(0x5625B0)
int C_cluster_55FA40::Ratio_5625B0(int i)
{
    Slot55FA40* s = &slots_f20[i];
    if (s->flag_0 && s->count_4 >= 1)
        return s->sum_18 * 100 / s->total_14;
    return 0;
}

// 0x5625F0 — sum_18 + sum_1c of slot i (0 when unset).
MATCH_FUNC(0x5625F0)
int C_cluster_55FA40::Sum_5625F0(int i)
{
    Slot55FA40* s = &slots_f20[i];
    if (s->flag_0 && s->count_4 >= 1)
        return s->sum_1c + s->sum_18;
    return 0;
}

// 0x562620 — reset slot k and fill its path entries from a node list (the
// nodes are freed as they are consumed).
// WIP: logic/stores match; register allocation differs: the original keeps n in
// ebp for the whole loop and spills `next` to [esp+0x1C] across the free; ours
// spills n and keeps `next` in ebp (then RMW-free `total_14 +=`). Tried i/n at
// function scope, while-loop, `if (!nd) break`, cur/next swap, next at top.
// Sweep 2 (no change): next defined at the loop-body top, `nd && i < n`,
// `n <= 0`, total_14 += e->len_c, cur = nd; nd = next; free(cur).
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x562620)
void C_cluster_55FA40::Init_562620(int k, PathList55FA40* h)
{
#ifndef MATCHED_NATIVE
    if (k < 0 || k >= 2)
        return;
    Slot55FA40* s = &slots_f20[k];
    s->flag_0 = 0;
    s->count_4 = 0;
    s->value_8 = 0;
    s->f_c = 0;
    s->pct_10 = 0;
    s->total_14 = 0;
    s->sum_18 = 0;
    s->sum_1c = 0;
    s->cur_20 = 0;
    s->f24 = 0;
    s->entries_28 = 0;
    int n = h->count_0;
    if (n < 1)
        return;
    s->count_4 = n;
    s->entries_28 = (Entry55FA40*)sub_5F8F60(n * sizeof(Entry55FA40));
    PathNode55FA40* nd = h->first_4;
    for (int i = 0; i < n && nd; i++) {
        Entry55FA40* e = &slots_f20[k].entries_28[i];
        e->f4 = -1;
        e->count_8 = 0;
        e->flag_0 = nd->open_4 == 0;
        e->len_c = nd->len_0;
        e->last_10 = nd->len_0;
        e->last_14 = 0;
        s->total_14 += nd->len_0;
        if (e->len_c > 3 && e->flag_0 == 0)
            s->f_c++;
        if (nd->x0_8 <= nd->x1_10) {
            e->x0_18 = nd->x0_8;
            e->y0_1c = nd->y0_c;
            e->x1_20 = nd->x1_10;
            e->y1_24 = nd->y1_14;
        } else {
            e->x0_18 = nd->x1_10;
            e->y0_1c = nd->y1_14;
            e->x1_20 = nd->x0_8;
            e->y1_24 = nd->y0_c;
        }
        PathNode55FA40* next = nd->next_18;
        sub_5F90B0(nd);
        nd = next;
    }
    h->first_4 = 0;
    s->sum_18 = s->total_14;
    s->sum_1c = 0;
    s->pct_10 = 100 - (s->sum_1c + s->sum_18) * 100 / s->total_14;
#endif
}

// 0x562790 — advance the current slot by one path entry: re-trace it with
// 0x550B60, fold the change into the slot sums and percentage, then move to the
// next entry / slot.
#ifndef MATCHED_NATIVE
#include "sim/C_cluster_5502B0.hpp"
struct Map562790 { char pad_00[0x120]; T550B60Obj* obj_120; };
struct Res562790 { char pad_00[0x74]; Map562790* map_74; };
#endif
MATCH_FUNC(0x562790)
void C_cluster_55FA40::Step_562790()
{
#ifndef MATCHED_NATIVE
    int out[2];
    Slot55FA40* s = &slots_f20[cur_f1c];
    if (s->flag_0 && s->count_4 >= 1) {
        Entry55FA40* e = &s->entries_28[s->cur_20];
        ((T6296A0List*)((char*)player_100 + 0x1030))->Line_550B60(
            ((Res562790*)player_100->f0f0)->map_74->obj_120, e->x0_18, e->y0_1c, e->x1_20, e->y1_24, out);
        if (out[1] > 0 && e->count_8 > 0) {
            e->count_8--;
            s->value_8--;
        }
        s->sum_18 += out[0] - e->last_10;
        s->sum_1c += out[1] - e->last_14;
        e->last_10 = out[0];
        e->last_14 = out[1];
        s->pct_10 = 100 - (s->sum_1c + s->sum_18) * 100 / s->total_14;
        if (++s->cur_20 >= s->count_4) {
            s->cur_20 = 0;
            if (++cur_f1c >= 2)
                cur_f1c = 0;
        }
        return;
    }
    if (++cur_f1c >= 2)
        cur_f1c = 0;
#endif
}

// 0x5628D0 — first path entry of slot k with no last_10 but some last_14.
MATCH_FUNC(0x5628D0)
Entry55FA40* C_cluster_55FA40::Open_5628D0(int k)
{
    if (k < 0 || k >= 2)
        return 0;
    Slot55FA40* s = &slots_f20[k];
    if (!s->flag_0 || s->count_4 < 1)
        return 0;
    for (int i = 0; i < s->count_4; i++) {
        Entry55FA40* e = &s->entries_28[i];
        if (e->last_10 <= 0 && e->last_14 >= 1)
            return e;
    }
    return 0;
}

// 0x562920 — pick the first usable path entry of slot k (f4 set, count_8 not
// positive, long enough): its index and midpoint (nudged by half a tile for
// even lengths); optionally take it. Returns a facing id, -1 if none, 0 if the
// slot is unset.
MATCH_FUNC(0x562920)
int C_cluster_55FA40::Pick_562920(int k, int* idx, float* x, float* y, int take)
{
    if (k < 0 || k >= 2)
        return 0;
    Slot55FA40* s = &slots_f20[k];
    if (!s->flag_0 || s->count_4 < 1)
        return 0;
    for (int i = 0; i < s->count_4; i++) {
        Entry55FA40* e = &s->entries_28[i];
        if (e->f4 == -1 || e->count_8 > 0)
            continue;
        if (e->len_c < 4 && s->f_c > 3)
            continue;
        if (e->len_c < 3)
            continue;
        *idx = i;
        *x = (e->x0_18 + e->x1_20) * 0.5f;
        *y = (e->y0_1c + e->y1_24) * 0.5f;
        if (take) {
            e->count_8++;
            s->value_8++;
        }
        int even = e->len_c % 2 != 1;
        if (e->x0_18 == e->x1_20) {
            *x += 0.5f;
            if (even)
                *y += 0.5f;
            return 0x1ea;
        }
        if (e->y0_1c == e->y1_24) {
            if (even)
                *x += 0.5f;
            *y += 0.5f;
            return 0x1e7;
        }
        if (e->y0_1c <= e->y1_24) {
            if (even) {
                *x += 0.5f;
                *y += 0.5f;
            }
            return 0x299;
        }
        if (even) {
            *x += 0.5f;
            *y += 0.5f;
            return 0x2a1;
        }
        *x += 1.0f;
        return 0x2a1;
    }
    return -1;
}

// 0x563200 — the nearest recorded enemy object (not allied, class 0x2D, or
// 0x54 for a class-0x13 unit) whose 0x49A920 match lies at least 0.1 away.
// WIP: logic/layout match; register allocation differs: the original keeps
// this in edi and u in ebx (reloaded at the loop head), ours swaps them (this
// in ebx, u in edi). Tried pl/owner locals, inline player_100->f0f0, cached
// u->type_8, want as short / if-assign, best/d compare forms, nested ifs;
// Scripts/permute.py (18 rounds): no exact form.
#ifndef MATCHED_NATIVE
class Unit563200 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b(); virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s4a(); virtual void s4b(); virtual void s4c(); virtual void s4d(); virtual void s4e(); virtual void s4f(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s5a(); virtual void s5b(); virtual void s5c(); virtual void s5d(); virtual void s5e(); virtual void s5f(); virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69(); virtual void s6a(); virtual void s6b(); virtual void s6c(); virtual void s6d(); virtual void s6e(); virtual void s6f(); virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73(); virtual void s74(); virtual void s75(); virtual void s76(); virtual void s77(); virtual void s78(); virtual void s79(); virtual void s7a(); virtual void s7b(); virtual void s7c(); virtual void s7d(); virtual void s7e(); virtual void s7f(); virtual void s80(); virtual void s81(); virtual void s82(); virtual void s83(); virtual void s84(); virtual void s85(); virtual void s86(); virtual void s87(); virtual void s88(); virtual void s89();
    virtual float Dist_228(float x, float y, float rx, float ry);   // +0x228
};
struct Type563200 {
    char pad_00[0x10]; short f10; char pad_12[0x16 - 0x12]; short f16;
    char pad_18[0xc4 - 0x18]; float fc4; char pad_c8[0x104 - 0xc8]; float f104;
};
struct Obj563200 {
    int f0;
    int id_4;
    Type563200* type_8;
    char pad_0c[0x38 - 0xc];
    float x_38;
    float y_3c;
};
class List563200 {
public:
    Unit563200* Find_49A920(int type, float x, float y, int c, int d, Obj563200* o);
};
class Player563200 {
public:
    char At_4AD440(int player);
    char pad_00[0x78];
    List563200* list_78;
    char pad_7c[0x9c - 0x7c];
    int id_9c;
};
#endif
WIP_FUNC(0x563200)
Rec55FA40* C_cluster_55FA40::Nearest_563200(int id)
{
#ifndef MATCHED_NATIVE
    Obj563200* u = (Obj563200*)((C_vt61D5A8*)player_100)->Get_410F20(id);
    if (!u)
        return 0;
    Rec55FA40* best = 0;
    int bestd = 1000;
    int want = u->type_8->f16 == 0x13 ? 0x54 : 0x2d;
    for (int i = 0; i < count_2b8; i++) {
        if (recs_2bc[i].id_0 == -1)
            continue;
        int owner = recs_2bc[i].b_b;
        Player563200* pl = (Player563200*)player_100->f0f0;
        if (owner == pl->id_9c)
            continue;
        if (pl->At_4AD440(owner) == 3)
            continue;
        if (recs_2bc[i].cls_4 != want)
            continue;
        Obj563200* o = (Obj563200*)((C_vt61D5A8*)player_100)->Get_410F20(recs_2bc[i].id_0);
        if (!o)
            continue;
        Unit563200* m = ((Player563200*)player_100->f0f0)->list_78->Find_49A920(
            o->type_8->f10, o->x_38, o->y_3c, 1, 2, o);
        if (!m)
            continue;
        if (m->Dist_228(o->x_38, o->y_3c, u->type_8->f104, u->type_8->fc4) < 0.1f)
            continue;
        Rec55FA40* r = &recs_2bc[i];
        int dy = recs_2bc[i].y_9 - (int)u->y_3c;
        int dx = r->x_8 - (int)u->x_38;
        int d = dx * dx + dy * dy;
        if (!best || d < bestd) {
            best = r;
            bestd = d;
        }
    }
    return best;
#else
    return 0;
#endif
}

// 0x562AD0 — take in an object: stamp its record with the owner, add the id
// to +0x328 (and, when 0x5605B0 accepts it, to +0x338 with the 0x566E60
// slot refresh for key unit types), then count it by unit type.
MATCH_FUNC(0x562AD0)
void C_cluster_55FA40::Add_562AD0(Obj55FA40* o)
{
    if (!o || o->id_4 < 0)
        return;
    Rec55FA40* r = Find_55F970(o->id_4);
    if (r)
        r->b_b = (unsigned char)o->info_c->f9c;
    list_328.AddInline(o->id_4);
    if (M_5605B0(o) == 1) {
        list_338.AddInline(o->id_4);
        short t = o->type_8->f10;
        if (t == 0x6d) {
            M_566E60(0);
            M_566E60(1);
            M_566E60(3);
            M_566E60(2);
        } else if (t == 0x248) {
            M_566E60(3);
            M_566E60(2);
        } else if (t == 0x44 || t == 0x2d) {
            M_566E60(0);
        } else if (t == 0x232) {
            M_566E60(1);
        }
        if (o->type_8->f10 == 0x32)
            M_566500(o);
        count_f00++;
    }
    counts_348[o->type_8->f10]++;
}

// 0x562D50 — forget an object id: drop it from both id lists, stamp its record
// with the owner, refresh the 0x566E60 slots for key unit classes and update
// the per-class counts.
MATCH_FUNC(0x562D50)
void C_cluster_55FA40::Remove_562D50(int id)
{
    list_338.Remove(id);
    list_328.Remove(id);
    Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(id);
    if (!o)
        return;
    Rec55FA40* r = Find_55F970(id);
    if (r)
        r->b_b = (unsigned char)o->info_c->f9c;
    short t = o->type_8->f10;
    if (t == 0x6d) {
        M_566E60(0);
        M_566E60(1);
        M_566E60(3);
        M_566E60(2);
    } else if (t == 0x248) {
        M_566E60(3);
        M_566E60(2);
    } else if (t == 0x44) {
        M_566E60(0);
    } else if (t == 0x232) {
        M_566E60(1);
    }
    if (M_560680(o) == 1)
        Nop_408650(o->f24c);
    counts_348[o->type_8->f10]--;
    if (M_5605B0(o) == 1)
        count_f00--;
}

class S562EE0 {
public:
    char pad_00[0x108];
    int Get_562EE0(int index);
};
MATCH_FUNC(0x562EE0)
int S562EE0::Get_562EE0(int index)
{
    if (index < 0 || index >= 0x28)
        return -1;
    return *(int*)((char*)this + 0x108 + index * 4);
}

class S562F00 {
public:
    char pad_00[0x108];
    void Set_562F00(int index, int value);
};
MATCH_FUNC(0x562F00)
void S562F00::Set_562F00(int index, int value)
{
    if (index >= 0 && index < 0x28)
        *(int*)((char*)this + 0x108 + index * 4) = value;
}

// 0x562F20 — note a new object in the +0x2F0 list when it is of interest:
// class 0x2A always; own types 0x2D/0x6D and type 0x9F, or unit classes
// 7/8/0x20, when the matching AI setting (+0x40E4) is positive.
// WIP: logic and layout match; only VC6's cross-jumping differs: our 0x2D case
// merges its whole Add (search loop + append) into the 0x2A path, the original
// keeps the 0x2D/0x6D search loops separate and merges only the append tail.
// Tried: if/else vs early-return 0x2A test, inner default, decl order.
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x562F20)
int C_cluster_55FA40::Note_562F20(Obj55FA40* o)
{
    int cls = o->type_8->f16;
    int owner = o->info_c->f9c;
    if (cls != 0x2a) {
        switch (o->type_8->f10) {
        case 0x2d:
            if (owner == player_100->f0f0->id_9c && player_100->attrs.Get_579640(0x46) > 0) {
                list_2f0.Add(o->id_4);
                return 1;
            }
            break;
        case 0x6d:
            if (owner == player_100->f0f0->id_9c && player_100->attrs.Get_579640(0x38) > 0) {
                list_2f0.Add(o->id_4);
                return 1;
            }
            break;
        case 0x9f:
            if (player_100->attrs.Get_579640(0x37) > 0) {
                list_2f0.Add(o->id_4);
                return 1;
            }
            break;
        default:
            switch (cls) {
            case 7:
                if (player_100->attrs.Get_579640(0x34) > 0) {
                    list_2f0.AddUnique_568000(o->id_4);
                    return 1;
                }
                break;
            case 8:
                if (player_100->attrs.Get_579640(0x33) > 0) {
                    list_2f0.AddNew(o->id_4);
                    return 1;
                }
                break;
            case 0x20:
                if (player_100->attrs.Get_579640(0x32) > 0) {
                    list_2f0.AddNew(o->id_4);
                    return 1;
                }
                break;
            default:
                return 0;
            }
        }
        return 0;
    }
    list_2f0.Add(o->id_4);
    return 1;
}

// 0x564E20 — clamp a map point into [0,width) x [0,height); 1 if it moved.
MATCH_FUNC(0x564E20)
int C_cluster_55FA40::Clamp_564E20(int* pt)
{
    int r = 0;
    if (pt[0] < 0) {
        pt[0] = 0;
        r = 1;
    } else if (pt[0] >= width_2ac) {
        pt[0] = width_2ac - 1;
        r = 1;
    }
    if (pt[1] < 0) {
        pt[1] = 0;
        return 1;
    }
    if (pt[1] >= height_2b0) {
        pt[1] = height_2b0 - 1;
        r = 1;
    }
    return r;
}

class S564E80 {
public:
    int Scale_564E80(int n);
};

MATCH_FUNC(0x564E80)
int S564E80::Scale_564E80(int n)
{
    if (n <= 1)
        return 2;
    return n * n;
}

// 0x564EA0 — are a and b neighbours (mode 0: 4-connected, 1: 8-connected)?
MATCH_FUNC(0x564EA0)
int C_cluster_55FA40::Near_564EA0(int* a, int* b, int mode)
{
    int dx = b[0] - a[0];
    int dy = b[1] - a[1];
    int d = dx * dx + dy * dy;
    if (mode == 0) {
        if (d > 1)
            return 0;
    } else if (mode == 1) {
        if (d > 2)
            return 0;
    }
    return 1;
}

// 0x564EF0 — compass direction (0..7) from a to b.
MATCH_FUNC(0x564EF0)
int C_cluster_55FA40::Dir_564EF0(int* a, int* b)
{
    int dx = b[0] - a[0];
    int dy = b[1] - a[1];
    if (dx == 0)
        return dy < 0 ? 1 : 5;
    if (dy == 0)
        return dx < 0 ? 7 : 3;
    if (dx < 0)
        return dy < 0 ? 0 : 6;
    return dy < 0 ? 2 : 4;
}

// 0x564F60 — map a unit class id to a small category index (default 5).
MATCH_FUNC(0x564F60)
int C_cluster_55FA40::Category_564F60(int cls)
{
    switch (cls) {
    case 68:
        return 2;
    case 70:
        return 10;
    case 45:
        return 7;
    case 50:
        return 8;
    case 0x6d:
        return 9;
    case 79: case 234: case 235: case 236:
        return 3;
    case 72: case 117: case 155:
        return 4;
    case 0x114:
        return 6;
    case 84: case 103:
        return 5;
    default:
        return 5;
    case 0x256:
        return 12;
    case 0x248:
        return 1;
    case 0x232:
        return 11;
    }
}

// 0x565100 — set the kind of record (id, b5, b6) in the +0xF18 table: update
// it in place, else take the first free (id -1) entry, else double the table.
MATCH_FUNC(0x565100)
void C_cluster_55FA40::Set_565100(int id, char b5, char b6, char kind)
{
    int i;
    int found = -1;
    for (i = 0; i < count_f14; i++) {
        if (recs_f18[i].id_0 == id && recs_f18[i].b_5 == b5 && recs_f18[i].b_6 == b6) {
            recs_f18[i].kind_4 = kind;
            return;
        }
        if (found == -1 && recs_f18[i].id_0 == -1)
            found = i;
    }
    if (found == -1) {
        Rec8_55FA40* p = (Rec8_55FA40*)sub_5F8F60(count_f14 * 2 * sizeof(Rec8_55FA40));
        if (!p)
            return;
        for (i = 0; i < count_f14; i++) {
            p[i].id_0 = recs_f18[i].id_0;
            p[i].b_5 = recs_f18[i].b_5;
            p[i].b_6 = recs_f18[i].b_6;
            p[i].kind_4 = recs_f18[i].kind_4;
        }
        for (; i < count_f14 * 2; i++) {
            p[i].id_0 = -1;
            p[i].b_5 = 0;
            p[i].b_6 = 0;
            p[i].kind_4 = kind;
        }
        sub_5F90B0(recs_f18);
        recs_f18 = p;
        p[count_f14].id_0 = id;
        recs_f18[count_f14].b_5 = b5;
        recs_f18[count_f14].b_6 = b6;
        recs_f18[count_f14].kind_4 = kind;
        count_f14 *= 2;
    } else {
        recs_f18[found].id_0 = id;
        recs_f18[found].b_5 = b5;
        recs_f18[found].b_6 = b6;
        recs_f18[found].kind_4 = kind;
    }
}

// 0x5652C0 — set the kind of record (id, b5, b6); kind 3 frees the entry.
MATCH_FUNC(0x5652C0)
void C_cluster_55FA40::Update_5652C0(int id, char b5, char b6, char kind)
{
    for (int i = 0; i < count_f14; i++) {
        if (recs_f18[i].id_0 == id && recs_f18[i].b_5 == b5 && recs_f18[i].b_6 == b6) {
            if (kind != 3) {
                recs_f18[i].kind_4 = kind;
                return;
            }
            recs_f18[i].id_0 = -1;
            recs_f18[i].b_5 = 0;
            recs_f18[i].b_6 = 0;
            recs_f18[i].kind_4 = 3;
            return;
        }
    }
}

// 0x565350 — the first kind-0 record for id in the +0xF18 table, or 0.
MATCH_FUNC(0x565350)
Rec8_55FA40* C_cluster_55FA40::Find_565350(int id)
{
    for (int i = 0; i < count_f14; i++)
        if (recs_f18[i].id_0 == id && recs_f18[i].kind_4 == 0)
            return &recs_f18[i];
    return 0;
}

// 0x565390 — is there a kind-2 record for (id, b5, b6) in the +0xF18 table?
MATCH_FUNC(0x565390)
int C_cluster_55FA40::Has_565390(int id, char b5, char b6)
{
    for (int i = 0; i < count_f14; i++)
        if (recs_f18[i].id_0 == id && recs_f18[i].kind_4 == 2 && recs_f18[i].b_5 == b5 &&
            recs_f18[i].b_6 == b6)
            return 1;
    return 0;
}

// 0x5653E0 — is there a kind-1 record for id within r tiles of (x, y)?
MATCH_FUNC(0x5653E0)
int C_cluster_55FA40::Within_5653E0(int id, unsigned char x, unsigned char y, int r)
{
    for (int i = 0; i < count_f14; i++)
        if (recs_f18[i].id_0 == id && recs_f18[i].kind_4 == 1 &&
            (unsigned char)recs_f18[i].b_5 - r <= x && (unsigned char)recs_f18[i].b_5 + r >= x &&
            (unsigned char)recs_f18[i].b_6 - r <= y && (unsigned char)recs_f18[i].b_6 + r >= y)
            return 1;
    return 0;
}

// 0x565470 — add a +0xF7C record for the single tile (x, y).
MATCH_FUNC(0x565470)
int C_cluster_55FA40::AddTile_565470(unsigned char b4, unsigned char x, unsigned char y,
                                    unsigned char player, unsigned char kind, short fc,
                                    unsigned char fe, unsigned int time, int f14)
{
    return Add_5654B0(b4, x, y, x, y, player, kind, fc, fe, time, f14);
}

// 0x5654B0 — count the record in the 4x4 map-sector grid at +0x1084 (own
// kind or own player; the sector is computed from x0+x1 for both axes), then
// store it in a free +0xF7C slot (or the one with the latest +0x10 time).
// Returns the slot or -1.
MATCH_FUNC(0x5654B0)
int C_cluster_55FA40::Add_5654B0(unsigned char b4, unsigned char x0, unsigned char y0,
                                unsigned char x1, unsigned char y1, unsigned char player,
                                unsigned char kind, short fc, unsigned char fe,
                                unsigned int time, int f14)
{
    int w = width_2ac;
    if (w > 0) {
        int h = height_2b0;
        if (h > 0) {
            int s = (x0 + x1) * 4;
            int cx = s / w / 2;
            int cy = s / h / 2;
            if (cx > 4)
                cx = 3;
            if (cy > 4)
                cy = 3;
            int me = player_100->f0f0->id_9c;
            if (kind == me)
                cells_1084[cx][cy].own_4++;
            else if (player == me)
                cells_1084[cx][cy].own_8++;
        }
    }
    int best = -1;
    int i;
    for (i = 0; i < count_f78; i++) {
        if (recs_f7c[i].id_0 == -1) {
            best = i;
            break;
        }
        if (best == -1 || recs_f7c[best].time_10 < recs_f7c[i].time_10)
            best = i;
    }
    if (best != -1) {
        recs_f7c[best].id_0 = i;
        recs_f7c[best].b_4 = b4;
        recs_f7c[best].x0_5 = x0;
        recs_f7c[best].y0_6 = y0;
        recs_f7c[best].x1_7 = x1;
        recs_f7c[best].y1_8 = y1;
        recs_f7c[best].player_9 = player;
        recs_f7c[best].kind_a = kind;
        recs_f7c[best].f_c = fc;
        recs_f7c[best].f_e = fe;
        recs_f7c[best].time_10 = time;
        recs_f7c[best].f14 = f14;
    }
    return best;
}

// 0x567A50 — clear the per-player tables and re-add every record not owned by
// `player` (and, unless since == -1, seen at or after `since`).
#include <string.h>
#pragma intrinsic(memset)
MATCH_FUNC(0x567A50)
void C_cluster_55FA40::Rebuild_567A50(int player, unsigned int since)
{
    memset(table_1338, 0, sizeof(table_1338));
    memset(arr_1ff8, 0, sizeof(arr_1ff8));
    memset(arr_2018, 0, sizeof(arr_2018));
    memset(arr_2038, 0, sizeof(arr_2038));
    for (int i = 0; i < count_2b8; i++) {
        if (recs_2bc[i].id_0 != -1 && recs_2bc[i].b_b != player &&
            (since == (unsigned int)-1 || recs_2bc[i].time_24 >= since))
            Add_567980(recs_2bc[i].id_0);
    }
}
#pragma function(memset)

// 0x565B80 — the nearest recorded non-gaia enemy object (not yet marked in the
// +0x300 grid, in the unit's map zone) for unit id: its tile goes to out and
// the grid cell is set to whether the unit's +0x1C0 test fails there.
#ifndef MATCHED_NATIVE
struct Pt565B80 { int x, y, z; };
class Unit565B80 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b(); virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s4a(); virtual void s4b(); virtual void s4c(); virtual void s4d(); virtual void s4e(); virtual void s4f(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s5a(); virtual void s5b(); virtual void s5c(); virtual void s5d(); virtual void s5e(); virtual void s5f(); virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69(); virtual void s6a(); virtual void s6b(); virtual void s6c(); virtual void s6d(); virtual void s6e(); virtual void s6f();
    virtual int Test_1C0(Pt565B80 p, float r, int a, int* b, int c, int d, int e);   // +0x1C0
    char Zone_52BEA0();
    char ZoneAt_52BDB0(int x, int y);
    float Dist_52B510(float x, float y, float z);
    int id_4;
    Type55FA40* type_8;
    char pad_0c[0x40 - 0xc];
    float z_40;
};
#endif
class S56SetBulk {
public:
    void SetInt_565B70(int v);
};

MATCH_FUNC(0x565B70)
void S56SetBulk::SetInt_565B70(int v)
{
    *(int*)((char*)this + 0xf80) = v;
}

MATCH_FUNC(0x565B80)
int C_cluster_55FA40::Target_565B80(int id, int* out)
{
#ifndef MATCHED_NATIVE
    Unit565B80* u = (Unit565B80*)((C_vt61D5A8*)player_100)->Get_410F20(id);
    if (id) {
        char zone = u->Zone_52BEA0();
        Rec55FA40* best = 0;
        int bestd = -1;
        for (int i = 0; i < count_2b8; i++) {
            if (recs_2bc[i].id_0 == -1)
                continue;
            if (recs_2bc[i].b_b == player_100->f0f0->id_9c)
                continue;
            if (!recs_2bc[i].b_b)
                continue;
            if (IsSet_55EAD0(recs_2bc[i].x_8, recs_2bc[i].y_9) == 1)
                continue;
            if (u->ZoneAt_52BDB0(recs_2bc[i].x_8, recs_2bc[i].y_9) != zone)
                continue;
            int d = (int)u->Dist_52B510(recs_2bc[i].x_8, recs_2bc[i].y_9, recs_2bc[i].z_a);
            if (!best || bestd > d) {
                best = &recs_2bc[i];
                bestd = d;
            }
        }
        if (best) {
            out[0] = best->x_8;
            out[1] = best->y_9;
            Pt565B80 p;
            p.x = out[0];
            p.y = out[1];
            p.z = (int)u->z_40;
            int tmp;
            if (!u->Test_1C0(p, u->type_8->f2c - 1.0f, -1, &tmp, -1, -1, 0))
                grid_300.Set_4736C0(out[0], out[1], 1);
            else {
                grid_300.Set_4736C0(out[0], out[1], 0);
                return 1;
            }
        }
    }
    return 0;
#else
    return 0;
#endif
}

// 0x565D70 — count +0x2BC records of `player` (-1: any player 0x18 accepts)
// within r tiles of (x, y).
MATCH_FUNC(0x565D70)
int C_cluster_55FA40::CountNear_565D70(int player, int x, int y, int r)
{
    int r2 = r * r;
    int n = 0;
    for (int i = 0; i < count_2b8; i++) {
        if (player != -1) {
            if (recs_2bc[i].b_b != player)
                continue;
        } else if (!player_100->f0f0->Check_18(recs_2bc[i].b_b))
            continue;
        int dx = recs_2bc[i].x_8 - x;
        int dy = recs_2bc[i].y_9 - y;
        if (dy * dy + dx * dx <= r2)
            n++;
    }
    return n;
}

#ifndef MATCHED_NATIVE
#include "ui/C_vt620BF8.hpp"
extern char g_7519A0;
extern char g_7519C8;
#endif
// 0x5662B0 — paint the footprints of `player`'s recorded objects into the
// global byte grid 0x7519C8 (origin x0, y0); returns the grid maximum.
MATCH_FUNC(0x5662B0)
int C_cluster_55FA40::Paint_5662B0(int player, int x0, int y0)
{
#ifndef MATCHED_NATIVE
    C_vt620BF8* g = (C_vt620BF8*)&g_7519C8;
    g->Fill_473500(0);
    g->SetOrigin_41ADB0(x0, y0);
    for (int i = 0; i < count_2b8; i++) {
        if (recs_2bc[i].b_b != player)
            continue;
        Unit55F9B0* o = (Unit55F9B0*)((C_vt61D5A8*)player_100)->Get_410F20(recs_2bc[i].id_0);
        if (!o)
            continue;
        int r = (int)o->type_8->f2c;
        int x = (int)o->x_38;
        int x1 = x - r;
        int x2 = x + r;
        int y = (int)o->y_3c;
        int y1 = y - r;
        int y2 = y + r;
        g->FillRectAt_473820(x1, y1, x2, y2, o->V124() > 0.0f ? 5 : 1);
    }
    return g->Max_473AB0();
#else
    return 0;
#endif
}

// 0x5663C0 — paint the kind-`kind` +0xF7C rectangles of this AI's player into
// the global byte grid 0x7519A0 (origin x0, y0); returns the grid maximum.
MATCH_FUNC(0x5663C0)
int C_cluster_55FA40::Paint_5663C0(int kind, int x0, int y0)
{
#ifndef MATCHED_NATIVE
    C_vt620BF8* g = (C_vt620BF8*)&g_7519A0;
    g->Fill_473500(0);
    g->SetOrigin_41ADB0(x0, y0);
    for (int i = 0; i < count_f78; i++) {
        if (recs_f7c[i].kind_a == kind && recs_f7c[i].player_9 == player_100->f0f0->id_9c)
            g->FillRectAt_473820(recs_f7c[i].x0_5, recs_f7c[i].y0_6, recs_f7c[i].x1_7, recs_f7c[i].y1_8, 1);
    }
    return g->Max_473AB0();
#else
    return 0;
#endif
}

// 0x566470 — append v to id array k (reallocating it one larger).
MATCH_FUNC(0x566470)
void C_cluster_55FA40::Append_566470(int k, int v)
{
    int* p = (int*)sub_5F8F60(counts_1148[k] * 4 + 4);
    int i;
    for (i = 0; i < counts_1148[k]; i++)
        p[i] = lists_1144[k][i];
    p[i] = v;
    if (lists_1144[k])
        sub_5F90B0(lists_1144[k]);
    lists_1144[k] = p;
    counts_1148[k]++;
}

// 0x566500 — record a building of a tracked class (k: 0 other, 1 class 0xF,
// 2 class 8, 3 class 0x20) in the +0x114C arrays (grown x2, from 100) with
// its tile, the distance/id of the nearest usable drop site (0x566A50) and
// the per-class best; a new record also flags +0x1324..+0x132C when it is
// near the town center (sn[0x56]/sn[0x57]).
// WIP: only the found-record path: orig keeps (int)d in edi and turns i into
// i*24 in ebp; ours puts i*24 in edi and spills (int)d. Tried shared d/id/di
// locals, di + di, inline Upd/Best helpers.
WIP_FUNC(0x566500)
int C_cluster_55FA40::M_566500(Obj55FA40* o)
{
#ifndef MATCHED_NATIVE
    int k;
    short cls = o->type_8->f16;
    if (cls == 0xf)
        k = 1;
    else if (cls == 8)
        k = 2;
    else
        k = (cls == 0x20) ? 3 : 0;
    if (counts_115c[k] == caps_116c[k] || !recs_114c[k]) {
        int nc;
        if (!caps_116c[k])
            nc = 100;
        else
            nc = caps_116c[k] * 2;
        Rec18_55FA40* p = (Rec18_55FA40*)sub_5F8F60(nc * sizeof(Rec18_55FA40));
        if (!p)
            return 0;
        int j = 0;
        for (; recs_114c[k] && j < caps_116c[k]; j++) {
            p[j].id_0 = recs_114c[k][j].id_0;
            p[j].x_4 = recs_114c[k][j].x_4;
            p[j].y_5 = recs_114c[k][j].y_5;
            p[j].b_6 = recs_114c[k][j].b_6;
            p[j].f8 = recs_114c[k][j].f8;
            p[j].b_c = recs_114c[k][j].b_c;
            p[j].b_d = recs_114c[k][j].b_d;
            p[j].f_e = recs_114c[k][j].f_e;
            p[j].kind_f = recs_114c[k][j].kind_f;
            p[j].id_10 = recs_114c[k][j].id_10;
            p[j].f14 = recs_114c[k][j].f14;
        }
        for (; j < nc; j++) {
            p[j].id_0 = -1;
            p[j].x_4 = 0;
            p[j].y_5 = 0;
            p[j].b_6 = 0;
            p[j].f8 = 0xff;
            p[j].b_c = 0;
            p[j].b_d = 0;
            p[j].f_e = 0xff;
            p[j].kind_f = 0xff;
            p[j].id_10 = -1;
            p[j].f14 = -1;
        }
        if (recs_114c[k])
            sub_5F90B0(recs_114c[k]);
        recs_114c[k] = p;
        caps_116c[k] = nc;
    }
    int i;
    for (i = 0; i < counts_115c[k]; i++) {
        if (recs_114c[k][i].id_0 == o->id_4) {
            int id = -1;
            float d = Nearest_566A50(o, 1, &id);
            if (d > 255.0f)
                d = 255.0f;
            int di = (int)d;
            recs_114c[k][i].f8 = di * 2;
            recs_114c[k][i].id_10 = id;
            recs_114c[k][i].f_e = (unsigned char)(int)d;
            if (di < best_11bc[k] || best_11bc[k] == -1) {
                best_11bc[k] = di;
                ids_11cc[k] = recs_114c[k][i].id_0;
            }
            return 1;
        }
    }
    recs_114c[k][counts_115c[k]].id_0 = o->id_4;
    recs_114c[k][counts_115c[k]].x_4 = (unsigned char)(int)o->x_38;
    recs_114c[k][counts_115c[k]].y_5 = (unsigned char)(int)o->y_3c;
    recs_114c[k][counts_115c[k]].b_6 = 0;
    recs_114c[k][counts_115c[k]].b_c = 0;
    recs_114c[k][counts_115c[k]].b_d = 0;
    recs_114c[k][counts_115c[k]].kind_f = (unsigned char)k;
    int id = -1;
    float d = Nearest_566A50(o, 1, &id);
    if (d > 255.0f)
        d = 255.0f;
    recs_114c[k][counts_115c[k]].f_e = (unsigned char)(int)d;
    recs_114c[k][counts_115c[k]].id_10 = id;
    int di = (int)d;
    recs_114c[k][counts_115c[k]].f8 = di * 2;
    recs_114c[k][counts_115c[k]].f14 = -1;
    if (di < best_11bc[k] || best_11bc[k] == -1) {
        best_11bc[k] = di;
        ids_11cc[k] = recs_114c[k][counts_115c[k]].id_0;
    }
    counts_115c[k]++;
    Unit55FA40* tc = player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    switch (k) {
    case 3:
        if (!tc || ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)tc) < (float)player_100->attrs.Get_579640(0x56))
            flag_1328 = 1;
        break;
    case 2:
        if (!tc || ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)tc) < (float)player_100->attrs.Get_579640(0x56))
            flag_132c = 1;
        break;
    case 0:
        if (o->type_8->f16 == 7) {
            if (!tc || ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)tc) < (float)player_100->attrs.Get_579640(0x57))
                flag_1324 = 1;
        }
        break;
    }
#endif
    return 1;
}

// 0x566A50 — distance to the nearest listed (+0x338) building that o's unit
// class can use (by building class; walls 0x6D only if walls) in o's map zone;
// its id goes to *id (-1 if none).
#ifndef MATCHED_NATIVE
inline World55FA40* World_566A50() { return (World55FA40*)g_6645c4->field_41c; }
#endif
MATCH_FUNC(0x566A50)
float C_cluster_55FA40::Nearest_566A50(Obj55FA40* o, int walls, int* id)
{
#ifndef MATCHED_NATIVE
    float best = 3.4028235e38f;
    *id = -1;
    char zone = o->Zone_52BEA0();
    for (int i = 0; i < list_338.count; i++) {
        Obj55FA40* t = World_566A50()->Find_5EA420(list_338.Ref(i));
        if (!t)
            continue;
        int type = t->type_8->f10;
        if (type == 0x6d && !walls)
            continue;
        short cls = o->type_8->f16;
        switch (cls) {
        case 7: case 9: case 10: case 33: case 49: case 58:
            if (type != 0x44 && type != 0x6d)
                continue;
            break;
        case 5: case 31:
            if (type != 0x2d)
                continue;
            break;
        case 15:
            if (type != 0x232 && type != 0x6d)
                continue;
            break;
        case 8: case 32:
            if (type != 0x248 && type != 0x6d)
                continue;
            break;
        default:
            continue;
        }
        if (cls != 0x21 && o->ZoneAt_52BDB0((int)t->x_38, (int)t->y_3c) != zone)
            continue;
        float dx = t->x_38 - o->x_38;
        float dy = t->y_3c - o->y_3c;
        float d = dx * dx + dy * dy;
        if (d < best) {
            best = d;
            *id = t->id_4;
        }
    }
    return (float)sqrt(best);
#else
    return 0;
#endif
}

// 0x566C80 — the nearest listed (+0x338) building in u's map zone whose class
// suits u's +0x4C kind (0/15-17: 0x44, 1: 0x232, 2/3: 0x248; walls 0x6D always).
MATCH_FUNC(0x566C80)
Obj55FA40* C_cluster_55FA40::Nearest_566C80(Obj55FA40* u)
{
#ifndef MATCHED_NATIVE
    Obj55FA40* best = 0;
    float bestd = 1000.0f;
    char zone = u->Zone_52BEA0();
    for (int i = 0; i < list_338.count; i++) {
        Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(list_338.Ref(i));
        if (!o)
            continue;
        if (u->ZoneAt_52BDB0((int)o->x_38, (int)o->y_3c) != zone)
            continue;
        int type = o->type_8->f10;
        switch (u->f4c) {
        case 0: case 15: case 16: case 17:
            if (type != 0x44 && type != 0x6d)
                continue;
            break;
        case 1:
            if (type != 0x232 && type != 0x6d)
                continue;
            break;
        case 2: case 3:
            if (type != 0x248 && type != 0x6d)
                continue;
            break;
        case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
        default:
            continue;
        }
        float dx = o->x_38 - u->x_38;
        float dy = o->y_3c - u->y_3c;
        float d = (float)sqrt(dx * dx + dy * dy);
        if (!best || d < bestd) {
            bestd = d;
            best = o;
        }
    }
    return best;
#else
    return 0;
#endif
}

// 0x566E60 — per-class nearest-target refresh: reset the class k best/id
// slots, walk the +0x114C record array (0x18 stride) for active entries with
// an object whose self-class the nearest-building search can use, clamp the
// distance at 255.0, store the doubled truncated value at +8 and the truncated
// distance/id at +0xE/+0x10, keep the smallest distance/id, and mark the best
// slot -1 when nothing qualified.
// WIP (272 vs 285): the logic is complete but the local layout differs — the
// original takes no frame, keeps k in edi and uses the caller arg-area scratch
// for the id out-param, while ours allocates 8 bytes and keeps k in ebp.
// Tried hoisting the id local / reusing it, both branch orders, pointer-walk
// vs `off` local: same frame. Register/stack-allocation plateau.
WIP_FUNC(0x566E60)
void C_cluster_55FA40::M_566E60(int k)
{
    best_11bc[k] = 0x7fffffff;
    ids_11cc[k] = -1;
    if (counts_115c[k] > 0)
    {
        int off = 0;
        for (int i = 0; i < counts_115c[k]; i++, off += 0x18)
        {
            Rec18_55FA40* e = (Rec18_55FA40*)((char*)recs_114c[k] + off);
            if (e->b_d == 1)
                continue;
            Obj55FA40* o = (Obj55FA40*)((C_vt61D5A8*)player_100)->Get_410F20(e->id_0);
            if (!o)
                continue;
            int id = -1;
            float d = Nearest_566A50(o, 1, &id);
            if (d > 255.0f)
                d = 255.0f;
            e->f8 = (int)d * 2;
            e->f_e = (unsigned char)d;
            e->id_10 = id;
            unsigned char v = e->f_e;
            if (v < best_11bc[k])
            {
                best_11bc[k] = v;
                ids_11cc[k] = e->id_0;
            }
        }
    }
    if (best_11bc[k] == 0x7fffffff)
        best_11bc[k] = -1;
}

// 0x566F80 — recompute the best (smallest f_e) unflagged record of class k.
MATCH_FUNC(0x566F80)
void C_cluster_55FA40::Best_566F80(int k)
{
    best_11bc[k] = 0x7fffffff;
    ids_11cc[k] = -1;
    for (int i = 0; i < counts_115c[k]; i++) {
        if (recs_114c[k][i].b_d != 1 && recs_114c[k][i].f_e < best_11bc[k]) {
            best_11bc[k] = recs_114c[k][i].f_e;
            ids_11cc[k] = recs_114c[k][i].id_0;
        }
    }
    if (best_11bc[k] == 0x7fffffff)
        best_11bc[k] = -1;
}

// 0x567020 — set b_c of record id in class k's array; 1 if found.
MATCH_FUNC(0x567020)
int C_cluster_55FA40::Mark_567020(int k, int id, char v)
{
    for (int i = 0; i < counts_115c[k]; i++)
        if (recs_114c[k][i].id_0 == id) {
            recs_114c[k][i].b_c = v;
            return 1;
        }
    return 0;
}

// 0x567070 — collect into `out` the ids of recorded objects of players 0x18
// accepts that are alive, at most state 2 and whose range (+0x128) reaches
// (x, y).
#ifndef MATCHED_NATIVE
class Unit567070 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b(); virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49();
    virtual float Range_128();   // +0x128
    float Dist_52B510(float x, float y, int flag);
    int id_4;
    char pad_08[0x30 - 0x8];
    float hp_30;
    char pad_34[0x48 - 0x34];
    unsigned char state_48;
};
#endif
MATCH_FUNC(0x567070)
void C_cluster_55FA40::Collect_567070(float x, float z, float y, List55FA40* out)
{
#ifndef MATCHED_NATIVE
    out->count = 0;
    for (int i = 0; i < count_2b8; i++) {
        if (!player_100->f0f0->Check_18(recs_2bc[i].b_b))
            continue;
        Unit567070* o = (Unit567070*)((C_vt61D5A8*)player_100)->Get_410F20(recs_2bc[i].id_0);
        if (!o)
            continue;
        if (o->state_48 > 2)
            continue;
        if (o->hp_30 < 1e-7f)
            continue;
        float d = o->Dist_52B510(x, y, 0);
        if (o->Range_128() < d)
            continue;
        out->AddInline(o->id_4);
    }
#endif
}

// 0x5671F0 — for unit id: the class-0x2A record (refreshing its tile) whose
// object is idle, accepted by the player's +0x88 map test, in the unit's map
// zone and not excluded by 0x583670, with the smallest distance * (crowding+1).
#ifndef MATCHED_NATIVE
class Obj5671F0 {
public:
    float Dist_52B460(Obj5671F0* o);
    char Zone_52BEA0();
    char ZoneAt_52BDB0(int x, int y);
    int f0;
    int id_4;
    char pad_08[0x20 - 0x8];
    int f20;
    char pad_24[0x38 - 0x24];
    float x_38;
    float y_3c;
    float z_40;
    char pad_44[0x48 - 0x44];
    unsigned char state_48;
};
class Map5671F0 {
public:
    char Test_5DDB50(int x, int y);
};
class World5671F0 {
public:
    Obj5671F0* Find_5EA420(int id);
};
struct Player5671F0 {
    char pad_00[0x88];
    Map5671F0* map_88;
    World5671F0* world_8c;
};
class Attr5671F0 {
public:
    char Has_583670(int id);
};
#endif
MATCH_FUNC(0x5671F0)
Rec55FA40* C_cluster_55FA40::Pick_5671F0(int id)
{
#ifndef MATCHED_NATIVE
    Obj5671F0* t = ((Player5671F0*)player_100->f0f0)->world_8c->Find_5EA420(id);
    if (!t)
        return 0;
    Rec55FA40* best = 0;
    int bestd = -1;
    Map5671F0* map = ((Player5671F0*)player_100->f0f0)->map_88;
    for (int i = 0; i < count_2b8; i++) {
        if (recs_2bc[i].f6 != 0x2a)
            continue;
        Obj5671F0* o = (Obj5671F0*)((C_vt61D5A8*)player_100)->Get_410F20(recs_2bc[i].id_0);
        if (!o)
            continue;
        if (o->state_48 > 2)
            continue;
        int x = (int)o->x_38;
        int y = (int)o->y_3c;
        if (!map->Test_5DDB50(x, y))
            continue;
        if (o->f20)
            continue;
        recs_2bc[i].x_8 = (unsigned char)(int)o->x_38;
        recs_2bc[i].y_9 = (unsigned char)(int)o->y_3c;
        recs_2bc[i].z_a = (unsigned char)(int)o->z_40;
        int n = CountNear_565D70(-1, x, y, 5) + 1;
        int d = (int)t->Dist_52B460(o) * n;
        if (best && d >= bestd)
            continue;
        char zone = t->Zone_52BEA0();
        if (zone != t->ZoneAt_52BDB0((int)o->x_38, (int)o->y_3c))
            continue;
        if (((Attr5671F0*)&player_100->attrs)->Has_583670(o->id_4))
            continue;
        best = &recs_2bc[i];
        bestd = d;
    }
    return best;
#else
    return 0;
#endif
}

// 0x5673D0 — class 3 or 2 when its best distance exceeds AI setting 0xA6/0xA5, else -1.
MATCH_FUNC(0x5673D0)
int C_cluster_55FA40::Pick_5673D0()
{
    if (best_11bc[3] != -1 && best_11bc[3] > player_100->attrs.Get_579640(0xa6))
        return 3;
    if (best_11bc[2] != -1 && best_11bc[2] > player_100->attrs.Get_579640(0xa5))
        return 2;
    return -1;
}

// 0x5676C0 — the object's footprint: [x-r, y-r] .. [x+r, y+r] for a radius r
// truncated from the type's +0x34; an integral radius ends one tile earlier.
// 0x5675E0 — map the object's unit class (+0x16) to an AI group index.
MATCH_FUNC(0x5675E0)
int C_cluster_55FA40::Group_5675E0(Obj55FA40* o)
{
    int c = o->type_8->f16;
    if (c == 0x12 || c == 0x2b)
        return 5;
    if (c == 0x1c || c == 0x2e)
        return 3;
    if (c == 0xd || c == 0x36 || c == 0x37)
        return 4;
    if (c == 0xc || c == 0x39)
        return 2;
    if (c == 0x23 || c == 0x2f)
        return 7;
    if (c == 0x32)
        return 0;
    if (c == 6 || c == 0x2d || c == 0x38)
        return 1;
    if (c == 0 || c == 0x24 || c == 0x17 || c == 0x1a || c == 0x2c)
        return 6;
    if (c == 0x16 || c == 0x35)
        return 8;
    return -1;
}

MATCH_FUNC(0x5676C0)
void C_cluster_55FA40::Bounds_5676C0(Obj55FA40* o, int a2, int a3, int* lo, int* hi)
{
    float rad = o->type_8->f34;
    int r = (int)rad;
    if (rad != (float)r) {
        lo[0] = (int)o->x_38 - r;
        lo[1] = (int)o->y_3c - r;
        hi[0] = (int)o->x_38 + r;
        hi[1] = (int)o->y_3c + r;
    } else {
        lo[0] = (int)o->x_38 - r;
        lo[1] = (int)o->y_3c - r;
        hi[0] = (int)o->x_38 + r - 1;
        hi[1] = (int)o->y_3c + r - 1;
    }
}

// 0x567980 — count one object into the per-player tables (by class column)
// and the three per-player totals.
int __cdecl sub_55A680(short a, short b);
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
inline C_vt62D238* World_567BF0() { return g_6645c4->field_41c; }
#endif
class S567770 {
public:
    char pad_00[0x130c];
    void Set_567770(int index, unsigned char value);
};
MATCH_FUNC(0x567770)
void S567770::Set_567770(int index, unsigned char value)
{
    if (index >= 0 && index < 9)
        *(unsigned char*)((char*)this + 0x130c + index) = value;
}

class S567790 {
public:
    char pad_00[0x1315];
    void Set_567790(int index, unsigned char value);
};
MATCH_FUNC(0x567790)
void S567790::Set_567790(int index, unsigned char value)
{
    if (index >= 0 && index < 9)
        *(unsigned char*)((char*)this + 0x1315 + index) = value;
}

MATCH_FUNC(0x567980)
void C_cluster_55FA40::Add_567980(int id)
{
#ifndef MATCHED_NATIVE
    Obj55FA40* o = ((World55FA40*)World_567BF0())->Find_5EA420(id);
    if (!o)
        return;
    int col = sub_55A680(o->type_8->f10, o->type_8->f16);
    if (col < 0)
        return;
    Bump_567AE0(o->info_c->f9c, col, 1);
    if (M_5605B0(o)) {
        arr_2018[o->info_c->f9c - 1]++;
        if (M_560680(o))
            return;
        if (M_560660(o))
            return;
        arr_1ff8[o->info_c->f9c - 1]++;
    } else {
        arr_2038[o->info_c->f9c - 1]++;
    }
#endif
}

// 0x567AE0 — increment (inc != 0) or decrement a per-player table cell.
MATCH_FUNC(0x567AE0)
void C_cluster_55FA40::Bump_567AE0(int player, int col, char inc)
{
    if (player >= 1 && player <= 8 && col >= 0) {
        if (inc)
            table_1338[player - 1][col]++;
        else
            table_1338[player - 1][col]--;
    }
}

// 0x567B50 — per-player table lookup (player 1..8, column 0..0x66), -1 if out of range.
MATCH_FUNC(0x567B50)
int C_cluster_55FA40::Get_567B50(int player, int col)
{
    if (player >= 1 && player <= 8 && col >= 0 && col <= 0x66)
        return table_1338[player - 1][col];
    return -1;
}

// 0x567B90 — 0x567B50 with the column mapped from a unit class by 0x55A680.
MATCH_FUNC(0x567B90)
int C_cluster_55FA40::Get_567B90(int player, int cls)
{
    return Get_567B50(player, sub_55A680(cls, -1));
}

// 0x567BF0 — fraction of map cells whose grid value is 0xFF or 2.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
class Map567BF0 {
public:
    int W_47D9F0();
    int H_47DA00();
};
#endif
#include "sim/S567BC0.hpp"   // S567BC0 / S567BD0
class S567BE0 {
public:
    char pad_00[0x2034];
    int Get_567BE0(int index);
};
MATCH_FUNC(0x567BC0)
int S567BC0::Get_567BC0(int index)
{
    return *(int*)((char*)this + 0x1ff4 + index * 4);
}

MATCH_FUNC(0x567BD0)
int S567BD0::Get_567BD0(int index)
{
    return *(int*)((char*)this + 0x2014 + index * 4);
}

MATCH_FUNC(0x567BE0)
int S567BE0::Get_567BE0(int index)
{
    return *(int*)((char*)this + 0x2034 + index * 4);
}

MATCH_FUNC(0x567BF0)
float C_cluster_55FA40::Explored_567BF0()
{
#ifndef MATCHED_NATIVE
    int w = ((Map567BF0*)World_567BF0()->map_34)->W_47D9F0();
    int h = ((Map567BF0*)World_567BF0()->map_34)->H_47DA00();
    int n = 0;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int v = grid_300.Get_473690(x, y);
            if (v == 0xff || v == 2)
                n++;
        }
    return (float)n / (w * h);
#else
    return 0.0f;
#endif
}

// 0x567C90 — raise the three "target in range" flags: any live, unclaimed
// record object of list 0 (type class 7) / 2 / 3 within attr 0x57/0x56 of the
// player's 0x6D unit (or any, when that unit is gone).
MATCH_FUNC(0x567C90)
void C_cluster_55FA40::Check_567C90()
{
#ifndef MATCHED_NATIVE
    Unit55FA40* u = player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
    if (!flag_1324) {
        for (int i = 0; i < counts_115c[0]; i++) {
            if (recs_114c[0][i].b_d != 1 && recs_114c[0][i].b_c == 0) {
                Obj55FA40* o = ((World55FA40*)World_567BF0())->Find_5EA420(recs_114c[0][i].id_0);
                if (o && o->type_8->f16 == 7) {
                    if (!u) {
                        flag_1324 = 1;
                        break;
                    }
                    float d = ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)u);
                    if ((float)player_100->attrs.Get_579640(0x57) > d) {
                        flag_1324 = 1;
                        break;
                    }
                }
            }
        }
    }
    if (!flag_132c) {
        for (int i = 0; i < counts_115c[2]; i++) {
            if (recs_114c[2][i].b_d != 1 && recs_114c[2][i].b_c == 0) {
                Obj55FA40* o = ((World55FA40*)World_567BF0())->Find_5EA420(recs_114c[2][i].id_0);
                if (o) {
                    if (!u) {
                        flag_132c = 1;
                        break;
                    }
                    float d = ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)u);
                    if ((float)player_100->attrs.Get_579640(0x56) > d) {
                        flag_132c = 1;
                        break;
                    }
                }
            }
        }
    }
    if (!flag_1328) {
        for (int i = 0; i < counts_115c[3]; i++) {
            if (recs_114c[3][i].b_d != 1 && recs_114c[3][i].b_c == 0) {
                Obj55FA40* o = ((World55FA40*)World_567BF0())->Find_5EA420(recs_114c[3][i].id_0);
                if (o) {
                    if (!u) {
                        flag_1328 = 1;
                        break;
                    }
                    float d = ((Unit55FA40*)o)->Dist_52B460((Obj55FA40*)u);
                    if ((float)player_100->attrs.Get_579640(0x56) > d) {
                        flag_1328 = 1;
                        break;
                    }
                }
            }
        }
    }
#endif
}

// 0x567FC0 — List55FA40: is v in the list? (by reference)
// 0x567EB0 — mark every tile of object id's map zone as 2 in the +0x300
// grid, skipping 0xFF cells and terrain 0xF (0x5DDB50).
#ifndef MATCHED_NATIVE
class Map567EB0 { public: int Width_47D9F0(); int Height_47DA00(); };
inline Map567EB0* Map_567EB0() { return (Map567EB0*)World_567BF0()->map_34; }
#endif
// Register rotation only: the original loads g_6645c4->+0x41C into eax and
// the +0x34 map through eax (ours ecx), which rotates every later reload of
// the world chain. Tried inline getter / macro / struct view for the map,
// permute.py (no gain).
WIP_FUNC(0x567EB0)
void C_cluster_55FA40::MarkZone_567EB0(int id)
{
#ifndef MATCHED_NATIVE
    Obj55FA40* o = player_100->f0f0->world_8c->Find_5EA420(id);
    if (!o)
        return;
    char zone = o->Zone_52BEA0();
    Map55E640* map = player_100->f0f0->map_88;
    for (int x = 0; x < Map_567EB0()->Width_47D9F0(); x++) {
        for (int y = 0; y < Map_567EB0()->Height_47DA00(); y++) {
            if (o->ZoneAt_52BDB0(x, y) == zone && grid_300.Get_473690(x, y) != 0xff
                && map->Get_5DDB50(x, y) != 0xf)
                grid_300.Set_4736C0(x, y, 2);
        }
    }
#endif
}

MATCH_FUNC(0x567FC0)
int List55FA40::Contains_567FC0(const int& v)
{
    for (int k = 0; k < count && k < cap; k++)
        if (data[k] == v)
            return 1;
    return 0;
}

// 0x568000 — List55FA40: append v unless present; 1 if added.
MATCH_FUNC(0x568000)
int List55FA40::AddUnique_568000(int v)
{
    if (Contains(v))
        return 0;
    if (count > cap - 1)
        Grow(count + 1);
    data[count] = v;
    count++;
    return 1;
}

// 0x569BC0 — reset a 0x34-byte AI record: ids -1, bounds FLT_MAX, counters 0.
struct S569BC0 {
    int id_0;                     // +0
    int id_4;                     // +4
    int f8;                       // +8
    int fc;                       // +C
    float f10, f14, f18;          // +10
    int f1c;                      // +1C
    int f20, f24, f28, f2c, f30;  // +20
    void Reset_569BC0();
};
MATCH_FUNC(0x569BC0)
void S569BC0::Reset_569BC0()
{
    id_4 = -1;
    id_0 = -1;
    fc = 0;
    f1c = 0;
    f18 = 3.402823466e+38f;
    f14 = 3.402823466e+38f;
    f10 = 3.402823466e+38f;
    f30 = 0;
    f2c = 0;
    f28 = 0;
    f24 = 0;
    f20 = 0;
}

// 0x569C00 — reset a map-sized influence record: three (FLT_MAX, -1) pairs,
// the 0x3400-entry table and two counters.
struct S569C00 {
    float min_0, max_4;           // +0
    float min_8, max_c;           // +8
    float min_10, max_14;         // +10
    int cells_18[0x3400];         // +18
    int fd018;                    // +D018
    char pad_d01c[0xe020 - 0xd01c];
    int fe020;                    // +E020
    void Reset_569C00();
};
#pragma intrinsic(memset)
MATCH_FUNC(0x569C00)
void S569C00::Reset_569C00()
{
    min_8 = 3.402823466e+38f;
    min_0 = 3.402823466e+38f;
    min_10 = 3.402823466e+38f;
    max_c = -1.0f;
    max_4 = -1.0f;
    max_14 = -1.0f;
    memset(cells_18, 0, sizeof(cells_18));
    fd018 = 0;
    fe020 = 0;
}
#pragma function(memset)

// 0x569C40 — free the static id list at 0x751A18 (atexit cleanup).
extern List55FA40 g_751a18;
MATCH_FUNC(0x569C40)
void Free_569C40()
{
    if (g_751a18.data) {
        sub_5F90B0(g_751a18.data);
        g_751a18.data = 0;
    }
    g_751a18.count = 0;
    g_751a18.limit = 0;
    g_751a18.cap = 0;
}

// 0x569C70 — empty static helper of this TU (bare ret, no code/data refs;
// follows the 0x569C40 static-table cleanup).
MATCH_FUNC(0x569C70)
void M_569C70()
{
}

// 0x569DD0 — remember an attack: a ring node (+0x2094 sentinel) with the
// object's position, the target's id/class/size (min 4) and position (or -1,
// -1, 5 and the object's position again) and the world time.
#include <new>
struct Vec569DD0 {
    float x, y, z;
    Vec569DD0() { x = 0; y = 0; z = 0; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
struct Node569DD0 {
    int id_0;                   // +0
    Vec569DD0 pos_4;            // +4
    int target_10;              // +10
    int class_14;               // +14
    int size_18;                // +18
    Vec569DD0 pos_1c;           // +1C
    int time_28;                // +28
    Node569DD0* next_2c;        // +2C
    Node569DD0* prev_30;        // +30
    Node569DD0()
    {
        id_0 = -1;
        pos_4.Set(0, 0, 0);
        class_14 = -1;
        target_10 = -1;
        size_18 = 0;
        pos_1c.Set(0, 0, 0);
        time_28 = 0;
    }
};
struct Info569DD0 { char pad_00[0x9c]; int class_9c; };
class Unit569DD0 {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual float Size_128(); virtual void v12c(); virtual void v130(); virtual void v134();
    virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164();
    virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c();
    virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190(); virtual void v194();
    virtual void v198(); virtual void v19c(); virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac();
    virtual void v1b0(); virtual void v1b4(); virtual void v1b8(); virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual void v1c8(); virtual void v1cc(); virtual void v1d0(); virtual void v1d4(); virtual void v1d8(); virtual void v1dc();
    virtual void v1e0(); virtual void v1e4(); virtual void v1e8(); virtual void v1ec(); virtual void v1f0(); virtual void v1f4();
    virtual void v1f8(); virtual void v1fc(); virtual void v200(); virtual void v204(); virtual void v208(); virtual void v20c();
    virtual void v210(); virtual void v214(); virtual void v218(); virtual void v21c(); virtual void v220(); virtual void v224();
    virtual void v228(); virtual void v22c(); virtual void v230(); virtual void v234(); virtual void v238();
    virtual Vec569DD0 Pos_23C();  // +0x23C
    int id_4;                     // +0x04
    void* type_8;                 // +0x08
    Info569DD0* info_c;           // +0x0C
};
struct World569DD0 {
    char pad_00[0x10];
    int time_10;                  // +0x10
    Unit569DD0* Find_5EA420(int id);
};
extern "C" long __cdecl _ftol(float);
MATCH_FUNC(0x569DD0)
void C_cluster_55FA40::Track_569DD0(int id, int targetId)
{
#ifndef MATCHED_NATIVE
    Unit569DD0* o = ((World569DD0*)World_567BF0())->Find_5EA420(id);
    Unit569DD0* t = ((World569DD0*)World_567BF0())->Find_5EA420(targetId);
    if (!o)
        return;
    void* p = sub_5F8F60(sizeof(Node569DD0));
    if (!p)
        return;
    Node569DD0* n = new (p) Node569DD0;
    n->id_0 = id;
    n->pos_4 = o->Pos_23C();
    if (t) {
        n->target_10 = t->id_4;
        n->class_14 = t->info_c->class_9c;
        n->size_18 = (int)t->Size_128();
        if (n->size_18 < 4)
            n->size_18 = 4;
        n->pos_1c = t->Pos_23C();
    } else {
        n->target_10 = -1;
        n->class_14 = -1;
        n->size_18 = 5;
        n->pos_1c = o->Pos_23C();
    }
    n->time_28 = ((World569DD0*)World_567BF0())->time_10;
    n->next_2c = (Node569DD0*)&this->tracks_2094;
    n->prev_30 = ((Node569DD0*)&this->tracks_2094)->prev_30;
    ((Node569DD0*)&this->tracks_2094)->prev_30->next_2c = n;
    ((Node569DD0*)&this->tracks_2094)->prev_30 = n;
#endif
}

// 0x56A3B0 — rebuild the three candidate lists from the record table (only
// while the player still has its 0x6D unit) and push the next refresh 15 s out.
MATCH_FUNC(0x56A3B0)
void C_cluster_55FA40::Refresh_56A3B0()
{
    list_2060.Clear();
    list_2080.Clear();
    list_2070.Clear();
    if (player_100->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1)) {
        for (int i = 0; i < count_2b8; i++) {
            int id = recs_2bc[i].id_0;
            if (id != -1) {
                Obj55FA40* o = ((Ctx55FA40*)player_100->f0f0)->world_8c->Find_5EA420(id);
                if (o)
                    M_56A470(o);
            }
        }
    }
    next_2090 += 15000;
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

// 0x56F940 — List55FA40: element i, growing the storage to fit it.
MATCH_FUNC(0x56F940)
int* List55FA40::At_56F940(int i)
{
    if (i > cap - 1)
        Grow(i + 1);
    return &data[i];
}

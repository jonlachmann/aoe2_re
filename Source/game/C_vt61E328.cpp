#include "C_vt61E328.hpp"
#include <math.h>

extern float g_61c598;
extern float g_61C584;
extern float g_61c5a8;
extern int __cdecl Rand_5FCA45();   // rand

// Helper views used by 0x435AD0 (visibility/conversion tick).
struct T435AD0Tbl { int count; int pad; int xy[1]; };
struct T435AD0Map { char pad[0x8edc]; T435AD0Tbl** tbl_8edc; };
class T435AD0Player { public: int Get_48F970(); };
class T435AD0World {
public:
    char pad_00[0x34]; T435AD0Map* map_34;
    char pad_38[0x48 - 0x38]; short count_48; short pad_4a;
    T435AD0Player** players_4c;
    char pad_50[0x60 - 0x50]; float** terrain_60; // +0x60 [row][terrain] damage factors
    char pad_64[0xa8 - 0x64]; float dt_a8;
    int Has_5E68A0(int id);
    int PlayerTime_5E68C0(int id);
    class C_vt61E328* Get_5EA420(int id);
};
struct T435EB0Tech { char pad[0x14c]; int a_14c; char pad_150[0x494 - 0x150]; int a_494; };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct S436B50Ent { short a; short v; };
struct T435AD0Type {
    char pad[4]; unsigned char kind_4; char pad5[0x10 - 5]; short w_10;
    char pad_12[0x16 - 0x12]; short w_16;
    int field_18;                 // +0x18
    char pad_1c[0x2a - 0x1c];
    short hp_2a;                  // +0x2A max hit points
    char pad_2c[0x4c - 0x2c];
    class C_cluster_51FB60* snd_4c;     // +0x4C damage sound
    char pad_50[0xc8 - 0x50];
    int task_c8;                  // +0xC8
    int task_cc;                  // +0xCC
    char pad_d0[0x10c - 0xd0];
    unsigned char b_10c;          // +0x10C
    char pad_10d[0x11c - 0x10d];
    int field_11c;                // +0x11C
    unsigned char armor_kind_120; // +0x120 default armor class
    char pad_121;
    short narmor_122;             // +0x122 armor entries
    S436B50Ent* armor_124;        // +0x124 {class, amount}
    short count_128;              // +0x128
    short pad_12a;
    S436B50Ent* ents_12c;         // +0x12C
    short w_130;                  // +0x130 terrain modifier row (-1 none)
    char pad_132[0x134 - 0x132];
    float f134;                   // +0x134
    float f138;                   // +0x138
    char pad_13c[0x144 - 0x13c];
    short w_144;                  // +0x144
    short w_146;                  // +0x146
    char pad_148[0x14a - 0x148];
    short w_14a;                  // +0x14A
    char pad_14c[0x158 - 0x14c];
    float f158;                   // +0x158
    short w_15c;                  // +0x15C
    short w_15e;                  // +0x15E
};
class T435AD0Obj6c {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual int V_14(int a1, int a2, int a3, int a4, int a5, int a6);   // +0x14
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20();
    virtual void V_54(int a);                                          // +0x54
    void Update_412C30(int v);
    void F_416D20();
};
#include "engine-late/C_occgrid.hpp"   // g_772278 unit occupancy grid
class T435AD0Snd { public: void Flash_5D3AA0(int a, int b, int c, int d); };
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern OccGrid* g_772278;
extern unsigned int* g_77227c[];

// Views for the task queue at +0x130 and its current task (0x4363xx-0x436Cxx).
struct S436C70Res { char pad_00[4]; int field_4; };   // +0x04 result id
class T406170Task {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5();
    virtual short Kind_18();                                           // +0x18
    virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual int Retarget_30(C_vt61E328* o, float x, float y, float z); // +0x30
    virtual void Move_34(int a, float x, float y, float c);              // +0x34
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18();
    virtual S436C70Res* V_4C();                                        // +0x4C
    float TargetX_409DE0();
    float Get_409DF0();
    float TargetZ_409E00();
};
class T4060A0Queue {
public:
    void Clear_4058C0();
    unsigned char M_4060A0();
    T406170Task* M_406170();
};
class T4073F0Task {
public:
    T4073F0Task(C_vt61E328* o, float x, float y, float z, float a, int t);
    ~T4073F0Task();
    char body[0x44];
};
class T4039E0Task {
public:
    T4039E0Task(C_vt61E328* o, int a, float x, float y, float c);
    ~T4039E0Task();
    char body[0x40];
};
// 0x61D1D8-vtable entry built by 0x408F00; kind word at +0x04 is 0xc.
class T408F00Task {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12();
    virtual void Move_34(int a, float x, float y, float c);              // +0x34
    char pad_04[0x40 - 0x04];
    T408F00Task(C_vt61E328* o, int a2, float x, float y, float c);
};
struct S436D50Spr { char pad[6]; unsigned char x_6; unsigned char y_7; };
class T436DD0Vis { public: char Get_5DDB50(int x, int y); };
class T436DD0Player {
public:
    char pad_00[0x88]; T436DD0Vis* vis_88;
    char pad_8c[0x120 - 0x8c]; unsigned int mask_120; unsigned int mask_124;
};
class T435E30Owner {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void V_11C(int a1, int a2, int a3, int a4, int a5, int a6); // +0x11C
};
extern float g_61c5a8;

#ifndef MATCHED_NATIVE
// 0x434740 — ctor: base (0x407AA0) then the 0x61E328 vptr; a6 != 0 runs Init.
class T434740Base {
public:
    T434740Base(int a1, int a2, int a3, int a4, int a5, int a6);
    ~T434740Base();
    virtual void slot_000();
};
class C_vt61E328_434740 : public T434740Base {
public:
    C_vt61E328_434740(int a1, int a2, int a3, int a4, int a5, int a6);
    int Init_434970(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x434740)
C_vt61E328_434740::C_vt61E328_434740(int a1, int a2, int a3, int a4, int a5, int a6)
    : T434740Base(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        Init_434970(a1, a2, a3, a4, a5);
}

// 0x4347D0 — scalar deleting destructor: the 0x434860 dtor, then free when
// flags & 1 (raw-offset Sd4347D0 view).
extern void __cdecl sub_5F90B0(void* p);
class Td434860 {
public:
    void Other_434860();
};
MATCH_FUNC(0x4347D0)
C_vt61E328* C_vt61E328::D_4347D0(int flags)
{
    ((Td434860*)this)->Other_434860();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4347F0 — stream ctor: base (0x407D50) then the 0x61E328 vptr; a3 != 0
// loads the rest (0x4349F0).
#include "game/C_vt61E328_4347F0.hpp"
MATCH_FUNC(0x4347F0)
C_vt61E328_4347F0::C_vt61E328_4347F0(int a1, int a2, int a3)
    : T4347F0Base(a1, a2, 0)
{
    if (a3)
        Load_4349F0(a1, a2);
}

// 0x434860 — dtor: move the attached sprites off the visibility map
// (0x5DCEF0, old mask vis_15c -> 0), then the base dtor (0x407DC0).
class C_vt61E328_434860 : public T4347F0Base {
public:
    int field_04;                 // +0x04, object id
    T435AD0Type* field_08;        // +0x08
    C_vt622368* owner_0c;       // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x138 - 0x40];
    S436D50Spr* field_138[9];     // +0x138
    unsigned int vis_15c;         // +0x15C
    unsigned char radius_160;     // +0x160
    unsigned char field_161;      // +0x161
    ~C_vt61E328_434860();
};
MATCH_FUNC(0x434860)
C_vt61E328_434860::~C_vt61E328_434860()
{
    if (field_04 >= 0)
        g_772278->Update_5DCEF0(field_04, owner_0c->player_id, (int)x_38, (int)y_3c, field_161,
                           field_08->w_16, vis_15c, 0, (OccEntry**)field_138);
}
#endif

// 0x434900 — init variant (base 0x407E50): clear the sprite slots and the
// visibility state.
MATCH_FUNC(0x434900)
void C_vt61E328::Init_434900(int a1, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < 9; i++)
        field_138[i] = 0;
    radius_160 = 0;
    vis_15c = 0;
    field_161 = 0;
    field_16d = 0;
    field_16e = 0;
    field_16f = 0;
    Init_407E50(a1, a2, a3, a4, a5);
    field_168 = 0;
#endif
}

MATCH_FUNC(0x434970)
int C_vt61E328::Init_434970(int a1, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < 9; i++)
        field_138[i] = 0;
    radius_160 = 0;
    vis_15c = 0;
    field_161 = 0;
    field_16d = 0;
    field_16e = 0;
    field_16f = 0;
    field_164 = 0;
    Init_407E80(a1, a2, a3, a4, a5);
    field_4e = 0x32;
    field_168 = 0;
    field_16c = 0;
#endif
    return 1;
}

// 0x434B20 — save: base record (0x407FD0), then the +0x16D.. state.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
MATCH_FUNC(0x434B20)
void C_vt61E328::Save_434B20(int fd)
{
#ifndef MATCHED_NATIVE
    Save_407FD0(fd);
    sub_4BEBD0(fd, &field_16d, 1);
    sub_4BEBD0(fd, &field_16e, 1);
    sub_4BEBD0(fd, &field_16f, 1);
    sub_4BEBD0(fd, &field_168, 4);
    sub_4BEBD0(fd, &field_16c, 1);
    sub_4BEBD0(fd, &radius_160, 1);
    sub_4BEBD0(fd, &field_161, 1);
    sub_4BEBD0(fd, &field_164, 4);
#endif
}

// 0x4349F0 — load (base 0x407ED0): clear the sprite slots and visibility,
// then read the +0x16D.. state by save version.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
extern float g_6611fc;                                       // save-file version
MATCH_FUNC(0x4349F0)
int C_vt61E328::Load_4349F0(int fd, int a2)
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < 9; i++)
        field_138[i] = 0;
    radius_160 = 0;
    vis_15c = 0;
    field_161 = 0;
    Load_407ED0(fd, a2);
    field_4e = 0x32;
    if (g_6611fc >= 9.05f) {
        sub_4BE980(fd, &field_16d, 1);
        sub_4BE980(fd, &field_16e, 1);
        sub_4BE980(fd, &field_16f, 1);
    } else {
        field_16d = 0;
        field_16e = 0;
        field_16f = 0;
    }
    sub_4BE980(fd, &field_168, 4);
    if (g_6611fc >= 2.01f)
        sub_4BE980(fd, &field_16c, 1);
    if (g_6611fc >= 9.09f) {
        sub_4BE980(fd, &radius_160, 1);
        sub_4BE980(fd, &field_161, 1);
    }
    if (g_6611fc >= 10.02f)
        sub_4BE980(fd, &field_164, 4);
#endif
    return 1;
}

MATCH_FUNC(0x434BC0)
void C_vt61E328::M_434BC0()
{
#ifndef MATCHED_NATIVE
    StopActions_4088A0();
    if (field_6c) {
        field_6c->V_54(0);
        field_6c->F_416D20();
    }
#endif
}

MATCH_FUNC(0x434BE0)
float C_vt61E328::Get_434BE0(int unused)
{
    (void)unused;
    return g_61c598;
}

MATCH_FUNC(0x434BF0)
void C_vt61E328::M_434BF0(int a)
{
#ifndef MATCHED_NATIVE
    if (id_04 >= 0)
        g_772278->Update_5DCEF0(id_04, owner_0c->player_id, (int)x_38, (int)y_3c, field_161,
                           ((T435AD0Type*)master_08)->w_16, vis_15c, 0, (OccEntry**)field_138);
    SetType_408010(a);
    if (id_04 >= 0)
        g_772278->Update_5DCEF0(id_04, owner_0c->player_id, (int)x_38, (int)y_3c, field_161,
                           ((T435AD0Type*)master_08)->w_16, 0, vis_15c, (OccEntry**)field_138);
#endif
}

// 0x434CB0 — vtable +0x330: area damage around (x, y) with the type's blast
// radius (+0x138): every other object on the map tiles under the circle
// (except `skip`, and below this type's +0x13C level) whose footprint edge is
// inside the radius gets this object's damage (slot +0x10C), scaled down
// linearly outside half the radius, through its slot +0x78. 0 when no radius.
#ifndef MATCHED_NATIVE
struct T434CB0Tile { char pad_00[0xd]; unsigned char n_0d; char pad_0e[6]; C_vt61E328** objs_14; char pad_18[4]; };
struct T434CB0Map {
    char pad_00[8]; short w_08; short pad_0a; short h_0c;
    char pad_0e[0x8e8c - 0xe]; T434CB0Tile** rows_8e8c;
};
struct T434CB0Type { char pad_00[0x34]; float f34; float f38; char pad_3c[0x93 - 0x3c]; unsigned char b_93;
                     char pad_94[0x13c - 0x94]; unsigned char b_13c; };
class T434CB0Tgt {
public:
#define V4E(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4E(0) V4E(1) V4E(2) V4E(3) V4E(4) V4E(5) V4E(6)
#undef V4E
    virtual void v28(); virtual void v29();
    virtual void V_78(int a1, int a2, int a3, void* a4, int a5, int a6); // +0x78
};
MATCH_FUNC(0x434CB0)
bool C_vt61E328::Area_434CB0(float x, float y, float z, int a4, C_vt61E328* skip, C_vt61E328* a6)
{
    T434CB0Map* map = (T434CB0Map*)((T435AD0World*)owner_0c->world_8c)->map_34;
    float r = ((T435AD0Type*)master_08)->f138;
    float half = r * 0.5f;
    short wm = map->w_08 - 1;
    short hm = map->h_0c - 1;
    float r2 = r * r;
    if (r <= 0.0)
        return false;
    short x0 = (short)((int)(x - r) - 2);
    short x1 = (short)((int)(r + x) + 2);
    short y0 = (short)((int)(y - r) - 2);
    short y1 = (short)((int)(r + y) + 2);
    if (x0 < 0)
        x0 = 0;
    if (x1 > wm + 1)
        x1 = wm + 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 > hm + 1)
        y1 = hm + 1;
    for (short j = y0; j < y1; j++) {
        for (short i = x0; i < x1; i++) {
            T434CB0Tile* tile = &map->rows_8e8c[j][i];
            if (tile->n_0d == 0)
                continue;
            for (int k = 0; k < tile->n_0d; k++) {
                C_vt61E328* o = tile->objs_14[k];
                if (o == this)
                    continue;
                if (((T434CB0Type*)o->master_08)->b_93 < ((T434CB0Type*)master_08)->b_13c)
                    continue;
                if (o == skip)
                    continue;
                float dx = o->x_38 - x;
                float dy = o->y_3c - y;
                if (dx < 0.0f)
                    dx = -dx;
                if (dy < 0.0f)
                    dy = -dy;
                T434CB0Type* ot = (T434CB0Type*)o->master_08;
                float fx = ot->f34;
                float fy = ot->f38;
                float ex, ey;
                if (dx > fx)
                    ex = dx - fx;
                else
                    ex = 0.0f;
                if (dy > fy)
                    ey = dy - fy;
                else
                    ey = 0.0f;
                float d2 = ey * ey + ex * ex;
                if (r2 > d2) {
                    short q = (short)(Rand_5FCA45() * 100 / 32767);
                    if (q > ((T435AD0Type*)master_08)->w_146)
                        continue;
                    float f = V_10C(o);
                    float s = (float)sqrt(d2);
                    if (s > half)
                        f = (half - (s - half)) / half * f;
                    T435AD0Type* g = (T435AD0Type*)master_08;
                    ((T434CB0Tgt*)o)->V_78(g->count_128, (int)g->ents_12c, *(int*)&f, owner_0c, a4, 1);
                }
            }
        }
    }
    return true;
}
#endif

// 0x435170 — vtable +0x334: fire the type's projectile (+0x144 index into the
// owner's +0x74 prototypes; negative: none, returns 0) from the launch offset
// (+0x14C/+0x150 rotated by the facing +0xB8, +0x154 up), aimed at (x, y, z)
// (z = the tile's height when inside the map); with blast damage (+0x134 > 1
// and a radius +0x138) notify every human-player object under the circle (0x20F).
#ifndef MATCHED_NATIVE
struct T435170Type {
    char pad_00[0x2a]; short hp_2a; char pad_2c[0x34 - 0x2c]; float f34; float f38;
    char pad_3c[0x93 - 0x3c]; unsigned char b_93; char pad_94[0x134 - 0x94];
    float f134; float f138; unsigned char b_13c; char pad_13d[0x144 - 0x13d];
    short w_144; char pad_146[0x14c - 0x146]; float f14c; float f150; float f154;
};
struct T435170Tile { char pad_00[6]; unsigned char h_06; char pad_07[0xd - 7]; unsigned char n_0d;
                     char pad_0e[6]; C_vt61E328** objs_14; char pad_18[4]; };
struct T435170Map {
    char pad_00[8]; int w_08; int h_0c;
    char pad_10[0x8e8c - 0x10]; T435170Tile** rows_8e8c;
};
class T435170Proj { public: void TargetPoint_487D10(int a4, float x, float y, float z, float r, int a6, int a7); };
class T435170Proto {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6();
    virtual T435170Proj* Make_1C(void* owner, float x, float y, float z); // +0x1C
};
struct T435170Owner { char pad_00[0x74]; T435170Proto** protos_74; char pad_78[0x8c - 0x78]; T435AD0World* world_8c; };
class T435170Obj : public C_vt61E328 {
public:
    bool Fire_435170(float x, float y, float z, int a4);
};
// W10: matched with parentheses on the first square, `(w * w) + h * h` (the no-op
// node delays the faddp past the pz push, as in 0x46DEF0).
MATCH_FUNC(0x435170)
bool T435170Obj::Fire_435170(float x, float y, float z, int a4)
{
    T435170Type* t = (T435170Type*)master_08;
    short k = t->w_144;
    if (k >= 0) {
    float c = (float)cos(*(float*)((char*)this + 0xb8));
    float s = (float)sin(*(float*)((char*)this + 0xb8));
    float ns = -s;
    float px = ns * t->f14c + c * t->f150 + x_38;
    float py = c * t->f14c + s * t->f150 + y_3c;
    float pz = t->f154 + *(float*)&field_40;
    float h = t->f38;
    float w = t->f34;
    float r = (float)sqrt((w * w) + h * h) + t->f134 + 0.5f;
    T435170Proj* p = ((T435170Owner*)owner_0c)->protos_74[k]->Make_1C(owner_0c, px, py, pz);
    T435170Map* map = (T435170Map*)((T435AD0World*)owner_0c->world_8c)->map_34;
    if (y >= 0.0f && x >= 0.0f && map->w_08 > x && map->h_0c > y)
        z = map->rows_8e8c[(int)y][(int)x].h_06;
    p->TargetPoint_487D10(a4, x, y, z, r, field_164, 0);
    t = (T435170Type*)master_08;
    if (t->f134 > 1.0f && t->f138 > 0.0f) {
        short x0 = (short)((int)(x - t->f138) - 2);
        short x1 = (short)((int)(x + t->f138) + 2);
        short y0 = (short)((int)(y - t->f138) - 2);
        short y1 = (short)((int)(y + t->f138) + 2);
        if (x0 < 0)
            x0 = 0;
        T435170Map* m = (T435170Map*)((T435AD0World*)owner_0c->world_8c)->map_34;
        if (x1 > m->w_08 + 1)
            x1 = m->w_08 + 1;
        if (y0 < 0)
            y0 = 0;
        if (y1 > m->h_0c + 1)
            y1 = m->h_0c + 1;
        for (int j = y0; j < y1; j++) {
            for (int i = x0; i < x1; i++) {
                T435170Tile* tile = &((T435170Map*)((T435AD0World*)owner_0c->world_8c)->map_34)->rows_8e8c[j][i];
                if (tile->n_0d == 0)
                    continue;
                for (int n = 0; n < tile->n_0d; n++) {
                    C_vt61E328* o = tile->objs_14[n];
                    if (o == this)
                        continue;
                    if (((T435170Type*)o->master_08)->b_93 < ((T435170Type*)master_08)->b_13c)
                        continue;
                    if (((T435AD0Player*)o->owner_0c)->Get_48F970() != 1)
                        continue;
                    o->V_170(id_04, o->id_04, 0x20f, id_04, (int)o->hp_30,
                             ((T435170Type*)o->master_08)->hp_2a);
                }
            }
        }
    }
    V_170(id_04, id_04, 0x200, 0x258, -1, 0);
    return true;
    }
    return false;
}
#endif

// 0x435DF0 — re-target gate: when this's +0x10 matches the subobject's +0x11C,
// forward a non-null target +0x11C through slot +0x40, then run the base update 408990.
MATCH_FUNC(0x435DF0)
void C_vt61E328::M_435DF0(C_vt61E328* a1)
{
#ifndef MATCHED_NATIVE
    if (sprite_10 == ((T435AD0Type*)master_08)->field_11c) {
        int v = a1->f_11c;
        if (v)
            Vat_40(v);
    }
    Retype_408990(a1);
#endif
}

// 0x4354E0 — base placement/target guard (6 args). The damage amount goes to
// slot +0x78 as int bits (fstp to the dead arg1 home, mov/push): the call site
// saw that parameter as int, hence the T4354E0Tgt view.
#ifndef MATCHED_NATIVE
class T4354E0Tgt {
public:
#define V4E(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4E(0) V4E(1) V4E(2) V4E(3) V4E(4) V4E(5) V4E(6)
#undef V4E
    virtual void v28(); virtual void v29();
    virtual void V_78(int a1, int a2, int a3, void* a4, int a5, int a6); // +0x78
};
#endif
MATCH_FUNC(0x4354E0)
#ifndef MATCHED_NATIVE
bool C_vt61E328::M_4354E0(C_vt61E328* target, int a2, int a3, int a4, int a5, float a6)
{
    if (!target)
        return false;
    if (((T435AD0Type*)master_08)->f138 > g_61C584) {
        V_330(a3, a4, a5, a2, 0, target);
        return true;
    }
    if (((T435AD0Type*)master_08)->w_10 != 0x49 &&
        ((T435AD0Type*)master_08)->w_10 != 0x22f)
        V_170(id_04, id_04, 0x200, 0x258,
              target->id_04, 0);
    int q = Rand_5FCA45() * 100 / 32767;
    if (q > ((T435AD0Type*)master_08)->w_146 &&
        ((T435AD0Type*)master_08)->w_144 < 0)
        return true;
    float f = V_10C(target);
    f *= a6;
    T435AD0Type* g = (T435AD0Type*)master_08;
    ((T4354E0Tgt*)target)->V_78(g->count_128, (int)g->ents_12c, *(int*)&f, owner_0c, a2, 1);
    return true;
}
#endif

// 0x4355E0 — vtable +0x78: take damage. Hit points drop by the slot +0x7C
// amount; report it (slot +0x170, and to our owner's slot +0x11C when the
// attacker belongs to someone else), notify the owner (+0x120) on death,
// play the type's damage sound at the 0x52C240 spot.
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
class T4355E0Owner {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10) V4(11) V4(12) V4(13)
    V4(14) V4(15) V4(16)
    virtual void v68(); virtual void v69(); virtual void v70();
    virtual void V_11C(int id, int who, int msg, int from, int hp, int maxhp); // +0x11C
    virtual void V_120(int id, int who);                                       // +0x120
};
class T4355E0Self {
public:
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6)
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual float V_7C(int a1, int a2, float a3, void* a4, C_vt61E328* a5); // +0x7C
#undef V4
    char M_52C240(int* x, int* y);
};
MATCH_FUNC(0x4355E0)
void C_vt61E328::Damage_4355E0(int a1, int a2, float a3, void* a4, C_vt61E328* a5, int a6)
{
    hp_30 = hp_30 - ((T4355E0Self*)this)->V_7C(a1, a2, a3, a4, a5);
    int who = -1;
    if (a5) {
        if (((T435AD0Type*)a5->master_08)->kind_4 == 0x3c)
            who = a5->field_178;
        else
            who = a5->id_04;
        V_170(who, id_04, 0x1f4, a5->id_04, (int)hp_30, ((T435AD0Type*)master_08)->hp_2a);
        if (a5->owner_0c != owner_0c)
            ((T4355E0Owner*)owner_0c)->V_11C(id_04, who, 0x212, a5->id_04, (int)hp_30,
                                             ((T435AD0Type*)master_08)->hp_2a);
    }
    if (hp_30 < 1.0) {
        hp_30 = 0;
        ((T4355E0Owner*)owner_0c)->V_120(id_04, who);
    }
    if (((T435AD0Type*)master_08)->snd_4c) {
        int x, y;
        if (((T4355E0Self*)this)->M_52C240(&x, &y))
            ((T435AD0Type*)master_08)->snd_4c->Play_51FF10(1, x, y, -1, -1);
    }
}
#endif

// 0x4356F0 — damage of n attack entries {class, amount} against this
// object's armor (+0x124 list, default +0x120), scaled by the terrain factor
// and mult; at least 1 when anything was passed (no atk list: 0, no clamp).
// W5-01 logic fix: the `n > 0 && dmg < 1` clamp is inside `if (atk)` (orig
// jumps from the atk test straight to the epilogue). WIP (1 reg): after the
// loop the original reloads n into ebp (`mov ebp,[esp+0x24]; test ebp,ebp`),
// ours into eax. Tried cnt locals, `def` hoisted/re-read, early return,
// return-in-arm, nested ifs, i/n compare flips, permute --climb 8: stuck at 1.
#ifndef MATCHED_NATIVE
struct T4356F0Tile { char pad_00[5]; unsigned char terrain_5; };
WIP_FUNC(0x4356F0)
float C_vt61E328::Armor_4356F0(int n, S436B50Ent* atk, float mult, int a4, int a5)
{
    T435AD0Type* t = (T435AD0Type*)master_08;
    short row = t->w_130;
    int narm = t->narmor_122;
    S436B50Ent* arm = t->armor_124;
    float terr = 1.0f;
    if (row >= 0) {
        T4356F0Tile* tile = (T4356F0Tile*)tile_1c;
        if (tile) {
            terr = ((T435AD0World*)owner_0c->world_8c)->terrain_60[row][tile->terrain_5];
            if (terr == 0.0f)
                terr = 1.0f;
        }
    }
    float dmg = 0.0f;
    if (atk) {
        for (int i = 0; i < n; i++) {
            int def = t->armor_kind_120;
            int armor = def;
            if (arm && narm > 0) {
                for (int j = 0; j < narm; j++)
                    if (arm[j].a == atk[i].a)
                        armor = arm[j].v;
            }
            float fa = armor;
            float d = (atk[i].v - fa) * terr * mult;
            if (d > 0.0)
                dmg += d;
        }
        if (n > 0 && dmg < 1.0f)
            dmg = 1.0f;
    }
    return dmg;
}
#endif

MATCH_FUNC(0x435810)
unsigned char C_vt61E328::M_435810()
{
    if (field_168 > g_61C584)
        return 0;
    else
        return 1;
}

// sub_435830 (VA 0x435830, 0xF bytes) - member: copies the float at
// [+8]->+0x140 into this +0x168.

MATCH_FUNC(0x435830)
void C_vt61E328::M_435830()
{
    float* src = *(float**)((char*)this + 8);
    float t = *(float*)((char*)src + 0x140);
    this->field_168 = t;
}

// 0x435840 — best attack amount: the highest class-4 entry, else the highest
// of the default class and every entry; *b = the type's +0x15C.
#define TY_435840 ((T435AD0Type*)master_08)
MATCH_FUNC(0x435840)
void C_vt61E328::Attack_435840(short* a, short* b)
{
    int i;
    *a = -1;
    if (TY_435840->armor_124) {
        for (i = 0; i < TY_435840->narmor_122; i++) {
            if (TY_435840->armor_124[i].a == 4 && TY_435840->armor_124[i].v > *a)
                *a = TY_435840->armor_124[i].v;
        }
    }
    if (*a == -1) {
        *a = TY_435840->armor_kind_120;
        if (TY_435840->armor_124) {
            for (i = 0; i < TY_435840->narmor_122; i++) {
                if (TY_435840->armor_124[i].v > *a)
                    *a = TY_435840->armor_124[i].v;
            }
        }
    }
    *b = TY_435840->w_15c;
}

// 0x435900 — best armor amount: the highest class-4/3 entry, else the
// highest entry; *b = the type's +0x15E.
MATCH_FUNC(0x435900)
void C_vt61E328::Armor_435900(short* a, short* b)
{
    int i;
    *a = 0;
    if (TY_435840->ents_12c) {
        for (i = 0; i < TY_435840->count_128; i++) {
            if ((TY_435840->ents_12c[i].a == 4 || TY_435840->ents_12c[i].a == 3)
                && TY_435840->ents_12c[i].v > *a)
                *a = TY_435840->ents_12c[i].v;
        }
    }
    if (*a == 0) {
        if (TY_435840->ents_12c) {
            for (i = 0; i < TY_435840->count_128; i++) {
                if (TY_435840->ents_12c[i].v > *a)
                    *a = TY_435840->ents_12c[i].v;
            }
        }
    }
    *b = TY_435840->w_15e;
}

MATCH_FUNC(0x4359B0)
void C_vt61E328::M_4359B0(int* a, int* b)
{
    *a = *(int*)((char*)master_08 + 0x134);
    *b = *(int*)((char*)master_08 + 0x160);
}

MATCH_FUNC(0x4359E0)
void C_vt61E328::M_4359E0(int* a, int* b)
{
    *a = *(int*)((char*)master_08 + 0x140);
    *b = *(int*)((char*)master_08 + 0x164);
}

MATCH_FUNC(0x435A10)
void C_vt61E328::M_435A10(C_vt61E328* o)
{
#ifndef MATCHED_NATIVE
    M_41A410(o);
    if (o->id_04 >= 0)
        V_170(o->id_04, id_04, 0x2bb, ((T435AD0Type*)o->master_08)->w_16, 0, 0);
#endif
}

// 0x435A50 — update the attached object (`persist` via 52AE50), then if the
// object is alive move its sprites off the visibility map and clear the mask.
MATCH_FUNC(0x435A50)
void C_vt61E328::M_435A50(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    M_52AE50(a1, a2);
    if (inside_obj_20 && id_04 >= 0) {
        g_772278->Update_5DCEF0(id_04, owner_0c->player_id, (int)x_38, (int)y_3c, field_161,
                           ((T435AD0Type*)master_08)->w_16, vis_15c, 0, (OccEntry**)field_138);
        vis_15c = 0;
    }
#endif
}

MATCH_FUNC(0x435AD0)
unsigned char C_vt61E328::M_435AD0()
{
#ifndef MATCHED_NATIVE
    if (field_168 > g_61C584) {
        field_168 -= ((T435AD0World*)owner_0c->world_8c)->dt_a8;
        if (field_168 < g_61C584)
            field_168 = 0;
    }
    unsigned char r = M_4088C0();
    if (id_04 >= 0 && tile_1c != 0) {
        int x, y;
        unsigned int old;
        C_vt61E328* p;
        if (((T435AD0Type*)master_08)->kind_4 == 0x50 && (p = field_1c4) != 0) {
            x = (int)p->x_38;
            y = (int)p->y_3c;
            old = vis_15c;
            vis_15c = g_77227c[y][x];
            if (p->radius_160 > 0) {
                T435AD0Tbl* t = ((T435AD0World*)owner_0c->world_8c)->map_34->tbl_8edc[p->radius_160 - 1];
                int n = t->count;
                if (n >= 1) {
                    int* q = t->xy;
                    do {
                        vis_15c |= g_77227c[q[1] + y][q[0] + x];
                        q += 2;
                    } while (--n);
                }
            }
        } else {
            x = (int)x_38;
            y = (int)y_3c;
            old = vis_15c;
            vis_15c = g_77227c[y][x];
            if (radius_160 > 0) {
                T435AD0Tbl* t = ((T435AD0World*)owner_0c->world_8c)->map_34->tbl_8edc[radius_160 - 1];
                int n = t->count;
                if (n >= 1) {
                    int* q = t->xy;
                    do {
                        vis_15c |= g_77227c[q[1] + y][q[0] + x];
                        q += 2;
                    } while (--n);
                }
            }
        }
        unsigned int nv = vis_15c;
        if (nv != old) {
            g_772278->Update_5DCEF0(id_04, owner_0c->player_id, x, y, field_161,
                               ((T435AD0Type*)master_08)->w_16, old, nv, (OccEntry**)field_138);
            if (field_16c) {
                T435AD0World* w = ((T435AD0World*)owner_0c->world_8c);
                int found = -1;
                int i;
                for (i = 1; i < w->count_48; i++) {
                    if (i != owner_0c->player_id && (nv & (1 << i)) > 0) {
                        found = i;
                        break;
                    }
                }
                if (found >= 0 && !w->players_4c[found]->Get_48F970()) {
                    T435AD0Player* pl = ((T435AD0World*)owner_0c->world_8c)->players_4c[found];
                    SetOwner_4c(pl);
                    if (pl == (T435AD0Player*)g_6645c4->CurrentPlayer_41F840()) {
                        if (((T435AD0Type*)master_08)->kind_4 != 0x50 || field_1c4 == 0) {
                            g_6645c4->PlaySound_4222C0(0x26, 0, 0);
                            T435AD0Snd* s = (T435AD0Snd*)g_6645c4->slot_011();
                            if (s)
                                s->Flash_5D3AA0(id_04, 0x5dc, 2, 4);
                        }
                    }
                    if (field_16c == 1)
                        field_16c = 0;
                }
            }
        }
    }
    if (field_6c && ((T435AD0World*)owner_0c->world_8c)->Has_5E68A0(owner_0c->player_id))
        field_6c->Update_412C30(((T435AD0World*)owner_0c->world_8c)->PlayerTime_5E68C0(owner_0c->player_id));
    return r;
#else
    return 0;
#endif
}

MATCH_FUNC(0x435E30)
void C_vt61E328::M_435E30(int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (state_48 == 2 || (state_48 == 0 && a3 == 0x1f4)) {
        if (field_6c == 0 || !field_6c->V_14(a1, a2, a3, a4, a5, a6)) {
            if (a3 != 0x2bb)
                ((T435E30Owner*)owner_0c)->V_11C(a1, a2, a3, a4, a5, a6);
        }
    }
}

// 0x435EB0 — attack unit `id` with a missile task (0x401170, 0x68 bytes);
// a running kind-9 task on it is redirected. Kind-4 units first pick their
// projectile (slot +0x5C) from the owner's tech table.
class T401170Task {
public:
    T401170Task(C_vt61E328* o, C_vt61E328* target, int a, int b, int c,
                float r, float r2, short w, short w2);
    ~T401170Task();
    char body[0x68];
};
MATCH_FUNC(0x435EB0)
int C_vt61E328::M_435EB0(int id, int a2)
{
#ifndef MATCHED_NATIVE
    C_vt61E328* target = ((T435AD0World*)owner_0c->world_8c)->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a2 && field_130->M_4060A0() == 1 &&
        (C_vt61E328*)field_130->M_406170()->V_4C() == target &&
        (field_130->M_406170()->Kind_18() == 9 || field_130->M_406170()->Kind_18() == 7))
        return 1;
    if (field_130->M_4060A0() == 1 &&
        (C_vt61E328*)field_130->M_406170()->V_4C() == target &&
        field_130->M_406170()->Kind_18() == 9) {
        field_130->M_406170()->Move_34((int)target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    if (((T435AD0Type*)master_08)->w_16 == 4) {
        int p;
        if (((T435AD0Type*)master_08)->b_10c == 1) {
            p = ((T435EB0Tech*)owner_0c->objs)->a_14c;
            if (p)
                V_5C(p);
        } else {
            p = ((T435EB0Tech*)owner_0c->objs)->a_494;
            if (p)
                V_5C(p);
        }
    }
    T401170Task* task = new T401170Task(this, target, 0, 0, 0,
        ((T435AD0Type*)master_08)->f134, ((T435AD0Type*)master_08)->f158,
        ((T435AD0Type*)master_08)->w_144, ((T435AD0Type*)master_08)->w_14a);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}

// 0x4360A0 — move to (x, y, z) (task 0x4012F0, 0x68 bytes) unless the
// current task already goes there as kind 9/7 (a4 = 0 only); 1 when queued.
// The original compares all three coordinates against 0x409DE0.
class T4012F0Task {
public:
    T4012F0Task(C_vt61E328* o, float x, float y, float z, int a, int b, int c,
                float r, float r2, short w, short w2);
    ~T4012F0Task();
    char body[0x68];
};
MATCH_FUNC(0x4360A0)
int C_vt61E328::MoveTo_4360A0(float x, float y, float z, int a4)
{
#ifndef MATCHED_NATIVE
    if (!a4 && field_130->M_4060A0() == 1 &&
        field_130->M_406170()->TargetX_409DE0() == x &&
        field_130->M_406170()->TargetX_409DE0() == y &&
        field_130->M_406170()->TargetX_409DE0() == z &&
        (field_130->M_406170()->Kind_18() == 9 || field_130->M_406170()->Kind_18() == 7))
        return 1;
    T4012F0Task* task = new T4012F0Task(this, x, y, z, 0, 0, 0,
        ((T435AD0Type*)master_08)->f134, ((T435AD0Type*)master_08)->f158,
        ((T435AD0Type*)master_08)->w_144, ((T435AD0Type*)master_08)->w_14a);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}

// 0x436240 — attack unit `id` (task 0x407460, 0x44 bytes) unless that is
// already the current kind-1 task (a3 = 0 only); 1 when queued.
class T407460Task {
public:
    T407460Task(C_vt61E328* o, C_vt61E328* target, int a, int t);
    ~T407460Task();
    char body[0x44];
};
MATCH_FUNC(0x436240)
int C_vt61E328::Attack_436240(int id, int a2, int a3)
{
#ifndef MATCHED_NATIVE
    C_vt61E328* target = ((T435AD0World*)owner_0c->world_8c)->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a3 && field_130->M_4060A0() == 1 &&
        (C_vt61E328*)field_130->M_406170()->V_4C() == target &&
        field_130->M_406170()->Kind_18() == 1)
        return 1;
    T435AD0Type* ty = (T435AD0Type*)master_08;
    int t = ty->task_cc ? ty->task_cc : ty->task_c8;
    T407460Task* task = new T407460Task(this, target, a2, t);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}

MATCH_FUNC(0x436370)
int C_vt61E328::AttackPoint_436370(float a1, float a2, float a3, float a4, int a5, int a6)
{
#ifndef MATCHED_NATIVE
    if (!a5 && field_130->M_4060A0() == 1 &&
        field_130->M_406170()->TargetX_409DE0() == a1 &&
        field_130->M_406170()->Get_409DF0() == a2 &&
        field_130->M_406170()->TargetZ_409E00() == a3 &&
        field_130->M_406170()->Kind_18() == 1)
        return 1;
    if (field_130->M_4060A0() == 1 &&
        field_130->M_406170()->Retarget_30(this, a1, a2, a3) == 1)
        return 1;
    int t;
    if (a6) {
        t = ((T435AD0Type*)master_08)->task_c8;
    } else {
        t = ((T435AD0Type*)master_08)->task_cc;
        if (!t)
            t = ((T435AD0Type*)master_08)->task_c8;
    }
    T4073F0Task* task = new T4073F0Task(this, a1, a2, a3, a4, t);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}

// 0x436500 — gather from unit `id` (task 0x403DE0, 0x54 bytes, with the
// object from slot +0x320); a running kind-5 task is just redirected.
class T403DE0Task {
public:
    T403DE0Task(C_vt61E328* o, int r, C_vt61E328* target);
    ~T403DE0Task();
    char body[0x54];
};
MATCH_FUNC(0x436500)
int C_vt61E328::M_436500(int id, int a2)
{
#ifndef MATCHED_NATIVE
    C_vt61E328* target = ((T435AD0World*)owner_0c->world_8c)->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a2 && field_130->M_4060A0() == 1 &&
        (C_vt61E328*)field_130->M_406170()->V_4C() == target &&
        field_130->M_406170()->Kind_18() == 5)
        return 1;
    if (field_130->M_4060A0() == 1 && field_130->M_406170()->Kind_18() == 5) {
        field_130->M_406170()->Move_34((int)target, target->x_38, target->y_3c, target->field_40);
        return 1;
    }
    int r = V_320(target, target->x_38, target->y_3c, *(float*)&target->field_40, -1);
    if (!r)
        return 0;
    T403DE0Task* task = new T403DE0Task(this, r, target);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}

MATCH_FUNC(0x436690)
int C_vt61E328::M_436690(int a1, int a2, int a3)
{
#ifndef MATCHED_NATIVE
    if (!a3 && field_130->M_4060A0() == 1 && field_130->M_406170()->Kind_18() == 4)
        return 1;
    if (field_130->M_4060A0() == 1 && field_130->M_406170()->Kind_18() == 4) {
        field_130->M_406170()->Move_34(0, (float)a1, (float)a2, field_40);
        return 1;
    }
    T4039E0Task* task = new T4039E0Task(this, 0, (float)a1, (float)a2, field_40);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}

// 0x4367C0 — use unit `id` (task 0x402E10, 0x44 bytes, with the object
// from slot +0x320) unless that is the current kind-3 task (a2 = 0 only).
class T402E10Task {
public:
    T402E10Task(C_vt61E328* o, int r, C_vt61E328* target);
    ~T402E10Task();
    char body[0x44];
};
MATCH_FUNC(0x4367C0)
int C_vt61E328::M_4367C0(int id, int a2)
{
#ifndef MATCHED_NATIVE
    C_vt61E328* target = ((T435AD0World*)owner_0c->world_8c)->Get_5EA420(id);
    if (!target)
        return 0;
    if (!a2 && field_130->M_4060A0() == 1 &&
        (C_vt61E328*)field_130->M_406170()->V_4C() == target &&
        field_130->M_406170()->Kind_18() == 3)
        return 1;
    int r = V_320(target, target->x_38, target->y_3c, *(float*)&target->field_40, -1);
    if (!r)
        return 0;
    T402E10Task* task = new T402E10Task(this, r, target);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
#endif
    return 1;
}

// 0x436900 — existing kind-0xC task moves to the caller's position; otherwise
// build a 0x61D1D8 kind-0xC entry and move that instead.
MATCH_FUNC(0x436900)
int C_vt61E328::M_436900(float x, float y, float c, int d)
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1) {
        T406170Task* t = field_130->M_406170();
        if (t->Kind_18() == 0xc) {
            t = field_130->M_406170();
            t->Move_34(0, x, y, c);
            return 1;
        }
    }
    T408F00Task* task = new T408F00Task(this, 0, x, y, c);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
    ((T406170Task*)task)->Move_34((int)this, x, y, c);
    return 1;
#else
    return 0;
#endif
}

// 0x4369F0 — same kind-0xC move, but the new entry uses this's stored x/y/c and
// the existing-task arm moves to this's stored x/y/c.
MATCH_FUNC(0x4369F0)
int C_vt61E328::M_4369F0(int a1, float x, float y, float c)
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1) {
        T406170Task* t = field_130->M_406170();
        if (t->Kind_18() == 0xc) {
            t = field_130->M_406170();
            t->Move_34((int)this, x_38, y_3c, field_40);
            return 1;
        }
    }
    T408F00Task* task = new T408F00Task(this, 0, x_38, y_3c, field_40);
    if (!task)
        return 0;
    field_130->Clear_4058C0();
    V_318(task);
    ((T406170Task*)task)->Move_34((int)this, x, y, c);
    return 1;
#else
    return 0;
#endif
}

MATCH_FUNC(0x436AF0)
int C_vt61E328::M_436AF0()
{
#ifndef MATCHED_NATIVE
    field_130->Clear_4058C0();
    if (state_48 == 2)
        Vat_40(((S436B20Sub*)master_08)->field_18);
#endif
    return 1;
}

MATCH_FUNC(0x436B20)
int C_vt61E328::M_436B20()
{
    Vat_40(((S436B20Sub*)master_08)->field_18);
    return 1;
}

MATCH_FUNC(0x436B40)
float C_vt61E328::Get_436B40()
{
    return *(float*)((char*)master_08 + 0x140);
}

MATCH_FUNC(0x436B50)
float C_vt61E328::Sum_436B50()
{
    float r = g_61C584;
    T435AD0Type* t = (T435AD0Type*)master_08;
    S436B50Ent* e = t->ents_12c;
    int n;
    if (e && (n = t->count_128) > 0) {
        for (int i = 0; i < n; i++) {
            float v = (float)e[i].v;
            if (v > g_61C584)
                r += v;
        }
    }
    return r;
}

// 0x436BA0 — project a target's entry list into this's +0x7C slot with the
// target's V_10C(this) distance scaled by the target's master list.
MATCH_FUNC(0x436BA0)
void C_vt61E328::M_436BA0(C_vt61E328* target)
{
    float f = target->V_10C(this);
    T435AD0Type* g = (T435AD0Type*)target->master_08;
    V_7C(g->count_128, (int)g->ents_12c, f, target->owner_0c, target);
}

MATCH_FUNC(0x436BE0)
int C_vt61E328::M_436BE0(int a, int* out)
{
#ifndef MATCHED_NATIVE
    float d = Dist_52B460(a);
    *out = Get_12C() > d;
    if (Get_128() >= d && *out == 0)
        return 1;
#endif
    return 0;
}

MATCH_FUNC(0x436C50)
float C_vt61E328::Get_436C50()
{
    return *(float*)((char*)master_08 + 0x134);
}

MATCH_FUNC(0x436C60)
float C_vt61E328::Get_436C60()
{
    return *(float*)((char*)master_08 + 0x158);
}

// 0x436C70 — current-task id: queue must be active, task +0x4C must be non-null.
MATCH_FUNC(0x436C70)
int C_vt61E328::TargetId_436C70()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1) {
        T406170Task* t = field_130->M_406170();
        if (t->V_4C()) {
            t = field_130->M_406170();
            return t->V_4C()->field_4;
        }
    }
    return -1;
#else
    return 0;
#endif
}

MATCH_FUNC(0x436CC0)
float C_vt61E328::Get_436CC0()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1)
        return field_130->M_406170()->TargetX_409DE0();
    return g_61c5a8;
#else
    return 0;
#endif
}

// 0x436CF0 — current task's 409DF0 value, or the 0x61C5A8 default.
MATCH_FUNC(0x436CF0)
float C_vt61E328::Get_436CF0()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1)
        return field_130->M_406170()->Get_409DF0();
    return g_61c5a8;
#else
    return 0;
#endif
}

// 0x436D20 — current task's 409E00 value, or the 0x61C5A8 default.
MATCH_FUNC(0x436D20)
float C_vt61E328::Get_436D20()
{
#ifndef MATCHED_NATIVE
    if (field_130->M_4060A0() == 1)
        return field_130->M_406170()->TargetZ_409E00();
    return g_61c5a8;
#else
    return 0;
#endif
}

MATCH_FUNC(0x436D50)
void C_vt61E328::M_436D50(float a, float b, float c)
{
#ifndef MATCHED_NATIVE
    int ox = (int)x_38;
    int oy = (int)y_3c;
    SetLocation_48CF00(a, b, c);
    if (id_04 >= 0) {
        int nx = (int)x_38;
        int ny = (int)y_3c;
        if (nx != ox || ny != oy) {
            for (int i = 0; i < 9; i++) {
                S436D50Spr* sp = field_138[i];
                if (sp) {
                    sp->x_6 = nx;
                    sp->y_7 = ny;
                }
            }
        }
    }
#endif
}

MATCH_FUNC(0x436DD0)
char C_vt61E328::GetVisibility_436DD0(T436DD0Player* p)
{
#ifndef MATCHED_NATIVE
    char v = p->vis_88->Get_5DDB50((int)x_38, (int)y_3c);
    if (v != 0xf && radius_160) {
        if (vis_15c & p->mask_124)
            return 0xf;
        if (p->mask_120 & vis_15c)
            return (char)0x80;
    }
    return v;
#else
    return 0;
#endif
}

MATCH_FUNC(0x436220)
void C_vt61E328::M_436220(int a, int b)
{
    Vat_180(a, 1.0f, b);
}

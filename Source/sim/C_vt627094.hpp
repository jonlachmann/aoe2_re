// C_vt627094 — vtable class 0x627094 (skeleton: Source/skeleton/sim/
// C_vt627094_627094.h holds all slots and lifted methods). A unit action:
// +0x08 the acting unit, +0x0c its owner object, +0x10 target, +0x20 sub-action,
// +0x48 state byte (virtual slot 0x64 sets it).
#pragma once

#include "Function.hpp"

class C_vt627094;

class T51FF10 {
public:
    void Play_51FF10(int a, int b, int c, int d, int e);
};

struct T627094Tile {
    char pad_00[4];
    unsigned char field_04;       // +0x04 shape type
    char pad_05;
    unsigned char field_06;       // +0x06 elevation
    char pad_07[0x0f - 7];
    unsigned char field_0f;       // +0x0f
    char pad_10[0x1c - 0x10];
};

struct T627094Map {
    char pad_00[8];
    int field_08;                 // +0x08 width
    int field_0c;                 // +0x0c height
    char pad_10[0x8e8c - 0x10];
    T627094Tile** field_8e8c;     // +0x8e8c rows
    char pad_8e90[0x8e98 - 0x8e90];
    float field_8e98;             // +0x8e98
    float field_8e9c;             // +0x8e9c
    char pad_8ea0[0x8eb2 - 0x8ea0];
    short field_8eb2;             // +0x8eb2
    short field_8eb4;             // +0x8eb4
    char pad_8eb6[0x8eec - 0x8eb6];
    class T627094Sounds* field_8eec; // +0x8eec
    void M_482270(short* sx, short* sy, float x, float y, float z, short a, short b);
    void M_47C740(int x0, int y0, int x1, int y1, int a);
};

class T627094Player;
class T627094Proto {
public:
    char pad_00[0x10];
    int field_10;                 // +0x10 world time (0x52BCA0)
    char pad_14[0x29 - 0x14];
    unsigned char field_29;       // +0x29 game mode (0x52AA10)
    char pad_2a[0x34 - 0x2a];
    struct T627094Map* field_34;  // +0x34
    char pad_38[0x44 - 0x38];
    class C_cluster_525610** field_44; // +0x44 sprite records (0x526FD0)
    char pad_48[0x4c - 0x48];
    T627094Player** field_4c;     // +0x4c players (0x52AA10)
    char pad_50[0x5e - 0x50];
    short field_5e;               // +0x5e
    int* field_60;                // +0x60
    char pad_64[0x94 - 0x64];
    short field_94;               // +0x94
    char pad_96[0xa8 - 0x96];
    float field_a8;               // +0xa8
    int NewId_5EA470();
    char M_5EA770(unsigned char type, C_vt627094* o);
    int NewId_5EA4D0();
};

struct T627094DamageGfx {
    int field_00;                 // +0x00 graphic
    unsigned char field_04;       // +0x04 hp percent
    unsigned char field_05;       // +0x05 apply mode
    char pad_06[2];
};

class T627094Unit {
public:
    char pad_00[4];
    unsigned char field_04;       // +0x04 object type
    char pad_05[0x10 - 5];
    short field_10;               // +0x10 class
    char pad_12[0x18 - 0x12];
    int field_18;                 // +0x18
    char pad_1c[0x20 - 0x1c];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    char field_28;                // +0x28
    char pad_29;
    short field_2a;               // +0x2a hit points
    float field_2c;               // +0x2c line of sight
    char pad_30[0x34 - 0x30];
    float field_34;               // +0x34
    float field_38;               // +0x38
    float field_3c;               // +0x3c
    char pad_40[0x44 - 0x40];
    T51FF10* field_44;            // +0x44
    T51FF10* field_48;            // +0x48
    T51FF10* field_4c;            // +0x4c hit sound (0x52B220)
    short field_50;               // +0x50 dead-unit id
    char pad_52[0x6e - 0x52];
    short field_6e;               // +0x6e sound table index
    unsigned char field_70;       // +0x70 elevation mode
    char pad_71;
    short field_72[3];            // +0x72 attribute ids (-1 none)
    float field_78[3];            // +0x78 attribute amounts
    short field_84;               // +0x84 attribute cap
    char pad_86[0x88 - 0x86];
    float field_88;               // +0x88
    char pad_8c[0x90 - 0x8c];
    unsigned char field_90[3];    // +0x90 attribute flags
    char pad_93[0x9b - 0x93];
    unsigned char field_9b;       // +0x9b damage-graphic count
    struct T627094DamageGfx* field_9c; // +0x9c
    unsigned char field_a0;       // +0xa0 flags
    char pad_a1[0xb0 - 0xa1];
    char field_b0;                // +0xb0
    unsigned char field_b1;       // +0xb1 visibility flag (0x52AA10)
    unsigned char field_b2;       // +0xb2
    unsigned char field_b3;       // +0xb3
    unsigned char field_b4;       // +0xb4
    unsigned char field_b5;       // +0xb5 player-colour override (0x527B60)
    char pad_b6[0xb8 - 0xb6];
    float field_b8;               // +0xb8 footprint half-width
    float field_bc;               // +0xbc footprint half-depth
    float field_c0;               // +0xc0 height (0x528BB0)
};

class T627094Target {
public:
    char pad_00[0x60];
    short field_60;               // +0x60
    char pad_62[0x70 - 0x62];
    unsigned char field_70;       // +0x70
    void Draw_525D20(int a, int b, int c, int d, int e, int f, int g, int h, int i);
    void Draw_525E50(int f, int a, int x, int y, struct T627094Color* c, int a1);
    void Draw_525F50(int f, int a, int x, int y, struct T627094Color* c, int a1, int a4);
    int M_5267D0();
};

class T627094Sprite {
public:
    virtual void s00(); virtual void s01(); virtual void s02();
    virtual void Draw(short a, short b, short c, short d, short e, int f, int g); // +0x0c
    virtual void Draw10(short f, short x, short y, struct T627094Color* c, int a1);         // +0x10
    virtual void Draw14(short f, short x, short y, struct T627094Color* c, int a1, int a4); // +0x14
    virtual void s06(); virtual void s07();
    virtual void SetFacing(short facing, int x, int y);                          // +0x20
    T627094Sprite(C_vt627094* o); // 0x41A420
    void M_41A690();
    void Load_41A480(int fd, class C_cluster_525610** sprites); // 0x41A480
    void M_41A760(int g, int a, int b, int c, short d);
    void Other_41A820(int g);
    char pad_04[0x0c - 4];
};
struct T627094Hit { char pad_00[4]; int field_04; };
struct T627094Shape {             // obstruction shape record (0x49EAE0 switches on +0x04)
    char pad_00[4];
    unsigned char field_04;       // +0x04 shape kind
    char pad_05[0x28 - 5];
    float field_28;               // +0x28 radius
};
struct T627094Color { char pad_00[0x10]; int field_10; };

class T627094Vis {
public:
    int Explore_5DDD40(int x, int y, int r, int d, int me, int id, void* p);
    int ExploreRect_5DE120(int x0, int y0, int x1, int y1, int me, int id, void* p);
    void* Spans_5DDD00(int r, int square);                    // 0x5DDD00 span table
    void Unexplore_5DE000(int x, int y, int r, int d, int me, int id, void* p);
    void UnexploreRect_5DE320(int x0, int y0, int x1, int y1, int me, int id, void* p);
};

class C_vt627094;
class T627094ObjList { public: void Add_49A260(C_vt627094* o); };
class T627094Owner {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b();
    virtual void s1c(); virtual void s1d();
    virtual void V78(short id, float amount, int flag);        // +0x78
    virtual void s1f();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b();
    virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
    virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37();
    virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b();
    virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual int V110(C_vt627094* a, int b, int c);             // +0x110
    virtual void V114(C_vt627094* a, int b, int c, int d);     // +0x114
    char pad_04[0x74 - 4];
    class T627094Gfx** field_74;  // +0x74
    class T627094ObjList* field_78; // +0x78 object lists (0x526FD0: plain / flagged +0x49 / +0x4a)
    class T627094ObjList* field_7c; // +0x7c
    class T627094ObjList* field_80; // +0x80
    class T627094Cells* field_84; // +0x84
    T627094Vis* field_88;         // +0x88
    T627094Proto* field_8c;       // +0x8c
    class T627094Notify* field_90; // +0x90 (0x52AA10)
    char pad_94[0x9c - 0x94];
    int field_9c;                 // +0x9c
    char pad_a0[0x158 - 0xa0];
    T627094Color* field_158;      // +0x158
};

class C_vt627094 {
public:
    virtual void Del(int flags);                               // +0x00
    virtual void v01();
    virtual void Destroy_526CA0();                             // +0x08
    virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void DrawPost_18(int a1, short x, short y);        // +0x18
    virtual void DrawPre_1C(int a1, short x, short y);         // +0x1c
    virtual void v08(); virtual void v09();
    virtual void V28();                                        // +0x28
    virtual void v0b(); virtual void v0c(); virtual void v0d();
    virtual float SetLocation(float x, float y, float z);       // +0x38
    virtual float SetZ_52A340(float z);                        // +0x3c
    virtual void SetGraphic_52A380(int g);                     // +0x40
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void SetState_52AC50(unsigned char s);             // +0x64
    virtual void V68();                                        // +0x68
    virtual void V6C();                                        // +0x6c
    virtual void Kill_52A990();                                // +0x70
    virtual void v1d();
    virtual void v1e();
    virtual float Sum_7C(int n, struct T52B2C0Pair* p, float scale, int a4, int a5); // +0x7c
    virtual void v20(); virtual void v21();
    virtual void v22();
    virtual void SetAttr_52B350(float v, char add, char clamp); // +0x8c
    virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d();
    virtual void v2e(); virtual void v2f(); virtual void v30();
    virtual int Corpse_529AB0();                               // +0xc4
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36();
    virtual char CanAttach_DC();                               // +0xdc
    virtual void Attach_E0(C_vt627094* o, int a);              // +0xe0
    virtual void VE4();                                        // +0xe4
    virtual void Attach_E8(C_vt627094* o);                     // +0xe8
    virtual void v3b();
    virtual void VF0(T627094Owner* o, int a, int b, int c);    // +0xf0
    virtual void VF4(T627094Owner* o, int a, int b, int c);    // +0xf4
    virtual void v3e(); virtual void v3f(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual float Speed_118();                                 // +0x118 (0x48E2D0 in the unit)
#define V627094_4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V627094_4(47) V627094_4(48) V627094_4(49) V627094_4(50) V627094_4(51) V627094_4(52)
    V627094_4(53) V627094_4(54) V627094_4(55) V627094_4(56) V627094_4(57) V627094_4(58)
    V627094_4(59) V627094_4(60) V627094_4(61) V627094_4(62) V627094_4(63)
#undef V627094_4
    virtual void v8b(); virtual void v8c(); virtual void v8d();
    virtual T627094Sprite* NewSprite_238();                    // +0x238 (0x527500)

    int field_04;                 // +0x04
    T627094Unit* field_08;        // +0x08
    T627094Owner* field_0c;       // +0x0c
    T627094Target* field_10;      // +0x10
    int field_14;                 // +0x14
    T627094Sprite* field_18;      // +0x18
    T627094Tile* field_1c;        // +0x1c
    C_vt627094* field_20;         // +0x20
    class T627094List* field_24;  // +0x24 attached objects
    short field_28;               // +0x28
    short field_2a;               // +0x2a
    short field_2c;               // +0x2c
    short field_2e;               // +0x2e
    float field_30;               // +0x30
    unsigned char field_34;       // +0x34
    unsigned char field_35;       // +0x35
    unsigned char field_36;       // +0x36
    unsigned char field_37;       // +0x37
    float field_38;               // +0x38
    float field_3c;               // +0x3c
    float field_40;               // +0x40
    float field_44;               // +0x44
    unsigned char field_48;       // +0x48
    unsigned char field_49;       // +0x49
    unsigned char field_4a;       // +0x4a
    char field_4b;                // +0x4b
    short field_4c;               // +0x4c
    unsigned char field_4e;       // +0x4e
    unsigned char field_4F;       // +0x4F
    struct T627094Shape* field_50; // +0x50 obstruction outline shape (0x527B60, 0x49EAE0)
    int field_54;                 // +0x54
    int field_58;                 // +0x58
    void* field_5c;               // +0x5c owned buffer (operator delete)
    int field_60;                 // +0x60
    int field_64;                 // +0x64
    unsigned char field_68;       // +0x68
    char pad_69[0x6c - 0x69];
    class T627094Del* field_6c;   // +0x6c
    int field_70;                 // +0x70 sound id (-1 none)
    unsigned char field_74;       // +0x74
    unsigned char field_75;       // +0x75
    unsigned char field_76;       // +0x76
    char pad_77;
    int field_78;                 // +0x78 linked object id (-1 none)
    unsigned char field_7c;       // +0x7c
    char pad_7d[0x80 - 0x7d];
    char field_80[0xa8 - 0x80];   // +0x80
    T627094Hit* field_a8;         // +0xa8
    char pad_ac[0xc0 - 0xac];
    unsigned int field_c0;        // +0xc0

    int Other_52C190(int v);

    void M_52AA10();
    void M_52AB60();
    void Log_52BCA0(char* fmt, ...);   // vtable +0x168 (variadic)
    char Sound_52BEA0();
    int HasGroup_52C040();
    void M_527620();
    void M_527680();
    void Set_52C130();
    T627094Sprite* NewSprite_527500();
    char Sound_52BDB0(int a, int b);
    int Init_526E10(T627094Unit* u, T627094Owner* o, float x, float y, float z);
    void Reinit_526B00(T627094Unit* u, T627094Owner* o, float x, float y, float z); // vtable slot
    void M_527560();
    void M_5275B0();
    void Draw_5276E0(int area, short x, short y, int d);
    void M_527AE0(int area, short x, short y);
    void DrawSel_527B60(int area, short x, short y); // selection box, hp bar, id digits
    void DrawFrameBack_5283B0(class TField20Obj* area, short x, short y); // stat_obj::draw_frame_3d_square_back
    void DrawFrameFront_528570(class TField20Obj* area, short x, short y); // stat_obj::draw_frame_3d_square_front
    void DrawFrame3DBack_5287F0(class TField20Obj* area, short x, short y); // back corner ticks of the 3D box
    void DrawFrame3D_528BB0(class TField20Obj* area, short x, short y); // 3D footprint box outline
    void DrawBox_5294D0(int area, short x, short y); // selection frame + hp bar (vtable slot)
    char Update_529640();
    void UpdateDamage_529870();
    void Set_52C120();
    float SetLocation_529E50(float x, float y, float z);
    void Detach_52AF90(C_vt627094* o);
    int Explore_52AFE0(T627094Owner* o, char area, int r, int d);
    void Unexplore_52B110(T627094Owner* o, char area, int r, int d);
    void M_52B400(int a, int b, int c);
    float Dist_52B460(C_vt627094* o);
    float Dist_52B480(C_vt627094* o, float x, float y);
    float Dist_52B510(float x, float y, float z);
    void SetFacing_52C200(unsigned char facing);
    void SetType_52A7A0(T627094Unit* t);  // 0x52A7A0 change type
    int IsMode_52C620(int mode);  // 0x52C620 movement-mode test (unit calls it)
    int Load_526FD0(int fd, T627094Owner* o);
    void Reid_527430();
    bool M_52AD50();
    int Box_52AD70(int* x0, int* y0, int* x1, int* y1);
    char Hit_52B590(int ox, int oy, short x, short y, short r);
    char HitRect_52B670(int ox, int oy, short l, short t, short r, short b);
    void M_52B820(float x, float y, float z);
    char Scatter_52B840(int zone);
    char Place_52B9C0(int zone, float* px, float* py, class T52B9C0Type* tt, class T52B9C0Obj* t,
                      float ox, float oy, float w, float h);
    struct T52BDA0Pos* M_52BDA0();
    void Draw_5278A0(int a1, short x, short y, int a4);  // vtable +0x10
    void Draw_527940(int a1, short x, short y);  // vtable +0x14
    char Heal_52B3A0(float v);          // vtable +0x94 add hit points
    void Unplace_529DB0();              // vtable +0x34 take off the map
    void ChangeOwner_52A460(T627094Owner* o);  // vtable +0x4c
    void SetHp_52A5A0(float v, unsigned char mode);  // vtable +0x50
    void Retype_52A8B0(T627094Unit* t); // vtable +0x60 switch type keeping the hp fraction
    void Attach_52AE50(C_vt627094* o, char force);   // vtable +0xe0
    void AddHp_52A680(float v, unsigned char mode);  // vtable +0x54
    void MulHp_52A710(float v, unsigned char mode);  // vtable +0x58
    void Damage_52B220(int n, struct T52B2C0Pair* p, float scale, int a4, int a5, int a6); // vtable +0x78
    char M_52C240(int* x, int* y);      // 0x52C240 hit-sound position
    void Save_529B90(int fd);           // 0x529B90 save
    void M_529AF0();                    // vtable +0x2c post-load relink
    void M_52A410(int g, int a);        // vtable +0x44 sprite 0x41A760
    void M_52A9E0();                    // vtable +0x74
    void Attach_52AF50(C_vt627094* o);  // vtable +0xe8
    void* Spans_52AFB0();               // vtable +0xf8
    float Sum_52B2C0(int n, struct T52B2C0Pair* p, float scale, int a4, int a5); // vtable +0x7c
    void Turn_52B300(int d);            // vtable +0x80
    void Tick_52B420(int a);            // vtable +0xd0
    char M_52BE30(char z, int zone);
    int Sound_52BF20(int a, int b);
    int Sound_52BFB0(int a, int b, int c, int d, int f, int g);
    void Push_52C080(int v);
    C_vt627094* D_526900(int flags);   // 0x526900 scalar deleting dtor
    int Get_529B60(__int16 a2);
    int M_529B40(int v);           // 0x529B40 object id -> pointer (world +0x8C table)
};

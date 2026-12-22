// tu_58A780.cpp: TU254 of the original link order (0x58A780-0x58AA50), low confidence; name: placeholder.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/sim/C_vt62AAE0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt62AAE0.cpp
#include "C_vt62AAE0.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "sim/C_vt62B5A0.hpp"   // TRIBE_Player fields past the RGE_Player's 0x102C

// ---- 0x58A780-0x58A9D0: the taunt/chat sound helper (S58A780, at the game
// object +0x?) and the 0x58AA50 constructor (formerly in sim/free_sim.cpp).
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "C_cluster_520720.hpp"
#include "sim/C_cluster_520CE0.hpp"
// 0x58A780 — copy the 0x6645C4-derived name at +0x1776 into +0x113, then run
// the two +0x58Axxx helpers and return this.
#pragma intrinsic(strcpy)
#include "sim/S58A780.hpp"   // S58A780 / S58SetBulk

void sub_58A9A0();

#include "ui/C_cluster_4ED280.hpp"

// 0x58A810 — chat line hook: "!MUTE" / "!NOMUTE" (case-insensitive prefix,
// only when `cmd`) set +0x194; unless muted, a leading number plays taunt n.
extern "C" int __cdecl sub_6000C0(const char* a, const char* b, unsigned int n);
extern "C" int __cdecl sub_5FD067_atoi(const char* s);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
extern "C" int __cdecl sub_5FEB15(const char* spec, void* fd);
struct T58A8B0Find { unsigned int attrib, t_create, t_access, t_write, size; char name[260]; };

// 0x58A9A0 — delete the four sound objects (dtor 0x520740).
class T58A9A0Snd { public: ~T58A9A0Snd(); };

class S58AObj {
public:
    char pad_00[0x20];             // same 0x20 object footprint
    S58AObj(int a1, int a2, int a3);
};

// 0x58AA50 — two-argument constructor wrapper installing vtable 0x62AAE0.
extern char g_vt_62AAE0;
#include "game/C_vt61E8A0.hpp"   // base command object (ctor 0x43A380, dtor 0x43A3F0)

#ifndef MATCHED_NATIVE

// Declarations for the 0x58AAA0 packet-dispatch arms (all thiscall callees
// that pop their single argument; only call shapes matter here).
class T58AAA0Vt {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04();
    virtual void Vt_14(void* c);                 // +0x14 arm (kind 108)
    void Do100_58AD40(void* c);
    void Do101_58AEC0(void* c);
    void Do102_58B050(void* c);
    void Do105_58B360(void* c);
    void Do104_58BA00(void* c);
    void Do103_58BA90(void* c);
    void Do004_58ACE0(void* c);
    void Do106_58BE60(void* c);
    void Do107_58BEA0(void* c);
    void Do109_58C2F0(void* c);
    void Do110_58C330(void* c);
    void Do116_58C3C0(void* c);
    void Do117_58C420(void* c);
    void Do118_58CB30(void* c);
    void Do119_58CBB0(void* c);
    void Do111_58CC30(void* c);
    void Do114_58CF80(void* c);
    void Do115_58D040(void* c);
    void Do120_58D160(void* c);
    void Do121_58D270(void* c);
    void Do122_58D3C0(void* c);
    void Do123_58D400(void* c);
    void Do124_58D440(void* c);
    void Do125_58D470(void* c);
    void Do126_58D4E0(void* c);
    void Do127_58D850(void* c);
    void Do128_58D8B0(void* c);
    void Def_43A750(void* c);
};

#endif

// 0x58AD40 — execute command 0x64 (research/train at a building): charge the
// player, clear the object's pending flag, start the order through slot
// +0x36C unless busy; otherwise tell the player (slot +0x16C) it failed.
#define VD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define VD100(p) VD10(p##0) VD10(p##1) VD10(p##2) VD10(p##3) VD10(p##4) VD10(p##5) VD10(p##6) VD10(p##7) VD10(p##8) VD10(p##9)

// 0x58ACE0 — execute command 4 (player-level order at x/y): a tech with
// +0x70 == 1 forces range 9; then the player's slot +0xA4.
struct T62AAE0Cmd04 { char kind; char pad1; short id; unsigned char player; char pad5[3]; float x, y, r; };
struct T58ACE0Tech { char pad_00[0x70]; char b70; };
#include "ui/C_vt622368.hpp"   // folded: T58ACE0Player

class T58AD40Action { public: void SetAction_412BF0(int v); void SetTarget_416DA0(int target, int a, float x, float y, float z); };
class T58AD40Ai;
class T58AD40Unit;
struct T58AD40Tech { char pad_00[0x5a]; char on_5a; char pad_5b[0x180 - 0x5b]; short w180; };
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T58AD40Ai { public: void SetSlot_56C3B0(T58AD40Unit* u); };
class T58AD40Owner {
public:
    VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f) VD10(g) VD10(h) VD10(i)
    virtual void v5a();
    virtual void M_16C(int a, int b, int c, int d);   // +0x16C
    char pad_04[0x74 - 4];
    T58AD40Tech** techs_74;       // +0x74
    char pad_78[0x1068 - 0x78];
    T58AD40Ai* ai_1068;           // +0x1068
};
class T58AD40Unit {
public:
    VD100(a) VD100(b) VD10(c0)
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223();
    virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228();
    virtual void Order_36C(short* a, short* b, short* c, int d, int e);   // +0x36C
    char pad_04[8 - 4];
    RGE_Master_Static_Object* type_8;          // +0x08
    T58AD40Owner* owner_c;        // +0x0C
    char pad_10[0x48 - 0x10];
    char state_48;                // +0x48
    char pad_49[0x220 - 0x49];
    int f220;                     // +0x220
    void AddCarried_530AD0(short a, int b);
    T58AD40Action* Get_52BDA0();
};
class T58AD40Player { public: void SubCosts_5A3830(short a, int b); };

// 0x58AEC0 — execute command 0x65 (start a queued tech at a building): as
// 0x58AD40 but the tech must be available (+0x102C row) and match the
// world's tech row (+0x1F4), and 0x530A20 starts it; else the player's slot
// +0x178 reports the failure.
struct T58AEC0Avail { char pad_00[4]; short w4; char pad_06[0x10 - 6]; };   // 0x10-byte rows
struct T58AEC0Tech { char pad_00[0x30]; short w30; char pad_32[0x44 - 0x32]; };   // 0x44-byte rows
struct T58AEC0Avails { T58AEC0Avail* rows_0; };
struct T58AEC0Techs { T58AEC0Tech* rows_0; };
struct T58AEC0World { char pad_00[0x1f4]; T58AEC0Techs* techs_1f4; };
class T58AEC0Owner {
public:
    VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f) VD10(g) VD10(h) VD10(i)
    virtual void v_168(); virtual void v_16C(); virtual void v_170(); virtual void v_174();
    virtual void Fail_178(int a, int id, int c, int b);   // +0x178
    char pad_04[0x8c - 4];
    T58AEC0World* world_8c;       // +0x8C
    char pad_90[0x102c - 0x90];
    T58AEC0Avails* avail_102c;    // +0x102C
};
class T58AEC0Unit {
public:
    VD100(a) VD100(b) VD10(c0)
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223();
    virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228();
    virtual void Order_36C(short* a, short* b, short* c, int d, int e);   // +0x36C
    char pad_04[8 - 4];
    RGE_Master_Static_Object* type_8;          // +0x08
    T58AEC0Owner* owner_c;        // +0x0C
    char pad_10[0x48 - 0x10];
    char state_48;                // +0x48
    char pad_49[0x220 - 0x49];
    int f220;                     // +0x220
    char M_530A20(int a, int b);
    T58AD40Action* Get_52BDA0();
};

// 0x58B050 — execute command 0x66 (build/order with a unit list): charge the
// player, check a usable unit, then queue (slot +0x160) or place the
// building (tech slots +0x24/+0x68) and send the units to it (slot +0xA0).
// Remaining diff: scheduling of the b->b21c store vs the 0x43E710 pushes and
// the final loop's count copy register (ecx vs edx). Tried bid/flag locals,
// &ids[0], pointer-walk loop; an `id` local in the last loop fixed its body.
// w11: comma store inside the ids argument: no change (C1 hoists it).
// w8: the original makes one round-robin pick fewer here (the c->ids lea gets
// eax with cl still live); bid/comma/ids-local/char* store forms: no change.
#include "app/C_vt61CE24.hpp"   // folded: T58B050Obj
class T58B050Player;
class T58B050Tech {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20();
    virtual unsigned char Can_24(T58B050Player* p, int x, int y, int* out, int a, int b, int c, int d, int e, int f, int g, int h);
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60();
    virtual void v64();
    virtual RGE_Action_Object* Make_68(T58B050Player* p, int x, int y, int z, int w);   // +0x68
    char pad_04[0x10 - 4];
    short w10;                    // +0x10
    char pad_12[0x5a - 0x12];
    char b5a;                     // +0x5A
    char pad_5b[0x1f8 - 0x5b];
    short w1f8;                   // +0x1F8
};
class T58B050Player {
public:
    VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f) VD10(g) VD10(h)
    virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c();
    virtual void Queue_160(int a, int b, int c, int d, int e, int f, int g);   // +0x160
    char pad_04[0x74 - 4];
    T58B050Tech** techs_74;       // +0x74
    char pad_78[0x3aa - 0x78];
    short w3aa;                   // +0x3AA
    char pad_3ac[0x7aa - 0x3ac];
    short w7aa;                   // +0x7AA
    int M_48F970();
    char M_59F980(short type, float f, int a);
    void SubCosts_5A3830(short a, int b);
};

// ---- packet executors 0x58B870-0x58D8B0 and senders 0x58D950-0x58E3E0 (formerly
// C_vt62AAE0_exec.cpp); the view class T62AAE0X mirrors TRIBE_Command (+0x04 world).
#include "sim/C_vt62C1E0.hpp"   // g_game_6645c4

#define VD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
#define VD100(p) VD10(p##0) VD10(p##1) VD10(p##2) VD10(p##3) VD10(p##4) VD10(p##5) VD10(p##6) VD10(p##7) VD10(p##8) VD10(p##9)

struct T62AAE0XTech { char pad_00[0x5a]; char on_5a; char pad_5b[0x180 - 0x5b]; short w180; };
struct T62AAE0XType {
    char pad_00[4]; unsigned char kind_4; char pad_5[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[4];
    short w16;                    // +0x16
    char pad_18[0x30 - 0x18];
    unsigned char b30;            // +0x30
    char pad_31[3];
    float f34;                    // +0x34
    float f38;                    // +0x38
    char pad_3c[0x200 - 0x3c];
    char b200;                    // +0x200
};
class T62AAE0XObj;
struct T62AAE0XList { T62AAE0XObj** items; int count; };
class T62AAE0XPlayer {
public:
    VD10(a) virtual void b0(); virtual void b1(); virtual void b2();
    virtual void V34(int a, int b, int c, int d, int e, float x, float y, int f, float g, int h, int i, int j);   // +0x34
    VD10(c) VD10(d) virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4();
    virtual void e5(); virtual void e6();
    virtual T62AAE0XObj* VA4(int type, float x, float y, float z, int a);   // +0xA4
    void Add_5A3760(int a, int b);
    T62AAE0XTech** pad_04[0x1c];
    T62AAE0XTech** techs_74;      // +0x74
    class T62AAE0XObst* obs_78;   // +0x78
    char pad_7c[0x9c - 0x7c];
    int f9c;                      // +0x9C
    char pad_a0[0x1bec - 0xa0];
    int f1bec;                    // +0x1BEC
    float f1bf0;                  // +0x1BF0
    float f1bf4;                  // +0x1BF4
    float f1bf8;                  // +0x1BF8
    void List_59E910(void** buf, short* cnt, short type);
    void DiploMessage_5A4840(short a, char b, char c, char d, char e, char f, char g, short h, void* p);
    void M_5A4A60(short a, char b, char c, short d, void* p);
    void Sell_5A4B70(char a);
    void Buy_5A4C50(char a);
    void M_5A5840(int a, T62AAE0XObj* o);
    void AddCosts_5A3780(int a, int b);
    void TownBell_5A38C0(int id);
    void AllClear_5A3C10(int id);
    void Unload_5A3E70(T62AAE0XObj* o);
};
class T62AAE0XObj {
public:
    VD10(a) virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual float V38(float x, float y, float z);     // +0x38
    virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4();
    virtual void b5(); virtual void b6(); virtual void b7();
    virtual void V70();                              // +0x70
    virtual void b9();
    VD10(c) VD10(d)
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4(); virtual void e5(); virtual void e6();
    virtual void VE4();                              // +0xE4
    virtual void e8(); virtual void e9();
    VD10(f) VD10(g)
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6();
    virtual char V15C();                             // +0x15C
    virtual void h8(); virtual void h9();
    virtual void v5a(); virtual void v5b(); virtual void v5c();
    virtual void V174(int a, int b, int c, int d);   // +0x174
    VD10(j) virtual void v68();
    virtual void V1A4(int x, int y, int z);          // +0x1A4
    VD10(k0) VD10(k1) VD10(k2) VD10(k3) VD10(k4) VD10(k5) VD10(k6)
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(); virtual void m5();
    virtual int V2D8();                              // +0x2D8
    virtual void V2DC(int on);                       // +0x2DC
    VD10(n0)
    virtual void V308(T62AAE0XObj* t, float x, float y, float z, int a, int b);   // +0x308
    virtual void n11(); virtual void n12(); virtual void n13();
    virtual void V318(void* act);                    // +0x318
    virtual void n15(); virtual void n16(); virtual void n17(); virtual void n18(); virtual void n19();
    VD10(n2)
    virtual void V358();                             // +0x358
    virtual void x0(); virtual void x1(); virtual void x2(); virtual void x3();
    virtual void V36C(short* a, short* b, short* c, int d, int e);   // +0x36C
    int id_4;                     // +0x04
    T62AAE0XType* type_8;         // +0x08
    T62AAE0XPlayer* owner_c;      // +0x0C
    char pad_10[0x24 - 0x10];
    struct T62AAE0XList* list_24; // +0x24
    char pad_28[0x36 - 0x28];
    unsigned char b36;            // +0x36
    char pad_37;
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float f44;                    // +0x44
    char state_48;                // +0x48
    char pad_49;
    short w4c_pad;                // +0x4A
    short w4c;                    // +0x4C
    char pad_4e[0x78 - 0x4e];
    int group_78;                 // +0x78
    char pad_7c[0x184 - 0x7c];
    char b184;                    // +0x184
    char pad_185[0x1fc - 0x185];
    int f1fc;                     // +0x1FC
    int f200;                     // +0x200
    int f204;                     // +0x204
    char pad_208[4];
    int f20c;                     // +0x20C
    short w210;                   // +0x210
    char pad_212[0x220 - 0x212];
    int f220;                     // +0x220
    int M_52C040();
    void M_52C120();
    void M_52C240(int* a, int* b);
    char M_52B9C0(int a, float* x, float* y, T62AAE0XType* tt, T62AAE0XObj* t, float ox, float oy, float w, float h);
    void SetPos_52B820(float x, float y, float z);
    int M_530460(T62AAE0XObj* u, float x, float y);
    void DropCarriedAt_530E00(int a);
    void AddCarried_530AD0(short a, short b);
    void DropCarried_530CA0(short a, short b);
    void Repair_536CE0(T62AAE0XObj* t);
    void Work_536E80(T62AAE0XObj* t, char a);
    void M_537CD0(int a);
};
#include "ui/C_vt6213C0.hpp"   // folded: T62AAE0XMap2
class T62AAE0XGroup;
class T62AAE0XObst { public: T62AAE0XObj* NearestReachable_49A6F0(int a, int b, float x, float y, int c, int d, T62AAE0XObj* o); };
class T62AAE0XWorld {
public:
    T62AAE0XObj* Get_5EA420(int id);
    int FindGroup_5EB290(int* ids, int n);
    T62AAE0XGroup* Group_5EB0F0(int id);
    T62AAE0XGroup* NewGroup_5EB120(int a);
    int M_5EA2C0(int a, int b, int x, int y, int* p, int c);
    char pad_00[0x34];
    RGE_Map* map_34;         // +0x34
    char pad_38[0x48 - 0x38];
    short nplayers_48;            // +0x48
    char pad_4a[2];
    T62AAE0XPlayer** players_4c;  // +0x4C
    char pad_50[0x94 - 0x50];
    short player_94;              // +0x94
    char pad_96[0x198 - 0x96];
    int f198;                     // +0x198
};

// The game object (TRIBE_Game) as these executors use it.
class T62AAE0XMap { public: void TrackSelected_4DF6B0(); };
class T62AAE0XView { public: void AddPing_5C3260(T62AAE0XObj* o, int a); };
class T62AAE0XGame {
public:
    VD10(a) virtual void b0(); virtual void b1();
    virtual T62AAE0XView* V30();                     // +0x30
    virtual void b3(); virtual void b4(); virtual void b5();
    virtual void Notify_40(int msg, int player, int a, int b, int c);   // +0x40
    char pad_04[0x149c - 4];
    T62AAE0XMap* map_149c;        // +0x149C
    int PlaySound_4222C0(int id, int a2, int a3);
    int M_422210(int i);
};
#include "game/C_cluster_422A40.hpp"   // folded: T422A80, T422D70, T42A6E0Log, T5B5D00Log, T62AAE0XCfg
#define g_6645c4X ((T62AAE0XGame*)g_game_6645c4)   // view of the game object (C_vt62C1E0.hpp)
extern TChatLog* g_chat_log_664524;

// Packet views (kind byte at +0).
struct T62AAE0XIds {              // count at +1, a player byte at +2, ids at +0xC
    char kind; unsigned char count; unsigned char player; char pad3;
    float f4; float f8; int ids[1];
};

// T62AAE0X (the former view of this class) is folded into TRIBE_Command; the
// executors below see the world and the objects through these views:
#define world_4x ((T62AAE0XWorld*)(T62AAE0World*)world_4)
#define FindX(id) ((T62AAE0XObj*)Find_43A700(id))

#define PB(o) (*(unsigned char*)(c + (o)))
#define PC(o) (*(char*)(c + (o)))
#define PS(o) (*(short*)(c + (o)))
#define PI(o) (*(int*)(c + (o)))
#define PF(o) (*(float*)(c + (o)))

// 0x58B870 — helper of command 105 (0x58B360, wall/line placement): step
// (dx, dy) from (x, y) up to twice and place building tech t for player p
// where the tile is free (slot +0x24 check, terrain 0x481740, no object of
// class 0x1B/0x0F); the new object goes to *out. Returns 1 if placed.
class T62AAE0XBPlayer { public: char M_59F980(short type, float f, int a); };
class T62AAE0XBTech {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20();
    virtual char Can_24(T62AAE0XBPlayer* p, float x, float y, int a, int b, char c, int d, int e, int f, int g, int h, int i);
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60();
    virtual void v64();
    virtual T62AAE0XObj* Make_68(T62AAE0XBPlayer* p, float x, float y, int z, int w);   // +0x68
    char pad_04[0x10 - 4];
    short w10;                    // +0x10
    char pad_12[0x6c - 0x12];
    char b6c;                     // +0x6C
};

struct T58B360Cmd {               // command 105 (0x69): count, player, two tiles
    char kind;                    // +0x00
    unsigned char count;          // +0x01
    unsigned char player;         // +0x02
    unsigned char x0;             // +0x03
    unsigned char y0;             // +0x04
    unsigned char x1;             // +0x05
    unsigned char y1;             // +0x06
    char pad7;
    short tech;                   // +0x08
    short pada;
    int a2;                       // +0x0C
    int ids[1];                   // +0x10
};
#include "sim/C_vt627094.hpp"   // folded: T58B360Obj
class T58B5F0Player : public T62AAE0XBPlayer {
public:
    int M_48F970();
    char pad_00[0x74];
    T62AAE0XBTech** techs_74;     // +0x74
};

// 0x58BA90 — execute command 0x67 (misc, sub-kind at +1): 0 diplomacy
// stance (float +8 -> 4/3/2) with notify 8, 1 game speed, 2 player slot
// +0x78, 4 set the game's +0x9DC, 5 player 0x4AD420 (+0x16C6 table), 6
// world 0x5CD1C0, 8 sync error (temp screen + save "syncerr%d.gam"), 9
// player +0x1BFC and cancel its type-0x50 units' +0x1EE (notify 0x7D), 10
// player 0x5A3810(3, g_62aadc), 11 player AI settings (+0x16C4.. by +4).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_vt622368.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // C_TribeWorld
extern int g_6645b4;
extern int g_62aadc;
extern char g_662be0[];
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
class T58BA90Screen {
public:
    T58BA90Screen(char* name, char* a, int b, int c, int d);   // 0x51CFE0
    char pad_00[0x840];
};
#include "engine-late/C_vt62D238.hpp"   // folded: T58BA90World
#endif

#ifndef MATCHED_NATIVE   // view keeps a raw world pointer at +0x04
// 0x58BF30 — command 108 (vtable 0x62AAE0 slot +0x14): tribute amount of
// resource res from player from to player to; the fee (rate * amount when the
// amount is positive) is charged on top and both are capped by the sender's
// stock. Updates the tribute statistics (0x35/0xAF/0xAB, per-player 0x66../
// 0x9C..), notifies the game (msg 7) and the receiver (slot +0x11C).
// The two fee products take their operand order from inline accessors:
// amt * Rate() loads rate first, Val(have) * rate loads *have first.
extern float g_61c584;
extern double g_61c690;
struct T58BF30Cmd {               // command 108 (0x6C): tribute
    char kind;                    // +0x00
    unsigned char from;           // +0x01
    unsigned char to;             // +0x02
    unsigned char res;            // +0x03
    float amount;                 // +0x04
    float rate;                   // +0x08 tribute fee
};
class T58BF30Player {
public:
    VD10(a) VD10(b) VD10(c)
    virtual void Notify_78(short id, float v, int flag);   // +0x78
    VD10(d) VD10(e) VD10(f) VD10(g)
    virtual void Tribute_11C(int from, int to, int msg, int res, int amount, int a);   // +0x11C
    char pad_04[0xa8 - 4];
    float* attr_a8;               // +0xA8
};
struct T58BF30World { char pad_00[0x4c]; T58BF30Player** players_4c; };
class Cv_58BF30 {
public:
    int vt_00;
    T58BF30World* world_4;        // +0x04
    void Do108_58BF30(T58BF30Cmd* c);
};

#endif

// 0x58C420 — command 117 (unit order: 1 work, 2 move, 3 ?, 4 stance, 6
// garrison-ish): kind 6 needs at least one listed unit with 0x52C040 == 0;
// kind 5 with a target groups the units (0x665660) like 0x43B200 and orders
// each unit with slot +0x308; then every live unit (state 2) gets the
// per-kind action.
class T62AAE0XGroup {
public:
    VD10(a) VD10(b) VD10(c) virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6();
    virtual int Reset_94(int a);                     // +0x94
    char pad_04[0xc4 - 0x4];
    int id_c4;                    // +0xC4
    int field_c8;                 // +0xC8
    int count_d0_pad;             // +0xCC
    int count_d0;                 // +0xD0
    char pad_d4[0xe0 - 0xd4];
    int stamp_e0;                 // +0xE0
    void Add_46BCE0(int id, int a2);
    void Refresh_46CE10(int a);
    void GoNearest_46D390();
    void Order_46E6D0(int order, T62AAE0XObj* target, float x, float y, int a);
    void Link_46B1B0(int* ids, int n);
    void Remove_46BE70(int id);
};
#include "game/C_cluster_43EB70.hpp"   // T43EB70 unit-grouping helper, T6670AC
extern T43EB70 g_665660;          // unit grouping helper
extern T6670AC g_6670ac;
extern int g_669554;              // group order stamp
class T62AAE0XAct548220 { public: T62AAE0XAct548220(T62AAE0XObj* o, int a); char pad[0x48]; };
class T62AAE0XAct54C060 { public: T62AAE0XAct54C060(T62AAE0XObj* o, T62AAE0XObj* t, float x, float y, int a); char pad[0x4c]; };
class T62AAE0XAct544D80 { public: T62AAE0XAct544D80(T62AAE0XObj* o, int a); char pad[0x44]; };
// Remaining diff: register allocation from the top: the original keeps n in
// ebx up to the 0x43ECC0 call and starts the group loop counter there; ours
// spills n after the kind-6 check and hoists `i = 0` into ebx as a zero
// register (target = 0, count = 0, push 0), which reshuffles the rest; the
// per-kind switch below is shape-identical. Tried goto/flag/index forms of
// the kind-6 check, separate or shared loop vars, ids vs c+0x18 for the
// call, permute.py (no gain). W11: no `ids` local at all (c+0x18 in every
// loop) 297 -> 329. ralog: n splits into two webs (prio 22/14) below the
// kind-6 loop; the original keeps n in ebx through the Build call and only
// then zeroes ebx for i (ours: i/zero coalesced into ebx at `target = 0`).

// 0x58CC30 — command 111: for each listed unit: a transport/building
// (kind 0x50) ejects the garrisoned units chosen by mode (+0xC: all, by
// player, by id, same type, other type, by class group) to (x, y); mode 3
// on a plain unit unloads object +0x10 next to it; otherwise the unit's
// owner queues an ungarrison order (slot +0x34, 0x2D1).
struct T62AAE0XCmd6F {            // 0x6F unit list order
    char kind; unsigned char count; char pad2[2];
    float x;                      // +0x04
    float y;                      // +0x08
    char mode;                    // +0x0C
    char padd[3];
    int target;                   // +0x10
    int ids[1];                   // +0x14
};

// 0x58D040 — command 115: flare at an object (+4) or a point (+0x14/+0x18)
// for every flagged player (+8 + i).
struct T62AAE0XCmd73 {            // 0x73 flare
    char kind; char pad1[3];
    int id;                       // +0x04
    char on[0xc];                 // +0x08 per player
    float x;                      // +0x14
    float y;                      // +0x18
    unsigned char player;         // +0x1C
    unsigned char snd;            // +0x1D
};

// 0x58D4E0 — command 126: a gate (class 0x2B, state 2) is swapped for its
// open/closed counterpart: find a free spot beside it for gaia tech 0x11D
// (four sides, slot +0x24 check), create the mapped type there (slot +0xA4
// of player 0) and retype the gate through slot +0x5C.
class T62AAE0XGTech {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20();
    virtual char Can_24(T62AAE0XPlayer* p, float x, float y, int a, int b, char c, int d, int e, int f, int g, int h, int i);
    char pad_04[0x34 - 4];
    float f34;                    // +0x34
    float f38;                    // +0x38
};

// Outgoing packet views (kind byte at +0).
struct T62AAE0XC65 {              // 0x65, 0x10 bytes
    char kind; char pad1[3];
    int id;                       // +0x04
    unsigned char player;         // +0x08
    char pad9;
    short a;                      // +0x0A
    int b;                        // +0x0C
};
struct T62AAE0XC66 {              // 0x66, 0x18 + 4*n bytes
    char kind;
    unsigned char count;          // +0x01
    unsigned char player;         // +0x02
    char pad3;
    int b;                        // +0x04
    int c;                        // +0x08
    short a;                      // +0x0C
    short pade;
    int f10;                      // +0x10
    char d;                       // +0x14
    char pad15[3];
    int ids[1];                   // +0x18
};
struct T62AAE0XC67 {              // 0x67, 0x10 bytes
    char kind; char sub;
    short a;                      // +0x02
    short b;                      // +0x04
    short pad6;
    int f8;                       // +0x08
    short c;                      // +0x0C
    short pade;
};
struct T62AAE0XC67F {             // 0x67 sub 0: float at +0x08
    char kind; char sub;
    short a; short b; short pad6;
    float f8;
    short c; short pade;
};
struct T62AAE0XC6A {              // 0x6A, 0x0C bytes
    char kind; char pad1[3];
    int id;                       // +0x04
    int player;                   // +0x08
};
struct T62AAE0XC6B {              // 0x6B, 0x0C + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int a;                        // +0x04
    int b;                        // +0x08
    int ids[1];                   // +0x0C
};
struct T62AAE0XC6D {              // 0x6D / 0x6E, 0x08 + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int a;                        // +0x04
    int ids[1];                   // +0x08
};
struct T62AAE0XC74 {              // 0x74, 0x0C + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int id;                       // +0x04
    char c;                       // +0x08
    char pad9[3];
    int ids[1];                   // +0x0C
};

struct T62AAE0XC69 {              // 0x69, 0x10 + 4*n bytes
    char kind;
    unsigned char count;          // +0x01
    unsigned char player;         // +0x02
    unsigned char b;              // +0x03
    unsigned char c;              // +0x04
    unsigned char d;              // +0x05
    unsigned char e;              // +0x06
    char pad7;
    short a;                      // +0x08
    short pada;
    int f;                        // +0x0C
    int ids[1];                   // +0x10
};

struct T62AAE0XC6C {              // 0x6C, 0x0C bytes
    char kind;
    unsigned char a;              // +0x01 player
    unsigned char b;              // +0x02
    unsigned char c;              // +0x03
    int d;                        // +0x04
    int e;                        // +0x08
};

struct T62AAE0XC75 {              // 0x75, 0x18 + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int id;                       // +0x04
    char a;                       // +0x08
    char b;                       // +0x09
    char pada[2];
    int c;                        // +0x0C
    int d;                        // +0x10
    int e;                        // +0x14
    int ids[1];                   // +0x18
};

struct T62AAE0XC77 {              // 0x77, 0x0C bytes
    char kind; char pad1[3];
    int id;                       // +0x04
    short a;                      // +0x08
    short b;                      // +0x0A
};

struct T62AAE0XC6F {              // 0x6F, 0x14 + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int a;                        // +0x04
    int b;                        // +0x08
    char c;                       // +0x0C
    char padd[3];
    int d;                        // +0x10
    int ids[1];                   // +0x14
};

struct T62AAE0XC72 {              // 0x72 / 0x79 / 0x7E / 0x80, 0x08 bytes
    char kind; char pad1[3];
    int id;                       // +0x04
};

struct T62AAE0XC78 {              // 0x78, 0x14 + 4*n bytes
    char kind; unsigned char count; char pad2[2];
    int id;                       // +0x04
    short type;                   // +0x08 target's type id
    short pada;
    int a;                        // +0x0C
    int b;                        // +0x10
    int ids[1];                   // +0x14
};

struct T62AAE0XC7A {              // 0x7A / 0x7B, 0x08 bytes
    char kind;
    unsigned char a;              // +0x01 player
    unsigned char b;              // +0x02
    char pad3;
    int c;                        // +0x04
};

struct T62AAE0XC7F {              // 0x7F, 0x0C bytes
    char kind; char pad1[3];
    int id;                       // +0x04
    char c;                       // +0x08
    char pad9[3];
};

#undef VD10
#undef VD100
#undef g_6645c4X
#undef world_4x
#undef FindX
#undef PB
#undef PC
#undef PS
#undef PI
#undef PF
#pragma intrinsic(strcpy)

MATCH_FUNC(0x58A780)
S58A780* S58A780::Init_58A780(int a1)
{
    strcpy(name_113, g_game_6645c4->progInfo_24->dir_1776);
    M_58A9D0(a1);
    M_58A7F0(0);
    return this;
}
#pragma function(strcpy)
#pragma intrinsic(strcpy)

#pragma function(strcpy)
MATCH_FUNC(0x58A7E0)
void sub_58A7E0()
{
    sub_58A9A0();
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
MATCH_FUNC(0x58A7F0)
void S58SetBulk::SetInt_58A7F0(int v)
{
    *(int*)((char*)this + 0x194) = v;
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
MATCH_FUNC(0x58A800)
int T4ED280Bulk::M_58A800()
{
    return *(int*)((char*)this + 0x194);
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
#pragma intrinsic(strlen)
MATCH_FUNC(0x58A810)
int S58A780::Chat_58A810(char* text, char cmd)
{
    if (sub_6000C0(text, "!MUTE", strlen("!MUTE")) == 0 && cmd)
        M_58A7F0(1);
    if (sub_6000C0(text, "!NOMUTE", strlen("!NOMUTE")) == 0 && cmd)
        M_58A7F0(0);
    if (mute_194)
        return 0;
    int n = Num_58A970(text);
    if (n)
        Play_58A8B0(n);
    return n;
}
#pragma function(strlen)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x58A8B0 — play taunt n: find "<name>NN*.mp3" and hand "<name><file>" to the
// sound manager (g_game_6645c4+0x90: 0x521090 then 0x5215F0).
MATCH_FUNC(0x58A8B0)
int S58A780::Play_58A8B0(int n)
{
    char buf[0x80];
    char spec[0x80];
    T58A8B0Find fd;
    if (mute_194 == 0 && name_113 && n) {
        sub_5FCE14(spec, "%s%.2d*.mp3", name_113, n);
        if (sub_5FEB15(spec, &fd) != -1) {
            sub_5FCE14(buf, "%s%s", name_113, fd.name);
            TSound_Driver* s = g_game_6645c4->soundManager_90;
            if (s)
                return s->Play_5215F0(s->LoadEx_521090((int)buf, 1, 1, 2));
        }
    }
    return 0;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
// 0x58A970 — taunt number of a chat line (optional leading '!'); 0 above 999.
MATCH_FUNC(0x58A970)
int S58A780::Num_58A970(char* text)
{
    if (*text == '!')
        text++;
    int n = sub_5FD067_atoi(text);
    if (n == 0)
        return n;
    return n > 999 ? 0 : n;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x58A9A0)
void S58A780::Free_58A9A0()
{
    for (int i = 0; i < 4; i++) {
        if (snd_00[i]) {
            delete (T58A9A0Snd*)snd_00[i];
            snd_00[i] = 0;
        }
    }
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x58A9D0)
int S58A780::M_58A9D0(int a1)
{
    for (int i = 0; i < 4; i++)
    {
        S58AObj* p = new S58AObj(a1, 0x659e78, -1);
        *(int*)((char*)this + i * 4) = (int)p;
    }
    return 1;
}
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

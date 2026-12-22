// tribe_world.cpp: TU285 of the original link order (0x5C85D0-0x5CE750), low confidence; name: inferred: core vt:0x62C9CC TRIBE_World.
// Classes: vt:0x62C9CC nv:0x4BE650; tribe game world (derived world)
// Assembled by Scripts/tu_move.py from Source/engine-late/C_vt62C9CC.cpp, Source/sim/C_vt62C1E0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/engine-late/C_vt62C9CC.cpp
#include "C_vt62C9CC.hpp"
#include "globals.hpp"
#include "game/C_cluster_422A40.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt62B5A0.hpp"   // downcasts of folded views

// ---- C_TribeWorld (vtable 0x62C9CC) overrides of base-world slots ----
#include "engine-late/TWorldEntry.hpp"   // TWorldEntry / TTribeEntry

// Sub-objects the tribe world's load slots create.
class TTribeMap {                                                                                   // 0x599220
public:
    TTribeMap(int fd, RGE_Sound** sounds, int a3);
    TTribeMap(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);  // 0x599570
    void LoadTerrainObjects_480AD0(int a);
    char pad_00[0xb980];
};
class TTribeSim { public: TTribeSim(TRIBE_World* w, int a2); char pad_00[0x25c4]; };              // 0x58AA50
class TTribe6C {                                                                                    // 0x5C0AA0
public:
    TTribe6C(int fd);
    TTribe6C(int a1, int a2);     // 0x5C0BB0
    char pad_00[0x61f8];
};
class TTribe58 { public: TTribe58(int fd); char pad_00[0xc]; };                                     // 0x595A90
class T5C8FF0Obj {                                                                                  // 0x58F260
public:
    T5C8FF0Obj(int fd, TRIBE_World* w);
    T5C8FF0Obj(char* name);       // 0x58F65D
    ~T5C8FF0Obj();                // 0x58FA2F
    void Save_58FB0F(int fd);
    char pad_00[0xc];
};
class T5C8FF0Obj29C {                                                                               // 0x591BC0
public:
    T5C8FF0Obj29C(int fd, int a2);
    T5C8FF0Obj29C(T5C8FF0Obj29C* src, T5C8FF0Obj29C* a2);   // 0x591C10 copy
    ~T5C8FF0Obj29C();             // 0x592960
    void Save_593590(int fd);
    int Setup_593D50(int player); // 0x593D50
    void Clear_5945E0();
    void Layout_594060();
    char pad_00[0x24];
    int player_24;                // +0x24
    char pad_28[4];
};
class T5CA7E0Obj2A0 { public: ~T5CA7E0Obj2A0(); char pad_00[0x10]; };                              // dtor 0x499CC0
class TGaiaPlayer {                                                                                 // 0x5A4350
public:
    TGaiaPlayer(TRIBE_World* w, TWorldEntry* e, int id, char* name, int a5);
    TGaiaPlayer(int fd, TRIBE_World* w, short id);  // 0x5A40D0
    char pad_00[0x1ed8];
};
class TTribePlayer {                                                                                // 0x59C600
public:
    TTribePlayer(TRIBE_World* w, TWorldEntry* e, int id, char* name, char civ,
                 int computer, int a7, int a8, int a9, int a10);
    TTribePlayer(TRIBE_World* w, TWorldEntry* e, short id, char* name, char civ,
                 int computer, int a7, int a8, int a9, int a10);
    TTribePlayer(int fd, TRIBE_World* w, short id);  // 0x59BC60
    char pad_00[0x1c34];
};

class T40E8D0 {
public:
    T40E8D0(int a1, int a2, int a3, int a4);
    virtual ~T40E8D0();
    void M_40E2B0();
    char pad_04[0xf70];
};
class T55A110 {
public:
    T55A110(TRIBE_World* w, T40E8D0* s);
    ~T55A110();                   // 0x55A440
};

struct TWorldPlayerSetup {
    char names[9][0x41];          // +0x000
    char types[9];                // +0x249 (0 human, 4 computer)
    char civs[9];                 // +0x252
};
// Tribe world default rates (rdata 0x62C984..0x62C9C8).
extern float g_62c984, g_62c988, g_62c98c, g_62c990, g_62c9bc, g_62c9c0, g_62c9c4, g_62c9c8;
// CRT, fixed-arity views (so VC6 can merge the stack pops).
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt, int a);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt, char* s);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, char* s);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, int* a, int* b, int* c, int* d,
                                 int* e, int* g, int* h);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);
#include <string.h>
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_vt622368.hpp"   // folded: T5CC840Player, TTribeLoadedPlayer, Fg5CCPlayer
struct TTribe6CView { char pad_00[0x1050]; char* scenario_1050; };  // obj_6c +0x1050

// 0x5C85D0 — tribe world constructor: base world ctor 0x5E28B0, vtable
// 0x62C9CC, default rates (rdata 0x62C984..) and limits. Written as a
// this-returning method on a raw-offset view (no EH frame in the original).
// The +0x26C..+0x284 stores in field order (3 and 6 live ranges overlap, so
// the 3 takes edx and is hoisted next to the 6); the 9-byte flag fill is a
// plain loop (folded [esi+0x28B] stores).
#ifndef MATCHED_NATIVE
class C_TribeWorld_5C85D0 {
public:
    void* vt_00;
    int f_04;
    int f_08;
    char pad_0c[0x1f4 - 0xc];
    int f_1f4, f_1f8, f_1fc, f_200, f_204, f_208;
    unsigned char b_20c; char p_20d[3];
    int f_210;
    unsigned char b_214, b_215, b_216; char p_217;
    float f_218, f_21c, f_220, f_224, f_228, f_22c, f_230, f_234;
    int f_238[9];
    int f_25c, f_260, f_264, f_268, f_26c, f_270, f_274, f_278, f_27c, f_280, f_284;
    unsigned char b_288, b_289, b_28a;
    unsigned char a_28b[9];
    unsigned char b_294, b_295; char p_296[2];
    int f_298, f_29c, f_2a0, f_2a4;
    void Init_5E28B0();           // base world ctor
    C_TribeWorld_5C85D0* Init_5C85D0();
};
#endif

// 0x5C8770 — scalar deleting destructor of the tribe world (vtable 0x62C9CC):
// run 0x5C8790, free when flags & 1.
class Td5c8790 {
public:
    void Other_5c8790();
};

// 0x5C8790 — destructor: free the script, +0x1F4, +0x298, +0x29C and
// +0x2A0 objects, then the base world destructor 0x5E2CF0.
// The destructor symbol carries the address in its class name; the base
// destructor 0x5E2CF0 comes from a local view of the base world.
class TWorldBase5E2CF0 {
public:
    virtual void v00();
    ~TWorldBase5E2CF0();          // 0x5E2CF0
};
class C_TribeWorld_5C8790 : public TWorldBase5E2CF0 {
public:
    ~C_TribeWorld_5C8790();
};

// 0x5C8B30 — new the 0x2C-byte +0x29C object (ctor 0x592110(a1)).
class T5C8B30Obj { public: T5C8B30Obj(int a1); char pad[0x2c]; };

void __cdecl sub_4BE980(int fd, void* buf, int n);
extern int g_64d4c0;
#include "game/C_global_66451C.hpp"
struct TTribeSimView { char pad_00[0x25c0]; TCommunications_Handler* obj_25c0; };  // sim_68 +0x25C0

// 0x5C92D0 — slot +0x70: save: the world scripts (flag, 0x40EB90 /
// 0x55A460), base save 0x5E6A70, the tribe block +0x200..+0x268, two game
// option bytes, the +0x288 flags, the +0x298 object (0x5BFF00), the nine
// +0x28B flags, then four game settings as dwords.
class T5C92D0Script { public: void Save_40EB90(int fd); };
class T5C92D0Script2 { public: void Save_55A460(int fd); };
class T5C92D0Obj298 { public: void Save_5BFF00(int fd); };

// 0x5C9790 — slot +0x64: GAIA's civ (0x5C1A40 / 0x4CEDA0 on the +0x6C
// object, index 8): copy each master object of the civ entry into player
// 0's type table (clone when missing, else slot +0x04 copy keeping the
// +0x56 / +0x14 fields and re-pointing the player's objects of that type
// via their slot +0x60), then GAIA's 0x59FB00 by the civ value 1..4.
class T5C9790Type {
public:
    virtual void v00();
    virtual void Copy_004(T5C9790Type* src);
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c();
    virtual T5C9790Type* Clone_020();
    char pad_04[0x10];
    short s_14;                 // +0x14
    char pad_16[0x40];
    char b_56;                  // +0x56
};
struct T5C9790TypeId { char pad_00[0x10]; short id_10; };
class T5C9790Obj {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void SetType_060(T5C9790Type* t);
    int f04;
    T5C9790TypeId* type_08;     // +0x08
};
struct T5C9790List { int f00; T5C9790Obj** items_4; int count_8; };
struct T5C9790Entry { char pad_00[0x18]; short count_18; char pad_1a[2]; T5C9790Type** types_1c; char pad_20[8]; char b_28; };
class T5C9790Player {
public:
    char pad_00[0x74];
    T5C9790Type** types_74;     // +0x74
    T5C9790List* list_78;       // +0x78
    char pad_7c[0x25];
    char b_a1;                  // +0xA1
    void Age_59FB00(int a);
};
class T5C9790Civ { public: int M_5C1A40(int i); int M_4CEDA0(int i); };

// 0x5C9A50 — create the world's script objects (+0x1F8: 0x40E8D0 with
// 2500/110/100/8; +0x1FC: 0x55A110 over it), run the 0x5575D0 / 0x54F640
// setup passes on it, then its 0x40E2B0.
void __cdecl sub_5575D0(TRIBE_World* w, T40E8D0* s);
void __cdecl sub_54F640(TRIBE_World* w, T40E8D0* s);

// 0x5C9B20 — fold a file into the +0x08 seed: xor of all its dwords.

// 0x5C9E10 — clear the footprint of a new object of `type` for `player`
// at (x, y): every object on the tiles within 4 of it whose footprint
// (+0x34/+0x38 radii) overlaps the type's is removed (slot +0x70), or
// taken off the tile list (0x482670) when `force` or game mode 7; objects
// of the same type are kept, and unless the object's type has +0x53 set
// only class 0xF objects at hit points <= 1 (and class 0x1B under type
// classes 0x27 / 0x34) go.
#include "sim/C_vt62C1E0.hpp"
struct T5C9E10Type {
    char pad_00[0x10];
    short id_10;                // +0x10
    char pad_12[4];
    short cls_16;               // +0x16
    char pad_18[0x1c];
    float rx_34;                // +0x34
    float ry_38;                // +0x38
    char pad_3c[0x17];
    char flag_53;               // +0x53
};
class T5C9E10Obj {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void Remove_070();  // +0x70
    int f04;
    T5C9E10Type* type_08;       // +0x08
    char pad_0c[0x24];
    float hp_30;                // +0x30
    char pad_34[4];
    float x_38;                 // +0x38
    float y_3c;                 // +0x3C
};
struct T5C9E10Tile {            // 0x1C bytes (map tile)
    char pad_00[5];
    unsigned char terrain_05;   // +0x05
    unsigned char elev_06;      // +0x06
    char pad_07[0xd - 7];
    unsigned char count_0d;     // +0x0D
    char pad_0e[6];
    T5C9E10Obj** items_14;      // +0x14
    char pad_18[4];
};
struct T5C9E10Terrain {         // 0x1A0 bytes, map +0x8C
    unsigned char used_00;
    char pad_01;
    char name_02[13];
    char pad_0f[0x1a0 - 0xf];
};
struct T5C9E10Map {
    char pad_00[8];
    int width;                  // +0x08
    int height;                 // +0x0C
    char pad_10[0x8c - 0x10];
    T5C9E10Terrain terrains_8c[32]; // +0x8C
    char pad_348c[0x8e8c - 0x348c];
    T5C9E10Tile** rows;         // +0x8E8C
    void RemoveAt_482670(T5C9E10Tile* t, int i);
};
struct T5CF1F0List { char pad_00[4]; T5C9E10Obj** items_04; int count_08; };
struct T5C9E10Player { char pad_00[0x74]; T5C9E10Type** types_74; T5CF1F0List* list_78; T5CF1F0List* list_7c; };

// 0x5CA230 — slot +0xE0: load a saved game: a fresh +0x2A0 object, clear the
// nine app player slots (0x422240), the embedded world scripts (0x40EA20 /
// 0x55A110 load ctors, then 0x5575D0 / 0x54F640 / 0x556D50), the base load
// 0x5E48C0, the tribe block +0x200..+0x268, then by save version (0x6611FC)
// the game options, the +0x288/+0x294 flags, a new +0x298 object (0x5BFD10),
// the nine +0x28B flags and four game settings; finally re-init the +0x74
// object with gaia's object types 83 and 535.
class T5CA230Obj2A0 { public: T5CA230Obj2A0(); char pad_00[0x10]; };          // 0x499CA0
class T5CA230Script { public: T5CA230Script(int fd); virtual ~T5CA230Script(); char pad_04[0xf70]; };   // 0x40EA20
class T5CA230Script2 { public: T5CA230Script2(int fd, TRIBE_World* w, T40E8D0* s); };  // 0x55A1D0
class T5CA230Obj298 { public: T5CA230Obj298(int fd, TRIBE_World* w); char pad_00[0x30]; };   // 0x5BFD10
class T5CA230App { public: void Set9B1_421B70(int v); };
#include "types/ui/C_cluster_4873F0.h"
extern float g_6611fc;                    // save-game version
extern "C" void sub_556D50(int a1, int a2, int a3);

// 0x5CA7E0 — slot +0xE8: start a new game world. Reset the rate table and the
// +0x238 block, rebuild the +0x2A0 object, run the base start 0x5E5450, set
// up the initial diplomacy (allied players also get each other's town
// center / dock in view, 0x14C), the chat groups, the game-settings text
// (obj_6c 0x4CF700), the victory settings, the starting-unit hand-out per
// civ, the starting resources, the starting age, the per-player score
// categories, the AI scripts in data\load\*.per and the +0x298 object.
// WIP: 926 instructions differ (was 1009; match.py's count is inflated by
// relocation masks shifted 4 bytes at 0x2B6: only ~20 instructions really
// differ, was 39). Same size and block structure. Frame slots now match:
// the three log locals are block-scoped (2 refs each), the 0x5C1400 result
// is converted directly, and `me` doubles as the vals loop counter, so seen
// joins grp's slot (slot packing: size, refs desc, then liveness).
// Left: the any_team_mate loop keeps `me` in ebx and reloads it at the loop
// head (orig: me in esi, loop compares [esp+0x1c]); the constant 1 lands in
// ebx before the Get_5BB140 bonus loop instead of the Get_5BB150 one; the
// .per loop keeps `any` on the stack, name pointer in edi (orig: any loaded
// into edi at the findnext exit, names in ebx). Tried: loop var /
// declaration orders, a separate GetMe or any local (worse), me==i.
#ifndef MATCHED_NATIVE
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_422A40.hpp"
#include "sim/C_vt62C47C.hpp"
#include "sim/S5CGetBulk.hpp"
#include "sim/S5CSetBulk.hpp"
#include "ui/S4CGetBulk.hpp"
#include "engine-late/C_cluster_5C30C0.hpp"
#include "sim/T5BB.hpp"
extern void __cdecl sub_55A010();
#include "globals.hpp"
extern char g_662be0[];
class T5CA7E0Obj2A0b { public: T5CA7E0Obj2A0b(); char pad_00[0x10]; };   // 0x499CA0
struct T5CA7E0Unit { char pad_00[0x38]; float x_38; float y_3c; float z_40; };
#include "ui/C_vt621200.hpp"   // folded: T5CD1C0Proto, T5CA7E0Proto
struct T5CA7E0Item { char pad_00[8]; RGE_Master_Static_Object* proto_8; };
class T5CA7E0List {
public:
    char pad_00[4];
    T5CA7E0Item** items_4;        // +0x04
    int count_8;                  // +0x08
    T5CA7E0Unit* Find_49A920(int type, float x, float y, int a4, int a5, int a6);
};
class T5CA7E0Player {             // local view kept: players_4c entries with the slots this body calls
public:
#define V5CA(n) virtual void V5CA_##n();
    V5CA(00) V5CA(01) V5CA(02) V5CA(03) V5CA(04) V5CA(05) V5CA(06)
    virtual int IsAlly_1C(int player);                          // +0x1C
    V5CA(08) V5CA(09) V5CA(0a) V5CA(0b) V5CA(0c) V5CA(0d) V5CA(0e) V5CA(0f)
    V5CA(10) V5CA(11) V5CA(12) V5CA(13) V5CA(14) V5CA(15) V5CA(16) V5CA(17)
    V5CA(18) V5CA(19) V5CA(1a) V5CA(1b) V5CA(1c)
    virtual void SetAttr_74(short id, float v);                 // +0x74
    virtual void Notify_78(short id, float amount, int flag);   // +0x78
    V5CA(1f) V5CA(20) V5CA(21) V5CA(22) V5CA(23) V5CA(24) V5CA(25) V5CA(26) V5CA(27) V5CA(28)
    virtual void Reveal_A4(int type, float x, float y, float z, int a5);   // +0xA4
#undef V5CA
    char pad_04[0x74 - 4];
    int* masters_74;              // +0x74
    T5CA7E0List* list_78;         // +0x78
    char pad_7c[0x84 - 0x7c];
    RGE_Victory_Conditions* score_84;   // +0x84
    char pad_88[0xa2 - 0x88];
    unsigned char type_a2;        // +0xA2 (1 = human)
    char pad_a3[0xa8 - 0xa3];
    float* attr_a8;               // +0xA8
    char pad_ac[0x155 - 0xac];
    unsigned char civ_155;        // +0x155
    char pad_156[0x15c - 0x156];
    short w_15c;                  // +0x15C
    char pad_15e[0x1674 - 0x15e];
    class S539870* sites_1674;    // +0x1674 (0x5CD6B0)
    char pad_1678[0x16c0 - 0x1678];
    class C_cluster_5942E0* obj_16c0; // +0x16C0 (0x5CD6B0)
    void SetStance_5A47A0(short p, char v);
    void Age_59FB00(int a);
    void Res_59FCF0();
    int Get_48F970();
};
struct T5CA7E0Civ { char pad_00[0x24]; float* attr_24; char pad_28[0x2c - 0x28]; short w_2c; };
class T5CA7E0Obj58 { public: virtual void v0(); virtual void v1(); virtual void Give_08(short id, T5CA7E0Player* p); };
struct T5CA7E0Sim { char pad_00[0x25c0]; TCommunications_Handler* comm_25c0; };
#include "types/ui/C_cluster_4873F0.h"
class T5CA7E0Obj298 { public: T5CA7E0Obj298(TRIBE_World* w); char pad_00[0x30]; };   // 0x5BFCC0
struct T5CA7E0Find { unsigned attrib; long t_create, t_access, t_write; unsigned long size; char name[260]; };
extern "C" void __cdecl sub_4378C0(int log, int lvl, const char* fmt, ...);
typedef void (__cdecl* TLog5CA)(int log, int lvl, const char* fmt, int a, int b, int c, int d, int e);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, int a);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a, char* b);
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#define S84(i) (P5CA(i)->score_84)
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif

// 0x5CC840 — slot +0xEC: base start 0x5E5A00, clear the +0x288 flags, the
// per-player attribute defaults (200/200/100/100, +0xE0 100), the world
// scripts' 0x556D50 pass and each player's 0x5A19A0 when 0x48F970, then
// the +0x298 object (0x5BFCC0) if missing.
class TWorld298Obj { public: TWorld298Obj(TRIBE_World* w); char pad_00[0x30]; };  // 0x5BFCC0
void __cdecl sub_556D50(int a, int b, int c);

// 0x5CC990 — TRIBE_World slot +0xDC (world update): score-timer victory for
// game type 2, then per-team relic/wonder countdowns (+0x204 / +0x208), then
// the base world update 0x5E68E0.
struct Fg5CCScore {
    int Get_4A2060();
};

// 0x5CD1A0 — ask the sim object (+0x68) 0x58E1A0 for the current player.
class T5CD1A0Sim { public: int Send103Sub6_58E1A0(short player, int a1); };

// 0x5CD1C0 — cheat codes for a player (sim command 0x58BA90 path), code 100..124:
// kill units, spawn a unit at the town centre, resources, reveal map, etc.
#include "ui/C_vt621200.hpp"   // folded: T5CD1C0Proto, T5CA7E0Proto
#include "sim/C_vt627428.hpp"   // folded: T5CD1C0Unit
struct T5CD1C0List {
    char pad_00[4];
    TRIBE_Building_Object** items_4;        // +0x04
    int count_8;                  // +0x08
    TRIBE_Building_Object* Find_49A920(int type, float x, float y, int a4, int a5, int a6);
};
class T5CD1C0Player {
public:
#define V5CD(n) virtual void V5CD_##n();
    V5CD(00) V5CD(01) V5CD(02) V5CD(03) V5CD(04) V5CD(05) V5CD(06)
    virtual int IsAlly_1C(int player);                          // +0x1C
    V5CD(08) V5CD(09) V5CD(0a) V5CD(0b) V5CD(0c) V5CD(0d) V5CD(0e) V5CD(0f)
    V5CD(10) V5CD(11) V5CD(12) V5CD(13) V5CD(14) V5CD(15) V5CD(16) V5CD(17)
    V5CD(18) V5CD(19) V5CD(1a) V5CD(1b) V5CD(1c) V5CD(1d)
    virtual void Notify_78(short id, float amount, int flag);   // +0x78
    V5CD(1f) V5CD(20) V5CD(21) V5CD(22) V5CD(23) V5CD(24) V5CD(25) V5CD(26) V5CD(27) V5CD(28)
    virtual TRIBE_Building_Object* Make_A4(int type, float x, float y, float z, int a5);   // +0xA4
#undef V5CD
    char pad_04[0x78 - 4];
    T5CD1C0List* list_78;         // +0x78
    void Defeat_4ACBC0();
    void SetTwo_4ACBA0();
};
class T5CD1C0Obj { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void Refresh_20(int a); };
class T5CD1C0Sel { public: void SelectClear_4AD800(); };
#include "types/game/C_cluster_43D450.h"
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
static inline void KillAll_5CD1C0(T5CD1C0List* l)
{
    TRIBE_Building_Object** items = l->items_4;
    int n = l->count_8;
    for (int k = 0; k < n; k++) {
        TRIBE_Building_Object* u = items[k];
        if (u->object_state_48 < 3) {
            short t = u->master_08->cls_16;
            if (t != 1 && t != 0x2a)
                u->ZeroHp_74();
        }
    }
}

// 0x5CD6B0 — "send_zone_score_info": once per game (+0x2A4) and only after
// turn 7, fill the 0x82C-byte zone score record (scenario name, player
// count, game time, result, settings, and one 0xFC-byte entry per used slot:
// name, ids, team, human flag, score and stat counters, age times) and hand
// it to the comm object (0x42FC30).
#ifndef MATCHED_NATIVE
#include "sim/S538660.hpp"
#include "sim/C_cluster_5942E0.hpp"
struct TZoneSettings {          // 0x5BAC30 settings block (sim/C_vt62C1E0.cpp T5BAB10Settings)
    int f00, f04, f08, f0c, f10, f14, f18;
    unsigned char b1c[9]; char pad_25[3];
    int i28[9];
    unsigned char b4c[9];
    unsigned char b55[9];
    unsigned char b5e, b5f, b60, b61;
    int f64, f68;
    unsigned char b6c, b6d, b6e, b6f;
    char name_70[20];
};
struct TZonePlayerRec {         // 0xFC
    char name_00[16];           // +0x00
    short id_10;                // +0x10 own score id
    short ids_12[8];            // +0x12 players 1..8
    unsigned char human_22;     // +0x22
    unsigned char b23;          // +0x23
    unsigned char b24;          // +0x24
    unsigned char team_25;      // +0x25
    unsigned char mates_26;     // +0x26
    unsigned char b27;          // +0x27
    unsigned char leader_28;    // +0x28
    char pad_29[3];
    int i2c;                    // +0x2C
    short sum_30;               // +0x30
    short best_32[23];          // +0x32
    short sum_60;               // +0x60
    short pad_62;
    int best_64[4];             // +0x64
    unsigned short best_74[12]; // +0x74
    short sum_8c;               // +0x8C
    short pad_8e;
    unsigned time_90[3];        // +0x90 age times (s), -1 = not reached
    unsigned char b9c;          // +0x9C
    unsigned char b9d;          // +0x9D
    unsigned char pct_9e;       // +0x9E
    char pad_9f;
    short sum_a0;               // +0xA0
    unsigned char ba2, ba3, ba4;
    char pad_a5;
    unsigned short ua6;         // +0xA6
    char pad_a8[0xfc - 0xa8];
};
struct TZoneScore {             // 0x82C
    char name_00[0x20];         // +0x00
    unsigned char slots_20;     // +0x20
    unsigned char alive_21;     // +0x21
    char pad_22[2];
    unsigned time_24;           // +0x24
    unsigned char b28;          // +0x28
    unsigned char result_29;    // +0x29
    char pad_2a[0x34 - 0x2a];
    float f34;                  // +0x34
    unsigned char b38, b39;     // +0x38
    short s3a;                  // +0x3A
    unsigned char b3c, b3d, b3e, b3f, b40, b41, b42, b43, b44, b45, b46;
    char pad_47;
    TZonePlayerRec players_48[8]; // +0x48
    unsigned char me_828;       // +0x828
    char pad_829[3];
};
class TZoneName { public: char* Name_4CE680(); };   // local view kept: obj_6c name getter only
#define PZ(i) (((T5CA7E0Player**)players_4c)[i])
#define COMMZ (((T5CA7E0Sim*)sim_68)->comm_25c0)
#undef PZ
#undef COMMZ
#endif

// 0x5CE280 / 0x5CE3F0 — step a kind's rate (kinds 1, 0, 2, 56) up / down:
// the first step resets it to its default, later ones add/subtract the
// 0x5CE560 step clamped to +0x220 (max) / +0x21C (min); notify 0x80 on change.
// The reset arm has its own notify call (VC6 merges it into the shared tail,
// but its register pick sets the round-robin cursor for the 0x5CE560 args).
extern float g_62c9a0, g_62c9a4, g_62c9a8, g_62c9ac, g_62c9b0;
extern float g_61d990, g_61d9a0, g_61c5a8, g_61c584;

// 0x5CE6E0 — does player's object index (+0x74) list (+0xF8) hold an entry
// with +0x06 == a and +0x08 == b.
#ifndef MATCHED_NATIVE
class T5CE6E0Entry { public: char pad_00[6]; short a_6; short b_8; };
class T5CE6E0List { public: char pad_00[4]; T5CE6E0Entry** items_4; short count_8; };
class T5CE6E0Obj { public: char pad_00[0xf8]; T5CE6E0List* list_f8; };
#endif

extern char** g_7715e0;
extern int g_7715e4;
extern int g_7715e8;
extern int g_664578;
void __cdecl sub_556D50(int skip, int useTable, int table);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a, char* b);
// WIP: frame, flow and registers match; only diff: the `size = 0` arm after a
// failed fseek(f,0,SEEK_SET) is jump-threaded into the else write block (ours
// lays that block out there); the original keeps `xor eax,eax; mov [size],eax;
// jmp test` and puts the write block at the end. Tried && / do-while / goto /
// ?: (gives neg/sbb) / helper / long size / separate fread local; permute: none.

extern int g_65e2a8, g_65e2a0, g_65e298, g_65e290;   // "1.14".."1.17" (compared as dwords)
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* s);

// 0x5CF1F0 — write C:\<name up to '.'>.exp: map size, version 0x20, the
// 32 terrain names, the tile terrain and elevation bytes, then gaia's class
// 15 objects (count, y/x pairs) from its two object lists.
// Only diff: after the last tile fwrite the original keeps players_4c in ecx
// (ours edx; rotation) for the class-15 count loops. permute.py: no gain.
// W8-5 ralog: the loop-1 cursor o and the players_4c temp tie at prio 36, o
// colours first (tie 270 vs 252) and takes ecx. No change from: count = 0
// first, no pl local, a list local, a separate cursor for loop 1.
// Parked 2026-12-16: 8 diff, pl needs +1 priority over o (odd delta, live-through odd N); what-if +1 only, source variants failed.

// 0x5CF810 — outside scenario games (0x421D60 != 1): reset every player's
// team byte to 1, then give each unteamed valid player and its mutually
// allied unteamed partners the next team 2..5 (wrapping to 1).
// local view kept: the player's 0x4AD440/0x4AD430 live on separate views
// (ui/S4ACC60, S4AGetBulk), not on a player class header.
#include "types/ui/C_cluster_4ACB80.h"

// sub_5E3100 (VA 0x5E3100, 20 bytes) - member: forwards the byte arg to the
// pointer at +0x34 (a settings store). Null does nothing.
class Tc5E3100;
#include "ui/C_vt6213C0.hpp"   // folded: T47C1F0, T47C200

#include "engine-late/Tc5E3100.hpp"

// sub_5E3120 (VA 0x5E3120, 20 bytes) - member: forwards the arg to the pointer
// at +0x34 (the companion of sub_5E3100, a different store slot).

// 0x5E7CB0 — two-argument thiscall on the pointer field at +0x34.
class T47D8B0 {
public:
    void LoadTiles_47D8B0(int a1, int a2);
};

#undef P5CA
#undef S84
#undef O6C
#undef P5CD
#undef PZ
#undef COMMZ

// ---- from Source/sim/C_vt62C1E0.cpp
#include "sim/C_vt62C1E0.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "gfx/T464FD0.hpp"   // player-profile list (app +0x1C)
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "engine-late/C_vt62C9CC.hpp"
#include "app/C_vt61DF78.hpp"
#include <new>
#include <string.h>
#include "Function.hpp"
#include "matched_mem.h"
#include "engine-late/C_vt62D238.hpp"
#include "sim/T5BB.hpp"

extern unsigned char g_75fdc4;

extern int g_66459C;
extern void (__stdcall *g_61C284)(int a1);
extern void (__stdcall *g_61C288)(void* a1, int a2, int a3);
extern void (__stdcall *g_61C2F4)(void* a1, int a2, int a3, int a4);

// Menu-idle tick 0x5BB2D0 (vtable slot +0xD0) dependencies.
extern unsigned int (__stdcall *cv_61c3c8)(); // timeGetTime trampoline
#include "ui/S50GetBulk.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include "ui/S4FFDE0.hpp"   // S4FFDE0 / S4FFE00 (screen text forwarders)
#include "game/S42D490.hpp"
#include "game/C_cluster_42A9F0.hpp"
// 0x48F970 (return +0x04) is COMDAT-folded; not a RGE_Action_Object view here.
#include "app/S48F970Get.hpp"
#include "crt/win32_imports.hpp"

extern "C" void __stdcall ResetScripts_5C9DC0();

#ifdef MATCHED_NATIVE
extern "C" int g_cvt_idle_hits;   // defined in Source/sim/C_vt62C1E0.cpp
#endif

// 0x421DB0 — sum the three per-player totals (player 0x4AC180) over the world.
#include "types/ui/C_cluster_4AC180.h"

// 0x5B2D00 — slot +0x14 override: switch the viewed player. Recount the
// player's type-0x50 units by their +0x1EE id into the seven +0x1C68 counters
// (stamping +0x1C70 with timeGetTime), push the flags to the 0x75FC5C panel
// (0x5A72E0) and tell the game screen the old / new player (0x4DF230).
#ifndef MATCHED_NATIVE
#include "ui/C_vt621200.hpp"   // folded: T5B2D00Master
class T5B2D00Panel { public: void SetRowFlag_5A72E0(int k, int on); };
extern T5B2D00Panel* g_75fc5c;
#endif

// 0x62C1E0 accessors (the TRIBE game object).
#include "sim/C_vt62C1E0.hpp"

// 0x5B4520 — call the global object method with argument 1.
#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48

#include "sim/C_vt62C1E0.hpp"

// 0x5B5360 — game over: leave the session (0x5BC8A0), clear the eight
// player records, and for a won campaign scenario note whether it was the
// last one (profile 0x464D90/0x464DB0/0x464F00). Then end the world
// (+0xCC) and show the follow-up screen (0x5B50D0 id 1..4), or chain into
// the +0x1254 next scenario ("%s.scn" through 0x5BA080).
#ifndef MATCHED_NATIVE
typedef int (__cdecl* Fn5B5360Sprintf)(char*, const char*, char*);
#endif

// 0x5B55A0 — restart: back to "Blank Screen", drop the game/status/combat
// screens, end the world (+0xCC) and restore the eight comm player types
// (+0x1ABC). A saved game reloads <+0x18B4>.gam (else .mgl), otherwise the
// game restarts through 0x5B7BC0 (with the +0x4C speed swapped into +0x44).
// On failure the main menu, with string 0x961 as a message.
#ifndef MATCHED_NATIVE
#include "ui/C_vt622060.hpp"
#endif

// 0x5B5740 — show progress string 0x44D, drop the world, build a fresh one
// (+0xC8) and test-load it by name (+0xC0 with cfg +0x1F8 / +0xF3), then
// delete it again; 1 when the load worked.

// 0x5B5860 — save the game as <name> (multiplayer modes 4..7 only): progress
// string 0x453, world slot +0xF0 with the +0xB44 flag cleared; on success
// remember <name> minus its 4-char extension (0x5B2EA0) and go back to the
// "Game Screen".
#ifndef MATCHED_NATIVE
extern int g_6539ac;

// 0x5B59C0 — save the game through world slot +0xFC (modes 4..7 only):
// progress string 0x450, mark every non-gaia player (0x4CE590), then back
// to the "Game Screen".
#include "ui/S4CGetBulk.hpp"
#endif

#define U_5B5AB0(o) (*(unsigned long*)((char*)this + (o)))
#undef U_5B5AB0

// 0x5B5C70 — the name string of entry `i` of the world's +0x1F4 table
// (0x58FF79 gives its string id); 0 without a world or table.
#include "sim/C_cluster_58F260.hpp"

#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100

// 0x5B5D00 — slot +0x40 override (Notify_40): game event notifications for
// the in-game screen. Per message: a beep (0x4222C0), a text built from the
// string table into the chat/status box (0x4DCB10 / 0x4DF960), map pings
// (0x5C3260), chat-log lines when +0xB48 is set (0x422A80 on 0x664524),
// the +0x44 message slot for the plain ones, and the per-player +0x11C
// notify / +0xA4 calls for diplomacy and wonder events.
#ifndef MATCHED_NATIVE
// local view kept: the player (ui/C_vt622368.hpp) and unit (app/C_vt61CE24.hpp)
// headers keep raw guest vptrs or disagreeing field types; these slot calls
// need small vtable views (same pattern as T5B2D00* / T5B9DF0* in this TU).
#define V4_5B5D00(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T5B5D00Player;
#include "sim/C_vt627094.hpp"   // folded: T5B5D00Obj
class T5B5D00List {
public:
    char pad_00[4];
    RGE_Static_Object** items_4;         // +0x04
    int count_8;                  // +0x08
};
class T5B5D00Player {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14();
    virtual int M_18(int player); // +0x18
    virtual void v1c();
    V4_5B5D00(h) V4_5B5D00(i) V4_5B5D00(j) V4_5B5D00(k) V4_5B5D00(l) V4_5B5D00(m) V4_5B5D00(n)
    V4_5B5D00(o) virtual void va0();
    virtual void M_A4(int kind, float x, float y, float z, int a5);   // +0xA4
    virtual void va8(); virtual void vac();
    V4_5B5D00(q) V4_5B5D00(r) V4_5B5D00(s) V4_5B5D00(t) V4_5B5D00(u) V4_5B5D00(v)
    virtual void v110(); virtual void v114(); virtual void v118();
    virtual void Notify_11C(int a, int b, int msg, int c, int d, int e);  // +0x11C
    char pad_04[0x78 - 4];
    T5B5D00List* list_78;         // +0x78
    T5B5D00List* list_7c;         // +0x7C
    char pad_80[0x98 - 0x80];
    char* name_98;                // +0x98
    int id_9c;                    // +0x9C
    char pad_a0[0xa2 - 0xa0];
    unsigned char state_a2;       // +0xA2
    char pad_a3[0x154 - 0xa3];
    unsigned char b154;           // +0x154
    char M_4AD440(int id);
};
#undef V4_5B5D00
class T5B5D00Map { public: void AddPing_5C3260(RGE_Static_Object* o, int notify); };
class T5B5D00Scr {
public:
    char pad_00[0x1068];
    T5B5D00Map* map_1068;         // +0x1068
    void Sound_4DCB10(char* text, int a2);
    void TrackSelected_4DF6B0();
    void SetStatusText_4DF960(int a, char* text, unsigned char c, unsigned char d);
    void FillScores_4E0110();
    void RefreshResource_4E1850(int res);
    void Set_4E8290(int a, unsigned char b);
};
class T5B5D00Set { public: int field_0; int count_4; };
class T5B5D00Comm {
public:
    char pad_00[0x1610];
    T5B5D00Set* field_1610;       // +0x1610
    int GetMe_42D470();
    char* PlayerName_42DB70(int player);
};
#include "game/C_cluster_422A40.hpp"   // folded: T422A80, T422D70, T42A6E0Log, T5B5D00Log, T62AAE0XCfg
extern int g_75fe04[9];
extern unsigned char g_75fdf8[9], g_75fdec[9], g_75fde0[9];
extern unsigned char g_65e3c7;
extern unsigned char g_772224;
#define PL_5B5D00(i) (((T5B5D00Player**)world_41C->players_4c)[i])
#define SCR_5B5D00 ((T5B5D00Scr*)screen_game_149c)
#define COMM_5B5D00 ((T5B5D00Comm*)g_comm_handler_664520)
#define LOG_5B5D00 g_chat_log_664524
#undef PL_5B5D00
#undef SCR_5B5D00
#undef COMM_5B5D00
#undef LOG_5B5D00
#endif

// Per-player accessors on the game object (callers pass ecx = g_game_6645c4).
// Not the 0x62C47C tables object.

// sub_5BB060 (VA 0x5BB060) - member: pointer to entry index of a 31-byte
// table starting at +0x10a8.

// 0x5BC320 — slot +0x13C override: with a +0x1B0 comm object, 0x5BC8A0 and
// back to mode 0.

// 0x5BC350 — string 0x47E (current player resigned, +0xA2 == 1) or 0x47F
// into the shared 0x75FCC4 buffer.
extern char g_75fcc4[0x100];
#include "ui/C_vt622368.hpp"   // folded: T5B7D90Player, T5BC350Player, T5B9DF0Player

// 0x5BC3A0 — pick a random unused name index for a civ: string
// 0x111C + 20*civ holds the name count; the +0x1AE5 [civ][20] byte table
// marks used ones (40 random tries, then the first free one).

// 0x5BC480 — subclassed video window proc: hide the cursor on mouse move,
// end the video on a click, else chain to the saved +0x1468 WndProc.

extern int g_65C928;
extern int g_65C92C;
extern int g_65B480;
extern int g_65B484;
extern char g_65B488;
extern char g_65BED8;
extern char g_659FE0;
extern char g_65AA30;

// 0x5BC550 — start the video: "Blank Screen", 0x41F920, remember the palette;
// in full-screen mode hide the cursor, save the display size and switch to
// 640x480 / 800x600 (16 bpp, else 8 bpp; "8BITVIDEO" forces 8 bpp), noting
// whether the mode changed (+0x147C) and the double-size flag (+0x1478 /
// +0x1480). Logs the result, state 1, slot +0xB8, +0x1474 = 1.
#ifndef MATCHED_NATIVE
#include "ui/C_mouseptr.hpp"
#include "gfx/C_cluster_45DF20.hpp"
extern int g_669558;
typedef void (__cdecl *Fn5BC550Log)(int h, char* fmt, int a, int b);
#define DRAW_5BC550 ((TDrawSystem*)drawSystem_68)
#undef DRAW_5BC550
#endif

// 0x5BC7C0 — end the video: restore the saved display mode (+0x1484/+0x1488,
// 8 bpp) if it was switched, clear the primary, reapply the saved palette,
// repaint, state 2, slot +0xBC, the arrow cursor, 0x41F8B0; clear +0x1474.
#ifndef MATCHED_NATIVE
#include "gfx/C_cluster_45DF20.hpp"
#include "gfx/C_cluster_45F5C0.hpp"
extern int (__stdcall *g_61c308)(int a1, int a2);                         // LoadCursorA
#endif

#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48
// 0x5BC8A0 — leave a multiplayer game: in game modes 4..7 save the world when
// the comm object asks (0x42DBB0 -> 0x5CD6B0), say goodbye (0x42A9F0), show
// string 0x4C0 and pump the comm object (0x4271C0) until the world reaches
// state 1, nobody is left (0x42AF40, checked every 500 ms) or 15 s pass;
// then 0x425490 and 0x42D020(5). Without the +0x9AA flag only 0x425490.
extern int g_75ff38;
// The pump loop is `while (1)` with a top test and `continue` back edges (a
// `while (cond)` loop gets rotated).

#include "sim/C_vt62C1E0.hpp"

#include "sim/S5BSetBulk.hpp"

// 0x5BCAD0 — hotkey text for virtual key `key` with the modifier prefixes
// ("Ctrl-" etc. from GetKeyNameText, else strings 0x4CF4..0x4CF6) into the
// static 0x75FC60 buffer: the key's own name from GetKeyNameText (extended
// bit for the cursor block / numpad divide), else string `id` from the key
// table (always for F1..F24 and 0xFB..0xFF, or when 0x65D3E4 is set), else
// the digit/letter itself. Returns the buffer ("" for unknown keys).
#ifndef MATCHED_NATIVE
extern int g_65d3e4;
extern char g_75fc60[];
#endif // !MATCHED_NATIVE

#ifdef MATCHED_NATIVE
extern "C" int g_cvt_ctor41_hits;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_ctor5b_hits;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_5b17d0_hits;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" void* cv_config_ptr;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_dc10_status;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_slot18_hits;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_slot24_hits;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_slot00_hits;   // defined in Source/sim/C_vt62C1E0.cpp
#endif
extern int g_669558;                   // 0x669558 logger handle (receives the 0x41DC80 object)

// 0x41B700 — copy a string while expanding each 0x41..0x5F byte through the
// 0x64D3F4 word table until the destination count reaches the limit.
extern int g_64d3f4[];

// Raw 32-bit-layout field access: the guest object is described by its
// 32-bit offsets, so these bodies address it by offset (the class's typed
// void* fields would shift on the 64-bit host build).
#define CV_I32(o) (*(int*)((char*)this + (o)))
#define CV_U16(o) (*(unsigned short*)((char*)this + (o)))
#define CV_U8(o) (*(unsigned char*)((char*)this + (o)))
#define CV_PTR(o) (*(char**)((char*)this + (o)))
#ifdef MATCHED_NATIVE
extern "C" void* cv_regctx;            // native registry context (+0x1D4), C_vt61DF78.cpp
#define CV_CFG() ((char*)cv_config_ptr)
#define CV_REGCTX() ((TRegistry*)cv_regctx)
#else
#define CV_CFG() (*(char**)((char*)this + 0x24))
#define CV_REGCTX() (this->registry_1D4)
#endif

// Callees of 0x41B760/0x5B0EC0/0x5B17D0 that are byte-verified members of
// local classes in other TUs (same class names, so the symbols resolve).
#include "ui/C_cluster_4BDE90.hpp"
#include "game/S4320E0.hpp"
// Unresolved callees (lifted only).
#include "types/ui/C_cluster_4A5CE0.h"

extern int g_664514, g_664518, g_66452c;
extern int g_64d4c0, g_75ff18, g_6645b0, g_6645b4, g_75fddc, g_75fdd8, g_75fdd4, g_75fdd0;
extern unsigned char g_75ff35;
extern int g_75fe04[9];
extern unsigned char g_75fdf8[9], g_75fdec[9], g_75fde0[9];
extern int g_75ff44, g_65d3e4, g_664538;
extern int (__stdcall *g_61c308)(int a1, int a2);                         // LoadCursorA
extern unsigned long (__stdcall *g_61c1b4)(unsigned long n, char* buf);  // GetCurrentDirectoryA
extern int (__stdcall *g_61c398)(int ex, char* cls, char* name, int style, int x, int y,
                                  int w, int h, int parent, int menu, int inst, void* param); // CreateWindowExA
extern "C" void __cdecl sub_4BE650(int tag, int id, char* name);          // animation-name registry

#ifdef _MSC_VER
#pragma intrinsic(memset, strcpy)     // these bodies inline memset/strcpy
#endif

#ifdef MATCHED_NATIVE
#else
#endif

// 0x5B1190 — TRIBE_Game destructor: save the two registry toggles
// ("Advanced Buttons" +0x1C8C, "One Click Garrisoning" +0x1C90), destroy the
// +0x204 and 0x75FDD0 windows, unregister every screen/dialog panel, drop the
// five DRS archives and the +0x10A4 object, then the base dtor 0x41C330.
// Written as a real C++ dtor of a view whose base dtor is the external
// 0x41C330 so VC6 emits the EH frame (state 0 = base subobject).

// 0x5B1560 — unregister every dialog/screen panel from the 0x66EA48 panel
// list (0x49F960 by name); a1 also drops the game screens and clears +0x149C.
// Guest-only (guest panel list); native keeps the lifted/stub resolution.
#ifndef MATCHED_NATIVE
#define PANELS_5B1560 (&g_panel_system_66ea48)
#undef PANELS_5B1560
#endif // !MATCHED_NATIVE

// 0x539A60's class (body in sim/C_vt627D48.cpp); the base's non-trivial
// destructor keeps the `new` EH frame below.
#include "sim/C_539A60.hpp"

// 0x5BB840 — slot +0x104 override: in video mode 1 repaint the MCI window
// (0x476) unless +0x1480 is set and swallow the call; else the base 0x420E40.

// 0x5B0EC0 — derived (vtable 0x62C1E0) constructor. Written as a real C++
// constructor so VC6 emits the EH frame: the base subobject (inline ctor ->
// 0x41B760, out-of-line non-trivial dtor) is "constructed" state 0. Member
// stores, the literal vtable store, the 0x5BAxxx/0x5BBxxx setters, the nine
// 0x75FExx globals, the +0x1AB8 loop (rep stosd), 0x421B90(4), 0x5BC460 and
// 0x5B17D0 when the flag is set. The base dtor here is an empty stand-in for
// the unwind path only (the original's ~TApp is not reconstructed).
class CvAppBase {
public:
    CvAppBase(void* parent, int flag) { ((TRIBE_Game*)this)->M_41B760(parent, flag); }
    ~CvAppBase();
};
class CvApp_5B0EC0 : public CvAppBase {
public:
    CvApp_5B0EC0(void* parent, int flag);
};

#ifdef _MSC_VER
#pragma function(memset, strcpy)
#endif

// 0x5B1EB0 (slot +0xA8) — the derived override of 0x41E5D0 (RGE_Base_Game):
// seed +0x88 to 0x31, allocate the 0x31*4 sound table through 0x5F8FF0 at
// +0x8C, zero it, `new` the 49 0x20-byte sound entries (0x520720 init with
// the +0x80 sound system, the .wav name and the string id), then run 0x5207B0
// (0,-1,0) on the first three entries. The cached `arr` local in the last
// loop is what gives the original's [edi+eax] operand order. Natively
// unreachable: slot 42 of the host vtable replica (s_vt62 above) stays
// vt62_trap, and the 32-bit +0x8C table would truncate host pointers.
#include "sim/C_cluster_520720.hpp"
#include "sim/C_cluster_5207B0.hpp"
class T5B1EB0Sound {
public:
    char pad_00[0x20];             // 0x20 entry, initialized by 0x520720
    T5B1EB0Sound(int a1, const char* a2, int a3);
};

#define SND_5B1EB0(slot, name, id) \
    { T5B1EB0Sound* p = new T5B1EB0Sound(((int)this->soundSystem_80), name, id); \
      ((int*)(size_t)sounds_8C)[slot] = (int)(size_t)p; }

#undef SND_5B1EB0

// 0x5B4590 — start multimedia screen / video `name` (id -> +0x1464). Closes
// any open MCI window (same sequence as 0x5B4B10). With a game-start pending
// (0x5B4540) it signals vtable +0x0C(2) and, if no 0x75FF3C multimedia
// screen exists yet, builds one (0x501120 "intro" for the 8/1 first run,
// else 0x500940(a, b, flag)) and shows "Multimedia Screen" / "Custom
// Multimedia Screen". Otherwise it locates <cfg+0x1671><name>.avi (or
// <CDPath>game\avi\<name>.avi), creates an MCIWnd child (style 0x50001F0A),
// subclasses it with 0x5B4AE0, centres it (DirectDraw surface size in
// full-screen mode, cfg +0x8E4/+0x8E8 otherwise; doubled when +0x1478),
// repaints and plays (MCI_PLAY 0x806). Any failure ends the video via
// 0x5B4B10(1) and returns 0.
// Guest-only (Win32 IAT, guest globals/screens).
#ifndef MATCHED_NATIVE
class T5B4B10Obj;
extern T5B4B10Obj* g_75ff3c;
extern int g_75ff40;
extern int g_75ff44;
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
class T5B4590View { public: void Clear_45E8F0(); void SetPalette_45F5C0(int a1); };   // [this+0x68]
#define PANELS_5B4590 (&g_panel_system_66ea48)
#define VIEW_5B4590 (((T5B4590View *)this->drawSystem_68))

#undef PANELS_5B4590
#undef VIEW_5B4590

#endif // !MATCHED_NATIVE

// 0x5B4B10 — end-of-video / next-screen dispatcher. Closes the MCI window at
// +0x1460 (MCIWNDM_GETMODE 0x46A; MCI_STOP 0x808 unless "stopped"; WM_CLOSE),
// repaints, then either (game-start pending, 0x5B4540) tears down the 0x75FF3C
// object and picks the next screen, or switches on the finished video id taken
// from +0x1464 (reset to -1): 0 eslogo -> 1, 1 age2 -> 10, 3/4/6/8/9 open the
// mission / achievements / aftermath / game-mission / campaign screens.
// SendMessageA/InvalidateRect are real dllimports (VC6 caches the SendMessageA
// IAT slot in ebp). Case 3's failure path must `break` (not return) so VC6
// keeps the early 0x5B9430 copy; case 6 duplicates the panel call per branch
// so the two `new` sites share the test+ctor tail.
// Guest-only (Win32 IAT, guest globals/screens): the native build keeps the
// weak no-op stub for Hook_5B4B10 from Scripts/matched_stubs.cpp.
#ifndef MATCHED_NATIVE
class T5B4B10Obj { public: virtual ~T5B4B10Obj(); };                     // *0x75FF3C
#define PANELS_5B4B10 (&g_panel_system_66ea48)

#undef PANELS_5B4B10
#endif // !MATCHED_NATIVE

// 0x5B50D0 — open the scenario-editor screens. Ends any video (+0x1474 ->
// 0x5BC7C0), shows "Blank Screen", drops the dialog panels (0x5B1560(1)) and
// the four editor panels, runs 0x421F40, then builds the screen for a1:
// 1 editor menu (0x4EB4B0), 2 by 0x5BCA00 mode (1 open 0x4E8620, 3 "King
// Scenarios" 0x4E91A0, else 0x4D53F0), 4 "King Scenarios", 3 open, default
// editor menu. A failed screen (+0xDC set) is deleted; otherwise its panel is
// shown, vtable +0x0C(2) signalled and the pending +0x664538 message posted.
// Guest-only (guest panel list / screens).
#ifndef MATCHED_NATIVE
#define PANELS_5B50D0 (&g_panel_system_66ea48)
#define PANELREM_5B50D0 (&g_panel_system_66ea48)

#undef PANELS_5B50D0
#undef PANELREM_5B50D0
#endif // !MATCHED_NATIVE

// 0x5B7B60 — slot +0x44 override: a message for the current player beeps
// (0x4222C0 id 3) and goes to the game screen's chat box (0x4DF960) in the
// 0x65E3C7 / 0x772224 colours.

// 0x5B7BC0 — start a game: pick the scr2/scr3 background (+ string base) from
// option +0x9A9, stop sounds, show "Blank Screen", drop "Status Screen", run
// the 0x5B4420 progress text, create the world (0x5B57F0) if needed and start
// it (0x5B88C0). a1 != 0 continues into 0x5B9430; else the multimedia screen
// 3 with the world's +0x6C name. Returns 0 on failure.
#ifndef MATCHED_NATIVE
extern unsigned char g_75ff34;
extern int g_75ff38;
#endif // !MATCHED_NATIVE

// 0x5B7D90 — load the saved game <name> as a restored multiplayer game: like
// 0x5B84F0 (status text, end a running game, create the world, world +0xE4
// mode 5), then reset the 9 player-slot tables, refill the human/computer
// slot owners from the comm object and give each world player without a slot
// the first free one (named after the player; AI players flagged in +0x1095).
// Starts through 0x5B9430. Failure goes back to the previous screen.
#ifndef MATCHED_NATIVE
#include "types/game/C_cluster_42E2F0.h"   // folded: T5B7D90Comm, T5B88C0Slots
extern int g_64d4c8;
extern int g_6645b0, g_6645b4;
extern unsigned char g_75ff35;
#endif // !MATCHED_NATIVE

// 0x5B81B0 — start the scenario <name> (copied into +0x1254): drop the
// "Scenario Editor Screen", set state 0; in campaign-test mode hand the
// 0x64D4C0 flag over to 0x65D3F8. Try 0x5B8260, then 0x5BA080, then the
// scenario editor menu (0x5B50D0); if all fail, 0x41F5F0.
#ifndef MATCHED_NATIVE
extern int g_65d3f8;
#endif // !MATCHED_NATIVE

// 0x5B8260 — start a single-player scenario <name>.scn: reset the game
// options (scenario mode, no cheats, speed 0x4B, ...), read the scenario's
// player table (0x41CB00): each active slot gets the next player number,
// its civ and default team; the first human slot is swapped into player 0.
// Then the comm slots (1 = human, 2..n = computer, rest closed) and 0x5B7BC0.
#ifndef MATCHED_NATIVE
#include "game/C_cluster_423AC0.hpp"
typedef int (__cdecl* Fn5B8260Sprintf)(char*, const char*, char*);

#endif // !MATCHED_NATIVE

// 0x5B8800 — quit the running game: stop the scenario sound, leave the
// session (0x5BC8A0); with a +0x1254 next scenario chain into it (0x5B5360),
// else from a game mode (3..6) restore the display and play the scenario's
// closing video (+0x6C object +0x164C for a human player, else +0x172C).
#include "types/ui/C_cluster_498AD0.h"

// 0x5B88C0 — game start: resets the per-player tables, fills the 0x3B0-byte
// launch record (names, computer flags, civs, colours, teams) from the +0x1B0
// player-slot manager / saved-game object, randomises "random" civs, hands
// the record to the +0x41C world's vtable +0xE8, then sets the game speed
// tick (0x64D4C8) and caches the slot types at +0x1ABC before 0x5B9240.
#ifndef MATCHED_NATIVE
#include "types/game/C_cluster_42E2F0.h"   // folded: T5B7D90Comm, T5B88C0Slots
#include "engine-late/C_visgrid.hpp"
class T5B88C0Player { public: char pad_00[0x88]; VisGrid* field_88; int Get_48F970(); };
class T5B88C0World {                // [this+0x41C]
public:
    virtual void v00();
    char pad_04[0x48 - 0x04];
    short count_48;
    T5B88C0Player** players_4c;
    void UpdateAllies_5EA9D0();
};
#include "game/C_cluster_423AC0.hpp"
extern int g_664568, g_64d4c8, g_75ff4c;
typedef int (__cdecl *Fn5B88C0Sprintf)(char* dst, const char* fmt, char* a);
#define SLOTS_5B88C0 ((C_cluster_42E2F0*)CV_PTR(0x1b0))
#define WORLD_5B88C0 ((T5B88C0World*)CV_PTR(0x41c))
#pragma intrinsic(memset, strcpy)

#undef SLOTS_5B88C0
#undef WORLD_5B88C0
#endif // !MATCHED_NATIVE

#ifndef MATCHED_NATIVE
// 0x5B9240 — timed save: when +0x9D0 is set, let the world flush (+0xD0)
// with g_664530 forced, build "<name> - <date> <time>.mgl" from the local
// date/time and save it (world +0xF0); on success write the history (world
// +0xE4, mode 4 or 6) with +0x9D8 raised, else delete the file.
// W8: the Save_F0 failure exit is an explicit copy of the `fail` tail; VC6
// cross-jumps it away, but its register pick lines up the round-robin.
extern int g_664530;
extern int g_64d4b8;
typedef int (__cdecl* FnSpr5B9240_2)(char* dst, const char* fmt);
typedef int (__cdecl* FnSpr5B9240_4)(char* dst, const char* fmt, char* a, char* b);
typedef int (__cdecl* FnSpr5B9240_5)(char* dst, const char* fmt, char* a, char* b, char* c);
#endif

// 0x5B9430 — enter the game screen: new the 0x181C game screen (0x4D70C0) into
// +0x149C (a failed one is deleted and the world's +0xCC slot runs), show the
// multiplayer wait screen unless the slot manager says not to, drop the
// pre-game menu screens, leave the old screen (0x5B9DF0) outside mode 3 and,
// for a single-player scenario with a name, new the 0x58EA60 record.
#ifndef MATCHED_NATIVE
extern unsigned char g_66bda4;
class T5B9430Game {
public:
    virtual ~T5B9430Game();
    T5B9430Game();
    char pad_04[0xd8];
    int field_dc;                 // +0xDC nonzero = construction failed
    char pad_e0[0x181c - 0xe0];
};
class T5B9430Scen { public: char* M_4CE690(); };
class T5B9430World {
public:
    virtual void w00(); virtual void w04(); virtual void w08(); virtual void w0C();
    virtual void w10(); virtual void w14(); virtual void w18(); virtual void w1C();
    virtual void w20(); virtual void w24(); virtual void w28(); virtual void w2C();
    virtual void w30(); virtual void w34(); virtual void w38(); virtual void w3C();
    virtual void w40(); virtual void w44(); virtual void w48(); virtual void w4C();
    virtual void w50(); virtual void w54(); virtual void w58(); virtual void w5C();
    virtual void w60(); virtual void w64(); virtual void w68(); virtual void w6C();
    virtual void w70(); virtual void w74(); virtual void w78(); virtual void w7C();
    virtual void w80(); virtual void w84(); virtual void w88(); virtual void w8C();
    virtual void w90(); virtual void w94(); virtual void w98(); virtual void w9C();
    virtual void wA0(); virtual void wA4(); virtual void wA8(); virtual void wAC();
    virtual void wB0(); virtual void wB4(); virtual void wB8(); virtual void wBC();
    virtual void wC0(); virtual void wC4(); virtual void wC8();
    virtual void Fail_CC();                                      // +0xCC
    char pad_04[0x68];
    T5B9430Scen* field_6c;
};
#define GAME_5B9430 ((T5B9430Game*)screen_game_149c)
#define WORLD_5B9430 ((T5B9430World*)world_41C)
#undef GAME_5B9430
#undef WORLD_5B9430
#endif // !MATCHED_NATIVE

// 0x5B9740 — chat cheat codes: lower-case player `player`'s chat line, decode
// it through 0x41B700 and compare it with the encoded cheat strings; a hit
// hands its code (0x64..0x7C) to the world (0x5CD1A0, current player) and
// returns 1. The first code and the 0x69..0x71 group need option +0x9A9;
// nothing works unless option +0x9AE (cheats) is set.

// 0x5B9DF0 — leave a game for the menus: show the blank screen, restore the
// display mode (FORCE800 = 800x600 full screen), repaint, reset the scenario
// sound slot (+0x84 state 1..4 via 0x499020) and switch to the game /
// combat-comparison screen, drop "Multiplayer" and "Status Screen", set
// state 4, mark absent players' AI (vtable +0xD8), reset counters and the
// chat recipients, and re-centre the mouse pointer when the window is shown.
// The catalog splits this body at 0x5B9F0F (size_overrides: 649 bytes).
// The state test is an if/else chain (a switch gives a jump table).
#ifndef MATCHED_NATIVE
#include "game/C_cluster_422A40.hpp"
#include "ui/C_mouseptr.hpp"
class T5B9DF0Set { public: int field_0; int count_4; };
// The comm object (game/C_global_66451C.hpp; g_comm_handler_664520 is an int slot here).
class T5B9DF0Cfg {
public:
    char pad_00[0x1610];
    T5B9DF0Set* field_1610;       // +0x1610 player settings
    int M_42D490();
    int M_42D580(unsigned int player);
    int Get1E31_432100();
};
#define CFG_5B9DF0 ((T5B9DF0Cfg*)g_comm_handler_664520)
#define CHAT_5B9DF0 g_chat_log_664524
#undef CFG_5B9DF0
#undef CHAT_5B9DF0

#include "types/ui/C_cluster_498AD0.h"
#endif // !MATCHED_NATIVE

// 0x5BA220 — pack the game options (0x4215B0) and settings (0x5BAC30) into a
// 0x34-byte bitfield record plus the optional name and hand it to the +0x1B0
// slot manager (0x42FAE0). Speed 1.0/2.0/other -> 1/3/2. The two read-back
// blocks sit in one local struct: as separate locals VC6 swaps their frame slots.
#ifndef MATCHED_NATIVE
struct T5BA220Pack;
struct T5BA220Nib { unsigned char lo : 4; unsigned char hi : 4; };
struct T5BA220Pack {
    unsigned char b04 : 1;
    unsigned char b8a : 1;
    unsigned char b9b : 1;
    unsigned char ba5 : 1;
    unsigned char ba6 : 1;
    unsigned char bac : 1;
    unsigned char b5f : 1;
    unsigned char b60 : 1;
    unsigned char b61 : 1;
    unsigned char b6d : 1;
    unsigned char b6e : 1;
    unsigned char speed : 2;
    unsigned char f08 : 3;
    unsigned char f64 : 4;
    unsigned char f68 : 4;
    unsigned char b9a : 4;
    unsigned char f00 : 4;
    unsigned char f04;
    unsigned char f14;
    unsigned short f18;
    unsigned char b6f;
    unsigned char b91[8];
    unsigned char b1c[8];
    unsigned char b55[8];
    T5BA220Nib i28[4];
    T5BA220Nib b4c[4];
    unsigned char b9c[8];
    unsigned char name_len;          // +0x31
    unsigned char name_off;          // +0x32
};
#endif // !MATCHED_NATIVE

// 0x5BA5C0 — the reverse of 0x5BA220: take the host's packed options record
// (+0x1B0 0x42FB70, >= 0x34 bytes) and apply every field through the option
// setters; the map-size name comes from string 0x2A7B + (+0x11D4 - 9).

// 0x5BB930 — lobby launch (COMM_LOBBY_GAME / COMM_LOBBY_RESTORE_GAME): once
// the +0x1C58 launch flag is set, clear it; a restore reads the lobby's
// settings block, loads the named saved-game header and primes the comm
// object from it (log on failure), then rebuilds the "MP Setup Screen"
// (loading the game into it on restore); always ends with comm 0x42F0E0.
#ifndef MATCHED_NATIVE
#include "game/C_cluster_438F10.hpp"
struct T5BB930Settings {
    unsigned char flags_00[15];   // +0x00
    unsigned char field_0f;
    unsigned char field_10;
    unsigned char field_11;
    char name_12[0x116 - 0x12];   // +0x12
    unsigned char flags_116[16];  // +0x116
    unsigned char field_126, field_127, field_128, field_129, field_12a, field_12b, field_12c;
    char pad_12d[3];
    int field_130;
    unsigned char field_134, field_135, field_136, field_137, field_138, field_139, field_13a;
    char pad_13b;
    int field_13c;
    unsigned char field_140, field_141, field_142, field_143, field_144, field_145, field_146, field_147;
    unsigned char field_148, field_149, field_14a, field_14b, field_14c, field_14d, field_14e, field_14f;
    unsigned char field_150, field_151, field_152, field_153, field_154, field_155, field_156, field_157;
};
class T5BB930Lobby {
public:
    char pad_00[0x17c];
    int field_17c;
    int Presets_434530(T5BB930Settings* out);
};
class T5BB930Comm {
public:
    char pad_00[0x15f0];
    T5BB930Lobby* field_15f0;
    char pad_15f4[0x160c - 0x15f4];
    int field_160c;
    void M_4328E0(int a1);
    void SetMyName_42E2F0(char* name);
    void M_4320E0(int a1);
    void M_432110(char* name);
    int M_42D490();
    void UpdateAllPlayers_42F0E0();
};
#define COMM_5BB930 ((T5BB930Comm*)g_comm_handler_664520)
typedef void (__cdecl *Log5BB930a)(int h, int lvl, char* fmt);
typedef void (__cdecl *Log5BB930b)(int h, int lvl, char* fmt, char* a);
typedef void (__cdecl *Log5BB930c)(int h, int lvl, char* fmt, int a, int b, int c);
#endif

// 0x5BBD40 — slot +0x11C override: comm/session notification ids. In mode 3
// (lobby) a lost-connection id tears down the wait/status screens and shows a
// message box (0x25C9 / 0x25F6); in game modes 4/5/6 it routes chat, sync and
// player-drop notifications to the +0x149C game screen.
#ifndef MATCHED_NATIVE
typedef int (__cdecl *Fn5BBD40Sprintf)(char* dst, char* fmt, char* a);
typedef void (__cdecl *Fn5BBD40Log)(int h, char* fmt, char* a);
#include "types/game/C_global_664524.h"
#include "gfx/C_vt6203EC.hpp"
#pragma intrinsic(strcpy)
#define GAME_5BBD40 ((C_global_664524*)screen_game_149c)

#pragma function(strcpy)
#endif // !MATCHED_NATIVE (reopened below)

// ---- 0x5BD400-0x5BD510: trig-table init on the 0x75FF58 object (formerly
// sim/free_sim.cpp); natively built.
#include <math.h>

// 0x5BD510 — forward through the global object at 0x75FF58.
extern char g_75FF58;

#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)

#undef GAME_5BBD40
#endif // !MATCHED_NATIVE

#undef U_5B5AB0
#undef V4_5B5D00
#undef PL_5B5D00
#undef SCR_5B5D00
#undef COMM_5B5D00
#undef LOG_5B5D00
#undef DRAW_5BC550
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef PANELS_5B1560
#undef SND_5B1EB0
#undef PANELS_5B4590
#undef VIEW_5B4590
#undef PANELS_5B4B10
#undef PANELS_5B50D0
#undef PANELREM_5B50D0
#undef SLOTS_5B88C0
#undef WORLD_5B88C0
#undef GAME_5B9430
#undef WORLD_5B9430
#undef CFG_5B9DF0
#undef CHAT_5B9DF0
#undef COMM_5BB930
#undef GAME_5BBD40
#pragma function(memset)
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C85D0)
C_TribeWorld_5C85D0* C_TribeWorld_5C85D0::Init_5C85D0()
{
    Init_5E28B0();
    b_216 = 0xff;
    vt_00 = (void*)0x62c9cc;
    f_1f8 = 0;
    f_1fc = 0;
    f_1f4 = 0;
    f_29c = 0;
    f_200 = 0;
    f_204 = 0;
    f_208 = 0;
    b_20c = 0;
    f_210 = 0;
    b_214 = 0;
    b_215 = 0;
    f_2a4 = 0;
    f_08 = 0;
    f_218 = g_62c984;
    f_21c = g_62c98c;
    f_220 = g_62c990;
    f_224 = g_62c988;
    f_228 = g_62c9bc;
    f_22c = g_62c9c0;
    f_230 = g_62c9c4;
    f_234 = g_62c9c8;
    f_25c = 2000;
    f_260 = 2000;
    f_264 = 2000;
    f_268 = 2000;
    f_238[0] = 0;
    f_238[1] = 0;
    f_238[2] = 0;
    f_238[3] = 0;
    f_238[4] = 0;
    f_238[5] = 0;
    f_238[6] = 0;
    f_238[7] = 0;
    f_238[8] = 0;
    f_26c = 0x19;
    f_270 = 3;
    f_274 = 6;
    f_278 = 300;
    f_27c = 600;
    f_280 = 3;
    f_284 = 6;
    b_288 = 0;
    b_289 = 0;
    b_294 = 0;
    b_295 = 0;
    b_28a = 0;
    for (int i = 0; i < 9; i++)
        a_28b[i] = 1;
    f_2a0 = 0;
    f_298 = 0;
    return this;
}
#endif

MATCH_FUNC(0x5C8770)
TRIBE_World* TRIBE_World::D_5C8770(int flags)
{
    ((Td5c8790*)this)->Other_5c8790();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5C8790)
C_TribeWorld_5C8790::~C_TribeWorld_5C8790()
{
#ifndef MATCHED_NATIVE
    TRIBE_World* w = (TRIBE_World*)this;
    if (w->script_1f8) {
        delete w->script_1f8;
        w->script_1f8 = 0;
    }
    if (w->script_1fc) {
        delete w->script_1fc;
        w->script_1fc = 0;
    }
    if (w->obj_1f4) {
        delete w->obj_1f4;
        w->obj_1f4 = 0;
    }
    if (w->obj_298) {
        delete w->obj_298;
        w->obj_298 = 0;
    }
    if (w->obj_29c) {
        delete w->obj_29c;
        w->obj_29c = 0;
    }
    if (w->obj_2a0) {
        delete w->obj_2a0;
        w->obj_2a0 = 0;
    }
#endif
}

// 0x5C88A0 — slot +0xB0: AI log header (date, players, scenario name or
// map size / type / victory strings).
MATCH_FUNC(0x5C88A0)
void TRIBE_World::WriteStatus_5C88A0(void* f, int full)
{
#ifndef MATCHED_NATIVE
    char buf[256];
    long t;
    if (f && full == 1) {
        fprintf_5FD58E(f, "\n\n\n*****************************************************\n");
        time_5FD3A5(&t);
        fprintf_5FD58E(f, "AI Log file for Game Started %s", asctime_5FD16F(localtime_5FD245(&t)));
        fprintf_5FD58E(f, "Number Players:          %d\n", player_count_48 - 1);
        char* scen = ((TTribe6CView*)obj_6c)->scenario_1050;
        if (scen && strlen(scen)) {
            fprintf_5FD58E(f, "Scenario:                %s\n", scen);
            return;
        }
        g_game_6645c4->GetString_41C920(g_game_6645c4->Get_5BAD70() + 0x2973, buf, 0x100);
        fprintf_5FD58E(f, "Map Size:                %s\n", buf);
        g_game_6645c4->GetString_41C920(g_game_6645c4->Get_5BAEA0() + 0x296a, buf, 0x100);
        fprintf_5FD58E(f, "Map Type:                %s\n", buf);
        g_game_6645c4->GetString_41C920(g_game_6645c4->Get_5BAF50() + 0x28a6, buf, 0x100);
        fprintf_5FD58E(f, "Victory Condition:       %s\n", buf);
    }
#endif
}

// 0x5C8A00 — slot +0x20: flag 1 entries are tribe entries (0x59B830);
// the rest go to the base 0x5E3740.
MATCH_FUNC(0x5C8A00)
void TRIBE_World::LoadEntry_5C8A00(short id, short flag, void* src)
{
#ifndef MATCHED_NATIVE
    switch (flag)
    {
    case 1:
        entries_54[id] = new TTribeEntry(src);
        return;
    }
    RGE_Game_World::LoadEntry_5E3740(id, flag, src);
#endif
}

// 0x5C8A90 — slot +0x28: the map (0x599570), then its 0x480AD0.
MATCH_FUNC(0x5C8A90)
void TRIBE_World::LoadMap_5C8A90(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9)
{
#ifndef MATCHED_NATIVE
    map_34 = (RGE_Map*)new TTribeMap(a1, a2, a3, a4, a5, a6, a7, a8);
    ((TTribeMap*)map_34)->LoadTerrainObjects_480AD0(a9);
#endif
}

MATCH_FUNC(0x5C8B30)
void TRIBE_World::New29C_5C8B30(int a1)
{
#ifndef MATCHED_NATIVE
    obj_29c = (T5C8FF0Obj29C*)new T5C8B30Obj(a1);
#endif
}

// 0x5C8B90 — slot +0x00: init from a text file: base 0x5E3C00, the +0x1F4
// object by name, the tribe defaults, seven ints, then tr_tree.txt.
MATCH_FUNC(0x5C8B90)
char TRIBE_World::Init_5C8B90(void* f)
{
#ifndef MATCHED_NATIVE
    char name[24];
    RGE_Game_World::Init_5E3C00(f);
    fscanf_5FE1FC(f, "%s ", name);
    obj_1f4 = new T5C8FF0Obj(name);
    field_200 = 0;
    field_204 = 0;
    field_208 = 0;
    field_20c = 0;
    field_210 = 0;
    field_214 = 0;
    field_215 = 0;
    rate_218[0] = g_62c984;
    rate_218[1] = g_62c98c;
    rate_218[2] = g_62c990;
    rate_218[3] = g_62c988;
    rate_218[4] = g_62c9bc;
    rate_218[5] = g_62c9c0;
    rate_218[6] = g_62c9c4;
    rate_218[7] = g_62c9c8;
    field_25c[0] = 2000;
    field_25c[1] = 2000;
    field_25c[2] = 2000;
    field_25c[3] = 2000;
    field_238[0] = 0;
    field_238[1] = 0;
    field_238[2] = 0;
    field_238[3] = 0;
    field_238[4] = 0;
    field_238[5] = 0;
    field_238[6] = 0;
    field_238[7] = 0;
    field_238[8] = 0;
    fscanf_5FE1FC(f, "%d %d %d %d %d %d %d", &file_26c[0], &file_26c[1], &file_26c[2],
                  &file_26c[3], &file_26c[4], &file_26c[5], &file_26c[6]);
    LoadTree_5C8B30("tr_tree.txt");
#endif
    return 1;
}

// 0x5C8D40 — slot +0x30: entries with flag 1 are tribe entries (0x59B870,
// then their slot +0x04 load with the sprite and sound tables); the rest go
// to the base loader 0x5E3DE0. (Switch on the unsigned byte gives the
// and 0xff / dec test.)
MATCH_FUNC(0x5C8D40)
char TRIBE_World::LoadEntry_5C8D40(int fd, short id, char flag)
{
    switch ((unsigned char)flag)
    {
    case 1:
        entries_54[id] = new TTribeEntry(fd);
        entries_54[id]->Load_004(fd, sprites_44, sounds_3c);
        return 1;
    }
    return RGE_Game_World::LoadEntry_030(fd, id, flag);
}

// 0x5C8E00 — slot +0x4C: the map (0x599220) over the sound table.
MATCH_FUNC(0x5C8E00)
void TRIBE_World::LoadMap_5C8E00(int fd, int a2)
{
#ifndef MATCHED_NATIVE
    map_34 = (RGE_Map*)new TTribeMap(fd, sounds_3c, 1);
#endif
}

// 0x5C8E70 — slot +0x58: the 0x25C4-byte sim object (0x58AA50).
MATCH_FUNC(0x5C8E70)
void TRIBE_World::LoadSim_5C8E70(int fd, int a2)
{
#ifndef MATCHED_NATIVE
    sim_68 = (C_cluster_43D450*)new TTribeSim(this, a2);
#endif
}

// 0x5C8ED0 — slot +0x110: the +0x6C object (0x5C0BB0).
MATCH_FUNC(0x5C8ED0)
void TRIBE_World::Load6C_5C8ED0(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    obj_6c = (T5E5CF0Obj6C*)new TTribe6C(a1, a2);
#endif
}

// 0x5C8F30 — slot +0x10C: the +0x6C object (0x5C0AA0).
MATCH_FUNC(0x5C8F30)
void TRIBE_World::Load6C_5C8F30(int fd)
{
#ifndef MATCHED_NATIVE
    obj_6c = (T5E5CF0Obj6C*)new TTribe6C(fd);
#endif
}

// 0x5C8F90 — slot +0x50: the +0x58 object (0x595A90).
MATCH_FUNC(0x5C8F90)
void TRIBE_World::Load58_5C8F90(int fd)
{
#ifndef MATCHED_NATIVE
    tech_58 = (int)new TTribe58(fd);
#endif
}

// 0x5C8FF0 — slot +0x5C: base load 0x5E43F0, the +0x1F4 object, seven
// dwords from the file, the +0x29C object, then the tribe defaults.
// The 9-byte flag fill is a plain loop after the +0x28A store: with `this`
// dead, VC6 builds its pointer as lea eax,[esi+0x28B] and the three stores
// sink into the epilogue (memset kept an alias edge to the later stores).
MATCH_FUNC(0x5C8FF0)
void TRIBE_World::Load_5C8FF0(int fd, int a2, int a3)
{
#ifndef MATCHED_NATIVE
    RGE_Game_World::Load_05c(fd, a2, a3);
    obj_1f4 = new T5C8FF0Obj(fd, this);
    sub_4BE980(fd, &file_26c[0], 4);
    sub_4BE980(fd, &file_26c[1], 4);
    sub_4BE980(fd, &file_26c[2], 4);
    sub_4BE980(fd, &file_26c[3], 4);
    sub_4BE980(fd, &file_26c[4], 4);
    sub_4BE980(fd, &file_26c[5], 4);
    sub_4BE980(fd, &file_26c[6], 4);
    field_238[8] = 0;
    obj_29c = new T5C8FF0Obj29C(fd, 0);
    field_200 = 0;
    field_204 = 0;
    field_208 = 0;
    field_20c = 0;
    field_210 = 0;
    field_214 = 0;
    field_215 = 0;
    rate_218[0] = g_62c984;
    rate_218[1] = g_62c98c;
    rate_218[2] = g_62c990;
    rate_218[3] = g_62c988;
    rate_218[4] = g_62c9bc;
    rate_218[5] = g_62c9c0;
    rate_218[6] = g_62c9c4;
    rate_218[7] = g_62c9c8;
    field_25c[0] = 2000;
    field_25c[1] = 2000;
    field_25c[2] = 2000;
    field_25c[3] = 2000;
    field_238[0] = 0;
    field_238[1] = 0;
    field_238[2] = 0;
    field_238[3] = 0;
    field_238[4] = 0;
    field_238[5] = 0;
    field_238[6] = 0;
    field_238[7] = 0;
    field_288 = 0;
    field_289 = 0;
    field_294 = 0;
    field_295 = 0;
    field_28a = 0;
    for (int k = 0; k < 9; k++)
        flags_28b[k] = 1;
#endif
}

// 0x5C9210 — slot +0xC4: forwards to the base load 0x5E4520.
MATCH_FUNC(0x5C9210)
char TRIBE_World::Load_5C9210(char* dir, void* a, void* b)
{
    return RGE_Game_World::Load_0c4(dir, a, b);
}

// 0x5C9230 — slot +0xF8: save: base 0x5E7060, the +0x1F4 object, the seven
// file dwords, then the +0x29C object.
MATCH_FUNC(0x5C9230)
void TRIBE_World::Save_5C9230(int fd)
{
#ifndef MATCHED_NATIVE
    RGE_Game_World::Save_5E7060(fd);
    obj_1f4->Save_58FB0F(fd);
    sub_4BEBD0(fd, &file_26c[0], 4);
    sub_4BEBD0(fd, &file_26c[1], 4);
    sub_4BEBD0(fd, &file_26c[2], 4);
    sub_4BEBD0(fd, &file_26c[3], 4);
    sub_4BEBD0(fd, &file_26c[4], 4);
    sub_4BEBD0(fd, &file_26c[5], 4);
    sub_4BEBD0(fd, &file_26c[6], 4);
    obj_29c->Save_593590(fd);
#endif
}

MATCH_FUNC(0x5C92D0)
void TRIBE_World::Save_5C92D0(int fd, int a2)
{
#ifndef MATCHED_NATIVE
    int has = 0;
    int v1;
    int v2;
    int v3;
    int v4;
    char b;
    if (script_1f8)
        has = 1;
    sub_4BEBD0(fd, &has, 4);
    if (has) {
        ((T5C92D0Script*)script_1f8)->Save_40EB90(fd);
        ((T5C92D0Script2*)script_1fc)->Save_55A460(fd);
    }
    RGE_Game_World::Save_5E6A70(fd, a2);
    sub_4BEBD0(fd, &field_200, 4);
    sub_4BEBD0(fd, &field_204, 4);
    sub_4BEBD0(fd, &field_208, 4);
    sub_4BEBD0(fd, &field_20c, 1);
    sub_4BEBD0(fd, &field_210, 4);
    sub_4BEBD0(fd, &field_214, 1);
    sub_4BEBD0(fd, &field_215, 1);
    sub_4BEBD0(fd, &field_216, 1);
    sub_4BEBD0(fd, &rate_218[0], 4);
    sub_4BEBD0(fd, &rate_218[1], 4);
    sub_4BEBD0(fd, &rate_218[2], 4);
    sub_4BEBD0(fd, &rate_218[3], 4);
    sub_4BEBD0(fd, &rate_218[4], 4);
    sub_4BEBD0(fd, &rate_218[5], 4);
    sub_4BEBD0(fd, &rate_218[6], 4);
    sub_4BEBD0(fd, &rate_218[7], 4);
    sub_4BEBD0(fd, &field_238[0], 4);
    sub_4BEBD0(fd, &field_238[1], 4);
    sub_4BEBD0(fd, &field_238[2], 4);
    sub_4BEBD0(fd, &field_238[3], 4);
    sub_4BEBD0(fd, &field_238[4], 4);
    sub_4BEBD0(fd, &field_238[5], 4);
    sub_4BEBD0(fd, &field_238[6], 4);
    sub_4BEBD0(fd, &field_238[7], 4);
    sub_4BEBD0(fd, &field_238[8], 4);
    sub_4BEBD0(fd, &field_25c[0], 4);
    sub_4BEBD0(fd, &field_25c[1], 4);
    sub_4BEBD0(fd, &field_25c[2], 4);
    sub_4BEBD0(fd, &field_25c[3], 4);
    b = g_game_6645c4->Get_5BB140();
    sub_4BEBD0(fd, &b, 1);
    b = g_game_6645c4->Get_5BB150();
    sub_4BEBD0(fd, &b, 1);
    sub_4BEBD0(fd, &field_288, 1);
    sub_4BEBD0(fd, &field_289, 1);
    sub_4BEBD0(fd, &field_294, 1);
    sub_4BEBD0(fd, &field_295, 1);
    ((T5C92D0Obj298*)obj_298)->Save_5BFF00(fd);
    for (int i = 0; i < 9; i++)
        sub_4BEBD0(fd, &flags_28b[i], 1);
    v1 = g_game_6645c4->Get_5BAD50();
    sub_4BEBD0(fd, &v1, 4);
    v2 = g_game_6645c4->Get9B1_421830();
    sub_4BEBD0(fd, &v2, 4);
    v3 = g_game_6645c4->Get_5BAD70();
    sub_4BEBD0(fd, &v3, 4);
    v4 = g_game_6645c4->Get_5BB160();
    sub_4BEBD0(fd, &v4, 4);
#endif
}

// 0x5C9620 — slot +0x38: load a player: types 1 and 3 are 0x59BC60
// players, 2 is GAIA (0x5A40D0), the rest go to the base 0x5E4830; then
// the player's slot +0x70 load.
MATCH_FUNC(0x5C9620)
void TRIBE_World::LoadPlayer_5C9620(int fd, char type, short id)
{
#ifndef MATCHED_NATIVE
    switch ((unsigned char)type)
    {
    case 1:
    case 3:
        players_4c[id] = (RGE_Player*)new TTribePlayer(fd, this, id);
        break;
    case 2:
        players_4c[id] = (RGE_Player*)new TGaiaPlayer(fd, this, id);
        break;
    default:
        RGE_Game_World::LoadPlayer_5E4830(fd, type, id);
        return;
    }
    players_4c[id]->LoadObjs_4AB9A0(fd);
#endif
}

// 0x5C9710 — slot +0x60: player 0 is GAIA (0x5A4350 over entry 0).
MATCH_FUNC(0x5C9710)
void TRIBE_World::InitGaia_5C9710()
{
#ifndef MATCHED_NATIVE
    players_4c[0] = (RGE_Player*)new TGaiaPlayer(this, entries_54[0], 0, "GAIA", 0);
#endif
}

MATCH_FUNC(0x5C9790)
char TRIBE_World::InitGaia_5C9790()
{
#ifndef MATCHED_NATIVE
    RGE_Game_World::InitGaia_5E51F0();
    if (!obj_6c)
        return 0;
    if (!players_4c[0])
        return 0;
    int civ = ((T5C9790Civ*)obj_6c)->M_5C1A40(8);
    if (civ < 0)
        return 1;
    T5C9790Entry* e = (T5C9790Entry*)entries_54[((T5C9790Civ*)obj_6c)->M_4CEDA0(8)];
    T5C9790Player* gaia = (T5C9790Player*)players_4c[0];
    gaia->b_a1 = e->b_28;
    int n = e->count_18;
    for (int i = 0; i < n; i++) {
        T5C9790Type* t = e->types_1c[i];
        if (!t)
            continue;
        if (!gaia->types_74[i]) {
            gaia->types_74[i] = t->Clone_020();
        } else {
            T5C9790List* l = gaia->list_78;
            if (l) {
                T5C9790Obj** it = l->items_4;
                for (int k = l->count_8; k > 0; k--, it++) {
                    if ((*it)->type_08->id_10 == i)
                        (*it)->SetType_060(t);
                }
            }
            char b = t->b_56;
            short s = t->s_14;
            gaia->types_74[i]->Copy_004(t);
            t->b_56 = b;
            t->s_14 = s;
        }
    }
    switch (civ) {
    case 1: ((T5C9790Player*)players_4c[0])->Age_59FB00(0x19); return 1;
    case 2: ((T5C9790Player*)players_4c[0])->Age_59FB00(0x17); return 1;
    case 3: ((T5C9790Player*)players_4c[0])->Age_59FB00(0x18); return 1;
    case 4: ((T5C9790Player*)players_4c[0])->Age_59FB00(0x27); return 1;
    }
#endif
    return 1;
}

// 0x5C9900 — slot +0x68: players 1.. from the setup block; human (0) and
// computer (4) players are 0x59C600 objects, the first computer player in a
// scripted game creates the world scripts (0x5C9A50) first.
MATCH_FUNC(0x5C9900)
void TRIBE_World::InitPlayers_5C9900(TWorldPlayerSetup* setup)
{
#ifndef MATCHED_NATIVE
    int scripts = 0;
    for (int i = 1; i < player_count_48; i++) {
        switch (setup->types[i - 1]) {
        case 0:
            players_4c[i] = (RGE_Player*)new TTribePlayer(this, entries_54[setup->civs[i - 1]], i,
                setup->names[i - 1], setup->civs[i - 1], 0, 1, 0, 0, 0);
            break;
        case 4:
            if (!g_64d4c0) {
                players_4c[i] = (RGE_Player*)new TTribePlayer(this, entries_54[setup->civs[i - 1]], i,
                    setup->names[i - 1], setup->civs[i - 1], 0, 1, 0, 0, 0);
            } else {
                if (!scripts && ((TTribeSimView*)sim_68)->obj_25c0->IsHost_42D490()) {
                    scripts = 1;
                    InitScripts_5C9A50();
                }
                players_4c[i] = (RGE_Player*)new TTribePlayer(this, entries_54[setup->civs[i - 1]], i,
                    setup->names[i - 1], setup->civs[i - 1], 1, 1, 0, 0, 0);
            }
            break;
        }
    }
#endif
}

MATCH_FUNC(0x5C9A50)
void TRIBE_World::InitScripts_5C9A50()
{
#ifndef MATCHED_NATIVE
    script_1f8 = new T40E8D0(0x9c4, 0x6e, 0x64, 8);
    script_1fc = new T55A110(this, script_1f8);
    sub_5575D0(this, script_1f8);
    sub_54F640(this, script_1f8);
    script_1f8->M_40E2B0();
#endif
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C9B20)
void TRIBE_World::Checksum_5C9B20(char* name)
{
    void* f = fopen_5FCE01(name, "rb");
    if (f) {
        unsigned sum = 0;
        unsigned v = 0;
        while (fread_5FFD23(&v, 4, 1, f) > 0)
            sum ^= v;
        fclose_5FCD00(f);
        field_8 ^= sum;
    }
}
#endif

#define CV_I32(o) (*(int*)((char*)this + (o)))
#define CV_U16(o) (*(unsigned short*)((char*)this + (o)))
#define CV_U8(o) (*(unsigned char*)((char*)this + (o)))
#define CV_PTR(o) (*(char**)((char*)this + (o)))
#ifdef MATCHED_NATIVE
#define CV_CFG() ((char*)cv_config_ptr)
#endif
#ifndef MATCHED_NATIVE
#define CV_CFG() (*(char**)((char*)this + 0x24))
#endif
#ifdef MATCHED_NATIVE
#define CV_REGCTX() ((TRegistry*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (this->registry_1D4)
#endif
#ifndef MATCHED_NATIVE
#define COMM_5BB930 ((T5BB930Comm*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#define GAME_5BBD40 ((C_global_664524*)screen_game_149c)
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
// 0x5C9B90 — scene helper: register 27 animation-name records through the
// cdecl 0x4BE650(name, id, tag) writer. VC6 batches the three-argument pops
// across groups of six calls (0x48) and the final three (0x24).
MATCH_FUNC(0x5C9B90)
void T5BB_Scene::RegisterAnims_5C9B90()
{
    sub_4BE650(0x62696e61, 0xea61, g_str_data_load_ai_petersen_rules_65E1B4);
    sub_4BE650(0x62696e61, 0xea62, g_str_data_load_petersen_deathmatc_65E190);
    sub_4BE650(0x62696e61, 0xea63, g_str_data_load_petersen_upgrades_65E170);
    sub_4BE650(0x62696e61, 0xea64, g_str_data_load_petersen_fishboat_65E150);
    sub_4BE650(0x62696e61, 0xea65, g_str_data_load_petersen_dip_liar_65E130);
    sub_4BE650(0x62696e61, 0xea66, g_str_data_load_petersen_warboat_p_65E110);
    sub_4BE650(0x62696e61, 0xea67, g_str_data_load_petersen_supplemen_65E0EC);
    sub_4BE650(0x62696e61, 0xea68, g_str_data_load_petersen_difficult_65E0C4);
    sub_4BE650(0x62696e61, 0xea69, g_str_data_load_petersen_full_tech_65E0A0);
    sub_4BE650(0x62696e61, 0xea6a, g_str_data_load_petersen_map_loads_65E07C);
    sub_4BE650(0x62696e61, 0xea6b, g_str_data_load_petersen_civ_loads_65E058);
    sub_4BE650(0x62696e61, 0xea6c, g_str_data_load_petersen_tower_per_65E038);
    sub_4BE650(0x62696e61, 0xea6d, g_str_data_load_petersen_diplomacy_65E014);
    sub_4BE650(0x62696e61, 0xea6e, g_str_data_load_petersen_castle_pe_65DFF4);
    sub_4BE650(0x62696e61, 0xea6f, g_str_data_load_petersen_resign_pe_65DFD4);
    sub_4BE650(0x62696e61, 0xea70, g_str_data_load_petersen_wonder_pe_65DFB4);
    sub_4BE650(0x62696e61, 0xea71, g_str_data_load_petersen_market_pe_65DF94);
    sub_4BE650(0x62696e61, 0xea72, g_str_data_load_petersen_dip_boome_65DF70);
    sub_4BE650(0x62696e61, 0xea73, g_str_data_load_petersen_gather_pe_65DF50);
    sub_4BE650(0x62696e61, 0xea74, g_str_data_load_petersen_dip_feede_65DF2C);
    sub_4BE650(0x62696e61, 0xea75, g_str_data_load_petersen_groups_pe_65DF0C);
    sub_4BE650(0x62696e61, 0xea76, g_str_data_load_petersen_dip_insul_65DEE8);
    sub_4BE650(0x62696e61, 0xea77, g_str_data_load_petersen_dip_bully_65DEC4);
    sub_4BE650(0x62696e61, 0xea78, g_str_data_load_petersen_warboat_i_65DE9C);
    sub_4BE650(0x62696e61, 0xea79, g_str_data_load_petersen_rush_per_65DE80);
    sub_4BE650(0x62696e61, 0xea7a, g_str_data_load_randomgame_per_65DE64);
    sub_4BE650(0x62696e61, 0xea7b, g_str_data_load_petersen_constants_65DE40);
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef COMM_5BB930
#undef GAME_5BBD40
#pragma function(memset)

#define CV_I32(o) (*(int*)((char*)this + (o)))
#define CV_U16(o) (*(unsigned short*)((char*)this + (o)))
#define CV_U8(o) (*(unsigned char*)((char*)this + (o)))
#define CV_PTR(o) (*(char**)((char*)this + (o)))
#ifdef MATCHED_NATIVE
#define CV_CFG() ((char*)cv_config_ptr)
#endif
#ifndef MATCHED_NATIVE
#define CV_CFG() (*(char**)((char*)this + 0x24))
#endif
#ifdef MATCHED_NATIVE
#define CV_REGCTX() ((TRegistry*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (this->registry_1D4)
#endif
#ifndef MATCHED_NATIVE
#define COMM_5BB930 ((T5BB930Comm*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#define GAME_5BBD40 ((C_global_664524*)screen_game_149c)
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
// 0x5C9DC0 — scene 0x41C hook helper: reset the 0x556D50 dynamic state, run
// RegisterAnims_5C9B90 (0x5C9B90), then for players 1..count_48 call the 0x48F970
// presence getter and, when it answers nonzero, M_5A19A0 (+0x1068 refresh).
MATCH_FUNC(0x5C9DC0)
void T5BB_Scene::ResetScripts_5C9DC0()
{
    sub_556D50(0, 0, 0);
    RegisterAnims_5C9B90();
    for (int i = 1; i < count_48; i++)
    {
        if (players_4c[i]->Get_48F970() != 0)
            players_4c[i]->M_5A19A0();
    }
}
#pragma function(strcpy)
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef COMM_5BB930
#undef GAME_5BBD40
#pragma function(memset)
#pragma intrinsic(strcpy)

MATCH_FUNC(0x5C9E10)
void TRIBE_World::ClearFootprint_5C9E10(short player, short type, float x, float y, char force)
{
#ifndef MATCHED_NATIVE
    T5C9E10Type* t = ((T5C9E10Player**)players_4c)[player]->types_74[type];
    if (!t)
        return;
    float rx = t->rx_34;
    float ry = t->ry_38;
    if (rx <= 0.0f && ry <= 0.0f)
        return;
    short x0 = (short)(x - 4.0f);
    short y0 = (short)(y - 4.0f);
    short x1 = (short)(x + 4.0f);
    short y1 = (short)(y + 4.0f);
    if (x0 < 0)
        x0 = 0;
    if (x1 >= map_34->width)
        x1 = map_34->width - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= map_34->height)
        y1 = map_34->height - 1;
    for (short yy = y0; yy <= y1; yy++) {
        T5C9E10Tile* tile = &((T5C9E10Map*)map_34)->rows[yy][x0];
        for (short xx = x0; xx <= x1; xx++, tile++) {
            for (int i = 0; i < tile->count_0d; i++) {
                T5C9E10Obj* o = tile->items_14[i];
                T5C9E10Type* ot = o->type_08;
                if (ot->id_10 == type)
                    continue;
                if (!ot->flag_53) {
                    if ((t->cls_16 == 0x27 || t->cls_16 == 0x34) && ot->cls_16 == 0x1b) {
                    } else {
                        if (ot->cls_16 != 0xf)
                            continue;
                        if (o->hp_30 > 1.0f)
                            continue;
                    }
                }
                float orx = ot->rx_34;
                float ory = ot->ry_38;
                float dx = o->x_38 - x;
                float dy = o->y_3c - y;
                if (dy < 0.0f)
                    dy = -dy;
                if (dx < 0.0f)
                    dx = -dx;
                if (dx < orx + rx && ory + ry > dy) {
                    if (!force && g_game_6645c4->gameMode_1D8 != 7)
                        o->Remove_070();
                    else {
                        ((T5C9E10Map*)map_34)->RemoveAt_482670(tile, i);
                        i--;
                    }
                }
            }
        }
    }
#endif
}

// 0x5CA090 — slot +0x74: add player `id` (0x59C600 over the civ entry);
// type 4 is a computer player.
MATCH_FUNC(0x5CA090)
void TRIBE_World::AddPlayer_5CA090(short id, char civ, char type, int a4, char* name)
{
#ifndef MATCHED_NATIVE
    if (type == 0)
        players_4c[id] = (RGE_Player*)new TTribePlayer(this, entries_54[(unsigned char)civ], id,
            name, civ, 0, 1, 0, 0, 0);
    else if (type == 4)
        players_4c[id] = (RGE_Player*)new TTribePlayer(this, entries_54[(unsigned char)civ], id,
            name, civ, 1, 1, 0, 0, 0);
    else
        players_4c[id] = (RGE_Player*)new TTribePlayer(this, entries_54[(unsigned char)civ], id,
            name, civ, 0, 1, 0, 0, 0);
#endif
}

// 0x5CA1C0 — slot +0xCC: free the world scripts, base shutdown 0x5E4660,
// then the +0x298 object (dtor 0x5BFE70).
MATCH_FUNC(0x5CA1C0)
void TRIBE_World::Shutdown_5CA1C0()
{
#ifndef MATCHED_NATIVE
    if (script_1f8) {
        delete script_1f8;
        script_1f8 = 0;
    }
    if (script_1fc) {
        delete script_1fc;
        script_1fc = 0;
    }
    RGE_Game_World::Shutdown_0cc();
    if (obj_298) {
        delete obj_298;
        obj_298 = 0;
    }
#endif
}

MATCH_FUNC(0x5CA230)
char TRIBE_World::LoadGame_5CA230(int fd, int full)
{
#ifndef MATCHED_NATIVE
    int has;
    int i;
    if (obj_2a0) {
        delete obj_2a0;
        obj_2a0 = 0;
    }
    obj_2a0 = (T5CA7E0Obj2A0*)new T5CA230Obj2A0();
    for (i = 0; i < 9; i++)
        g_game_6645c4->Clear_422240(i);
    sub_4BE980(fd, &has, 4);
    if (has) {
        script_1f8 = (T40E8D0*)new T5CA230Script(fd);
        script_1fc = (T55A110*)new T5CA230Script2(fd, this, script_1f8);
        sub_5575D0(this, script_1f8);
        sub_54F640(this, script_1f8);
        script_1f8->M_40E2B0();
        sub_556D50(1, 0, 0);
    }
    if (!RGE_Game_World::LoadGame_5E48C0(fd, full))
        return 0;
    sub_4BE980(fd, &field_200, 4);
    sub_4BE980(fd, &field_204, 4);
    sub_4BE980(fd, &field_208, 4);
    sub_4BE980(fd, &field_20c, 1);
    sub_4BE980(fd, &field_210, 4);
    sub_4BE980(fd, &field_214, 1);
    sub_4BE980(fd, &field_215, 1);
    sub_4BE980(fd, &field_216, 1);
    sub_4BE980(fd, &rate_218[0], 4);
    sub_4BE980(fd, &rate_218[1], 4);
    sub_4BE980(fd, &rate_218[2], 4);
    sub_4BE980(fd, &rate_218[3], 4);
    sub_4BE980(fd, &rate_218[4], 4);
    sub_4BE980(fd, &rate_218[5], 4);
    sub_4BE980(fd, &rate_218[6], 4);
    sub_4BE980(fd, &rate_218[7], 4);
    sub_4BE980(fd, &field_238[0], 4);
    sub_4BE980(fd, &field_238[1], 4);
    sub_4BE980(fd, &field_238[2], 4);
    sub_4BE980(fd, &field_238[3], 4);
    sub_4BE980(fd, &field_238[4], 4);
    sub_4BE980(fd, &field_238[5], 4);
    sub_4BE980(fd, &field_238[6], 4);
    sub_4BE980(fd, &field_238[7], 4);
    sub_4BE980(fd, &field_238[8], 4);
    sub_4BE980(fd, &field_25c[0], 4);
    sub_4BE980(fd, &field_25c[1], 4);
    sub_4BE980(fd, &field_25c[2], 4);
    sub_4BE980(fd, &field_25c[3], 4);
    if (g_6611fc >= 10.52f) {
        int v;
        sub_4BE980(fd, &v, 1);
        g_game_6645c4->SetByte_5BB1E0(v);
        sub_4BE980(fd, &v, 1);
        g_game_6645c4->SetByte_5BB1F0(v);
    }
    if (g_6611fc >= 11.23f) {
        sub_4BE980(fd, &field_288, 1);
        sub_4BE980(fd, &field_289, 1);
    } else {
        field_288 = 0;
        field_289 = 0;
    }
    if (g_6611fc >= 11.31f) {
        sub_4BE980(fd, &field_294, 1);
        sub_4BE980(fd, &field_295, 1);
    } else {
        field_294 = 0;
        field_295 = 0;
    }
    if (obj_298)
        delete obj_298;
    obj_298 = (TWorld298*)new T5CA230Obj298(fd, this);
    if (g_6611fc >= 11.28f) {
        for (i = 0; i < 9; i++)
            sub_4BE980(fd, &flags_28b[i], 1);
    } else {
        for (i = 0; i < 9; i++)
            flags_28b[i] = 1;
    }
    if (g_6611fc >= 11.46f) {
        int v;
        int w;
        sub_4BE980(fd, &v, 4);
        g_game_6645c4->SetInt_5BAD60(v);
        sub_4BE980(fd, &w, 4);
        ((T5CA230App*)g_game_6645c4)->Set9B1_421B70(w);
    } else {
        g_game_6645c4->SetInt_5BAD60(map_34->all_visible_8ecd);
        ((T5CA230App*)g_game_6645c4)->Set9B1_421B70(map_34->no_fog_8ece);
    }
    if (g_6611fc >= 11.47f) {
        int v;
        sub_4BE980(fd, &v, 4);
        g_game_6645c4->M_5BAD80(v);
    }
    if (g_6611fc >= 11.5f) {
        int b;
        sub_4BE980(fd, &b, 4);
        g_game_6645c4->SetByte_5BB200(b);
    }
    ((C_cluster_4873F0*)obj_74)->Init_4873F0(((int*)players_4c[0]->masters_74)[83]);
    ((C_cluster_4873F0*)obj_74)->Init_4873F0(((int*)players_4c[0]->masters_74)[535]);
    return 1;
#endif
}

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
// big-WIP wave 2026-12-17: the reported 118 is mostly the original's in-body switch tables (decoded as junk past 0x1F85; ours are stripped): only ~10 real instructions differ (the three spots above). pickwhatif --scan: no single rr shift helps (colour-pass, not phase).
// blk-near 2026-12-18: 3 tries + cached guided_search (no improvement), best blk 36 (baseline), no drop.
// Tried reorder me decl before i/j (118), split first loop index into pm (146), use existing i as first loop index (146); guided_search 36 -> 36.
// 2026-12-21 (wave 5): an own int/char flag for the anim test instead of reusing `me`: 63/140.
WIP_FUNC(0x5CA7E0)
char TRIBE_World::NewGame_5CA7E0(int a1, int a2)
{
    char line[0x100];
    char item[0x100];
    char text[0x1000];
    char item2[0x100];
    char names[100][0x105];
    char spec[260];
    T5CA7E0Find fd;
    int vals[10];
    int i;
    int j;
    int me;
    int team;
    int grp;
    int st;
    int v;
    char ok;

    rate_218[0] = g_62c984;
    rate_218[1] = g_62c98c;
    rate_218[2] = g_62c990;
    rate_218[3] = g_62c988;
    rate_218[4] = g_62c9bc;
    rate_218[5] = g_62c9c0;
    rate_218[6] = g_62c9c4;
    rate_218[7] = g_62c9c8;
    field_238[0] = 0;
    field_238[1] = 0;
    field_238[2] = 0;
    field_238[3] = 0;
    field_238[4] = 0;
    field_238[5] = 0;
    field_238[6] = 0;
    field_238[7] = 0;
    field_238[8] = 0;
    field_25c[0] = 2000;
    field_25c[1] = 2000;
    field_25c[2] = 2000;
    field_25c[3] = 2000;
    if (obj_2a0) {
        delete obj_2a0;
        obj_2a0 = 0;
    }
    obj_2a0 = (T5CA7E0Obj2A0*)new T5CA7E0Obj2A0b();
    if (g_game_6645c4->Get_5BB150())
        g_game_6645c4->Set_5BAF70(1, 1);
    field_214 = 0;
    field_215 = 0;
    field_216 = (char)0xff;
    ok = RGE_Game_World::Start_5E5450(a1, a2);

    for (me = 1; me < player_count_48; me++)
        for (j = 1; j < player_count_48; j++) {
            if (!P5CA(me)->IsAlly_1C(j))
                continue;
            P5CA(me)->SetStance_5A47A0(j, 4);
            if (!g_game_6645c4->IsZero928_421770() && !g_game_6645c4->Get9AA_4217C0())
                continue;
            if (!P5CA(j)->IsAlly_1C(me))
                continue;
            T5CA7E0Unit* u = P5CA(j)->list_78->Find_49A920(0x6d, -1.0f, -1.0f, 0, 0, 0);
            if (!u)
                u = P5CA(j)->list_78->Find_49A920(0x53, -1.0f, -1.0f, 0, 0, 0);
            if (u)
                P5CA(me)->Reveal_A4(0x14c, u->x_38, u->y_3c, u->z_40, 0);
        }

    me = ((T5CA7E0Sim*)sim_68)->comm_25c0->GetMe_42D470();
    team = g_game_6645c4->GetIndexed9C0_421A00(me - 1);
    grp = g_game_6645c4->Get_422210(me);
    for (i = 1; i < 9; i++) {
        if (i == me)
            continue;
        st = ((T5CA7E0Sim*)sim_68)->comm_25c0->PlayerState_42D580(i);
        int log = g_comm_handler_664520->log_160c;
        ((TLog5CA)sub_4378C0)(log, 6, "any_team_mate - %d, %d, %d, %d, %d", i,
            g_game_6645c4->GetIndexed9C0_421A00(i - 1), team, g_game_6645c4->Get_422210(i), grp);
        if ((st == 2 || st == 4)
            && ((team > 1 && g_game_6645c4->GetIndexed9C0_421A00(i - 1) == team)
                || g_game_6645c4->Get_422210(i) == grp))
            goto mates;
    }
    for (i = 1; i < 9; i++) {
        st = ((T5CA7E0Sim*)sim_68)->comm_25c0->PlayerState_42D580(i);
        if (st == 2 || st == 4)
            g_chat_log_664524->SetChatTo_422D50(i, 1);
    }
    goto groups_done;
mates:
    for (i = 1; i < 9; i++) {
        st = ((T5CA7E0Sim*)sim_68)->comm_25c0->PlayerState_42D580(i);
        if (st != 2 && st != 4)
            continue;
        if (g_game_6645c4->GetIndexed9C0_421A00(i - 1) != team && g_game_6645c4->Get_422210(i) != grp) {
            int log = g_comm_handler_664520->log_160c;
            ((TLog5CA)sub_4378C0)(log, 6, "setInChatGroup(%d, FALSE) - %d, %d, %d, %d, %d", i,
                g_game_6645c4->GetIndexed9C0_421A00(i - 1), team, g_game_6645c4->Get_422210(i), grp);
            g_chat_log_664524->SetChatTo_422D50(i, 0);
        } else {
            int log = g_comm_handler_664520->log_160c;
            ((TLog5CA)sub_4378C0)(log, 6, "setInChatGroup(%d, TRUE) - %d, %d, %d, %d, %d", i,
                g_game_6645c4->GetIndexed9C0_421A00(i - 1), team, g_game_6645c4->Get_422210(i), grp);
            g_chat_log_664524->SetChatTo_422D50(i, 1);
        }
    }
groups_done:
    for (i = 0; i < player_count_48; i++)
        g_game_6645c4->Clear_422240(i);

    if ((!g_game_6645c4->Get9D4_421780() && g_game_6645c4->IsZero928_421770()) || g_game_6645c4->Get_5BAF50()) {
        if (!g_game_6645c4->Get9D4_421780() && g_game_6645c4->IsZero928_421770())
            ((S4CGetBulk*)obj_6c)->M_4CE380(g_662be0);
        if (g_game_6645c4->Get_5BB150())
            g_game_6645c4->GetString_41C920(0x2676, text, 0x1000);
        else switch (g_game_6645c4->Get_5BAF50()) {
        case 0:
        case 9:
            if (g_game_6645c4->Get_5BB150())
                g_game_6645c4->GetString_41C920(0x2676, text, 0x1000);
            else
                g_game_6645c4->GetString_41C920(0x265c, text, 0x1000);
            break;
        case 1:
            if (g_game_6645c4->Get_5BB150())
                g_game_6645c4->GetString_41C920(0x2679, text, 0x1000);
            else
                g_game_6645c4->GetString_41C920(0x265f, text, 0x1000);
            break;
        case 7:
            if (g_game_6645c4->Get_5BB150())
                g_game_6645c4->GetString_41C920(0x2677, text, 0x1000);
            else
                g_game_6645c4->GetString_41C920(0x265d, text, 0x1000);
            break;
        case 8:
            if (g_game_6645c4->Get_5BB150())
                g_game_6645c4->GetString_41C920(0x2678, text, 0x1000);
            else
                g_game_6645c4->GetString_41C920(0x265e, text, 0x1000);
            break;
        }
        switch (g_game_6645c4->Get_5BAD70()) {
        case 0: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2973)); break;
        case 1: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2974)); break;
        case 2: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2975)); break;
        case 3: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2976)); break;
        case 4: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2977)); break;
        case 5: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2978)); break;
        }
        sprintf_5FCE14(item, g_game_6645c4->GetStringStatic_020(0x25da), line);
        sprintf_5FCE14(text, "%s\n%s", text, item);
        if (g_game_6645c4->IsZero928_421770()) {
            switch (g_game_6645c4->Get_5BAEA0()) {
            case 9: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a7b)); break;
            case 10: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a7c)); break;
            case 11: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a7d)); break;
            case 12: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a7e)); break;
            case 13: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a7f)); break;
            case 14: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a80)); break;
            case 15: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a81)); break;
            case 16: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a82)); break;
            case 17: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a83)); break;
            case 18: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a84)); break;
            case 19: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a85)); break;
            case 20: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a86)); break;
            case 21: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a87)); break;
            case 22: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a88)); break;
            case 23: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a89)); break;
            case 24: strcpy(line, g_game_6645c4->GetStringStatic_020(0x2a8a)); break;
            default: strcpy(line, g_game_6645c4->Get_5BAEB0()); break;
            }
            sprintf_5FCE14(item, g_game_6645c4->GetStringStatic_020(0x25b6), line);
            sprintf_5FCE14(text, "%s\n%s", text, item);
        }
        v = g_game_6645c4->Get_5BB120();
        if (!v)
            g_game_6645c4->GetString_41C920(0x10e7, line, 0x100);
        else if (v == 1)
            g_game_6645c4->GetString_41C920(0x106e, line, 0x100);
        else
            g_game_6645c4->GetString_41C920(v + 0x1067, line, 0x100);
        sprintf_5FCE14(item, g_game_6645c4->GetStringStatic_020(0x25e4), line);
        sprintf_5FCE14(text, "%s\n%s", text, item);
        v = g_game_6645c4->Get_5BB110();
        if (!v)
            g_game_6645c4->GetString_41C920(0x10e7, line, 0x100);
        else
            g_game_6645c4->GetString_41C920(v + 0x25e5, line, 0x100);
        sprintf_5FCE14(item, g_game_6645c4->GetStringStatic_020(0x25e5), line);
        sprintf_5FCE14(text, "%s\n%s", text, item);
        g_game_6645c4->Get9BE_4219E0();
        g_game_6645c4->GetString_41C920(g_game_6645c4->Get9BE_4219E0() + 0x2bd0, line, 0x100);
        g_game_6645c4->GetString_41C920(0x25e0, item, 0x100);
        sprintf_5FCE14(item2, item, line);
        sprintf_5FCE14(text, "%s\n%s", text, item2);
        if (g_game_6645c4->Get_5BB0F0())
            g_game_6645c4->GetString_41C920(0xfa4, line, 0x100);
        else
            g_game_6645c4->GetString_41C920(0xfa3, line, 0x100);
        sprintf_5FCE14(item, g_game_6645c4->GetStringStatic_020(0x25e9), line);
        sprintf_5FCE14(text, "%s\n%s", text, item);
        if (g_game_6645c4->Get_5BAD50())
            strcpy(line, g_game_6645c4->GetStringStatic_020(0xfa3));
        else
            strcpy(line, g_game_6645c4->GetStringStatic_020(0xfa4));
        sprintf_5FCE14(item, g_game_6645c4->GetStringStatic_020(0x25b8), line);
        sprintf_5FCE14(text, "%s\n%s", text, item);
        if (g_game_6645c4->Get_5BB100())
            g_game_6645c4->GetString_41C920(0xfa3, line, 0x100);
        else
            g_game_6645c4->GetString_41C920(0xfa4, line, 0x100);
        sprintf_5FCE14(item, g_game_6645c4->GetStringStatic_020(0x25ec), line);
        sprintf_5FCE14(text, "%s\n%s", text, item);
        if (g_game_6645c4->Get9AA_4217C0()) {
            if (g_game_6645c4->Get9AE_421800())
                strcpy(line, g_game_6645c4->GetStringStatic_020(0xfa3));
            else
                strcpy(line, g_game_6645c4->GetStringStatic_020(0xfa4));
            sprintf_5FCE14(item, g_game_6645c4->GetStringStatic_020(0x25bb), line);
            sprintf_5FCE14(text, "%s\n%s", text, item);
        }
        sprintf_5FCE14(item, g_game_6645c4->GetStringStatic_020(0x25f0), (int)g_game_6645c4->Get_5BB160());
        sprintf_5FCE14(text, "%s\n%s", text, item);
        ((S4CGetBulk*)obj_6c)->M_4CF700(text);
    }

    if (ok) {
        field_200 = 4;
        field_20c = 0;
        field_210 = 0;
        if ((!g_game_6645c4->Get9D4_421780() && g_game_6645c4->IsZero928_421770()) || g_game_6645c4->Get_5BAF50()) {
            O6C->Set_5C1360(0);
            O6C->SetFlag_5C1590(0);
            ((S5CSetBulk*)obj_6c)->SetInt_5C15C0(0);
            ((S5CSetBulk*)obj_6c)->SetInt_5C15D0(0);
            ((S5CSetBulk*)obj_6c)->SetInt_5C15E0(0);
            ((S5CSetBulk*)obj_6c)->SetInt_5C15F0(0);
            ((S5CSetBulk*)obj_6c)->SetInt_5C1600(0);
            v = g_game_6645c4->Get_5BAF60();
            switch (g_game_6645c4->Get_5BAF50()) {
            case 0:
            case 9:
                field_200 = 0;
                O6C->SetFlag_5C1590(1);
                break;
            case 1:
                field_200 = 1;
                O6C->SetFlag_5C1590(1);
                break;
            case 7:
                field_200 = 2;
                O6C->SetFlag_5C1590(1);
                break;
            case 8:
                field_200 = 3;
                O6C->SetFlag_5C1590(1);
                break;
            case 3:
                ((S5CSetBulk*)obj_6c)->SetInt_5C15C0(v);
                break;
            case 4:
                ((S5CSetBulk*)obj_6c)->SetInt_5C15D0(v);
                break;
            case 5:
                ((S5CSetBulk*)obj_6c)->SetInt_5C15E0(v);
                break;
            case 2:
                ((S5CSetBulk*)obj_6c)->SetInt_5C15F0(v);
                break;
            case 6:
                ((S5CSetBulk*)obj_6c)->SetInt_5C1600(v);
                break;
            }
            O6C->Refresh_5C1C30(0);
            switch (g_game_6645c4->Get_5BAF50()) {
            case 8:
                for (i = 1; i < player_count_48; i++)
                    S84(i)->AddScore_5D1510(0, v, 1);
                break;
            case 7:
                field_20c = 1;
                field_210 = (float)v;
                if (field_210 < 1000.0f)
                    field_295 = 1;
                if (field_210 < 500.0f)
                    field_294 = 1;
                break;
            }
        } else if (g_game_6645c4->Get9D4_421780() || g_game_6645c4->Get928_421760()) {
            switch (((S5CGetBulk*)obj_6c)->Get_5C13C0()) {
            case 0:
                field_200 = 0;
                break;
            case 1:
                field_200 = 1;
                break;
            case 3:
                field_200 = 2;
                field_20c = 1;
                field_210 = (float)((S5CGetBulk*)obj_6c)->Get_5C1400();
                if (field_210 < 1000.0f)
                    field_295 = 1;
                if (field_210 < 500.0f)
                    field_294 = 1;
                break;
            case 2:
                field_200 = 3;
                v = ((S5CGetBulk*)obj_6c)->Get_5C13E0();
                for (i = 1; i < player_count_48; i++)
                    S84(i)->AddScore_5D1510(0, v, 1);
                break;
            }
        }
        field_204 = 0;
        field_208 = 0;
        for (i = 0; i < player_count_48; i++) {
            T5CA7E0Item** items = P5CA(i)->list_78->items_4;
            int cnt = P5CA(i)->list_78->count_8;
            for (j = 0; j < cnt; j++)
                if (items[j]->proto_8->id_10 == 0x11d)
                    field_204++;
        }
    }

    if (!g_game_6645c4->Get_5BB100() && !O6C->Get_5C1A30(2)) {
        char* seen = (char*)malloc_5F8F80(entry_count_50);
        for (i = 1; i < player_count_48; i++) {
            ((T5CA7E0Obj58*)tech_58)->Give_08(P5CA(i)->w_15c, P5CA(i));
            if (!seen || g_game_6645c4->Get_5BB0E0())
                continue;
            memset(seen, 0, entry_count_50);
            seen[P5CA(i)->civ_155] = 1;
            for (j = 1; j < player_count_48; j++)
                if (j != i && P5CA(i)->IsAlly_1C(j))
                    seen[P5CA(j)->civ_155] = 1;
            for (j = 1; j < entry_count_50; j++)
                if (seen[j] && ((T5CA7E0Civ**)entries_54)[j]->w_2c != -1)
                    ((T5CA7E0Obj58*)tech_58)->Give_08(((T5CA7E0Civ**)entries_54)[j]->w_2c, P5CA(i));
        }
        if (seen)
            free_5F90B0(seen);
    }

    switch (g_game_6645c4->Get_5BB110()) {
    case 0:
        if (g_game_6645c4->Get928_421760()) {
            if (g_game_6645c4->Get9AA_4217C0()) {
                for (i = 1; i < player_count_48; i++) {
                    T5CA7E0Civ* c = ((T5CA7E0Civ**)entries_54)[P5CA(i)->civ_155];
                    P5CA(i)->attr_a8[0] += c->attr_24[0x5b];
                    P5CA(i)->attr_a8[1] += c->attr_24[0x5c];
                    P5CA(i)->attr_a8[3] += c->attr_24[0x5e];
                    P5CA(i)->attr_a8[2] += c->attr_24[0x5d];
                }
            } else if (!g_game_6645c4->Get9BE_4219E0()) {
                for (i = 1; i < player_count_48; i++)
                    if (P5CA(i)->Get_48F970()) {
                        P5CA(i)->attr_a8[0] += P5CA(i)->attr_a8[0x5b];
                        P5CA(i)->attr_a8[1] += P5CA(i)->attr_a8[0x5c];
                        P5CA(i)->attr_a8[3] += P5CA(i)->attr_a8[0x5e];
                        P5CA(i)->attr_a8[2] += P5CA(i)->attr_a8[0x5d];
                    }
            }
        } else {
            for (i = 1; i < player_count_48; i++) {
                P5CA(i)->attr_a8[0] = P5CA(i)->attr_a8[0x5b] + 200.0f;
                P5CA(i)->attr_a8[1] = P5CA(i)->attr_a8[0x5c] + 200.0f;
                P5CA(i)->attr_a8[3] = P5CA(i)->attr_a8[0x5e] + 100.0f;
                P5CA(i)->attr_a8[2] = P5CA(i)->attr_a8[0x5d] + 200.0f;
            }
        }
        break;
    case 1:
        for (i = 1; i < player_count_48; i++) {
            P5CA(i)->attr_a8[0] = P5CA(i)->attr_a8[0x5b] + 200.0f;
            P5CA(i)->attr_a8[1] = P5CA(i)->attr_a8[0x5c] + 200.0f;
            P5CA(i)->attr_a8[3] = P5CA(i)->attr_a8[0x5e] + 100.0f;
            P5CA(i)->attr_a8[2] = P5CA(i)->attr_a8[0x5d] + 200.0f;
        }
        break;
    case 2:
        for (i = 1; i < player_count_48; i++) {
            P5CA(i)->attr_a8[0] = P5CA(i)->attr_a8[0x5b] + 500.0f;
            P5CA(i)->attr_a8[1] = P5CA(i)->attr_a8[0x5c] + 500.0f;
            P5CA(i)->attr_a8[3] = P5CA(i)->attr_a8[0x5e] + 300.0f;
            P5CA(i)->attr_a8[2] = P5CA(i)->attr_a8[0x5d] + 400.0f;
        }
        break;
    case 3:
        for (i = 1; i < player_count_48; i++) {
            P5CA(i)->attr_a8[0] = P5CA(i)->attr_a8[0x5b] + 1000.0f;
            P5CA(i)->attr_a8[1] = P5CA(i)->attr_a8[0x5c] + 1000.0f;
            P5CA(i)->attr_a8[3] = P5CA(i)->attr_a8[0x5e] + 700.0f;
            P5CA(i)->attr_a8[2] = P5CA(i)->attr_a8[0x5d] + 800.0f;
        }
        break;
    }
    if (g_game_6645c4->Get_5BB140())
        for (i = 1; i < player_count_48; i++) {
            P5CA(i)->attr_a8[0] = P5CA(i)->attr_a8[0x5b] + 20000.0f;
            P5CA(i)->attr_a8[1] = P5CA(i)->attr_a8[0x5c] + 20000.0f;
            P5CA(i)->attr_a8[3] = P5CA(i)->attr_a8[0x5e] + 10000.0f;
            P5CA(i)->attr_a8[2] = P5CA(i)->attr_a8[0x5d] + 5000.0f;
        }
    if (g_game_6645c4->Get_5BB150())
        for (i = 1; i < player_count_48; i++) {
            P5CA(i)->attr_a8[0] = P5CA(i)->attr_a8[0x5b] + 500.0f;
            P5CA(i)->attr_a8[1] = P5CA(i)->attr_a8[0x5c] + 500.0f;
            P5CA(i)->attr_a8[3] = P5CA(i)->attr_a8[0x5e];
            P5CA(i)->attr_a8[2] = P5CA(i)->attr_a8[0x5d] + 150.0f;
        }
    switch (g_game_6645c4->Get_5BB120()) {
    case 3:
        for (i = 1; i < player_count_48; i++)
            P5CA(i)->Age_59FB00(0x19);
        break;
    case 4:
        for (i = 1; i < player_count_48; i++)
            P5CA(i)->Age_59FB00(0x17);
        break;
    case 5:
        for (i = 1; i < player_count_48; i++)
            P5CA(i)->Age_59FB00(0x18);
        break;
    case 6:
        for (i = 1; i < player_count_48; i++)
            P5CA(i)->Age_59FB00(0x27);
        break;
    }
    for (i = 0; i < 9; i++)
        flags_28b[i] = (char)g_game_6645c4->GetIndexed9C0_421A00(i);

    for (i = 1; i < player_count_48; i++) {
        P5CA(i)->Notify_78(0x20, (float)(int)g_game_6645c4->Get_5BB160(), 0);
        P5CA(i)->SetAttr_74(0x21, 0.0f);
        P5CA(i)->SetAttr_74(0x1e, 500.0f);
        P5CA(i)->SetAttr_74(0x2d, 1.0f);
S84(i)->AddCat0_5D1880(0, 0x1f, 0xaa, 5, 1);
        S84(i)->AddCat0_5D1880(0, 0, 0x14, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x58, 0x9a, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x31, 0x45, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x32, 0x46, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x33, 0x47, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x34, 0x48, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x35, 0x49, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x36, 0x4a, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x37, 0x4b, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x38, 0x4c, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x50, 0xac, 1, 0);
        S84(i)->AddCat0_5D1880(0, 1, 0x2b, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x59, 0x9b, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x40, 0x76, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x41, 0x77, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x42, 0x78, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x43, 0x79, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x44, 0x7a, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x45, 0x7b, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x46, 0x7c, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0x47, 0x7d, 1, 0);
        S84(i)->AddCat3_5D1930(0, 3, 0x28, 1, 0);
        S84(i)->AddCat0_5D1880(0, 0xa, 0x29, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x18, 0, 0xa, 1);
        S84(i)->AddCat0_5D1880(1, 0x19, 1, 0xa, 1);
        S84(i)->AddCat0_5D1880(1, 0x1a, 2, 0xa, 1);
        S84(i)->AddCat0_5D1880(1, 4, 3, 0xa, 1);
        S84(i)->AddCat0_5D1880(1, 0x54, 0xa6, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x55, 0xa7, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x56, 0xa8, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x57, 0xa9, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x1c, 0x65, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x1d, 0x62, 5, 1);
        S84(i)->AddCat7_5D18D0(1, 9, 0xaf, 0xab, 0xa, 1);
        S84(i)->AddCat0_5D1880(1, 0x5b, 0x35, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x21, 0x66, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x22, 0x67, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x23, 0x68, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x24, 0x69, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x25, 0x6a, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x26, 0x6b, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x27, 0x6c, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x28, 0x6d, 1, 0);
        S84(i)->AddCat0_5D1880(1, 0x20, 0xab, 1, 0);
        S84(i)->AddCat3_5D1930(5, 6, 0x25, 1, 0);
        S84(i)->AddCat4_5D1980(5, 5, 0x25, 1, 0);
        S84(i)->AddCat0_5D1880(5, 0xd, 7, 1, 0);
        S84(i)->AddCat0_5D1880(5, 0x51, 0xad, 1, 0);
        S84(i)->AddCat0_5D1880(5, 0x53, 0xae, 1, 0);
        S84(i)->AddCat0_5D1880(5, 0x1b, 0x64, 1, 0);
        S84(i)->AddCat0_5D1880(5, 0x16, 0x2d, 1, 0);
        S84(i)->AddCat0_5D1880(5, 0x7b, 0xb8, 5, 1);
        S84(i)->AddCat0_5D1880(3, 0x1e, 0x63, 5, 1);
        S84(i)->AddCat0_5D1880(3, 0x11, 0x15, 1, 0);
        S84(i)->AddCat0_5D1880(3, 7, 0x16, 1, 0xa);
        P5CA(i)->Res_59FCF0();
    }

    me = 0;
    for (i = 1; i < player_count_48; i++)
        if (P5CA(i) && P5CA(i)->Get_48F970())
            me = 1;
    if (script_1f8)
        ((T5BB_Scene*)this)->ResetScripts_5C9DC0();
    else if (me)
        ((T5BB_Scene*)this)->RegisterAnims_5C9B90();
    sprintf_5FCE14(spec, "data\\load\\*.per");
    long h = findfirst_5FEB15(spec, &fd);
    int n = 0;
    if (h != -1) {
        while (1) {
            if (n >= 100)
                break;
            sprintf_5FCE14(names[n], "data\\load\\%s", fd.name);
            n++;
            if (findnext_5FEBDF(h, &fd) != -1)
                continue;
            break;
        }
    }
    for (i = 0; i < n; i++) {
        if (g_game_6645c4->Get9AA_4217C0() && me)
            Checksum_5C9B20(names[i]);
        unlink_5FCC68(names[i]);
    }
    if (!obj_298)
        obj_298 = (TWorld298*)new T5CA7E0Obj298(this);
    ((C_cluster_4873F0*)obj_74)->Init_4873F0(P5CA(0)->masters_74[0x53]);
    ((C_cluster_4873F0*)obj_74)->Init_4873F0(P5CA(0)->masters_74[0x217]);
    if (script_1f8)
        sub_55A010();
    if (g_game_6645c4->Get_5B4540() && g_game_6645c4->Get_5B4560() == 8
        && g_game_6645c4->Get_5B4580() >= 1 && g_game_6645c4->Get_5B4580() <= 3) {
        vals[0] = 0x6d;
        vals[1] = 0x47;
        vals[2] = 0x8d;
        vals[3] = 0x8e;
        vals[4] = 0x4f;
        vals[5] = 0xea;
        vals[6] = 0xeb;
        vals[7] = 0xec;
        vals[8] = 0x52;
        vals[9] = 0x21;
        for (me = 0; me < player_count_48; me++)
            for (j = 0; j < 10; j++)
                if (P5CA(me)->masters_74[vals[j]])
                    *((char*)P5CA(me)->masters_74[vals[j]] + 0x30) = 0;
    }
    return ok;
}
#pragma function(memset)
#endif
#undef P5CA
#undef S84
#undef O6C
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
MATCH_FUNC(0x5CC840)
char TRIBE_World::Start_5CC840(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    char r = RGE_Game_World::Start_5E5A00(a1, a2);
    field_288 = 0;
    field_289 = 0;
    field_294 = 0;
    field_295 = 0;
    field_28a = 0;
    int i;
    for (i = 1; i < player_count_48; i++) {
        players_4c[i]->attrs[0] = 200.0f;
        players_4c[i]->attrs[1] = 200.0f;
        players_4c[i]->attrs[3] = 100.0f;
        players_4c[i]->attrs[2] = 100.0f;
        players_4c[i]->attrs[0x38] = 100.0f;
    }
    if (script_1f8) {
        sub_556D50(0, 0, 0);
        for (i = 1; i < player_count_48; i++)
            if (players_4c[i]->Get_48F970())
                ((TRIBE_Player*)players_4c[i])->M_5A19A0();
    }
    if (!obj_298)
        obj_298 = (TWorld298*)new TWorld298Obj(this);
    return r;
#else
    return 0;
#endif
}
#undef P5CA
#undef S84
#undef O6C

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
MATCH_FUNC(0x5CC990)
char TRIBE_World::Update_5CC990()
{
    int i;
    int j;
    int k;
    int count;
    int teamCount;
    float v;
    int sum;
    int teamOf[9];
    int counts[9];
    RGE_Player* teams[9][9];

    if (!game_state_29) {
        if (field_200 == 2 && field_20c) {
            if (field_210 < 1000.0f && !field_295) {
                g_game_6645c4->Notify_40(0x8f, -1, 1000, 0, 0);
                field_295 = 1;
            }
            if (field_210 < 500.0f && !field_294) {
                g_game_6645c4->Notify_40(0x90, -1, 500, 0, 0);
                field_294 = 1;
            }
            if (!(field_210 < 1.0f)) {
                field_210 -= delta_sec_a8 + delta_sec_a8;
                if (field_210 < 1.0f) {
                    for (i = 0; i < 9; i++)
                        teamOf[i] = -1;
                    for (i = 1; i < player_count_48; i++) {
                        teamOf[i] = ((Fg5CCScore*)players_4c[i]->score_84)->Get_4A2060();
                        count = 1;
                        if (players_4c[i]->b154) {
                            for (j = 1; j < player_count_48; j++) {
                                if (j != i && !players_4c[i]->Stance_4AD440(j) && !players_4c[j]->Stance_4AD440(i)
                                    && players_4c[j]->b154) {
                                    teamOf[i] += ((Fg5CCScore*)players_4c[j]->score_84)->Get_4A2060();
                                    count++;
                                }
                            }
                        }
                        teamOf[i] /= count;
                    }
                    RGE_Player* best = 0;
                    int bestScore = -1;
                    for (i = 1; i < player_count_48; i++) {
                        if (teamOf[i] > bestScore) {
                            best = players_4c[i];
                            bestScore = teamOf[i];
                        }
                    }
                    if (best) {
                        best->M_4ACBC0();
                        game_over_2a = 0x67;
                    }
                }
            }
        }

        if (field_204 > 0 || field_208 > 0) {
            int n = player_count_48;
            for (k = 0; k < n; k++) {
                teamOf[k] = -1;
                counts[k] = 0;
            }
            teamCount = 0;
            for (i = 1; i < n; i++) {
                if (teamOf[i] == -1) {
                    teamOf[i] = teamCount;
                    teams[teamCount][counts[teamCount]++] = players_4c[i];
                    if (players_4c[i]->b154) {
                        for (j = 1; j < player_count_48; j++) {
                            if (teamOf[j] == -1 && players_4c[j]->b154 && !players_4c[i]->Stance_4AD440(j)
                                && !players_4c[j]->Stance_4AD440(i)) {
                                teamOf[j] = teamCount;
                                teams[teamCount][counts[teamCount]++] = players_4c[j];
                            }
                        }
                    }
                    teamCount++;
                }
                n = player_count_48;
            }

            if (field_204 > 0 && teamCount > 0) {
                for (i = 0; i < teamCount; i++) {
                    sum = 0;
                    count = counts[i];
                    for (k = 0; k < count; k++) {
                        if (!teams[i][k]->b_a2)
                            sum += (int)teams[i][k]->attrs[7];
                    }
                    if (sum == field_204) {
                        RGE_Player* lead = teams[i][0];
                        v = ((TRIBE_Player*)lead)->f_1670;
                        if (v == -1.0f) {
                            for (k = 0; k < count; k++)
                                teams[i][k]->attrs[0xdc / 4] = 1.0f;
                            if (field_200 == 0) {
                                field_288 = 0;
                                field_289 = 0;
                                field_28a = 1;
                                float t;
                                switch (g_game_6645c4->Get_5BAD70()) {
                                case 0:
                                case 1:
                                case 2:
                                    t = 2000.0f;
                                    break;
                                case 4:
                                    t = 3500.0f;
                                    break;
                                case 5:
                                    t = 4000.0f;
                                    break;
                                default:
                                    t = 3000.0f;
                                    break;
                                }
                                for (k = 0; k < count; k++)
                                    ((TRIBE_Player*)teams[i][k])->f_1670 = t;
                                g_game_6645c4->Notify_40(0x72, lead->player_id, (int)t, 0, 0);
                            }
                        } else if (!(v < 1.0f) && field_200 == 0) {
                            field_28a = 1;
                            v -= delta_sec_a8 + delta_sec_a8;
                            for (k = 0; k < count; k++)
                                ((TRIBE_Player*)teams[i][k])->f_1670 = v;
                            if (v < 1000.0f && !field_289) {
                                g_game_6645c4->Notify_40(0x8d, lead->player_id, 1000, 0, 0);
                                field_289 = 1;
                            }
                            if (v < 500.0f && !field_288) {
                                g_game_6645c4->Notify_40(0x8e, lead->player_id, 500, 0, 0);
                                field_288 = 1;
                            }
                            if (v < 1.0f) {
                                lead->M_4ACBC0();
                                game_over_2a = 0x65;
                            }
                        }
                    } else {
                        RGE_Player* lead = teams[i][0];
                        if (((TRIBE_Player*)lead)->f_1670 != -1.0f) {
                            for (k = 0; k < count; k++)
                                teams[i][k]->attrs[0xdc / 4] = 0.0f;
                            if (field_200 == 0) {
                                for (k = 0; k < count; k++)
                                    ((TRIBE_Player*)teams[i][k])->f_1670 = -1.0f;
                                field_28a = 0;
                                g_game_6645c4->Notify_40(0x73, lead->player_id, 0, 0, 0);
                            }
                        }
                    }
                }
            }

            if (field_208 > 0 && teamCount > 0) {
                for (i = 0; i < teamCount; i++) {
                    sum = 0;
                    count = counts[i];
                    for (k = 0; k < count; k++)
                        sum += (int)teams[i][k]->attrs[0x38 / 4];
                    if (sum == field_208) {
                        RGE_Player* lead = teams[i][0];
                        v = ((TRIBE_Player*)lead)->f_166c;
                        if (v == -1.0f) {
                            for (k = 0; k < count; k++)
                                teams[i][k]->attrs[0xd8 / 4] = 1.0f;
                            if (field_200 == 0) {
                                for (k = 0; k < count; k++)
                                    ((TRIBE_Player*)teams[i][k])->f_166c = 2000.0f;
                                g_game_6645c4->Notify_40(0x74, lead->player_id, 0, 0, 0);
                            }
                        } else if (!(v < 1.0f) && field_200 == 0) {
                            v -= delta_sec_a8 + delta_sec_a8;
                            for (k = 0; k < count; k++)
                                ((TRIBE_Player*)teams[i][k])->f_166c = v;
                            if (v < 1.0f) {
                                lead->M_4ACBC0();
                                game_over_2a = 0x66;
                            }
                        }
                    } else {
                        RGE_Player* lead = teams[i][0];
                        if (((TRIBE_Player*)lead)->f_166c != -1.0f) {
                            for (k = 0; k < count; k++)
                                teams[i][k]->attrs[0xd8 / 4] = 0.0f;
                            if (field_200 == 0) {
                                for (k = 0; k < count; k++)
                                    ((TRIBE_Player*)teams[i][k])->f_166c = -1.0f;
                                g_game_6645c4->Notify_40(0x75, lead->player_id, 0, 0, 0);
                            }
                        }
                    }
                }
            }
        }
    }
    return CheckGameOver_5E68E0();
}
#undef P5CA
#undef S84
#undef O6C

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5CD1A0)
int TRIBE_World::SimQuery_5CD1A0(int a1)
{
    return ((T5CD1A0Sim*)sim_68)->Send103Sub6_58E1A0(curr_player_94, a1);
}
#endif
#undef P5CA
#undef S84
#undef O6C

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5CD1C0)
void TRIBE_World::Cheat_5CD1C0(short player, short code)
{
    int i;
    if (!g_game_6645c4->Get9AE_421800())
        return;
    switch (code) {
    case 124:
        if (player > 0) {
            TRIBE_Building_Object* u = P5CD(player)->list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
            if (u) {
                TRIBE_Building_Object* n = P5CD(player)->Make_A4(0x2c2, u->world_z_40, u->world_y_3c, u->world_z_40, 1);
                n->Attach_E0(u, 0);
                u->M_530460(n, -1.0f, -1.0f);
            }
        }
        break;
    case 122:
        if (player > 0) {
            TRIBE_Building_Object* u = P5CD(player)->list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
            if (u) {
                TRIBE_Building_Object* n = P5CD(player)->Make_A4(0x2ec, u->world_z_40, u->world_y_3c, u->world_z_40, 1);
                n->Attach_E0(u, 0);
                u->M_530460(n, -1.0f, -1.0f);
            }
        }
        break;
    case 123:
        if (player > 0) {
            TRIBE_Building_Object* u = P5CD(player)->list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
            if (u) {
                TRIBE_Building_Object* n = P5CD(player)->Make_A4(0xce, u->world_z_40, u->world_y_3c, u->world_z_40, 1);
                n->Attach_E0(u, 0);
                u->M_530460(n, -1.0f, -1.0f);
            }
        }
        break;
    case 105:
        for (i = 1; i < player_count_48; i++) {
            if (i == player && P5CD(player)->IsAlly_1C(i) && P5CD(i)->IsAlly_1C(player))
                continue;
            KillAll_5CD1C0(P5CD(i)->list_78);
        }
        break;
    case 115:
        KillAll_5CD1C0(P5CD(player)->list_78);
        break;
    case 114:
        P5CD(player)->Defeat_4ACBC0();
        game_over_2a = 0x68;
        break;
    case 116:
        P5CD(player)->SetTwo_4ACBA0();
        break;
    case 106: case 107: case 108: case 109: case 110: case 111: case 112: case 113: {
        int t = code - 105;
        if (t == player && P5CD(player)->IsAlly_1C(t) && P5CD(t)->IsAlly_1C(player))
            break;
        KillAll_5CD1C0(P5CD(t)->list_78);
        break;
    }
    case 117:
        if (g_game_6645c4->Get9A9_4217B0()) {
            g_game_6645c4->M_421C70(1);
            ((T5CD1C0Obj*)g_game_6645c4->slot_011())->Refresh_20(2);
            ((T5CD1C0Obj*)g_game_6645c4->slot_012())->Refresh_20(2);
        }
        break;
    case 118:
        if (g_game_6645c4->Get9A9_4217B0()) {
            g_game_6645c4->M_421C90(0);
            ((T5CD1C0Obj*)g_game_6645c4->slot_011())->Refresh_20(2);
        }
        break;
    case 100:
        if (g_game_6645c4->Get9A9_4217B0()) {
            ((T5CD1C0Sel*)g_game_6645c4->CurrentPlayer_41F840())->SelectClear_4AD800();
            if (g_game_6645c4->field_1DC == 6 && g_game_6645c4->field_1E0 == 1)
                g_game_6645c4->slot_004(0, 0);
            g_game_6645c4->SelectPlayer_014(0);
        }
        break;
    case 101:
        P5CD(player)->Notify_78(1, 1000.0f, 0);
        break;
    case 102:
        P5CD(player)->Notify_78(0, 1000.0f, 0);
        break;
    case 103:
        P5CD(player)->Notify_78(3, 1000.0f, 0);
        break;
    case 104:
        P5CD(player)->Notify_78(2, 1000.0f, 0);
        break;
    case 119:
        g_game_6645c4->world_41C->sim_68->Send103Sub4_58DF90(g_game_6645c4->field_9DC == 0);
        break;
    }
}
#endif
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
#ifndef MATCHED_NATIVE
#define PZ(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define COMMZ (((T5CA7E0Sim*)sim_68)->comm_25c0)
#endif
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
MATCH_FUNC(0x5CD6B0)
void TRIBE_World::SendZoneScore_5CD6B0()
{
    TZoneSettings s;
    TZoneScore rec;
    int p;
    int i;
    int alive;
    if (zone_sent_2a4 == 1)
        return;
    if (g_comm_handler_664520->turn_10c8 < 7)
        return;
    zone_sent_2a4 = 1;
    sub_4378C0(g_comm_handler_664520->log_160c, 8, "send_zone_score_info");
    memset(&rec, 0, sizeof(rec));
    alive = 0;
    for (i = 1; i < player_count_48; i++)
        if (PZ(i)->Get_48F970())
            alive++;
    if (obj_6c)
        strcpy(rec.name_00, ((TZoneName*)obj_6c)->Name_4CE680());
    else
        strcpy(rec.name_00, g_662be0);
    rec.alive_21 = alive;
    rec.time_24 = world_time_10 / 1000;
    rec.b28 = g_game_6645c4->Get9AE_421800();
    switch ((unsigned char)game_over_2a) {
    case 0: rec.result_29 = 0; break;
    case 1: rec.result_29 = 1; break;
    case 100: rec.result_29 = 2; break;
    case 101: rec.result_29 = 3; break;
    case 102: rec.result_29 = 4; break;
    case 103: rec.result_29 = 5; break;
    case 2: rec.result_29 = 6; break;
    case 104: rec.result_29 = 7; break;
    default: rec.result_29 = 8; break;
    }
    rec.f34 = g_game_6645c4->Get924_421750();
    g_game_6645c4->ReadSettings_5BAC30((int)&s);
    rec.b38 = s.f00;
    rec.b39 = s.f04;
    rec.b3c = s.f14;
    rec.b3d = s.f68;
    rec.b3e = s.f64;
    rec.b3f = s.b61;
    rec.b40 = s.b60;
    rec.b41 = g_game_6645c4->Get_5BAD50();
    rec.b42 = s.b6d;
    rec.s3a = s.b6f;
    rec.b43 = s.b6e;
    rec.b44 = s.b6c;
    rec.b45 = g_game_6645c4->GetCA_421D60();
    rec.b46 = g_game_6645c4->GetC9_421D50();
    for (p = 1; p < 9; p++) {
        if (g_game_6645c4->Get_422210(p) <= 0)
            continue;
        int idx = g_game_6645c4->Get_422210(p);
        rec.slots_20++;
        strcpy(rec.players_48[p - 1].name_00, COMMZ->PlayerName_42DB70(p));
        rec.players_48[p - 1].id_10 = PZ(idx)->score_84->Get_4A2060();
        for (i = 1; i < 9; i++)
            if (g_game_6645c4->Get_422210(i) > 0)
                rec.players_48[p - 1].ids_12[i - 1] = PZ(g_game_6645c4->Get_422210(i))->score_84->Get_4A2060();
        rec.players_48[p - 1].human_22 = PZ(idx)->type_a2 == 1;
        rec.players_48[p - 1].b23 = g_game_6645c4->GetId_5BAF90(p - 1);
        rec.players_48[p - 1].b24 = g_game_6645c4->Get_5BAFF0(p - 1);
        int mates;
        int team;
        rec.players_48[p - 1].team_25 = g_game_6645c4->GetIndexed9C0_421A00(p - 1);
        mates = 0;
        team = rec.players_48[p - 1].team_25;
        for (i = 1; i < 9; i++)
            if (p != i && team == g_game_6645c4->GetIndexed9C0_421A00(i - 1))
                mates++;
        rec.players_48[p - 1].mates_26 = mates;
        if (rec.players_48[p - 1].human_22)
            COMMZ->M_433500(p, 1);
        else
            COMMZ->M_433500(p, 0);
        if (p == COMMZ->GetMe_42D470())
            rec.me_828 = p - 1;
        rec.players_48[p - 1].i2c = COMMZ->Get_4334F0(p);
        rec.players_48[p - 1].b27 = 0xff;
        rec.players_48[p - 1].leader_28 = TeamLeader_5CF750(p);
        rec.players_48[p - 1].sum_30 = PZ(idx)->score_84->Sum_5D1ED0(0);
        rec.players_48[p - 1].best_32[0] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0);
        rec.players_48[p - 1].best_32[1] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x1f);
        rec.players_48[p - 1].best_32[2] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x58);
        rec.players_48[p - 1].best_32[3] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(1);
        rec.players_48[p - 1].best_32[4] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x50);
        rec.players_48[p - 1].best_32[5] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x59);
        rec.players_48[p - 1].best_32[6] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0xa);
        rec.players_48[p - 1].best_32[7] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x31);
        rec.players_48[p - 1].best_32[8] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x32);
        rec.players_48[p - 1].best_32[9] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x33);
        rec.players_48[p - 1].best_32[10] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x34);
        rec.players_48[p - 1].best_32[11] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x35);
        rec.players_48[p - 1].best_32[12] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x36);
        rec.players_48[p - 1].best_32[13] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x37);
        rec.players_48[p - 1].best_32[14] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x38);
        rec.players_48[p - 1].best_32[15] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x40);
        rec.players_48[p - 1].best_32[16] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x41);
        rec.players_48[p - 1].best_32[17] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x42);
        rec.players_48[p - 1].best_32[18] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x43);
        rec.players_48[p - 1].best_32[19] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x44);
        rec.players_48[p - 1].best_32[20] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x45);
        rec.players_48[p - 1].best_32[21] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x46);
        rec.players_48[p - 1].best_32[22] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x47);
        rec.players_48[p - 1].sum_60 = PZ(idx)->score_84->Sum_5D1ED0(1);
        rec.players_48[p - 1].best_64[0] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x54);
        rec.players_48[p - 1].best_64[1] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x55);
        rec.players_48[p - 1].best_64[2] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x56);
        rec.players_48[p - 1].best_64[3] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x57);
        rec.players_48[p - 1].best_74[0] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x5b);
        rec.players_48[p - 1].best_74[1] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x20);
        rec.players_48[p - 1].best_74[2] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x1c);
        rec.players_48[p - 1].best_74[3] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x1b);
        rec.players_48[p - 1].best_74[4] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x21);
        rec.players_48[p - 1].best_74[5] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x22);
        rec.players_48[p - 1].best_74[6] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x23);
        rec.players_48[p - 1].best_74[7] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x24);
        rec.players_48[p - 1].best_74[8] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x25);
        rec.players_48[p - 1].best_74[9] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x26);
        rec.players_48[p - 1].best_74[10] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x27);
        rec.players_48[p - 1].best_74[11] = (unsigned char)PZ(idx)->score_84->Best_5D1F20(0x28);
        rec.players_48[p - 1].sum_8c = PZ(idx)->score_84->Sum_5D1ED0(3);
        rec.players_48[p - 1].time_90[0] = (unsigned)-1;
        rec.players_48[p - 1].time_90[1] = (unsigned)-1;
        rec.players_48[p - 1].time_90[2] = (unsigned)-1;
        S539870Node* n = PZ(idx)->sites_1674->Find_539870(0);
        if (n)
            rec.players_48[p - 1].time_90[0] = (unsigned)n->time_08 / 1000;
        n = PZ(idx)->sites_1674->Find_539870(1);
        if (n)
            rec.players_48[p - 1].time_90[1] = (unsigned)n->time_08 / 1000;
        n = PZ(idx)->sites_1674->Find_539870(2);
        if (n)
            rec.players_48[p - 1].time_90[2] = (unsigned)n->time_08 / 1000;
        rec.players_48[p - 1].b9c = PZ(idx)->score_84->Best_5D1F20(7);
        int v = (unsigned short)PZ(idx)->score_84->Best_5D1F20(0x11);
        float f = (float)v;
        rec.players_48[p - 1].b9d = v;
        rec.players_48[p - 1].pct_9e = (unsigned char)(int)(f / (float)PZ(idx)->obj_16c0->Count_595A20() * 100.0f);
        rec.players_48[p - 1].sum_a0 = PZ(idx)->score_84->Sum_5D1ED0(5);
        rec.players_48[p - 1].ba2 = PZ(idx)->score_84->Best_5D1F20(0x53);
        rec.players_48[p - 1].ba3 = PZ(idx)->score_84->Best_5D1F20(0x51);
        rec.players_48[p - 1].ba4 = PZ(idx)->score_84->Best_5D1F20(0xd);
        rec.players_48[p - 1].ua6 = (unsigned char)PZ(idx)->score_84->Best_5D1F20(5);
    }
    COMMZ->SendZoneMessage_42FC30(&rec, sizeof(rec));
}
#pragma function(memset)
#endif
#undef P5CA
#undef S84
#undef O6C
#undef P5CD
#undef PZ
#undef COMMZ
#pragma function(memset)

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
// 0x5CE1C0 / 0x5CE640 — per-kind rate (+0x228..+0x234, -1 = none) and
// limit (+0x25C..+0x268, 0 = none) for kinds 1, 0, 2 and 56.
MATCH_FUNC(0x5CE1C0)
void TRIBE_World::GetRate_5CE1C0(unsigned char kind, float* out)
{
    switch (kind) {
    case 1:
        *out = rate_218[4];
        return;
    case 0:
        *out = rate_218[5];
        return;
    case 2:
        *out = rate_218[6];
        return;
    case 56:
        *out = rate_218[7];
        return;
    }
    *out = -1.0f;
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
MATCH_FUNC(0x5CE280)
void TRIBE_World::RateUp_5CE280(unsigned char kind)
{
    float base;
    int* cnt;
    float* acc;
    float* val;
    switch (kind) {
    case 1:
        base = g_62c9bc;
        cnt = &field_238[0];
        acc = (float*)&field_238[1];
        val = &rate_218[4];
        break;
    case 0:
        base = g_62c9c0;
        cnt = &field_238[4];
        acc = (float*)&field_238[5];
        val = &rate_218[5];
        break;
    case 2:
        base = g_62c9c4;
        cnt = &field_238[2];
        acc = (float*)&field_238[3];
        val = &rate_218[6];
        break;
    case 56:
        base = g_62c9c8;
        cnt = &field_238[6];
        acc = (float*)&field_238[7];
        val = &rate_218[7];
        break;
    default:
        return;
    }
    float old = *val;
    if (++*cnt == 0) {
        *acc = 0.0f;
        *val = base;
        if (*val != old)
            g_game_6645c4->Notify_40(0x80, kind, 0, 0, 0);
        return;
    } else {
        float d;
        float a;
        Step_5CE560(*cnt, *acc, &a, &d);
        *val = d + *val;
        *acc = a;
        if (*val > rate_218[2])
            *val = rate_218[2];
        if (*val == old)
            return;
    }
    g_game_6645c4->Notify_40(0x80, kind, 0, 0, 0);
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
MATCH_FUNC(0x5CE3F0)
void TRIBE_World::RateDown_5CE3F0(unsigned char kind)
{
    float base;
    int* cnt;
    float* acc;
    float* val;
    switch (kind) {
    case 1:
        base = g_62c9bc;
        cnt = &field_238[0];
        acc = (float*)&field_238[1];
        val = &rate_218[4];
        break;
    case 0:
        base = g_62c9c0;
        cnt = &field_238[4];
        acc = (float*)&field_238[5];
        val = &rate_218[5];
        break;
    case 2:
        base = g_62c9c4;
        cnt = &field_238[2];
        acc = (float*)&field_238[3];
        val = &rate_218[6];
        break;
    case 56:
        base = g_62c9c8;
        cnt = &field_238[6];
        acc = (float*)&field_238[7];
        val = &rate_218[7];
        break;
    default:
        return;
    }
    float old = *val;
    if (--*cnt == 0) {
        *acc = 0.0f;
        *val = base;
        if (*val != old)
            g_game_6645c4->Notify_40(0x80, kind, 0, 0, 0);
        return;
    } else {
        float d;
        float a;
        Step_5CE560(*cnt, *acc, &a, &d);
        *val = *val - d;
        *acc = a;
        if (*val < rate_218[1])
            *val = rate_218[1];
        if (*val == old)
            return;
    }
    g_game_6645c4->Notify_40(0x80, kind, 0, 0, 0);
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
// 0x5CE560 — rate step for an accumulated time t: 0.03 * 100 per step,
// returns the new accumulator and the step rounded to 1/100.
MATCH_FUNC(0x5CE560)
int TRIBE_World::Step_5CE560(int n, float t, float* t_out, float* step_out)
{
    float k;
    if (g_61d990 * g_62c9a0 > t)
        k = g_62c9a8;
    else if ((g_62c9a4 + g_62c9a0) * g_61d990 > t)
        k = g_62c9ac;
    else
        k = g_62c9b0;
    float nt = k * g_61d990 + t;
    *t_out = nt;
    float d = nt - t;
    if (d < g_61c584)
        d *= g_61c5a8;
    *step_out = (int)d * g_61d9a0;
    return 1;
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
// 0x5CE600 — slot +0xD0: base world update 0x5E5CF0, then the +0x298
// object's 0x5BFF90 when game time advanced (+0xA8 > 0).
MATCH_FUNC(0x5CE600)
char TRIBE_World::Update_5CE600()
{
    delta_sec_a8 = 0.0f;
    RGE_Game_World::Update_5E5CF0();
    if (delta_sec_a8 > 0.0f && obj_298)
        obj_298->Tick_5BFF90();
    return game_state_29;
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
MATCH_FUNC(0x5CE640)
int TRIBE_World::GetLimit_5CE640(unsigned char kind)
{
    switch (kind) {
    case 1:
        return field_25c[0];
    case 0:
        return field_25c[1];
    case 2:
        return field_25c[2];
    case 56:
        return field_25c[3];
    }
    return 0;
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

#ifndef MATCHED_NATIVE
#define P5CA(i) (((T5CA7E0Player**)players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define S84(i) (P5CA(i)->score_84)
#endif
#ifndef MATCHED_NATIVE
#define O6C ((TRIBE_Scenario*)obj_6c)
#endif
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5CE6E0)
int TRIBE_World::HasEntry_5CE6E0(int player, int index, unsigned char a, unsigned char b)
{
    T5CE6E0Obj* o = ((T5CE6E0Obj**)players_4c[player]->masters_74)[index];
    for (int i = 0; i < o->list_f8->count_8; i++) {
        T5CE6E0Entry* e = o->list_f8->items_4[i];
        if (e->a_6 == a && e->b_8 == b)
            return 1;
    }
    return 0;
}
#endif
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

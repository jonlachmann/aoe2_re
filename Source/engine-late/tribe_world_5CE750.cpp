// tribe_world_5CE750.cpp: TU286 of the original link order (0x5CE750-0x5CFAE0), low confidence; name: inferred: 12 of 15 functions are TRIBE_World; TU285 holds more of the class.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/engine-late/C_vt62C9CC.cpp, Source/sim/free_sim.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x5CF9B0, 0x5CFA40.

// ---- from Source/engine-late/C_vt62C9CC.cpp
#include "C_vt62C9CC.hpp"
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
#ifndef MATCHED_NATIVE
extern void* __cdecl fopen_5FCE01(const char* name, const char* mode);
extern unsigned int __cdecl fread_5FFD23(void* p, int size, int n, void* f);
extern int __cdecl fclose_5FCD00(void* f);
#endif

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
struct T5CA230Map { char pad_00[0x8ecd]; unsigned char b8ecd; unsigned char b8ece; };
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
#include "game/S422D50.hpp"
#include "sim/C_vt62C47C.hpp"
#include "sim/S5CGetBulk.hpp"
#include "sim/S5CSetBulk.hpp"
#include "ui/S4CGetBulk.hpp"
#include "engine-late/C_cluster_5C30C0.hpp"
#include "sim/T5BB.hpp"
extern S422D50* g_chat_log_664524;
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
typedef void (__cdecl* TLog5CA)(int log, int lvl, const char* fmt, int a, int b, int c, int d, int e);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, int a);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a, char* b);
extern void* __cdecl malloc_5F8F80(int n);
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

// 0x5CE750 — slot +0x100: base save 0x5E7330 and the +0x298 object, then
// the AI scripts: rebuild the rule engine (0x40E8D0 / 0x55A110), parse every
// computer player's script (collecting the file names through 0x5CEC20),
// tear it down again, and embed each collected .per file (name, size, data)
// in the save. With 0x664578 == 1 also write the .exp map dump (0x5CF1F0).
struct T5CE750Buf {
    char name_00[0x104];
    int f104;
    char s108[0x80];
    int f188;
};
class T5CE750Script {
public:
    int AddCtx_40ED90(short n);
    int ResetCtx_40EE00(int idx);
    int Parse_40EEA0(int ctx, char* name, char* (__cdecl* fn)(char* out, char* name), T5CE750Buf* buf);
};
struct T5CE750Obj6C { char pad_00[0x139c]; char* names_139c[8]; char pad_13bc[0x13dc - 0x13bc]; unsigned char types_13dc[8]; };
extern char** g_7715e0;
extern int g_7715e4;
extern int g_7715e8;
extern int g_664578;
char* __cdecl AiPath_5CEC20(char* out, char* name);
void __cdecl sub_556D50(int skip, int useTable, int table);
extern void* __cdecl sub_5F8FF0(int n, int size);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a, char* b);
extern void* __cdecl fopen_5FCE01(const char* name, const char* mode);
extern int __cdecl fclose_5FCD00(void* f);
extern unsigned int __cdecl fread_5FFD23(void* p, int size, int n, void* f);
extern void* __cdecl malloc_5F8F80(int n);
extern void __cdecl free_5F90B0(void* p);
extern "C" int __cdecl sub_5FFB8D(void* f, int offset, int origin);   // fseek
extern "C" int __cdecl sub_5FFE0B(void* f);                           // ftell
// WIP: frame, flow and registers match; only diff: the `size = 0` arm after a
// failed fseek(f,0,SEEK_SET) is jump-threaded into the else write block (ours
// lays that block out there); the original keeps `xor eax,eax; mov [size],eax;
// jmp test` and puts the write block at the end. Tried && / do-while / goto /
// ?: (gives neg/sbb) / helper / long size / separate fread local; permute: none.

// 0x5CEFB0 — slot +0xAC: base load 0x5E9D50, a fresh +0x298 object
// (0x5BFD10 from the file), then for saves newer than 1.14..1.17 the
// embedded AI scripts: each one is written out as data\load\<name>.per
// (skipped in game mode 7), or skipped byte by byte when out of memory.
class TWorld298Load { public: TWorld298Load(int fd, TRIBE_World* w); char pad_00[0x30]; };  // 0x5BFD10
extern int g_65e2a8, g_65e2a0, g_65e298, g_65e290;   // "1.14".."1.17" (compared as dwords)
void __cdecl sub_4BE860(int fd);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* s);
extern int __cdecl fwrite_5FFC19(void* p, int size, int n, void* f);

// 0x5CF1F0 — write C:\<name up to '.'>.exp: map size, version 0x20, the
// 32 terrain names, the tile terrain and elevation bytes, then gaia's class
// 15 objects (count, y/x pairs) from its two object lists.
// Only diff: after the last tile fwrite the original keeps players_4c in ecx
// (ours edx; rotation) for the class-15 count loops. permute.py: no gain.
// W8-5 ralog: the loop-1 cursor o and the players_4c temp tie at prio 36, o
// colours first (tie 270 vs 252) and takes ecx. No change from: count = 0
// first, no pl local, a list local, a separate cursor for loop 1.
// Parked 2026-12-16: 8 diff, pl needs +1 priority over o (odd delta, live-through odd N); what-if +1 only, source variants failed.
extern char* __cdecl strncpy_5FCB40(char* d, const char* s, int n);
extern char* __cdecl strtok_5FE735(char* s, const char* delim);

// 0x5CF5D0 — slot +0xD4: the base timeout 0x5E6850 bracketed by the
// game object's +0x149C panel (0x4DB790 on/off, then 0x41F8A0).
class T4DB790 { public: void ShowPause_4DB790(int a, int b); };

// 0x5CF6E0 — score total of player `id`: the +0x84 score object's 0x1F and
// 0x50 bests (the 0 and 1 queries are made and dropped); -1 without one.
struct Fg5CFScore {
    int Best_5D1F20(unsigned char tag);
};
struct Fg5CFPlayer {
    char pad_00[0x84];
    Fg5CFScore* score_84;         // +0x84
};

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

// ---- functions defined below that earlier ones call
#ifndef MATCHED_NATIVE
char* __cdecl AiPath_5CEC20(char* out, char* name);
#endif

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
WIP_FUNC(0x5CE750)
void TRIBE_World::Save_5CE750(int fd, char* name)
{
    int size;
    int has;
    int failed;
    int ctx[10];
    T5CE750Buf buf;
    char path[0x108];
    int i;
    RGE_Game_World::Save_5E7330(fd, name);
    ((T5C92D0Obj298*)obj_298)->Save_5BFF00(fd);
    g_7715e4 = 0;
    failed = 0;
    buf.name_00[0] = 0;
    buf.f104 = 0;
    buf.s108[0] = 0;
    buf.f188 = 0x16;
    script_1f8 = new T40E8D0(0x9c4, 0x6e, 0x64, 8);
    script_1fc = new T55A110(this, script_1f8);
    if (script_1f8 && script_1fc) {
        sub_5575D0(this, script_1f8);
        sub_54F640(this, script_1f8);
        script_1f8->M_40E2B0();
        g_7715e8 = 100;
        g_7715e0 = (char**)sub_5F8FF0(100, 4);
        if (g_7715e0) {
            for (i = 1; i < player_count_48; i++) {
                T5CE750Obj6C* o = (T5CE750Obj6C*)obj_6c;
                if (*o->names_139c[i - 1] && o->types_13dc[i - 1] != 2 && o->types_13dc[i - 1] != 1)
                    ctx[i] = ((T5CE750Script*)script_1f8)->AddCtx_40ED90(1000);
                else
                    ctx[i] = -1;
            }
            sub_556D50(0, 1, (int)ctx);
            for (i = 1; i < player_count_48; i++) {
                if (ctx[i] != -1)
                    if (!((T5CE750Script*)script_1f8)->Parse_40EEA0(ctx[i], ((T5CE750Obj6C*)obj_6c)->names_139c[i - 1], AiPath_5CEC20, &buf))
                        failed = 1;
            }
            for (i = 1; i < player_count_48; i++) {
                if (ctx[i] != -1)
                    ((T5CE750Script*)script_1f8)->ResetCtx_40EE00(ctx[i]);
            }
        }
        if (script_1f8) {
            delete script_1f8;
            script_1f8 = 0;
        }
        if (script_1fc) {
            delete script_1fc;
            script_1fc = 0;
        }
    }
    has = 1;
    if (!g_7715e4)
        has = 0;
    sub_4BEBD0(fd, &has, 4);
    sub_4BEBD0(fd, &failed, 4);
    if (failed)
        sub_4BEBD0(fd, &buf, 0x18c);
    if (has) {
        sub_4BEBD0(fd, &g_7715e4, 4);
        for (i = 0; i < g_7715e4; i++) {
            int len = strlen(g_7715e0[i]) + 1;
            sub_4BEBD0(fd, &len, 4);
            sub_4BEBD0(fd, g_7715e0[i], len);
            sprintf_5FCE14(path, "%s%s.per", g_game_6645c4->progInfo_24->dir_156c, g_7715e0[i]);
            void* f = fopen_5FCE01(path, "rb");
            size = 0;
            if (f) {
                if (sub_5FFB8D(f, 0, 2) == 0) {
                    size = sub_5FFE0B(f);
                    if (sub_5FFB8D(f, 0, 0) != 0)
                        size = 0;
                }
            }
            if (size > 0) {
                char* data = (char*)malloc_5F8F80(size);
                if (data) {
                    size = fread_5FFD23(data, 1, size, f);
                    sub_4BEBD0(fd, &size, 4);
                    if (size > 0)
                        sub_4BEBD0(fd, data, size);
                    free_5F90B0(data);
                }
            } else
                sub_4BEBD0(fd, &size, 4);
            if (f)
                fclose_5FCD00(f);
        }
    }
    if (g_7715e0) {
        for (i = 0; i < g_7715e4; i++)
            free_5F90B0(g_7715e0[i]);
        free_5F90B0(g_7715e0);
    }
    if (g_664578 == 1)
        SaveExplore_5CF1F0(name);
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
MATCH_FUNC(0x5CEC20)
char* __cdecl AiPath_5CEC20(char* out, char* name)
{
    sprintf_5FCE14(out, "%s%s.per", g_game_6645c4->progInfo_24->dir_156c, name);
    for (int i = 0; i < g_7715e4; i++)
        if (strcmp(g_7715e0[i], name) == 0)
            return out;
    if (g_7715e4 < g_7715e8) {
        g_7715e0[g_7715e4] = (char*)sub_5F8FF0(0x105, 1);
        strcpy(g_7715e0[g_7715e4], name);
        g_7715e4++;
    }
    return out;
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
// Map size index for the game object (0x5BAD80) from the map width.
// 0x5CED00 — slot +0x80: base 0x5E7710, then the map size index.
MATCH_FUNC(0x5CED00)
char TRIBE_World::Load_5CED00(int a1, int a2)
{
    char r = RGE_Game_World::Load_5E7710(a1, a2);
    switch (map_34->width) {
    case 120: g_game_6645c4->M_5BAD80(0); break;
    case 144: g_game_6645c4->M_5BAD80(1); break;
    case 168: g_game_6645c4->M_5BAD80(2); break;
    case 200: g_game_6645c4->M_5BAD80(3); break;
    case 220: g_game_6645c4->M_5BAD80(4); break;
    case 240:
    case 255: g_game_6645c4->M_5BAD80(5); break;
    default: g_game_6645c4->M_5BAD80(3); break;
    }
    return r;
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
// 0x5CEE60 — slot +0x7C: base 0x5E7A00, then the map size index.
MATCH_FUNC(0x5CEE60)
char TRIBE_World::Load_5CEE60(int a1)
{
    char r = RGE_Game_World::Load_5E7A00(a1);
    switch (map_34->width) {
    case 120: g_game_6645c4->M_5BAD80(0); break;
    case 144: g_game_6645c4->M_5BAD80(1); break;
    case 168: g_game_6645c4->M_5BAD80(2); break;
    case 200: g_game_6645c4->M_5BAD80(3); break;
    case 220: g_game_6645c4->M_5BAD80(4); break;
    case 240:
    case 255: g_game_6645c4->M_5BAD80(5); break;
    default: g_game_6645c4->M_5BAD80(3); break;
    }
    return r;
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
MATCH_FUNC(0x5CEFB0)
void TRIBE_World::Load_5CEFB0(int fd, int a2, int ver)
{
#ifndef MATCHED_NATIVE
    int has;
    int x2;
    char path[0x108];
    char name[0x108];
    char buf[0x18c];
    RGE_Game_World::Load_5E9D50(fd, a2, ver);
    if (obj_298)
        delete obj_298;
    obj_298 = (TWorld298*)new TWorld298Load(fd, this);
    if (ver == g_65e2a8 || ver == g_65e2a0 || ver == g_65e298 || ver == g_65e290)
        goto done;
    sub_4BE980(fd, &has, 4);
    sub_4BE980(fd, &x2, 4);
    if (x2)
        sub_4BE980(fd, buf, 0x18c);
    if (has) {
        sub_4BE980(fd, &g_7715e4, 4);
        for (int i = 0; i < g_7715e4; i++) {
            int size;
            char c;
            int len;
            sub_4BE980(fd, &len, 4);
            sub_4BE980(fd, name, len);
            sub_4BE980(fd, &size, 4);
            if (size > 0) {
                char* data = (char*)malloc_5F8F80(size);
                if (data) {
                    sub_4BE980(fd, data, size);
                    if (g_game_6645c4->gameMode_1D8 != 7) {
                        sprintf_5FCE14(path, "data\\load\\%s.per", name);
                        void* f = fopen_5FCE01(path, "wb");
                        if (f) {
                            fwrite_5FFC19(data, 1, size, f);
                            fclose_5FCD00(f);
                        }
                    }
                    free_5F90B0(data);
                } else {
                    for (; size; size--)
                        sub_4BE980(fd, &c, 1);
                }
            }
        }
    }
done:
    sub_4BE860(fd);
#endif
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
// 2026-12-17 prio hits: competitor o (loop-1 cursor, 36 t270) vs pl (36 t253); 8 tries (re-assign pl / players_4c
// re-read: CSE temp, same tie; o++ in the test: both 38; index loops: code moves). Moving count = 0 after
// the o init flips it (pl 50) but the store breaks the CSE (13). Log: build/study/prio_hits_log.txt.
WIP_FUNC(0x5CF1F0)
void TRIBE_World::SaveExplore_5CF1F0(char* name)
{
    int ver;
    int count;
    char e;
    char path[0x104];
    char buf[0x104];
    if (!name)
        return;
    T5C9E10Map* map = (T5C9E10Map*)map_34;
    if (!map || map->height <= 0 || map->width <= 0)
        return;
    strncpy_5FCB40(buf, name, 0x103);
    char* tok = strtok_5FE735(buf, ".");
    strcpy(path, "C:\\");
    strcat(path, tok);
    strcat(path, ".exp");
    void* f = fopen_5FCE01(path, "wb");
    if (!f)
        return;
    fwrite_5FFC19(&map_34->height, 4, 1, f);
    fwrite_5FFC19(&map_34->width, 4, 1, f);
    ver = 0x20;
    fwrite_5FFC19(&ver, 4, 1, f);
    int i;
    for (i = 0; i < 32; i++) {
        char c;
        if (!((T5C9E10Map*)map_34)->terrains_8c[i].used_00) {
            c = 0;
            fwrite_5FFC19(&c, 1, 1, f);
        } else {
            c = 1;
            fwrite_5FFC19(&c, 1, 1, f);
            fwrite_5FFC19(((T5C9E10Map*)map_34)->terrains_8c[i].name_02, 1, 0xd, f);
        }
    }
    int y, x;
    for (y = 0; y < map_34->height; y++)
        for (x = 0; x < map_34->width; x++) {
            char c = ((T5C9E10Map*)map_34)->rows[y][x].terrain_05;
            fwrite_5FFC19(&c, 1, 1, f);
        }
    for (y = 0; y < map_34->height; y++) {
        for (x = 0; x < map_34->width; x++) {
            e = ((T5C9E10Map*)map_34)->rows[y][x].elev_06;
            fwrite_5FFC19(&e, 1, 1, f);
        }
        fwrite_5FFC19(&e, 1, 1, f);
    }
    for (x = 0; x < map_34->width; x++) {
        e = ((T5C9E10Map*)map_34)->rows[map_34->height - 1][x].elev_06;
        fwrite_5FFC19(&e, 1, 1, f);
    }
    fwrite_5FFC19(&e, 1, 1, f);
    T5C9E10Player** pl = (T5C9E10Player**)players_4c;
    count = 0;
    T5C9E10Obj** o = pl[0]->list_78->items_04;
    for (i = pl[0]->list_78->count_08; i > 0; i--, o++)
        if ((*o)->type_08->cls_16 == 15)
            count++;
    o = pl[0]->list_7c->items_04;
    for (i = pl[0]->list_7c->count_08; i > 0; i--, o++)
        if ((*o)->type_08->cls_16 == 15)
            count++;
    fwrite_5FFC19(&count, 4, 1, f);
    o = ((T5C9E10Player**)players_4c)[0]->list_78->items_04;
    for (i = ((T5C9E10Player**)players_4c)[0]->list_78->count_08; i > 0; i--, o++)
        if ((*o)->type_08->cls_16 == 15) {
            fwrite_5FFC19(&(*o)->y_3c, 4, 1, f);
            fwrite_5FFC19(&(*o)->x_38, 4, 1, f);
        }
    o = ((T5C9E10Player**)players_4c)[0]->list_7c->items_04;
    for (i = ((T5C9E10Player**)players_4c)[0]->list_7c->count_08; i > 0; i--, o++)
        if ((*o)->type_08->cls_16 == 15) {
            fwrite_5FFC19(&(*o)->y_3c, 4, 1, f);
            fwrite_5FFC19(&(*o)->x_38, 4, 1, f);
        }
    fclose_5FCD00(f);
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
MATCH_FUNC(0x5CF5D0)
void TRIBE_World::Timeout_5CF5D0()
{
    T4DB790* p = (T4DB790*)g_game_6645c4->screen_game_149c;
    if (p) {
        p->ShowPause_4DB790(1, 0);
        g_game_6645c4->M_41F8A0();
    }
    RGE_Game_World::Timeout_5E6850();
    if (p) {
        p->ShowPause_4DB790(0, 0);
        g_game_6645c4->M_41F8A0();
    }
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
// 0x5CF620 — copy of the +0x29C object for player `id` (1..+0x50), set up
// for that player (0x593D50 == 1), then 0x5945E0 / 0x594060; else 0.
MATCH_FUNC(0x5CF620)
T5C8FF0Obj29C* TRIBE_World::Copy29C_5CF620(int id)
{
#ifndef MATCHED_NATIVE
    if (obj_29c) {
        for (int i = 1; i < entry_count_50; i++) {
            if (i == id) {
                T5C8FF0Obj29C* p = new T5C8FF0Obj29C(obj_29c, obj_29c);
                p->player_24 = id;
                if (p && p->Setup_593D50(id) == 1) {
                    p->Clear_5945E0();
                    p->Layout_594060();
                    return p;
                }
                return 0;
            }
        }
    }
#endif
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
MATCH_FUNC(0x5CF6E0)
int TRIBE_World::Score_5CF6E0(short id)
{
    Fg5CFPlayer* p = 0;
    if (id > 0 && id < player_count_48)
        p = (Fg5CFPlayer*)players_4c[id];
    if (p == 0)
        return -1;
    if (p->score_84 == 0)
        return -1;
    p->score_84->Best_5D1F20(0);
    int a = p->score_84->Best_5D1F20(0x1f);
    p->score_84->Best_5D1F20(1);
    return p->score_84->Best_5D1F20(0x50) + a;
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
// 0x5CF750 — is player `id` the sole leader of its team (team > 1): no
// team-mate scores higher, and none with a lower id ties.
MATCH_FUNC(0x5CF750)
int TRIBE_World::TeamLeader_5CF750(short id)
{
    int unique = 1;
    if (id <= 0 || id >= player_count_48 || !players_4c[id])
        return 0;
    short team = (short)Get_5CF980(id);
    if (team <= 1)
        return 0;
    int score = Score_5CF6E0(id);
    int best = score;
    if (score <= 0)
        return 0;
    for (short i = 1; i < player_count_48; i++) {
        if ((short)Get_5CF980(i) == team) {
            int t = Score_5CF6E0(i);
            if (t >= best) {
                best = t;
                if (i < id)
                    unique = 0;
            }
        }
    }
    if (best == score && unique == 1)
        return 1;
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
MATCH_FUNC(0x5CF810)
void TRIBE_World::AutoTeams_5CF810()
{
    if (g_game_6645c4->GetCA_421D60() == 1)
        return;
    int n = player_count_48;
    int i;
    for (i = 1; i < n; i++)
        Set_5CF950(i, 1);
    int team = 2;
    for (int p = 1; p < n; p++) {
        RGE_Player* a = players_4c[p];
        if (!a)
            continue;
        if (Get_5CF980(p) > 1)
            continue;
        if (team == 1)
            continue;
        int cnt = 0;
        for (i = 1; i < n; i++) {
            RGE_Player* b = players_4c[i];
            if (!b || p == i)
                continue;
            if (Get_5CF980(i) > 1)
                continue;
            if (a->Stance_4AD440(i))
                continue;
            if (b->Stance_4AD440(p))
                continue;
            if (a->Valid_4AD430() != 1)
                continue;
            if (b->Valid_4AD430() != 1)
                continue;
            cnt++;
            Set_5CF950(i, team);
        }
        if (cnt > 0) {
            Set_5CF950(p, team);
            team++;
            if (team > 5)
                team = 1;
        }
    }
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
// ---- 0x5CF950/0x5CF980: per-player byte table at +0x28A (formerly sim/free_sim.cpp).
MATCH_FUNC(0x5CF950)
int TRIBE_World::Set_5CF950(int x, int y)
{
    if (x < 1 || x >= 9 || y < 1 || y > 5)
        return 0;
    *(unsigned char*)((char*)this + 0x28a + x) = (unsigned char)y;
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
MATCH_FUNC(0x5CF980)
int TRIBE_World::Get_5CF980(int index)
{
    if (index < 1 || index >= 9)
        return -1;
    return *(unsigned char*)((char*)this + 0x28a + index);
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

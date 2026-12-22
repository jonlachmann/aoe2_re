// rge_game_world.cpp: TU294 of the original link order (0x5E28B0-0x5EB310), low confidence; name: inferred: core vt:0x62D238 RGE_Game_World.
// Classes: vt:0x62D238 nv:0x5EA420 nv:0x5EAF70; base game world (RGE world)
// Assembled by Scripts/tu_move.py from Source/app/C_vt61DF78.cpp, Source/engine-late/C_vt62C9CC.cpp, Source/engine-late/C_vt62D238.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/engine-late/C_vt62D238.cpp
#include "C_vt62D238.hpp"
#include "globals.hpp"
#include "game/C_global_66451C.hpp"
#include "crt/crt_callees.hpp"
#include "gfx/T464FD0.hpp"   // player-profile list (app +0x1C)
#include "game/T43A410.hpp"   // sim (+0x68) setter 0x43A410

// Scalar deleting destructor wrappers.

// 0x5E28B0 — base world constructor: id tables (10000 / 1000 slots), clocks
// and counters zeroed, the path ring (+0x19C), the +0x74 map helper, effect
// list, +0x1E4 object, the seven id lists and the +0x70 object (each new'd
// under its own EH state); then clear paths and effects.
class TRing_5E28B0 { public: TRing_5E28B0(int a1); ~TRing_5E28B0(); char pad_00[0x34]; }; // 0x4A6E60 / 0x4A6ED0
class TNew4872D0 { public: TNew4872D0(void* w); char pad_00[0xc]; };       // 0x4872D0
class TNew46A700 { public: TNew46A700(); char pad_00[0x484]; };            // 0x46A700
class TNew43FAB0 { public: TNew43FAB0(); char pad_00[1]; };                // 0x43FAB0
class TNew499CA0 { public: TNew499CA0(); char pad_00[0x10]; };             // 0x499CA0
class TNew524360 { public: TNew524360(void* w); char pad_00[0x10c]; };     // 0x524360
class TWorld_5E28B0 {
public:
    virtual void v00();
    TWorld_5E28B0();
    void ClearPaths_5EADE0();
    void ClearEffects_5EAF10();
    unsigned field_4;
    unsigned field_8;
    void* game_0c;
    unsigned world_time_10;
    unsigned old_world_time_14;
    unsigned world_time_delta_18;
    int field_1c;
    unsigned last_tick_20;
    float game_speed_24;
    char resync_28;
    char game_state_29;
    char game_over_2a;
    char pad_02b;
    int sound_cycle_2c;
    int sprite_cycle_30;
    void* map_34;
    short sound_count_38;
    void* sounds_3c;
    short sprite_count_40;
    void* sprites_44;
    short player_count_48;
    void* players_4c;
    short entry_count_50;
    void* entries_54;
    int field_58;
    short tbl_rows_5c;
    short tbl_cols_5e;
    void* tbl_60;
    void* tbl_64;
    void* sim_68;
    void* obj_6c;
    TNew524360* obj_70;
    TNew4872D0* obj_74;
    short color_count_78;
    void* colors_7c;
    int field_80;
    int field_84;
    int fixed_id_88;
    unsigned char fixed_8c;
    unsigned random_seed_90;
    short curr_player_94;
    float view_x_98;
    float view_y_9c;
    float tile_scale_a0;
    int field_a4;
    float delta_sec_a8;
    int* ids_ac;
    int field_b0;
    int id_count_b4;
    int* neg_ids_b8;
    int field_bc;
    int neg_id_count_c0;
    int field_c4;
    int field_c8;
    int field_cc;
    int turn_player_d0;
    unsigned player_time_d4[9];
    TNew499CA0* lists_f8[7];
    unsigned base_ms_114;
    int scaled_ms_118;
    int field_11c;
    char autosave_120[0x64];
    int autosave_n_184;
    int timeout_188;
    void* objs_18c;
    int obj_count_190;
    int field_194;
    int field_198;
    TRing_5E28B0 paths_19c;
    int path_count_1d0;
    int next_path_id_1d4;
    TNew46A700* effects_1d8;
    int effect_count_1dc;
    int field_1e0;
    TNew43FAB0* obj_1e4;
    unsigned wait_start_1e8;
    unsigned wait_ms_1ec;
    unsigned stop_time_1f0;
};
extern int g_7726b8;
extern int g_772274;

class Td5e2cf0 {
public:
    void Other_5e2cf0();
};

// 0x5E2CF0 — base world destructor: free the sub-objects (+0x70, +0x74,
// the sim), shut down (0x5E4660), the +0x1E4 object, effects, the seven
// lists, entries, +0x58, the map, sprites, sounds, tables, colors, id
// tables, the AI log file, paths and the +0x18C objects; then the embedded
// path ring at +0x19C (0x4A6ED0). Views give each delete its real dtor.
class TDel5243A0 { public: ~TDel5243A0(); };   // +0x70
class TDel4872F0 { public: ~TDel4872F0(); };   // +0x74
class TDel4378C0 { public: ~TDel4378C0(); };   // +0x1E4
class TDel499CC0 { public: ~TDel499CC0(); };   // +0xF8.. lists
class TDel5255B0 { public: ~TDel5255B0(); };   // sprites
class TDel51FCB0 { public: ~TDel51FCB0(); };   // sounds
class TDel58A150 { public: ~TDel58A150(); };   // +0x18C objects
class TDelV0 { public: virtual ~TDelV0(); };   // scalar deleting dtor in slot 0
class TDelV2 { public: virtual void v00(); virtual void v04(); virtual ~TDelV2(); }; // slot 2
class TWorldPathRing { public: ~TWorldPathRing(); char pad_00[0x34]; };  // 0x4A6ED0
class TWorld_5E2CF0 {
public:
    virtual void v00();
    ~TWorld_5E2CF0();
    char pad_004[0x198];
    TWorldPathRing paths_19c;                 // +0x19C
};
extern void* g_7726bc;

// ---- support for 0x5E5CF0 (world update) ----
#include "crt/win32_imports.hpp"

// CRT (0x5FCxxx), fixed-arity views so VC6 can merge stack pops.
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* s, unsigned v);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* s);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt, int a);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt, int a, int b, int c);

class T5E5CF0Comm {
public:
    void M_423AC0();
    int StartPlayback_424240(char* name);     // open for playback
    int WriteTurn_424560(unsigned a, unsigned b, unsigned c);
    void CloseRecord_4241B0();
    int M_424110(char* name);     // open for recording
    int M_424A60(float x, float y, int player);   // writes the raw 4 bytes
    int ReadTurn_424620(unsigned* now, unsigned* old, unsigned* delta);
    void ClosePlayback_4242F0();
    int M_424AF0(float* x, float* y, int* z);

    int field_0;                 // +0x000
    int field_4;                 // +0x004
    char pad_008[0x520];
    int field_528;               // +0x528
    char pad_52c[0x8];
    int field_534;               // +0x534
    char pad_538[0x4];
    int field_53c;               // +0x53C
    char pad_540[0x8];
    int field_548;               // +0x548
};

struct T5E5CF0Game {
    char pad_0000[0x1610];
    T5E5CF0Comm* comm_1610;      // +0x1610
};

struct TWorldTileObj;
#include "engine-late/T5E5CF0Map.hpp"

#include "game/C_global_66451C.hpp"   // folded: T5E5CF0Path

#include "types/game/C_cluster_43D450.h"   // folded: T5E5CF0Sim

class T5E5CF0Obj6C { public: virtual void v00(); virtual ~T5E5CF0Obj6C(); virtual void v08(); virtual void Save_00c(int fd);
    void M_4CEDE0(); char M_4CF6F0(); };
class T5E5CF0Obj70 { public: void Tick_5248F0(); void Clear_5249A0(); void Save_5249E0(int fd); };
class T5E5CF0Obj74 { public: void Clear_487300(); };
class TWorldPath {
public:
    TWorldPath(int id);                       // 0x4A6E60
    ~TWorldPath();                            // 0x4A6ED0
    void Save_4A7370(int fd);                 // 0x4A7370
    TWorldPath* next_00;                      // +0x00
    TWorldPath* prev_04;                      // +0x04
    int id_08;                                // +0x08
    char pad_0c[0x10];
    unsigned time_1c;                         // +0x1C
    char pad_20[0x14];
};
class TWorldList {
public:
    void Remove_499DD0(int v, int a2);        // 0x499DD0
    void Add_499D90(int v);                   // 0x499D90
    void Clear_499D10();                      // 0x499D10
    int field_0;
    int* head_4;                              // +0x04, node value at +0
};
#include "types/ui/C_global_66DB7C.h"
#include "gfx/C_cluster_45DAB0.hpp"
#include "types/game/C_global_772278.h"
#include "ui/C_cluster_4ACA10.hpp"   // folded: T5E5CF0ObjAC
class T5E5CF0Obj7DB { public: void Poll_48B5B0(); };

#include "app/C_vt61CE24.hpp"   // Vector3

#include "ui/C_vt622368.hpp"   // folded: T5E5CF0Player, T5E9990Player

class T5E5CF0Effect {
public:
    virtual ~T5E5CF0Effect();
    virtual Vector3& Pos_004();
    virtual void slot_008();
    virtual void slot_00c();
    virtual void slot_010();
    virtual void slot_014();
    virtual void slot_018();
    virtual void slot_01c();
    virtual void slot_020();
    virtual void slot_024();
    virtual void slot_028();
    virtual void slot_02c();
    virtual void slot_030();
    virtual void slot_034();
    virtual void slot_038();
    virtual void slot_03c();
    virtual void slot_040();
    virtual void slot_044();
    virtual void slot_048();
    virtual void slot_04c();
    virtual void slot_050();
    virtual void slot_054();
    virtual void slot_058();
    virtual void slot_05c();
    virtual void slot_060();
    virtual void slot_064();
    virtual void slot_068();
    virtual void slot_06c();
    virtual void slot_070();
    virtual void slot_074();
    virtual void slot_078();
    virtual void slot_07c();
    virtual void slot_080();
    virtual void slot_084();
    virtual void Tick_088();
    virtual void slot_08c();
    virtual void slot_090();
    virtual void slot_094();
    virtual void slot_098();
    virtual void slot_09c();
    virtual void Save_0a0(int fd);
    virtual void Load_0a4(int fd);
    virtual int Done_0a8();

    T5E5CF0Effect();                         // 0x46A700
    void SetId_46AE40(int id);               // 0x46AE40

    void Vote_46B080();
    void Drop_46B230(int id);
    void Add_46BCE0(int a1, int a2);

    char pad_004[0xac];
    float field_b0;              // +0xB0
    char pad_0b4[0x8];
    T5E5CF0Effect* next_bc;      // +0xBC
    T5E5CF0Effect* prev_c0;      // +0xC0
    int field_c4;                // +0xC4
    int owner_c8;                // +0xC8
    char pad_0cc[0x4];
    int count_d0;                // +0xD0
    char pad_0d4[0x4];
    int* list_d8;                // +0xD8
    char pad_0dc[0x8];
    int* ids_e4;                 // +0xE4
    int id_count_e8;             // +0xE8
    char pad_0ec[0x8];
    int field_f4;                // +0xF4
    char pad_0f8[0x484 - 0xf8];  // sizeof 0x484 (0x5EB120)
};

class T5E5CF0Path1C { public: char* M_464FD0(); };
#include "gfx/C_cluster_45DF20.hpp"   // folded: Cfg524F30, Cfg52C240, T5E5CF0Cfg, S45DDB0, C_cluster_45F8A0

#include "types/ui/C_cluster_4A5CE0.h"
#include "ui/C_cluster_49F630.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int g_664530;
extern int g_64d4b8;
extern int g_664570;
extern int g_7726b4;
extern unsigned g_7726c0;
extern T5E5CF0Obj7DB* g_mouse_pointer_66db7c;

// ---- world loaders / helpers (0x5E3E70..0x5E5CB0) ----
extern void __cdecl rge_read_4BE980(int fd, void* buf, int size);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int size);
typedef void (__cdecl* TWorldLogFn)(int log, const char* fmt, int v);
extern void __cdecl sub_4378C0(int a1, ...);
extern int g_669558;

class TWorldColor;
#include "sim/C_cluster_525610.hpp"   // the sprite record (0x78)
#include "ui/C_cluster_51FB60.hpp"   // the sound record (0x10)
#include "game/C_vt61E15C.hpp"   // the colour table (0x38)
// Constructor views of the world's sound and sprite records (operator new + the C++ ctors these MATCH
// bodies call); the records themselves are RGE_Sound (sound, 0x10) and RGE_Sprite (sprite, 0x78).
class TWorldSoundNew {
public:
    TWorldSoundNew(int fd, int a2);              // 0x51FB60
    TWorldSoundNew(void* f, short id);           // 0x51FA70
    char pad_00[0x10];                        // sizeof == 0x10
};
class TWorldSpriteNew {
public:
    TWorldSpriteNew(int fd, RGE_Sound** sounds, RGE_Color_Table** colors); // 0x525080
    TWorldSpriteNew(short id);                   // 0x525010
    TWorldSpriteNew(void* f, short id, RGE_Sound** sounds); // 0x525300
    char pad_00[0x78];                        // sizeof == 0x78
};
// ctor-only view of the colour table RGE_Color_Table (its ctors are Init_ methods there)
class TWorldColor {
public:
    TWorldColor(int fd);                      // 0x423260
    TWorldColor(void* f, int id);             // 0x423380
    void Save_4235F0(int fd);                 // 0x4235F0
    char pad_00[0x38];                        // sizeof == 0x38
};

// ---- text-file loaders (0x5E30D0..0x5E3280) ----
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, short* a);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, short* a, short* b);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, int* a);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, int* a, int* b);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, char* s1, char* s2, char* s3, char* s4,
    char* s5, char* s6, char* s7, char* s8, char* s9, char* s10, char* s11, char* s12, char* s13,
    char* s14, char* s15, char* s16, char* s17, short* h1, short* h2, short* h3);

// Base-world sub-objects the load slots create (sizes from operator new).
#include "engine-late/TWorldEntry.hpp"
class TWorldMapNew {
public:
    TWorldMapNew(int fd, RGE_Sound** sounds, int a3);                                // 0x47B730
    TWorldMapNew(char* a1, char* a3, char* a4, short a5, short a6, short a7,
                 RGE_Sound** sounds);                                                // 0x47B840
    void LoadTerrainObjects_480AD0(char* name);
    char pad_00[0x9158];
};

class T58A130 {
public:
    T58A130();                                // 0x58A130
    virtual void v00();
    void Load_58A160(int fd, RGE_Sprite** sprites, RGE_Sound** sounds);
    void LoadText_58A200(void* f, RGE_Sprite** sprites, RGE_Sound** sounds);
    void Save_58A2B0(int fd);
    char pad_04[0x8];                         // sizeof == 0xC
};
class TWorld18C : public T58A130 {            // vtable 0x62B214
public:
    virtual void v00();
};

// 0x5E3AF0 — +0x58 = the tech tree read from `name` (0x462670, 0xC bytes).
class TWorldTechNew {
public:
    TWorldTechNew(char* name);    // 0x462670
    char pad_00[0xc];
};

class TWorld6CNew {                           // 0x19F4-byte +0x6C object
public:
    TWorld6CNew(void* w);                     // 0x4CD4D0
    TWorld6CNew(int a1, int a2);              // 0x4CD5C0
    char pad_00[0x19f4];
};
class TWorld58New { public: TWorld58New(int fd); char pad_00[0xc]; };          // 0x462500
class TWorldSimNew { public: TWorldSimNew(RGE_Game_World* w, int a2); char pad_00[0x25c4]; }; // 0x43A380

// 0x5E4520 — slot +0xC4: open the world file, check "VER 5.7", then the
// slot +0x5C load.
extern int __cdecl rge_open_4BE760(char* name, int mode);
extern void __cdecl rge_close_4BE860(int fd);

class TWorldPlayerNew {                       // 0x102C-byte base player
public:
    TWorldPlayerNew(int fd, RGE_Game_World* w, short id);                  // 0x4A9FD0
    TWorldPlayerNew(RGE_Game_World* w, TWorldEntry* e, short id, char* name, char civ,
                    int a6);                                           // 0x4AA600
    char pad_00[0x102c];
};

// 0x5E48C0 — slot +0xE0: restore the world state saved by 0x5E6A70, each
// later field only when the data version (0x6611FC) is new enough: clocks
// (a nonzero last tick restarts at timeGetTime()), speed, the RNG seed
// (srand), turn/player state, the game options, the map (0x47FE40), the
// players (slot +0x38, then 0x4AC140 with map updates held), per-player
// game settings and names, the sim object, the paths (next id = highest + 1)
// and the effects. The game state byte is restored last. (`now` block-scoped
// and `type` function-scoped reproduce the original's stack slots.)
extern float g_6611fc;                        // data file version
extern int g_661200;                          // 0x274C marker read back
#include "ui/C_vt6213C0.hpp"   // folded: T5E48C0Map, T5E7330Map
#include "engine-late/C_visgrid.hpp"
class T5E48C0Game { public: void M_5BCA60(int a, char b, char c); };
#include "sim/C_cluster_524360.hpp"
#include "types/game/C_cluster_43D450.h"   // folded: T5E48C0Sim
#include "types/gfx/PList_4A7900.h"
#include "types/game/C_cluster_42E2F0.h"
class T5E48C0Obstr { public: void Terrain_49B5E0(); };
class TCommunications_Handler;
extern int g_object_manager_66db74;

// 0x5E4E80 — slot +0xE4: load the saved game `name` (mode 5: the scenario
// test file, 3/4: with a leading time stamp): reset the load globals, shut
// the world down (slot +0xCC), check "VER 9.3" and the save version, load
// through slot +0xE0, pick the next free "Auto-save" name, and for mode 3
// open the recorded game for playback.
#ifndef MATCHED_NATIVE
extern int g_772680[13];
extern float g_6611fc;
#include "globals.hpp"
extern int __cdecl open_4BE760(char* name, int flags);
extern int __cdecl close_4BE860(int fd);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a, char* b);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, int a, int b, int c, int d);
#endif

// 0x5E5450 — slot +0xE8: start a new game from a setup block: shut down,
// seed the RNG (the sim's path seed in a multiplayer game, else the game's
// fixed seed or rand()), size the map, create gaia and the players, ally
// team mates (and, when any team exists, the "random team" players), reset
// the clocks, then load the scenario (slot +0x80), slot +0x7C (setup +0x2A8
// set) or generate a map (slot +0x6C, then the players get the default AI
// file names), and pick the next free "Auto-save" name. Logs the RNG state
// between steps.
#ifndef MATCHED_NATIVE
struct T5E5450Game { char pad_00[0x44]; int seed_44; char pad_48[4]; int seed_4c; };
#include "types/ui/C_cluster_4AD450.h"
class T5E5450Obstr { public: void Terrain_49B5E0(); };
extern int g_object_manager_66db74;
#endif

// 0x5E6A70 — slot +0x70: save the world state: clocks, speed, RNG seed
// (a fresh rand() reseeded after), turn/player state, the map (0x480180),
// the time when a2, +0x70, the 0x274C marker, players (slots +0x84/+0x88,
// then +0x8C), +0x6C (slot +0x0C), per-player game settings and names,
// the sim object, the paths and the effects (data version 11.5).
// (Loop-scoped v/state/len/b put len and v in the dead param homes.)
#include <string.h>
#include "game/C_global_66451C.hpp"
class T5E6A70Game { public: void M_5BCAA0(int* a, char* b, char* c); };

// 0x5E6E50 — slot +0xF0: save the game to `name` (a3: "c:\name"; mode 2:
// the multiplayer save dir, else the save dir): mode 1/7 write a leading
// zero dword, mode 2 the 0x66450C header, then "VER 9.3", the data version
// 11.5 and the world (slot +0x70). An I/O error (0x73FE40) deletes the file;
// mode 1 then opens it for recording (0x424110).
extern int g_73fe40;
extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);   // _open
extern void __cdecl sub_4BE860(int fd);                          // _close
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a, char* b);
class T5E6E50Hdr { public: void Default_439410(void* hdr); };

// 0x5E7060 — slot +0xF8: save the world body: version, the +0x60/+0x64
// tables, colors, sounds, sprites, the map (slot +0x34), +0x58 (slot +0x04),
// the +0x18C objects with presence flags, then each entry (slot +0x14).
class T5E7060Obj58 { public: virtual void v00(); virtual void Save_004(int fd); };

// 0x5E7330 — slot +0x100: write the scenario body: version "1.18", the game
// settings (0x41CCC0), +0x80, +0x6C (slot +0x0C), the map (0x47D7E0), the
// players' first blocks (slot +0x60), then per player the objects of its
// +0x78 and +0x7C lists (type 0x19 and placed type-0x50 ones skipped):
// position, id, master id, +0x48, hit points, the master's attribute and
// the +0x20 link, then the players' second blocks (slot +0x68).
#include "ui/C_vt621200.hpp"   // folded: S599Type, T5E7330Master, TWorldTileMaster
class T5E7330Attr { public: virtual void v00(); virtual short Get_004(int a); };
struct T5E7330Link { int field_0; int id_4; };
struct T5E7330Obj {
    char pad_00[4];
    int id_4;                    // +0x04
    RGE_Master_Static_Object* master_8;     // +0x08
    char pad_0c[4];
    int attr_arg_10;             // +0x10
    char pad_14[4];
    T5E7330Attr* attr_18;        // +0x18
    char pad_1c[4];
    T5E7330Link* link_20;        // +0x20
    char pad_24[0x11];
    unsigned char hp_35;         // +0x35
    char pad_36[2];
    float x_38;                  // +0x38
    float y_3c;                  // +0x3C
    float z_40;                  // +0x40
    char pad_44[4];
    char field_48;               // +0x48
    char pad_49[0x6f];
    float hp_b8;                 // +0xB8
    char pad_bc[0x108];
    int placed_1c4;              // +0x1C4
};
struct T5E7330List { int field_0; T5E7330Obj** items_4; int count_8; };
extern void __cdecl sub_4BE950(int fd, void* buf, int size);     // raw write
extern int g_661450;                                             // "1.18"

// 0x5E7710 — slot +0x80: load the scenario file <scenario dir><name>:
// assign the setup's colors (slot +0xBC), read the version dword ("1.01"..
// "1.18", compared as raw dwords) and hand the file to that version's loader
// (slots +0x84..+0xAC; 1.03 skips a leading block first). 1 when loaded.
extern int g_652acc, g_652a64, g_652a5c, g_652a54;               // "1.01".."1.04"
extern int g_661498, g_661490, g_661488, g_661480, g_661478;     // "1.05".."1.09"
extern int g_661458, g_661470, g_661468, g_661460;               // "1.10".."1.13"
extern int g_65e2a8, g_65e2a0, g_65e298, g_65e290, g_661450;     // "1.14".."1.18"
extern int __cdecl sub_4BE760(char* name, int flags);              // open
extern void __cdecl sub_4BE920(int fd, void* p, int n);           // raw read

// 0x5E7A00 — slot +0x7C: load the scenario from the file the game object
// already opened (0x421CC0): assign the setup's colors (slot +0xBC), then the
// same version dispatch as 0x5E7710 (without its trailing "1.10" case), and
// hand the +0xC4/+0xC8/+0xCC view state to the game object (0x41CED0).
class T5E7A00Game {
public:
    int M_421CC0();                               // 0x421CC0 the open scenario fd
    void GetProfileIndices_41CED0(int* a, int* b, int* c);        // 0x41CED0
};

// 0x5E7CD0 — slot +0x84: restore the player part of a v1.01 saved game:
// read +0x80, slots +0x110 / +0x78, build the setup's player map, reset the
// players (0x4AE920), skip the per-player byte pairs, read every player's
// objects (slot +0x5C under the fixed id), skip 13 bytes, let each player
// read its block (slot +0x64, version 1.0; gaia stands in for unmapped ones)
// and reassign the AI files (slot +0x2C).
extern void __cdecl sub_4BE980(int fd, void* p, int n);           // read
#include "ui/S4CGetBulk.hpp"

#include "ui/S4CGetBulk.hpp"

// 0x5E9990 — slot +0xA8: 0x5E9640 for the next save version (still 1.12 to
// the players): each object record carries one more int, stored at +0x20 of
// the object slot +0x5C returns when positive, and after the players load
// every object in each player's +0x78 list gets slot +0x2C.
struct T5E9990Obj { char pad_00[0x20]; int field_20; };
class T5E9990Unit {
public:
    virtual void slot_000(); virtual void slot_004(); virtual void slot_008();
    virtual void slot_00c(); virtual void slot_010(); virtual void slot_014();
    virtual void slot_018(); virtual void slot_01c(); virtual void slot_020();
    virtual void slot_024(); virtual void slot_028();
    virtual void Fixup_02c();
};
struct T5E9990List { int field_0; T5E9990Unit** items_4; int count_8; };

// 0x5E9D50 — slot +0xAC: 0x5E9990 for the v1.14+ saves: object records
// carry float positions (master ids 0x66 / 0x42 / 0x3B are snapped to tile
// centres), from v1.15 a short attribute (handed to the +0x18 object, else
// 0x52C200 when the hit points are 0), and the +0x20 link (+1); the second
// player blocks read as 1.12 for v1.14-1.16, else 1.13.
class T5E9D50Attr {
public:
    virtual void slot_000(); virtual void slot_004(); virtual void slot_008();
    virtual void slot_00c(); virtual void slot_010(); virtual void slot_014();
    virtual void slot_018();
    virtual void Set_01c(int a, short v);
};
struct T5E9D50Obj {
    char pad_00[0x10];
    int attr_arg_10;             // +0x10
    char pad_14[4];
    T5E9D50Attr* attr_18;        // +0x18
    char pad_1c[4];
    int link_20;                 // +0x20
    char pad_24[0x11];
    unsigned char hp_35;         // +0x35
    void SetFacing_52C200(short v);
};

struct TWorldTileObj {
    int field_0;
    int id_4;                                 // +0x04
    RGE_Master_Static_Object* master_8;               // +0x08
    RGE_Player* owner_c;                   // +0x0C
};
struct TWorldTile {                           // 0x1C bytes
    char pad_00[0xd];
    unsigned char count_d;                    // +0x0D
    char pad_0e[6];
    TWorldTileObj** objs_14;                  // +0x14
    char pad_18[4];
};

#include "sim/C_vt62B308.hpp"

// 0x5EA3A0 — +0x194 cached on first use (-1 = unset) from the game object's
// +0x9BE (0x4219E0). Moved from C_view.cpp (world method: field +0x194 is
// reset to -1 by 0x5E4660).
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x5EA510 — vtable slot +0x114: register object `o` under its id (+0x04).
// Ids >= 0 go to +0xAC[id] (mirrored to g_772274), negative ids to
// +0xB8[-id]; each table grows to max(2*cap, 1.1*id) via new/copy/
// zero-fill/delete. Replacing an existing id-slot with +0x8C set clears it and
// calls the old object's 0x527430. Returns 0 only when the allocation fails.
#include "sim/C_vt627094.hpp"   // folded: TWorldSlotObj

class T5EA740Mgr {
public:
    void Init_4A8320(int w, int h, RGE_Map* map, RGE_Game_World* world); // 0x4A8320
};
extern T5EA740Mgr g_66FA50;

// 0x5EA9D0 — rebuild the players' alliance masks: each player is its own
// ally; "ally with all" players (+0x150) pair with every player both sides
// are neutral to; attribute 183 nonzero allies everyone; then players reached
// through a mutual ally go into +0x128 / +0x12C. Finally refresh the game's
// +0x2C and +0x30 objects (slot +0x20 with 2).
#include "ui/C_vt622368.hpp"
class T5EA9D0Obj {
public:
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c();
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
    virtual void Refresh_20(int what);
};
#define PL(i) ((RGE_Player*)players_4c[i])
#undef PL

extern float g_651144;
extern float g_61cda0;

// 0x5EAF70 — merge nearby effect groups: for each live group, every linked id
// whose group is close enough (same-height test for +0x3C players, XZ distance
// < 0x61CDA0) is absorbed (0x46BCE0 per member, then 0x46B080); dead links drop
// via 0x46B230.
// The original squares d.z with `fld [d.z]; fld st(0); fmulp`: the z term reads
// d.z through an inline accessor twice (two rvalue reads, CSE'd onto the x87
// stack); plain `d.z * d.z` gives `fmul [d.z]`.
static inline float Z_5EAF70(const Vector3& v) { return v.z; }

// 0x5EB2F0 — frame time in seconds: +0xA8, or the fixed 0x64D4BC step while
// 0x664534 is set.
extern void* g_664534;
extern float g_64d4bc;

#undef PL

// ---- from Source/app/C_vt61DF78.cpp
#include "app/C_vt61DF78.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt62C1E0.hpp"   // g_game_6645c4
#include "globals.hpp"
#include "matched_mem.h"
#include "ui/C_cluster_49F630.hpp"
#ifdef MATCHED_NATIVE
extern "C" int g_cvt_slot36_hits = 0;
extern "C" int g_cvt_slot37_hits = 0;
extern "C" int g_cvt_slot04_hits = 0;
extern "C" int g_cvt_41bc80_hits = 0;
#endif

// Side globals are compiled in both the VC6 match TU and the native host TU so
// the WIP bodies can use the full host pointers the 32-bit guest fields cannot
// carry. They are read-only declarations for the VC6 object; the native link
// resolves them to this file's definition.
extern "C" { extern void* cv_config_ptr; }   // native config object from +0x24
extern "C" void* cv_regctx = 0;        // native registry context from +0x1d4
extern "C" int* cv_e4a0_arr = 0;       // native full array pointer for +0x7C
extern "C" int* cv_e5d0_arr = 0;       // native full array pointer for +0x8C
extern "C" int cv_win_class = 0;     // 0x41D5D0/0x41D6A0 proof counters
extern "C" int cv_win_handle = 0;
extern "C" int cv_de50_hits = 0;
extern "C" int cv_e070_hits = 0;
// Menu-screen population proof: full host pointers kept aside because the guest
// dword fields at +0x15F8/+0x15FC/+0x15E8/+0x1604/+0x1610/+0x80/+0x90 are not all
// 8-aligned and cannot carry a 64-bit host pointer.
extern "C" void* cv_s47_screen = 0;    // the populated 0x47C4 main-menu screen
extern "C" void* cv_s47_15e8 = 0;      // 0x7D0 TCommandQueue subobject
extern "C" void* cv_s47_15f8 = 0;      // 0x1168 TCommSpeedControl subobject
extern "C" void* cv_s47_15fc = 0;      // 0x7F4 TSyncChecker subobject
extern "C" void* cv_s47_1604 = 0;      // 0x8 TDPlayErrorReporter subobject
extern "C" void* cv_s47_1610 = 0;      // 0x54C S423A70 subobject
extern "C" void* cv_s47_80 = 0;        // 0x7B0 game/options screen
extern "C" void* cv_s47_90 = 0;        // 0x5C0 options sub-screen
// Matched-UI entry counters (incremented inside the byte-exact bodies under
// MATCHED_NATIVE only, so the VC6 gate never sees them).
extern "C" int cv_ui_425650 = 0;
extern "C" int cv_ui_425680 = 0;
extern "C" int cv_ui_4256a0 = 0;
extern "C" int cv_ui_5200f0 = 0;
extern "C" int cv_ui_520410 = 0;
extern "C" int cv_ui_520cc0 = 0;
extern "C" int cv_ui_520dd0 = 0;
extern "C" int cv_ui_520e10 = 0;
extern "C" int cv_ui_520e50 = 0;
extern "C" int cv_ui_520e90 = 0;
extern "C" int cv_ui_520f50 = 0;
extern "C" int cv_ui_520ed0 = 0;
extern "C" int cv_ui_521090 = 0;
// Nonzero-field population counts computed after construction.
extern "C" int cv_screen47_pop = 0;
extern "C" int cv_screen7b0_pop = 0;
extern "C" int cv_screen5c0_pop = 0;
extern "C" int cv_e070_preset_entries = 0;
extern "C" int cv_cfg_sound = 0;

// Constructors/methods the menu-screen bodies call (mangled owner symbols).
#include "game/S47C4Screen.hpp"   // native path of 0x41DE50 calls Init_425750
#include "game/C_cluster_423AC0.hpp"
#include "ui/C_mouseptr.hpp"
#include "game/C_cluster_424BC0.hpp"   // TDPlayErrorReporter
#include "game/C_global_66451C.hpp"   // comm object (+0x1B0)
// 0x408650 is an empty ret-4 stub (COMDAT-folded; also RGE_Action_Object slot +0xB4);
// here it is a method of the screen object, not a RGE_Action_Object view.
#include "host/matched_pe_aliases.hpp"
#include "sim/C_cluster_5200F0.hpp"
// S520410: see sim/C_cluster_5200F0.hpp
#include "sim/C_cluster_520CE0.hpp"
#include "ui/C_cluster_4BDE90.hpp"   // TRegistry
extern void __cdecl sub_520120();
extern int __cdecl sub_5E4610(int a1);
extern int __cdecl sub_42FD00(int a1);

extern "C" int Native_GetSystemMetrics(int index);
extern "C" int Native_CreateWindow(int clsId);
extern "C" int Native_RegisterClass(void* wc);
extern "C" int Native_LoadIcon(int inst, char* name);
extern "C" int Native_SystemParameters(int action, int p0, void* p1, int p2);
extern "C" int Native_ShowWindow(int hwnd, int cmd);
extern "C" int Native_UpdateWindow(int hwnd);
extern "C" int Native_SetFocus(int hwnd);
extern "C" int Native_SetTimer(int hwnd, int id, int ms, void* proc);
extern "C" int Native_GlobalMemoryStatus(void* mem);
int __cdecl sub_41F8B0();        // matched display helper

extern int __cdecl sub_465270();
extern int g_664514;
extern int g_664518;
extern int g_65E3C0;

#include "gfx/C_cluster_462B50.hpp"

extern int g_6645c8;

// Subobject at 0x110 built by 0x4BDE90 (handles +0x00/+0x04/+0x08/+0x0C):
// TRegistry in ui/C_cluster_4BDE90.hpp (included above).

#include "crt/win32_imports.hpp"
extern unsigned char g_6642f0;
extern "C" int __stdcall Hook_473AE0(int a1, int a2, char* a3, int a4);   // unresolved callee at 0x473AE0

// 0x41C330 — base game destructor body: save the options to the registry,
// close the profile log, delete the owned subsystems, restore the screen-saver
// settings, close the help window and free the DLL / sound tables.
#ifndef MATCHED_NATIVE
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
class T41C330Del { public: virtual void Del(int flags); };
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
class T41C330Profile { public: void Save_464A30(char* name); void D_464980(); };
class T41C330Log { public: void D_4CFB00(); };
class T41C330Help { public: void D_45FA20(); };
class T41C330Mouse { public: void D_48A5D0(); };
#include "game/C_global_66451C.hpp"
#include "gfx/C_cluster_45DF20.hpp"   // folded: T41C330Map, TDraw4208F0, TDrawFC0
class T41C330Snd { public: void D_51EAE0(); };
class T41C330G50c { public: void D_438F00(); };
#include "game/C_cluster_422A40.hpp"   // folded: T41C330G524, T41EB60Obj
class T41C330Any { public: void D_4CFB00(); void D_464980(); void D_45FA20(); void D_48A5D0();
    void D_438F00(); void D_426110(); void D_422A40(); void D_45DE90(); void D_4BDF10(); void D_51EAE0(); };
class V41C330 {
public:
    void* vtbl;
    char pad_04[0x1c - 4];
    T41C330Profile* profile_1c;   // +0x1C
    T41C330Log* log_20;           // +0x20
    ProgInfo* cfg_24;           // +0x24
    void* hwnd_28;                // +0x28
    char pad_2c[0x34 - 0x2c];
    int pal_34;                   // +0x34
    void* handle_38;              // +0x38
    char pad_3c[0x54 - 0x3c];
    int spi_54;                   // +0x54
    int spi_58;                   // +0x58
    char pad_5c[0x68 - 0x5c];
    TDrawSystem* map_68;           // +0x68
    int dd_6c;                    // +0x6C
    char pad_70[0x78 - 0x70];
    short nsnd_78;                // +0x78
    char pad_7a[0x7c - 0x7a];
    T41C330Snd** snd_7c;          // +0x7C
    char pad_80[0x1b0 - 0x80];
    TCommunications_Handler* comm_1b0;        // +0x1B0
    char pad_1b4[0x1c8 - 0x1b4];
    T41C330Del* obj_1c8;          // +0x1C8
    T41C330Del* obj_1cc;          // +0x1CC
    char pad_1d0[0x1d4 - 0x1d0];
    TRegistry* reg_1d4;          // +0x1D4
    int mode_1d8;                 // +0x1D8
    char pad_1dc[0x1e8 - 0x1dc];
    T41C330Mouse* mouse_1e8;      // +0x1E8
    char pad_1ec[0x208 - 0x1ec];
    short nrec_208;               // +0x208
    char pad_20a[0x20c - 0x20a];
    int rec_20c;                  // +0x20C 12-byte records {obj, ?, ?}
    char pad_210[0x41c - 0x210];
    RGE_Game_World* world_41c;      // +0x41C
    char pad_420[0x9cc - 0x420];
    float speed_9cc;              // +0x9CC
    char pad_9d0[0xb48 - 0x9d0];
    int help_b48;                 // +0xB48
    char pad_b4c[0x108c - 0xb4c];
    float speed_108c;             // +0x108C
    int diff_1090;                // +0x1090
    char pad_1094[0x10a0 - 0x1094];
    T41C330Help* help_10a0;       // +0x10A0
    int M_409A10();               // 0x409A10 (RGE_Action_Bird method)
    char* Str_41C920(int id, char* buf, int len);   // 0x41C920 (slot +0x24, called directly)
    void Dtor_41C330();
};
typedef int (__cdecl *Sprintf3_41C330)(char* buf, const char* fmt, int n);
extern "C" int __cdecl sub_5FCE14_sprintf(char* buf, const char* fmt, ...);  // 0x5FCE14
extern int __cdecl sub_5FCA14_ftol();
extern void* g_664580;
extern void* g_664514_41C330;
extern void* g_6645c4_41C330;
#endif

#ifndef MATCHED_NATIVE
// 0x41CC10 — build an object from a saved file: name under the game
// directory (config +0xD44), or (a2) from the profile list's current entry;
// skip the version dword and let slot +0x38 read the rest.
extern "C" int __cdecl sub_5FCE14(char* buf, char* fmt, char* a, char* b);   // sprintf
class T41CC10List { public: int OpenScenario_465070(); };
class V41CC10 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13();
    virtual void* Load_38(int fd);
    virtual int Load_3C(int fd);
};
#endif

#ifndef MATCHED_NATIVE
class T41CCC0Obj {
public:
    virtual void Delete(int flags);
    virtual void v1();
    virtual void Save_08(int fd);
};
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#endif

#ifndef MATCHED_NATIVE
// 0x41CD20 / 0x41CD80 / 0x41CDE0 — factory slots: `new` the 0x14-byte
// 0x4CD320 / 0x4CD260 objects and the 0x19F4-byte 0x4CD5C0 object from a1.
class T4CD320 { public: char pad_00[0x14]; T4CD320(int a1); };
class T4CD260 { public: char pad_00[0x14]; T4CD260(int a1); };
class T4CD5C0 { public: char pad_00[0x19f4]; T4CD5C0(int a1, int a2); };
#endif

// Family at 0x41CE50: three forwards on the pointer field at +0x1c. Null gives
// -1 (M_41CE50) or 0 (M_41CE60); the arg-taking variant just forwards.
#include "gfx/T464FD0.hpp"
// T5BFBF0: see host/matched_pe_aliases.hpp
// T464D90: see host/matched_pe_aliases.hpp

class T49F620Result {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_0A();
    virtual void Vt_0B();
    virtual void Vt_0C();
    virtual void Vt_0D();
    virtual void Vt_0E();
    virtual void Vt_0F();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14(int a, int b);
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_1A();
    virtual void Vt_1B();
    virtual void Vt_1C();
    virtual void Vt_1D();
    virtual void Vt_1E();
    virtual void Vt_1F();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_2A();
    virtual void Vt_2B();
    virtual void Vt_2C();
    virtual void Vt_2D();
    virtual void Vt_2E();
    virtual void Vt_2F();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_3A();
    virtual void Vt_EC();
};

#ifndef MATCHED_NATIVE
// 0x41EB60 — shut the game objects down: the 0x664524 object, the panel
// system, the world's sounds (0x51FDD0(0)), the +0x8C sound table, slot
// +0x64, the +0x90 sound manager (its 5-entry name list first), the five
// sound ids, and the +0x80 screen (registry value saved, then deleted).
#include "game/C_cluster_422A40.hpp"   // folded: T41C330G524, T41EB60Obj
#include "types/ui/C_vt621F64.h"
#include "ui/C_cluster_51FB60.hpp"
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
class T41EB60Ent { public: ~T41EB60Ent(); };           // 0x520740
class T41EB60Mgr {
public:
    ~T41EB60Mgr();                                      // 0x520CE0
    int M_520FB0(int max, char (*names)[0x104], int* vals);
};
class T41EB60Scr { public: ~T41EB60Scr(); int Get_4A2060(); };   // 0x520120
class T41EB60Reg { public: void WriteInt_4BDF50(int a, const char* s, int v); };
extern TChatLog* g_664524_41EB60;   // 0x664524
#endif

#ifndef MATCHED_NATIVE
// 0x41ECF0 — build the +0x80 screen once: slots +0xA0 and +0xA8 (fail ->
// 0), hand it to every world sound (0x51FDD0), refresh the panel system
// (0x4A0000), give it to the 0x664524 object (0x422DE0), then slot +0xC4.
class TS41ECF0 { public: void Reload_51FDD0(void* screen); };
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630

// 0x41ED90 / 0x41EDE0 / 0x41EE80 — the +0x84 sound gate: read back its
// settings into +0x94..+0x1AC, apply them, and shut it down (saving the
// volume to the registry under 0x64D85C).
class T41ED90Gate {
public:
    char pad_00[0x254];
    int volume_254;               // +0x254
    void GetState_499A60(int* a, int* b, int* c, int* d, char* e, int* f, int* g);
    void Forget_499660();
    void PlayTrack_498F00(int a, int b, int c);
    void PlayRange_499020(int a, int b, int c, int d, int e);
    void PlayNamed_498F80(char* a, int b, int c);
    ~T41ED90Gate();               // 0x4988D0
};
struct T41ED90Fields {
    char pad_00[0x94];
    int f94, f98, f9c, fa0;       // +0x94..+0xA0
    char name_a4[0x1a8 - 0xa4];   // +0xA4
    int f1a8, f1ac;               // +0x1A8, +0x1AC
};
class TReg41EE80 { public: void WriteInt_4BDF50(int a, const char* s, int v); };
#define F41ED90 ((T41ED90Fields*)this)

#undef F41ED90

// 0x41F590 — factory: `new` the 0x1F4-byte 0x5E28B0 object.
class T5E28B0 { public: char pad_00[0x1f4]; T5E28B0(); };
#endif

#ifndef MATCHED_NATIVE
// 0x41F630 — select world player a1 (when in range): +0x94, then the map's
// 0x47C800 refresh.
#include "ui/C_vt6213C0.hpp"   // folded: T47C800_41F630
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630

// 0x41F710 — notify the +0x1B0 screen (0x42D2E0) and flag the world's +0x28
// byte.
class T42D2E0 { public: void TogglePause_42D2E0(); };
struct W41F710 { char pad_00[0x28]; unsigned char b28; };
#endif

#ifndef MATCHED_NATIVE
// 0x421320 — format the per-frame timing averages (+0x548.. totals divided
// by the +0x530 frame count, at least 1) into the +0x430 text.
typedef int (__cdecl *Sprintf421320)(char*, const char*, unsigned, unsigned,
    unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
#define U421320(o) (*(unsigned*)((char*)this + (o)))
#undef U421320
#endif

#ifndef MATCHED_NATIVE
// 0x4213F0 — fetch the 0xB0-byte options record from the +0x1B0 screen
// (0x42FB70) and apply it (0x421430) when the size matches.
#include "game/C_global_66451C.hpp"
#endif

// 0x4215B0 — read the game options (+0x924 block) back into a 0xB0-byte
// record (the caller passes it as an int) through the getters.
struct T4215B0Opts {
    float f00;                    // +0x00
    unsigned char b04;            // +0x04
    char name_05[0x80];           // +0x05
    unsigned char b85;            // +0x85
    unsigned char b86;
    unsigned char b87;
    unsigned char b88;
    unsigned char b89;
    unsigned char b8a;
    unsigned char b8b;
    unsigned char b8c;
    unsigned char b8d;
    unsigned char b8e;
    unsigned char b8f;
    unsigned char b90;            // +0x90
    unsigned char b91[9];         // +0x91
    unsigned char b9a;            // +0x9A
    unsigned char b9b;            // +0x9B
    unsigned char b9c[9];         // +0x9C
    unsigned char ba5;            // +0xA5
    unsigned char ba6;            // +0xA6
    char pad_a7;
    float fa8;                    // +0xA8
    unsigned char bac;            // +0xAC
};
#ifndef MATCHED_NATIVE
// 0x421430 — apply a 0xB0 options record (inverse of 0x4215B0). The setters
// take their byte as an int here (callers zero-extend): the five setters whose
// RGE_Base_Game declarations take a byte are called through a call-signature view.
class T421430Args : public RGE_Base_Game {
public:
    void M_421B10(int a, int b, int c);
    void Set9B0_421B50(int v);
    void Set9B1_421B70(int v);
    void Set9B2_421B80(int v);
    void Clear9B4_421BA0(int v);
};
#endif

// 0x438EB0 takes its arg through a member-call ABI at the field-owned object.
// 0x421A50 — tail-forward through the pointer at +0x1c.
class T464AF0 {
public:
    int Scan_464AF0();
};

// Family 0x421AD0/0x421AF0: two setters over the byte pair +0x9a9/+0x9aa;
// the first writes +0x9a9 then stores the (arg == 0) result at +0x9aa, the
// second swaps which byte gets what.

// sub_421860 (VA 0x421860, 0x11 bytes) - member: low bit of the byte at
// 0x9b5 + index.

// 0x421C70 — conditional one-argument thiscall on the field at +0x41c.
#include "engine-late/Tc5E3100.hpp"

// 0x421CB0 — tail-call through the vtable slot at +0xc8 of the field at +0x41c.
// Slot 0xc8/4 = 50 is the method tail-called by 0x421CB0.
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630

// sub_421CC0 (VA 0x421CC0, 0xC bytes) - member: tail-calls the object at +0x1c.
class T465070 {
public:
    void OpenScenario_465070();
};

// 0x421EC0 — early-exit cleanup: run the two 0x61C3xx callbacks when the
// +0x204 flag is set, dispatch the 0x66EA48 object's 0x49FFB0 method, mark
// +0x200 active, then forward the 0x61C308(0,0x7F00) result to +0x1F4.

#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0

#ifndef MATCHED_NATIVE
// 0x4221E0 — build the temporary 0x41CC10(a1, 0) object, read its +0x0C
// value and delete it (0 when none was built).
class T4221E0Obj { public: virtual void Delete(int flags); char pad_04[8]; int field_0c; };
#endif

// sub_422440 (VA 0x422440, 0x15 bytes) - member getter: dword at
// [+0x1b0]->+0x10e0, or -1 when null.

// 0x41DC10 — allocate the 0x110 context object with `new` (the CRT operator
// new at 0x5F8F60, operator delete at 0x5F90B0) and construct it from the
// config's +0x418 path; VC6 emits the EH frame because the constructor can
// throw and the unwind funclet frees the allocation. The built pointer goes to
// +0x1D4 and the function returns whether construction produced one.
#ifdef MATCHED_NATIVE
void* __cdecl operator new(size_t n)
#else
void* __cdecl operator new(unsigned int n)
#endif
{
    return new_5F8F60(n);
}
void __cdecl operator delete(void* p)
{
    free_5F90B0(p);
}

// 0x41DC80 — parse LOGDIR:/LOGNAME: out of the module path and build the
// 0xCEC logging/device object from the config's +0x518 path. The body keeps a
// 0x100 path buffer, uses 0x5FCB40 (bounded copy), 0x5FD7C3 (substring search)
// and the 0x5FD7A5/0x5FD716/0x5FD66E character walk into 0x651164/0x66955C, and
// finally constructs the 0x440A90 object at +0x1C8 (with +0x1D0 and 0x664540
// passed to its setters).
// Shared with Source/gfx/free_gfx.cpp: the 0xCEC object's constructor body is
// modelled there as Init_440A90 (0x440A90) and its setters SetToFile_440B40/SetToOutput_440B80/
// SetTimestamp_440BC0 are byte-verified members of the same class.
class S440B40 {
public:
    char pad_00[0xcec];
    S440B40();
    S440B40* Init_440A90();
    void SetToFile_440B40(int a1);
    void SetToOutput_440B80(int a1);
    void SetTimestamp_440BC0(int a1);
};
S440B40::S440B40()
{
    Init_440A90();
}
extern int g_664540;

// MATCH: the loops are plain `while (!ismbcspace_5FD716((unsigned char)*s) && *s)`
// with 0x5FD716 taking an unsigned int (the byte is zero-extended with
// xor/mov cl), CharUpperA is a real dllimport, the source path is field_24 and
// the S440B40 ctor stays defined in this TU (inlined `new`; with an
// out-of-TU ctor VC6 duplicates the epilogue into the `return 0` path).

// 0x41CF70 (slot +0x04) — the window/menu message pump. The original keeps a
// 7-dword MSG block, loops while the 0x664544 quit byte is clear, calls
// GetMessageA(hwnd 0) for the game screens when the +0x30/+0x1d8/+0x1b0 gate
// is active, and otherwise PeekMessageA(...,PM_REMOVE). Each message goes to
// TranslateMessageA + DispatchMessageA; idle path drives the +0xD0 slot, the
// message path the +0xCC slot, and WM_QUIT clears the 0x6645C8 latch. It
// returns the MSG wParam left in the block.
// Native/guest behaviour for the +0x1B0 subobject's aliveness probe.
int T41B0::M_42D210()
{
    return 1;
}

// 0x41CF70 (slot +0x04) — the menu message pump. The original reads the
// 0x61C2DC/0x61C2E0 dispatch/translate slots into ebp/edi, keeps a seven-dword
// message block in the local frame, handles the 0x664544 hold byte and the
// +0x1D8 mode 4/2 special path, then alternates GetMessage / PeekMessage. The
// guest-exact VC6 branch uses the absolute guest IAT addresses so the
// compiler emits the same absolute memory operands; the native branch reads the
// host-installed trampoline arrays.
// 0x41CF70 (slot +0x04) — the menu message pump. The original reads the
// 0x61C2DC/0x61C2E0 dispatch/translate slots into ebp/edi, keeps a seven-dword
// message block in the local frame, handles the 0x664544 hold byte and the
// +0x1D8 mode 4/2 special path, then alternates GetMessage / PeekMessage. The
// guest-exact VC6 branch uses the absolute guest IAT addresses so the compiler
// emits the same absolute memory operands; the native branch reads the
// host-installed trampoline arrays.
// MATCH (VC6 branch): real user32 dllimports (VC6 caches Translate/Dispatch in
// edi/ebp), a typed 7-field MSG, and one natural if / else-if / else loop.
// NOTE: in a standalone one-function scratch TU this exact body cross-jumps the
// two Translate/Dispatch tails (240 vs 243 bytes); it only matches in this TU
// (presumably the in-TU T41B0::M_42D210 body / TU context), so keep it here.
#ifndef MATCHED_NATIVE
struct TMsg41CF70 {
    void* hwnd;
    unsigned message;
    int wParam;
    int lParam;
    unsigned time;
    int ptx;
    int pty;
};
#endif

// Host-side pointer helpers used by the WIP bring-up bodies. The native build
// keeps the 32-bit guest field offsets, so scalar store/gather helpers are
// explicit; the config and registry contexts themselves live in native side
// globals because the truncated guest dwords cannot hold host pointers.
static char* Cfg() { return (char*)(cv_config_ptr != 0 ? cv_config_ptr : 0); }
static int CfgI(int off) { char* c = Cfg(); return c != 0 ? *(int*)(c + off) : 0; }
static short CfgS(int off) { char* c = Cfg(); return c != 0 ? *(short*)(c + off) : 0; }
static float CfgF(int off) { char* c = Cfg(); return c != 0 ? *(float*)(c + off) : 0.0f; }
static TRegistry* Regctx() { return (TRegistry*)cv_regctx; }
static int RegGet(int which, const char* name)
{
    TRegistry* r = Regctx();
    if (r == 0)
        return -1;
    return r->ReadInt_4BE080(which, name);
}
static int RegSet(int which, const char* name, int v)
{
    TRegistry* r = (TRegistry*)cv_regctx;
    if (r == 0)
        return 0;
    return r->WriteInt_4BDF50(which, name, v);
}

// The 0x47C4 / 0x7B0 screen shells (0x5C0 is TSound_Driver). Constructed now through the
// reconstructed 0x425750 / 0x5200F0 entry bodies plus the byte-exact setters.
struct TScreen47C4 { char pad[0x47c4]; };
struct TScreen7B0  { char pad[0x7b0]; };

// 0x41D5D0 — register the window class. The guest-exact VC6 branch reads the
// +0x24 block through its guest pointer, builds the WNDCLASS-style block, and
// invokes the 0x61C2D0/0x61C2D4 slots as absolute guest IAT memory operands
// (`ADDR` casts), which is what the original `call dword ptr [0x61C2...]`
// bytes require. The native branch uses the host WNDCLASS build plus
// Native_LoadIcon/Native_RegisterClass (headless no-op WndProc) because the
// guest pointer/words are not dereferenceable in the native image. MATCH_FUNC
// (152 bytes): the byte gate is exact.
static int __stdcall HeadlessWndProc(void* hwnd, unsigned msg, int wp, int lp)
{
    (void)hwnd; (void)msg; (void)wp; (void)lp;
    return 0;
}
struct TWndClassA {
    unsigned style;
    void* proc;
    int clsExtra;
    int wndExtra;
    void* hInst;
    void* icon;
    void* cursor;
    void* brush;
    char* menu;
    char* cls;
};

// 0x41D670 — the static window procedure (0x41D5D0 stores it as the
// class's WndProc): forward (hwnd, msg, wparam, lparam) to the app object's
// vtable slot +0x08.
typedef int (__stdcall* T41D670Fn)(void* obj, int a1, int a2, int a3, int a4);
class T41D670Target {
public:
    char pad_00[8];
    T41D670Fn slot_08;            // +0x08 dispatch slot
};
class T41D670Obj {
public:
    T41D670Target* field_0;       // +0x00 slot table
};

// 0x41D6A0 (slot +0x080) — create the main window. It probes GetSystemMetrics
// (0/1) into width/height, picks the extended style from the +0x24 config block
// (0x2CA0000 sized to the configured 0x8E4/0x8E8 when the sizes differ, else
// 0x82080000 sized to the metrics), calls the 0x61C398 CreateWindowEx slot, then
// runs the two 0x61C38C/0x61C2C4 rect probes with the 0x61C2C8 SetWindowPos
// correction, the 0x61C2FC/0x61C2CC/0x61C300 show/focus path when +0x894 is set,
// publishes +0x28/0x2C and 0x664528, and calls the panel system 0x49FE60.
// Matched once the user32 calls were real dllimports (GetSystemMetrics cached in
// edi), the window/client rects typed TRect41D6A0 and every call re-reading
// field_28 / field_24 (the calls clobber them). The native branch keeps the
// Native_CreateWindow flow and skips the raw guest slots.
extern void __cdecl Hook_49FE60Noop();
#ifndef MATCHED_NATIVE
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
#define CFG41D6A0 ((char*)progInfo_24)
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif

// 0x41D7F0 (slot +0x84) — draw-system setup after window creation. When config
// +0x89C (fullscreen) is set, GetDC(0)/GetDeviceCaps(BITSPIXEL)/ReleaseDC
// rejects < 8 bpp with +0x60 = 0x13. Then 0x66EA48->M_49FED0, `new` the 0x4B8
// draw system (ctor 0x45DDB0, EH frame) at +0x68, EnumModes_45DF20(cfg +0x894), and
// probe the configured mode via M_45E2C0(cfg +0x8E4, 0, 8), falling back to
// 800x600, 1024x768, then 1280x1024 (the original probes the last one with a
// width of 0x400 — kept as is). Open_45E4C0(hinst, hwnd, +0x34, fullscreen?2:1,
// cfg+0x894?2:1, w, h, cfg+0x8A0 != 0) opens the device; then the 0x66EA48
// palette chain (0x49FE00, 0x49FB60 -> +0x34), +0x6C = draw +0x0C with
// Fill_460180(0,0), Present_45EF10(0) and 0x66EA48->M_49FF20; returns 1. The native
// build keeps the old success contract (the guest draw system is not built).
#ifndef MATCHED_NATIVE
#include "gfx/C_cluster_45DF20.hpp"
class S45EA60 { public: void Present_45EF10(int* a1); void Clear_45EA60(); };
#include "gfx/TDrawArea.hpp"
// The 0x4B8 draw system at +0x68 (ctor 0x45DDB0).
class T41D7F0Draw {
public:
    char pad_00[0xc];
    void* field_0c;                 // +0x0C primary draw area
    char pad_10[0x4b8 - 0x10];
    T41D7F0Draw();
    int M_45E2C0(int w, int a2, int bpp);
    int Open_45E4C0(int inst, int hwnd, int pal, char fullscreen, char mode,
                 int w, int h, int flag);
};
T41D7F0Draw::T41D7F0Draw()
{
    ((TDrawSystem*)this)->Init_45DDB0();
}
#endif

// 0x41DAA0 — post-window startup chain. WIP success contract.
// 0x48A410's 0x268 registry/edit object; the real ctor is lifted, so the stub
// below keeps a non-trivial hook ctor to preserve the original VC6 EH frame.
// 0x48A6F0 (its five-argument setup) and 0x41F920 (the +0x1E8-based teardown)
// are modelled as success-contract stubs here; 0x41F920 itself is matched in
// Source/app/C_cluster_48B300_member_1E8.cpp (RGE_Base_Game::M_41F920).
extern void __cdecl Hook_41DAA0Ctor(void* p, int a1);
class T48A410 {
public:
    char pad_00[0x268];
    T48A410(int a1);
    int M_48A6F0(int a1, int a2, int a3, int a4, int a5);
};
T48A410::T48A410(int a1)
{
    Hook_41DAA0Ctor(this, a1);
}
void __cdecl Hook_41DAA0Ctor(void* p, int a1)
{
    (void)p; (void)a1;
}
int T48A410::M_48A6F0(int a1, int a2, int a3, int a4, int a5)
{
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 1;
}

// 0x41DBA0 — UI theme/text init. WIP success contract.
// 0x422980 — constructor-like method of the 0x12C menu screen object that
// 0x41DBA0 allocates; it zeroes +0x04/+0x2C blocks, builds the 0x198 child at
// +0x128 and seeds the 0x54 block. Still a minimal stub body here (the real
// construction is lifted), but the call shape below is the original ctor call.
class T422980 {
public:
    char pad_00[0x12c];
    T422980(int a1);
    ~T422980();
};
extern void __cdecl Hook_422980Init(void* p, int a1);
T422980::T422980(int a1)
{
    Hook_422980Init(this, a1);
}
void __cdecl Hook_422980Init(void* p, int a1)
{
    (void)p; (void)a1;
}

// 0x41DBA0 (slot +0x098) — allocate the 0x12C object and construct it with the
// window handle at +0x28, store the constructed pointer at 0x664524, and report
// whether construction succeeded. `new` reproduces the original VC6 EH frame
// and the operator-new/ctor/free-unwind sequence.

#ifndef MATCHED_NATIVE
// ---- 0x41DE50 / 0x41E070 / 0x41BC80 support (VC6 match path only) ---------
// Layout view of RGE_Base_Game for the three bring-up slots: typed fields at the
// original offsets plus the full 87-slot vtable shape (slot 3 takes an int,
// slot 86 = +0x158), so the bodies read this->field directly and call the
// virtual slots by offset without changing the shared class declaration.
struct Rect16_425750 { int a, b, c, d; };
struct CfgApp {
    char pad0[0x410]; int f410;
    char pad1[0x878 - 0x414]; char opt_878; char pad1b[3]; int f87c;
    char pad2[0x88c - 0x880]; int f88c;
    char pad3[0x8a8 - 0x890]; int f8a8;
    char pad4[0x8cc - 0x8ac]; int f8cc; int f8d0; int f8d4;
    char pad5[0x8e0 - 0x8d8]; short w8e0;
    char pad6[0x8f4 - 0x8e2]; int f8f4; short w8f8; short w8fa; int f8fc;
    Rect16_425750 r900;
    char pad7[0xd44 - 0x910]; char path_d44[0xf4e - 0xd44];
    char name_f4e[0x105]; char name_1053[0x105]; char name_1158[0x20a];
    char name_1362[4];
};
class T425750 {                     // 0x47C4 main-menu screen
public:
    char pad[0x47c4];
    T425750(int hwnd, char opt, int obj, Rect16_425750 r);   // 0x425750
    void M_408650(int unused);
    void M_425650(int a1);
    void M_425680(int a1);
    void M_4256A0(int a1);
    void M_42FD00(int a1);
};
class T438ED0 { public: char pad[0xe5c]; T438ED0(T425750* s); };
class T5E4610 { public: void SetGame_5E4610(T425750* s); };
class T5200F0 {                     // 0x7B0 game/options screen
public:
    char pad[0xc]; int fc; char pad2[0x7b0 - 0x10];
    T5200F0(int hwnd, char* name);  // 0x5200F0
    ~T5200F0();                     // 0x520120
    int M_520400();
    void M_520410(int v, int b);
};
class T462B50 { public: char pad[0x274]; T462B50(); };
class T4647C0 { public: char pad[0x11c]; T4647C0(char* s); };
class T4CFAC0 { public: char pad[0x10c]; T4CFAC0(char* s); };
struct MemStatApp { unsigned long dwLength, dwMemoryLoad, dwTotalPhys, dwAvailPhys, dwTotalPageFile, dwAvailPageFile, dwTotalVirtual, dwAvailVirtual; };
extern double __cdecl CpuSpeed_4BD830();                           // 0x4BD830, returns in ST0
extern "C" void* __cdecl sub_5FCE01_fopen(const char* name, const char* mode); // 0x5FCE01
class AppView {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int a1);
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual int v30(); virtual int v31();
    virtual int v32(); virtual int v33(); virtual int v34(); virtual int v35();
    virtual void v36(); virtual void v37(); virtual int v38(); virtual int v39();
    virtual int v40(); virtual int v41(); virtual int v42(); virtual int v43();
    virtual int v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual int v63(int a1, int a2, int a3, int a4);
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual int v85(); virtual void v86();
    char pad04[0x1c - 4];
    T4647C0* f1c;                   // +0x1C
    T4CFAC0* f20;                   // +0x20
    CfgApp* cfg_24;                 // +0x24
    void* hwnd_28;                  // +0x28
    int f2c;                        // +0x2C
    char pad30[0x54 - 0x30];
    int f54;                        // +0x54 SPI mouse 0x10
    int f58;                        // +0x58 SPI 0x53
    char pad5c[0x60 - 0x5c];
    int field_60;                   // +0x60 bring-up error code
    int f64;                        // +0x64 timer id
    char pad68[0x80 - 0x68];
    T5200F0* f80;                   // +0x80
    char pad84[0x90 - 0x84];
    TSound_Driver* f90;          // +0x90 sound manager
    char pad94[0x1b0 - 0x94];
    T425750* screen_1b0;            // +0x1B0
    int f1b4, f1b8, f1bc, f1c0, f1c4;
    char pad1c8[0x1d4 - 0x1c8];
    TRegistry* reg_1d4;               // +0x1D4
    char pad1d8[0x315 - 0x1d8];
    char dll_315[0x41c - 0x315];    // +0x315
    T5E4610* f41c;                  // +0x41C
    char pad420[0x9cc - 0x420];
    float f9cc;                     // +0x9CC
    char pad9d0[0x9e0 - 0x9d0];
    int f9e0;                       // +0x9E0
    char pad9e4[0xb48 - 0x9e4];
    int fb48;                       // +0xB48
    char padb4c[0xb50 - 0xb4c];
    char preset_b50[5][0x104];      // +0xB50
    int f1064[5];                   // +0x1064
    char blk_1078[0x108c - 0x1078]; // +0x1078
    float f108c;                    // +0x108C
    int f1090;                      // +0x1090
    // 0x409A10 is a RGE_Action_Bird method reached on this object.
    int M_409A10();
};
#define APPV ((AppView*)this)
// ---------------------------------------------------------------------------
#endif

#ifndef MATCHED_NATIVE
// 0x41E000 — tear down what 0x41DE50 built: delete the 0x66450C object
// (0x438F00 dtor) and the +0x1B0 screen (0x426110 dtor, also clearing
// 0x664520), then rebuild through slot +0x9C.
class T438ED0_41E000 { public: ~T438ED0_41E000(); };     // 0x438F00
class T425750_41E000 { public: ~T425750_41E000(); };     // 0x426110
#endif

// 0x41E2D0 (slot +0x60) — music/sound object setup. Gated on config +0x8A4:
// read the registry volume (0x64D85C); at or below -9900 disable +0x8A4 and
// destroy the +0x84 object. Otherwise, if +0x84 is unset, pick the mode from
// config +0x8AC/+0x8B0/+0x8B4/+0x8B8 (1/2/3/4, default 1), format the path from
// +0x210 and config +0xF4E, `new` the 0x3FC 0x498700 object, try 0x498DC0(2)
// then (3) in mode 1, and apply the volume through 0x498E00.
#ifndef MATCHED_NATIVE
class T498700 {
public:
    char pad0[0x114]; int f114; char pad1[0x248 - 0x118]; int f248; char pad2[0x3fc - 0x24c];
    T498700(char mode, int a, void* hwnd, void* p80, char* path);   // 0x498700
    ~T498700();                                                      // 0x4988D0
    int SetMode_498DC0(int a);
    void SetVolume_498E00(int vol, int a);
};
typedef int (__cdecl *Sprintf4E2D0)(char* buf, const char* fmt, char* a, char* b);
struct AppE2D0 {
    void* vt;
    char pad04[0x24 - 4];
    ProgInfo* cfg_24;                // +0x24
    void* hwnd_28;                  // +0x28
    char pad2c[0x80 - 0x2c];
    void* f80;                      // +0x80
    T498700* f84;                   // +0x84
    char pad88[0x1d4 - 0x88];
    TRegistry* reg_1d4;               // +0x1D4
    char pad1d8[0x210 - 0x1d8];
    char dir_210[0x100];            // +0x210
};
#endif

// 0x41E4A0 — dialogue/panel bootstrap. WIP success contract.
// 0x51E7F0's 0x1C entry object: three of them are installed into the array at
// +0x7C. The real constructor is lifted, so the shape below uses a non-trivial
// stub ctor to keep the original VC6 EH frame on each `new`.
extern void __cdecl Hook_51E7F0Ctor(void* p, char* a1, int a2);
class T51E7F0 {
public:
    char pad_00[0x1c];
    T51E7F0(char* a1, int a2);
};
T51E7F0::T51E7F0(char* a1, int a2)
{
    Hook_51E7F0Ctor(this, a1, a2);
}
void __cdecl Hook_51E7F0Ctor(void* p, char* a1, int a2)
{
    (void)p; (void)a1; (void)a2;
}

// 0x41E5D0 — font/panel construction. WIP success contract.
// 0x520720 is the real matched init method of the 0x20 entry object; the stub
// ctor below forwards to it so the native bring-up builds real entries while
// the original VC6 EH frame is preserved on `new`. 0x5207B0 (the entry cleanup)
// is still lifted and gets a no-op stub.
#include "sim/C_cluster_520720.hpp"
#include "sim/C_cluster_5207B0.hpp"
extern void __cdecl Hook_41E5D0Ctor(void* p, int a1, char* a2, int a3);
class T41E5D0Entry {
public:
    char pad_00[0x20];
    T41E5D0Entry(int a1, char* a2, int a3);
};
T41E5D0Entry::T41E5D0Entry(int a1, char* a2, int a3)
{
    Hook_41E5D0Ctor(this, a1, a2, a3);
}
void __cdecl Hook_41E5D0Ctor(void* p, int a1, char* a2, int a3)
{
    ((C_cluster_520720*)p)->M_520720(a1, (int)(size_t)a2, a3);
}
// Native-only: a body visible to VC6 lets it prove the 0x41E5D0 cleanup loop
// cannot throw and drop the original's final EH-state (-1) store.
#ifdef MATCHED_NATIVE
void C_cluster_5207B0::M_5207B0(int a1, int a2, int a3)
{
    (void)a1; (void)a2; (void)a3;
}
#endif

// 0x41EA60 — post-screen init. WIP success contract.
// 0x4B9B30 constructs the 0x7E4 dialog object and installs vtable 0x622F54; its
// real body is matched in Source/ui/free_ui.cpp, so the stub ctor below only
// keeps the VC6 EH frame by calling an external hook (the hook is empty here).
extern void __cdecl Hook_41EA60Ctor(void* p, char* a1);
class T41EA60Dialog {
public:
    char pad_00[0x7e4];
    T41EA60Dialog(char* a1);
    int M_4B9B60(int a1, int a2, int a3, int a4);
};
T41EA60Dialog::T41EA60Dialog(char* a1)
{
    Hook_41EA60Ctor(this, a1);
}
void __cdecl Hook_41EA60Ctor(void* p, char* a1)
{
    (void)p; (void)a1;
}
int T41EA60Dialog::M_4B9B60(int a1, int a2, int a3, int a4)
{
    (void)a1; (void)a2; (void)a3; (void)a4;
    return 1;
}

// Minimal shapes of the shared owner classes whose matched methods are called
// from 0x41EA60: the 0x49F770 registration manager (the 0x422420 +0x420
// marker is RGE_Base_Game::Mark_422420).

// 0x41E760 (slot +0xA4) — basegame::setup_fonts. +0x208 = 0x24 fonts,
// +0x20C = calloc(0x24, 0xC) table of {font, aveCharWidth, height}; get the DC
// of the +0x6C draw area (0x45FE50 with the "basegame::setup_fonts" tag), and
// for each index build the font through 0x41EEE0(dc, id, flag) (id table in
// the switch; index 5 has none), select it, GetTextMetricsA, store font /
// tmAveCharWidth / tmHeight + (tmExternalLeading ? : 1), restore the old
// object; release the DC (0x45FEA0) and return 1 (0 when calloc or the DC
// fail). The native build keeps the old success contract.
// Byte-exact. The SIB operand order of the three table stores ([off+base])
// depends on the calloc call reading the +0x208 count field rather than a
// literal 0x24, even though the pushed constants are identical.
#ifndef MATCHED_NATIVE
#include "gfx/TDrawArea.hpp"
struct TTextMetric41E {
    int height, ascent, descent, intLeading, extLeading, aveWidth, maxWidth,
        weight, overhang, aspX, aspY;
    char first, last, def, brk, italic, under, strike, pitch, charset;
};
struct TFontEntry41E { int font; int aveWidth; int height; };
extern "C" __declspec(dllimport) int __stdcall SelectObject(int dc, int obj);
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(int dc, TTextMetric41E* tm);
#endif

// 0x420D10 — window child/scroll init. WIP success contract.
// 0x45EDE0's owner object, shared with Source/gfx/free_gfx.cpp: only the two
// pair fields and the four-argument method are needed by 0x420D10.
#include "gfx/C_cluster_45DF20.hpp"   // S45EDE0 (display device view)

#ifndef MATCHED_NATIVE

// 0x420E40 — palette message: a plain device forwards to 0x45EE80 after an
// InvalidateRect; else realize the current panel's (or the +0x34) palette on
// the window DC, repaint when it changed, then forward to the device.
class T420E40Panel { public: void* Pal_4A3CE0(); };

// 0x420F20 — after slot +0x13C succeeds, refresh the +0x6C draw area
// (0x460180(0, 0)) and the +0x68 device (0x45EF10(0)).
class T420F20Area { public: void Fill_460180(int a1, int a2); };

#endif

// 0x422340's 0x208 screen/state object: the ctor at 0x45F8E0 and the two
// member calls at 0x45FB60/0x45FA20 are still lifted, so this TU models the
// class shape with a non-trivial ctor (to keep the original VC6 EH frame) and
// success-contract stubs. M_45FB60 returns 1 here so the native bring-up takes
// the original success branch.
extern void __cdecl Hook_422340Ctor(void* p, char* a1, int a2);
class T422340Screen {
public:
    char pad_00[0x208];
    T422340Screen(char* a1, int a2);
    int M_45FB60(int a1, int a2, int a3, int a4, int a5);
    void M_45FA20();
};
T422340Screen::T422340Screen(char* a1, int a2)
{
    Hook_422340Ctor(this, a1, a2);
}
void __cdecl Hook_422340Ctor(void* p, char* a1, int a2)
{
    (void)p; (void)a1; (void)a2;
}
int T422340Screen::M_45FB60(int a1, int a2, int a3, int a4, int a5)
{
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 1;
}
void T422340Screen::M_45FA20()
{
}

// 0x421FC0 (slot +0x58) — resize the game surface to w x h. No-op when the
// +0x6C dimensions already match. Full-screen draw mode (+0x68 bytes 0x3C/0x3D
// == 2): hide the cursor, rebuild the draw area via 0x45E7E0(w,h,8) and set
// 0x6645AC. Windowed: refuse sizes above the display (CreateICA "DISPLAY"),
// pick the popup or overlapped style at +0x3C, SetWindowPos, and grow the
// window by the non-client border until the client rect is w x h. Both paths
// end in the 0x66EA48 0x49F960 notification.
#ifndef MATCHED_NATIVE
typedef TRect RectFC0;    // GetWindowRect/GetClientRect/SetWindowPos declared above
struct TDimFC0 { char pad0[0x18]; int w; int h; };
class T48A610 { public: void Detach_48A610(); };
class AppFC0 {
public:
    void* vt;
    char pad04[0x28 - 4];
    void* hwnd_28;                  // +0x28
    char pad2c[0x3c - 0x2c];
    long style_3c;                  // +0x3C
    char pad40[0x68 - 0x40];
    TDrawSystem* draw_68;              // +0x68
    TDimFC0* dim_6c;                // +0x6C
    char pad70[0x1e8 - 0x70];
    T48A610* f1e8;                  // +0x1E8
};
#endif

// 0x4222C0 — play sound `id` from the +0x8C sound table: 0 without a table
// or entry, else set its two parameters (0x520C10, 0x520BE0) and return the
// 0x520A80(1) play result.
#ifndef MATCHED_NATIVE
class TSound4222C0 {
public:
    void SetPan_520C10(int a1);
    void SetVolume_520BE0(int a1);
    int Play_520A80(int a1);
};
#endif

// 0x41F0C0 — CD check (config +0x408 enables it; else 1). With a1 > 0: count
// the slots 1..9 where the +0x1B0 object's 0x42D580(slot) == 2 and this
// object's 0x421860(slot-1) holds, and return a1 <= count * cfg +0x40C.
// Otherwise 1 when 0x66456C is set; else read the CD root from the registry
// (+0x1D4 -> 0x4BE010 with 0x64D83C), require GetDriveTypeA == DRIVE_CDROM
// and GetVolumeInformationA, and return whether the volume label equals
// config +0x2FD (0x5FF460 _stricmp).
#ifndef MATCHED_NATIVE
class S42D580 { public: int M_42D580(int a1); };
#endif

// 0x465270 — DirectPlay version gate. DirectPlayCreate(GUID_NULL copy) and
// QueryInterface for IID 0x62E378 (either failing returns 0), release the
// first interface, then read dplayx's VS_FIXEDFILEINFO (GetModuleHandleA,
// GetModuleFileNameA, GetFileVersionInfoSizeA, GlobalAlloc/Lock,
// GetFileVersionInfoA, VerQueryValueA "\\"), format it with 0x5FCE14
// ("DPlay Version found: %d.%d.%d.%d") and accept > 5.x, 5.0 >= .2046,
// 4.8+, 4.7 > .0.177, 4.6 >= .3.516, or exactly 1.2.3.12. Releases the
// queried interface and returns the flag.
#ifndef MATCHED_NATIVE
struct TGuid465 { unsigned long d1; unsigned short d2; unsigned short d3; unsigned char d4[8]; };
extern TGuid465 g_642f88;      // GUID_NULL
extern TGuid465 g_62e378;      // DirectPlay interface IID probed
class TDPlay465 {
public:
    virtual long __stdcall QueryInterface(TGuid465* iid, void** out);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
// Called through the 0x5ECE26..0x5ECE4A import thunks, so not dllimport.
extern "C" long __stdcall DirectPlayCreate(TGuid465* guid, TDPlay465** dp, void* outer);
extern "C" unsigned long __stdcall GetFileVersionInfoSizeA(char* file, unsigned long* handle);
extern "C" int __stdcall GetFileVersionInfoA(char* file, unsigned long handle,
                                             unsigned long len, void* data);
extern "C" int __stdcall VerQueryValueA(void* block, char* sub, void** buf, unsigned int* len);
#endif
int sub_465270();   // moved to Source/gfx/rge_game_info.cpp

// Support for 0x420450: callees already matched in other TUs (duplicated as
// minimal declarations so the mangled symbols resolve), the guest tick stamp,
// the guest stats-table pointer and the 0x66EA48 accessor owner.
extern int g_664550;                  // last accepted tick stamp (0xFA gate)
#include "ui/C_pnl_btn.hpp"   // TButtonPanel::M_5C6880

#ifndef MATCHED_NATIVE
#pragma warning(default: 4035)
#endif

// 0x4205E0 (slot +0xD4) — mouse-move handler: with +0x2C set, poke the +0x1E8
// cursor object (0x48B5B0 when 0x48A870 reports it active, else 0x48B000(0))
// if +0x74 is set and +0x1F8 clear; unpack the message (0x41F780), forward
// it to slot +0x114 and run slot +0xD0. Always returns 1.
#ifndef MATCHED_NATIVE
#include "types/ui/C_cluster_48ACF0.h"
#endif

#ifndef MATCHED_NATIVE
// 0x4206A0 — key message: latch the key, repeat count and the Ctrl/Alt/Shift
// states; Alt+Alt/Space/F10 on our window is eaten while not minimized
// (option +0x894); Esc on the named top panel returns to the capture panel
// and resets the comm object's screens; then slot +0x118 handles the key.
extern int g_664304_4206A0;       // 0x664304 key
extern int g_664300_4206A0;       // 0x664300 repeat count
extern int g_6642fc_4206A0;       // 0x6642FC Ctrl down
extern int g_6642f8_4206A0;       // 0x6642F8 Alt down
extern int g_6642f4_4206A0;       // 0x6642F4 Shift down
#include "types/game/C_global_669558.h"
class V4206A0 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63();
    virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67();
    virtual void s68(); virtual void s69();
    virtual int Key_118(int key, int count, int ctrl, int alt, int shift);   // +0x118
};
#endif

// 0x4208F0 — WM_PAINT/frame body (returns BOOL, four ignored-ish args; a1 is
// the hwnd for the final InvalidateRect). State 1 only validates. Otherwise
// runs 0x41F470 (stats slot 5), waits up to 100 ms on the +0x68 draw
// surface's GetBltStatus(DDGBS_CANBLT) in game states 4/6/7 (clearing +0x1F0
// on timeout), refreshes the 0x6645C4 +0x80 screen (slot 10), redraws the
// +0x1E8 mouse pointer, presents through the 0x66EA48 object or 0x41F540
// (slot 2), runs the once-a-second slot 80/82 hooks, flips (slot 3), and on
// the 0x6645AC cursor-change flag re-applies the pointer/class cursor.
// ---- 0x4208F0 paint/frame handler ----------------------------------------
#ifndef MATCHED_NATIVE
class T4208F0Upd { public: void M_5204C0(); void Set_520500(); };   // +0x80 child of 0x6645C4
class T4208F0Ptr { public: void Erase_48B300(); void Draw_48B000(int a1); void Reattach_48A670(int a1); void Enable_48B4F0(); };   // +0x1E8 mouse pointer
class TDDSurf4208F0 {
public:
    virtual void __stdcall Vt_00(); virtual void __stdcall Vt_01(); virtual void __stdcall Vt_02();
    virtual void __stdcall Vt_03(); virtual void __stdcall Vt_04(); virtual void __stdcall Vt_05();
    virtual void __stdcall Vt_06(); virtual void __stdcall Vt_07(); virtual void __stdcall Vt_08();
    virtual void __stdcall Vt_09(); virtual void __stdcall Vt_0A(); virtual void __stdcall Vt_0B();
    virtual void __stdcall Vt_0C();
    virtual long __stdcall GetBltStatus(unsigned long flags);
};
class TSink4208F0 {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(int a1);
    virtual void Vt_09(); virtual void Vt_0A(); virtual void Vt_0B(); virtual void Vt_0C();
    virtual void Vt_0D(); virtual void Vt_0E(); virtual void Vt_0F(); virtual void Vt_10();
    virtual void Vt_11(); virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14();
    virtual void Vt_15();
};

#endif

// ---- 0x420FA0 per-second timing roll-over --------------------------------
// Thirty 0x20-byte timing slots live at +0x554 (slot 0 = whole frame, the
// 0x41C800 accumulator adds into .cur). Every unfrozen slot moves cur->last,
// cur2->last2 and restamps; the frame slot's last becomes the wall time since
// its stamp (or the summed slots). Slot 4 = frame minus summed, slot 9 =
// slot 2 minus slots 6+7; +0x548/+0x550/+0x54C become per-second rates of the
// +0x530/+0x538/+0x534 counters, slot 81 is dispatched, and with the 0x66457C
// timing log open on game state 4 one line of per-frame averages is written.
// Then the counters move to +0x53C..+0x544 and reset.
#ifndef MATCHED_NATIVE
struct TStat420FA0 {
    unsigned long cur;            // +0x00
    unsigned long last;           // +0x04
    unsigned long stamp;          // +0x08
    int sum;                      // +0x0C, counts toward the summed total
    int frozen;                   // +0x10
    int pad14;                    // +0x14
    unsigned long cur2;           // +0x18
    unsigned long last2;          // +0x1C
};
struct TVal420FA0 { char pad[8]; int v; };
struct TPlayer420FA0 { char pad[0x78]; TVal420FA0* a; TVal420FA0* b; };
struct TWorld420FA0 { char pad[0x10]; int f10; char pad14[0x48 - 0x14]; short count; char pad4a[2]; TPlayer420FA0** list; };
struct TApp420FA0 {
    char pad_00[0x41c];
    TWorld420FA0* world;          // +0x41C
    char pad_420[0x530 - 0x420];
    unsigned long n530;           // +0x530 frame counter
    unsigned long n534;           // +0x534
    unsigned long n538;           // +0x538
    unsigned long prev53c;        // +0x53C
    unsigned long prev540;        // +0x540
    unsigned long prev544;        // +0x544
    unsigned long rate548;        // +0x548
    unsigned long rate54c;        // +0x54C
    unsigned long rate550;        // +0x550
    TStat420FA0 st[30];           // +0x554
};
extern int __cdecl sub_5FD58E_fprintf(void* f, const char* fmt, ...);   // 0x5FD58E
extern int __cdecl sub_5FD481_fflush(void* f);                       // 0x5FD481

#endif

// ---- 0x41FAC0 window/message handler -------------------------------------
// The original receives the owning TRIBE_Game object as its first stack
// argument (0x5BB240 pushes the object together with hwnd/msg/wp/lp), so it is
// a free __stdcall handler rather than a thiscall slot. The message payload is
// spread across four ints: hwnd, msg, wParam, lParam.
class TRIBE_Game;   // sim/C_vt62C1E0.hpp (derives from RGE_Base_Game)
#ifdef MATCHED_NATIVE
class S45EA60 { public: void Clear_45EA60(); };
#endif
#include "ui/C_cluster_498F00.hpp"

// DefWindowProcA, IsIconic, IsWindow, GetFocus, GetParent, GetKeyState, GetWindowThreadProcessId:
// crt/win32_imports.hpp (the VC6 body calls them through the IAT and caches the
// GetWindowThreadProcessId slot in ebp, so they are dllimport).
extern "C" void __stdcall sub_45E930(void* obj);
extern "C" void __stdcall sub_45E8F0(void);
extern "C" void __stdcall sub_45F6F0(int a1, int a2, int a3);
extern "C" void __stdcall sub_48A610(void);
extern "C" void __stdcall sub_461CE0(int a1, int a2);

// vtable target reached through the 0x66EA48 accessor's +0x48 slot and the
// occasional key notification at +0xEC.
class TMsgSink41 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual int Vt_18(int hwnd, int msg, int wp, int lp);   // +0x48
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();   // +0xEC
};

// The owning 0x61DF78/0x62C1E0 message-target vtable. Only the slots this
// handler reaches are given real signatures; the placeholders preserve the
// +0x00..+0x10C offsets.
class TWinProcObj {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();   // +0xB8 recenter helper
    virtual void Vt_47();   // +0xBC restore helper
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();   // +0xD0 no-arg refresh
    virtual int Vt_53(int hwnd, int msg, int wp, int lp);  // +0xD4 mouse
    virtual int Vt_54(int hwnd, int msg, int wp, int lp);  // +0xD8
    virtual int Vt_55(int hwnd, int msg, int wp, int lp);  // +0xDC key/char
    virtual int Vt_56(int hwnd, int msg, int wp, int lp);  // +0xE0
    virtual int Vt_57(int hwnd, int msg, int wp, int lp);  // +0xE4
    virtual int Vt_58(int hwnd, int msg, int wp, int lp);  // +0xE8
    virtual int Vt_59(int hwnd, int msg, int wp, int lp);  // +0xEC focus
    virtual int Vt_60(int hwnd, int msg, int wp, int lp);  // +0xF0 activate
    virtual int Vt_61(int hwnd, int msg, int wp, int lp);  // +0xF4
    virtual int Vt_62(int hwnd, int msg, int wp, int lp);  // +0xF8
    virtual int Vt_63(int hwnd, int msg, int wp, int lp);  // +0xFC size
    virtual int Vt_64(int hwnd, int msg, int wp, int lp);  // +0x100
    virtual int Vt_65(int hwnd, int msg, int wp, int lp);  // +0x104
    virtual int Vt_66(int hwnd, int msg, int wp, int lp);  // +0x108 close
    virtual int Vt_67(int hwnd, int msg, int wp, int lp);  // +0x10C destroy
};

static int WinTime() { return g_61C3C8 != 0 ? (int)g_61C3C8() : 0; }

// 0x41FAC0 — window-procedure message dispatcher for the 0x61DF78/0x62C1E0
// object. The 0x66EA48 accessor's +0x48 slot gets first refusal (it consumes
// WM_MOUSEMOVE/WM_SIZE payloads); panes at +0x80/+0x84 also receive every
// message. The handler then classifies hwnd/msg/wParam/lParam through the full
// WM_ switch: key and char messages (+0xDC), mouse messages (+0xD4/+0xD8),
// activate (+0xF0 with the +0xB8/+0xBC helpers and 0x6645A8 cursor latch),
// focus (+0xEC), close (+0x108), destroy (+0x10C), size (+0xFC), set/window
// position (+0xE0..+0x104), and the 0x664508/0x6645C0/0x6645A8/0x66454C/
// 0x664550/0x6645AC globals. Unhandled routes return DefWindowProcA.
// VC6 path: byte-exact. The EH frame comes from the WM_KEYUP (PrintScreen /
// Ctrl+F12) `new` of the 0x20-byte 0x520720 object. Order-sensitive details:
// the GetWindowThreadProcessId pair must be one comparison with the lParam
// call on the left (that is what caches the IAT slot in ebp and spills hwnd),
// and the shared single epilogue only appears when compiled in this full TU
// (a one-function scratch TU clones the EH epilogue into every return).
// MATCHED_NATIVE keeps the earlier host body below.
#ifndef MATCHED_NATIVE
class T461CE0 { public: void Snapshot_461CE0(int a1, int a2); };
class TDraw41FA {
public:
    void Restore_45E930();
    void Clear_45EA60();
    void Clear_45E8F0();
    void M_45F6F0(int a1, int a2, char* a3);
};
class TKeyDlg41FA {
public:
    TKeyDlg41FA(void* owner, char* text, int id);   // 0x520720
    ~TKeyDlg41FA();                                 // 0x520740
    int M_5207B0(int a1, int a2, int a3);
    void Play_520A80(int a1);
    int pad[8];
};
class T48A610w { public: void Detach_48A610(); };

#endif

#include "engine-late/C_vt62D238.hpp"

#include "ui/C_vt622368.hpp"   // folded: T4207F0Player
#include "game/C_global_66451C.hpp"
extern int g_6645b0;

// ---- RGE_Base_Game members moved from app/free_app.cpp (address order) ----

class Td41c330 {
public:
    void Other_41c330();
};

// 0x41C800 — per-slot 32-byte stats block, accumulate and update high-water.
struct S41C800Stats {
    char pad_00[0x554];
    unsigned accumulated;        // 0x554
    char pad_558[0x568 - 0x558];
    unsigned last;               // 0x568
    unsigned high_water;         // 0x56c
};

// 0x41EFE0 — six-argument dialog font setup. Retrieve the dialog text into
// buf[0x100] through vtable slot +0x24 (0x65,buf,0x100), convert its charset
// byte via the matched 0x5FD067, build the 0x3C-byte LOGFONT-like font
// (height = -g_61C1A4(a3,0x60,0x48); width/escapement/orientation 0; weight
// a4; italic a6; underline 0; strikeout a5; charset the converted byte;
// out/clip precision 0; quality/pitch 2; facename copied from a2), then pass
// &font to g_61C03C.
class T41EFE0Font {
public:
    int lfHeight;                 // +0x00
    int lfWidth;                  // +0x04
    int lfEscapement;             // +0x08
    int lfOrientation;            // +0x0C
    int lfWeight;                 // +0x10
    unsigned char lfItalic;       // +0x14
    unsigned char lfUnderline;    // +0x15
    unsigned char lfStrikeOut;    // +0x16
    unsigned char lfCharSet;      // +0x17
    unsigned char lfOutPrecision; // +0x18
    unsigned char lfClipPrecision;// +0x19
    unsigned char lfQuality;      // +0x1A
    unsigned char lfPitchAndFamily; // +0x1B
    char lfFaceName[0x20];        // +0x1C
};

// sub_41F5F0 (VA 0x41F5F0, 0x11 bytes) - member: calls the global function
// pointer 0x61C2F4 with (field_28, 0x10, 0, 0).

// 0x41F6A0 — 12-byte record table lookup.

// sub_41F6E0 (VA 0x41F6E0) - member getter over the int array at +0x8c, bounded
// by the signed word count at +0x88; 0 when null/out of range.

// 0x41F840 — validated short index into a record's pointer array.

// 0x41F880 — search a fixed nine-entry integer slot set.

// 0x41FAA0 — forward an int through the object at +0x1e8.
class T48B3C0 {
public:
    int Other_48B3C0(int a1);
};

#undef F41ED90
#undef U421320
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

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
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt, char* s);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, char* s);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, int* a, int* b, int* c, int* d,
                                 int* e, int* g, int* h);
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
typedef void (__cdecl* TLog5CA)(int log, int lvl, const char* fmt, int a, int b, int c, int d, int e);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, int a);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt);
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
char* __cdecl AiPath_5CEC20(char* out, char* name);
void __cdecl sub_556D50(int skip, int useTable, int table);
// WIP: frame, flow and registers match; only diff: the `size = 0` arm after a
// failed fseek(f,0,SEEK_SET) is jump-threaded into the else write block (ours
// lays that block out there); the original keeps `xor eax,eax; mov [size],eax;
// jmp test` and puts the write block at the end. Tried && / do-while / goto /
// ?: (gives neg/sbb) / helper / long size / separate fread local; permute: none.

#ifndef MATCHED_NATIVE
#ifndef MATCHED_NATIVE
char* __cdecl AiPath_5CEC20(char* out, char* name);   // moved to Source/engine-late/tribe_world_5CE750.cpp
#endif
#endif

extern int g_65e2a8, g_65e2a0, g_65e298, g_65e290;   // "1.14".."1.17" (compared as dwords)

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

// The +0x6C store goes through a pointer local: that raises its scheduler
// priority so it lands right after the +0x94 word store, ahead of the
// `lea edi`/`xor eax` of the +0xD4 clear, as in the original.
MATCH_FUNC(0x5E28B0)
TWorld_5E28B0::TWorld_5E28B0()
    : ids_ac(0), field_b0(0), id_count_b4(10000), neg_ids_b8(0), field_bc(1), neg_id_count_c0(1000),
      base_ms_114(2), scaled_ms_118(2), field_11c(-1), field_194(-1), field_198(0),
      paths_19c(0), path_count_1d0(0), next_path_id_1d4(1), effects_1d8(0), effect_count_1dc(0),
      field_1e0(1), obj_1e4(0)
{
    int i;
    g_7726b8 = 0;
    obj_70 = 0;
    obj_74 = new TNew4872D0(this);
    effects_1d8 = new TNew46A700();
    obj_1e4 = new TNew43FAB0();
    ids_ac = (int*)new_5F8F60(id_count_b4 * 4);
    for (i = 0; i < id_count_b4; i++)
        ids_ac[i] = 0;
    neg_ids_b8 = (int*)new_5F8F60(neg_id_count_c0 * 4);
    for (i = 0; i < neg_id_count_c0; i++)
        neg_ids_b8[i] = 0;
    g_772274 = (int)ids_ac;
    sound_count_38 = 0;
    sounds_3c = 0;
    sprite_count_40 = 0;
    sprites_44 = 0;
    player_count_48 = 0;
    players_4c = 0;
    wait_start_1e8 = 0;
    wait_ms_1ec = 0;
    stop_time_1f0 = 0;
    entry_count_50 = 0;
    entries_54 = 0;
    tbl_rows_5c = 0;
    tbl_60 = 0;
    tbl_64 = 0;
    color_count_78 = 0;
    colors_7c = 0;
    sim_68 = 0;
    curr_player_94 = 1;
    {
        void** p = &obj_6c;
        *p = 0;
    }
    field_58 = 0;
    map_34 = 0;
    world_time_10 = 0;
    old_world_time_14 = 0;
    world_time_delta_18 = 0;
    delta_sec_a8 = 0;
    field_1c = 0;
    last_tick_20 = 0;
    game_speed_24 = 0;
    resync_28 = 0;
    field_80 = 0;
    field_84 = -2;
    random_seed_90 = 0xe;
    field_a4 = 0;
    game_state_29 = 2;
    game_over_2a = 0;
    sound_cycle_2c = 0;
    sprite_cycle_30 = 0;
    turn_player_d0 = 0;
    for (i = 0; i < 9; i++)
        player_time_d4[i] = 0;
    lists_f8[0] = new TNew499CA0();
    lists_f8[1] = new TNew499CA0();
    lists_f8[2] = new TNew499CA0();
    lists_f8[3] = new TNew499CA0();
    lists_f8[4] = new TNew499CA0();
    lists_f8[5] = new TNew499CA0();
    lists_f8[6] = new TNew499CA0();
    fixed_8c = 0;
    obj_70 = new TNew524360(this);
    ClearPaths_5EADE0();
    ClearEffects_5EAF10();
    autosave_n_184 = 0;
    autosave_120[0] = 0;
    objs_18c = 0;
    obj_count_190 = 0;
}

MATCH_FUNC(0x5E2CC0)
void RGE_Base_Game::M_5E2CC0(int a, int b)
{
    (void)a; (void)b;
}

MATCH_FUNC(0x5E2CD0)
RGE_Game_World* RGE_Game_World::D_5E2CD0(int flags)
{
    ((Td5e2cf0*)this)->Other_5e2cf0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5E2CF0)
TWorld_5E2CF0::~TWorld_5E2CF0()
{
#ifndef MATCHED_NATIVE
    RGE_Game_World* w = (RGE_Game_World*)this;
    int i;
    if (w->obj_70) {
        delete (TDel5243A0*)w->obj_70;
        w->obj_70 = 0;
    }
    if (w->obj_74) {
        delete (TDel4872F0*)w->obj_74;
        w->obj_74 = 0;
    }
    if (w->sim_68) {
        delete (TDelV2*)w->sim_68;
        w->sim_68 = 0;
    }
    w->Shutdown_5E4660();
    if (w->obj_1e4) {
        delete (TDel4378C0*)w->obj_1e4;
        w->obj_1e4 = 0;
    }
    w->ClearEffects_5EAF10();
    if (w->effects_1d8) {
        delete (TDelV0*)w->effects_1d8;
        w->effects_1d8 = 0;
    }
    delete (TDel499CC0*)w->lists_f8[0];
    delete (TDel499CC0*)w->lists_f8[1];
    delete (TDel499CC0*)w->lists_f8[2];
    delete (TDel499CC0*)w->lists_f8[3];
    delete (TDel499CC0*)w->lists_f8[4];
    delete (TDel499CC0*)w->lists_f8[5];
    delete (TDel499CC0*)w->lists_f8[6];
    if (w->entries_54) {
        for (i = 0; i < w->entry_count_50; i++) {
            if (w->entries_54[i]) {
                delete (TDelV0*)w->entries_54[i];
                w->entries_54[i] = 0;
            }
        }
        free_5F90B0(w->entries_54);
        w->entries_54 = 0;
    }
    if (w->tech_58) {
        delete (TDelV0*)w->tech_58;
        w->tech_58 = 0;
    }
    if (w->map_34) {
        delete (TDelV0*)w->map_34;
        w->map_34 = 0;
    }
    if (w->sprites_44) {
        for (i = 0; i < w->sprite_count_40; i++)
            delete (TDel5255B0*)w->sprites_44[i];
        free_5F90B0(w->sprites_44);
        w->sprites_44 = 0;
    }
    if (w->sounds_3c) {
        for (i = 0; i < w->sound_count_38; i++)
            delete (TDel51FCB0*)w->sounds_3c[i];
        free_5F90B0(w->sounds_3c);
        w->sounds_3c = 0;
    }
    if (w->tbl_60) {
        for (i = 0; i < w->tbl_rows_5c; i++) {
            if (w->tbl_60[i]) {
                free_5F90B0(w->tbl_60[i]);
                free_5F90B0(w->tbl_64[i]);
            }
        }
        free_5F90B0(w->tbl_60);
        free_5F90B0(w->tbl_64);
        w->tbl_60 = 0;
        w->tbl_64 = 0;
    }
    if (w->colors_7c) {
        for (i = 0; i < w->color_count_78; i++)
            delete (TDelV0*)w->colors_7c[i];
        free_5F90B0(w->colors_7c);
        w->colors_7c = 0;
    }
    if (w->ids_ac) {
        free_5F90B0(w->ids_ac);
        w->ids_ac = 0;
        g_772274 = 0;
    }
    if (w->neg_ids_b8) {
        free_5F90B0(w->neg_ids_b8);
        w->neg_ids_b8 = 0;
    }
    if (g_7726bc) {
        fclose_5FCD00(g_7726bc);
        g_7726bc = 0;
    }
    w->ClearPaths_5EADE0();
    if (w->objs_18c) {
        for (i = 0; i < w->obj_count_190; i++)
            delete (TDel58A150*)w->objs_18c[i];
        free_5F90B0(w->objs_18c);
        w->objs_18c = 0;
        w->obj_count_190 = 0;
    }
#endif
}

// 0x5E3090 — reset the clocks, turn state and per-player times.
MATCH_FUNC(0x5E3090)
void RGE_Game_World::Reset_5E3090()
{
    world_time_10 = 0;
    old_world_time_14 = 0;
    world_time_delta_18 = 0;
    delta_sec_a8 = 0;
    field_1c = 0;
    last_tick_20 = 0;
    resync_28 = 0;
    next_id_80 = 0;
    turn_player_d0 = 0;
    for (int i = 0; i < 9; i++)
        player_time_d4[i] = 0;
}

// 0x5E30D0 — slot +0x108: when `on`, (re)initialise every sound (0x5200A0).
MATCH_FUNC(0x5E30D0)
void RGE_Game_World::InitSounds_5E30D0(char on)
{
    if (on)
        for (int i = 0; i < sound_count_38; i++)
            sounds_3c[i]->Stop_5200A0();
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
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
MATCH_FUNC(0x5E3100)
void Tc5E3100::Other_5E3100(int v)
{
    if (map_34 != 0)
        ((RGE_Map*)map_34)->SetByte_47C1F0(v);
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
MATCH_FUNC(0x5E3120)
void Tc5E3120::Other_5E3120(int v)
{
    if (map_34 != 0)
        ((RGE_Map*)map_34)->SetByte_47C200(v);
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

// 0x5E3140 — slot +0x14: sounds from a text file ("%hd %hd" count / lines,
// then "%hd" index + the 0x51FA70 sound per line).
MATCH_FUNC(0x5E3140)
char RGE_Game_World::LoadSoundsText_5E3140(char* name)
{
    void* f = fopen_5FCE01(name, "r");
    if (f) {
        short n;
        if (fscanf_5FE1FC(f, "%hd %hd", &sound_count_38, &n) != -1) {
            sounds_3c = (RGE_Sound**)calloc_5F8FF0(sound_count_38, 4);
            for (short i = 0; i < n; i++) {
                short id;
                if (fscanf_5FE1FC(f, "%hd", &id) != -1)
                    sounds_3c[id] = (RGE_Sound*)new TWorldSoundNew(f, id);
            }
        } else {
            sound_count_38 = 0;
            sounds_3c = 0;
        }
        fclose_5FCD00(f);
    }
    return 1;
}

// 0x5E3280 — slot +0x04: the +0x60/+0x64 tables from a text file (row
// count / width, then per row its index, column count and per column the
// "%f" +0x60 value and the four "%d" +0x64 record ints, +4 first).
MATCH_FUNC(0x5E3280)
char RGE_Game_World::LoadTablesText_5E3280(char* name)
{
    void* f = fopen_5FCE01(name, "r");
    if (f) {
        if (fscanf_5FE1FC(f, "%hd %hd", &tbl_rows_5c, &tbl_cols_5e) != -1) {
            tbl_60 = (int**)calloc_5F8FF0(tbl_rows_5c, 4);
            tbl_64 = (int**)calloc_5F8FF0(tbl_rows_5c, 4);
            for (short i = 0; i < tbl_rows_5c; i++) {
                short row;
                short n;
                if (fscanf_5FE1FC(f, "%hd %hd", &row, &n) != -1) {
                    tbl_60[row] = (int*)calloc_5F8FF0(tbl_cols_5e, 4);
                    tbl_64[row] = (int*)calloc_5F8FF0(tbl_cols_5e, 16);
                    for (short j = 0; j < n; j++) {
                        short col;
                        fscanf_5FE1FC(f, "%hd", &col);
                        fscanf_5FE1FC(f, "%f", &tbl_60[row][col]);
                        fscanf_5FE1FC(f, "%d", &tbl_64[row][col * 4 + 1]);
                        fscanf_5FE1FC(f, "%d", &tbl_64[row][col * 4]);
                        fscanf_5FE1FC(f, "%d", &tbl_64[row][col * 4 + 2]);
                        fscanf_5FE1FC(f, "%d", &tbl_64[row][col * 4 + 3]);
                    }
                }
            }
        } else {
            tbl_rows_5c = 0;
            tbl_60 = 0;
            tbl_64 = 0;
        }
        fclose_5FCD00(f);
    }
    return 1;
}

// 0x5E3470 — the colors from a text file ("%hd %hd" count / lines, then
// "%hd" index + the 0x423380 color per line).
MATCH_FUNC(0x5E3470)
char RGE_Game_World::LoadColorsText_5E3470(char* name)
{
    void* f = fopen_5FCE01(name, "r");
    if (f) {
        short n;
        if (fscanf_5FE1FC(f, "%hd %hd", &color_count_78, &n) != -1) {
            colors_7c = (RGE_Color_Table**)calloc_5F8FF0(color_count_78, 4);
            for (short i = 0; i < n; i++) {
                short id;
                if (fscanf_5FE1FC(f, "%hd", &id) != -1)
                    colors_7c[id] = (RGE_Color_Table*)new TWorldColor(f, id);
            }
        } else {
            color_count_78 = 0;
            colors_7c = 0;
        }
        fclose_5FCD00(f);
    }
    return 1;
}

// 0x5E35B0 — the sprites from a text file (as 0x5E3470 with the 0x525300
// sprite per line); every index left empty gets a blank 0x525010 sprite.
MATCH_FUNC(0x5E35B0)
char RGE_Game_World::LoadSpritesText_5E35B0(char* name)
{
    void* f = fopen_5FCE01(name, "r");
    if (f) {
        short n;
        if (fscanf_5FE1FC(f, "%hd %hd", &sprite_count_40, &n) != -1) {
            sprites_44 = (RGE_Sprite**)calloc_5F8FF0(sprite_count_40, 4);
            short i;
            for (i = 0; i < n; i++) {
                short id;
                if (fscanf_5FE1FC(f, "%hd", &id) != -1)
                    sprites_44[id] = (RGE_Sprite*)new TWorldSpriteNew(f, id, sounds_3c);
            }
            for (short j = 0; j < n; j++)
                if (sprites_44[j] == 0)
                    sprites_44[j] = (RGE_Sprite*)new TWorldSpriteNew(j);
        } else {
            sprite_count_40 = 0;
            sprites_44 = 0;
        }
        fclose_5FCD00(f);
    }
    return 1;
}

// 0x5E3740 — slot +0x20: flag 0 entries are base entries (0x497DA0).
MATCH_FUNC(0x5E3740)
void RGE_Game_World::LoadEntry_5E3740(short id, short flag, void* src)
{
    if (flag == 0)
        entries_54[id] = new TWorldEntry(src);
}

// 0x5E37B0 — the entries from a text file ("%hd %hd" count / lines, then
// "%hd %hd" index and flag, loaded by slot +0x20).
MATCH_FUNC(0x5E37B0)
char RGE_Game_World::LoadEntriesText_5E37B0(char* name)
{
    void* f = fopen_5FCE01(name, "r");
    if (f) {
        short n;
        if (fscanf_5FE1FC(f, "%hd %hd", &entry_count_50, &n) != -1) {
            entries_54 = (TWorldEntry**)calloc_5F8FF0(entry_count_50, 4);
            for (short i = 0; i < n; i++) {
                short id;
                short flag;
                if (fscanf_5FE1FC(f, "%hd %hd", &id, &flag) != -1)
                    LoadEntry_020(id, flag, f);
            }
        } else {
            entry_count_50 = 0;
            entries_54 = 0;
        }
        fclose_5FCD00(f);
    }
    return 1;
}

// 0x5E3880 — the +0x18C objects from a text file: "%d" table size, "%d"
// line count, then per line "%d %d" (index, unused) and the 0x58A200 load.
// The file is not closed.
MATCH_FUNC(0x5E3880)
char RGE_Game_World::LoadObjsText_5E3880(char* name)
{
    void* f = fopen_5FCE01(name, "r");
    if (f && fscanf_5FE1FC(f, "%d", &obj_count_190) != -1) {
        objs_18c = (TWorld18C**)calloc_5F8FF0(obj_count_190, 4);
        int n = 0;
        if (fscanf_5FE1FC(f, "%d", &n) != -1) {
            for (int i = 0; i < n; i++) {
                int id;
                int x;
                if (fscanf_5FE1FC(f, "%d %d", &id, &x) != -1) {
                    objs_18c[id] = new TWorld18C;
                    objs_18c[id]->LoadText_58A200(f, sprites_44, sounds_3c);
                }
            }
        }
    }
    return 1;
}

// 0x5E39C0 — per-entry data from a text file: "%hd" entry count, then per
// entry its index, the value for slot +0x0C, a line count and per line two
// "%hd %hd" values handed to slot +0x10.
MATCH_FUNC(0x5E39C0)
char RGE_Game_World::LoadEntryText_5E39C0(char* name)
{
    void* f = fopen_5FCE01(name, "r");
    if (f) {
        short n;
        short v;
        short b;
        short a;
        if (fscanf_5FE1FC(f, "%hd", &n) != -1) {
            for (short i = 0; i < n; i++) {
                short id;
                if (fscanf_5FE1FC(f, "%hd", &id) != -1) {
                    fscanf_5FE1FC(f, "%hd", &v);
                    entries_54[id]->SetCount_00c(v);
                    fscanf_5FE1FC(f, "%hd", &v);
                    for (short j = 0; j < v; j++) {
                        if (fscanf_5FE1FC(f, "%hd %hd", &a, &b) != -1)
                            entries_54[id]->LoadText_010(f, a, sprites_44, sounds_3c, b);
                    }
                }
            }
        }
        fclose_5FCD00(f);
    }
    return 1;
}

MATCH_FUNC(0x5E3AF0)
void RGE_Game_World::LoadTech_5E3AF0(char* name)
{
#ifndef MATCHED_NATIVE
    tech_58 = (int)new TWorldTechNew(name);
#endif
}

// 0x5E3B50 — slot +0x28: the map (0x47B840; a2 is unused), then its 0x480AD0.
MATCH_FUNC(0x5E3B50)
void RGE_Game_World::LoadMap_5E3B50(char* a1, char* a2, char* a3, char* a4, short a5, short a6, short a7,
                                RGE_Sound** sounds, char* a9)
{
    map_34 = (RGE_Map*)new TWorldMapNew(a1, a3, a4, a5, a6, a7, sounds);
    map_34->LoadTerrainObjects_480AD0(a9);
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
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
MATCH_FUNC(0x5E3BE0)
void RGE_Game_World::M_5E3BE0(int a, int b, int c, int d)
{
    map_34->Make_008(a, b, c, d);
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

// 0x5E3C00 — slot +0x00: init from a text file: seventeen names and three
// shorts, then the text loaders (slots +0x04..+0x24), the map (+0x28) and
// slot +0x2C.
MATCH_FUNC(0x5E3C00)
char RGE_Game_World::Init_5E3C00(void* f)
{
    char s1[24], s2[24], s3[24], s4[24], s5[24], s6[24], s7[24], s8[24], s9[24];
    char s10[24], s11[24], s12[24], s13[24], s14[24], s15[24], s16[24], s17[24];
    short h1, h2, h3;
    fscanf_5FE1FC(f, "%s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %hd %hd %hd",
                  s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11, s12, s13, s14, s15, s16, s17,
                  &h1, &h2, &h3);
    LoadTables_004(s1);
    Load_018(s2);
    LoadSounds_014(s3);
    Load_01c(s8);
    Load_008(s9);
    Load_00c(s10);
    Load_010(s11);
    Load_024(s12);
    LoadMap_028(s4, s5, s6, s7, h1, h2, h3, sounds_3c, s13);
    Load_02c(s14, s15, s16, s17);
    return 1;
}

// 0x5E3D90 — slot +0xC0: init from the text file `in_name` (slot +0x00),
// then slot +0xF4 with `out_name` (the FIRST argument: the old "volatile
// reload" diff was the original reading arg 1, not arg 2).
MATCH_FUNC(0x5E3D90)
char RGE_Game_World::Load_5E3D90(char* out_name, char* in_name)
{
    void* f = fopen_5FCE01(in_name, "r");
    if (f) {
        Init_000(f);
        fclose_5FCD00(f);
        Save_0f4(out_name);
        return 1;
    }
    return 0;
}

// 0x5E3DE0 — slot +0x30: flag 0 entries are base entries (0x497E90), then
// their slot +0x04 load with the sprite and sound tables.
MATCH_FUNC(0x5E3DE0)
char RGE_Game_World::LoadEntry_5E3DE0(int fd, short id, char flag)
{
    if (flag == 0) {
        entries_54[id] = new TWorldEntry(fd);
        entries_54[id]->Load_004(fd, sprites_44, sounds_3c);
    }
    return 1;
}

// 0x5E3E70 — slot +0x34: reads the entry count (+0x50), allocates the
// +0x54 table and loads each entry through slot +0x30 with its flag byte.
MATCH_FUNC(0x5E3E70)
char RGE_Game_World::LoadEntries_5E3E70(int fd)
{
    rge_read_4BE980(fd, &entry_count_50, 2);
    if (entry_count_50 > 0)
    {
        entries_54 = (TWorldEntry**)calloc_5F8FF0(entry_count_50, 4);
        for (short i = 0; i < entry_count_50; i++)
        {
            char flag;
            rge_read_4BE980(fd, &flag, 1);
            LoadEntry_030(fd, i, flag);
        }
    }
    return 1;
}

// 0x5E3EE0 — reads a rows x cols table pair (+0x60 dwords, +0x64 16-byte
// records); a row is present when its stored pointer is non-zero.
MATCH_FUNC(0x5E3EE0)
void RGE_Game_World::Load_5E3EE0(int fd)
{
    rge_read_4BE980(fd, &tbl_rows_5c, 2);
    rge_read_4BE980(fd, &tbl_cols_5e, 2);
    if (tbl_rows_5c > 0 && tbl_cols_5e > 0)
    {
        tbl_60 = (int**)calloc_5F8FF0(tbl_rows_5c, 4);
        tbl_64 = (int**)calloc_5F8FF0(tbl_rows_5c, 4);
        rge_read_4BE980(fd, tbl_60, tbl_rows_5c * 4);
        rge_read_4BE980(fd, tbl_64, tbl_rows_5c * 4);
        for (int i = 0; i < tbl_rows_5c; i++)
        {
            if (tbl_60[i])
            {
                tbl_60[i] = (int*)calloc_5F8FF0(tbl_cols_5e, 4);
                tbl_64[i] = (int*)calloc_5F8FF0(tbl_cols_5e, 16);
                rge_read_4BE980(fd, tbl_60[i], tbl_cols_5e * 4);
                rge_read_4BE980(fd, tbl_64[i], tbl_cols_5e * 16);
            }
        }
    }
}

// 0x5E3FD0 — reads the color count (+0x78) and builds each color (0x423260).
MATCH_FUNC(0x5E3FD0)
void RGE_Game_World::LoadColors_5E3FD0(int fd)
{
    rge_read_4BE980(fd, &color_count_78, 2);
    if (color_count_78 > 0)
    {
        colors_7c = (RGE_Color_Table**)calloc_5F8FF0(color_count_78, 4);
        for (int i = 0; i < color_count_78; i++)
            colors_7c[i] = (RGE_Color_Table*)new TWorldColor(fd);
    }
}

// 0x5E4070 — reads the sound count (+0x38) and builds each sound (0x51FB60).
MATCH_FUNC(0x5E4070)
void RGE_Game_World::LoadSounds_5E4070(int fd, int a2)
{
    rge_read_4BE980(fd, &sound_count_38, 2);
    sounds_3c = (RGE_Sound**)calloc_5F8FF0(sound_count_38, 4);
    for (int i = 0; i < sound_count_38; i++)
        sounds_3c[i] = (RGE_Sound*)new TWorldSoundNew(fd, field_a4);
}

// 0x5E4110 — reads the sprite count (+0x40) and the presence table, builds
// each present sprite (0x525080), then links them (0x525610).
MATCH_FUNC(0x5E4110)
void RGE_Game_World::LoadSprites_5E4110(int fd)
{
    int i;
    rge_read_4BE980(fd, &sprite_count_40, 2);
    sprites_44 = (RGE_Sprite**)calloc_5F8FF0(sprite_count_40, 4);
    rge_read_4BE980(fd, sprites_44, sprite_count_40 * 4);
    for (i = 0; i < sprite_count_40; i++)
    {
        if (sprites_44[i])
            sprites_44[i] = (RGE_Sprite*)new TWorldSpriteNew(fd, sounds_3c, colors_7c);
    }
    for (i = 0; i < sprite_count_40; i++)
    {
        if (sprites_44[i])
            sprites_44[i]->Link_525610(sprites_44);
    }
}

// 0x5E41F0 — slot +0x110: the +0x6C object (0x4CD5C0).
MATCH_FUNC(0x5E41F0)
void RGE_Game_World::Init6C_5E41F0(int a1, int a2)
{
    obj_6c = (T5E5CF0Obj6C*)new TWorld6CNew(a1, a2);
}

// 0x5E4250 — slot +0x10C: the +0x6C object (0x4CD4D0).
MATCH_FUNC(0x5E4250)
void RGE_Game_World::Init6C_5E4250(RGE_Game_World* w)
{
    obj_6c = (T5E5CF0Obj6C*)new TWorld6CNew(w);
}

// 0x5E42B0 — slot +0x4C: the map (0x47B730) over the sound table.
MATCH_FUNC(0x5E42B0)
void RGE_Game_World::LoadMap_5E42B0(int fd, int a2)
{
    map_34 = (RGE_Map*)new TWorldMapNew(fd, sounds_3c, 1);
}

// 0x5E4320 — slot +0x50: the +0x58 object (0x462500).
MATCH_FUNC(0x5E4320)
void RGE_Game_World::Load58_5E4320(int fd)
{
    tech_58 = (int)new TWorld58New(fd);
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
#define P5CD(i) (((T5CD1C0Player**)players_4c)[i])
MATCH_FUNC(0x5E4380)
void RGE_Game_World::LoadEntries_5E4380(int arg)
{
    LoadEntries_5E3E70(arg);
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

// 0x5E4390 — slot +0x58: the 0x25C4-byte sim object (0x43A380).
MATCH_FUNC(0x5E4390)
void RGE_Game_World::LoadSim_5E4390(int fd, int a2)
{
    sim_68 = (C_cluster_43D450*)new TWorldSimNew(this, a2);
}

// 0x5E43F0 — slot +0x5C: load the world body: tables, colors, sounds,
// sprites, map, +0x58, the +0x18C objects (0x58A160 each present one),
// then slot +0x54 and the sim (slot +0x58) with the game object a3.
MATCH_FUNC(0x5E43F0)
void RGE_Game_World::Load_5E43F0(int fd, int a2, int a3)
{
    game_0c = (T5E5CF0Game*)a3;
    Load_040(fd);
    LoadColors_03c(fd);
    LoadSounds_044(fd, a2);
    LoadSprites_048(fd);
    LoadMap_04c(fd, a2);
    Load58_050(fd);
    rge_read_4BE980(fd, &obj_count_190, 4);
    objs_18c = (TWorld18C**)calloc_5F8FF0(obj_count_190, 4);
    for (int i = 0; i < obj_count_190; i++) {
        char flag;
        rge_read_4BE980(fd, &flag, 1);
        if (flag) {
            objs_18c[i] = new TWorld18C;
            objs_18c[i]->Load_58A160(fd, sprites_44, sounds_3c);
        }
    }
    Load_054(fd);
    LoadSim_058(fd, a3);
}

MATCH_FUNC(0x5E4520)
char RGE_Game_World::Load_5E4520(char* dir, int a, int b)
{
    field_a4 = a;
    next_id_80 = 0;
    int fd = rge_open_4BE760(dir, 0x8000);
    if (fd != -1) {
        char ver[8];
        rge_read_4BE980(fd, ver, 8);
        if (strcmp(ver, "VER 5.7")) {
            rge_close_4BE860(fd);
        } else {
            Load_05c(fd, a, b);
            rge_close_4BE860(fd);
            return 1;
        }
    }
    return 0;
}

// 0x5E45E0 — slot +0xC8: initialise every sound.
MATCH_FUNC(0x5E45E0)
void RGE_Game_World::SoundsInit_5E45E0()
{
    for (int i = 0; i < sound_count_38; i++)
        sounds_3c[i]->Stop_5200A0();
}

// 0x5E4610 — set the game object (+0x0C) and hand it to the sim (+0x68,
// 0x43A410).
MATCH_FUNC(0x5E4610)
void RGE_Game_World::SetGame_5E4610(int a1)
{
    *(int*)&this->game_0c = a1;
    ((T43A410*)this->sim_68)->SetComm_43A410(a1);
}

// 0x5E4630 — call 0x4AE920 on every present player.
MATCH_FUNC(0x5E4630)
void RGE_Game_World::PlayersInit_5E4630()
{
    for (int i = 0; i < player_count_48; i++)
    {
        if (players_4c[i])
            players_4c[i]->FreeVisible_4AE920();
    }
}

// 0x5E4660 — slot +0xCC: shut the world down: reset state, clear the seven
// lists and id tables, init sounds, free the +0x6C object and the players,
// clear the clocks, then reset +0x70, the map and the sim object.
MATCH_FUNC(0x5E4660)
void RGE_Game_World::Shutdown_5E4660()
{
    int i;
    g_7726b8 = 0;
    game_state_29 = 2;
    game_over_2a = 0;
    if (obj_74)
        obj_74->Clear_487300();
    field_8 = 0;
    lists_f8[0]->Clear_499D10();
    lists_f8[1]->Clear_499D10();
    lists_f8[2]->Clear_499D10();
    lists_f8[3]->Clear_499D10();
    lists_f8[4]->Clear_499D10();
    lists_f8[5]->Clear_499D10();
    lists_f8[6]->Clear_499D10();
    field_c4 = -1;
    field_c8 = -1;
    field_cc = -1;
    field_194 = -1;
    next_neg_id_84 = -2;
    next_id_80 = 0;
    field_198 = 0;
    for (i = 0; i < id_count_b4; i++)
        ids_ac[i] = 0;
    for (i = 0; i < neg_id_count_c0; i++)
        neg_ids_b8[i] = 0;
    SoundsInit_0c8();
    if (obj_6c) {
        delete obj_6c;
        obj_6c = 0;
    }
    if (player_count_48 > 0 && players_4c) {
        for (i = 0; i < player_count_48; i++) {
            if (players_4c[i])
                players_4c[i]->M_4ACB10();
        }
    }
    if (player_count_48 > 0 && players_4c) {
        for (i = 0; i < player_count_48; i++) {
            if (players_4c[i]) {
                players_4c[i]->D_4AA5E0(1);
                players_4c[i] = 0;
            }
        }
        player_count_48 = 0;
        free_5F90B0(players_4c);
        players_4c = 0;
    }
    next_id_80 = 0;
    sound_cycle_2c = 0;
    sprite_cycle_30 = 0;
    turn_player_d0 = 0;
    for (i = 0; i < 9; i++)
        player_time_d4[i] = 0;
    world_time_10 = 0;
    if (obj_70)
        obj_70->Clear_5249A0();
    if (map_34)
        map_34->FreePools_482410();
    if (sim_68) {
        sim_68->Init_43A420();
        sim_68->ResetBatch_43A440();
    }
}

// 0x5E4830 — slot +0x38: type 0 players are base players (0x4A9FD0),
// then the player's slot +0x70 load.
MATCH_FUNC(0x5E4830)
void RGE_Game_World::LoadPlayer_5E4830(int fd, char type, short id)
{
    if (type == 0) {
        players_4c[id] = (RGE_Player*)new TWorldPlayerNew(fd, this, id);
        players_4c[id]->LoadObjs_4AB9A0(fd);
    }
}

MATCH_FUNC(0x5E48C0)
char RGE_Game_World::LoadGame_5E48C0(int fd, int full)
{
    int seed;
    char state;
    int opt;
    char opt_b;
    char opt_c;
    int i;
    char type;
    game_state_29 = 2;
    game_over_2a = 0;
    ClearPaths_5EADE0();
    ClearEffects_5EAF10();
    if (g_6611fc >= 9.77f) {
        rge_read_4BE980(fd, &last_tick_20, 4);
        if (last_tick_20)
            last_tick_20 = timeGetTime();
    } else
        last_tick_20 = 0;
    rge_read_4BE980(fd, &world_time_10, 4);
    rge_read_4BE980(fd, &old_world_time_14, 4);
    rge_read_4BE980(fd, &world_time_delta_18, 4);
    rge_read_4BE980(fd, &delta_sec_a8, 4);
    rge_read_4BE980(fd, &field_1c, 4);
    rge_read_4BE980(fd, &game_speed_24, 4);
    rge_read_4BE980(fd, &resync_28, 1);
    rge_read_4BE980(fd, &next_id_80, 4);
    rge_read_4BE980(fd, &next_neg_id_84, 4);
    rge_read_4BE980(fd, &seed, 4);
    rge_read_4BE980(fd, &random_seed_90, 4);
    rge_read_4BE980(fd, &curr_player_94, 2);
    rge_read_4BE980(fd, &player_count_48, 2);
    srand_5FCA3B(seed);
    rge_read_4BE980(fd, &state, 1);
    rge_read_4BE980(fd, &field_c4, 4);
    rge_read_4BE980(fd, &field_c8, 4);
    rge_read_4BE980(fd, &field_cc, 4);
    opt = 0;
    opt_b = 0;
    opt_c = 0;
    if (g_6611fc >= 10.13f) {
        rge_read_4BE980(fd, &opt, 4);
        rge_read_4BE980(fd, &opt_b, 1);
        rge_read_4BE980(fd, &opt_c, 1);
    }
    if (g_6611fc >= 9.43f) {
        if (field_c4 >= 0) {
            field_c4--;
            g_game_6645c4->SelectProfiles_41CF10(field_c4, field_c8, field_cc);
            ((T5E48C0Game*)g_game_6645c4)->M_5BCA60(opt, opt_b, opt_c);
            g_game_6645c4->Set9D4_421AB0(1);
        } else
            g_game_6645c4->Set9D4_421AB0(0);
    }
    rge_read_4BE980(fd, &turn_player_d0, 4);
    for (i = 0; i < 9; i++)
        rge_read_4BE980(fd, &player_time_d4[i], 4);
    map_34->Load_47FE40(fd);
    if (g_6611fc >= 11.4f && full) {
        unsigned now;
        rge_read_4BE980(fd, &now, 4);
    }
    if (g_6611fc >= 9.55f)
        ((C_cluster_524360*)obj_70)->Load_524AB0(fd);
    if (g_6611fc >= 11.07f)
        rge_read_4BE980(fd, &g_661200, 4);
    MapNotify_5EA740();
    player_index_11c = -1;
    if (player_count_48 > 0) {
        players_4c = (RGE_Player**)calloc_5F8FF0(player_count_48, 4);
        for (i = 0; i < player_count_48; i++) {
            rge_read_4BE980(fd, &type, 1);
            LoadPlayer_038(fd, type, i);
        }
    }
    UpdateAllies_5EA9D0();
    ((VisBits*)map_34->sub_8ef0)->Set_5DE800(1);
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->M_4AC140(fd);
    ((VisBits*)map_34->sub_8ef0)->Set_5DE800(0);
    Init6C_110(fd, this);
    if (g_6611fc >= 7.16f) {
        rge_read_4BE980(fd, &field_194, 4);
        if (field_194 != -1)
            g_game_6645c4->Set9BE_421C20(field_194);
    } else
        field_194 = -1;
    if (g_6611fc >= 10.23f)
        rge_read_4BE980(fd, &field_198, 4);
    else
        field_198 = 0;
    if (field_198)
        g_game_6645c4->SetCA_421D00();
    else
        g_game_6645c4->ClearCA_421D40();
    if (g_6611fc >= 11.32f) {
        for (i = 0; i < 9; i++) {
            int v;
            int st;
            int len;
            char name[0x84];
            rge_read_4BE980(fd, &v, 4);
            rge_read_4BE980(fd, &st, 4);
            rge_read_4BE980(fd, &len, 4);
            if (len > 0)
                rge_read_4BE980(fd, name, len);
            name[len] = 0;
            if (g_game_6645c4->Get9A9_4217B0()) {
                g_game_6645c4->Set_422220(i, v);
                g_comm_handler_664520->SetName_42E360(i, name);
                g_comm_handler_664520->SetPlayerState_42D5B0(i, st);
            }
        }
    }
    if (g_6611fc >= 11.35f) {
        for (i = 0; i < 9; i++) {
            int b;
            rge_read_4BE980(fd, &b, 4);
            if (g_game_6645c4->Get9A9_4217B0())
                g_game_6645c4->array_1095[i] = (unsigned char)b;
        }
    }
    if (g_6611fc >= 11.36f) {
        int v2;
        rge_read_4BE980(fd, &v2, 4);
        g_game_6645c4->Set9B3_421B90(v2);
    }
    if (g_6611fc >= 11.38f)
        sim_68->Load_43A4E0(fd);
    int n;
    rge_read_4BE980(fd, &n, 4);
    for (i = 0; i < n; i++) {
        TWorldPath* p = AddPath_5EACE0();
        if (p)
            ((PList_4A7900*)p)->Load_4A7440(fd);
    }
    int mx = -1;
    for (TWorldPath* q = path_head_19c; q != (TWorldPath*)&path_head_19c; q = q->next_00) {
        if (q->id_08 > mx)
            mx = q->id_08;
    }
    next_path_id_1d4 = mx + 1;
    LoadEffects_5EAEA0(fd);
    game_state_29 = state;
    ((T5E48C0Obstr*)g_object_manager_66db74)->Terrain_49B5E0();
    return 1;
}

#ifndef MATCHED_NATIVE
#pragma intrinsic(memset, strcmp)
// Two time words: `hdr` (the mode 3/4 header read) and `now` (time/localtime);
// both failure exits goto one `fail:` return after the body; the comm object
// is cached after M_423AC0 (eax/edx order in mode 3).
MATCH_FUNC(0x5E4E80)
unsigned char RGE_Game_World::Load_5E4E80(char* name, int mode)
{
    int now;
    int hdr;
    char ver[8];
    int tm[9];
    char next[100];
    char path[300];
    char found[0x118];
    char head[0xe48];
    g_7726b8 = 0;
    player_index_11c = -1;
    memset(g_772680, 0, sizeof(g_772680));
    Shutdown_0cc();
    if (mode == 5) {
        if (g_game_6645c4->GetB44_421730())
            sprintf_5FCE14(path, "c:\\%s", name);
        else
            sprintf_5FCE14(path, "%s%s", g_game_6645c4->progInfo_24->dir_c3f, name);
    } else
        sprintf_5FCE14(path, "%s%s", g_game_6645c4->progInfo_24->dir_b3a, name);
    int fd = open_4BE760(path, 0x8000);
    if (fd == -1)
        goto fail;
    hdr = 0;
    if (mode == 3 || mode == 4)
        read_5FDADE(fd, &hdr, 4);
    if (mode == 5)
        read_5FDADE(fd, head, 0xe48);
    rge_read_4BE980(fd, ver, 8);
    rge_read_4BE980(fd, &g_6611fc, 4);
    if (strcmp(ver, "VER 9.3")) {
        close_4BE860(fd);
        goto fail;
    }
    LoadGame_0e0(fd, mode == 5);
    close_4BE860(fd);
    time_5FD3A5(&now);
    memcpy(tm, localtime_5FD245(&now), sizeof(tm));
    do {
        autosave_n_184++;
        sprintf_5FCE14(autosave_120, "Auto-save %2d-%2d-%2d %d.gam", tm[4], tm[3], tm[5],
                       autosave_n_184);
        sprintf_5FCE14(next, "%s%s", g_game_6645c4->progInfo_24->dir_b3a, autosave_120);
    } while (findfirst_5FEB15(next, found) > -1);
    timeout_188 = 0;
    if (mode == 3) {
        game_0c->comm_1610->M_423AC0();
        T5E5CF0Comm* c = game_0c->comm_1610;
        int r = c->StartPlayback_424240(path);
        if (r != 1) {
            if (r == 5) {
                PostMessageA((void*)g_664528, 0x400, 0x17ca, 0);
                game_0c->comm_1610->ClosePlayback_4242F0();
                return 0;
            }
            game_0c->comm_1610->ClosePlayback_4242F0();
            return 0;
        }
    }
    return 1;
fail:
    return 0;
}
#pragma function(memset, strcmp)
#endif
#pragma function(memset)
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E5160 — set the game speed (+0x24, stored as raw dword).
MATCH_FUNC(0x5E5160)
void RGE_Game_World::SetSpeed_5E5160(int v)
{
    *(int*)&this->game_speed_24 = v;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E5170 — slot +0x60: player 0 is GAIA (0x4AA600 over entry 0).
MATCH_FUNC(0x5E5170)
void RGE_Game_World::InitGaia_5E5170()
{
    players_4c[0] = (RGE_Player*)new TWorldPlayerNew(this, entries_54[0], 0, "GAIA", 0, 1);
}
#pragma intrinsic(strcmp)

MATCH_FUNC(0x5E51F0)
bool RGE_Game_World::InitGaia_5E51F0()
{
    return true;
}

#pragma function(strcmp)
// 0x5E5200 — slot +0x68: players 1..n from the setup block (skipping type
// 0xFF slots): name, civ entry and civ.
MATCH_FUNC(0x5E5200)
void RGE_Game_World::InitPlayers_5E5200(TWorldScen* setup)
{
    for (short i = 1; i < player_count_48; i++) {
        if (setup->types[i - 1] != -1)
            players_4c[i] = (RGE_Player*)new TWorldPlayerNew(this, entries_54[setup->civs[i - 1]], i,
                                                                setup->names[i - 1], setup->civs[i - 1], 1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E52C0 — slot +0xBC: give players 1..n their scenario colors (first
// come first served, at most +0x294 of them), the rest the lowest free
// color; player 0 (gaia) gets color 6. (Declaration order next/limit/n
// fixes the prologue schedule.)
MATCH_FUNC(0x5E52C0)
void RGE_Game_World::AssignColors_5E52C0(TWorldScen* scen)
{
    int next = -1;
    int limit = scen->color_count_294;
    int n = player_count_48 + 1;
    if (limit > n)
        limit = n;
    char* used = (char*)calloc_5F8FF0(color_count_78, 1);
    char* done = (char*)calloc_5F8FF0(player_count_48, 1);
    int i;
    for (i = 1; i < player_count_48; i++)
    {
        if (i - 1 < limit && scen->player_color_25c[i - 1] >= 0
            && used[scen->player_color_25c[i - 1]] == 0)
        {
            players_4c[i]->SetTab_4ACB40((char)scen->player_color_25c[i - 1]);
            used[scen->player_color_25c[i - 1]] = 1;
            done[i] = 1;
        }
    }
    for (i = 1; i < player_count_48; i++)
    {
        if (done[i] == 0)
        {
            do
                next++;
            while (used[next] == 1);
            players_4c[i]->SetTab_4ACB40((char)next);
            used[next] = 1;
        }
    }
    free_5F90B0(used);
    free_5F90B0(done);
    players_4c[0]->SetTab_4ACB40(6);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E53F0 — give players 1..n the lowest free colors in turn; player 0
// (gaia) gets color 6.
MATCH_FUNC(0x5E53F0)
void RGE_Game_World::DefaultColors_5E53F0()
{
    int next = -1;
    char* used = (char*)calloc_5F8FF0(color_count_78, 1);
    for (int i = 1; i < player_count_48; i++)
    {
        do
            next++;
        while (used[next] == 1);
        players_4c[i]->SetTab_4ACB40((char)next);
        used[next] = 1;
    }
    free_5F90B0(used);
    players_4c[0]->SetTab_4ACB40(6);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
MATCH_FUNC(0x5E5450)
char RGE_Game_World::Start_5E5450(int a1, int a2)
{
    TWorldScen* setup = (TWorldScen*)a1;
    int t;
    int tm[9];
    char next[100];
    char ai[0x100];
    char found[0x118];
    int any;
    int team;
    int i;
    int j;
    int st;
    int a;
    int b;
    g_7726b8 = 0;
    g_game_6645c4->Hook_41F730(0, 0);
    ClearPaths_5EADE0();
    ClearEffects_5EAF10();
    player_index_11c = -1;
    memset(g_772680, 0, sizeof(g_772680));
    Shutdown_0cc();
    game_state_29 = 3;
    field_198 = g_game_6645c4->GetCA_421D60();
    curr_player_94 = (short)a2;
    if (g_game_6645c4->Get9AA_4217C0())
        random_seed_90 = sim_68->path_25c0->GetRandomSeed_42D440();
    else if (((T5E5450Game*)g_game_6645c4)->seed_44 != -1)
        random_seed_90 = ((T5E5450Game*)g_game_6645c4)->seed_44;
    else
        random_seed_90 = rand_5FCA45();
    srand_5FCA3B(random_seed_90);
    ((T5E5450Game*)g_game_6645c4)->seed_4c = random_seed_90;
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "World: new_game (rand=%d)", random_seed_90);
    player_count_48 = setup->color_count_294 + 1;
    map_34->Resize_47C270(setup->width_2a2, setup->height_2a4);
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_new_map (rand=%d)", random_seed_90);
    player_count_48 = setup->color_count_294 + 1;
    players_4c = (RGE_Player**)calloc_5F8FF0(player_count_48, 4);
    InitGaia_060();
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_gaia (rand=%d)", random_seed_90);
    InitPlayers_068(setup);
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_players (rand=%d)", random_seed_90);
    if (g_game_6645c4->IsZero928_421770() ||
        (g_game_6645c4->Get928_421760() &&
         (g_game_6645c4->Get9AA_4217C0() || (g_game_6645c4->Get9B4_421850() && !g_game_6645c4->Get9D4_421780())))) {
        any = 0;
        for (i = 1; i < 9; i++) {
            st = sim_68->path_25c0->PlayerState_42D580(i);
            if (st == 2 || st == 4) {
                team = g_game_6645c4->GetIndexed9C0_421A00(i - 1);
                if (st == 2 || team > 1) {
                    any = 1;
                    if (team > 1) {
                        for (j = 1; j < 9; j++) {
                            st = sim_68->path_25c0->PlayerState_42D580(j);
                            if ((st == 2 || st == 4) && g_game_6645c4->GetIndexed9C0_421A00(j - 1) == team) {
                                a = g_game_6645c4->Get_422210(i);
                                b = g_game_6645c4->Get_422210(j);
                                if (a != b && a > 0 && b > 0) {
                                    players_4c[a]->SetDiplomacy_4AD450(b, 0);
                                    players_4c[a]->ResetStance_4AD420(1);
                                }
                            }
                        }
                    }
                }
            }
        }
        if (any) {
            for (i = 1; i < 9; i++) {
                if (sim_68->path_25c0->PlayerState_42D580(i) == 4 && g_game_6645c4->GetIndexed9C0_421A00(i - 1) <= 1) {
                    for (j = 1; j < 9; j++) {
                        st = sim_68->path_25c0->PlayerState_42D580(j);
                        a = g_game_6645c4->Get_422210(i);
                        b = g_game_6645c4->Get_422210(j);
                        if ((st == 4 || st == 2) && a != b && a > 0 && b > 0 && st == 4 &&
                            g_game_6645c4->GetIndexed9C0_421A00(j - 1) <= 1) {
                            players_4c[a]->SetDiplomacy_4AD450(b, 0);
                            players_4c[a]->ResetStance_4AD420(1);
                        }
                    }
                }
            }
        }
    }
    world_time_10 = 0;
    old_world_time_14 = 0;
    world_time_delta_18 = 0;
    last_tick_20 = 0;
    if (g_game_6645c4->Get9AA_4217C0())
        game_speed_24 = g_game_6645c4->Get9CC_421D20();
    else
        game_speed_24 = g_game_6645c4->Get108C_421D10();
    resync_28 = 0;
    delta_sec_a8 = 0;
    char r;
    int gen = 0;
    if (setup->scen_298)
        r = Load_080(setup->scen_298, setup);
    else if (setup->campaign_2a8)
        r = Load_07c(setup);
    else {
        r = Init_06c(setup);
        gen = 1;
    }
    MapNotify_5EA740();
    for (i = 0; i < player_count_48; i++) {
        if (players_4c[i])
            players_4c[i]->Slot_090();
    }
    if (r)
        game_state_29 = 0;
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: end_of_new_game (rand=%d)", random_seed_90);
    g_game_6645c4->GetString_41C920(0x277b, ai, 0x100);
    if (gen == 1) {
        for (i = 1; i < player_count_48; i++) {
            if (players_4c[i])
                players_4c[i]->InitAI_4AAFC0(ai, ai, ai, 0, setup->ai_2a0);
        }
    }
    time_5FD3A5(&t);
    memcpy(tm, localtime_5FD245(&t), sizeof(tm));
    do {
        autosave_n_184++;
        sprintf_5FCE14(autosave_120, "Auto-save %2d-%2d-%2d %d.gam", tm[4], tm[3], tm[5],
                       autosave_n_184);
        sprintf_5FCE14(next, "%s%s", g_game_6645c4->progInfo_24->dir_b3a, autosave_120);
    } while (findfirst_5FEB15(next, found) > -1);
    timeout_188 = 0;
    ((T5E5450Obstr*)g_object_manager_66db74)->Terrain_49B5E0();
    return r;
}
#pragma function(memset)
#endif
#pragma function(memset)
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E5A00 — slot +0xEC: start a new world from a setup block: shut down,
// seed the RNG (a2, or the sim's path seed when 0), size the map, create
// the players, reset the clocks, then load the scenario (slot +0x80) or
// assign colors and slot +0x10C; on success 0x4AE910 on every player.
// (The if/else seed store gives the original's mov edx,eax copy.)
MATCH_FUNC(0x5E5A00)
char RGE_Game_World::Start_5E5A00(int a1, int a2)
{
    TWorldScen* setup = (TWorldScen*)a1;
    g_7726b8 = 0;
    game_state_29 = 3;
    Shutdown_0cc();
    curr_player_94 = 0;
    if (a2)
        random_seed_90 = a2;
    else
        random_seed_90 = sim_68->path_25c0->GetRandomSeed_42D440();
    srand_5FCA3B(random_seed_90);
    map_34->Resize_47C270(setup->width_2a2, setup->height_2a4);
    map_34->Init_47C6B0(*setup->map_29c, 1);
    players_4c = (RGE_Player**)calloc_5F8FF0(4, player_count_48 = setup->color_count_294 + 1);
    InitGaia_060();
    InitPlayers_068(setup);
    world_time_10 = 0;
    old_world_time_14 = 0;
    world_time_delta_18 = 0;
    last_tick_20 = 0;
    game_speed_24 = 1.5f;
    resync_28 = 0;
    delta_sec_a8 = 0;
    char r;
    if (setup->scen_298) {
        r = Load_080(setup->scen_298, setup);
    } else {
        AssignColors_0bc(setup);
        Init6C_10c(this);
        r = 1;
    }
    if (r) {
        for (int i = 0; i < player_count_48; i++)
            players_4c[i]->M_4AE910();
    }
    return r;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E5B30 — slot +0x6C: world init after load — assign colors (slot +0xBC),
// slot +0x10C, map generation (+0x34 slot +0x2C), three player-update passes
// with the current player cleared, logging the RNG state between steps.
MATCH_FUNC(0x5E5B30)
char RGE_Game_World::Init_5E5B30(TWorldScen* scen)
{
    g_7726b8 = 0;
    AssignColors_0bc(scen);
    Init6C_10c(this);
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: before_map_gen (rand=%d)", random_seed_90);
    map_34->Generate_02c(map_34->width, map_34->height, (char*)scen + 0x2a9, -1);
    MapNotify_5EA740();
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_map_gen (rand=%d)", random_seed_90);
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_player_random_start (rand=%d)", random_seed_90);
    short saved = curr_player_94;
    curr_player_94 = -1;
    for (int pass = 3; pass != 0; pass--)
    {
        g_7726b8++;
        for (short i = 0; i < player_count_48; i++)
        {
            if (players_4c[i])
            {
                players_4c[i]->Update_4AC440();
                ((S4AF060Vec*)players_4c[i]->member_ac)->Reset_4AF020();
            }
        }
    }
    curr_player_94 = saved;
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_player_update (rand=%d)", random_seed_90);
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E5C70 — tick one sound per call, round robin over +0x38 (+0x2C cursor).
MATCH_FUNC(0x5E5C70)
void RGE_Game_World::SyncA_5E5C70(unsigned now)
{
    if (sound_cycle_2c >= sound_count_38)
        sound_cycle_2c = 0;
    sounds_3c[sound_cycle_2c]->Release_51FEB0(now);
    sound_cycle_2c++;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E5CB0 — tick one sprite per call, round robin over +0x40 (+0x30 cursor).
MATCH_FUNC(0x5E5CB0)
void RGE_Game_World::SyncB_5E5CB0(unsigned now)
{
    if (sprite_cycle_30 >= sprite_count_40)
        sprite_cycle_30 = 0;
    if (sprites_44[sprite_cycle_30])
        sprites_44[sprite_cycle_30]->Age_526810(now);
    sprite_cycle_30++;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E5CF0 — world update (vtable slot +0xD0). Scales +0x114 by the game
// speed, polls the +0x68->+0x25C0 turn source (0x426740, stats slot 0x0E),
// advances world time by the real/turn elapsed ms, runs the comm handler
// (+0x0C->+0x1610) sync/turn protocol (chat errors 0x2333/0x2334/0x2335/0x2336,
// return 4 on a dropped game), then, when time moved, updates every player
// (alliance turn enter/leave slots +0x134/+0x138, the +0x1D8 effect list,
// player slot +0x7C), reseeds the RNG, writes the AILog status file and
// counts down the +0x188 timeout. Returns the +0x29 game state.
// Matching notes: the three chat-text buffers are sibling block-scoped
// arrays sharing one slot (VC6 then cross-jumps only from `push ecx`), and
// the comm pointer is taken into a local before 0x424A60 / 0x424AF0.
MATCH_FUNC(0x5E5CF0)
char RGE_Game_World::Update_5E5CF0()
{
    char forced = 0;
    unsigned delta;
    unsigned saved_time;
    unsigned elapsed;
    unsigned real_elapsed;
    unsigned now;
    int res;
    int turn;
    int i;
    int j;
    int flags[9];

    saved_time = world_time_10;
    scaled_ms_118 = (int)(base_ms_114 * game_speed_24);
    unsigned t0 = timeGetTime();
    turn = sim_68->path_25c0->StartTurn_426740(world_time_10);
    g_game_6645c4->Add_41C800(0xe, timeGetTime() - t0);
    if (turn == 0 && g_664530 == 0)
    {
        world_time_delta_18 = 0;
        return game_state_29;
    }
    g_7726b4 = 0;
    now = timeGetTime();
    if (g_664530 != 0)
        turn = g_64d4b8;
    SyncA_5E5C70(now);
    SyncB_5E5CB0(now);
    if (last_tick_20 == 0)
        real_elapsed = 0;
    else
        real_elapsed = now - last_tick_20;
    if (turn == -1)
    {
        if (last_tick_20 == 0)
        {
            forced = 1;
            elapsed = 0;
        }
        else
        {
            elapsed = now - last_tick_20;
            if (elapsed > 100)
                elapsed = 100;
            else if (elapsed < 50 && game_0c->comm_1610->field_4 <= 0)
                return game_state_29;
        }
    }
    else
        elapsed = turn;
    last_tick_20 = now;
    old_world_time_14 = world_time_10;
    if (resync_28)
    {
        if (turn != -1)
            world_time_10 = (int)(elapsed * game_speed_24) + old_world_time_14;
        resync_28 = 0;
    }
    else
        world_time_10 = (int)(elapsed * game_speed_24) + old_world_time_14;

    delta = 0;
    if (game_0c->comm_1610->field_0 > 0)
    {
        if (game_0c->comm_1610->field_548 != 0)
            res = game_0c->comm_1610->WriteTurn_424560(world_time_10, old_world_time_14, 0);
        else
        {
            delta = world_time_10 - old_world_time_14;
            res = game_0c->comm_1610->WriteTurn_424560(delta, delta, delta);
        }
        if (res != 1)
        {
            C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            if (chat)
                chat->MessageBoxId_4A5CE0(0x2333, 0, 0x1c2, 0x64, 1);
            game_0c->comm_1610->CloseRecord_4241B0();
        }
        T5E5CF0Comm* comm = game_0c->comm_1610;
        i = curr_player_94;
        if (comm->M_424A60(players_4c[i]->view_x_168, players_4c[i]->view_y_16c, i) != 1)
        {
            C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            if (chat)
                chat->MessageBoxId_4A5CE0(0x2333, 0, 0x1c2, 0x64, 1);
            game_0c->comm_1610->CloseRecord_4241B0();
        }
    }

    if (game_0c->comm_1610->field_4 > 0)
    {
        unsigned base = saved_time;
        world_time_10 = base;
        if (wait_start_1e8 != 0)
        {
            if ((timeGetTime() - wait_start_1e8) * game_speed_24 < wait_ms_1ec)
                return game_state_29;
        }
        if (stop_time_1f0 > 0 && world_time_10 >= stop_time_1f0)
        {
            stop_time_1f0 = 0;
            g_game_6645c4->M_41F710();
            return game_state_29;
        }
        if (game_0c->comm_1610->field_548 != 0)
            res = game_0c->comm_1610->ReadTurn_424620(&world_time_10, &old_world_time_14, &delta);
        else
        {
            res = game_0c->comm_1610->ReadTurn_424620(&delta, &delta, &delta);
            old_world_time_14 = base;
            world_time_10 = delta + base;
        }
        wait_start_1e8 = timeGetTime();
        if (game_0c->comm_1610->field_53c == 0)
            wait_ms_1ec = delta * 2;
        else if (game_0c->comm_1610->field_53c == 1)
            wait_ms_1ec = delta;
        if (wait_ms_1ec > 1000)
            wait_ms_1ec = 1000;
        if (game_0c->comm_1610->field_53c == 2 || res != 1)
            wait_start_1e8 = 0;
        if (res != 1)
        {
            if (res == 3)
            {
                g_game_6645c4->M_41F710();
                C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
                if (chat)
                {
                    char text[500];
                    sprintf_5FCE14(text, "%s - worldtime: %ld", g_game_6645c4->GetStringStatic_020(0x2335), world_time_10);
                    chat->MessageBox_4A5D40(text, 0, 0x1c2, 0x64, 1);
                }
                game_0c->comm_1610->ClosePlayback_4242F0();
                return 4;
            }
            if (res == 2)
            {
                g_game_6645c4->M_41F710();
                C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
                if (chat)
                {
                    char text[500];
                    sprintf_5FCE14(text, "%s - worldtime: %ld", g_game_6645c4->GetStringStatic_020(0x2336), world_time_10);
                    chat->MessageBox_4A5D40(text, 0, 0x1c2, 0x64, 1);
                }
                game_0c->comm_1610->ClosePlayback_4242F0();
                return 4;
            }
            if (res == 0)
            {
                game_0c->comm_1610->ClosePlayback_4242F0();
                return 4;
            }
            if (res != 4)
            {
                g_game_6645c4->M_41F710();
                C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
                if (chat)
                    chat->MessageBoxId_4A5CE0(0x2334, 0, 0x1c2, 0x64, 1);
                game_0c->comm_1610->ClosePlayback_4242F0();
                return 4;
            }
        }
        float x, y;
        int z;
        sim_68->Target_43E480(-1, -1, -1.0f, -1.0f);
        T5E5CF0Comm* comm_t = game_0c->comm_1610;
        res = comm_t->M_424AF0(&y, &x, &z);
        if (res != 1)
        {
            if (res == 2)
            {
                g_game_6645c4->M_41F710();
                C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
                if (chat)
                {
                    char text[500];
                    sprintf_5FCE14(text, "%s - worldtime: %ld", g_game_6645c4->GetStringStatic_020(0x2336), world_time_10);
                    chat->MessageBox_4A5D40(text, 0, 0x1c2, 0x64, 1);
                }
                game_0c->comm_1610->ClosePlayback_4242F0();
                return 4;
            }
            if (res == 0)
            {
                game_0c->comm_1610->ClosePlayback_4242F0();
                return 4;
            }
        }
        else
        {
            T5E5CF0Comm* comm = game_0c->comm_1610;
            if (comm->field_528 != 0 && comm->field_534 == curr_player_94)
                players_4c[curr_player_94]->SetPos_4ACA30(y, x, 1);
        }
    }

    world_time_delta_18 = world_time_10 - old_world_time_14;
    srand_5FCA3B(random_seed_90);
    obj_70->Tick_5248F0();
    if (world_time_delta_18 > 0 || forced)
    {
        RGE_Player** cur = &players_4c[curr_player_94];
        view_x_98 = (*cur)->view_x_168;
        view_y_9c = (*cur)->view_y_16c;
        tile_scale_a0 = (float)map_34->halfTileX_8eb4 * 2000.0f / g_game_6645c4->drawSystem_68->width_2c;
        delta_sec_a8 = world_time_delta_18 * 0.001f;
        sim_68->Poll_43A720();
        obj_6c->M_4CEDE0();
        g_7726b8++;
        UpdateViews_5EAF70();
        for (j = 0; j < 9; j++)
            flags[j] = 0;
        for (i = 0; i < player_count_48; i++)
        {
            if (players_4c[i] == 0)
                continue;
            player_time_d4[i] += world_time_delta_18;
            sim_68->ResetBatch_43A440();
            if (i != 0)
            {
                for (j = 1; j < player_count_48; j++)
                {
                    if (flags[j] == 0)
                    {
                        if (j == i || (players_4c[i]->IsSelf_4AAEE0(j) && players_4c[j]->IsSelf_4AAEE0(i)))
                        {
                            players_4c[j]->Slot_134(i);
                            flags[j] = 1;
                        }
                    }
                }
            }
            T5E5CF0Effect* e = effects_1d8->next_bc;
            while (e != effects_1d8)
            {
                T5E5CF0Effect* next = e->next_bc;
                if (e->owner_c8 == i)
                {
                    if (e->Done_0a8() == 0)
                    {
                        effect_count_1dc--;
                        e->next_bc->prev_c0 = e->prev_c0;
                        e->prev_c0->next_bc = e->next_bc;
                        delete e;
                    }
                    else
                        e->Tick_088();
                }
                e = next;
            }
            players_4c[i]->Update_4AC440();
            if (i != 0)
            {
                for (j = 1; j < player_count_48; j++)
                {
                    if (flags[j])
                    {
                        if (i == player_count_48 - 1 || !players_4c[i + 1]->IsSelf_4AAEE0(j)
                            || !players_4c[j]->IsSelf_4AAEE0(i + 1))
                        {
                            players_4c[j]->Slot_138(i);
                            flags[j] = 0;
                        }
                    }
                }
            }
            sim_68->Flush_43DAD0();
            ((S4AF060Vec*)players_4c[i]->member_ac)->Reset_4AF020();
        }
        for (i = 0; i < player_count_48; i++)
            if (players_4c[i])
                players_4c[i]->obj_94->Refresh_437030();
        if (g_mouse_pointer_66db7c)
            g_mouse_pointer_66db7c->Poll_48B5B0();
        int seed = rand_5FCA45();
        for (i = 0; i < player_count_48; i++)
            if (players_4c[i])
                players_4c[i]->list_80->SweepDead_49A6A0();
        for (i = 0; i < player_count_48; i++)
            if (players_4c[i])
                players_4c[i]->field_90->Update_45DB50();
        srand_5FCA3B(seed);
        player_time_d4[turn_player_d0] = 0;
        turn_player_d0++;
        if (turn_player_d0 >= player_count_48)
            turn_player_d0 = 0;
        PostUpdate_0dc();
    }
    random_seed_90 = rand_5FCA45();
    sim_68->path_25c0->M_4266B0(random_seed_90);

    if (g_664570 == 1)
    {
        if (game_state_29 != 1 && (world_time_10 - g_7726c0 > 30000 || g_7726c0 == 0))
        {
            void* f = g_7726bc;
            if (f == 0)
            {
                char path[500];
                sprintf_5FCE14(path, "AILog\\%s.log", g_game_6645c4->playerProfile_1C->Other_464FD0());
                f = fopen_5FCE01(path, "a");
                g_7726bc = f;
                if (f == 0)
                    return game_state_29;
            }
            int secs = world_time_10 / 1000;
            int mins = 0;
            int hours = 0;
            if (secs > 59)
            {
                mins = secs / 60;
                secs -= mins * 60;
                if (mins > 59)
                {
                    hours = mins / 60;
                    mins -= hours * 60;
                }
            }
            if (g_7726c0 == 0)
                WriteStatus_0b0(f, 1);
            else
                fprintf_5FD58E(f, "\nStatus Log at GameTime %02ld:%02ld:%02ld:\n", hours, mins, secs);
            for (j = 1; j < player_count_48; j++)
            {
                if (players_4c[j])
                {
                    if (g_7726c0 == 0)
                        players_4c[j]->Slot_128(g_7726bc, 1);
                    else
                        players_4c[j]->Slot_128(g_7726bc, 0);
                }
            }
            g_7726c0 = world_time_10 + 1;
        }
    }
    if (game_state_29 == 1 && g_664570 == 1 && g_7726bc)
    {
        fprintf_5FD58E(g_7726bc, "GAME OVER!\n");
        for (j = 1; j < player_count_48; j++)
        {
            if (players_4c[j])
            {
                if (players_4c[j]->b_a2 == 1)
                    fprintf_5FD58E(g_7726bc, "  Player #%d Won.\n", j);
                else
                    fprintf_5FD58E(g_7726bc, "  Player #%d Lost.\n", j);
            }
        }
        fclose_5FCD00(g_7726bc);
        g_7726bc = 0;
    }
    if (g_game_6645c4->Get9A9_4217B0() && g_game_6645c4->autoSave_B4C)
    {
        timeout_188 -= real_elapsed;
        if (timeout_188 <= 0)
            Timeout_0d4();
    }
    return game_state_29;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E6850 — slot +0xD4: timeout: save the game to the +0x120 name
// (slot +0xF0) inside the game object's 0x41F730 bracket, then re-arm the
// timer at 300 s.
MATCH_FUNC(0x5E6850)
void RGE_Game_World::Timeout_5E6850()
{
    g_game_6645c4->Hook_41F730(1, 0);
    Save_0f0(autosave_120, 0, 0);
    timeout_188 = 300000;
    g_game_6645c4->Hook_41F730(0, 0);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E68A0 / 0x5E68C0 — is it player id's turn (+0xD0); player id's clock
// (+0xD4[id]).
MATCH_FUNC(0x5E68A0)
int RGE_Game_World::IsTurn_5E68A0(int v)
{
    return turn_player_d0 == v;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5E68C0)
int RGE_Game_World::PlayerTime_5E68C0(int index)
{
    return *(int*)((char*)this + 0xd4 + index * 4);
}
#pragma intrinsic(strcmp)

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
MATCH_FUNC(0x5E68D0)
char RGE_Game_World::Get_5E68D0()
{
    return this->game_state_29;
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

#pragma function(strcmp)
// 0x5E68E0 — settle the game state: any winner ends the game for everyone
// (0x4ACBA0); otherwise, when the victory check is on (+0x6C), the game is
// over (0x4ACB80, +0x2A) once nobody plays or the remaining players are all
// allied with someone who lost. A pending +0xC4 request then runs 0x41CF10.
MATCH_FUNC(0x5E68E0)
char RGE_Game_World::CheckGameOver_5E68E0()
{
    int i;
    int playing = 0;
    int won = 0;
    int lost = 0;
    int last = 0;
    int allied = 0;
    for (i = 1; i < player_count_48; i++) {
        switch (players_4c[i]->State_4ACD30()) {
        case 0:
            playing++;
            if (last > 0 && allied) {
                if (!players_4c[i]->b154 || players_4c[last]->Stance_4AD440(i)
                    || players_4c[i]->Stance_4AD440(last))
                    allied = -1;
            } else {
                last = i;
                allied = 1;
            }
            break;
        case 1:
            won++;
            break;
        case 2:
            lost++;
            break;
        }
    }
    if (won > 0) {
        game_state_29 = 1;
        for (i = 1; i < player_count_48; i++)
            players_4c[i]->SetTwo_4ACBA0();
    } else if (obj_6c->M_4CF6F0()) {
        if ((lost > 0 && allied > 0) || playing == 0) {
            game_state_29 = 1;
            for (i = 1; i < player_count_48; i++)
                players_4c[i]->SetOne_4ACB80();
            game_over_2a = 1;
        }
    }
    if (game_state_29 == 1 && field_c4 >= 0) {
        if (g_game_6645c4->SelectProfiles_41CF10(field_c4, field_c8, field_cc)) {
            if (players_4c[curr_player_94]->b_a2 == 1) {
                g_game_6645c4->M_41CF60();
                return game_state_29;
            }
        } else
            field_c4 = -1;
    }
    return game_state_29;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5E6A70)
void RGE_Game_World::Save_5E6A70(int fd, int a2)
{
    int seed = rand_5FCA45();
    g_6611fc = 11.5f;
    sub_4BEBD0(fd, &last_tick_20, 4);
    sub_4BEBD0(fd, &world_time_10, 4);
    sub_4BEBD0(fd, &old_world_time_14, 4);
    sub_4BEBD0(fd, &world_time_delta_18, 4);
    sub_4BEBD0(fd, &delta_sec_a8, 4);
    sub_4BEBD0(fd, &field_1c, 4);
    sub_4BEBD0(fd, &game_speed_24, 4);
    sub_4BEBD0(fd, &resync_28, 1);
    sub_4BEBD0(fd, &next_id_80, 4);
    sub_4BEBD0(fd, &next_neg_id_84, 4);
    sub_4BEBD0(fd, &seed, 4);
    sub_4BEBD0(fd, &random_seed_90, 4);
    sub_4BEBD0(fd, &curr_player_94, 2);
    sub_4BEBD0(fd, &player_count_48, 2);
    sub_4BEBD0(fd, &game_state_29, 1);
    srand_5FCA3B(seed);
    if (g_game_6645c4->Get9D4_421780())
        field_c4++;
    sub_4BEBD0(fd, &field_c4, 4);
    sub_4BEBD0(fd, &field_c8, 4);
    sub_4BEBD0(fd, &field_cc, 4);
    int opt;
    char opt_b;
    char opt_c;
    ((T5E6A70Game*)g_game_6645c4)->M_5BCAA0(&opt, &opt_b, &opt_c);
    sub_4BEBD0(fd, &opt, 4);
    sub_4BEBD0(fd, &opt_b, 1);
    sub_4BEBD0(fd, &opt_c, 1);
    if (g_game_6645c4->Get9D4_421780())
        field_c4--;
    sub_4BEBD0(fd, &turn_player_d0, 4);
    int i;
    for (i = 0; i < 9; i++)
        sub_4BEBD0(fd, &player_time_d4[i], 4);
    map_34->Save_480180(fd);
    unsigned now = timeGetTime();
    if (a2)
        sub_4BEBD0(fd, &now, 4);
    obj_70->Save_5249E0(fd);
    int magic = 0x274c;
    sub_4BEBD0(fd, &magic, 4);
    for (i = 0; i < player_count_48; i++) {
        players_4c[i]->Save_4AC4E0(fd);
        players_4c[i]->LoadObjTable_4AC890(fd);
    }
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->Call_4AC9F0(fd);
    obj_6c->Save_00c(fd);
    if (field_194 == -1)
        field_194 = g_game_6645c4->Get9BE_4219E0();
    sub_4BEBD0(fd, &field_194, 4);
    sub_4BEBD0(fd, &field_198, 4);
    for (i = 0; i < 9; i++) {
        int v = g_game_6645c4->Get_422210(i);
        int state = g_comm_handler_664520->PlayerState_42D580(i);
        char* name = g_comm_handler_664520->PlayerName_42DB70(i);
        int len = 0;
        if (name)
            len = strlen(name);
        sub_4BEBD0(fd, &v, 4);
        sub_4BEBD0(fd, &state, 4);
        sub_4BEBD0(fd, &len, 4);
        if (len > 0)
            sub_4BEBD0(fd, name, len);
    }
    for (i = 0; i < 9; i++) {
        int b = g_game_6645c4->array_1095[i];
        sub_4BEBD0(fd, &b, 4);
    }
    int v2 = g_game_6645c4->Get9B3_4219F0();
    sub_4BEBD0(fd, &v2, 4);
    sim_68->Save_43A450(fd);
    sub_4BEBD0(fd, &path_count_1d0, 4);
    for (TWorldPath* p = path_head_19c; p != (TWorldPath*)&path_head_19c; p = p->next_00)
        p->Save_4A7370(fd);
    SaveEffects_5EAE40(fd);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5E6E50)
char RGE_Game_World::Save_5E6E50(char* name, int mode, char a3)
{
    int t;
    char path[300];
    char head[0xe48];
    g_6611fc = 11.5f;
    if (a3)
        sprintf_5FCE14(path, "c:\\%s", name);
    else if (mode == 2) {
        if (g_game_6645c4->GetB44_421730())
            sprintf_5FCE14(path, "c:\\%s", name);
        else
            sprintf_5FCE14(path, "%s%s", g_game_6645c4->progInfo_24->dir_c3f, name);
    } else
        sprintf_5FCE14(path, "%s%s", g_game_6645c4->progInfo_24->dir_b3a, name);
    int fd = sub_4BE7E0(path, 0x8309, 0x180);
    if (fd != -1) {
        g_73fe40 = 0;
        t = 0;
        if (mode == 1 || mode == 7)
            write_5FE04F(fd, &t, 4);
        if (mode == 2) {
            ((T5E6E50Hdr*)g_saved_game_list_66450c)->Default_439410(head);
            write_5FE04F(fd, head, 0xe48);
        }
        sub_4BEBD0(fd, (char*)"VER 9.3", 8);
        sub_4BEBD0(fd, &g_6611fc, 4);
        Save_070(fd, mode == 2);
        sub_4BE860(fd);
        if (g_73fe40 == 0) {
            if (mode == 1) {
                game_0c->comm_1610->M_423AC0();
                T5E5CF0Comm* c = game_0c->comm_1610;
                if (c->M_424110(path) == 0) {
                    game_0c->comm_1610->CloseRecord_4241B0();
                    return 0;
                }
            }
            return 1;
        }
        unlink_5FCC68(path);
        return 0;
    }
    srand_5FCA3B(rand_5FCA45());
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5E7060)
void RGE_Game_World::Save_5E7060(int fd)
{
    int i;
    sub_4BEBD0(fd, (char*)"VER 5.7", 8);
    sub_4BEBD0(fd, &tbl_rows_5c, 2);
    sub_4BEBD0(fd, &tbl_cols_5e, 2);
    if (tbl_rows_5c > 0 && tbl_cols_5e > 0)
    {
        sub_4BEBD0(fd, tbl_60, tbl_rows_5c * 4);
        sub_4BEBD0(fd, tbl_64, tbl_rows_5c * 4);
        for (i = 0; i < tbl_rows_5c; i++)
        {
            if (tbl_60[i])
            {
                sub_4BEBD0(fd, tbl_60[i], tbl_cols_5e * 4);
                sub_4BEBD0(fd, tbl_64[i], tbl_cols_5e * 16);
            }
        }
    }
    sub_4BEBD0(fd, &color_count_78, 2);
    for (i = 0; i < color_count_78; i++)
        colors_7c[i]->Save_4235F0(fd);
    sub_4BEBD0(fd, &sound_count_38, 2);
    for (i = 0; i < sound_count_38; i++)
        sounds_3c[i]->Save_51FD20(fd);
    sub_4BEBD0(fd, &sprite_count_40, 2);
    sub_4BEBD0(fd, sprites_44, sprite_count_40 * 4);
    for (i = 0; i < sprite_count_40; i++)
    {
        if (sprites_44[i])
            sprites_44[i]->Save_525670(fd);
    }
    map_34->Save_034(fd);
    ((T5E7060Obj58*)tech_58)->Save_004(fd);
    sub_4BEBD0(fd, &obj_count_190, 4);
    for (i = 0; i < obj_count_190; i++)
    {
        char flag;
        if (objs_18c[i]) {
            flag = 1;
            sub_4BEBD0(fd, &flag, 1);
            objs_18c[i]->Save_58A2B0(fd);
        } else {
            flag = 0;
            sub_4BEBD0(fd, &flag, 1);
        }
    }
    sub_4BEBD0(fd, &entry_count_50, 2);
    for (i = 0; i < entry_count_50; i++)
        entries_54[i]->Save_014(fd);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E7250 — slot +0xF4: create `name` and write the world through slot +0xF8.
MATCH_FUNC(0x5E7250)
void RGE_Game_World::Save_5E7250(char* name)
{
    int fd = sub_4BE7E0(name, 0x8309, 0x180);
    if (fd != -1) {
        Save_0f8(fd);
        sub_4BE860(fd);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5E7290)
char RGE_Game_World::SaveFile_5E7290(char* name)
{
    char path[300];
    sprintf_5FCE14(path, "%s%s", (g_game_6645c4->progInfo_24->dir_d44), name);
    int fd = sub_4BE7E0(path, 0x8301, 0x180);
    if (fd != -1) {
        Save_100(fd, name);
        sub_4BE860(fd);
        if (g_73fe40 != 0) {
            unlink_5FCC68(path);
            return 0;
        }
        return 1;
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// WIP: full size, frame and flow match; left: the two write loops load the
// master type byte into cl where ours uses al (one byte each, 6 lines). Tried
// t/m locals, char/int t, continue-style filters, permute (38 lines best).
// W4-15: inline Keep() helper, m + uchar t, `!(t == 0x50 && placed)`: no gain.
// W7-9: ralog: the type byte is a temp with no preference, tie -> eax (orig
// cl); m/t/int/char/switch/continue/operand-order forms: 44..158 lines.
// W8: ralog again: both write-loop type temps colour eax with no terms; no new lever. Park.
// Wave close-0 (11 -> 6): items before num in the second count loop too (the
// permuter's num-first order there loaded +8 before +4). Left: only the two
// write loops' type byte (orig cl, ours al; the temp has no colour terms).
WIP_FUNC(0x5E7330)
void RGE_Game_World::Save_5E7330(int fd, char* name)
{
    int n = player_count_48;
    int i;
    float hp;
    g_73fe40 = 0;
    sub_4BE950(fd, &g_661450, 4);
    g_game_6645c4->Save_41CCC0(fd);
    sub_4BEBD0(fd, &next_id_80, 4);
    obj_6c->Save_00c(fd);
    map_34->SaveTiles_47D7E0(fd);
    sub_4BEBD0(fd, &n, 4);
    for (i = 1; i < player_count_48; i++)
        players_4c[i]->Slot_060(fd);
    for (int p = 0; p < player_count_48; p++) {
        int cnt = 0;
        int k;
        T5E7330Obj** items;
        int num;
        T5E7330List* l = ((T5E7330List*)players_4c[p]->list_78);
        items = l->items_4;
        num = l->count_8;
        for (k = 0; k < num; k++) {
            T5E7330Obj* o = items[k];
            unsigned char t = o->master_8->type_04;
            if (t != 0x19 && (t != 0x50 || o->placed_1c4 == 0))
                cnt++;
        }
        l = ((T5E7330List*)players_4c[p]->list_7c);
        items = l->items_4;
        num = l->count_8;
        for (k = 0; k < num; k++) {
            T5E7330Obj* o = items[k];
            unsigned char t = o->master_8->type_04;
            if (t != 0x19 && (t != 0x50 || o->placed_1c4 == 0))
                cnt++;
        }
        sub_4BEBD0(fd, &cnt, 4);
        l = ((T5E7330List*)players_4c[p]->list_78);
        items = l->items_4;
        num = l->count_8;
        for (k = 0; k < num; k++) {
            T5E7330Obj* o = items[k];
            RGE_Master_Static_Object* m = o->master_8;
            if (m->type_04 != 0x19 && (m->type_04 != 0x50 || o->placed_1c4 == 0)) {
                short attr;
                int none;
                sub_4BEBD0(fd, &o->x_38, 4);
                sub_4BEBD0(fd, &o->y_3c, 4);
                sub_4BEBD0(fd, &o->z_40, 4);
                sub_4BEBD0(fd, &o->id_4, 4);
                sub_4BEBD0(fd, &o->master_8->id_10, 2);
                sub_4BEBD0(fd, &o->field_48, 1);
                if (o->master_8->type_04 > 0x1e)
                    hp = o->hp_b8;
                else
                    hp = (float)o->hp_35;
                sub_4BEBD0(fd, &hp, 4);
                attr = o->hp_35;
                if (o->attr_arg_10 && o->attr_18)
                    attr = o->attr_18->Get_004(o->attr_arg_10);
                sub_4BEBD0(fd, &attr, 2);
                none = 0;
                if (o->link_20)
                    sub_4BEBD0(fd, &o->link_20->id_4, 4);
                else
                    sub_4BEBD0(fd, &none, 4);
            }
        }
        l = ((T5E7330List*)players_4c[p]->list_7c);
        items = l->items_4;
        num = l->count_8;
        for (k = 0; k < num; k++) {
            T5E7330Obj* o = items[k];
            RGE_Master_Static_Object* m = o->master_8;
            if (m->type_04 != 0x19 && (m->type_04 != 0x50 || o->placed_1c4 == 0)) {
                short attr;
                int none;
                sub_4BEBD0(fd, &o->x_38, 4);
                sub_4BEBD0(fd, &o->y_3c, 4);
                sub_4BEBD0(fd, &o->z_40, 4);
                sub_4BEBD0(fd, &o->id_4, 4);
                sub_4BEBD0(fd, &o->master_8->id_10, 2);
                sub_4BEBD0(fd, &o->field_48, 1);
                if (o->master_8->type_04 > 0x1e)
                    hp = o->hp_b8;
                else
                    hp = (float)o->hp_35;
                sub_4BEBD0(fd, &hp, 4);
                attr = o->hp_35;
                if (o->attr_arg_10 && o->attr_18)
                    attr = o->attr_18->Get_004(o->attr_arg_10);
                sub_4BEBD0(fd, &attr, 2);
                none = 0;
                if (o->link_20)
                    sub_4BEBD0(fd, &o->link_20->id_4, 4);
                else
                    sub_4BEBD0(fd, &none, 4);
            }
        }
    }
    sub_4BEBD0(fd, &n, 4);
    for (i = 1; i < n; i++)
        players_4c[i]->LoadState_4AB560(fd);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5E7710)
char RGE_Game_World::Load_5E7710(int a1, int a2)
{
    int skip;
    int ver;
    char path[300];
    g_7726b8 = 0;
    AssignColors_0bc((TWorldScen*)a2);
    sprintf_5FCE14(path, "%s%s", g_game_6645c4->progInfo_24->dir_d44, (char*)a1);
    if (a1) {
        int fd = sub_4BE760(path, 0x8000);
        if (fd != -1) {
            sub_4BE920(fd, &ver, 4);
            if (ver == g_652acc) {
                Load_084(fd, a2);
                return 1;
            }
            if (ver == g_652a64) {
                Load_088(fd, a2);
                return 1;
            }
            if (ver == g_652a5c) {
                sub_4BE920(fd, &skip, 4);
                if (skip > 0) {
                    void* buf = malloc_5F8F80(skip);
                    if (buf == 0) {
                        sub_4BE860(fd);
                        return 0;
                    }
                    sub_4BE920(fd, buf, skip);
                    free_5F90B0(buf);
                }
                Load_088(fd, a2);
                return 1;
            }
            if (ver == g_652a54) {
                Load_08c(fd, a2);
                return 1;
            }
            if (ver == g_661498) {
                Load_090(fd, a2);
                return 1;
            }
            if (ver == g_661490) {
                Load_094(fd, a2);
                return 1;
            }
            if (ver == g_661488) {
                Load_098(fd, a2);
                return 1;
            }
            if (ver == g_661480) {
                Load_09c(fd, a2);
                return 1;
            }
            if (ver == g_661478) {
                Load_0a0(fd, a2);
                return 1;
            }
            if (ver == g_661470) {
                Load_0a0(fd, a2);
                return 1;
            }
            if (ver == g_661468) {
                Load_0a4(fd, a2);
                return 1;
            }
            if (ver == g_661460) {
                Load_0a8(fd, a2);
                return 1;
            }
            if (ver == g_65e2a8 || ver == g_65e2a0 || ver == g_65e298 || ver == g_65e290 ||
                ver == g_661450) {
                Load_0ac(fd, a2, ver);
                return 1;
            }
            if (ver == g_661458) {
                Load_0a0(fd, a2);
                return 1;
            }
            sub_4BE860(fd);
        }
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5E7A00)
char RGE_Game_World::Load_5E7A00(int a1)
{
    int ver;
    g_7726b8 = 0;
    AssignColors_0bc((TWorldScen*)a1);
    int fd = ((T5E7A00Game*)g_game_6645c4)->M_421CC0();
    if (fd != -1) {
        sub_4BE920(fd, &ver, 4);
        if (ver == g_652acc)
            Load_084(fd, a1);
        else if (ver == g_652a64)
            Load_088(fd, a1);
        else if (ver == g_652a5c) {
            int skip;
            sub_4BE920(fd, &skip, 4);
            if (skip > 0) {
                void* buf = malloc_5F8F80(skip);
                if (buf == 0) {
                    sub_4BE860(fd);
                    return 0;
                }
                sub_4BE920(fd, buf, skip);
                free_5F90B0(buf);
            }
            Load_088(fd, a1);
        } else if (ver == g_652a54)
            Load_08c(fd, a1);
        else if (ver == g_661498)
            Load_090(fd, a1);
        else if (ver == g_661490)
            Load_094(fd, a1);
        else if (ver == g_661488)
            Load_098(fd, a1);
        else if (ver == g_661480)
            Load_09c(fd, a1);
        else if (ver == g_661478)
            Load_0a0(fd, a1);
        else if (ver == g_661470)
            Load_0a0(fd, a1);
        else if (ver == g_661468)
            Load_0a4(fd, a1);
        else if (ver == g_661460)
            Load_0a8(fd, a1);
        else if (ver == g_65e2a8 || ver == g_65e2a0 || ver == g_65e298 || ver == g_65e290 ||
                 ver == g_661450)
            Load_0ac(fd, a1, ver);
        else
            goto fail;
        g_game_6645c4->GetProfileIndices_41CED0(&field_c4, &field_c8, &field_cc);
        return 1;
    fail:
        sub_4BE860(fd);
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E7C20 — slot +0x74: type 0 adds base player `id` (0x4AA600 over the
// civ entry).
MATCH_FUNC(0x5E7C20)
void RGE_Game_World::AddPlayer_5E7C20(short id, char a2, char type, char civ, char* name)
{
    if (type == 0)
        players_4c[id] = (RGE_Player*)new TWorldPlayerNew(this, entries_54[(unsigned char)civ], id,
                                                            name, civ, 1);
}
#pragma intrinsic(strcmp)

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
MATCH_FUNC(0x5E7CB0)
void RGE_Game_World::M_5E7CB0(int a1)
{
    (*(T47D8B0 **)&this->map_34)->LoadTiles_47D8B0(a1, 0);
}
#undef P5CA
#undef S84
#undef O6C
#undef P5CD

#pragma function(strcmp)
MATCH_FUNC(0x5E7CD0)
void RGE_Game_World::LoadPlayers_5E7CD0(int fd, void* setup)
{
    float a;
    float b;
    float c;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    char skip13[13];
    int map[9];
    int i;
    int v80;
    char x;
    char y;
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    short n = player_count_48;
    for (i = 0; i < n; i++)
        for (i = 0; i < 9; i++)
            map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 0; i < count; i++) {
        sub_4BE980(fd, &x, 1);
        sub_4BE980(fd, &y, 1);
    }
    next_id_80 = v80;
    for (int k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &b, 4);
            sub_4BE980(fd, &c, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            if (k < player_count_48 && map[k] >= 0 && players_4c[k] != 0) {
                fixed_8c = 1;
                fixed_id_88 = id;
                players_4c[map[k]]->Create_4AB250(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, skip13, 13);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.0f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.0f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j])
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E7FA0 — slot +0x88: 0x5E7CD0 for a v1.02/1.03 saved game (clears
// g_7726b8 first, version 1.03, objects need only a mapped player).
MATCH_FUNC(0x5E7FA0)
void RGE_Game_World::LoadPlayers_5E7FA0(int fd, void* setup)
{
    float a;
    float b;
    float c;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    char skip13[13];
    int map[9];
    int i;
    int v80;
    char x;
    char y;
    g_7726b8 = 0;
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    short n = player_count_48;
    for (i = 0; i < n; i++)
        for (i = 0; i < 9; i++)
            map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 0; i < count; i++) {
        sub_4BE980(fd, &x, 1);
        sub_4BE980(fd, &y, 1);
    }
    next_id_80 = v80;
    for (int k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &b, 4);
            sub_4BE980(fd, &c, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            if (map[k] >= 0 && players_4c[map[k]] != 0) {
                fixed_8c = 1;
                fixed_id_88 = id;
                players_4c[map[k]]->Create_4AB250(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, skip13, 13);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.03f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.03f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E8290 — slot +0x8C: 0x5E7FA0 for a v1.04 saved game (skips a leading
// raw block first).
MATCH_FUNC(0x5E8290)
void RGE_Game_World::LoadPlayers_5E8290(int fd, void* setup)
{
    float a;
    float b;
    float c;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    char skip13[13];
    int map[9];
    int i;
    int v80;
    char x;
    char y;
    int skip;
    g_7726b8 = 0;
    sub_4BE920(fd, &skip, 4);
    if (skip > 0) {
        void* buf = malloc_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        free_5F90B0(buf);
    }
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    short n = player_count_48;
    for (i = 0; i < n; i++)
        for (i = 0; i < 9; i++)
            map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 0; i < count; i++) {
        sub_4BE980(fd, &x, 1);
        sub_4BE980(fd, &y, 1);
    }
    next_id_80 = v80;
    for (int k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &b, 4);
            sub_4BE980(fd, &c, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            if (map[k] >= 0 && players_4c[map[k]] != 0) {
                fixed_8c = 1;
                fixed_id_88 = id;
                players_4c[map[k]]->Create_4AB250(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, skip13, 13);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.04f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.04f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E85D0 — slot +0x90: v1.05 saved game, 0x5E88C0 without the second
// per-player block (LoadA only, version 1.04).
MATCH_FUNC(0x5E85D0)
void RGE_Game_World::LoadPlayers_5E85D0(int fd, void* setup)
{
    int skip;
    float a;
    float b;
    float c;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    int map[9];
    int i;
    g_7726b8 = 0;
    sub_4BE920(fd, &skip, 4);
    if (skip > 0) {
        void* buf = malloc_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        free_5F90B0(buf);
    }
    int v80;
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    short n = player_count_48;
    for (i = 0; i < n; i++)
        for (i = 0; i < 9; i++)
            map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.04f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.04f);
    }
    next_id_80 = v80;
    for (int k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &b, 4);
            sub_4BE980(fd, &c, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            if (map[k] >= 0 && players_4c[map[k]] != 0) {
                fixed_id_88 = id;
                fixed_8c = 1;
                players_4c[map[k]]->Create_4AB250(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E8C20 / 0x5E8F80 / 0x5E92E0 (slots +0x98..+0xA0) below are byte-identical
// except the version float (1.07 / 1.08 / 1.11).
MATCH_FUNC(0x5E88C0)
void RGE_Game_World::LoadPlayers_5E88C0(int fd, void* setup)
{
    int skip;
    float a;
    float b;
    float c;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    int map[9];
    int i;
    g_7726b8 = 0;
    sub_4BE920(fd, &skip, 4);
    if (skip > 0) {
        void* buf = malloc_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        free_5F90B0(buf);
    }
    int v80;
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    short n = player_count_48;
    for (i = 0; i < n; i++)
        for (i = 0; i < 9; i++)
            map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.06f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.06f);
    }
    next_id_80 = v80;
    for (int k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &b, 4);
            sub_4BE980(fd, &c, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            if (map[k] >= 0 && players_4c[map[k]] != 0) {
                fixed_id_88 = id;
                fixed_8c = 1;
                players_4c[map[k]]->Create_4AB250(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->LoadGated_4AB660(fd, (short*)(map), 1.06f);
        else
            players_4c[0]->LoadGated_4AB660(fd, (short*)(map), 1.06f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E8C20 — slot +0x98: 0x5E88C0 for a v1.07 saved game.
MATCH_FUNC(0x5E8C20)
void RGE_Game_World::LoadPlayers_5E8C20(int fd, void* setup)
{
    int skip;
    float a;
    float b;
    float c;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    int map[9];
    int i;
    g_7726b8 = 0;
    sub_4BE920(fd, &skip, 4);
    if (skip > 0) {
        void* buf = malloc_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        free_5F90B0(buf);
    }
    int v80;
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    short n = player_count_48;
    for (i = 0; i < n; i++)
        for (i = 0; i < 9; i++)
            map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.07f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.07f);
    }
    next_id_80 = v80;
    for (int k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &b, 4);
            sub_4BE980(fd, &c, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            if (map[k] >= 0 && players_4c[map[k]] != 0) {
                fixed_id_88 = id;
                fixed_8c = 1;
                players_4c[map[k]]->Create_4AB250(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->LoadGated_4AB660(fd, (short*)(map), 1.07f);
        else
            players_4c[0]->LoadGated_4AB660(fd, (short*)(map), 1.07f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E8F80 — slot +0x9C: 0x5E88C0 for a v1.08 saved game.
MATCH_FUNC(0x5E8F80)
void RGE_Game_World::LoadPlayers_5E8F80(int fd, void* setup)
{
    int skip;
    float a;
    float b;
    float c;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    int map[9];
    int i;
    g_7726b8 = 0;
    sub_4BE920(fd, &skip, 4);
    if (skip > 0) {
        void* buf = malloc_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        free_5F90B0(buf);
    }
    int v80;
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    short n = player_count_48;
    for (i = 0; i < n; i++)
        for (i = 0; i < 9; i++)
            map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.08f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.08f);
    }
    next_id_80 = v80;
    for (int k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &b, 4);
            sub_4BE980(fd, &c, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            if (map[k] >= 0 && players_4c[map[k]] != 0) {
                fixed_id_88 = id;
                fixed_8c = 1;
                players_4c[map[k]]->Create_4AB250(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->LoadGated_4AB660(fd, (short*)(map), 1.08f);
        else
            players_4c[0]->LoadGated_4AB660(fd, (short*)(map), 1.08f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E92E0 — slot +0xA0: 0x5E88C0 for a v1.11 saved game.
MATCH_FUNC(0x5E92E0)
void RGE_Game_World::LoadPlayers_5E92E0(int fd, void* setup)
{
    int skip;
    float a;
    float b;
    float c;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    int map[9];
    int i;
    g_7726b8 = 0;
    sub_4BE920(fd, &skip, 4);
    if (skip > 0) {
        void* buf = malloc_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        free_5F90B0(buf);
    }
    int v80;
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    short n = player_count_48;
    for (i = 0; i < n; i++)
        for (i = 0; i < 9; i++)
            map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.11f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.11f);
    }
    next_id_80 = v80;
    for (int k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &b, 4);
            sub_4BE980(fd, &c, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            if (map[k] >= 0 && players_4c[map[k]] != 0) {
                fixed_id_88 = id;
                fixed_8c = 1;
                players_4c[map[k]]->Create_4AB250(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->LoadGated_4AB660(fd, (short*)(map), 1.11f);
        else
            players_4c[0]->LoadGated_4AB660(fd, (short*)(map), 1.11f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5E9640 — slot +0xA4: 0x5E88C0 for a v1.12 saved game, plus slot +0x64
// before the close.
MATCH_FUNC(0x5E9640)
void RGE_Game_World::LoadPlayers_5E9640(int fd, void* setup)
{
    int skip;
    float a;
    float b;
    float c;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    int map[9];
    int i;
    g_7726b8 = 0;
    sub_4BE920(fd, &skip, 4);
    if (skip > 0) {
        void* buf = malloc_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        free_5F90B0(buf);
    }
    int v80;
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    for (i = 0; i < 9; i++)
        map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.12f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.12f);
    }
    next_id_80 = v80;
    for (int k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &b, 4);
            sub_4BE980(fd, &c, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            if (map[k] >= 0 && players_4c[map[k]] != 0) {
                fixed_id_88 = id;
                fixed_8c = 1;
                players_4c[map[k]]->Create_4AB250(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->LoadGated_4AB660(fd, (short*)(map), 1.12f);
        else
            players_4c[0]->LoadGated_4AB660(fd, (short*)(map), 1.12f);
    }
    slot_064();
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5E9990)
void RGE_Game_World::LoadPlayers_5E9990(int fd, void* setup)
{
    int skip;
    float a;
    float b;
    float c;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    int extra;
    int map[9];
    int i;
    int k;
    g_7726b8 = 0;
    sub_4BE920(fd, &skip, 4);
    if (skip > 0) {
        void* buf = malloc_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        free_5F90B0(buf);
    }
    int v80;
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    for (i = 0; i < 9; i++)
        map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.12f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.12f);
    }
    next_id_80 = v80;
    for (k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            sub_4BE980(fd, &a, 4);
            sub_4BE980(fd, &b, 4);
            sub_4BE980(fd, &c, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            sub_4BE980(fd, &extra, 4);
            if (map[k] >= 0 && players_4c[map[k]] != 0) {
                fixed_id_88 = id;
                fixed_8c = 1;
                T5E9990Obj* o = ((T5E9990Obj*)players_4c[map[k]]->Create_4AB250(a, b, c, f28, f24, f20));
                fixed_8c = 0;
                if (extra > 0)
                    o->field_20 = extra;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->LoadGated_4AB660(fd, (short*)(map), 1.12f);
        else
            players_4c[0]->LoadGated_4AB660(fd, (short*)(map), 1.12f);
    }
    for (k = 0; k < count; k++) {
        if (k < player_count_48 && map[k] > -1 && players_4c[map[k]] != 0) {
            T5E9990List* l = ((T5E9990List*)players_4c[map[k]]->list_78);
            T5E9990Unit** items = l->items_4;
            int n = l->count_8;
            for (int u = 0; u < n; u++)
                items[u]->Fixup_02c();
        }
    }
    slot_064();
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5E9D50)
void RGE_Game_World::Load_5E9D50(int fd, int a2, int ver)
{
    void* setup = (void*)a2;
    int skip;
    float x;
    float y;
    float z;
    int id;
    int f20;
    char f24;
    short f28;
    int objs;
    int extra;
    int map[9];
    int i;
    int k;
    g_7726b8 = 0;
    sub_4BE920(fd, &skip, 4);
    if (skip > 0) {
        void* buf = malloc_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        free_5F90B0(buf);
    }
    int v80;
    sub_4BE980(fd, &v80, 4);
    Init6C_110(fd, this);
    Load_078(fd);
    for (i = 0; i < 9; i++)
        map[i] = -1;
    for (i = 0; i < player_count_48; i++)
        map[((int*)((char*)setup + 0x270))[i]] = i;
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->Load_4AB2C0(fd, map, 1.12f);
        else
            players_4c[0]->Load_4AB2C0(fd, map, 1.12f);
    }
    next_id_80 = v80;
    for (k = 0; k < count; k++) {
        sub_4BE980(fd, &objs, 4);
        for (int j = 0; j < objs; j++) {
            short attr;
            sub_4BE980(fd, &x, 4);
            sub_4BE980(fd, &y, 4);
            sub_4BE980(fd, &z, 4);
            sub_4BE980(fd, &id, 4);
            sub_4BE980(fd, &f28, 2);
            sub_4BE980(fd, &f24, 1);
            sub_4BE980(fd, &f20, 4);
            if (f28 == 0x66 || f28 == 0x42 || f28 == 0x3b) {
                x = (float)(int)x + 0.5f;
                y = (float)(int)y + 0.5f;
            }
            attr = -1;
            if (ver != g_65e2a8)
                sub_4BE980(fd, &attr, 2);
            sub_4BE980(fd, &extra, 4);
            if (map[k] >= 0 && players_4c[map[k]] != 0) {
                fixed_id_88 = id;
                fixed_8c = 1;
                T5E9D50Obj* o = ((T5E9D50Obj*)players_4c[map[k]]->Create_4AB250(x, y, z, f28, f24, f20));
                fixed_8c = 0;
                if (o) {
                    if (attr != -1) {
                        if (o->attr_18)
                            o->attr_18->Set_01c(o->attr_arg_10, attr);
                        else if (attr != 0 && o->hp_35 == 0)
                            o->SetFacing_52C200(attr);
                    }
                    if (extra > 0)
                        o->link_20 = extra + 1;
                }
            }
        }
    }
    float vb = 1.13f;
    if (ver == g_65e2a8 || ver == g_65e2a0 || ver == g_65e298)
        vb = 1.12f;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        RGE_Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = players_4c[map[i]]) != 0)
            p->LoadGated_4AB660(fd, (short*)(map), vb);
        else
            players_4c[0]->LoadGated_4AB660(fd, (short*)(map), vb);
    }
    for (k = 0; k < count; k++) {
        if (k < player_count_48 && map[k] > -1 && players_4c[map[k]] != 0) {
            T5E9990List* l = ((T5E9990List*)players_4c[map[k]]->list_78);
            T5E9990Unit** items = l->items_4;
            int n = l->count_8;
            for (int u = 0; u < n; u++)
                items[u]->Fixup_02c();
        }
    }
    slot_064();
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            players_4c[map[j]]->InitAI_4AAFC0(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA1F0 — pick the player whose byte +0xA0 equals id: the first one when
// +0x11C is -1, else the next one after +0x11C (wrapping).
MATCH_FUNC(0x5EA1F0)
void RGE_Game_World::NextPlayer_5EA1F0(int id)
{
    int cur = player_index_11c;
    if (cur == -1) {
        for (int i = 0; i < player_count_48; i++) {
            if (players_4c[i]->f_a0 == id) {
                player_index_11c = i;
                return;
            }
        }
        return;
    }
    int n = player_count_48;
    int i = player_index_11c;
    int k = 0;
    while (i < n && k < n) {
        if (players_4c[i]->f_a0 == id && i != player_index_11c) {
            player_index_11c = i;
            return;
        }
        i = (i + 1) % n;
        k++;
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA290 — subtract a2 from the +0x118 ms counter, saturating at 0;
// returns the old value when it saturates, else the new one.
MATCH_FUNC(0x5EA290)
unsigned RGE_Game_World::SubMs_5EA290(unsigned a2)
{
    unsigned result = (unsigned)this->scaled_ms_118;
    if (result < a2) {
        this->scaled_ms_118 = 0;
        return result;
    }
    result -= a2;
    this->scaled_ms_118 = result;
    return result;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA2C0 — id of the first object of master type `type` on tile (x, y),
// filtered by owner (flag: only `player`'s / only others'); *count gets the
// tile's object count. -1 when none.
MATCH_FUNC(0x5EA2C0)
int RGE_Game_World::FindObj_5EA2C0(int player, int type, int x, int y, int* count, int flag)
{
    if (x >= 0 && y >= 0 && x < map_34->width && y < map_34->height) {
        TWorldTile* t = &((TWorldTile**)map_34->rows)[y][x];
        *count = t->count_d;
        int n = t->count_d;
        for (int i = 0; i < n; i++) {
            TWorldTileObj* o = t->objs_14[i];
            if (o == 0)
                return -1;
            if (player != -1) {
                if (o->owner_c->player_id != player && flag == 0)
                    continue;
                if (o->owner_c->player_id == player && flag != 0)
                    continue;
            }
            if (o->master_8->cls_16 == type)
                return o->id_4;
        }
        return -1;
    }
    *count = 0;
    return -1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5EA3A0)
int RGE_Game_World::Get194_5EA3A0()
{
    if (field_194 == -1)
        field_194 = g_game_6645c4->Get9BE_4219E0();
    return field_194;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA3D0 / 0x5EA3F0 — map flags +0x8ECD (all visible; true without a
// map) and +0x8ECE (explored; false without a map).
MATCH_FUNC(0x5EA3D0)
bool RGE_Game_World::AllVisible_5EA3D0()
{
    char* p = (char*)this->map_34;
    if (p == 0)
        return true;
    return *(bool*)(p + 0x8ecd);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5EA3F0)
bool RGE_Game_World::Explored_5EA3F0()
{
    char* p = (char*)this->map_34;
    if (p == 0)
        return false;
    return *(bool*)(p + 0x8ece);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5EA410)
int RGE_Game_World::M_5EA410(int unused)
{
    (void)unused;
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA420 — object registered under `id` (+0xB8[-id] for negative ids,
// +0xAC[id] otherwise), or 0 when out of range.
MATCH_FUNC(0x5EA420)
RGE_Action_Object* RGE_Game_World::GetObject_5EA420(int id)
{
    if (id < 0) {
        int n = -id;
        if (n < neg_id_count_c0)
            return (RGE_Action_Object*)neg_ids_b8[n];
    }
    if (id > -1 && id < id_count_b4 && ids_ac)
        return (RGE_Action_Object*)ids_ac[id];
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA470 — hand out the next free non-negative id (skipping used slots),
// or the fixed id while +0x8C is set.
MATCH_FUNC(0x5EA470)
int RGE_Game_World::NextId_5EA470()
{
    if (!fixed_8c) {
        while (id_count_b4 - 1 >= next_id_80 && ids_ac[next_id_80])
            next_id_80++;
        return next_id_80++;
    }
    return fixed_id_88;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA4D0 — hand out the next negative id (counting down), or the fixed id
// while +0x8C is set (keeping the counter below it).
MATCH_FUNC(0x5EA4D0)
int RGE_Game_World::NextNegId_5EA4D0()
{
    if (fixed_8c) {
        if (fixed_id_88 >= next_neg_id_84)
            return fixed_id_88;
        return next_neg_id_84 = fixed_id_88 - 1, fixed_id_88;
    }
    return next_neg_id_84--;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5EA510)
int RGE_Game_World::Add_5EA510(RGE_Static_Object* o)
{
#ifndef MATCHED_NATIVE
    int idx = o->id_04;
    if (idx >= 0) {
        if (id_count_b4 - 1 < idx) {
            int n = id_count_b4 * 2;
            if (n < idx)
                n = (int)(idx * 1.1f);
            int* p = (int*)new_5F8F60(n * 4);
            if (!p)
                return 0;
            int i;
            for (i = 0; i < id_count_b4; i++)
                p[i] = (int)ids_ac[i];
            for (; i < n; i++)
                p[i] = 0;
            free_5F90B0(ids_ac);
            ids_ac = (E5E2Obj**)p;
            g_772274 = (int)p;
            id_count_b4 = n;
        }
        RGE_Static_Object* old = (RGE_Static_Object*)ids_ac[o->id_04];
        ids_ac[o->id_04] = (E5E2Obj*)(int)o;
        id_used_b0++;
        if (old && fixed_8c) {
            fixed_8c = 0;
            old->Reid_527430();
        }
    } else {
        idx = -idx;
        if (neg_id_count_c0 - 1 < idx) {
            int n = neg_id_count_c0 * 2;
            if (n < idx)
                n = (int)(idx * 1.1f);
            int* p = (int*)new_5F8F60(n * 4);
            if (!p)
                return 0;
            int i;
            for (i = 0; i < neg_id_count_c0; i++)
                p[i] = neg_ids_b8[i];
            for (; i < n; i++)
                p[i] = 0;
            free_5F90B0(neg_ids_b8);
            neg_ids_b8 = p;
            neg_id_count_c0 = n;
        }
        neg_ids_b8[idx] = (int)o;
        neg_id_used_bc++;
    }
    return 1;
#else
    return 0;
#endif
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA6E0 — slot +0x118: clear an id slot; negative ids index +0xB8
// (count +0xC0), others +0xAC (count +0xB4). Returns 1 when in range.
MATCH_FUNC(0x5EA6E0)
int RGE_Game_World::ClearId_5EA6E0(int id)
{
    int neg;
    if (id < 0 && (neg = -id) < neg_id_count_c0)
    {
        neg_ids_b8[neg] = 0;
        return 1;
    }
    if (id > -1 && id < id_count_b4)
    {
        ids_ac[id] = 0;
        return 1;
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA740 — tell the 0x66FA50 manager about the map size.
MATCH_FUNC(0x5EA740)
int RGE_Game_World::MapNotify_5EA740()
{
    RGE_Map* map = map_34;
    if (map == 0)
        return 0;
    g_66FA50.Init_4A8320(map->width, map->height, map, this);
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA770 — push a value onto list 10/20/30/40/50/60/25 (+0xF8..+0x110);
// 0 for any other list id.
MATCH_FUNC(0x5EA770)
char RGE_Game_World::PushList_5EA770(unsigned char which, int v)
{
    switch (which)
    {
    case 10: lists_f8[0]->Add_499D90(v); return 1;
    case 20: lists_f8[1]->Add_499D90(v); return 1;
    case 30: lists_f8[2]->Add_499D90(v); return 1;
    case 40: lists_f8[3]->Add_499D90(v); return 1;
    case 50: lists_f8[4]->Add_499D90(v); return 1;
    case 60: lists_f8[5]->Add_499D90(v); return 1;
    case 25: lists_f8[6]->Add_499D90(v); return 1;
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EA880 — pop the head value of list 10/20/25/30/40/50/60 (+0xF8..+0x110);
// cases in body-address order (25 last).
MATCH_FUNC(0x5EA880)
int RGE_Game_World::PopList_5EA880(int which)
{
    int v = 0;
    TWorldList* l;
    switch ((unsigned char)which)
    {
    case 10:
        l = lists_f8[0];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 20:
        l = lists_f8[1];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 30:
        l = lists_f8[2];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 40:
        l = lists_f8[3];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 50:
        l = lists_f8[4];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 60:
        l = lists_f8[5];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    case 25:
        l = lists_f8[6];
        if (l->head_4) { v = *l->head_4; l->Remove_499DD0(v, 0); }
        break;
    }
    return v;
}
#pragma intrinsic(strcmp)

#define PL(i) ((RGE_Player*)players_4c[i])
#pragma function(strcmp)
MATCH_FUNC(0x5EA9D0)
void RGE_Game_World::UpdateAllies_5EA9D0()
{
    int i, j, k;
    for (i = 0; i < player_count_48; i++) {
        PL(i)->mask_120 = 0;
        PL(i)->mask_124 = 0;
        PL(i)->mask_128 = 0;
        for (k = 0; k < 9; k++)
            PL(i)->via_12c[k] = 0;
        int* sh = PL(i)->shared_fc;
        for (j = 0; j < 9; j++) {
            if (j == i) {
                sh[j] = 1;
                PL(i)->mask_124 = 1 << i;
                PL(i)->mask_120 = 1 << (i + 16);
            } else
                sh[j] = 0;
        }
    }
    for (i = 1; i < player_count_48; i++) {
        if (PL(i)->ally_all_150 == 1) {
            for (j = 1; j < player_count_48; j++) {
                if (j != i && !PL(i)->diplomacy[j] && !PL(j)->diplomacy[i]) {
                    PL(i)->shared_fc[j] = 1;
                    PL(i)->mask_124 |= 1 << j;
                    PL(i)->mask_120 |= 1 << (j + 16);
                }
            }
        }
        if (PL(i)->attrs[183] != 0.0f) {
            for (j = 1; j < player_count_48; j++) {
                PL(i)->mask_124 |= 1 << j;
                PL(i)->mask_120 |= 1 << (j + 16);
            }
        }
    }
    for (i = 0; i < player_count_48; i++) {
        for (j = 1; j < player_count_48; j++) {
            if (j != i && PL(i)->shared_fc[j] == 0) {
                for (k = 1; k < player_count_48; k++) {
                    if (PL(i)->shared_fc[k] == 0 && PL(k)->shared_fc[j] == 1 && PL(k)->shared_fc[i] == 1) {
                        PL(i)->mask_128 |= 1 << j;
                        PL(i)->via_12c[j] |= 1 << k;
                    }
                }
            }
        }
    }
    T5EA9D0Obj* o = (T5EA9D0Obj*)g_game_6645c4->slot_011();
    if (o)
        o->Refresh_20(2);
    o = (T5EA9D0Obj*)g_game_6645c4->slot_012();
    if (o)
        o->Refresh_20(2);
}
#undef PL
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EACB0 — the path with this id in the +0x19C ring, or 0.
MATCH_FUNC(0x5EACB0)
TWorldPath* RGE_Game_World::FindPath_5EACB0(int id)
{
    if (id != -1) {
        for (TWorldPath* p = path_head_19c; p != (TWorldPath*)&path_head_19c; p = p->next_00)
            if (p->id_08 == id)
                return p;
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EACE0 — append a new path (id +0x1D4) to the ring at +0x19C.
MATCH_FUNC(0x5EACE0)
TWorldPath* RGE_Game_World::AddPath_5EACE0()
{
    TWorldPath* p = new TWorldPath(next_path_id_1d4);
    if (p == 0)
        return 0;
    p->next_00 = (TWorldPath*)&path_head_19c;
    p->prev_04 = path_tail_1a0;
    path_tail_1a0->next_00 = p;
    path_tail_1a0 = p;
    path_count_1d0++;
    next_path_id_1d4++;
    p->time_1c = world_time_10;
    return p;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5EAD90)
int RGE_Game_World::RemovePath_5EAD90(TWorldPath* p)
{
    if (p == 0)
        return 0;
    path_count_1d0--;
    p->next_00->prev_04 = p->prev_04;
    p->prev_04->next_00 = p->next_00;
    delete p;
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5EADE0)
void RGE_Game_World::ClearPaths_5EADE0()
{
    TWorldPath* head = (TWorldPath*)&path_head_19c;
    TWorldPath* p = path_head_19c;
    while (p != head) {
        TWorldPath* next = p->next_00;
        delete p;
        p = next;
    }
    path_head_19c = head;
    path_tail_1a0 = head;
    path_count_1d0 = 0;
    next_path_id_1d4 = 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EAE40 — save the effect count / next id, then each effect (slot +0xA0).
MATCH_FUNC(0x5EAE40)
void RGE_Game_World::SaveEffects_5EAE40(int fd)
{
    sub_4BEBD0(fd, &effect_count_1dc, 4);
    sub_4BEBD0(fd, &field_1e0, 4);
    for (T5E5CF0Effect* e = effects_1d8->next_bc; e != effects_1d8; e = e->next_bc)
        e->Save_0a0(fd);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EAEA0 — from data version 9.64: load the effect count / next id, then
// that many new effects (0x5EB120, slot +0xA4).
MATCH_FUNC(0x5EAEA0)
void RGE_Game_World::LoadEffects_5EAEA0(int fd)
{
    if (g_6611fc >= 9.64f) {
        rge_read_4BE980(fd, &effect_count_1dc, 4);
        rge_read_4BE980(fd, &field_1e0, 4);
        for (int i = 0; i < effect_count_1dc; i++) {
            T5E5CF0Effect* e = NewEffect_5EB120(0);
            if (e)
                e->Load_0a4(fd);
        }
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5EAF10)
void RGE_Game_World::ClearEffects_5EAF10()
{
    T5E5CF0Effect* e = effects_1d8->next_bc;
    while (e != effects_1d8) {
        T5E5CF0Effect* next = e->next_bc;
        delete e;
        e = next;
    }
    effects_1d8->next_bc = effects_1d8;
    effects_1d8->prev_c0 = effects_1d8;
    effect_count_1dc = 0;
    field_1e0 = 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5EAF70)
void RGE_Game_World::UpdateViews_5EAF70()
{
    for (T5E5CF0Effect* e = effects_1d8->next_bc; e != effects_1d8; e = e->next_bc) {
        if (e->field_f4 == 0 && e->count_d0 > 0) {
            int* ids = e->ids_e4;
            for (int k = 0; k < e->id_count_e8; k++) {
                if (ids[k] != -1 && ids[k] != e->field_c4) {
                    T5E5CF0Effect* o = FindEffect_5EB0F0(ids[k]);
                    if (o != 0 && o->field_f4 != 1) {
                        if (players_4c[e->owner_c8]->field_3c != 1
                            || (float)fabs(e->field_b0 - o->field_b0) <= g_651144) {
                            Vector3 d;
                            d = e->Pos_004() - o->Pos_004();
                            if ((float)sqrt(d.x * d.x + Z_5EAF70(d) * Z_5EAF70(d)) < g_61cda0) {
                                while (o->count_d0 > 0)
                                    e->Add_46BCE0(o->list_d8[0], -1);
                                e->Vote_46B080();
                            }
                        }
                    } else
                        e->Drop_46B230(ids[k]);
                }
            }
        }
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5EB0F0)
T5E5CF0Effect* RGE_Game_World::FindEffect_5EB0F0(int id)
{
    if (id != -1) {
        for (T5E5CF0Effect* e = effects_1d8->next_bc; e != effects_1d8; e = e->next_bc)
            if (e->field_c4 == id)
                return e;
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EB120 — allocate an effect (0x46A700) at the tail of the +0x1D8 list;
// with assign == 1 give it the next id (0x46AE40) and count it.
MATCH_FUNC(0x5EB120)
T5E5CF0Effect* RGE_Game_World::NewEffect_5EB120(int assign)
{
    T5E5CF0Effect* e = new T5E5CF0Effect;
    if (e == 0)
        return 0;
    e->next_bc = effects_1d8;
    e->prev_c0 = effects_1d8->prev_c0;
    effects_1d8->prev_c0->next_bc = e;
    effects_1d8->prev_c0 = e;
    if (assign == 1) {
        e->SetId_46AE40(field_1e0);
        effect_count_1dc++;
        field_1e0++;
    }
    return e;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EB210 — unlink and delete the effect with this id; 1 when found.
MATCH_FUNC(0x5EB210)
int RGE_Game_World::DeleteEffect_5EB210(int id)
{
    for (T5E5CF0Effect* e = effects_1d8->next_bc; e != effects_1d8; e = e->next_bc) {
        if (e->field_c4 == id) {
            effect_count_1dc--;
            e->next_bc->prev_c0 = e->prev_c0;
            e->prev_c0->next_bc = e->next_bc;
            delete e;
            return 1;
        }
    }
    return 0;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x5EB290 — the group (+0x78) shared by every existing object in ids[n];
// -1 when one has none or they differ.
MATCH_FUNC(0x5EB290)
int RGE_Game_World::CommonGroup_5EB290(int* ids, int n)
{
    if (!ids || n <= 0)
        return -1;
    int g = -1;
    for (int i = 0; i < n; i++) {
        RGE_Action_Object* o = GetObject_5EA420(ids[i]);
        if (o) {
            if (o->group_id_78 == -1)
                return -1;
            if (i == 0)
                g = o->group_id_78;
            else if (g != o->group_id_78)
                return -1;
        }
    }
    return g;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x5EB2F0)
float RGE_Game_World::DeltaSec_5EB2F0()
{
    if (g_664534 == 0)
        return delta_sec_a8;
    return g_64d4bc;
}
#pragma intrinsic(strcmp)

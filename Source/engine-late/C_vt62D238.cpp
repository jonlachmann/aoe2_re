#include "C_vt62D238.hpp"
#include "game/T43A410.hpp"   // sim (+0x68) setter 0x43A410


extern void __cdecl sub_5F90B0(void* p);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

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
extern void* __cdecl sub_5F8F60(unsigned size);   // operator new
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
    ids_ac = (int*)sub_5F8F60(id_count_b4 * 4);
    for (i = 0; i < id_count_b4; i++)
        ids_ac[i] = 0;
    neg_ids_b8 = (int*)sub_5F8F60(neg_id_count_c0 * 4);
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
        void** p = (void**)&obj_6c;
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

class Td5e2cf0 {
public:
    void Other_5e2cf0();
};
MATCH_FUNC(0x5E2CD0)
C_vt62D238* C_vt62D238::D_5E2CD0(int flags)
{
    ((Td5e2cf0*)this)->Other_5e2cf0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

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
extern int g_772274;
extern int __cdecl fclose_5FCD00(void* f);
MATCH_FUNC(0x5E2CF0)
TWorld_5E2CF0::~TWorld_5E2CF0()
{
#ifndef MATCHED_NATIVE
    C_vt62D238* w = (C_vt62D238*)this;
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
        sub_5F90B0(w->entries_54);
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
        sub_5F90B0(w->sprites_44);
        w->sprites_44 = 0;
    }
    if (w->sounds_3c) {
        for (i = 0; i < w->sound_count_38; i++)
            delete (TDel51FCB0*)w->sounds_3c[i];
        sub_5F90B0(w->sounds_3c);
        w->sounds_3c = 0;
    }
    if (w->tbl_60) {
        for (i = 0; i < w->tbl_rows_5c; i++) {
            if (w->tbl_60[i]) {
                sub_5F90B0(w->tbl_60[i]);
                sub_5F90B0(w->tbl_64[i]);
            }
        }
        sub_5F90B0(w->tbl_60);
        sub_5F90B0(w->tbl_64);
        w->tbl_60 = 0;
        w->tbl_64 = 0;
    }
    if (w->colors_7c) {
        for (i = 0; i < w->color_count_78; i++)
            delete (TDelV0*)w->colors_7c[i];
        sub_5F90B0(w->colors_7c);
        w->colors_7c = 0;
    }
    if (w->ids_ac) {
        sub_5F90B0(w->ids_ac);
        w->ids_ac = 0;
        g_772274 = 0;
    }
    if (w->neg_ids_b8) {
        sub_5F90B0(w->neg_ids_b8);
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
        sub_5F90B0(w->objs_18c);
        w->objs_18c = 0;
        w->obj_count_190 = 0;
    }
#endif
}

// 0x5E3090 — reset the clocks, turn state and per-player times.
MATCH_FUNC(0x5E3090)
void C_vt62D238::Reset_5E3090()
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

MATCH_FUNC(0x5E51F0)
bool C_vt62D238::M_5E51F0()
{
    return true;
}

// ---- support for 0x5E5CF0 (world update) ----
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

// CRT (0x5FCxxx), fixed-arity views so VC6 can merge stack pops.
extern void __cdecl srand_5FCA3B(unsigned seed);
extern int __cdecl rand_5FCA45();
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* s, unsigned v);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* s);
extern void* __cdecl fopen_5FCE01(const char* name, const char* mode);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt, int a);
extern int __cdecl fprintf_5FD58E(void* f, const char* fmt, int a, int b, int c);
extern int __cdecl fclose_5FCD00(void* f);

class T5E5CF0Comm {
public:
    void M_423AC0();
    int StartPlayback_424240(char* name);     // open for playback
    int WriteTurn_424560(unsigned a, unsigned b, unsigned c);
    void CloseRecord_4241B0();
    int M_424110(char* name);     // open for recording
    int M_424A60(int x, int y, int player);
    int ReadTurn_424620(unsigned* now, unsigned* old, unsigned* delta);
    void ClosePlayback_4242F0();
    int M_424AF0(int* x, int* y, int* z);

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

class T5E5CF0Path {
public:
    int StartTurn_426740(unsigned world_time);
    int GetRandomSeed_42D440();
    int M_42D580(int player);    // player state (2 / 4 = in game)
    void M_4266B0(unsigned seed);
};

class T5E5CF0Sim {
public:
    void Target_43E480(int a, int b, float c, float d);
    void Poll_43A720();
    void Flush_43DAD0();
    void Init_43A420();
    void Save_43A450(int fd);
    void ResetBatch_43A440();

    char pad_0000[0x25c0];
    T5E5CF0Path* path_25c0;      // +0x25C0
};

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
class T5E5CF0ObjAC { public: void Reset_4AF020(); };
class T5E5CF0Obj7DB { public: void Poll_48B5B0(); };

#include "app/C_vt61CE24.hpp"   // Vector3

class T5E5CF0Player {
public:
    virtual ~T5E5CF0Player();
    virtual void slot_004();
    virtual void slot_008();
    virtual void slot_00c();
    virtual void slot_010();
    virtual void slot_014();
    virtual void slot_018();
    virtual int IsAllied_01c(int other);
    virtual void slot_020();
    virtual void slot_024();
    virtual void slot_028();
    virtual void SetAi_02c(char* ai, char* city, char* rules, int type, int a5);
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
    virtual void Load_05c(int a1, int a2, int a3, short a4, char a5, int a6);
    virtual void slot_060();
    virtual void LoadA_064(int fd, int* map, float version);
    virtual void slot_068();
    virtual void LoadB_06c(int fd, int* map, float version);
    virtual void Load_070(int fd);
    virtual void slot_074();
    virtual void slot_078();
    virtual void Update_07c();
    virtual void slot_080();
    virtual void Save_084(int fd);
    virtual void Save_088(int fd);
    virtual void Save_08c(int fd);
    virtual void slot_090();
    virtual void slot_094();
    virtual void slot_098();
    virtual void slot_09c();
    virtual void slot_0a0();
    virtual void slot_0a4();
    virtual void slot_0a8();
    virtual void slot_0ac();
    virtual void slot_0b0();
    virtual void slot_0b4();
    virtual void slot_0b8();
    virtual void slot_0bc();
    virtual void slot_0c0();
    virtual void slot_0c4();
    virtual void slot_0c8();
    virtual void slot_0cc();
    virtual void slot_0d0();
    virtual void slot_0d4();
    virtual void slot_0d8();
    virtual void slot_0dc();
    virtual void slot_0e0();
    virtual void slot_0e4();
    virtual void slot_0e8();
    virtual void slot_0ec();
    virtual void slot_0f0();
    virtual void slot_0f4();
    virtual void slot_0f8();
    virtual void slot_0fc();
    virtual void slot_100();
    virtual void slot_104();
    virtual void slot_108();
    virtual void slot_10c();
    virtual void slot_110();
    virtual void slot_114();
    virtual void slot_118();
    virtual void slot_11c();
    virtual void slot_120();
    virtual void slot_124();
    virtual void WriteStatus_128(void* f, int full);
    virtual void slot_12c();
    virtual void slot_130();
    virtual void EnterTurn_134(int who);
    virtual void LeaveTurn_138(int who);

    void SetPos_4ACA30(int x, int y, int a3);
    void SetTab_4ACB40(char color);   // 0x4ACB40
    void FreeVisible_4AE920();             // 0x4AE920
    void M_4ACB10();             // 0x4ACB10
    void M_4AE910();             // 0x4AE910
    void SetOne_4ACB80();             // 0x4ACB80
    void SetTwo_4ACBA0();             // 0x4ACBA0
    unsigned char State_4ACD30(); // 0x4ACD30 0 playing, 1 won, 2 lost
    char IsAlly_4AD440(int index); // 0x4AD440

    char pad_004[0x38];
    int field_3c;                // +0x3C
    char pad_040[0x40];
    C_global_66DB7C* obj_80;        // +0x80
    char pad_084[0xc];
    C_cluster_45DAB0* obj_90;        // +0x90
    C_global_772278* obj_94;        // +0x94
    char pad_098[0x4];
    int id_9c;                   // +0x9C
    unsigned char index_a0;      // +0xA0
    char pad_0a1;
    char won_a2;                 // +0xA2
    char pad_0a3[0x9];
    T5E5CF0ObjAC obj_ac;         // +0xAC
    char pad_0ad[0x154 - 0xad];
    unsigned char field_154;     // +0x154 (0x5E68E0)
    char pad_155[0x168 - 0x155];
    float view_x_168;            // +0x168
    float view_y_16c;            // +0x16C
};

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
class T5E5CF0Cfg { public: char pad_00[0x2c]; int tile_div_2c; };


#include "types/ui/C_cluster_4A5CE0.h"
#include "ui/C_cluster_49F630.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern int g_664530;
extern int g_64d4b8;
extern int g_664570;
extern int g_7726b4;
extern int g_7726b8;
extern void* g_7726bc;
extern unsigned g_7726c0;
extern T5E5CF0Obj7DB* g_66db7c;

// ---- world loaders / helpers (0x5E3E70..0x5E5CB0) ----
extern void __cdecl rge_read_4BE980(int fd, void* buf, int size);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int size);
extern void* __cdecl calloc_5F8FF0(int n, int size);
extern void __cdecl free_5F90B0(void* p);
typedef void (__cdecl* TWorldLogFn)(int log, const char* fmt, int v);
extern void __cdecl sub_4378C0(int a1, ...);
extern int g_669558;

class TWorldColor;
#include "sim/C_cluster_525610.hpp"   // the sprite record (0x78)
#include "ui/C_cluster_51FB60.hpp"   // the sound record (0x10)
#include "game/C_vt61E15C.hpp"   // the colour table (0x38)
// Constructor views of the world's sound and sprite records (operator new + the C++ ctors these MATCH
// bodies call); the records themselves are C_cluster_51FB60 (sound, 0x10) and C_cluster_525610 (sprite, 0x78).
class TWorldSoundNew {
public:
    TWorldSoundNew(int fd, int a2);              // 0x51FB60
    TWorldSoundNew(void* f, short id);           // 0x51FA70
    char pad_00[0x10];                        // sizeof == 0x10
};
class TWorldSpriteNew {
public:
    TWorldSpriteNew(int fd, C_cluster_51FB60** sounds, C_vt61E15C** colors); // 0x525080
    TWorldSpriteNew(short id);                   // 0x525010
    TWorldSpriteNew(void* f, short id, C_cluster_51FB60** sounds); // 0x525300
    char pad_00[0x78];                        // sizeof == 0x78
};
// ctor-only view of the colour table C_vt61E15C (its ctors are Init_ methods there)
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

// 0x5E30D0 — slot +0x108: when `on`, (re)initialise every sound (0x5200A0).
MATCH_FUNC(0x5E30D0)
void C_vt62D238::InitSounds_5E30D0(char on)
{
    if (on)
        for (int i = 0; i < sound_count_38; i++)
            sounds_3c[i]->Stop_5200A0();
}

// 0x5E3140 — slot +0x14: sounds from a text file ("%hd %hd" count / lines,
// then "%hd" index + the 0x51FA70 sound per line).
MATCH_FUNC(0x5E3140)
char C_vt62D238::LoadSoundsText_5E3140(char* name)
{
    void* f = fopen_5FCE01(name, "r");
    if (f) {
        short n;
        if (fscanf_5FE1FC(f, "%hd %hd", &sound_count_38, &n) != -1) {
            sounds_3c = (C_cluster_51FB60**)calloc_5F8FF0(sound_count_38, 4);
            for (short i = 0; i < n; i++) {
                short id;
                if (fscanf_5FE1FC(f, "%hd", &id) != -1)
                    sounds_3c[id] = (C_cluster_51FB60*)new TWorldSoundNew(f, id);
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
char C_vt62D238::LoadTablesText_5E3280(char* name)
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

// Base-world sub-objects the load slots create (sizes from operator new).
#include "engine-late/TWorldEntry.hpp"
class TWorldMapNew {
public:
    TWorldMapNew(int fd, C_cluster_51FB60** sounds, int a3);                                // 0x47B730
    TWorldMapNew(char* a1, char* a3, char* a4, short a5, short a6, short a7,
                 C_cluster_51FB60** sounds);                                                // 0x47B840
    void LoadTerrainObjects_480AD0(char* name);
    char pad_00[0x9158];
};

// 0x5E3470 — the colors from a text file ("%hd %hd" count / lines, then
// "%hd" index + the 0x423380 color per line).
MATCH_FUNC(0x5E3470)
char C_vt62D238::LoadColorsText_5E3470(char* name)
{
    void* f = fopen_5FCE01(name, "r");
    if (f) {
        short n;
        if (fscanf_5FE1FC(f, "%hd %hd", &color_count_78, &n) != -1) {
            colors_7c = (C_vt61E15C**)calloc_5F8FF0(color_count_78, 4);
            for (short i = 0; i < n; i++) {
                short id;
                if (fscanf_5FE1FC(f, "%hd", &id) != -1)
                    colors_7c[id] = (C_vt61E15C*)new TWorldColor(f, id);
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
char C_vt62D238::LoadSpritesText_5E35B0(char* name)
{
    void* f = fopen_5FCE01(name, "r");
    if (f) {
        short n;
        if (fscanf_5FE1FC(f, "%hd %hd", &sprite_count_40, &n) != -1) {
            sprites_44 = (C_cluster_525610**)calloc_5F8FF0(sprite_count_40, 4);
            short i;
            for (i = 0; i < n; i++) {
                short id;
                if (fscanf_5FE1FC(f, "%hd", &id) != -1)
                    sprites_44[id] = (C_cluster_525610*)new TWorldSpriteNew(f, id, sounds_3c);
            }
            for (short j = 0; j < n; j++)
                if (sprites_44[j] == 0)
                    sprites_44[j] = (C_cluster_525610*)new TWorldSpriteNew(j);
        } else {
            sprite_count_40 = 0;
            sprites_44 = 0;
        }
        fclose_5FCD00(f);
    }
    return 1;
}

// 0x5E37B0 — the entries from a text file ("%hd %hd" count / lines, then
// "%hd %hd" index and flag, loaded by slot +0x20).
MATCH_FUNC(0x5E37B0)
char C_vt62D238::LoadEntriesText_5E37B0(char* name)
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

// 0x5E3740 — slot +0x20: flag 0 entries are base entries (0x497DA0).
MATCH_FUNC(0x5E3740)
void C_vt62D238::LoadEntry_5E3740(short id, short flag, void* src)
{
    if (flag == 0)
        entries_54[id] = new TWorldEntry(src);
}

class T58A130 {
public:
    T58A130();                                // 0x58A130
    virtual void v00();
    void Load_58A160(int fd, C_cluster_525610** sprites, C_cluster_51FB60** sounds);
    void LoadText_58A200(void* f, C_cluster_525610** sprites, C_cluster_51FB60** sounds);
    void Save_58A2B0(int fd);
    char pad_04[0x8];                         // sizeof == 0xC
};
class TWorld18C : public T58A130 {            // vtable 0x62B214
public:
    virtual void v00();
};

// 0x5E3880 — the +0x18C objects from a text file: "%d" table size, "%d"
// line count, then per line "%d %d" (index, unused) and the 0x58A200 load.
// The file is not closed.
MATCH_FUNC(0x5E3880)
char C_vt62D238::LoadObjsText_5E3880(char* name)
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
char C_vt62D238::LoadEntryText_5E39C0(char* name)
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

// 0x5E3AF0 — +0x58 = the tech tree read from `name` (0x462670, 0xC bytes).
class TWorldTechNew {
public:
    TWorldTechNew(char* name);    // 0x462670
    char pad_00[0xc];
};
MATCH_FUNC(0x5E3AF0)
void C_vt62D238::LoadTech_5E3AF0(char* name)
{
#ifndef MATCHED_NATIVE
    tech_58 = (int)new TWorldTechNew(name);
#endif
}

// 0x5E3B50 — slot +0x28: the map (0x47B840; a2 is unused), then its 0x480AD0.
MATCH_FUNC(0x5E3B50)
void C_vt62D238::LoadMap_5E3B50(char* a1, char* a2, char* a3, char* a4, short a5, short a6, short a7,
                                C_cluster_51FB60** sounds, char* a9)
{
    map_34 = (T5E5CF0Map*)new TWorldMapNew(a1, a3, a4, a5, a6, a7, sounds);
    ((TWorldMapNew*)map_34)->LoadTerrainObjects_480AD0(a9);
}

// 0x5E3C00 — slot +0x00: init from a text file: seventeen names and three
// shorts, then the text loaders (slots +0x04..+0x24), the map (+0x28) and
// slot +0x2C.
MATCH_FUNC(0x5E3C00)
char C_vt62D238::Init_5E3C00(void* f)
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
char C_vt62D238::Load_5E3D90(char* out_name, char* in_name)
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
char C_vt62D238::LoadEntry_5E3DE0(int fd, short id, char flag)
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
char C_vt62D238::LoadEntries_5E3E70(int fd)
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
void C_vt62D238::Load_5E3EE0(int fd)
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
void C_vt62D238::LoadColors_5E3FD0(int fd)
{
    rge_read_4BE980(fd, &color_count_78, 2);
    if (color_count_78 > 0)
    {
        colors_7c = (C_vt61E15C**)calloc_5F8FF0(color_count_78, 4);
        for (int i = 0; i < color_count_78; i++)
            colors_7c[i] = (C_vt61E15C*)new TWorldColor(fd);
    }
}

// 0x5E4070 — reads the sound count (+0x38) and builds each sound (0x51FB60).
MATCH_FUNC(0x5E4070)
void C_vt62D238::LoadSounds_5E4070(int fd, int a2)
{
    rge_read_4BE980(fd, &sound_count_38, 2);
    sounds_3c = (C_cluster_51FB60**)calloc_5F8FF0(sound_count_38, 4);
    for (int i = 0; i < sound_count_38; i++)
        sounds_3c[i] = (C_cluster_51FB60*)new TWorldSoundNew(fd, field_a4);
}

// 0x5E4110 — reads the sprite count (+0x40) and the presence table, builds
// each present sprite (0x525080), then links them (0x525610).
MATCH_FUNC(0x5E4110)
void C_vt62D238::LoadSprites_5E4110(int fd)
{
    int i;
    rge_read_4BE980(fd, &sprite_count_40, 2);
    sprites_44 = (C_cluster_525610**)calloc_5F8FF0(sprite_count_40, 4);
    rge_read_4BE980(fd, sprites_44, sprite_count_40 * 4);
    for (i = 0; i < sprite_count_40; i++)
    {
        if (sprites_44[i])
            sprites_44[i] = (C_cluster_525610*)new TWorldSpriteNew(fd, sounds_3c, colors_7c);
    }
    for (i = 0; i < sprite_count_40; i++)
    {
        if (sprites_44[i])
            sprites_44[i]->Link_525610(sprites_44);
    }
}

class TWorld6CNew {                           // 0x19F4-byte +0x6C object
public:
    TWorld6CNew(void* w);                     // 0x4CD4D0
    TWorld6CNew(int a1, int a2);              // 0x4CD5C0
    char pad_00[0x19f4];
};
class TWorld58New { public: TWorld58New(int fd); char pad_00[0xc]; };          // 0x462500
class TWorldSimNew { public: TWorldSimNew(C_vt62D238* w, int a2); char pad_00[0x25c4]; }; // 0x43A380

// 0x5E41F0 — slot +0x110: the +0x6C object (0x4CD5C0).
MATCH_FUNC(0x5E41F0)
void C_vt62D238::Init6C_5E41F0(int a1, int a2)
{
    obj_6c = (T5E5CF0Obj6C*)new TWorld6CNew(a1, a2);
}

// 0x5E4250 — slot +0x10C: the +0x6C object (0x4CD4D0).
MATCH_FUNC(0x5E4250)
void C_vt62D238::Init6C_5E4250(C_vt62D238* w)
{
    obj_6c = (T5E5CF0Obj6C*)new TWorld6CNew(w);
}

// 0x5E42B0 — slot +0x4C: the map (0x47B730) over the sound table.
MATCH_FUNC(0x5E42B0)
void C_vt62D238::LoadMap_5E42B0(int fd, int a2)
{
    map_34 = (T5E5CF0Map*)new TWorldMapNew(fd, sounds_3c, 1);
}

// 0x5E4320 — slot +0x50: the +0x58 object (0x462500).
MATCH_FUNC(0x5E4320)
void C_vt62D238::Load58_5E4320(int fd)
{
    tech_58 = (int)new TWorld58New(fd);
}

// 0x5E4390 — slot +0x58: the 0x25C4-byte sim object (0x43A380).
MATCH_FUNC(0x5E4390)
void C_vt62D238::LoadSim_5E4390(int fd, int a2)
{
    sim_68 = (T5E5CF0Sim*)new TWorldSimNew(this, a2);
}

// 0x5E43F0 — slot +0x5C: load the world body: tables, colors, sounds,
// sprites, map, +0x58, the +0x18C objects (0x58A160 each present one),
// then slot +0x54 and the sim (slot +0x58) with the game object a3.
MATCH_FUNC(0x5E43F0)
void C_vt62D238::Load_5E43F0(int fd, int a2, int a3)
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

// 0x5E4520 — slot +0xC4: open the world file, check "VER 5.7", then the
// slot +0x5C load.
extern int __cdecl rge_open_4BE760(char* name, int mode);
extern void __cdecl rge_close_4BE860(int fd);
MATCH_FUNC(0x5E4520)
char C_vt62D238::Load_5E4520(char* dir, int a, int b)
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
void C_vt62D238::SoundsInit_5E45E0()
{
    for (int i = 0; i < sound_count_38; i++)
        sounds_3c[i]->Stop_5200A0();
}

// 0x5E4610 — set the game object (+0x0C) and hand it to the sim (+0x68,
// 0x43A410).
MATCH_FUNC(0x5E4610)
void C_vt62D238::SetGame_5E4610(int a1)
{
    *(int*)&this->game_0c = a1;
    ((T43A410*)this->sim_68)->SetComm_43A410(a1);
}

// 0x5E4630 — call 0x4AE920 on every present player.
MATCH_FUNC(0x5E4630)
void C_vt62D238::PlayersInit_5E4630()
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
void C_vt62D238::Shutdown_5E4660()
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
                delete players_4c[i];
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

class TWorldPlayerNew {                       // 0x102C-byte base player
public:
    TWorldPlayerNew(int fd, C_vt62D238* w, short id);                  // 0x4A9FD0
    TWorldPlayerNew(C_vt62D238* w, TWorldEntry* e, short id, char* name, char civ,
                    int a6);                                           // 0x4AA600
    char pad_00[0x102c];
};

// 0x5E4830 — slot +0x38: type 0 players are base players (0x4A9FD0),
// then the player's slot +0x70 load.
MATCH_FUNC(0x5E4830)
void C_vt62D238::LoadPlayer_5E4830(int fd, char type, short id)
{
    if (type == 0) {
        players_4c[id] = (T5E5CF0Player*)new TWorldPlayerNew(fd, this, id);
        players_4c[id]->Load_070(fd);
    }
}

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
struct T5E48C0Map { char pad_0000[0x8ef0]; class VisBits* upd_8ef0; void Load_47FE40(int fd); };
#include "types/ui/VisBits.h"
class T5E48C0Game { public: void M_5BCA60(int a, char b, char c); };
#include "types/engine-late/C_cluster_524360.h"
class T5E48C0Player { public: void M_4AC140(int fd); };
class T5E48C0Sim { public: void Load_43A4E0(int fd); };
#include "types/gfx/PList_4A7900.h"
#include "types/game/C_cluster_42E2F0.h"
class T5E48C0Obstr { public: void Terrain_49B5E0(); };
class C_global_66451C;
extern C_global_66451C* g_664520;
extern int g_66db74;
MATCH_FUNC(0x5E48C0)
char C_vt62D238::LoadGame_5E48C0(int fd, int full)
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
            g_6645c4->SelectProfiles_41CF10(field_c4, field_c8, field_cc);
            ((T5E48C0Game*)g_6645c4)->M_5BCA60(opt, opt_b, opt_c);
            g_6645c4->Set9D4_421AB0(1);
        } else
            g_6645c4->Set9D4_421AB0(0);
    }
    rge_read_4BE980(fd, &turn_player_d0, 4);
    for (i = 0; i < 9; i++)
        rge_read_4BE980(fd, &player_time_d4[i], 4);
    ((T5E48C0Map*)map_34)->Load_47FE40(fd);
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
        players_4c = (T5E5CF0Player**)calloc_5F8FF0(player_count_48, 4);
        for (i = 0; i < player_count_48; i++) {
            rge_read_4BE980(fd, &type, 1);
            LoadPlayer_038(fd, type, i);
        }
    }
    UpdateAllies_5EA9D0();
    ((T5E48C0Map*)map_34)->upd_8ef0->Hold_5DE800(1);
    for (i = 0; i < player_count_48; i++)
        ((T5E48C0Player*)players_4c[i])->M_4AC140(fd);
    ((T5E48C0Map*)map_34)->upd_8ef0->Hold_5DE800(0);
    Init6C_110(fd, this);
    if (g_6611fc >= 7.16f) {
        rge_read_4BE980(fd, &field_194, 4);
        if (field_194 != -1)
            g_6645c4->Set9BE_421C20(field_194);
    } else
        field_194 = -1;
    if (g_6611fc >= 10.23f)
        rge_read_4BE980(fd, &field_198, 4);
    else
        field_198 = 0;
    if (field_198)
        g_6645c4->SetCA_421D00();
    else
        g_6645c4->ClearCA_421D40();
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
            if (g_6645c4->Get9A9_4217B0()) {
                g_6645c4->Set_422220(i, v);
                ((C_cluster_42E2F0*)g_664520)->SetName_42E360(i, name);
                ((C_cluster_42E2F0*)g_664520)->SetPlayerState_42D5B0(i, st);
            }
        }
    }
    if (g_6611fc >= 11.35f) {
        for (i = 0; i < 9; i++) {
            int b;
            rge_read_4BE980(fd, &b, 4);
            if (g_6645c4->Get9A9_4217B0())
                g_6645c4->array_1095[i] = (unsigned char)b;
        }
    }
    if (g_6611fc >= 11.36f) {
        int v2;
        rge_read_4BE980(fd, &v2, 4);
        g_6645c4->Set9B3_421B90(v2);
    }
    if (g_6611fc >= 11.38f)
        ((T5E48C0Sim*)sim_68)->Load_43A4E0(fd);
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
    ((T5E48C0Obstr*)g_66db74)->Terrain_49B5E0();
    return 1;
}

// 0x5E4E80 — slot +0xE4: load the saved game `name` (mode 5: the scenario
// test file, 3/4: with a leading time stamp): reset the load globals, shut
// the world down (slot +0xCC), check "VER 9.3" and the save version, load
// through slot +0xE0, pick the next free "Auto-save" name, and for mode 3
// open the recorded game for playback.
#ifndef MATCHED_NATIVE
extern int g_772680[13];
extern float g_6611fc;
extern void* g_664528;
extern int __cdecl open_4BE760(char* name, int flags);
extern int __cdecl close_4BE860(int fd);
extern int __cdecl read_5FDADE(int fd, void* buf, unsigned n);
extern int __cdecl time_5FD3A5(int* t);
extern int* __cdecl localtime_5FD245(int* t);
extern int __cdecl findfirst_5FEB15(char* spec, void* data);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a, char* b);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, int a, int b, int c, int d);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(void* h, unsigned m, unsigned w, long l);
#pragma intrinsic(memset, strcmp)
// Two time words: `hdr` (the mode 3/4 header read) and `now` (time/localtime);
// both failure exits goto one `fail:` return after the body; the comm object
// is cached after M_423AC0 (eax/edx order in mode 3).
MATCH_FUNC(0x5E4E80)
unsigned char C_vt62D238::Load_5E4E80(char* name, int mode)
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
        if (g_6645c4->GetB44_421730())
            sprintf_5FCE14(path, "c:\\%s", name);
        else
            sprintf_5FCE14(path, "%s%s", (char*)g_6645c4->field_24 + 0xc3f, name);
    } else
        sprintf_5FCE14(path, "%s%s", (char*)g_6645c4->field_24 + 0xb3a, name);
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
        sprintf_5FCE14(next, "%s%s", (char*)g_6645c4->field_24 + 0xb3a, autosave_120);
    } while (findfirst_5FEB15(next, found) > -1);
    timeout_188 = 0;
    if (mode == 3) {
        game_0c->comm_1610->M_423AC0();
        T5E5CF0Comm* c = game_0c->comm_1610;
        int r = c->StartPlayback_424240(path);
        if (r != 1) {
            if (r == 5) {
                PostMessageA(g_664528, 0x400, 0x17ca, 0);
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

// 0x5E5160 — set the game speed (+0x24, stored as raw dword).
MATCH_FUNC(0x5E5160)
void C_vt62D238::SetSpeed_5E5160(int v)
{
    *(int*)&this->game_speed_24 = v;
}

// 0x5E5170 — slot +0x60: player 0 is GAIA (0x4AA600 over entry 0).
MATCH_FUNC(0x5E5170)
void C_vt62D238::InitGaia_5E5170()
{
    players_4c[0] = (T5E5CF0Player*)new TWorldPlayerNew(this, entries_54[0], 0, "GAIA", 0, 1);
}

// 0x5E5200 — slot +0x68: players 1..n from the setup block (skipping type
// 0xFF slots): name, civ entry and civ.
MATCH_FUNC(0x5E5200)
void C_vt62D238::InitPlayers_5E5200(TWorldScen* setup)
{
    for (short i = 1; i < player_count_48; i++) {
        if (setup->types[i - 1] != -1)
            players_4c[i] = (T5E5CF0Player*)new TWorldPlayerNew(this, entries_54[setup->civs[i - 1]], i,
                                                                setup->names[i - 1], setup->civs[i - 1], 1);
    }
}

// 0x5E52C0 — slot +0xBC: give players 1..n their scenario colors (first
// come first served, at most +0x294 of them), the rest the lowest free
// color; player 0 (gaia) gets color 6. (Declaration order next/limit/n
// fixes the prologue schedule.)
MATCH_FUNC(0x5E52C0)
void C_vt62D238::AssignColors_5E52C0(TWorldScen* scen)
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

// 0x5E53F0 — give players 1..n the lowest free colors in turn; player 0
// (gaia) gets color 6.
MATCH_FUNC(0x5E53F0)
void C_vt62D238::DefaultColors_5E53F0()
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
extern int g_66db74;
#pragma intrinsic(memset)
MATCH_FUNC(0x5E5450)
char C_vt62D238::Start_5E5450(int a1, int a2)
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
    g_6645c4->Hook_41F730(0, 0);
    ClearPaths_5EADE0();
    ClearEffects_5EAF10();
    player_index_11c = -1;
    memset(g_772680, 0, sizeof(g_772680));
    Shutdown_0cc();
    game_state_29 = 3;
    field_198 = g_6645c4->GetCA_421D60();
    curr_player_94 = (short)a2;
    if (g_6645c4->Get9AA_4217C0())
        random_seed_90 = sim_68->path_25c0->GetRandomSeed_42D440();
    else if (((T5E5450Game*)g_6645c4)->seed_44 != -1)
        random_seed_90 = ((T5E5450Game*)g_6645c4)->seed_44;
    else
        random_seed_90 = rand_5FCA45();
    srand_5FCA3B(random_seed_90);
    ((T5E5450Game*)g_6645c4)->seed_4c = random_seed_90;
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "World: new_game (rand=%d)", random_seed_90);
    player_count_48 = setup->color_count_294 + 1;
    map_34->Resize_47C270(setup->width_2a2, setup->height_2a4);
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_new_map (rand=%d)", random_seed_90);
    player_count_48 = setup->color_count_294 + 1;
    players_4c = (T5E5CF0Player**)calloc_5F8FF0(player_count_48, 4);
    InitGaia_060();
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_gaia (rand=%d)", random_seed_90);
    InitPlayers_068(setup);
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_players (rand=%d)", random_seed_90);
    if (g_6645c4->IsZero928_421770() ||
        (g_6645c4->Get928_421760() &&
         (g_6645c4->Get9AA_4217C0() || (g_6645c4->Get9B4_421850() && !g_6645c4->Get9D4_421780())))) {
        any = 0;
        for (i = 1; i < 9; i++) {
            st = sim_68->path_25c0->M_42D580(i);
            if (st == 2 || st == 4) {
                team = g_6645c4->GetIndexed9C0_421A00(i - 1);
                if (st == 2 || team > 1) {
                    any = 1;
                    if (team > 1) {
                        for (j = 1; j < 9; j++) {
                            st = sim_68->path_25c0->M_42D580(j);
                            if ((st == 2 || st == 4) && g_6645c4->GetIndexed9C0_421A00(j - 1) == team) {
                                a = g_6645c4->Get_422210(i);
                                b = g_6645c4->Get_422210(j);
                                if (a != b && a > 0 && b > 0) {
                                    ((C_cluster_4AD450*)players_4c[a])->SetDiplomacy_4AD450(b, 0);
                                    ((C_cluster_4AD450*)players_4c[a])->SetByte_4AD420(1);
                                }
                            }
                        }
                    }
                }
            }
        }
        if (any) {
            for (i = 1; i < 9; i++) {
                if (sim_68->path_25c0->M_42D580(i) == 4 && g_6645c4->GetIndexed9C0_421A00(i - 1) <= 1) {
                    for (j = 1; j < 9; j++) {
                        st = sim_68->path_25c0->M_42D580(j);
                        a = g_6645c4->Get_422210(i);
                        b = g_6645c4->Get_422210(j);
                        if ((st == 4 || st == 2) && a != b && a > 0 && b > 0 && st == 4 &&
                            g_6645c4->GetIndexed9C0_421A00(j - 1) <= 1) {
                            ((C_cluster_4AD450*)players_4c[a])->SetDiplomacy_4AD450(b, 0);
                            ((C_cluster_4AD450*)players_4c[a])->SetByte_4AD420(1);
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
    if (g_6645c4->Get9AA_4217C0())
        game_speed_24 = g_6645c4->Get9CC_421D20();
    else
        game_speed_24 = g_6645c4->Get108C_421D10();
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
            players_4c[i]->slot_090();
    }
    if (r)
        game_state_29 = 0;
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: end_of_new_game (rand=%d)", random_seed_90);
    g_6645c4->GetString_41C920(0x277b, ai, 0x100);
    if (gen == 1) {
        for (i = 1; i < player_count_48; i++) {
            if (players_4c[i])
                players_4c[i]->SetAi_02c(ai, ai, ai, 0, setup->ai_2a0);
        }
    }
    time_5FD3A5(&t);
    memcpy(tm, localtime_5FD245(&t), sizeof(tm));
    do {
        autosave_n_184++;
        sprintf_5FCE14(autosave_120, "Auto-save %2d-%2d-%2d %d.gam", tm[4], tm[3], tm[5],
                       autosave_n_184);
        sprintf_5FCE14(next, "%s%s", (char*)g_6645c4->field_24 + 0xb3a, autosave_120);
    } while (findfirst_5FEB15(next, found) > -1);
    timeout_188 = 0;
    ((T5E5450Obstr*)g_66db74)->Terrain_49B5E0();
    return r;
}
#pragma function(memset)
#endif

// 0x5E5A00 — slot +0xEC: start a new world from a setup block: shut down,
// seed the RNG (a2, or the sim's path seed when 0), size the map, create
// the players, reset the clocks, then load the scenario (slot +0x80) or
// assign colors and slot +0x10C; on success 0x4AE910 on every player.
// (The if/else seed store gives the original's mov edx,eax copy.)
MATCH_FUNC(0x5E5A00)
char C_vt62D238::Start_5E5A00(int a1, int a2)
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
    players_4c = (T5E5CF0Player**)calloc_5F8FF0(4, player_count_48 = setup->color_count_294 + 1);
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

// 0x5E5B30 — slot +0x6C: world init after load — assign colors (slot +0xBC),
// slot +0x10C, map generation (+0x34 slot +0x2C), three player-update passes
// with the current player cleared, logging the RNG state between steps.
MATCH_FUNC(0x5E5B30)
char C_vt62D238::Init_5E5B30(TWorldScen* scen)
{
    g_7726b8 = 0;
    AssignColors_0bc(scen);
    Init6C_10c(this);
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: before_map_gen (rand=%d)", random_seed_90);
    map_34->Generate_02c(map_34->width_8, map_34->height_c, (char*)scen + 0x2a9, -1);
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
                players_4c[i]->Update_07c();
                players_4c[i]->obj_ac.Reset_4AF020();
            }
        }
    }
    curr_player_94 = saved;
    random_seed_90 = rand_5FCA45();
    ((TWorldLogFn)sub_4378C0)(g_669558, "  World: after_player_update (rand=%d)", random_seed_90);
    return 1;
}

// 0x5E5C70 — tick one sound per call, round robin over +0x38 (+0x2C cursor).
MATCH_FUNC(0x5E5C70)
void C_vt62D238::SyncA_5E5C70(unsigned now)
{
    if (sound_cycle_2c >= sound_count_38)
        sound_cycle_2c = 0;
    sounds_3c[sound_cycle_2c]->Release_51FEB0(now);
    sound_cycle_2c++;
}

// 0x5E5CB0 — tick one sprite per call, round robin over +0x40 (+0x30 cursor).
MATCH_FUNC(0x5E5CB0)
void C_vt62D238::SyncB_5E5CB0(unsigned now)
{
    if (sprite_cycle_30 >= sprite_count_40)
        sprite_cycle_30 = 0;
    if (sprites_44[sprite_cycle_30])
        sprites_44[sprite_cycle_30]->Age_526810(now);
    sprite_cycle_30++;
}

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
char C_vt62D238::Update_5E5CF0()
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
    g_6645c4->Add_41C800(0xe, timeGetTime() - t0);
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
            C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_66EA48.GetCurrentPanel_49F620();
            if (chat)
                chat->MessageBoxId_4A5CE0(0x2333, 0, 0x1c2, 0x64, 1);
            game_0c->comm_1610->CloseRecord_4241B0();
        }
        T5E5CF0Comm* comm = game_0c->comm_1610;
        i = curr_player_94;
        if (comm->M_424A60(*(int*)&players_4c[i]->view_x_168, *(int*)&players_4c[i]->view_y_16c, i) != 1)
        {
            C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_66EA48.GetCurrentPanel_49F620();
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
            g_6645c4->M_41F710();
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
                g_6645c4->M_41F710();
                C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_66EA48.GetCurrentPanel_49F620();
                if (chat)
                {
                    char text[500];
                    sprintf_5FCE14(text, "%s - worldtime: %ld", g_6645c4->GetStringStatic_020(0x2335), world_time_10);
                    chat->MessageBox_4A5D40(text, 0, 0x1c2, 0x64, 1);
                }
                game_0c->comm_1610->ClosePlayback_4242F0();
                return 4;
            }
            if (res == 2)
            {
                g_6645c4->M_41F710();
                C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_66EA48.GetCurrentPanel_49F620();
                if (chat)
                {
                    char text[500];
                    sprintf_5FCE14(text, "%s - worldtime: %ld", g_6645c4->GetStringStatic_020(0x2336), world_time_10);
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
                g_6645c4->M_41F710();
                C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_66EA48.GetCurrentPanel_49F620();
                if (chat)
                    chat->MessageBoxId_4A5CE0(0x2334, 0, 0x1c2, 0x64, 1);
                game_0c->comm_1610->ClosePlayback_4242F0();
                return 4;
            }
        }
        int x, y, z;
        sim_68->Target_43E480(-1, -1, -1.0f, -1.0f);
        T5E5CF0Comm* comm_t = game_0c->comm_1610;
        res = comm_t->M_424AF0(&y, &x, &z);
        if (res != 1)
        {
            if (res == 2)
            {
                g_6645c4->M_41F710();
                C_cluster_4A5CE0* chat = (C_cluster_4A5CE0*)g_66EA48.GetCurrentPanel_49F620();
                if (chat)
                {
                    char text[500];
                    sprintf_5FCE14(text, "%s - worldtime: %ld", g_6645c4->GetStringStatic_020(0x2336), world_time_10);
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
        T5E5CF0Player** cur = &players_4c[curr_player_94];
        view_x_98 = (*cur)->view_x_168;
        view_y_9c = (*cur)->view_y_16c;
        tile_scale_a0 = (float)map_34->tile_size_8eb4 * 2000.0f / ((T5E5CF0Cfg*)g_6645c4->drawSystem_68)->tile_div_2c;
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
                        if (j == i || (players_4c[i]->IsAllied_01c(j) && players_4c[j]->IsAllied_01c(i)))
                        {
                            players_4c[j]->EnterTurn_134(i);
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
            players_4c[i]->Update_07c();
            if (i != 0)
            {
                for (j = 1; j < player_count_48; j++)
                {
                    if (flags[j])
                    {
                        if (i == player_count_48 - 1 || !players_4c[i + 1]->IsAllied_01c(j)
                            || !players_4c[j]->IsAllied_01c(i + 1))
                        {
                            players_4c[j]->LeaveTurn_138(i);
                            flags[j] = 0;
                        }
                    }
                }
            }
            sim_68->Flush_43DAD0();
            players_4c[i]->obj_ac.Reset_4AF020();
        }
        for (i = 0; i < player_count_48; i++)
            if (players_4c[i])
                players_4c[i]->obj_94->Refresh_437030();
        if (g_66db7c)
            g_66db7c->Poll_48B5B0();
        int seed = rand_5FCA45();
        for (i = 0; i < player_count_48; i++)
            if (players_4c[i])
                players_4c[i]->obj_80->SweepDead_49A6A0();
        for (i = 0; i < player_count_48; i++)
            if (players_4c[i])
                players_4c[i]->obj_90->Update_45DB50();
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
                sprintf_5FCE14(path, "AILog\\%s.log", ((T5E5CF0Path1C*)g_6645c4->playerProfile_1C)->M_464FD0());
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
                        players_4c[j]->WriteStatus_128(g_7726bc, 1);
                    else
                        players_4c[j]->WriteStatus_128(g_7726bc, 0);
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
                if (players_4c[j]->won_a2 == 1)
                    fprintf_5FD58E(g_7726bc, "  Player #%d Won.\n", j);
                else
                    fprintf_5FD58E(g_7726bc, "  Player #%d Lost.\n", j);
            }
        }
        fclose_5FCD00(g_7726bc);
        g_7726bc = 0;
    }
    if (g_6645c4->Get9A9_4217B0() && g_6645c4->autoSave_B4C)
    {
        timeout_188 -= real_elapsed;
        if (timeout_188 <= 0)
            Timeout_0d4();
    }
    return game_state_29;
}

// 0x5E6850 — slot +0xD4: timeout: save the game to the +0x120 name
// (slot +0xF0) inside the game object's 0x41F730 bracket, then re-arm the
// timer at 300 s.
MATCH_FUNC(0x5E6850)
void C_vt62D238::Timeout_5E6850()
{
    g_6645c4->Hook_41F730(1, 0);
    Save_0f0(autosave_120, 0, 0);
    timeout_188 = 300000;
    g_6645c4->Hook_41F730(0, 0);
}

// 0x5E68A0 / 0x5E68C0 — is it player id's turn (+0xD0); player id's clock
// (+0xD4[id]).
MATCH_FUNC(0x5E68A0)
int C_vt62D238::IsTurn_5E68A0(int v)
{
    return turn_player_d0 == v;
}

MATCH_FUNC(0x5E68C0)
int C_vt62D238::PlayerTime_5E68C0(int index)
{
    return *(int*)((char*)this + 0xd4 + index * 4);
}

// 0x5E68E0 — settle the game state: any winner ends the game for everyone
// (0x4ACBA0); otherwise, when the victory check is on (+0x6C), the game is
// over (0x4ACB80, +0x2A) once nobody plays or the remaining players are all
// allied with someone who lost. A pending +0xC4 request then runs 0x41CF10.
MATCH_FUNC(0x5E68E0)
char C_vt62D238::CheckGameOver_5E68E0()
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
                if (!players_4c[i]->field_154 || players_4c[last]->IsAlly_4AD440(i)
                    || players_4c[i]->IsAlly_4AD440(last))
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
        if (g_6645c4->SelectProfiles_41CF10(field_c4, field_c8, field_cc)) {
            if (players_4c[curr_player_94]->won_a2 == 1) {
                g_6645c4->M_41CF60();
                return game_state_29;
            }
        } else
            field_c4 = -1;
    }
    return game_state_29;
}

// 0x5E6A70 — slot +0x70: save the world state: clocks, speed, RNG seed
// (a fresh rand() reseeded after), turn/player state, the map (0x480180),
// the time when a2, +0x70, the 0x274C marker, players (slots +0x84/+0x88,
// then +0x8C), +0x6C (slot +0x0C), per-player game settings and names,
// the sim object, the paths and the effects (data version 11.5).
// (Loop-scoped v/state/len/b put len and v in the dead param homes.)
#include <string.h>
#include "game/C_global_66451C.hpp"
extern float g_6611fc;                        // data file version
class T5E6A70Game { public: void M_5BCAA0(int* a, char* b, char* c); };
MATCH_FUNC(0x5E6A70)
void C_vt62D238::Save_5E6A70(int fd, int a2)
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
    if (g_6645c4->Get9D4_421780())
        field_c4++;
    sub_4BEBD0(fd, &field_c4, 4);
    sub_4BEBD0(fd, &field_c8, 4);
    sub_4BEBD0(fd, &field_cc, 4);
    int opt;
    char opt_b;
    char opt_c;
    ((T5E6A70Game*)g_6645c4)->M_5BCAA0(&opt, &opt_b, &opt_c);
    sub_4BEBD0(fd, &opt, 4);
    sub_4BEBD0(fd, &opt_b, 1);
    sub_4BEBD0(fd, &opt_c, 1);
    if (g_6645c4->Get9D4_421780())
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
        players_4c[i]->Save_084(fd);
        players_4c[i]->Save_088(fd);
    }
    for (i = 0; i < player_count_48; i++)
        players_4c[i]->Save_08c(fd);
    obj_6c->Save_00c(fd);
    if (field_194 == -1)
        field_194 = g_6645c4->Get9BE_4219E0();
    sub_4BEBD0(fd, &field_194, 4);
    sub_4BEBD0(fd, &field_198, 4);
    for (i = 0; i < 9; i++) {
        int v = g_6645c4->Get_422210(i);
        int state = g_664520->PlayerState_42D580(i);
        char* name = (char*)g_664520->PlayerName_42DB70(i);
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
        int b = g_6645c4->array_1095[i];
        sub_4BEBD0(fd, &b, 4);
    }
    int v2 = g_6645c4->Get9B3_4219F0();
    sub_4BEBD0(fd, &v2, 4);
    sim_68->Save_43A450(fd);
    sub_4BEBD0(fd, &path_count_1d0, 4);
    for (TWorldPath* p = path_head_19c; p != (TWorldPath*)&path_head_19c; p = p->next_00)
        p->Save_4A7370(fd);
    SaveEffects_5EAE40(fd);
}

// 0x5E6E50 — slot +0xF0: save the game to `name` (a3: "c:\name"; mode 2:
// the multiplayer save dir, else the save dir): mode 1/7 write a leading
// zero dword, mode 2 the 0x66450C header, then "VER 9.3", the data version
// 11.5 and the world (slot +0x70). An I/O error (0x73FE40) deletes the file;
// mode 1 then opens it for recording (0x424110).
extern int g_73fe40;
extern int g_66450c;
extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);   // _open
extern void __cdecl sub_4BE860(int fd);                          // _close
extern int __cdecl sub_5FE04F(int fd, void* buf, int n);              // _write
extern void __cdecl sub_5FCC68(char* s);                             // remove
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a, char* b);
class T5E6E50Hdr { public: void Default_439410(void* hdr); };
MATCH_FUNC(0x5E6E50)
char C_vt62D238::Save_5E6E50(char* name, int mode, char a3)
{
    int t;
    char path[300];
    char head[0xe48];
    g_6611fc = 11.5f;
    if (a3)
        sprintf_5FCE14(path, "c:\\%s", name);
    else if (mode == 2) {
        if (g_6645c4->GetB44_421730())
            sprintf_5FCE14(path, "c:\\%s", name);
        else
            sprintf_5FCE14(path, "%s%s", (char*)g_6645c4->field_24 + 0xc3f, name);
    } else
        sprintf_5FCE14(path, "%s%s", (char*)g_6645c4->field_24 + 0xb3a, name);
    int fd = sub_4BE7E0(path, 0x8309, 0x180);
    if (fd != -1) {
        g_73fe40 = 0;
        t = 0;
        if (mode == 1 || mode == 7)
            sub_5FE04F(fd, &t, 4);
        if (mode == 2) {
            ((T5E6E50Hdr*)g_66450c)->Default_439410(head);
            sub_5FE04F(fd, head, 0xe48);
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
        sub_5FCC68(path);
        return 0;
    }
    srand_5FCA3B(rand_5FCA45());
    return 0;
}

// 0x5E7060 — slot +0xF8: save the world body: version, the +0x60/+0x64
// tables, colors, sounds, sprites, the map (slot +0x34), +0x58 (slot +0x04),
// the +0x18C objects with presence flags, then each entry (slot +0x14).
class T5E7060Obj58 { public: virtual void v00(); virtual void Save_004(int fd); };
MATCH_FUNC(0x5E7060)
void C_vt62D238::Save_5E7060(int fd)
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

extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);   // _open
extern void __cdecl sub_4BE860(int fd);                          // _close

// 0x5E7250 — slot +0xF4: create `name` and write the world through slot +0xF8.
MATCH_FUNC(0x5E7250)
void C_vt62D238::Save_5E7250(char* name)
{
    int fd = sub_4BE7E0(name, 0x8309, 0x180);
    if (fd != -1) {
        Save_0f8(fd);
        sub_4BE860(fd);
    }
}

// 0x5E7290 — write the world to <save dir><name> through slot +0x100; an
// I/O error (0x73FE40) deletes the file again. 1 on success.
extern int g_73fe40;
extern void __cdecl sub_5FCC68(char* s);                         // remove
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* a, char* b);
MATCH_FUNC(0x5E7290)
char C_vt62D238::SaveFile_5E7290(char* name)
{
    char path[300];
    sprintf_5FCE14(path, "%s%s", (char*)(g_6645c4->field_24 + 0xd44), name);
    int fd = sub_4BE7E0(path, 0x8301, 0x180);
    if (fd != -1) {
        Save_100(fd, name);
        sub_4BE860(fd);
        if (g_73fe40 != 0) {
            sub_5FCC68(path);
            return 0;
        }
        return 1;
    }
    return 0;
}

// 0x5E7330 — slot +0x100: write the scenario body: version "1.18", the game
// settings (0x41CCC0), +0x80, +0x6C (slot +0x0C), the map (0x47D7E0), the
// players' first blocks (slot +0x60), then per player the objects of its
// +0x78 and +0x7C lists (type 0x19 and placed type-0x50 ones skipped):
// position, id, master id, +0x48, hit points, the master's attribute and
// the +0x20 link, then the players' second blocks (slot +0x68).
struct T5E7330Master { char pad_00[4]; unsigned char type_4; char pad_05[0xb]; short id_10; };
class T5E7330Attr { public: virtual void v00(); virtual short Get_004(int a); };
struct T5E7330Link { int field_0; int id_4; };
struct T5E7330Obj {
    char pad_00[4];
    int id_4;                    // +0x04
    T5E7330Master* master_8;     // +0x08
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
class T5E7330Player {
public:
    virtual void slot_000(); virtual void slot_004(); virtual void slot_008();
    virtual void slot_00c(); virtual void slot_010(); virtual void slot_014();
    virtual void slot_018(); virtual void slot_01c(); virtual void slot_020();
    virtual void slot_024(); virtual void slot_028(); virtual void slot_02c();
    virtual void slot_030(); virtual void slot_034(); virtual void slot_038();
    virtual void slot_03c(); virtual void slot_040(); virtual void slot_044();
    virtual void slot_048(); virtual void slot_04c(); virtual void slot_050();
    virtual void slot_054(); virtual void slot_058(); virtual void slot_05c();
    virtual void SaveA_060(int fd); virtual void slot_064();
    virtual void SaveB_068(int fd);
    char pad_004[0x74];
    T5E7330List* list_78;        // +0x78
    T5E7330List* list_7c;        // +0x7C
};
class T5E7330Map { public: void Save_47D7E0(int fd); };
extern void __cdecl sub_4BE950(int fd, void* buf, int size);     // raw write
extern int g_661450;                                             // "1.18"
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
void C_vt62D238::Save_5E7330(int fd, char* name)
{
    int n = player_count_48;
    int i;
    float hp;
    g_73fe40 = 0;
    sub_4BE950(fd, &g_661450, 4);
    g_6645c4->Save_41CCC0(fd);
    sub_4BEBD0(fd, &next_id_80, 4);
    obj_6c->Save_00c(fd);
    ((T5E7330Map*)map_34)->Save_47D7E0(fd);
    sub_4BEBD0(fd, &n, 4);
    for (i = 1; i < player_count_48; i++)
        ((T5E7330Player*)players_4c[i])->SaveA_060(fd);
    for (int p = 0; p < player_count_48; p++) {
        int cnt = 0;
        int k;
        T5E7330Obj** items;
        int num;
        T5E7330List* l = ((T5E7330Player*)players_4c[p])->list_78;
        items = l->items_4;
        num = l->count_8;
        for (k = 0; k < num; k++) {
            T5E7330Obj* o = items[k];
            unsigned char t = o->master_8->type_4;
            if (t != 0x19 && (t != 0x50 || o->placed_1c4 == 0))
                cnt++;
        }
        l = ((T5E7330Player*)players_4c[p])->list_7c;
        items = l->items_4;
        num = l->count_8;
        for (k = 0; k < num; k++) {
            T5E7330Obj* o = items[k];
            unsigned char t = o->master_8->type_4;
            if (t != 0x19 && (t != 0x50 || o->placed_1c4 == 0))
                cnt++;
        }
        sub_4BEBD0(fd, &cnt, 4);
        l = ((T5E7330Player*)players_4c[p])->list_78;
        items = l->items_4;
        num = l->count_8;
        for (k = 0; k < num; k++) {
            T5E7330Obj* o = items[k];
            T5E7330Master* m = o->master_8;
            if (m->type_4 != 0x19 && (m->type_4 != 0x50 || o->placed_1c4 == 0)) {
                short attr;
                int none;
                sub_4BEBD0(fd, &o->x_38, 4);
                sub_4BEBD0(fd, &o->y_3c, 4);
                sub_4BEBD0(fd, &o->z_40, 4);
                sub_4BEBD0(fd, &o->id_4, 4);
                sub_4BEBD0(fd, &o->master_8->id_10, 2);
                sub_4BEBD0(fd, &o->field_48, 1);
                if (o->master_8->type_4 > 0x1e)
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
        l = ((T5E7330Player*)players_4c[p])->list_7c;
        items = l->items_4;
        num = l->count_8;
        for (k = 0; k < num; k++) {
            T5E7330Obj* o = items[k];
            T5E7330Master* m = o->master_8;
            if (m->type_4 != 0x19 && (m->type_4 != 0x50 || o->placed_1c4 == 0)) {
                short attr;
                int none;
                sub_4BEBD0(fd, &o->x_38, 4);
                sub_4BEBD0(fd, &o->y_3c, 4);
                sub_4BEBD0(fd, &o->z_40, 4);
                sub_4BEBD0(fd, &o->id_4, 4);
                sub_4BEBD0(fd, &o->master_8->id_10, 2);
                sub_4BEBD0(fd, &o->field_48, 1);
                if (o->master_8->type_4 > 0x1e)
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
        ((T5E7330Player*)players_4c[i])->SaveB_068(fd);
}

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
extern "C" void* __cdecl sub_5F8F80(int size);                   // malloc
MATCH_FUNC(0x5E7710)
char C_vt62D238::Load_5E7710(int a1, int a2)
{
    int skip;
    int ver;
    char path[300];
    g_7726b8 = 0;
    AssignColors_0bc((TWorldScen*)a2);
    sprintf_5FCE14(path, "%s%s", (char*)g_6645c4->field_24 + 0xd44, (char*)a1);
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
                    void* buf = sub_5F8F80(skip);
                    if (buf == 0) {
                        sub_4BE860(fd);
                        return 0;
                    }
                    sub_4BE920(fd, buf, skip);
                    sub_5F90B0(buf);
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

// 0x5E7A00 — slot +0x7C: load the scenario from the file the game object
// already opened (0x421CC0): assign the setup's colors (slot +0xBC), then the
// same version dispatch as 0x5E7710 (without its trailing "1.10" case), and
// hand the +0xC4/+0xC8/+0xCC view state to the game object (0x41CED0).
class T5E7A00Game {
public:
    int M_421CC0();                               // 0x421CC0 the open scenario fd
    void GetProfileIndices_41CED0(int* a, int* b, int* c);        // 0x41CED0
};
MATCH_FUNC(0x5E7A00)
char C_vt62D238::Load_5E7A00(int a1)
{
    int ver;
    g_7726b8 = 0;
    AssignColors_0bc((TWorldScen*)a1);
    int fd = ((T5E7A00Game*)g_6645c4)->M_421CC0();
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
                void* buf = sub_5F8F80(skip);
                if (buf == 0) {
                    sub_4BE860(fd);
                    return 0;
                }
                sub_4BE920(fd, buf, skip);
                sub_5F90B0(buf);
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
        ((T5E7A00Game*)g_6645c4)->GetProfileIndices_41CED0(&field_c4, &field_c8, &field_cc);
        return 1;
    fail:
        sub_4BE860(fd);
    }
    return 0;
}

// 0x5E7C20 — slot +0x74: type 0 adds base player `id` (0x4AA600 over the
// civ entry).
MATCH_FUNC(0x5E7C20)
void C_vt62D238::AddPlayer_5E7C20(short id, char a2, char type, char civ, char* name)
{
    if (type == 0)
        players_4c[id] = (T5E5CF0Player*)new TWorldPlayerNew(this, entries_54[(unsigned char)civ], id,
                                                            name, civ, 1);
}

// 0x5E7CD0 — slot +0x84: restore the player part of a v1.01 saved game:
// read +0x80, slots +0x110 / +0x78, build the setup's player map, reset the
// players (0x4AE920), skip the per-player byte pairs, read every player's
// objects (slot +0x5C under the fixed id), skip 13 bytes, let each player
// read its block (slot +0x64, version 1.0; gaia stands in for unmapped ones)
// and reassign the AI files (slot +0x2C).
extern void __cdecl sub_4BE980(int fd, void* p, int n);           // read
#include "ui/S4CGetBulk.hpp"
MATCH_FUNC(0x5E7CD0)
void C_vt62D238::LoadPlayers_5E7CD0(int fd, void* setup)
{
    int a;
    int b;
    int c;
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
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
                ((T5E5CF0Player*)players_4c[map[k]])->Load_05c(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, skip13, 13);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.0f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.0f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j])
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

// 0x5E7FA0 — slot +0x88: 0x5E7CD0 for a v1.02/1.03 saved game (clears
// g_7726b8 first, version 1.03, objects need only a mapped player).
MATCH_FUNC(0x5E7FA0)
void C_vt62D238::LoadPlayers_5E7FA0(int fd, void* setup)
{
    int a;
    int b;
    int c;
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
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
                ((T5E5CF0Player*)players_4c[map[k]])->Load_05c(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, skip13, 13);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.03f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.03f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

// 0x5E8290 — slot +0x8C: 0x5E7FA0 for a v1.04 saved game (skips a leading
// raw block first).
MATCH_FUNC(0x5E8290)
void C_vt62D238::LoadPlayers_5E8290(int fd, void* setup)
{
    int a;
    int b;
    int c;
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
        void* buf = sub_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        sub_5F90B0(buf);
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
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
                ((T5E5CF0Player*)players_4c[map[k]])->Load_05c(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, skip13, 13);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.04f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.04f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

// 0x5E85D0 — slot +0x90: v1.05 saved game, 0x5E88C0 without the second
// per-player block (LoadA only, version 1.04).
MATCH_FUNC(0x5E85D0)
void C_vt62D238::LoadPlayers_5E85D0(int fd, void* setup)
{
    int skip;
    int a;
    int b;
    int c;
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
        void* buf = sub_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        sub_5F90B0(buf);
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.04f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.04f);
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
                ((T5E5CF0Player*)players_4c[map[k]])->Load_05c(a, b, c, f28, f24, f20);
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
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

// 0x5E88C0 — slot +0x94: restore the player part of a v1.06 saved game:
// skip a block, read +0x80, slots +0x110 / +0x78, build the setup's player
// map, reset the players (0x4AE920), let each player read its two blocks
// (slots +0x64 / +0x6C, gaia stands in for unmapped ones) and its objects
// (slot +0x5C under the fixed id), then reassign the AI files (slot +0x2C).
extern void __cdecl sub_4BE920(int fd, void* p, int n);           // raw read
extern void __cdecl sub_4BE980(int fd, void* p, int n);           // read
extern "C" void* __cdecl sub_5F8F80(int size);                   // malloc
#include "ui/S4CGetBulk.hpp"
// 0x5E8C20 / 0x5E8F80 / 0x5E92E0 (slots +0x98..+0xA0) below are byte-identical
// except the version float (1.07 / 1.08 / 1.11).
MATCH_FUNC(0x5E88C0)
void C_vt62D238::LoadPlayers_5E88C0(int fd, void* setup)
{
    int skip;
    int a;
    int b;
    int c;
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
        void* buf = sub_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        sub_5F90B0(buf);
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.06f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.06f);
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
                ((T5E5CF0Player*)players_4c[map[k]])->Load_05c(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadB_06c(fd, map, 1.06f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadB_06c(fd, map, 1.06f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

// 0x5E8C20 — slot +0x98: 0x5E88C0 for a v1.07 saved game.
MATCH_FUNC(0x5E8C20)
void C_vt62D238::LoadPlayers_5E8C20(int fd, void* setup)
{
    int skip;
    int a;
    int b;
    int c;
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
        void* buf = sub_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        sub_5F90B0(buf);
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.07f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.07f);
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
                ((T5E5CF0Player*)players_4c[map[k]])->Load_05c(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadB_06c(fd, map, 1.07f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadB_06c(fd, map, 1.07f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

// 0x5E8F80 — slot +0x9C: 0x5E88C0 for a v1.08 saved game.
MATCH_FUNC(0x5E8F80)
void C_vt62D238::LoadPlayers_5E8F80(int fd, void* setup)
{
    int skip;
    int a;
    int b;
    int c;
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
        void* buf = sub_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        sub_5F90B0(buf);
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.08f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.08f);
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
                ((T5E5CF0Player*)players_4c[map[k]])->Load_05c(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadB_06c(fd, map, 1.08f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadB_06c(fd, map, 1.08f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

// 0x5E92E0 — slot +0xA0: 0x5E88C0 for a v1.11 saved game.
MATCH_FUNC(0x5E92E0)
void C_vt62D238::LoadPlayers_5E92E0(int fd, void* setup)
{
    int skip;
    int a;
    int b;
    int c;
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
        void* buf = sub_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        sub_5F90B0(buf);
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.11f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.11f);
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
                ((T5E5CF0Player*)players_4c[map[k]])->Load_05c(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadB_06c(fd, map, 1.11f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadB_06c(fd, map, 1.11f);
    }
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

// 0x5E9640 — slot +0xA4: 0x5E88C0 for a v1.12 saved game, plus slot +0x64
// before the close.
MATCH_FUNC(0x5E9640)
void C_vt62D238::LoadPlayers_5E9640(int fd, void* setup)
{
    int skip;
    int a;
    int b;
    int c;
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
        void* buf = sub_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        sub_5F90B0(buf);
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.12f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.12f);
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
                ((T5E5CF0Player*)players_4c[map[k]])->Load_05c(a, b, c, f28, f24, f20);
                fixed_8c = 0;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadB_06c(fd, map, 1.12f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadB_06c(fd, map, 1.12f);
    }
    slot_064();
    sub_4BE860(fd);
    for (int j = 1; j < player_count_48; j++) {
        int q = j - 1;
        if (j >= count)
            break;
        if (players_4c[j] && map[j] > -1)
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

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
class T5E9990Player {
public:
    virtual void slot_000(); virtual void slot_004(); virtual void slot_008();
    virtual void slot_00c(); virtual void slot_010(); virtual void slot_014();
    virtual void slot_018(); virtual void slot_01c(); virtual void slot_020();
    virtual void slot_024(); virtual void slot_028(); virtual void slot_02c();
    virtual void slot_030(); virtual void slot_034(); virtual void slot_038();
    virtual void slot_03c(); virtual void slot_040(); virtual void slot_044();
    virtual void slot_048(); virtual void slot_04c(); virtual void slot_050();
    virtual void slot_054(); virtual void slot_058();
    virtual T5E9990Obj* Load_05c(int a1, int a2, int a3, short a4, char a5, int a6);
    char pad_004[0x74];
    T5E9990List* list_78;        // +0x78
};
MATCH_FUNC(0x5E9990)
void C_vt62D238::LoadPlayers_5E9990(int fd, void* setup)
{
    int skip;
    int a;
    int b;
    int c;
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
        void* buf = sub_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        sub_5F90B0(buf);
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.12f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.12f);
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
                T5E9990Obj* o = ((T5E9990Player*)players_4c[map[k]])->Load_05c(a, b, c, f28, f24, f20);
                fixed_8c = 0;
                if (extra > 0)
                    o->field_20 = extra;
            }
        }
    }
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadB_06c(fd, map, 1.12f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadB_06c(fd, map, 1.12f);
    }
    for (k = 0; k < count; k++) {
        if (k < player_count_48 && map[k] > -1 && players_4c[map[k]] != 0) {
            T5E9990List* l = ((T5E9990Player*)players_4c[map[k]])->list_78;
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
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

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
class T5E9D50Player {
public:
    virtual void slot_000(); virtual void slot_004(); virtual void slot_008();
    virtual void slot_00c(); virtual void slot_010(); virtual void slot_014();
    virtual void slot_018(); virtual void slot_01c(); virtual void slot_020();
    virtual void slot_024(); virtual void slot_028(); virtual void slot_02c();
    virtual void slot_030(); virtual void slot_034(); virtual void slot_038();
    virtual void slot_03c(); virtual void slot_040(); virtual void slot_044();
    virtual void slot_048(); virtual void slot_04c(); virtual void slot_050();
    virtual void slot_054(); virtual void slot_058();
    virtual T5E9D50Obj* Load_05c(float x, float y, float z, short a4, char a5, int a6);
};
MATCH_FUNC(0x5E9D50)
void C_vt62D238::Load_5E9D50(int fd, int a2, int ver)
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
        void* buf = sub_5F8F80(skip);
        if (buf == 0) {
            sub_4BE860(fd);
            return;
        }
        sub_4BE920(fd, buf, skip);
        sub_5F90B0(buf);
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
        ((T5E5CF0Player*)players_4c[i])->FreeVisible_4AE920();
    int count;
    sub_4BE980(fd, &count, 4);
    for (i = 1; i < count; i++) {
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadA_064(fd, map, 1.12f);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadA_064(fd, map, 1.12f);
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
                T5E9D50Obj* o = ((T5E9D50Player*)players_4c[map[k]])->Load_05c(x, y, z, f28, f24, f20);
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
        T5E5CF0Player* p;
        if (i < player_count_48 && map[i] > -1 && (p = (T5E5CF0Player*)players_4c[map[i]]) != 0)
            p->LoadB_06c(fd, map, vb);
        else
            ((T5E5CF0Player*)players_4c[0])->LoadB_06c(fd, map, vb);
    }
    for (k = 0; k < count; k++) {
        if (k < player_count_48 && map[k] > -1 && players_4c[map[k]] != 0) {
            T5E9990List* l = ((T5E9990Player*)players_4c[map[k]])->list_78;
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
            ((T5E5CF0Player*)players_4c[map[j]])->SetAi_02c(
                ((S4CGetBulk*)obj_6c)->AiFile_4CE6E0(q, 1),
                ((S4CGetBulk*)obj_6c)->CityFile_4CE8D0(q, 1),
                ((S4CGetBulk*)obj_6c)->RulesFile_4CEAF0(q, 1),
                ((S4CGetBulk*)obj_6c)->Type_4CECF0(q), -1);
    }
}

// 0x5EA1F0 — pick the player whose byte +0xA0 equals id: the first one when
// +0x11C is -1, else the next one after +0x11C (wrapping).
MATCH_FUNC(0x5EA1F0)
void C_vt62D238::NextPlayer_5EA1F0(int id)
{
    int cur = player_index_11c;
    if (cur == -1) {
        for (int i = 0; i < player_count_48; i++) {
            if (players_4c[i]->index_a0 == id) {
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
        if (players_4c[i]->index_a0 == id && i != player_index_11c) {
            player_index_11c = i;
            return;
        }
        i = (i + 1) % n;
        k++;
    }
}

struct TWorldTileMaster { char pad_00[0x16]; short id_16; };
struct TWorldTileObj {
    int field_0;
    int id_4;                                 // +0x04
    TWorldTileMaster* master_8;               // +0x08
    T5E5CF0Player* owner_c;                   // +0x0C
};
struct TWorldTile {                           // 0x1C bytes
    char pad_00[0xd];
    unsigned char count_d;                    // +0x0D
    char pad_0e[6];
    TWorldTileObj** objs_14;                  // +0x14
    char pad_18[4];
};

// 0x599E60 — first object on the (a1,a2) cell whose type id is in the
// 0x108..0x111 range; 0 when the cell is out of bounds or empty.
struct S599Type { char pad_00[0x10]; short id_10; };
struct S599Obj {
    char pad_00[4];
    int id_4;
    S599Type* type_8;                         // +0x08
};
// WIP (25 diff lines, was 195): tiles indexed as c0[row] / rr[col1][row];
// only the prologue registers differ: the original keeps col in esi and row1
// in eax (spilled to [esp+0x10]), ours row1 in esi and col in eax, which also
// moves the rr[col] load ahead of the row*28 multiply. Tried decl order,
// no c0/rr locals (worse), permute.py (no gain).
// W7-8: ralog: ours zeroes i (esi) before the c0 = rr[col] load, so col
// interferes with i and takes eax; check/def order variants and a pad scan
// 0..63 change nothing.
// W8: one loop counter per loop (i/j/k/m): no change.
WIP_FUNC(0x599E60)
TWorldTileObj* T5E5CF0Map::FindTileObj_599E60(int a1, int a2)
{
    int row = a1 * 3 + 1;
    int col = a2 * 3 + 1;
    int row1 = row + 1;
    if (row1 > width_8)
        return 0;
    int col1 = col + 1;
    if (col1 > height_c)
        return 0;
    TWorldTile** rr = rows_8e8c;
    TWorldTile* c0 = rr[col];
    int i;
    for (i = 0; i < c0[row].count_d; i++) {
        short id = ((S599Obj**)c0[row].objs_14)[i]->type_8->id_10;
        if (id >= 0x108 && id <= 0x111)
            return c0[row].objs_14[i];
    }
    for (i = 0; i < rr[col1][row].count_d; i++) {
        short id = ((S599Obj**)rr[col1][row].objs_14)[i]->type_8->id_10;
        if (id >= 0x108 && id <= 0x111)
            return rr[col1][row].objs_14[i];
    }
    for (i = 0; i < c0[row1].count_d; i++) {
        short id = ((S599Obj**)c0[row1].objs_14)[i]->type_8->id_10;
        if (id >= 0x108 && id <= 0x111)
            return c0[row1].objs_14[i];
    }
    for (i = 0; i < rr[col1][row1].count_d; i++) {
        short id = ((S599Obj**)rr[col1][row1].objs_14)[i]->type_8->id_10;
        if (id >= 0x108 && id <= 0x111)
            return rr[col1][row1].objs_14[i];
    }
    return 0;
}

// 0x5EA290 — subtract a2 from the +0x118 ms counter, saturating at 0;
// returns the old value when it saturates, else the new one.
MATCH_FUNC(0x5EA290)
unsigned C_vt62D238::SubMs_5EA290(unsigned a2)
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

// 0x5EA2C0 — id of the first object of master type `type` on tile (x, y),
// filtered by owner (flag: only `player`'s / only others'); *count gets the
// tile's object count. -1 when none.
MATCH_FUNC(0x5EA2C0)
int C_vt62D238::FindObj_5EA2C0(int player, int type, int x, int y, int* count, int flag)
{
    if (x >= 0 && y >= 0 && x < map_34->width_8 && y < map_34->height_c) {
        TWorldTile* t = &map_34->rows_8e8c[y][x];
        *count = t->count_d;
        int n = t->count_d;
        for (int i = 0; i < n; i++) {
            TWorldTileObj* o = t->objs_14[i];
            if (o == 0)
                return -1;
            if (player != -1) {
                if (o->owner_c->id_9c != player && flag == 0)
                    continue;
                if (o->owner_c->id_9c == player && flag != 0)
                    continue;
            }
            if (o->master_8->id_16 == type)
                return o->id_4;
        }
        return -1;
    }
    *count = 0;
    return -1;
}

// 0x5EA3A0 — +0x194 cached on first use (-1 = unset) from the game object's
// +0x9BE (0x4219E0). Moved from C_view.cpp (world method: field +0x194 is
// reset to -1 by 0x5E4660).
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
MATCH_FUNC(0x5EA3A0)
int C_vt62D238::Get194_5EA3A0()
{
    if (field_194 == -1)
        field_194 = g_6645c4->Get9BE_4219E0();
    return field_194;
}

// 0x5EA3D0 / 0x5EA3F0 — map flags +0x8ECD (all visible; true without a
// map) and +0x8ECE (explored; false without a map).
MATCH_FUNC(0x5EA3D0)
bool C_vt62D238::AllVisible_5EA3D0()
{
    char* p = (char*)this->map_34;
    if (p == 0)
        return true;
    return *(bool*)(p + 0x8ecd);
}

MATCH_FUNC(0x5EA3F0)
bool C_vt62D238::Explored_5EA3F0()
{
    char* p = (char*)this->map_34;
    if (p == 0)
        return false;
    return *(bool*)(p + 0x8ece);
}

MATCH_FUNC(0x5EA410)
int C_vt62D238::M_5EA410(int unused)
{
    (void)unused;
    return 0;
}

// 0x5EA420 — object registered under `id` (+0xB8[-id] for negative ids,
// +0xAC[id] otherwise), or 0 when out of range.
MATCH_FUNC(0x5EA420)
C_vt61CE24* C_vt62D238::GetObject_5EA420(int id)
{
    if (id < 0) {
        int n = -id;
        if (n < neg_id_count_c0)
            return (C_vt61CE24*)neg_ids_b8[n];
    }
    if (id > -1 && id < id_count_b4 && ids_ac)
        return (C_vt61CE24*)ids_ac[id];
    return 0;
}

// 0x5EA470 — hand out the next free non-negative id (skipping used slots),
// or the fixed id while +0x8C is set.
MATCH_FUNC(0x5EA470)
int C_vt62D238::NextId_5EA470()
{
    if (!fixed_8c) {
        while (id_count_b4 - 1 >= next_id_80 && ids_ac[next_id_80])
            next_id_80++;
        return next_id_80++;
    }
    return fixed_id_88;
}

// 0x5EA4D0 — hand out the next negative id (counting down), or the fixed id
// while +0x8C is set (keeping the counter below it).
MATCH_FUNC(0x5EA4D0)
int C_vt62D238::NextNegId_5EA4D0()
{
    if (fixed_8c) {
        if (fixed_id_88 >= next_neg_id_84)
            return fixed_id_88;
        return next_neg_id_84 = fixed_id_88 - 1, fixed_id_88;
    }
    return next_neg_id_84--;
}

// 0x5EA510 — vtable slot +0x114: register object `o` under its id (+0x04).
// Ids >= 0 go to +0xAC[id] (mirrored to g_772274), negative ids to
// +0xB8[-id]; each table grows to max(2*cap, 1.1*id) via new/copy/
// zero-fill/delete. Replacing an existing id-slot with +0x8C set clears it and
// calls the old object's 0x527430. Returns 0 only when the allocation fails.
struct TWorldSlotObj {
    char pad_00[4];
    int index;                    // +0x04
    void Sub_527430();
};
extern void* __cdecl sub_5F8F60(int n);
MATCH_FUNC(0x5EA510)
int C_vt62D238::Add_5EA510(TWorldSlotObj* o)
{
#ifndef MATCHED_NATIVE
    int idx = o->index;
    if (idx >= 0) {
        if (id_count_b4 - 1 < idx) {
            int n = id_count_b4 * 2;
            if (n < idx)
                n = (int)(idx * 1.1f);
            int* p = (int*)sub_5F8F60(n * 4);
            if (!p)
                return 0;
            int i;
            for (i = 0; i < id_count_b4; i++)
                p[i] = ids_ac[i];
            for (; i < n; i++)
                p[i] = 0;
            sub_5F90B0(ids_ac);
            ids_ac = p;
            g_772274 = (int)p;
            id_count_b4 = n;
        }
        TWorldSlotObj* old = (TWorldSlotObj*)ids_ac[o->index];
        ids_ac[o->index] = (int)o;
        id_used_b0++;
        if (old && fixed_8c) {
            fixed_8c = 0;
            old->Sub_527430();
        }
    } else {
        idx = -idx;
        if (neg_id_count_c0 - 1 < idx) {
            int n = neg_id_count_c0 * 2;
            if (n < idx)
                n = (int)(idx * 1.1f);
            int* p = (int*)sub_5F8F60(n * 4);
            if (!p)
                return 0;
            int i;
            for (i = 0; i < neg_id_count_c0; i++)
                p[i] = neg_ids_b8[i];
            for (; i < n; i++)
                p[i] = 0;
            sub_5F90B0(neg_ids_b8);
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

// 0x5EA6E0 — slot +0x118: clear an id slot; negative ids index +0xB8
// (count +0xC0), others +0xAC (count +0xB4). Returns 1 when in range.
MATCH_FUNC(0x5EA6E0)
int C_vt62D238::ClearId_5EA6E0(int id)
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

class T5EA740Mgr {
public:
    void Init_4A8320(int w, int h, T5E5CF0Map* map, C_vt62D238* world); // 0x4A8320
};
extern T5EA740Mgr g_66FA50;

// 0x5EA740 — tell the 0x66FA50 manager about the map size.
MATCH_FUNC(0x5EA740)
int C_vt62D238::MapNotify_5EA740()
{
    T5E5CF0Map* map = map_34;
    if (map == 0)
        return 0;
    g_66FA50.Init_4A8320(map->width_8, map->height_c, map, this);
    return 1;
}


// 0x5EA770 — push a value onto list 10/20/30/40/50/60/25 (+0xF8..+0x110);
// 0 for any other list id.
MATCH_FUNC(0x5EA770)
char C_vt62D238::PushList_5EA770(unsigned char which, int v)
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

// 0x5EA880 — pop the head value of list 10/20/25/30/40/50/60 (+0xF8..+0x110);
// cases in body-address order (25 last).
MATCH_FUNC(0x5EA880)
int C_vt62D238::PopList_5EA880(int which)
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
#define PL(i) ((C_vt622368*)players_4c[i])
MATCH_FUNC(0x5EA9D0)
void C_vt62D238::UpdateAllies_5EA9D0()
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
    T5EA9D0Obj* o = (T5EA9D0Obj*)g_6645c4->slot_011();
    if (o)
        o->Refresh_20(2);
    o = (T5EA9D0Obj*)g_6645c4->slot_012();
    if (o)
        o->Refresh_20(2);
}
#undef PL


// 0x5EACB0 — the path with this id in the +0x19C ring, or 0.
MATCH_FUNC(0x5EACB0)
TWorldPath* C_vt62D238::FindPath_5EACB0(int id)
{
    if (id != -1) {
        for (TWorldPath* p = path_head_19c; p != (TWorldPath*)&path_head_19c; p = p->next_00)
            if (p->id_08 == id)
                return p;
    }
    return 0;
}

// 0x5EACE0 — append a new path (id +0x1D4) to the ring at +0x19C.
MATCH_FUNC(0x5EACE0)
TWorldPath* C_vt62D238::AddPath_5EACE0()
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

MATCH_FUNC(0x5EAD90)
int C_vt62D238::RemovePath_5EAD90(TWorldPath* p)
{
    if (p == 0)
        return 0;
    path_count_1d0--;
    p->next_00->prev_04 = p->prev_04;
    p->prev_04->next_00 = p->next_00;
    delete p;
    return 1;
}

MATCH_FUNC(0x5EADE0)
void C_vt62D238::ClearPaths_5EADE0()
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

// 0x5EAE40 — save the effect count / next id, then each effect (slot +0xA0).
MATCH_FUNC(0x5EAE40)
void C_vt62D238::SaveEffects_5EAE40(int fd)
{
    sub_4BEBD0(fd, &effect_count_1dc, 4);
    sub_4BEBD0(fd, &field_1e0, 4);
    for (T5E5CF0Effect* e = effects_1d8->next_bc; e != effects_1d8; e = e->next_bc)
        e->Save_0a0(fd);
}

extern float g_6611fc;                        // data file version

// 0x5EAEA0 — from data version 9.64: load the effect count / next id, then
// that many new effects (0x5EB120, slot +0xA4).
MATCH_FUNC(0x5EAEA0)
void C_vt62D238::LoadEffects_5EAEA0(int fd)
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

MATCH_FUNC(0x5EAF10)
void C_vt62D238::ClearEffects_5EAF10()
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
MATCH_FUNC(0x5EAF70)
void C_vt62D238::UpdateViews_5EAF70()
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

MATCH_FUNC(0x5EB0F0)
T5E5CF0Effect* C_vt62D238::FindEffect_5EB0F0(int id)
{
    if (id != -1) {
        for (T5E5CF0Effect* e = effects_1d8->next_bc; e != effects_1d8; e = e->next_bc)
            if (e->field_c4 == id)
                return e;
    }
    return 0;
}

// 0x5EB120 — allocate an effect (0x46A700) at the tail of the +0x1D8 list;
// with assign == 1 give it the next id (0x46AE40) and count it.
MATCH_FUNC(0x5EB120)
T5E5CF0Effect* C_vt62D238::NewEffect_5EB120(int assign)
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

// 0x5EB210 — unlink and delete the effect with this id; 1 when found.
MATCH_FUNC(0x5EB210)
int C_vt62D238::DeleteEffect_5EB210(int id)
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

// 0x5EB290 — the group (+0x78) shared by every existing object in ids[n];
// -1 when one has none or they differ.
MATCH_FUNC(0x5EB290)
int C_vt62D238::CommonGroup_5EB290(int* ids, int n)
{
    if (!ids || n <= 0)
        return -1;
    int g = -1;
    for (int i = 0; i < n; i++) {
        C_vt61CE24* o = GetObject_5EA420(ids[i]);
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

// 0x5EB2F0 — frame time in seconds: +0xA8, or the fixed 0x64D4BC step while
// 0x664534 is set.
extern void* g_664534;
extern float g_64d4bc;
MATCH_FUNC(0x5EB2F0)
float C_vt62D238::DeltaSec_5EB2F0()
{
    if (g_664534 == 0)
        return delta_sec_a8;
    return g_64d4bc;
}

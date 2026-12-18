// C_vt62D238 — vtable class 0x62D238 (skeleton: Source/skeleton/engine-late/
// C_vt62D238_62D238.h holds all slots and lifted methods). Game world:
// slot +0xD0 is the per-frame world update 0x5E5CF0. Slots are placeholders
// except the ones 0x5E5CF0 calls on itself (+0xB0, +0xD4, +0xDC).
#pragma once

#include "Function.hpp"

// World setup block (slot +0xEC start, +0x68 players, +0xBC colors).
struct TWorldScen {
    char names[9][0x41];                      // +0x000
    char types[9];                            // +0x249 (0xFF = none)
    char civs[9];                             // +0x252
    char pad_25b;
    short player_color_25c[28];               // +0x25C, player i uses [i-1]
    short color_count_294;                    // +0x294 player count (without gaia)
    short pad_296;
    int scen_298;                             // +0x298 scenario to load (slot +0x80)
    char* map_29c;                            // +0x29C
    short ai_2a0;                             // +0x2A0 AI type for generated maps
    short width_2a2;                          // +0x2A2
    short height_2a4;                         // +0x2A4
    short pad_2a6;
    char campaign_2a8;                        // +0x2A8 load through slot +0x7C
};

class C_vt62D238 {
public:
    virtual char Init_000(void* f);             // +0x00 0x5E3C00 init from a text file
    virtual char LoadTables_004(char* name);    // +0x04 0x5E3280
    virtual void Load_008(char* name);          // +0x08
    virtual void Load_00c(char* name);          // +0x0C
    virtual void Load_010(char* name);          // +0x10
    virtual char LoadSounds_014(char* name);    // +0x14 0x5E3140
    virtual void Load_018(char* name);          // +0x18
    virtual void Load_01c(char* name);          // +0x1C
    virtual void LoadEntry_020(short id, short flag, void* src); // +0x20 0x5E3740
    virtual void Load_024(char* name);          // +0x24
    virtual void LoadMap_028(char* a1, char* a2, char* a3, char* a4, short a5, short a6, short a7,
                             class TWorldSound** sounds, char* a9); // +0x28 0x5E3B50
    virtual void Load_02c(char* a1, char* a2, char* a3, char* a4); // +0x2C
    virtual char LoadEntry_030(int fd, short id, char flag); // +0x30 0x5E3DE0
    virtual char LoadEntries_5E3E70(int fd); // +0x34
    virtual void LoadPlayer_038(int fd, char type, short id); // +0x38 0x5E4830
    virtual void LoadColors_03c(int fd);        // +0x3C 0x5E3FD0
    virtual void Load_040(int fd);              // +0x40 0x5E3EE0
    virtual void LoadSounds_044(int fd, int a2); // +0x44 0x5E4070
    virtual void LoadSprites_048(int fd);       // +0x48 0x5E4110
    virtual void LoadMap_04c(int fd, int a2);   // +0x4C 0x5E42B0
    virtual void Load58_050(int fd);            // +0x50 0x5E4320
    virtual void Load_054(int fd);              // +0x54
    virtual void LoadSim_058(int fd, int a2);   // +0x58 0x5E4390
    virtual void Load_05c(int fd, int a2, int a3); // +0x5C 0x5E43F0
    virtual void InitGaia_060();                // +0x60 0x5E5170
    virtual void slot_064();
    virtual void InitPlayers_068(struct TWorldScen* setup); // +0x68 0x5E5200
    virtual char Init_06c(struct TWorldScen* scen); // +0x6C 0x5E5B30
    virtual void Save_070(int fd, int a2);      // +0x70 0x5E6A70
    virtual void AddPlayer_074();
    virtual void Load_078(int fd);              // +0x78 0x5E7CB0
    virtual char Load_07c(struct TWorldScen* scen); // +0x7C 0x5E7A00
    virtual char Load_080(int scen, struct TWorldScen* setup); // +0x80 0x5E7710
    virtual void Load_084(int fd, int setup);   // +0x84 0x5E7CD0 v1.01 save
    virtual void Load_088(int fd, int setup);   // +0x88 0x5E7FA0 v1.02/1.03
    virtual void Load_08c(int fd, int setup);   // +0x8C 0x5E8290 v1.04
    virtual void Load_090(int fd, int setup);   // +0x90 0x5E85D0 v1.05
    virtual void Load_094(int fd, int setup);   // +0x94 0x5E88C0 v1.06
    virtual void Load_098(int fd, int setup);   // +0x98 0x5E8C20 v1.07
    virtual void Load_09c(int fd, int setup);   // +0x9C 0x5E8F80 v1.08
    virtual void Load_0a0(int fd, int setup);   // +0xA0 0x5E92E0 v1.09-1.11
    virtual void Load_0a4(int fd, int setup);   // +0xA4 0x5E9640 v1.12
    virtual void Load_0a8(int fd, int setup);   // +0xA8 0x5E9990 v1.13
    virtual void Load_0ac(int fd, int setup, int ver); // +0xAC 0x5E9D50 v1.14+
    virtual void WriteStatus_0b0(void* f, int full);
    virtual void Destroy_0b4(int flag);     // +0xB4 deleting destructor (0x5B57F0)
    virtual void slot_0b8();
    virtual void AssignColors_0bc(struct TWorldScen* scen);
    virtual char Load_0c0(char* dir, char* name);  // +0xC0 load by name (0x5B5740)
    virtual char Load_0c4(char* dir, void* a, void* b);  // +0xC4 load (0x5B57F0)
    virtual void SoundsInit_0c8();              // +0xC8 0x5E45E0
    virtual void Shutdown_0cc();
    virtual char Update_0d0();
    virtual void Timeout_0d4();
    virtual char slot_0d8();                    // +0xD8 (0x44C412 tests the byte)
    virtual void PostUpdate_0dc();
    virtual void LoadGame_0e0(int fd, int full);   // +0xE0 (0x5E48C0)
    virtual unsigned char Load_0e4(char* name, int mode);  // +0xE4 load a saved game (0x5B84F0)
    virtual void Start_0e8();
    virtual unsigned char Start_0ec(void* setup, int a2);  // +0xEC new world from a setup block (0x5E5A00)
    virtual char Save_0f0(char* path, int a2, int a3); // +0xF0 save game (0x4321B0)
    virtual void Save_0f4(char* name);         // +0xF4 0x5E7250 save to a file
    virtual void Save_0f8(int fd);             // +0xF8 0x5E7060
    virtual char Save_0fc(char* name);         // +0xFC save to <save dir><name> (0x5E7290)
    virtual void Save_100(int fd, char* name); // +0x100
    virtual void slot_104();
    virtual void InitSounds_108(int on);            // +0x108 0x5E30D0 (0x4207F0)
    virtual void Init6C_10c(C_vt62D238* world);       // +0x10C 0x5E4250
    virtual void Init6C_110(int a1, C_vt62D238* a2); // +0x110 0x5E41F0

    char Init_5E3C00(void* f);         // 0x5E3C00 (slot +0x00)
    char Load_5E3D90(char* out_name, char* in_name); // 0x5E3D90 init from text, then slot +0xF4
    void Save_5E7250(char* name);      // 0x5E7250 (slot +0xF4)
    void LoadPlayers_5E7CD0(int fd, void* setup); // 0x5E7CD0 (slot +0x84) v1.01
    void LoadPlayers_5E7FA0(int fd, void* setup); // 0x5E7FA0 (slot +0x88) v1.02/1.03
    void LoadPlayers_5E8290(int fd, void* setup); // 0x5E8290 (slot +0x8C) v1.04
    void LoadPlayers_5E85D0(int fd, void* setup); // 0x5E85D0 (slot +0x90) v1.05
    void LoadPlayers_5E88C0(int fd, void* setup); // 0x5E88C0 (slot +0x94) restore v1.06 player data
    void LoadPlayers_5E8C20(int fd, void* setup); // 0x5E8C20 (slot +0x98) v1.07
    void LoadPlayers_5E8F80(int fd, void* setup); // 0x5E8F80 (slot +0x9C) v1.08
    void LoadPlayers_5E92E0(int fd, void* setup); // 0x5E92E0 (slot +0xA0) v1.11
    void LoadPlayers_5E9640(int fd, void* setup); // 0x5E9640 (slot +0xA4) v1.12
    void LoadPlayers_5E9990(int fd, void* setup); // 0x5E9990 (slot +0xA8)
    void LoadMap_5E3B50(char* a1, char* a2, char* a3, char* a4, short a5, short a6, short a7,
                        class TWorldSound** sounds, char* a9); // 0x5E3B50 (slot +0x28)
    char LoadEntry_5E3DE0(int fd, short id, char flag); // 0x5E3DE0 (slot +0x30)
    void Init6C_5E41F0(int a1, int a2);  // 0x5E41F0 (slot +0x110)
    void Init6C_5E4250(C_vt62D238* w);         // 0x5E4250 (slot +0x10C)
    void LoadMap_5E42B0(int fd, int a2); // 0x5E42B0 (slot +0x4C)
    void Load58_5E4320(int fd);          // 0x5E4320 (slot +0x50)
    void LoadSim_5E4390(int fd, int a2); // 0x5E4390 (slot +0x58)
    void Load_5E43F0(int fd, int a2, int a3); // 0x5E43F0 (slot +0x5C)
    char Load_5E4520(char* dir, int a, int b); // 0x5E4520 (slot +0xC4)
    void Shutdown_5E4660();            // 0x5E4660 (slot +0xCC)
    void InitGaia_5E5170();            // 0x5E5170 (slot +0x60)
    void InitPlayers_5E5200(struct TWorldScen* setup); // 0x5E5200 (slot +0x68)
    void LoadEntry_5E3740(short id, short flag, void* src); // 0x5E3740 (slot +0x20)
    void LoadPlayer_5E4830(int fd, char type, short id);    // 0x5E4830 (slot +0x38)
    char LoadGame_5E48C0(int fd, int full); // 0x5E48C0 (slot +0xE0)
    void Save_5E7060(int fd);          // 0x5E7060 (slot +0xF8)
    void InitSounds_5E30D0(char on);   // 0x5E30D0 (slot +0x108)
    char LoadSoundsText_5E3140(char* name);  // 0x5E3140 (slot +0x14)
    char LoadTablesText_5E3280(char* name);  // 0x5E3280 (slot +0x04)
    void Timeout_5E6850();             // 0x5E6850 (slot +0xD4)
    char Load_5E7710(int a1, int a2);  // 0x5E7710 (slot +0x80)
    char Load_5E7A00(int a1);          // 0x5E7A00 (slot +0x7C)
    char Start_5E5A00(int a1, int a2); // 0x5E5A00 (slot +0xEC)
    char Start_5E5450(int a1, int a2); // 0x5E5450 (slot +0xE8)
    void Load_5E9D50(int fd, int a2, int ver); // 0x5E9D50 (slot +0xAC)
    void Save_5E6A70(int fd, int a2);  // 0x5E6A70 (slot +0x70)
    char Save_5E6E50(char* name, int mode, char a3); // 0x5E6E50 (slot +0xF0)
    void Save_5E7330(int fd, char* name); // 0x5E7330 (slot +0x100)
    static bool M_5E51F0();
    void SendZoneScore_5CD6B0();                          // 0x5CD6B0
    void SyncA_5E5C70(unsigned now);   // 0x5E5C70
    void SyncB_5E5CB0(unsigned now);   // 0x5E5CB0
    void ClearEffects_5EAF10();        // 0x5EAF10
    void UpdateViews_5EAF70();         // 0x5EAF70
    class T5E5CF0Effect* FindEffect_5EB0F0(int id);  // 0x5EB0F0
    int Get194_5EA3A0();                             // 0x5EA3A0
    int M_5EA410(int unused);                        // 0x5EA410
    class C_vt61CE24* GetObject_5EA420(int id);      // 0x5EA420
    int NextId_5EA470();                             // 0x5EA470
    int NextNegId_5EA4D0();                          // 0x5EA4D0
    int Add_5EA510(struct TWorldSlotObj* o);         // 0x5EA510 (slot +0x114)
    char Update_5E5CF0();
    char CheckGameOver_5E68E0();      // 0x5E68E0
    void Load_5E3EE0(int fd);          // 0x5E3EE0 (slot +0x40)
    void LoadColors_5E3FD0(int fd);    // 0x5E3FD0 (slot +0x3C)
    void LoadSounds_5E4070(int fd, int a2); // 0x5E4070 (slot +0x44)
    void LoadSprites_5E4110(int fd);   // 0x5E4110 (slot +0x48)
    void SoundsInit_5E45E0();          // 0x5E45E0 (slot +0xC8)
    void PlayersInit_5E4630();         // 0x5E4630
    void AssignColors_5E52C0(struct TWorldScen* scen); // 0x5E52C0 (slot +0xBC)
    void DefaultColors_5E53F0();   // 0x5E53F0
    char LoadColorsText_5E3470(char* name);  // 0x5E3470
    char LoadSpritesText_5E35B0(char* name); // 0x5E35B0
    char LoadEntriesText_5E37B0(char* name); // 0x5E37B0
    char LoadObjsText_5E3880(char* name);  // 0x5E3880
    char LoadEntryText_5E39C0(char* name); // 0x5E39C0
    void LoadTech_5E3AF0(char* name);  // 0x5E3AF0
    char SaveFile_5E7290(char* name); // 0x5E7290
    void AddPlayer_5E7C20(short id, char a2, char type, char civ, char* name); // 0x5E7C20 (slot +0x74)
    char Init_5E5B30(struct TWorldScen* scen); // 0x5E5B30 (slot +0x6C)
    unsigned char Load_5E4E80(char* name, int mode); // 0x5E4E80 (slot +0xE4) load a saved game
    int MapNotify_5EA740();            // 0x5EA740
    int ClearId_5EA6E0(int id);        // 0x5EA6E0 (slot +0x118)
    int PopList_5EA880(int which);     // 0x5EA880
    void Reset_5E3090();               // 0x5E3090
    void NextPlayer_5EA1F0(int id);    // 0x5EA1F0
    int FindObj_5EA2C0(int player, int type, int x, int y, int* count, int flag); // 0x5EA2C0
    void UpdateAllies_5EA9D0();                  // 0x5EA9D0
    class TWorldPath* AddPath_5EACE0();          // 0x5EACE0
    int RemovePath_5EAD90(class TWorldPath* p);  // 0x5EAD90
    void ClearPaths_5EADE0();                    // 0x5EADE0
    char PushList_5EA770(int which, int v);      // 0x5EA770
    class TWorldPath* FindPath_5EACB0(int id);   // 0x5EACB0
    void SaveEffects_5EAE40(int fd);             // 0x5EAE40
    void LoadEffects_5EAEA0(int fd);             // 0x5EAEA0
    class T5E5CF0Effect* NewEffect_5EB120(int assign); // 0x5EB120
    int DeleteEffect_5EB210(int id);             // 0x5EB210
    int CommonGroup_5EB290(int* ids, int n);     // 0x5EB290
    void SetGame_5E4610(int a1);                 // 0x5E4610
    void SetSpeed_5E5160(int v);                 // 0x5E5160
    int IsTurn_5E68A0(int v);                    // 0x5E68A0
    int PlayerTime_5E68C0(int index);            // 0x5E68C0
    unsigned SubMs_5EA290(unsigned a2);          // 0x5EA290
    bool AllVisible_5EA3D0();                    // 0x5EA3D0
    bool Explored_5EA3F0();                      // 0x5EA3F0
    float DeltaSec_5EB2F0();                     // 0x5EB2F0

    char pad_004[0x4];
    unsigned field_8;                         // +0x08 (0x439F40 adds it to world_time_10)
    struct T5E5CF0Game* game_0c;              // +0x0C (+0x1610 comm handler)
    unsigned world_time_10;                   // +0x10
    unsigned old_world_time_14;               // +0x14
    unsigned world_time_delta_18;             // +0x18
    int field_1c;                             // +0x1C
    unsigned last_tick_20;                    // +0x20
    float game_speed_24;                      // +0x24
    char resync_28;                           // +0x28
    char game_state_29;                       // +0x29
    char game_over_2a;                        // +0x2A (0x5E68E0)
    char pad_02b;
    int sound_cycle_2c;                       // +0x2C (0x5E5C70)
    int sprite_cycle_30;                      // +0x30 (0x5E5CB0)
    struct T5E5CF0Map* map_34;                // +0x34
    short sound_count_38;                     // +0x38
    short pad_03a;
    class TWorldSound** sounds_3c;            // +0x3C
    short sprite_count_40;                    // +0x40
    short pad_042;
    class TWorldSprite** sprites_44;          // +0x44
    short player_count_48;                    // +0x48
    short pad_04a;
    class T5E5CF0Player** players_4c;         // +0x4C
    short entry_count_50;                     // +0x50
    short pad_052;
    class TWorldEntry** entries_54;           // +0x54 (filled by slot +0x30)
    int tech_58;                             // +0x58
    short tbl_rows_5c;                        // +0x5C
    short tbl_cols_5e;                        // +0x5E
    int** tbl_60;                             // +0x60 [rows][cols] dwords
    int** tbl_64;                             // +0x64 [rows][cols] 16-byte records
    class T5E5CF0Sim* sim_68;                 // +0x68
    class T5E5CF0Obj6C* obj_6c;               // +0x6C
    class T5E5CF0Obj70* obj_70;               // +0x70
    class T5E5CF0Obj74* obj_74;               // +0x74 (0x5E4660: 0x487300)
    short color_count_78;                     // +0x78
    short pad_07a;
    class TWorldColor** colors_7c;            // +0x7C
    int next_id_80;                             // +0x80 next free id >= 0 (0x5EA470; 0x5E3090)
    int next_neg_id_84;                             // +0x84 next negative id, counts down (0x5EA4D0; 0x5E4660: -2)
    int fixed_id_88;                          // +0x88 id handed out while +0x8C is set
    unsigned char fixed_8c;                   // +0x8C (cleared by 0x5EA510 on replace)
    char pad_08d[3];
    unsigned random_seed_90;                  // +0x90
    short curr_player_94;                     // +0x94
    short pad_096;
    float view_x_98;                          // +0x98 (float: 0x524F30 fld)
    float view_y_9c;                          // +0x9C
    float tile_scale_a0;                      // +0xA0
    int field_a4;                             // +0xA4
    float delta_sec_a8;                       // +0xA8
    int* ids_ac;                              // +0xAC
    int id_used_b0;                             // +0xB0 registered ids (0x5EA510)
    int id_count_b4;                          // +0xB4 capacity of ids_ac
    int* neg_ids_b8;                          // +0xB8
    int neg_id_used_bc;                             // +0xBC registered negative ids
    int neg_id_count_c0;                      // +0xC0 capacity of neg_ids_b8
    int field_c4;                             // +0xC4 (0x5E68E0: -1 = none)
    int field_c8;                             // +0xC8
    int field_cc;                             // +0xCC
    int turn_player_d0;                       // +0xD0
    unsigned player_time_d4[9];               // +0xD4
    class TWorldList* lists_f8[7];            // +0xF8..+0x110 (0x5EA880: ids 10,20,30,40,50,60,25)
    unsigned base_ms_114;                     // +0x114
    int scaled_ms_118;                        // +0x118
    int player_index_11c;                            // +0x11C player index (0x5EA1F0)
    char autosave_120[0x64];                  // +0x120 last auto-save name (0x5E4E80)
    int autosave_n_184;                       // +0x184 auto-save counter
    int timeout_188;                          // +0x188
    class TWorld18C** objs_18c;               // +0x18C (0x5E43F0)
    int obj_count_190;                        // +0x190
    int field_194;                            // +0x194 cached game +0x9BE (0x5EA3A0; 0x5E4660: -1)
    int field_198;                            // +0x198
    class TWorldPath* path_head_19c;          // +0x19C ring sentinel {next, prev}
    class TWorldPath* path_tail_1a0;          // +0x1A0
    char pad_1a4[0x2c];
    int path_count_1d0;                       // +0x1D0
    int next_path_id_1d4;                     // +0x1D4
    class T5E5CF0Effect* effects_1d8;         // +0x1D8 list sentinel
    int effect_count_1dc;                     // +0x1DC
    int field_1e0;                            // +0x1E0
    class T5E2CF0Obj1E4* obj_1e4;             // +0x1E4 (0x5E2CF0)
    unsigned wait_start_1e8;                  // +0x1E8
    unsigned wait_ms_1ec;                     // +0x1EC
    unsigned stop_time_1f0;                   // +0x1F0
    class T5C8FF0Obj* obj_1f4;                // +0x1F4 (0x5C8FF0: 0xC-byte object, 0x58F260)
    class T40E8D0* script_1f8;                // +0x1F8 (0x5C9A50)
    class T55A110* script_1fc;                // +0x1FC (0x5C9A50)
    int field_200;                            // +0x200 (0x5C8FF0 init block 0x200..0x295)
    int field_204;                            // +0x204
    int field_208;                            // +0x208
    char field_20c;                           // +0x20C
    char pad_20d[3];
    int field_210;                            // +0x210
    char field_214;                           // +0x214
    char field_215;                           // +0x215
    char field_216;                           // +0x216 (0x5CA7E0: 0xFF)
    char pad_217;
    float rate_218[8];                        // +0x218..+0x234 (rdata 0x62C984.. constants)
    int field_238[9];                         // +0x238..+0x258
    int field_25c[4];                         // +0x25C..+0x268 (2000)
    int file_26c[7];                          // +0x26C..+0x284 (read from the file, 0x5C8FF0)
    char field_288;                           // +0x288
    char field_289;                           // +0x289
    char field_28a;                           // +0x28A
    char flags_28b[9];                        // +0x28B (memset 1)
    char field_294;                           // +0x294
    char field_295;                           // +0x295
    char pad_296[2];
    struct TWorld298 { char pad_00[4]; char flag_4; ~TWorld298(); void Tick_5BFF90(); }* obj_298; // +0x298 (0x4E6480 reads +4; 0x5CE600 calls 0x5BFF90; dtor 0x5BFE70)
    class T5C8FF0Obj29C* obj_29c;             // +0x29C (0x5C8FF0: 0x2C-byte object, 0x591BC0)
    class T5CA7E0Obj2A0* obj_2a0;             // +0x2A0 (0x5CA7E0: 0x10-byte object, 0x499CA0)
    C_vt62D238* D_5E2CD0(int flags);   // 0x5E2CD0 scalar deleting dtor
    void M_5E7CB0(int a1);
};

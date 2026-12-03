// C_vt62D238 — vtable class 0x62D238 (skeleton: Source/skeleton/engine-late/
// C_vt62D238_62D238.h holds all slots and lifted methods). Game world:
// slot +0xD0 is the per-frame world update 0x5E5CF0. Slots are placeholders
// except the ones 0x5E5CF0 calls on itself (+0xB0, +0xD4, +0xDC).
#pragma once

#include "Function.hpp"

class C_vt62D238 {
public:
    virtual void slot_000();
    virtual void slot_004();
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
    virtual char LoadEntry_030(int fd, short id, char flag); // +0x30 0x5E3DE0
    virtual char LoadEntries_5E3E70(int fd); // +0x34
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
    virtual void slot_088();
    virtual void slot_08c();
    virtual void slot_090();
    virtual void slot_094();
    virtual void slot_098();
    virtual void slot_09c();
    virtual void slot_0a0();
    virtual void slot_0a4();
    virtual void slot_0a8();
    virtual void slot_0ac();
    virtual void WriteStatus_0b0(void* f, int full);
    virtual void slot_0b4();
    virtual void slot_0b8();
    virtual void slot_0bc(void* scen);
    virtual void slot_0c0();
    virtual void slot_0c4();
    virtual void slot_0c8();
    virtual void slot_0cc();
    virtual char Update_0d0();
    virtual void Timeout_0d4();
    virtual void slot_0d8();
    virtual void PostUpdate_0dc();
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
    virtual void slot_108(int on);            // +0x108 0x5E30D0 (0x4207F0)
    virtual void slot_10c(void* world);       // +0x10C 0x5E4250

    static bool M_5E51F0();
    void SyncA_5E5C70(unsigned now);   // 0x5E5C70
    void SyncB_5E5CB0(unsigned now);   // 0x5E5CB0
    void ClearEffects_5EAF10();        // 0x5EAF10
    void UpdateViews_5EAF70();         // 0x5EAF70
    class T5E5CF0Effect* FindEffect_5EB0F0(int id);  // 0x5EB0F0
    char Update_5E5CF0();
    void Load_5E3EE0(int fd);          // 0x5E3EE0 (slot +0x40)
    void LoadColors_5E3FD0(int fd);    // 0x5E3FD0 (slot +0x3C)
    void LoadSounds_5E4070(int fd, int a2); // 0x5E4070 (slot +0x44)
    void LoadSprites_5E4110(int fd);   // 0x5E4110 (slot +0x48)
    void SoundsInit_5E45E0();          // 0x5E45E0 (slot +0xC8)
    void PlayersInit_5E4630();         // 0x5E4630
    void AssignColors_5E52C0(struct TWorldScen* scen); // 0x5E52C0 (slot +0xBC)
    char Init_5E5B30(struct TWorldScen* scen); // 0x5E5B30 (slot +0x6C)
    int MapNotify_5EA740();            // 0x5EA740
    int ClearId_5EA6E0(int id);        // 0x5EA6E0 (slot +0x118)
    int PopList_5EA880(int which);     // 0x5EA880
    void Reset_5E3090();               // 0x5E3090
    void NextPlayer_5EA1F0(int id);    // 0x5EA1F0
    int FindObj_5EA2C0(int player, int type, int x, int y, int* count, int flag); // 0x5EA2C0
    class TWorldPath* AddPath_5EACE0();          // 0x5EACE0
    int RemovePath_5EAD90(class TWorldPath* p);  // 0x5EAD90
    void ClearPaths_5EADE0();                    // 0x5EADE0

    char pad_004[0x8];
    struct T5E5CF0Game* game_0c;              // +0x0C (+0x1610 comm handler)
    unsigned world_time_10;                   // +0x10
    unsigned old_world_time_14;               // +0x14
    unsigned world_time_delta_18;             // +0x18
    int field_1c;                             // +0x1C
    unsigned last_tick_20;                    // +0x20
    float game_speed_24;                      // +0x24
    char resync_28;                           // +0x28
    char game_state_29;                       // +0x29
    char pad_02a[0x2];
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
    int field_58;                             // +0x58
    short tbl_rows_5c;                        // +0x5C
    short tbl_cols_5e;                        // +0x5E
    int** tbl_60;                             // +0x60 [rows][cols] dwords
    int** tbl_64;                             // +0x64 [rows][cols] 16-byte records
    class T5E5CF0Sim* sim_68;                 // +0x68
    class T5E5CF0Obj6C* obj_6c;               // +0x6C
    class T5E5CF0Obj70* obj_70;               // +0x70
    char pad_074[0x4];
    short color_count_78;                     // +0x78
    short pad_07a;
    class TWorldColor** colors_7c;            // +0x7C
    int field_80;                             // +0x80 (0x5E3090)
    char pad_084[0xc];
    unsigned random_seed_90;                  // +0x90
    short curr_player_94;                     // +0x94
    short pad_096;
    int view_x_98;                            // +0x98
    int view_y_9c;                            // +0x9C
    float tile_scale_a0;                      // +0xA0
    int field_a4;                             // +0xA4
    float delta_sec_a8;                       // +0xA8
    int* ids_ac;                              // +0xAC
    int field_b0;                             // +0xB0
    int id_count_b4;                          // +0xB4
    int* neg_ids_b8;                          // +0xB8
    int field_bc;                             // +0xBC
    int neg_id_count_c0;                      // +0xC0
    char pad_0c4[0xc];
    int turn_player_d0;                       // +0xD0
    unsigned player_time_d4[9];               // +0xD4
    class TWorldList* lists_f8[7];            // +0xF8..+0x110 (0x5EA880: ids 10,20,30,40,50,60,25)
    unsigned base_ms_114;                     // +0x114
    int scaled_ms_118;                        // +0x118
    int field_11c;                            // +0x11C player index (0x5EA1F0)
    char pad_120[0x68];
    int timeout_188;                          // +0x188
    char pad_18c[0x10];
    class TWorldPath* path_head_19c;          // +0x19C ring sentinel {next, prev}
    class TWorldPath* path_tail_1a0;          // +0x1A0
    char pad_1a4[0x2c];
    int path_count_1d0;                       // +0x1D0
    int next_path_id_1d4;                     // +0x1D4
    class T5E5CF0Effect* effects_1d8;         // +0x1D8 list sentinel
    int effect_count_1dc;                     // +0x1DC
    int field_1e0;                            // +0x1E0
    char pad_1e4[0x4];
    unsigned wait_start_1e8;                  // +0x1E8
    unsigned wait_ms_1ec;                     // +0x1EC
    unsigned stop_time_1f0;                   // +0x1F0
    char pad_1f4[0x298 - 0x1f4];
    struct TWorld298 { char pad_00[4]; char flag_4; void M_5BFF90(); }* obj_298; // +0x298 (0x4E6480 reads +4; 0x5CE600 calls 0x5BFF90)
};

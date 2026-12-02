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
    virtual void slot_0bc();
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

    static bool M_5E51F0();
    void SyncA_5E5C70(unsigned now);   // 0x5E5C70
    void SyncB_5E5CB0(unsigned now);   // 0x5E5CB0
    void UpdateViews_5EAF70();         // 0x5EAF70
    char Update_5E5CF0();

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
    char pad_02a[0xa];
    struct T5E5CF0Map* map_34;                // +0x34
    char pad_038[0x10];
    short player_count_48;                    // +0x48
    short pad_04a;
    class T5E5CF0Player** players_4c;         // +0x4C
    char pad_050[0x18];
    class T5E5CF0Sim* sim_68;                 // +0x68
    class T5E5CF0Obj6C* obj_6c;               // +0x6C
    class T5E5CF0Obj70* obj_70;               // +0x70
    char pad_074[0x1c];
    unsigned random_seed_90;                  // +0x90
    short curr_player_94;                     // +0x94
    short pad_096;
    int view_x_98;                            // +0x98
    int view_y_9c;                            // +0x9C
    float tile_scale_a0;                      // +0xA0
    int field_a4;                             // +0xA4
    float delta_sec_a8;                       // +0xA8
    char pad_0ac[0x24];
    int turn_player_d0;                       // +0xD0
    unsigned player_time_d4[16];              // +0xD4
    unsigned base_ms_114;                     // +0x114
    int scaled_ms_118;                        // +0x118
    char pad_11c[0x6c];
    int timeout_188;                          // +0x188
    char pad_18c[0x4c];
    class T5E5CF0Effect* effects_1d8;         // +0x1D8 list sentinel
    int effect_count_1dc;                     // +0x1DC
    char pad_1e0[0x8];
    unsigned wait_start_1e8;                  // +0x1E8
    unsigned wait_ms_1ec;                     // +0x1EC
    unsigned stop_time_1f0;                   // +0x1F0
    char pad_1f4[0x298 - 0x1f4];
    struct TWorld298 { char pad_00[4]; char flag_4; }* obj_298; // +0x298 (0x4E6480 reads +4)
};

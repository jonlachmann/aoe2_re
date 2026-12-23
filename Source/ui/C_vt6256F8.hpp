// TRIBE_Screen_MP_Setup_Load — vtable class 0x6256F8 (skeleton: Source/skeleton/ui/
// C_vt6256F8_6256F8.h holds all slots and lifted methods).
// Byte-verified: 0x4F6850 (idle tick: player latency labels + countdown),
// 0x4FA920 (constant getter). Only the virtual slots 0x4F6850 calls are named.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "game/C_cluster_438F10.hpp"
#include "ui/C_vt6258F8.hpp"

class TButtonPanel;
class T6256Label;

class C_cluster_4B2730;
// vtable 0x6256F8 (was C_vt6256F8)
class TRIBE_Screen_MP_Setup_Load {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34();
    virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44();
    virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48();
    virtual void V_c4(int a, int b, int c, int d);        // +0xC4
    virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54();
    virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64();
    virtual void s65(); virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69();
    virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73(); virtual void s74();
    virtual void s75(); virtual void s76(); virtual void s77(); virtual void s78(); virtual void s79();
    virtual void s80(); virtual void s81(); virtual void s82(); virtual void s83(); virtual void s84();
    virtual void s85(); virtual void s86(); virtual void s87(); virtual void s88(); virtual void s89();
    virtual int V_168(int a);                              // +0x168
    virtual int s91();                                     // +0x16C

    char pad_04[0x7e4 - 4];
    int music_pending_7e4;
    int notify_who_7e8;
    int notify_code_7ec;
    int notify_id1_7f0;
    int notify_id2_7f4;
    int field_7f8;                      // +0x7F8 (fields to +0xDB0: reset by 0x4F5AB0)
    int field_7fc;
    int field_800;
    int field_804;
    int field_808;
    int field_80c;
    int title_810;
    int field_814;
    int field_818;
    char pad_81c[0x840 - 0x81c];
    PTRINT name_label_840[8];                   // +0x840
    class T4F6850Text* latency_860[8];  // +0x860
    class T4F6850Text* civ_label_880[8];    // +0x880
    int array_8a0[8];                   // +0x8A0
    int cd_label_8c0[8];                   // +0x8C0
    int array_8e0[8];                   // +0x8E0
    class T4F6850Text* color_label_900[8];    // +0x900
    class T4F6850Text* team_label_920[8];    // +0x920
    int percent_940[8];                   // +0x940
    class TButtonPanel* color_btn_960[8];      // +0x960
    class TButtonPanel* team_btn_980[8];      // +0x980
    PTRINT player_drop_9a0[8];                   // +0x9A0
    class T6256Label* civ_drop_9c0[8];     // +0x9C0
    int array_9e0[8];                   // +0x9E0
    int chat_input_a00;                      // +0xA00
    int field_a04;
    int chat_a08;
    int field_a0c;
    int settings_btn_a10;
    int info_text_a14;
    int field_a18;
    int summary_a1c[20];                  // +0xA1C
    int array_a6c[20];                  // +0xA6C
    int other_players_lbl_abc;                      // +0xABC
    int other_players_ac0;
    int field_ac4;
    class T4F6850Btn* start_btn_ac8;        // +0xAC8
    int field_acc;
    int field_ad0;
    int cancel_btn_ad4;
    int field_ad8;
    int ready_btn_adc;
    int close_btn_ae0;
    int field_ae4;
    int game_type_lbl_ae8;
    int game_type_aec;
    int map_type_lbl_af0;
    int map_type_af4;
    int map_size_lbl_af8;
    int map_size_afc;
    int difficulty_lbl_b00;                      // +0xB00
    int difficulty_b04;
    int resources_lbl_b08;
    int resources_b0c;
    int start_age_lbl_b10;
    int start_age_b14;
    int population_lbl_b18;
    int population_b1c;
    int victory_lbl_b20;
    int victory_b24;
    int score_lbl_b28;
    int score_b2c;
    int time_lbl_b30;
    int time_b34;
    int array_b38[5];                   // +0xB38
    int array_b4c[5];                   // +0xB4C
    int game_speed_lbl_b60;                      // +0xB60
    int game_speed_b64;
    void *f_b68;  // +0xB68
    C_cluster_4B2730 *f_b6c;  // +0xB6C
    int lock_speed_lbl_b70;                      // +0xB70
    int lock_speed_b74;
    int lock_teams_lbl_b78;
    int lock_teams_b7c;
    char pad_b80[0xb84 - 0xb80];
    int record_b84;                      // +0xB84
    char pad_b88[0xb90 - 0xb88];
    int field_b90;                      // +0xB90
    int map_type_index_b94;
    int field_b98;
    int sound_b9c;                      // +0xB9C
    int field_ba0;
    int kick_player_ba4;
    int player_count_ba8;
    int my_civ_bac;                      // +0xBAC
    int field_bb0;
    int my_color_bb4;                      // +0xBB4
    int my_team_bb8;                      // +0xBB8
    int field_bbc;
    unsigned char name_bc0;            // +0xBC0
    char pad_bc1[0xcc0 - 0xbc1];
    int no_scenario_cc0;                      // +0xCC0
    int field_cc4;
    int reset_flags_cc8[20];                  // +0xCC8
    int player_table_d18;                      // +0xD18
    int field_d1c;
    int selectable_count_d20;
    int field_d24;
    int ip_btn_d28;
    int tech_tree_btn_d2c;
    PTRINT reset_btn_d30;
    int ready_d34;
    unsigned char default_colors_d38[8];         // +0xD38
    int array_d40[8];                   // +0xD40
    unsigned long field_d60;            // +0xD60
    unsigned long field_d64;
    unsigned long latency_time_d68[8];  // +0xD68
    int settings_dirty_d88;                      // +0xD88
    char pad_d8c[0xda4 - 0xd8c];
    int saved_loaded_da4;                      // +0xDA4 saved game loaded
    int ignore_commands_da8;                      // +0xDA8
    unsigned long countdown_end_dac;            // +0xDAC
    unsigned int countdown_secs_db0;
    int field_db4;                      // +0xDB4
    int field_db8;                      // +0xDB8
    void* pics_dbc[8];                  // +0xDBC hourglass pictures (0x4F3460)
    R439840Hdr hdr_ddc;                 // +0xDDC saved game header (0x4F3560)

    int M_4A1160();
    void ResetFields_4F5AB0();
    void StopCountdown_4F6B70(int a);
    void Countdown_4F6BE0(int a);
    void ShowCountdown_4F9520(int a);
    int Idle_4F6850();
    int M_4FA920(int a, int b);
    void SyncColor_4FA930(int index, int flag);
    void SyncTeam_4FA9E0(int index, int flag);
    void SyncCiv_4FAA80(int index, int flag);
    TRIBE_Screen_MP_Setup_Load* D_4F3440(int flags);   // 0x4F3440 scalar deleting dtor
    void Load_4F3560(char* game);
    void UpdateControls_4F4300(int a1);              // slot +0x170 override
    int UserCommand_4F4420(unsigned msg, int arg); // slot +0x64 override
    int LaunchCheck_4F4500(int a1);
    int Launch_4F47C0();                     // slot +0x16C override (launch)
    void ShowSavedSettings_4F3830();
    void RefreshPlayers_4F3B70();                    // slot +0x15C override (fillPlayers)
    PTRINT PlayCivMusic_4F6610();                     // play the selected civ's music
    // This class derives from the 0x6258F8 setup screen; its typed controls.
    TRIBE_Screen_MP_Setup* Base() { return (TRIBE_Screen_MP_Setup*)this; }
    void MessageBoxId_4A5CE0(int text, PTRINT a2, int a3, int a4, int a5);   // panel_ez message box by string id
    void UpdateControls_4FE3B0(int a1);              // base slot +0x170 (0x6258F8)
    int UserCommand_4F9AE0(unsigned msg, int arg); // base slot +0x64 (0x6258F8)
};

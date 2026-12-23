// TRIBE_Screen_MP_Setup — setup screen on the random-map path (vtable 0x6258F8, 93 slots,
// panel_ez-derived; anchor 0x4F5A90). Fields/methods are added as bodies match.
#pragma once
#include "ptrint.h"
#include "ui/C_vt622060.hpp"
#include "ui/C_pnl_txt.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_cluster_4CED80.hpp"
class TListPanel;                  // ui/C_pnl_lst.hpp
class TScrollBarPanel;                 // ui/C_pnl_scbr.hpp

// Load-percentage bar (tpnl_per, vtable 0x62BD70, ctor 0x5AC0F0).
class T6258Per : public TPanel {
public:
    void SetPercent_5AC1C0(int percent);   // 0x5AC1C0 set_percentage (clamped 0..100)
};

// Drop-down list panel (vtable 0x622744, ctor 0x4B1230, created by panel_ez
// slot +0x134 0x4A4ED0). Authoritative class: the row/drop-down bodies live in
// ui/C_pnl_lst.cpp and use the fields and method signatures declared here.
// vtable 0x622744 (was C_vt622744)
class TDropDownPanel : public TPanel {
public:
    TDropDownPanel* Ctor_4B1230();                 // ctor body
    int Setup_4B1390(int a1, PTRINT a2, int a3, int a4, int a5, int a6, int a7, int a8,
                 unsigned char a9, int a10, int a11, int a12, int a13, int a14,
                 short a15, int a16, int a17, int a18, int a19, int a20,
                 int* a21, int a22, int a23, int a24, int a25, int a26, int a27,
                 int a28, int a29);          // child control setup
    int MouseDown_4B17C0(int button, int x, int y, int ctrl, int shift);
    int MouseMove_4B1870(int x, int y, int ctrl, int shift);
    int Key_4B1890(unsigned key, int a5, int alt, int ctrl, int shift);  // slot +0x58
    int Notify_4B1970(TPanel* who, int code, int id1, int id2);       // slot +0xC4
    void Resize_4B1A20(int a1, int a2, int a3, int a4);
    void M_4B1AE0(int v);
    void SetTextColors_4B1AB0(int color, int b);   // 0x4B1AB0 set text colours
    void M_4B1B10(int v);
    void M_4B1B40(int v);
    void M_4B1E00(PTRINT a1, int a2, int a3, int a4, int a5, int a6);
    void SetColorScheme_4B1B80(int mode, int a2, int a3, int a4,
                  int a5, int a6, int a7);
    void SetDropState_4B1E60(int v);
    int M_4B2710();
    void M_4B2730(int v);         // 0x4B2730 -> 0x4B2810
    void M_4B2740(int a1);
    void SetTabLinks_4B27C0(TPanel* prev, TPanel* next);   // slot +0xD4 override
    void SelectByValue_4B2810(int v);         // select by value
    int M_4B28B0(int v);
    int AddText_4B2910(char* text, int value);
    int AddString_4B2940(int text, int value);
    int M_4B2970(int a, PTRINT b, int c);
    int M_4B29A0(int a, int b, int c);
    int M_4B2A10(int v);
    int M_4B2A30(int a1);         // 0x4B2A30 list 0x4BD430
    PTRINT M_4B2A70(int a1);
    char* GetSelectedText_4B2A50();             // selected text
    int M_4B2A90();
    void Clear_4B2AD0();              // clear
    void SelectByText_4B2860(char* text);    // select by text
    int M_4B26F0();
    void M_4B27F0(int v);
    void SetHighlight_4B2AF0(PTRINT v);
    void Redraw_4B1710();
    PTRINT M_4B27A0();
    int M_4B29D0(int a);
    int M_4B29F0();
    int M_4B2AB0(int a);

    TTextPanel* text_f8;          // +0xF8 text panel
    TButtonPanel* button_fc;        // +0xFC drop button
    TListPanel* list_100;         // +0x100 the list
    TScrollBarPanel* scrollbar_104;   // +0x104 its scroll bar
    int drop_state_108;                // +0x108 drop state (1 closed, 2 open)
    short row_base_10c;              // +0x10C
    char pad_10e[0x110 - 0x10e];
    int text_w_110;                // +0x110 text width
    int text_h_114;                // +0x114 text height
    int btn_w_118;                // +0x118 button width
    int btn_h_11c;                // +0x11C button height
    int list_w_120;                // +0x120 list width
    int list_h_124;                // +0x124 list height
    int scroll_w_128;                // +0x128 scroll bar width
    int field_12c;                // +0x12C
    int field_130;                // +0x130
    unsigned char opens_up_134;      // +0x134 opened upwards
    char pad_135[0x138 - 0x135];
    int row_h_138;                // +0x138 row height
    unsigned char field_13c;      // +0x13C (stored as a dword by 0x4B1390)
    char pad_13d[0x140 - 0x13d];
    int field_140;                // +0x140
    int field_144;                // +0x144
    void* highlight_148;              // +0x148
    int scheme_14c;                // +0x14C colour scheme
    unsigned char scheme_colors_150[6];   // +0x150 scheme colours
    char pad_156[0x158 - 0x156];
    int field_158;                // +0x158
    int field_15c;                // +0x15C
    int field_160;                // +0x160
    int field_164;                // +0x164
    int field_168;                // +0x168
    int field_16c;                // +0x16C
    TDropDownPanel* D_4B12F0(int flags);   // 0x4B12F0 scalar deleting dtor (slot 0)
};


// 0x158-byte settings block filled by 0x434530 (comm +0x15F0) and applied to
// the controls by 0x4FF020. Each value byte is followed by its "present" flag.
class S434530;
struct T4FF020Settings {
    unsigned char Flag(int i) { if (i > 15) return 0; return civs_00[i]; }
    int IsSet(int i) { return i <= 15 && civs_00[i] == 1; }
    unsigned char civs_00[15];   // +0x00 per-entry availability (1 = offer)
    unsigned char civs_set_0f;       // +0x0F apply the availability lists
    unsigned char game_type_10;       // +0x10
    unsigned char game_type_set_11;       // +0x11
    char name_12[0x116 - 0x12];   // +0x12
    unsigned char map_types_116[16];  // +0x116
    unsigned char map_types_set_126;      // +0x126
    unsigned char map_size_127;
    unsigned char map_size_set_128;
    unsigned char difficulty_129;
    unsigned char difficulty_set_12a;
    unsigned char resources_12b;
    unsigned char resources_set_12c;
    char pad_12d[0x130 - 0x12d];
    int population_130;                // +0x130
    unsigned char population_set_134;
    unsigned char game_speed_135;
    unsigned char game_speed_set_136;
    unsigned char start_age_137;
    unsigned char start_age_set_138;
    unsigned char victory_139;
    unsigned char victory_set_13a;
    char pad_13b[0x13c - 0x13b];
    int victory_value_13c;                // +0x13C
    unsigned char victory_value_set_140;
    unsigned char team_together_141;
    unsigned char team_together_set_142;
    unsigned char lock_teams_143;
    unsigned char lock_teams_set_144;
    unsigned char lock_speed_145;
    unsigned char lock_speed_set_146;
    unsigned char record_set_147;
    unsigned char record_148;
    unsigned char reveal_map_149;
    unsigned char reveal_map_set_14a;
    unsigned char all_techs_14b;
    unsigned char all_techs_set_14c;
    unsigned char cheats_14d;
    unsigned char cheats_set_14e;
    unsigned char my_civ_14f;
    unsigned char my_civ_set_150;
    unsigned char my_color_151;
    unsigned char my_color_set_152;
    unsigned char my_team_153;
    unsigned char my_team_set_154;
    unsigned char field_155;
    unsigned char field_156;
    unsigned char field_157;
};
class S434530 {
public:
    int GetSettings_434530(T4FF020Settings* out);
};
// Game message passed to TCommunications_Handler::SendGameMessage_4332E0 (0x4FAB10, 0x4FB500).
struct T6258Msg {
    unsigned char field_0;
    unsigned char cmd_1;          // +0x01 command (0x35 = set colour)
    char pad_2[6];
    int value_8;                  // +0x08
    int field_c;
};
// Deleting-destructor view of the +0xD18 table (vtable slot +0x04).
class T6258Deletable {
public:
    virtual void s0();
    virtual void Destroy_4(int flags);
};

class TShape;   // ui/T51E7F0Entry.hpp (the 0x51F8B0 cluster)
// vtable 0x6258F8 (was C_vt6258F8)
class TRIBE_Screen_MP_Setup : public TEasy_Panel {
public:
    // panel_ez slots 78..86 (not named yet; 75..77 are declared in
    // ui/C_vt622060.hpp), then this class's 87..92.
    virtual void MakeList_138(); virtual void slot_79(); virtual void slot_80();
    virtual void slot_81(); virtual void slot_82(); virtual void slot_83();
    virtual void slot_84(); virtual void slot_85(); virtual void slot_86();
    virtual void RefreshPlayers_4FAB10();             // +0x15C refresh
    virtual void ReadSettings_4FF020();             // +0x160
    virtual void ResetFields_164();                   // +0x164 (0x4F5AB0)
    virtual int LaunchCheck_4F8000(int a);         // +0x168
    virtual int Launch_4F8710();              // +0x16C launch (0x4F8000 returns its result)
    virtual void UpdateControls_4FE3B0(int a1);       // +0x170

    char pad_484_2[0xC];
    void *f_490;  // +0x490
    char pad_494[0x350];
    int music_pending_7e4;                // +0x7E4 music pending (0x4F6C50)
    TPanel* notify_who_7e8;        // +0x7E8 deferred notify: who
    int notify_code_7ec;                // +0x7EC deferred notify: code
    int notify_id1_7f0;                // +0x7F0 deferred notify: id1
    int notify_id2_7f4;                // +0x7F4 deferred notify: id2
    TPanel *title_7f8;  // +0x7F8 aka field_7f8
    TPanel *panel_7fc;  // +0x7FC aka field_7fc
    TPanel *panel_800;  // +0x800 aka field_800
    TPanel *panel_804;  // +0x804 aka field_804
    TPanel *panel_808;  // +0x808 aka field_808
    TPanel *panel_80c;  // +0x80C aka field_80c
    TTextPanel* title_810;         // +0x810 title
    TPanel *panel_814;  // +0x814 aka field_814
    TPanel *panel_818;  // +0x818 aka field_818
    char pad_81C[0x24];
    TTextPanel* name_label_840[8];      // +0x840 per-player name labels
    char pad_860[0x880 - 0x860];
    TTextPanel* civ_label_880[8];      // +0x880 per-player civ labels
    TTextPanel* field_8a0[8];      // +0x8A0
    TPanel* cd_label_8c0[8];     // +0x8C0
    TTextPanel* field_8e0[8];      // +0x8E0
    TTextPanel* color_label_900[8];      // +0x900 per-player number labels
    TTextPanel* team_label_920[8];      // +0x920 per-player team labels
    T6258Per* percent_940[8];       // +0x940 per-player load percentage bars
    TButtonPanel* color_btn_960[8];      // +0x960 per-player colour/slot buttons
    TButtonPanel* team_btn_980[8];      // +0x980 per-player team buttons
    TDropDownPanel* player_drop_9a0[8];     // +0x9A0 per-player drop-downs
    TDropDownPanel* civ_drop_9c0[8];     // +0x9C0 per-player civ drop-downs
    TDropDownPanel* player_drop_downs2_9e0[8];     // +0x9E0 per-player drop-downs (second column)
    TPanel* chat_input_a00;        // +0xA00 (tab ring member, has +0x6C active)
    char pad_a04[0xa08 - 0xa04];
    TListPanel* chat_a08;          // +0xA08 chat lines
    char pad_a0c[0xa10 - 0xa0c];
    TPanel* settings_btn_a10;        // +0xA10
    TTextPanel* info_text_a14;         // +0xA14
    char pad_a18[0xa1c - 0xa18];
    TTextPanel* summary_a1c[20];     // +0xA1C summary text lines (0x4FB500)
    char pad_a6c[0xabc - 0xa6c];
    TTextPanel* other_players_lbl_abc;         // +0xABC
    TDropDownPanel* other_players_ac0;        // +0xAC0
    char pad_ac4[0xac8 - 0xac4];
    TPanel* start_btn_ac8;        // +0xAC8 (tab ring member)
    TPanel *panel_acc;  // +0xACC aka field_acc
    TPanel *panel_ad0;  // +0xAD0 aka field_ad0
    TPanel* cancel_btn_ad4;        // +0xAD4 (tab ring member)
    TPanel* panel_ad8;        // +0xAD8 button (0x4F6C50: busy)
    TPanel* ready_btn_adc;        // +0xADC (tab ring member)
    TPanel* close_btn_ae0;        // +0xAE0 button (0x4F6C50: leave)
    char pad_ae4[0xae8 - 0xae4];
    TTextPanel* game_type_lbl_ae8;         // +0xAE8 label/drop-down pairs
    TDropDownPanel* game_type_aec;
    TTextPanel* map_type_lbl_af0;
    TDropDownPanel* map_type_af4;
    TTextPanel* map_size_lbl_af8;
    TDropDownPanel* map_size_afc;
    TTextPanel* difficulty_lbl_b00;
    TDropDownPanel* difficulty_b04;
    TTextPanel* resources_lbl_b08;
    TDropDownPanel* resources_b0c;
    TTextPanel* start_age_lbl_b10;
    TDropDownPanel* start_age_b14;
    TTextPanel* population_lbl_b18;
    TDropDownPanel* population_b1c;
    TTextPanel* victory_lbl_b20;
    TDropDownPanel* victory_b24;
    TTextPanel* score_lbl_b28;
    TDropDownPanel* score_b2c;
    TTextPanel* time_lbl_b30;
    TDropDownPanel* time_b34;
    char pad_b38[0xb3c - 0xb38];
    TButtonPanel* team_together_b3c;         // +0xB3C check buttons
    char pad_b40[0xb44 - 0xb40];
    TButtonPanel* all_techs_b44;
    TButtonPanel* allow_cheats_b48;
    char pad_b4c[0xb50 - 0xb4c];
    TTextPanel* team_together_lbl_b50;
    char pad_b54[0xb58 - 0xb54];
    TTextPanel* all_techs_lbl_b58;
    TTextPanel* allow_cheats_lbl_b5c;
    TTextPanel* game_speed_lbl_b60;
    TDropDownPanel* game_speed_b64;
    TTextPanel* reveal_map_lbl_b68;
    TDropDownPanel* reveal_map_b6c;
    TTextPanel* lock_speed_lbl_b70;
    TButtonPanel* lock_speed_b74;
    TTextPanel* lock_teams_lbl_b78;
    TButtonPanel* lock_teams_b7c;
    TTextPanel* record_lbl_b80;
    TButtonPanel* record_b84;
    char pad_B88[0x8];
    TShape *shapes_b90;  // +0xB90 aka field_b90
    int map_type_index_b94;                // +0xB94 selected map-type index
    char pad_b98[0xb9c - 0xb98];
    int sound_b9c;                // +0xB9C sound id (0x4F9AE0 launch)
    char pad_ba0[0xba4 - 0xba0];
    int kick_player_ba4;                // +0xBA4 player being kicked (0x4FC310)
    int player_count_ba8;                // +0xBA8 player count
    int my_civ_bac;                // +0xBAC my civ (reset by 0x4F9AE0)
    int field_bb0;                // +0xBB0
    int my_color_bb4;                // +0xBB4 my colour
    int my_team_bb8;                // +0xBB8 my team (reset by 0x4F9AE0)
    int field_bbc;                // +0xBBC
    char name_bc0[0x100];         // +0xBC0 last scenario name (0x4FB500)
    int no_scenario_cc0;                // +0xCC0 no scenario loaded
    int last_sent_bbc_cc4;                // +0xCC4 last sent +0xBBC
    int reset_flags_cc8[8];             // +0xCC8 per-player reset flags
    char pad_ce8[0xd18 - 0xce8];
    C_cluster_4CED80* player_table_d18;  // +0xD18 scenario player table
    int field_d1c;                // +0xD1C (0x5C21A0 of the table)
    int selectable_count_d20;                // +0xD20 selectable player count
    int field_d24;                // +0xD24
    TPanel* ip_btn_d28;        // +0xD28 button (0x4F6C50: IP dialog)
    TButtonPanel* tech_tree_btn_d2c;         // +0xD2C
    TPanel* reset_btn_d30;        // +0xD30 button
    int ready_d34;                // +0xD34 ready flag
    unsigned char default_colors_d38[8];   // +0xD38 default player colours
    int field_d40[8];             // +0xD40
    char pad_d60[0xd88 - 0xd60];
    int settings_dirty_d88;                // +0xD88 settings dirty
    char pad_D8C[0x8];
    void *f_d94;  // +0xD94 aka field_d94
    char pad_D98[0x4];
    int field_d9c;                // +0xD9C
    char pad_da0[0xda8 - 0xda0];
    int ignore_commands_da8;                // +0xDA8 ignore user commands
    unsigned long countdown_end_dac;      // +0xDAC countdown end time
    int countdown_secs_db0;                // +0xDB0 countdown seconds
    int field_db4;                // +0xDB4
    int field_db8;                // +0xDB8

    void StopCountdown_4F6B70(int a);
    void Countdown_4F6BE0(int code);
    int Notify_4F6C50(TPanel* who, int code, int id1, int id2);   // slot +0xC4
    void ResetSettings_4FDEA0();
    void StoreSettings_4FED00();
    int Cancel_4F9170(int a);          // returns nonzero when it handled the request
    void RandomColors_4F8D70();              // random colour slots for the humans
    void ShowIP_4F8EE0();              // "IPDialog": list our host addresses
    void AddChat_4F9480(char* text, int colour);
    void ShowCountdown_4F9520(int a);
    int UserCommand_4F9AE0(unsigned msg, int arg);   // slot 25 (+0x64) user/comm commands
    void AddChatName_4FB4D0(int a);
    void AskKick_4FC310(int player);
    void SyncColor_4FA930(int index, int flag);
    void SyncTeam_4FA9E0(int index, int flag);
    void SyncCiv_4FAA80(int index, int flag);
    void UpdateSummary_4FB500();
    void CancelMessage_4FC370(int a);
    void SetTabRing_4FC3B0();              // set the tab ring
    void CopyPlayerSetup_4FC490();              // copy the player setup into the game object
    void FillColorButtons_4FC680();              // fill the per-player colour buttons
    void CreateOptionRows_4FC7D0();              // create the option labels/drop-downs
    void FillOptions_4FD4A0();              // fill the drop-downs from the game settings
    void UpdateResetButton_4FE070();
    TRIBE_Screen_MP_Setup* D_4F5A90(int flags);   // 0x4F5A90 scalar deleting dtor
};

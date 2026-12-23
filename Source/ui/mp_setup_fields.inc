// The own fields of TRIBE_Screen_MP_Setup, written once: the class and the views of its
// constructor and destructor include this.
    int music_pending_7e4;                // +0x7E4 music pending (0x4F6C50)
    TPanel* notify_who_7e8;        // +0x7E8 deferred notify: who
    int notify_code_7ec;                // +0x7EC deferred notify: code
    int notify_id1_7f0;                // +0x7F0 deferred notify: id1
    int notify_id2_7f4;                // +0x7F4 deferred notify: id2
    class TTextPanel *title_7f8;
    class TTextPanel *panel_7fc;
    class TTextPanel *panel_800;
    class TTextPanel *panel_804;
    class TTextPanel *panel_808;
    class TTextPanel *panel_80c;
    TTextPanel* title_810;         // +0x810 title
    class TTextPanel *panel_814;
    class TTextPanel *panel_818;
    char pad_81C[0x24];
    TTextPanel* name_label_840[8];      // +0x840 per-player name labels
    class TTextPanel* ai_list_860[8];          // +0x860
    TTextPanel* civ_label_880[8];      // +0x880 per-player civ labels
    TTextPanel* field_8a0[8];      // +0x8A0
    class TTextPanel* cd_label_8c0[8];     // +0x8C0
    TTextPanel* field_8e0[8];      // +0x8E0
    TTextPanel* color_label_900[8];      // +0x900 per-player number labels
    TTextPanel* team_label_920[8];      // +0x920 per-player team labels
    T6258Per* percent_940[8];       // +0x940 per-player load percentage bars
    TButtonPanel* color_btn_960[8];      // +0x960 per-player colour/slot buttons
    TButtonPanel* team_btn_980[8];      // +0x980 per-player team buttons
    TDropDownPanel* player_drop_9a0[8];     // +0x9A0 per-player drop-downs
    TDropDownPanel* civ_drop_9c0[8];     // +0x9C0 per-player civ drop-downs
    TDropDownPanel* player_drop_downs2_9e0[8];     // +0x9E0 per-player drop-downs (second column)
    class TEditPanel* chat_input_a00;        // +0xA00 (tab ring member, has +0x6C active)
    class TTextPanel* field_a04;          // +0xA04
    TListPanel* chat_a08;          // +0xA08 chat lines
    TPanel* field_a0c;          // +0xA0C
    class TButtonPanel* settings_btn_a10;        // +0xA10
    TTextPanel* info_text_a14;         // +0xA14
    TPanel* field_a18;          // +0xA18
    TTextPanel* summary_a1c[20];     // +0xA1C summary text lines (0x4FB500)
    TPanel* field_a6c[20];          // +0xA6C
    TTextPanel* other_players_lbl_abc;         // +0xABC
    TDropDownPanel* other_players_ac0;        // +0xAC0
    TPanel* field_ac4;          // +0xAC4
    class TButtonPanel* start_btn_ac8;        // +0xAC8 (tab ring member)
    TPanel *panel_acc;
    TPanel *panel_ad0;
    class TButtonPanel* cancel_btn_ad4;        // +0xAD4 (tab ring member)
    TPanel* panel_ad8;        // +0xAD8 button (0x4F6C50: busy)
    class TButtonPanel* ready_btn_adc;        // +0xADC (tab ring member)
    TPanel* close_btn_ae0;        // +0xAE0 button (0x4F6C50: leave)
    class TTextPanel* field_ae4;          // +0xAE4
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
    class TButtonPanel* check_b38;          // +0xB38
    TButtonPanel* team_together_b3c;         // +0xB3C check buttons
    class TButtonPanel* check_b40;          // +0xB40
    TButtonPanel* all_techs_b44;
    TButtonPanel* allow_cheats_b48;
    class TTextPanel* check_lbl_b4c;          // +0xB4C
    TTextPanel* team_together_lbl_b50;
    class TTextPanel* check_lbl_b54;          // +0xB54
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
    TShape *shapes_b90;
    int map_type_index_b94;                // +0xB94 selected map-type index
    int field_b98;
    int sound_b9c;                // +0xB9C sound id (0x4F9AE0 launch)
    int field_ba0;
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
    int reset_flags_cc8[20];            // +0xCC8 per-player reset flags
    class C_cluster_4CED80* player_table_d18;  // +0xD18 scenario player table
    int field_d1c;                // +0xD1C (0x5C21A0 of the table)
    int selectable_count_d20;                // +0xD20 selectable player count
    int field_d24;                // +0xD24
    class TButtonPanel* ip_btn_d28;        // +0xD28 button (0x4F6C50: IP dialog)
    TButtonPanel* tech_tree_btn_d2c;         // +0xD2C
    TPanel* reset_btn_d30;        // +0xD30 button
    int ready_d34;                // +0xD34 ready flag
    unsigned char default_colors_d38[8];   // +0xD38 default player colours
    int field_d40[8];             // +0xD40
    unsigned long field_d60;            // +0xD60
    unsigned long field_d64;
    unsigned long latency_time_d68[8];  // +0xD68
    int settings_dirty_d88;                // +0xD88 settings dirty
    char pad_D8C[0x8];
    void *f_d94;
    char pad_D98[0x4];
    int field_d9c;                // +0xD9C
    PTRINT field_da0;          // +0xDA0
    int saved_loaded_da4;         // +0xDA4 saved game loaded
    int ignore_commands_da8;                // +0xDA8 ignore user commands
    unsigned long countdown_end_dac;      // +0xDAC countdown end time
    int countdown_secs_db0;                // +0xDB0 countdown seconds
    int field_db4;                // +0xDB4
    int field_db8;                // +0xDB8

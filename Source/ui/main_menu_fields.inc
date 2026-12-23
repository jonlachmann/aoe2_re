// The main menu's own fields, +0x7EC to +0xD2B, written once. Each class that includes this first
// names the types it uses for the children: Ctl, Btn, Pic, Slider, List, Join, Services, Shape.
    Ctl* field_7ec;                         // +0x7EC
    Ctl* field_7f0;                         // +0x7F0
    Ctl* field_7f4;                         // +0x7F4
    Ctl* field_7f8;                         // +0x7F8
    Ctl* copyright_7fc;                     // +0x7FC copyright line, hidden by 0x4EDC70
    Ctl* field_800;                         // +0x800
    Ctl* field_804;                         // +0x804
    Ctl* field_808;                         // +0x808
    Btn* mode_btns_80c[9];                  // +0x80C 0 single player, 1 multiplayer, 2 map editor, 3 history, 4 about, 5 learn to play, 6 exit, 7 options, 8 zone
    Ctl* mode_labels_830[9];                // +0x830 their captions
    Ctl* submenu_854[19];                   // +0x854 sub-panel buttons
    Ctl* field_8a0;                         // +0x8A0
    Ctl* field_8a4;                         // +0x8A4 about box: frame, then its lines
    Ctl* field_8a8;                         // +0x8A8
    Ctl* field_8ac;                         // +0x8AC
    Ctl* field_8b0;                         // +0x8B0
    Ctl* field_8b4;                         // +0x8B4
    Ctl* field_8b8;                         // +0x8B8
    Ctl* field_8bc;                         // +0x8BC
    Ctl* field_8c0;                         // +0x8C0
    Ctl* field_8c4;                         // +0x8C4 product id
    Ctl* field_8c8;                         // +0x8C8
    Pic* field_8cc;                         // +0x8CC the (p) sign
    Ctl* zone_text_8d0;                     // +0x8D0
    Ctl* field_8d4;                         // +0x8D4
    Ctl* field_8d8;                         // +0x8D8
    Ctl* field_8dc;                         // +0x8DC
    Ctl* field_8e0;                         // +0x8E0
    Ctl* field_8e4;                         // +0x8E4
    Ctl* game_list_8e8;                     // +0x8E8
    Ctl* field_8ec;                         // +0x8EC its scroll bar
    Ctl* field_8f0;                         // +0x8F0
    Ctl* field_8f4;                         // +0x8F4
    Ctl* field_8f8;                         // +0x8F8 help text
    Ctl* title_8fc;                         // +0x8FC
    Slider* slider_900;                     // +0x900 music volume (0x4EEC90)
    Slider* slider_904;                     // +0x904 sound volume
    Slider* slider_908;                     // +0x908 scroll speed
    Ctl* sound_label_90c;                   // +0x90C labels (0x4ED360 recolours them)
    Ctl* sound_off_910;                     // +0x910
    Ctl* sound_high_914;                    // +0x914
    Ctl* music_label_918;                   // +0x918
    Ctl* music_off_91c;                     // +0x91C
    Ctl* music_high_920;                    // +0x920
    Ctl* scroll_label_924;                  // +0x924
    Ctl* scroll_slow_928;                   // +0x928
    Ctl* scroll_fast_92c;                   // +0x92C
    Ctl* two_button_label_930;              // +0x930
    Ctl* two_button_check_934;              // +0x934
    Ctl* resolution_labels_938[4];          // +0x938 title and three captions
    Ctl* speed_labels_948[4];               // +0x948 title and three captions
    Ctl* resolution_btns_958[3];            // +0x958
    Ctl* speed_btns_964[3];                 // +0x964
    Ctl* garrison_label_970;                // +0x970
    Ctl* garrison_check_974;                // +0x974
    Ctl* voice_label_978;                   // +0x978
    Ctl* voice_check_97c;                   // +0x97C
    Ctl* hotkeys_btn_980;                   // +0x980
    int field_984;                          // +0x984
    List* list_988;                         // +0x988 player names (mode 7)
    Ctl* field_98c;                         // +0x98C its scroll bar
    Ctl* names_label_990;                   // +0x990
    Ctl* add_name_btn_994;                  // +0x994
    Ctl* change_name_btn_998;               // +0x998
    Ctl* delete_name_btn_99c;               // +0x99C
    Ctl* field_9a0;                         // +0x9A0
    Ctl* about_text_9a4;                    // +0x9A4
    char pad_9a8[0x9b8 - 0x9a8];            // +0x9A8
    Ctl* mp_name_edit_9b8;                  // +0x9B8
    char pad_9bc[0x9e8 - 0x9bc];            // +0x9BC
    Ctl* service_list_9e8;                  // +0x9E8
    Ctl* field_9ec;                         // +0x9EC its scroll bar
    Ctl* field_9f0;                         // +0x9F0
    Join* join_list_9f4;                    // +0x9F4 session list (dtor 0x437BF0)
    Services* services_9f8;                 // +0x9F8 multiplayer services (0x437950..)
    int field_9fc;                          // +0x9FC
    int session_list_active_a00;            // +0xA00
    int session_list_valid_a04;             // +0xA04
    char browser_command_a08[0xff];         // +0xA08 browser command line for the zone
    char browser_path_b07[0xc08 - 0xb07];   // +0xB07 browser path probed by 0x4EEFC0
    unsigned int clock_base_c08;            // +0xC08
    int lobby_pending_c0c;                  // +0xC0C lobby-launched session pending
    unsigned int join_time_c10;             // +0xC10 join start time (0x4F1440)
    char pad_c14[4];                        // +0xC14
    int tcp_service_c18;                    // +0xC18 TCP/IP service index
    int field_c1c;                          // +0xC1C
    Shape* shape_c20;                       // +0xC20 "main.slp", the mode buttons
    unsigned char menu_mode_c24;            // +0xC24
    unsigned char field_c25;                // +0xC25
    char pad_c26[2];                        // +0xC26
    int field_c28;                          // +0xC28
    char text_c2c[0x100];                   // +0xC2C game name to join (0x4F1280)

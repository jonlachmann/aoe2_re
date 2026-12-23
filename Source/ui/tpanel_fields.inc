// The fields of TPanel from +0x04 to +0xF7 (sizeof 0xF8), written once. TPanel includes them after
// its virtual functions; the constructor classes of 0x4A00E0 and 0x4A0270, which store the vtable
// by hand, include them after that word.
    class TPanel* prev_panel_04;                 // +0x04
    class TPanel* prev_modal_08;                 // +0x08
    int x_0c;                 // +0x0C x
    int y_10;                 // +0x10 y
    int width_14;                 // +0x14 width
    int height_18;                 // +0x18 height
    char* name_1c;                 // +0x1C name pointer set by 0x4A2070
    class TDrawArea* render_area_20;        // +0x20 draw area
    int clip_rect_24[4];              // +0x24 panel rect, swapped by 0x4A0AB0
    int position_mode_34;                 // +0x34
    int need_redraw_38;                 // +0x38 redraw state (2 = full)
    TPanel* curr_child_3c;               // +0x3C suspended by 0x4A1EA0
    TPanel* parent_40;         // +0x40 parent panel
    class TPanel* left_border_44;                 // +0x44
    class TPanel* top_border_48;                 // +0x48
    class TPanel* right_border_4c;                 // +0x4C
    class TPanel* bottom_border_50;                 // +0x50
    class T4A2280Node* node_54;        // +0x54 own node in the parent chain
    class T4A2280Node* first_child_58;        // +0x58 child chain head
    class T4A2280Node* last_child_5c;        // +0x5C child chain tail
    class TPanel* tab_prev_60;                 // +0x60
    class TPanel* tab_next_64;                 // +0x64
    int mouse_captured_68;                 // +0x68
    int active_6c;                 // +0x6C active
    int visible_70;                 // +0x70 visible
    int tab_stop_74;                 // +0x74
    int have_focus_78;                 // +0x78
    int overlap_children_7c;                 // +0x7C
    int handle_mouse_80;                 // +0x80 mouse enable
    int just_drawn_84;                 // +0x84
    int active_88;                 // +0x88 active
    PTRINT clip_rgn_8c;                 // +0x8C clip region
    int rect_l_90;                 // +0x90
    int rect_t_94;                 // +0x94
    int rect_r_98;                 // +0x98
    int rect_b_9c;                 // +0x9C
    int field_a0;                 // +0xA0
    int field_a4;                 // +0xA4
    int field_a8;                 // +0xA8
    int field_ac;                 // +0xAC
    int field_b0;                 // +0xB0
    int field_b4;                 // +0xB4
    int field_b8;                 // +0xB8
    int field_bc;                 // +0xBC
    int hold_interval_c0;                 // +0xC0 hold threshold (default 0xFA)
    int move_tolerance_c4;                 // +0xC4 double-click distance
    int down_x_c8;                 // +0xC8 mouse-down x
    int down_y_cc;                 // +0xCC mouse-down y
    int down_ctrl_d0;                 // +0xD0 mouse-down ctrl
    int down_shift_d4;                 // +0xD4 mouse-down shift
    int down_time_d8;                 // +0xD8 mouse-down time
    int error_dc;                 // +0xDC error flag
    int z_order_e0;                 // +0xE0 child overlap/z priority (0x4A0920, 0x4A1EA0)
    int field_e4;                 // +0xE4
    int help_string_e8;                 // +0xE8 (default -1)
    int help_page_ec;                 // +0xEC (default -1)
    unsigned char mouse_action_f0;       // +0xF0 mouse state
    unsigned char down_button_f1;       // +0xF1 mouse-down button
    unsigned char panel_type_f2;       // +0xF2 panel kind
    unsigned char color_f3;       // +0xF3 background colour
    unsigned char fill_bg_f4;       // +0xF4
    unsigned char clip_to_parent_f5;       // +0xF5
    unsigned char draw_rect2_f6;       // +0xF6
    unsigned char need_restore_f7;       // +0xF7 cleared by 0x4A0C60
